#pragma once
#include <filesystem>
#include <string>
#include <vector>
#include <cstdint>
namespace aifm {
struct FileEntry { std::string path; std::uintmax_t size{}; std::string fingerprint; };
std::vector<FileEntry> index_directory(const std::filesystem::path& root);
std::vector<FileEntry> search_index(const std::vector<FileEntry>& entries, const std::string& query);
std::vector<std::vector<FileEntry>> duplicate_groups(const std::vector<FileEntry>& entries);
}






