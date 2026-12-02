#include "file_engine.h"
#include <algorithm>
#include <cctype>

namespace aifm {
static std::string category(const std::filesystem::path& p) {
    std::string ext = p.extension().string();
    std::transform(ext.begin(), ext.end(), ext.begin(), [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
    if (ext == ".pdf" || ext == ".doc" || ext == ".docx" || ext == ".txt" || ext == ".md") return "文档";
    if (ext == ".xls" || ext == ".xlsx" || ext == ".csv") return "表格";
    if (ext == ".jpg" || ext == ".jpeg" || ext == ".png" || ext == ".gif" || ext == ".webp") return "图片";
    if (ext == ".zip" || ext == ".7z" || ext == ".rar" || ext == ".tar" || ext == ".gz") return "压缩包";
    return "其他";
}
std::filesystem::path FileEngine::unique_target(const std::filesystem::path& path) {
    if (!std::filesystem::exists(path)) return path;
    for (unsigned int i = 1; i < 100000; ++i) {
        auto candidate = path.parent_path() / (path.stem().string() + " (" + std::to_string(i) + ")" + path.extension().string());
        if (!std::filesystem::exists(candidate)) return candidate;
    }
    return {};
}
std::vector<MoveProposal> FileEngine::preview_by_extension(const std::filesystem::path& root) const {
    std::vector<MoveProposal> result; std::error_code ec;
    if (!std::filesystem::is_directory(root, ec)) return result;
    for (std::filesystem::directory_iterator it(root, ec), end; it != end; it.increment(ec)) {
        if (ec) { ec.clear(); continue; }
        if (!it->is_regular_file(ec)) continue;
        const auto target_dir = root / category(it->path());
        const auto target = unique_target(target_dir / it->path().filename());
        if (!target.empty() && target != it->path()) result.push_back({it->path().string(), target.string(), true});
    }
    return result;
}
MoveResult FileEngine::execute(const std::vector<MoveProposal>& proposals) const {
    MoveResult result{true, {}, {}}; std::error_code ec;
    for (const auto& proposal : proposals) {
        if (!proposal.selected) continue;
        const std::filesystem::path from(proposal.from), to(proposal.to);
        if (!std::filesystem::exists(from)) { result.ok = false; result.error = "source_missing"; break; }
        std::filesystem::create_directories(to.parent_path(), ec);
        if (ec || std::filesystem::exists(to)) { result.ok = false; result.error = "destination_conflict"; break; }
        std::filesystem::rename(from, to, ec);
        if (ec) { result.ok = false; result.error = "move_failed"; break; }
        result.actions.push_back({"move", from.string(), to.string()});
    }
    if (!result.ok) undo(result.actions);
    return result;
}
bool FileEngine::undo(const std::vector<JournalAction>& actions) const {
    std::error_code ec; bool ok = true;
    for (auto it = actions.rbegin(); it != actions.rend(); ++it) {
        if (it->kind != "move") continue;
        const std::filesystem::path from(it->from), to(it->to);
        if (!std::filesystem::exists(to) || std::filesystem::exists(from)) { ok = false; continue; }
        std::filesystem::rename(to, from, ec); if (ec) { ok = false; ec.clear(); }
    }
    return ok;
}
}







