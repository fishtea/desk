#pragma once
#include <filesystem>
#include <functional>

namespace aifm {
enum class FileEventKind { Added, Removed, Modified, Renamed };
struct FileEvent { FileEventKind kind; std::filesystem::path path; std::filesystem::path previous_path; };
class DirectoryWatcher {
public:
    using Callback = std::function<void(const FileEvent&)>;
    ~DirectoryWatcher();
    bool start(const std::filesystem::path& root, Callback callback);
    void stop();
    bool running() const noexcept { return running_; }
private:
    bool running_{false};
    struct Impl;
    Impl* impl_{nullptr};
};
}






