#pragma once
#include <utility>
#include "access_policy.h"
#include "worker_bridge.h"
#include "runtime_paths.h"
#include <filesystem>
#include <string>
#include <vector>

namespace aifm {
class ArchiveWorker {
public:
    explicit ArchiveWorker(const AccessPolicy* policy = nullptr, std::filesystem::path engine_dir = {}) : policy_(policy), engine_dir_(engine_dir.empty() ? RuntimePaths::engine_dir() : std::move(engine_dir)) {}
    WorkerResult inspect(const std::filesystem::path& input, const std::string& engine = "native-engine") const;
    WorkerResult extract(const std::filesystem::path& input, const std::filesystem::path& output_dir, const std::string& engine = "native-engine") const;
    WorkerResult create(const std::vector<std::filesystem::path>& inputs, const std::filesystem::path& output, const std::string& engine = "native-engine") const;
private:
    bool allowed(const std::filesystem::path& path) const;
    const AccessPolicy* policy_{nullptr};
    std::filesystem::path engine_dir_;
    WorkerBridge bridge_;
};
}









