#include "native_document.h"
#include <fstream>
#include <string>
#include <utility>
#include <system_error>
#ifdef AI_FILE_MANAGER_NATIVE_ENGINES
#include <archive.h>
#include <archive_entry.h>
#include <cstring>
#endif
namespace aifm {
bool native_extract_csv(const std::filesystem::path& input, const std::filesystem::path& output) {
    std::ifstream in(input); if(!in) return false; std::error_code ec; if(!output.parent_path().empty()) std::filesystem::create_directories(output.parent_path(),ec); if(ec) return false; std::ofstream out(output); if(!out) return false;
    std::string line; while(std::getline(in,line)){ bool quoted=false; for(char c:line){ if(c=='"') quoted=!quoted; if(c==','&&!quoted) out << '\t'; else out << c; } out << '\n'; } return static_cast<bool>(out);
}

#ifdef AI_FILE_MANAGER_NATIVE_ENGINES
bool native_convert_docx_to_text(const std::filesystem::path& input, const std::filesystem::path& output, std::string& error) {
    if (output.extension() != ".txt") { error = "docx_conversion_target_unsupported_use_txt"; return false; }
    archive* reader = archive_read_new(); archive_read_support_format_zip(reader); archive_read_support_filter_all(reader);
    if (archive_read_open_filename(reader, input.string().c_str(), 1024 * 64) != ARCHIVE_OK) { error = archive_error_string(reader); archive_read_free(reader); return false; }
    std::string xml; archive_entry* entry = nullptr;
    while (archive_read_next_header(reader, &entry) == ARCHIVE_OK) {
        if (std::string(archive_entry_pathname(entry)) != "word/document.xml") { archive_read_data_skip(reader); continue; }
        char buffer[8192]; la_ssize_t n; while ((n = archive_read_data(reader, buffer, sizeof(buffer))) > 0) xml.append(buffer, static_cast<size_t>(n)); break;
    }
    archive_read_free(reader);
    if (xml.empty()) { error = "docx_document_xml_missing"; return false; }
    std::string text; bool in_tag = false;
    for (size_t i = 0; i < xml.size(); ++i) { if (xml[i] == '<') { in_tag = true; if (xml.compare(i, 5, "<w:p>") == 0 || xml.compare(i, 5, "<w:p ") == 0 || xml.compare(i, 7, "<w:br/>") == 0 || xml.compare(i, 8, "<w:br />") == 0) text.push_back('\n'); if (xml.compare(i, 7, "<w:tab/>") == 0) text.push_back('\t'); continue; } if (xml[i] == '>') { in_tag = false; continue; } if (!in_tag) text.push_back(xml[i]); }
    const std::pair<const char*, const char*> entities[]{{"&amp;", "&"}, {"&lt;", "<"}, {"&gt;", ">"}, {"&quot;", "\""}, {"&apos;", "'"}};
    for (const auto& entity : entities) { size_t pos = 0; while ((pos = text.find(entity.first, pos)) != std::string::npos) { text.replace(pos, std::strlen(entity.first), entity.second); pos += std::strlen(entity.second); } }
    for (size_t pos = 0; (pos = text.find("&#", pos)) != std::string::npos;) { const auto end = text.find(';', pos + 2); if (end == std::string::npos) break; try { const auto code = std::stoul(text.substr(pos + 2, end - pos - 2), nullptr, text[pos + 2] == 'x' || text[pos + 2] == 'X' ? 16 : 10); if (code <= 0x7f) { text.replace(pos, end - pos + 1, 1, static_cast<char>(code)); ++pos; } else ++pos; } catch (...) { pos = end + 1; } }
    std::error_code ec; if (!output.parent_path().empty()) std::filesystem::create_directories(output.parent_path(), ec); if (ec) { error = "docx_output_directory_failed"; return false; }
    const auto temporary = output.string() + ".aifm-partial";
    std::ofstream out(temporary, std::ios::binary); if (!out) { error = "docx_output_failed"; return false; } out << text; if (!out) { out.close(); std::filesystem::remove(temporary, ec); error = "docx_output_failed"; return false; } out.close();
    std::filesystem::remove(output, ec); std::filesystem::rename(temporary, output, ec); if (ec) { std::filesystem::remove(temporary, ec); error = "docx_commit_failed"; return false; } return true;
}
#endif
}
