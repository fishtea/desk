#include "archive_worker.h"
namespace aifm {
static std::string executable_for(const std::filesystem::path& engine_dir, const std::string& engine) {
    return engine == "native-engine" ? (engine_dir / "ai-native-engine.exe").string() : engine;
}
bool ArchiveWorker::allowed(const std::filesystem::path& path) const { return !policy_ || policy_->is_allowed(path); }
WorkerResult ArchiveWorker::inspect(const std::filesystem::path& input, const std::string& engine) const {
    if (!allowed(input)) return {false, -1, {}, "path_not_authorized"};
    return bridge_.run(executable_for(engine_dir_, engine), {"archive-inspect", input.string()});
}
WorkerResult ArchiveWorker::extract(const std::filesystem::path& input, const std::filesystem::path& output_dir, const std::string& engine) const {
    if (!allowed(input) || !allowed(output_dir)) return {false, -1, {}, "path_not_authorized"};
    return bridge_.run(executable_for(engine_dir_, engine), {"archive-extract", input.string(), output_dir.string()});
}
WorkerResult ArchiveWorker::create(const std::vector<std::filesystem::path>& inputs, const std::filesystem::path& output, const std::string& engine) const {
    if (!allowed(output)) return {false, -1, {}, "path_not_authorized"};
    std::vector<std::string> args{"archive-create", output.string()};
    for (const auto& input : inputs) { if (!allowed(input)) return {false, -1, {}, "path_not_authorized"}; args.push_back(input.string()); }
    return bridge_.run(executable_for(engine_dir_, engine), args);
}
}







