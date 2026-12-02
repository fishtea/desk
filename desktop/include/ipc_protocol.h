#pragma once
#include "task_plan.h"
#include <string>

namespace aifm {
enum class TaskState { Preview, AwaitingConfirmation, Running, Succeeded, Failed, Cancelled, Undone };
struct IpcRequest { std::string request_id; std::string method; std::string payload_json; };
struct IpcResponse { std::string request_id; bool ok{false}; std::string error_code; std::string error_message; std::string payload_json; };

std::string task_plan_json(const TaskPlan& plan);
std::string ipc_response_json(const IpcResponse& response);
std::string task_state_name(TaskState state);
}






