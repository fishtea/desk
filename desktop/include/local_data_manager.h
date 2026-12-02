#pragma once
#include <utility>
#include <filesystem>

namespace aifm {
class LocalDataManager {
public:
    explicit LocalDataManager(std::filesystem::path data_root) : data_root_(std::move(data_root)) {}
    bool clear_all();
private:
    std::filesystem::path data_root_;
};
}






