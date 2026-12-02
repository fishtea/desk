#pragma once
#include <filesystem>

namespace aifm {
class CrashHandler {
public:
    static bool install(const std::filesystem::path& dump_directory);
    static void uninstall();
};
}






