#pragma once
#include <filesystem>
#include <string>
#include <vector>

namespace aifm {
struct HealthIssue { std::string code; std::string message; bool fatal{false}; };
struct HealthReport { bool ok{true}; std::vector<HealthIssue> issues; };
class RuntimeHealth {
public:
    static HealthReport check(const std::filesystem::path& engine_dir, const std::filesystem::path& data_dir);
};
}







