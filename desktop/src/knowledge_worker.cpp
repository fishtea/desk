#include "knowledge_worker.h"
#include <utility>
namespace aifm {
static std::string native_executable(const std::filesystem::path& dir, const std::string& engine) { return engine == "native-engine" ? (dir / "ai-native-engine.exe").string() : engine; }
bool KnowledgeWorker::allowed(const std::filesystem::path& path) const { return !policy_ || policy_->is_allowed(path); }
WorkerResult KnowledgeWorker::build(const std::string& name, const std::vector<std::filesystem::path>& files, const std::filesystem::path& output, const std::string& engine) const {
    if (!allowed(output)) return {false, -1, {}, "path_not_authorized"}; std::vector<std::string> args{"knowledge-build", name, output.string()}; for (const auto& file : files) { if (!allowed(file)) return {false, -1, {}, "path_not_authorized"}; args.push_back(file.string()); } return bridge_.run(native_executable(engine_dir_, engine), args);
}
WorkerResult KnowledgeWorker::ask(const std::string& name, const std::filesystem::path& knowledge_file, const std::string& question, const std::string& engine) const {
    if (!allowed(knowledge_file)) return {false, -1, {}, "path_not_authorized"}; return bridge_.run(native_executable(engine_dir_, engine), {"knowledge-ask", knowledge_file.string(), question});
}
}







