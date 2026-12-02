#pragma once
#include <utility>
#include "access_policy.h"
#include "worker_bridge.h"
#include "runtime_paths.h"
#include <filesystem>
#include <string>
#include <vector>

namespace aifm {
class KnowledgeWorker {
public:
    explicit KnowledgeWorker(const AccessPolicy* policy = nullptr, std::filesystem::path engine_dir = {}) : policy_(policy), engine_dir_(engine_dir.empty() ? RuntimePaths::engine_dir() : std::move(engine_dir)) {}
    WorkerResult build(const std::string& name, const std::vector<std::filesystem::path>& files, const std::filesystem::path& output, const std::string& engine = "native-engine") const;
    WorkerResult ask(const std::string& name, const std::filesystem::path& knowledge_file, const std::string& question, const std::string& engine = "native-engine") const;
private:
    bool allowed(const std::filesystem::path& path) const;
    const AccessPolicy* policy_{nullptr};
    std::filesystem::path engine_dir_;
    WorkerBridge bridge_;
};
}








