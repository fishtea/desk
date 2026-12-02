#include "shell_integration.h"
#ifdef _WIN32
#include <windows.h>
#endif

namespace aifm {
#ifdef _WIN32
static bool write_value(HKEY root, const wchar_t* key, const wchar_t* value_name, const std::wstring& value) {
    HKEY handle = nullptr; if (RegCreateKeyExW(root, key, 0, nullptr, 0, KEY_WRITE, nullptr, &handle, nullptr) != ERROR_SUCCESS) return false;
    const auto result = RegSetValueExW(handle, value_name, 0, REG_SZ, reinterpret_cast<const BYTE*>(value.c_str()), static_cast<DWORD>((value.size() + 1) * sizeof(wchar_t))); RegCloseKey(handle); return result == ERROR_SUCCESS;
}
#endif
bool ShellIntegration::install_context_menu(const std::wstring& executable_path) {
#ifdef _WIN32
    const std::wstring key = L"Software\\Classes\\*\\shell\\AIFileManager";
    if (!write_value(HKEY_CURRENT_USER, key.c_str(), nullptr, L"用 AI 文件管家处理")) return false;
    const std::wstring command_key = key + L"\\command";
    return write_value(HKEY_CURRENT_USER, command_key.c_str(), nullptr, L"\"" + executable_path + L"\" --selected \"%1\"");
#else
    (void)executable_path; return false;
#endif
}
bool ShellIntegration::uninstall_context_menu() {
#ifdef _WIN32
    return RegDeleteTreeW(HKEY_CURRENT_USER, L"Software\\Classes\\*\\shell\\AIFileManager") == ERROR_SUCCESS;
#else
    return false;
#endif
}
}







