#include "search_worker.h"
#include <utility>
namespace aifm {
static std::string native_executable(const std::filesystem::path& dir, const std::string& engine) { return engine == "native-engine" ? (dir / "ai-native-engine.exe").string() : engine; }
bool SearchWorker::allowed(const std::filesystem::path& path) const { return !policy_ || policy_->is_allowed(path); }
WorkerResult SearchWorker::build(const std::vector<std::filesystem::path>& directories, const std::filesystem::path& index_file, const std::string& engine) const {
    if (!allowed(index_file)) return {false, -1, {}, "path_not_authorized"}; std::vector<std::string> args{"search-build", index_file.string()}; for (const auto& directory : directories) { if (!allowed(directory)) return {false, -1, {}, "path_not_authorized"}; args.push_back(directory.string()); } return bridge_.run(native_executable(engine_dir_, engine), args);
}
WorkerResult SearchWorker::search(const std::filesystem::path& index_file, const std::string& query, const std::string& engine) const {
    if (!allowed(index_file)) return {false, -1, {}, "path_not_authorized"}; return bridge_.run(native_executable(engine_dir_, engine), {"search-query", index_file.string(), query});
}
}







