#pragma once
#include <filesystem>
#include <string>
namespace aifm { bool native_extract_csv(const std::filesystem::path& input, const std::filesystem::path& output); bool native_convert_docx_to_text(const std::filesystem::path& input, const std::filesystem::path& output, std::string& error); }
