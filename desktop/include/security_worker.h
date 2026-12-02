#pragma once
#include <utility>
#include "access_policy.h"
#include "worker_bridge.h"
#include "runtime_paths.h"
#include <filesystem>

namespace aifm {
class SecurityWorker {
public:
    explicit SecurityWorker(const AccessPolicy* policy = nullptr, std::filesystem::path engine_dir = {}) : policy_(policy), engine_dir_(engine_dir.empty() ? RuntimePaths::engine_dir() : std::move(engine_dir)) {}
    WorkerResult scan(const std::filesystem::path& input, const std::string& engine = "native-engine") const;
    WorkerResult quarantine(const std::filesystem::path& input, const std::filesystem::path& quarantine_dir, const std::string& engine = "native-engine") const;
    WorkerResult pdf_risk(const std::filesystem::path& input, const std::string& engine = "native-engine") const;
    WorkerResult office_risk(const std::filesystem::path& input, const std::string& engine = "native-engine") const;
private:
    bool allowed(const std::filesystem::path& path) const;
    const AccessPolicy* policy_{nullptr};
    std::filesystem::path engine_dir_;
    WorkerBridge bridge_;
};
}








