#pragma once
#include "file_engine.h"
#include "access_policy.h"
#include "operation_journal.h"
#include "task_runtime.h"
#include <memory>

namespace aifm {
class CoreService {
public:
    explicit CoreService(OperationJournal* journal = nullptr, AccessPolicy* policy = nullptr) : journal_(journal), policy_(policy) {}
    std::vector<MoveProposal> preview_organize(const std::filesystem::path& root) const;
    bool execute_organize(TaskRuntime& runtime, const std::vector<MoveProposal>& proposals, const std::string& plan_id);
    bool undo_last();
private:
    FileEngine file_engine_;
    OperationJournal* journal_{nullptr};
    AccessPolicy* policy_{nullptr};
    std::vector<JournalAction> last_actions_;
    std::string last_record_id_;
};
}







