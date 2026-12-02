#include "ai_worker.h"
#include <utility>
namespace aifm {
static std::string native_executable(const std::filesystem::path& dir, const std::string& engine) { return engine == "native-engine" ? (dir / "ai-native-engine.exe").string() : engine; }
bool AiWorker::allowed(const std::filesystem::path& path) const { return !policy_ || policy_->is_allowed(path); }
WorkerResult AiWorker::analyze_file(const std::filesystem::path& input, unsigned int sentences, const std::string& engine) const {
    if (!allowed(input)) return {false, -1, {}, "path_not_authorized"}; return bridge_.run(native_executable(engine_dir_, engine), {"ai-analyze", input.string(), std::to_string(sentences)});
}
WorkerResult AiWorker::retrieve(const std::filesystem::path& index_file, const std::string& question, const std::string& engine) const {
    if (!allowed(index_file)) return {false, -1, {}, "path_not_authorized"}; return bridge_.run(native_executable(engine_dir_, engine), {"knowledge-ask", index_file.string(), question});
}
}







