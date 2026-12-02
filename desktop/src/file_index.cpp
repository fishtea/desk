#include "file_index.h"
#include "hash_provider.h"
#include <fstream>
#include <unordered_map>
#include <algorithm>
#include <cstdio>
#include <utility>
namespace aifm {
std::vector<FileEntry> index_directory(const std::filesystem::path& root) {
    std::vector<FileEntry> result;
    if (!std::filesystem::exists(root)) return result;
    std::error_code ec;
    for (std::filesystem::recursive_directory_iterator it(root, ec), end; it != end; it.increment(ec)) {
        if (ec) { ec.clear(); continue; }
        if (it->is_regular_file(ec)) result.push_back({it->path().string(), it->file_size(ec), sha256_file(it->path())});
    }
    return result;
}
std::vector<FileEntry> search_index(const std::vector<FileEntry>& entries, const std::string& query) {
    if (query.empty()) return entries; std::vector<FileEntry> result;
    for (const auto& entry : entries) if (entry.path.find(query) != std::string::npos) result.push_back(entry);
    return result;
}
std::vector<std::vector<FileEntry>> duplicate_groups(const std::vector<FileEntry>& entries) {
    std::unordered_map<std::string, std::vector<FileEntry>> groups;
    for (const auto& entry : entries) if (!entry.fingerprint.empty()) groups[entry.fingerprint].push_back(entry);
    std::vector<std::vector<FileEntry>> result; for (auto& [_, group] : groups) if (group.size() > 1) result.push_back(std::move(group)); return result;
}
}







