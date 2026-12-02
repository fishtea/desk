#pragma once
#include <filesystem>
#include <string>
#include <vector>
namespace aifm {
struct NativePdfInfo { bool ok{false}; int pages{0}; std::string error; };
NativePdfInfo native_pdf_info(const std::filesystem::path& input);
struct NativePdfExtract { bool ok{false}; std::string text; std::string error; };
NativePdfExtract native_pdf_extract(const std::filesystem::path& input, const std::string& query);
struct NativePdfOperation { bool ok{false}; std::string error; };
NativePdfOperation native_pdf_merge(const std::vector<std::filesystem::path>& inputs,
                                    const std::filesystem::path& output);
struct NativePdfFields { bool ok{false}; std::string text; std::string error; };
NativePdfFields native_pdf_fields(const std::filesystem::path& input);
NativePdfOperation native_pdf_fill(const std::filesystem::path& input,
                                   const std::filesystem::path& output,
                                   const std::string& values_json);
NativePdfOperation native_pdf_redact(const std::filesystem::path& input,
                                     const std::filesystem::path& output,
                                     const std::vector<std::string>& patterns);
NativePdfOperation native_pdf_sign(const std::filesystem::path& input,
                                   const std::filesystem::path& output,
                                   const std::string& signer,
                                   int page);
NativePdfOperation native_pdf_convert(const std::filesystem::path& input,
                                      const std::filesystem::path& output);
NativePdfOperation native_pdf_extract_pages(const std::filesystem::path& input,
                                            const std::filesystem::path& output,
                                            const std::vector<int>& pages);
NativePdfOperation native_pdf_rotate(const std::filesystem::path& input,
                                     const std::filesystem::path& output,
                                     int degrees);
NativePdfOperation native_pdf_delete_pages(const std::filesystem::path& input,
                                           const std::filesystem::path& output,
                                           const std::vector<int>& pages);
}

