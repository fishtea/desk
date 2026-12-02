#include "security_worker.h"
#include <utility>
namespace aifm {
static std::string native_executable(const std::filesystem::path& dir, const std::string& engine) { return engine == "native-engine" ? (dir / "ai-native-engine.exe").string() : engine; }
bool SecurityWorker::allowed(const std::filesystem::path& path) const { return !policy_ || policy_->is_allowed(path); }
WorkerResult SecurityWorker::scan(const std::filesystem::path& input, const std::string& engine) const {
    if (!allowed(input)) return {false, -1, {}, "path_not_authorized"}; return bridge_.run(native_executable(engine_dir_, engine), {"security-scan", input.string()});
}
WorkerResult SecurityWorker::quarantine(const std::filesystem::path& input, const std::filesystem::path& quarantine_dir, const std::string& engine) const {
    if (!allowed(input) || !allowed(quarantine_dir)) return {false, -1, {}, "path_not_authorized"}; return bridge_.run(native_executable(engine_dir_, engine), {"security-quarantine", input.string(), quarantine_dir.string()});
}
WorkerResult SecurityWorker::pdf_risk(const std::filesystem::path& input, const std::string& engine) const {
    if (!allowed(input)) return {false, -1, {}, "path_not_authorized"}; return bridge_.run(native_executable(engine_dir_, engine), {"risk-pdf", input.string()});
}
WorkerResult SecurityWorker::office_risk(const std::filesystem::path& input, const std::string& engine) const {
    if (!allowed(input)) return {false, -1, {}, "path_not_authorized"}; return bridge_.run(native_executable(engine_dir_, engine), {"risk-office", input.string()});
}
}







