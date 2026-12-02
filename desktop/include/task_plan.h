#pragma once
#include <string>
#include <vector>

namespace aifm {
enum class Risk { Read, Write, High };
struct TaskStep { std::string id; std::string type; std::string description; Risk risk; };
struct TaskPlan { std::string schema_version{"1.0"}; std::string intent; std::vector<std::string> inputs; std::vector<TaskStep> steps; bool requires_user_click{false}; };
TaskPlan plan_from_text(const std::string& text, const std::vector<std::string>& inputs = {});
std::string risk_name(Risk risk);
}






