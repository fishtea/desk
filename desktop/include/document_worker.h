#pragma once
#include <utility>
#include "access_policy.h"
#include "worker_bridge.h"
#include "runtime_paths.h"
#include <filesystem>
#include <string>
#include <vector>

namespace aifm {
class DocumentWorker {
public:
    explicit DocumentWorker(const AccessPolicy* policy = nullptr, std::filesystem::path engine_dir = {}) : policy_(policy), engine_dir_(engine_dir.empty() ? RuntimePaths::engine_dir() : std::move(engine_dir)) {}
    WorkerResult pdf_info(const std::filesystem::path& input, const std::string& engine = "native-engine") const;
    WorkerResult pdf_extract(const std::filesystem::path& input, const std::string& query, const std::string& engine = "native-engine") const;
    WorkerResult pdf_merge(const std::vector<std::filesystem::path>& inputs, const std::filesystem::path& output, const std::string& engine = "native-engine") const;
    WorkerResult ocr_image(const std::filesystem::path& input, const std::string& language = "chi_sim+eng", const std::string& engine = "native-engine") const;
    WorkerResult ocr_pdf(const std::filesystem::path& input, const std::string& language = "chi_sim+eng", const std::string& engine = "native-engine") const;
    WorkerResult risk_pdf(const std::filesystem::path& input, const std::string& engine = "native-engine") const;
    WorkerResult risk_office(const std::filesystem::path& input, const std::string& engine = "native-engine") const;
    WorkerResult redact(const std::filesystem::path& input, const std::filesystem::path& output, const std::vector<std::string>& patterns, const std::string& engine = "native-engine") const;
    WorkerResult convert_pdf(const std::filesystem::path& input, const std::filesystem::path& output, const std::string& engine = "native-engine") const;
    WorkerResult convert_docx(const std::filesystem::path& input, const std::filesystem::path& output, const std::string& engine = "native-engine") const;
    WorkerResult extract_csv(const std::filesystem::path& input, const std::filesystem::path& output, const std::string& engine = "native-engine") const;
    WorkerResult pdf_fields(const std::filesystem::path& input, const std::string& engine = "native-engine") const;
    WorkerResult pdf_fill(const std::filesystem::path& input, const std::filesystem::path& output, const std::string& values_json, const std::string& engine = "native-engine") const;
    WorkerResult pdf_sign(const std::filesystem::path& input, const std::filesystem::path& output, const std::string& text, int page = 1, const std::string& engine = "native-engine") const;
private:
    bool allowed(const std::filesystem::path& path) const;
    const AccessPolicy* policy_{nullptr};
    WorkerBridge bridge_;
    std::filesystem::path engine_dir_;
};
}








