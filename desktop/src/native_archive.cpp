#include "native_archive.h"
#include <archive.h>
#include <archive_entry.h>
#include <array>
#include <fstream>
#include <algorithm>
#include <system_error>

namespace aifm {
namespace {
bool safe_target(const std::filesystem::path& root, const char* name) {
    std::error_code ec; const auto base = std::filesystem::weakly_canonical(root, ec);
    const auto target = std::filesystem::weakly_canonical(root / std::filesystem::path(name), ec);
    if (ec) return false;
    const auto relative = target.lexically_relative(base);
    if (relative.empty()) return false;
    for (const auto& part : relative) if (part == "..") return false;
    return true;
}
}
NativeArchiveResult native_archive_inspect(const std::filesystem::path& input) {
    NativeArchiveResult result; archive* ar = archive_read_new(); archive_read_support_filter_all(ar); archive_read_support_format_all(ar);
    if (archive_read_open_filename(ar, input.string().c_str(), 10240) != ARCHIVE_OK) { result.error = archive_error_string(ar); archive_read_free(ar); return result; }
    archive_entry* entry = nullptr; la_int64_t total_size = 0; constexpr size_t max_entries = 100000; constexpr la_int64_t max_total_size = 8LL * 1024 * 1024 * 1024;
    while (archive_read_next_header(ar, &entry) == ARCHIVE_OK) { if (result.entries.size() >= max_entries || archive_entry_size(entry) > max_total_size - total_size) { result.error = "archive_limits_exceeded"; break; } total_size += std::max<la_int64_t>(0, archive_entry_size(entry)); result.entries.emplace_back(archive_entry_pathname(entry)); }
    if (!result.error.empty()) { archive_read_close(ar); archive_read_free(ar); return result; }
    result.ok = archive_read_close(ar) == ARCHIVE_OK; if (!result.ok) result.error = "archive_read_failed"; archive_read_free(ar); return result;
}
NativeArchiveResult native_archive_extract(const std::filesystem::path& input, const std::filesystem::path& output_dir) {
    NativeArchiveResult result; std::error_code ec; if (std::filesystem::exists(output_dir, ec)) { result.error = "archive_output_exists"; return result; } const auto staging = output_dir.string() + ".aifm-partial"; std::filesystem::remove_all(staging, ec); std::filesystem::create_directories(staging, ec); if (ec) { result.error = "output_directory_failed"; return result; }
    archive* ar = archive_read_new(); archive_read_support_filter_all(ar); archive_read_support_format_all(ar); archive* disk = archive_write_disk_new(); archive_write_disk_set_options(disk, ARCHIVE_EXTRACT_TIME | ARCHIVE_EXTRACT_PERM | ARCHIVE_EXTRACT_SECURE_NODOTDOT | ARCHIVE_EXTRACT_SECURE_SYMLINKS | ARCHIVE_EXTRACT_SECURE_NOABSOLUTEPATHS);
    if (archive_read_open_filename(ar, input.string().c_str(), 10240) != ARCHIVE_OK) { result.error = archive_error_string(ar); archive_write_free(disk); archive_read_free(ar); std::filesystem::remove_all(staging, ec); return result; }
    archive_entry* entry = nullptr; int status = ARCHIVE_OK; size_t entry_count = 0; la_int64_t total_size = 0; constexpr size_t max_entries = 100000; constexpr la_int64_t max_total_size = 8LL * 1024 * 1024 * 1024;
    while ((status = archive_read_next_header(ar, &entry)) == ARCHIVE_OK) { const char* name = archive_entry_pathname(entry); const auto size = std::max<la_int64_t>(0, archive_entry_size(entry)); if (++entry_count > max_entries || size > max_total_size - total_size) { result.error = "archive_limits_exceeded"; break; } total_size += size; if (!safe_target(staging, name)) { result.error = "archive_path_traversal"; break; } archive_entry_set_pathname(entry, (staging / name).string().c_str()); if (archive_read_extract2(ar, entry, disk) != ARCHIVE_OK) { result.error = archive_error_string(disk); break; } result.entries.emplace_back(name); }
    if (status != ARCHIVE_EOF && result.error.empty()) result.error = "archive_read_failed"; else if (result.error.empty()) { std::filesystem::rename(staging, output_dir, ec); if (ec) result.error = "archive_commit_failed"; else result.ok = true; }
    archive_read_close(ar); archive_write_close(disk); archive_read_free(ar); archive_write_free(disk); if (!result.ok) std::filesystem::remove_all(staging, ec); return result;
}
NativeArchiveResult native_archive_create(const std::vector<std::filesystem::path>& inputs, const std::filesystem::path& output) {
    NativeArchiveResult result; if (inputs.empty()) { result.error = "archive_no_inputs"; return result; }
    std::error_code ec; const auto normalized_output = std::filesystem::weakly_canonical(output, ec);
    for (const auto& input : inputs) { ec.clear(); if (std::filesystem::weakly_canonical(input, ec) == normalized_output) { result.error = "archive_output_matches_input"; return result; } }
    const auto temporary = output.string() + ".aifm-partial"; std::filesystem::remove(temporary, ec);
    archive* ar = archive_write_new(); archive_write_set_format_zip(ar); archive_write_add_filter_none(ar);
    if (archive_write_open_filename(ar, temporary.c_str()) != ARCHIVE_OK) { result.error = archive_error_string(ar); archive_write_free(ar); return result; }
    std::array<char, 65536> buffer{};
    for (const auto& input : inputs) { if (!std::filesystem::is_regular_file(input)) { result.error = "archive_input_not_file"; break; } std::ifstream file(input, std::ios::binary); archive_entry* entry = archive_entry_new(); archive_entry_set_pathname(entry, input.filename().string().c_str()); archive_entry_set_size(entry, static_cast<la_int64_t>(std::filesystem::file_size(input))); archive_entry_set_filetype(entry, AE_IFREG); archive_entry_set_perm(entry, 0644); if (archive_write_header(ar, entry) != ARCHIVE_OK) { result.error = archive_error_string(ar); archive_entry_free(entry); break; } while (file) { file.read(buffer.data(), buffer.size()); const auto count = file.gcount(); if (count > 0 && archive_write_data(ar, buffer.data(), static_cast<size_t>(count)) < 0) { result.error = "archive_write_failed"; break; } } archive_entry_free(entry); result.entries.push_back(input.filename().string()); if (!result.error.empty()) break; }
    if (result.error.empty()) result.ok = archive_write_close(ar) == ARCHIVE_OK; else archive_write_close(ar); archive_write_free(ar); if (!result.ok) { std::filesystem::remove(temporary, ec); return result; } std::filesystem::remove(output, ec); std::filesystem::rename(temporary, output, ec); if (ec) { std::filesystem::remove(temporary, ec); result.ok = false; result.error = "archive_commit_failed"; } return result;
}
}

