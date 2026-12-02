#pragma once
#include <string>
#include <vector>

namespace aifm {
struct WorkerResult { bool ok{false}; int exit_code{-1}; std::string stdout_text; std::string stderr_text; };
class WorkerBridge {
public:
    WorkerResult run(const std::string& executable, const std::vector<std::string>& arguments, unsigned int timeout_ms = 120000) const;
};
}






