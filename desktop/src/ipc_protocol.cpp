#include "ipc_protocol.h"
#include <sstream>

namespace aifm {
static std::string esc(const std::string& value) {
    std::string out; out.reserve(value.size() + 8);
    for (const char c : value) { if (c == '\\' || c == '"') out.push_back('\\'); if (c == '\n') { out += "\\n"; } else out.push_back(c); }
    return out;
}
std::string task_state_name(TaskState state) {
    switch (state) { case TaskState::Preview: return "preview"; case TaskState::AwaitingConfirmation: return "awaiting_confirmation"; case TaskState::Running: return "running"; case TaskState::Succeeded: return "succeeded"; case TaskState::Failed: return "failed"; case TaskState::Cancelled: return "cancelled"; case TaskState::Undone: return "undone"; }
    return "unknown";
}
std::string task_plan_json(const TaskPlan& plan) {
    std::ostringstream out; out << "{\"schema_version\":\"" << esc(plan.schema_version) << "\",\"intent\":\"" << esc(plan.intent) << "\",\"requires_user_click\":" << (plan.requires_user_click ? "true" : "false") << ",\"inputs\":[";
    for (size_t i = 0; i < plan.inputs.size(); ++i) { if (i) out << ','; out << '"' << esc(plan.inputs[i]) << '"'; }
    out << "],\"steps\":[";
    for (size_t i = 0; i < plan.steps.size(); ++i) { const auto& s = plan.steps[i]; if (i) out << ','; out << "{\"id\":\"" << esc(s.id) << "\",\"type\":\"" << esc(s.type) << "\",\"description\":\"" << esc(s.description) << "\",\"risk\":\"" << risk_name(s.risk) << "\"}"; }
    out << "]}"; return out.str();
}
std::string ipc_response_json(const IpcResponse& response) {
    std::ostringstream out; out << "{\"request_id\":\"" << esc(response.request_id) << "\",\"ok\":" << (response.ok ? "true" : "false");
    if (!response.ok) out << ",\"error\":{\"code\":\"" << esc(response.error_code) << "\",\"message\":\"" << esc(response.error_message) << "\"}";
    if (!response.payload_json.empty()) out << ",\"payload\":" << response.payload_json; return out << '}', out.str();
}
}







