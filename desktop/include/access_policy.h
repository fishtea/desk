#pragma once
#include "task_plan.h"
#include <filesystem>
#include <vector>

namespace aifm {
class AccessPolicy {
public:
    bool authorize_directory(const std::filesystem::path& root);
    bool is_allowed(const std::filesystem::path& path) const;
    bool requires_confirmation(Risk risk) const noexcept { return risk != Risk::Read; }
    const std::vector<std::filesystem::path>& directories() const noexcept { return directories_; }
private:
    std::vector<std::filesystem::path> directories_;
};
}






