#pragma once
#include <filesystem>
#include <string>
#include <vector>
namespace aifm {
struct NativeSecurityResult { bool ok{false}; std::string risk{"unknown"}; std::vector<std::string> reasons; };
NativeSecurityResult native_security_scan(const std::filesystem::path& input);
}
