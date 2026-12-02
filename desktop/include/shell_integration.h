#pragma once
#include <string>

namespace aifm {
class ShellIntegration {
public:
    static bool install_context_menu(const std::wstring& executable_path);
    static bool uninstall_context_menu();
};
}






