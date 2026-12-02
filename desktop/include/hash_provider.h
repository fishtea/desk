#pragma once
#include <filesystem>
#include <string>

namespace aifm {
std::string sha256_file(const std::filesystem::path& path);
}






