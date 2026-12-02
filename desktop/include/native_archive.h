#pragma once
#include <filesystem>
#include <string>
#include <vector>

namespace aifm {
struct NativeArchiveResult { bool ok{false}; std::string error; std::vector<std::string> entries; };
NativeArchiveResult native_archive_inspect(const std::filesystem::path& input);
NativeArchiveResult native_archive_create(const std::vector<std::filesystem::path>& inputs, const std::filesystem::path& output);
NativeArchiveResult native_archive_extract(const std::filesystem::path& input, const std::filesystem::path& output_dir);
}

