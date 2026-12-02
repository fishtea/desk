#include "worker_bridge.h"
#include <chrono>
#ifdef _WIN32
#include <windows.h>
#endif

namespace aifm {
#ifdef _WIN32
static std::wstring widen(const std::string& value) { return std::wstring(value.begin(), value.end()); }
static std::wstring quote(const std::string& value) { auto w = widen(value); std::wstring out = L"\""; for (const auto c : w) { if (c == L'"') out += L'\\'; out += c; } return out + L'"'; }
#endif
WorkerResult WorkerBridge::run(const std::string& executable, const std::vector<std::string>& arguments, unsigned int timeout_ms) const {
#ifdef _WIN32
    SECURITY_ATTRIBUTES security{sizeof(SECURITY_ATTRIBUTES), nullptr, TRUE}; HANDLE output_read = nullptr, output_write = nullptr;
    if (!CreatePipe(&output_read, &output_write, &security, 0)) return {false, -1, {}, "CreatePipe failed"}; SetHandleInformation(output_read, HANDLE_FLAG_INHERIT, 0);
    std::wstring command = quote(executable); for (const auto& argument : arguments) command += L" " + quote(argument);
    STARTUPINFOW startup{}; startup.cb = sizeof(startup); startup.dwFlags = STARTF_USESTDHANDLES; startup.hStdOutput = output_write; startup.hStdError = output_write; startup.hStdInput = GetStdHandle(STD_INPUT_HANDLE);
    PROCESS_INFORMATION process{}; auto mutable_command = command; const bool created = CreateProcessW(nullptr, mutable_command.data(), nullptr, nullptr, TRUE, CREATE_NO_WINDOW, nullptr, nullptr, &startup, &process) != FALSE; CloseHandle(output_write);
    if (!created) { CloseHandle(output_read); return {false, -1, {}, "CreateProcess failed"}; }
    const DWORD wait = WaitForSingleObject(process.hProcess, timeout_ms); WorkerResult result;
    if (wait == WAIT_TIMEOUT) { TerminateProcess(process.hProcess, 124); result.stderr_text = "engine_timeout"; }
    else { DWORD exit_code = 1; GetExitCodeProcess(process.hProcess, &exit_code); result.exit_code = static_cast<int>(exit_code); result.ok = exit_code == 0; }
    char buffer[8192]; DWORD read = 0; while (ReadFile(output_read, buffer, sizeof(buffer), &read, nullptr) && read) result.stdout_text.append(buffer, buffer + read);
    CloseHandle(process.hThread); CloseHandle(process.hProcess); CloseHandle(output_read); return result;
#else
    (void)executable; (void)arguments; (void)timeout_ms; return {false, -1, {}, "engine bridge only implemented for Windows"};
#endif
}
}







