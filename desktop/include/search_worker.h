#pragma once
#include <utility>
#include "access_policy.h"
#include "worker_bridge.h"
#include "runtime_paths.h"
#include <filesystem>
#include <string>
#include <vector>

namespace aifm {
class SearchWorker {
public:
    explicit SearchWorker(const AccessPolicy* policy = nullptr, std::filesystem::path engine_dir = {}) : policy_(policy), engine_dir_(engine_dir.empty() ? RuntimePaths::engine_dir() : std::move(engine_dir)) {}
    WorkerResult build(const std::vector<std::filesystem::path>& directories, const std::filesystem::path& index_file, const std::string& engine = "native-engine") const;
    WorkerResult search(const std::filesystem::path& index_file, const std::string& query, const std::string& engine = "native-engine") const;
private:
    bool allowed(const std::filesystem::path& path) const;
    const AccessPolicy* policy_{nullptr};
    std::filesystem::path engine_dir_;
    WorkerBridge bridge_;
};
}








