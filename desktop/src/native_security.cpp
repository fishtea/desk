#include "native_security.h"
#include <algorithm>
#include <cctype>
#include <fstream>
#include <iterator>
#include <regex>
namespace aifm {
NativeSecurityResult native_security_scan(const std::filesystem::path& input) {
    NativeSecurityResult result; std::error_code ec; if (!std::filesystem::is_regular_file(input, ec)) { result.reasons.push_back("file_not_found"); return result; }
    const auto ext = input.extension().string(); std::string lower=ext; std::transform(lower.begin(),lower.end(),lower.begin(),[](unsigned char c){return static_cast<char>(std::tolower(c));});
    if (lower==".docm"||lower==".xlsm"||lower==".pptm") result.reasons.push_back("macro_enabled_office");
    const auto size=std::filesystem::file_size(input,ec); if(ec){result.reasons.push_back("file_size_unavailable"); return result;} if(size>1024ULL*1024ULL*1024ULL){result.reasons.push_back("file_too_large"); result.ok=true; result.risk="suspicious"; return result;}
    std::ifstream file(input, std::ios::binary); std::string data; data.resize(static_cast<size_t>(std::min<uintmax_t>(size,4ULL*1024ULL*1024ULL))); if(!data.empty()) file.read(data.data(),static_cast<std::streamsize>(data.size()));
    if (lower==".pdf" && (data.find("/JavaScript")!=std::string::npos || data.find("/OpenAction")!=std::string::npos)) result.reasons.push_back("pdf_embedded_script");
    if ((lower==".zip"||lower==".7z"||lower==".rar") && data.find("../")!=std::string::npos) result.reasons.push_back("archive_path_traversal");
    const auto has = [&data](const char* expression) { return std::regex_search(data, std::regex(expression)); };
    if (has(R"([A-Za-z0-9._%+-]+@[A-Za-z0-9.-]+\.[A-Za-z]{2,})")) result.reasons.push_back("sensitive_email");
    if (has(R"(1[3-9][0-9]{9})")) result.reasons.push_back("sensitive_phone");
    if (has(R"([1-9][0-9]{5}(19|20)[0-9]{2}(0[1-9]|1[0-2])([0-2][1-9]|3[01])[0-9]{3}[0-9Xx])")) result.reasons.push_back("sensitive_id_card");
    if (has(R"(([0-9][ -]?){16,19})")) result.reasons.push_back("sensitive_bank_card");
    result.ok=true; result.risk=result.reasons.empty()?"safe":"suspicious"; return result;
}
}
