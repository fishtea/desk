#pragma once
#include "ipc_protocol.h"
#include <string>

namespace aifm {
class TaskRuntime {
public:
    explicit TaskRuntime(TaskPlan plan);
    TaskState state() const noexcept { return state_; }
    const TaskPlan& plan() const noexcept { return plan_; }
    bool confirm();
    bool start();
    bool cancel();
    bool succeed();
    bool fail(std::string code);
    bool undo();
    const std::string& error_code() const noexcept { return error_code_; }
private:
    TaskPlan plan_;
    TaskState state_{TaskState::Preview};
    std::string error_code_;
};
}






