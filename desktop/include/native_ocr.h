#pragma once
#include <filesystem>
#include <string>
namespace aifm {
struct NativeOcrResult { bool ok{false}; std::string text; std::string error; };
NativeOcrResult native_ocr_image(const std::filesystem::path& input, const std::string& language);
NativeOcrResult native_ocr_pdf(const std::filesystem::path& input, const std::string& language);
}
