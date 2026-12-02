#pragma once
#include <utility>
#include "access_policy.h"
#include "worker_bridge.h"
#include "runtime_paths.h"
#include <filesystem>
#include <string>

namespace aifm {
class AiWorker {
public:
    explicit AiWorker(const AccessPolicy* policy = nullptr, std::filesystem::path engine_dir = {}) : policy_(policy), engine_dir_(engine_dir.empty() ? RuntimePaths::engine_dir() : std::move(engine_dir)) {}
    WorkerResult analyze_file(const std::filesystem::path& input, unsigned int sentences = 3, const std::string& engine = "native-engine") const;
    WorkerResult retrieve(const std::filesystem::path& index_file, const std::string& question, const std::string& engine = "native-engine") const;
    bool cloud_allowed() const noexcept { return cloud_allowed_; }
    void set_cloud_allowed(bool allowed) noexcept { cloud_allowed_ = allowed; }
private:
    bool allowed(const std::filesystem::path& path) const;
    const AccessPolicy* policy_{nullptr};
    std::filesystem::path engine_dir_;
    WorkerBridge bridge_;
    bool cloud_allowed_{false};
};
}









