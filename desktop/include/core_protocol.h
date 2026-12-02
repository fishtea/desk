#pragma once
#include "task_plan.h"
#include <string>

namespace aifm {
struct ProtocolError { std::string code; std::string message; };

// UI 与 Core 之间的 IPC 协议版本，禁止 UI 直接执行文件操作。
constexpr const char* kProtocolVersion = "aifm.core.v1";
constexpr const char* kCoreCapability = "plan.preview,task.execute,task.cancel,task.undo,index.build,index.search";
}






