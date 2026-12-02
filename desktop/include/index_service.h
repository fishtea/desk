#pragma once
#include "directory_watcher.h"
#include "sqlite_index.h"
#include <filesystem>
#include <memory>
#include <atomic>
#include <condition_variable>
#include <mutex>
#include <queue>
#include <thread>

namespace aifm {
class IndexService {
public:
    explicit IndexService(std::string database_path);
    ~IndexService();
    bool start(const std::filesystem::path& root);
    void stop();
    bool running() const noexcept { return running_; }
    std::vector<FileEntry> search(const std::string& query) const;
    std::vector<std::vector<FileEntry>> duplicates() const;
private:
    void on_event(const FileEvent& event);
    void process_events();
    SqliteIndex index_;
    DirectoryWatcher watcher_;
    bool running_{false};
    std::atomic_bool stopping_{false};
    std::mutex events_mutex_;
    std::condition_variable events_cv_;
    std::queue<FileEvent> events_;
    std::thread engine_;
};
}






