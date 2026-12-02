#include "core_service.h"
#include <utility>

namespace aifm {
std::vector<MoveProposal> CoreService::preview_organize(const std::filesystem::path& root) const { if (policy_ && !policy_->is_allowed(root)) return {}; return file_engine_.preview_by_extension(root); }
bool CoreService::execute_organize(TaskRuntime& runtime, const std::vector<MoveProposal>& proposals, const std::string& plan_id) {
    if (policy_) for (const auto& proposal : proposals) if (!policy_->is_allowed(proposal.from) || !policy_->is_allowed(proposal.to)) { runtime.fail("path_not_authorized"); return false; }
    if (runtime.state() == TaskState::AwaitingConfirmation && !runtime.confirm()) return false;
    if (!runtime.start()) return false;
    auto result = file_engine_.execute(proposals);
    if (!result.ok) { runtime.fail(result.error); return false; }
    last_actions_ = result.actions; last_record_id_ = plan_id;
    if (journal_) journal_->append({plan_id, plan_id, "succeeded", last_actions_});
    runtime.succeed(); return true;
}
bool CoreService::undo_last() {
    if (last_actions_.empty() || !file_engine_.undo(last_actions_)) return false;
    if (journal_ && !last_record_id_.empty()) journal_->mark_undone(last_record_id_);
    last_actions_.clear(); return true;
}
}







