#pragma once
#include <filesystem>

namespace aifm {
class RuntimePaths {
public:
    static std::filesystem::path executable_dir();
    static std::filesystem::path engine_dir();
    static std::filesystem::path data_dir();
    static std::filesystem::path crash_dir();
};
}






