#include "task_runtime.h"
#include <utility>

namespace aifm {
TaskRuntime::TaskRuntime(TaskPlan plan) : plan_(std::move(plan)) {
    if (plan_.requires_user_click) state_ = TaskState::AwaitingConfirmation;
}
bool TaskRuntime::confirm() { if (state_ != TaskState::AwaitingConfirmation) return false; state_ = TaskState::Preview; return true; }
bool TaskRuntime::start() { if (state_ != TaskState::Preview) return false; state_ = TaskState::Running; return true; }
bool TaskRuntime::cancel() { if (state_ != TaskState::Running && state_ != TaskState::Preview && state_ != TaskState::AwaitingConfirmation) return false; state_ = TaskState::Cancelled; return true; }
bool TaskRuntime::succeed() { if (state_ != TaskState::Running) return false; state_ = TaskState::Succeeded; return true; }
bool TaskRuntime::fail(std::string code) { if (state_ != TaskState::Running) return false; error_code_ = std::move(code); state_ = TaskState::Failed; return true; }
bool TaskRuntime::undo() { if (state_ != TaskState::Succeeded) return false; state_ = TaskState::Undone; return true; }
}







