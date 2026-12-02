#include "crash_handler.h"
#ifdef _WIN32
#include <windows.h>
#include <dbghelp.h>
#pragma comment(lib, "dbghelp.lib")
#endif
#include <chrono>
#include <fstream>

namespace aifm {
#ifdef _WIN32
static std::filesystem::path dump_dir;
static LONG WINAPI unhandled(EXCEPTION_POINTERS* exception) {
    std::error_code ec; std::filesystem::create_directories(dump_dir, ec); const auto stamp = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::system_clock::now().time_since_epoch()).count(); const auto file = dump_dir / ("crash-" + std::to_string(stamp) + ".dmp");
    HANDLE handle = CreateFileW(file.wstring().c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr); if (handle != INVALID_HANDLE_VALUE) { MINIDUMP_EXCEPTION_INFORMATION info{GetCurrentThreadId(), exception, FALSE}; MiniDumpWriteDump(GetCurrentProcess(), GetCurrentProcessId(), handle, MiniDumpNormal, &info, nullptr, nullptr); CloseHandle(handle); } return EXCEPTION_EXECUTE_HANDLER;
}
#endif
bool CrashHandler::install(const std::filesystem::path& directory) {
#ifdef _WIN32
    dump_dir = directory; SetUnhandledExceptionFilter(unhandled); return true;
#else
    (void)directory; return false;
#endif
}
void CrashHandler::uninstall() {
#ifdef _WIN32
    SetUnhandledExceptionFilter(nullptr);
#endif
}
}







