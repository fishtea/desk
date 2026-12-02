#pragma once
#include <filesystem>
namespace aifm { bool native_quarantine_move(const std::filesystem::path& input, const std::filesystem::path& quarantine_dir, std::filesystem::path& output); }
