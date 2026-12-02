#include "runtime_health.h"
#include <algorithm>
namespace aifm {
HealthReport RuntimeHealth::check(const std::filesystem::path& engine_dir, const std::filesystem::path& data_dir) {
    HealthReport report;
    if (!std::filesystem::is_directory(engine_dir)) {
        report.issues.push_back({"native_engines_missing", "原生 C++ 引擎目录不存在，文档处理能力不可用", false});
    }
    std::error_code ec; std::filesystem::create_directories(data_dir, ec); if (ec) report.issues.push_back({"data_dir_unavailable", "用户数据目录不可写", true});
    report.ok = std::none_of(report.issues.begin(), report.issues.end(), [](const auto& issue) { return issue.fatal; }); return report;
}
}








