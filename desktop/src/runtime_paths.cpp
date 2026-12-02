#include "runtime_paths.h"
#include <cstdlib>
#ifdef _WIN32
#include <windows.h>
#endif
namespace aifm {
std::filesystem::path RuntimePaths::executable_dir() {
#ifdef _WIN32
    std::wstring buffer(32768, L'\0'); const auto size = GetModuleFileNameW(nullptr, buffer.data(), static_cast<DWORD>(buffer.size())); if (size) { buffer.resize(size); return std::filesystem::path(buffer).parent_path(); }
#endif
    return std::filesystem::current_path();
}
std::filesystem::path RuntimePaths::engine_dir() { return executable_dir() / "engines"; }
std::filesystem::path RuntimePaths::data_dir() {
#ifdef _WIN32
    wchar_t* appdata = nullptr; size_t length = 0; if (_wdupenv_s(&appdata, &length, L"LOCALAPPDATA") == 0 && appdata) { std::filesystem::path result = std::filesystem::path(appdata) / "AIFileManager"; free(appdata); return result; }
#endif
    return executable_dir() / "data";
}
std::filesystem::path RuntimePaths::crash_dir() { return data_dir() / "crashes"; }
}







