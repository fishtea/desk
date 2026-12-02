#pragma once
#include <filesystem>
#include <string>
#include <vector>
namespace aifm { bool native_search_build(const std::vector<std::filesystem::path>& directories, const std::filesystem::path& index); std::string native_search_query(const std::filesystem::path& index, const std::string& query); }
