#include "index_service.h"
#include "hash_provider.h"
#include <utility>
#include <chrono>
#include <unordered_map>

namespace aifm {
IndexService::IndexService(std::string database_path) : index_(std::move(database_path)) {}
IndexService::~IndexService() { stop(); }
bool IndexService::start(const std::filesystem::path& root) {
    stop(); if (!index_.open() || !std::filesystem::is_directory(root)) return false;
    std::error_code ec;
    for (std::filesystem::recursive_directory_iterator it(root, ec), end; it != end; it.increment(ec)) {
        if (ec) { ec.clear(); continue; }
        if (!it->is_regular_file(ec)) continue;
        index_.upsert({it->path().string(), it->file_size(ec), sha256_file(it->path())});
    }
    stopping_ = false;
    running_ = watcher_.start(root, [this](const FileEvent& event) { on_event(event); });
    if (running_) engine_ = std::thread([this] { process_events(); });
    return running_;
}
void IndexService::stop() {
    if (!running_ && !engine_.joinable()) return;
    stopping_ = true; watcher_.stop(); events_cv_.notify_all(); if (engine_.joinable()) engine_.join(); running_ = false;
    std::lock_guard lock(events_mutex_); while (!events_.empty()) events_.pop();
}
void IndexService::on_event(const FileEvent& event) {
    { std::lock_guard lock(events_mutex_); events_.push(event); }
    events_cv_.notify_one();
}
void IndexService::process_events() {
    while (!stopping_) {
        std::unordered_map<std::string, FileEvent> batch;
        { std::unique_lock lock(events_mutex_); events_cv_.wait_for(lock, std::chrono::milliseconds(250), [this] { return stopping_ || !events_.empty(); }); if (stopping_ && events_.empty()) break; while (!events_.empty()) { auto event = events_.front(); events_.pop(); batch[event.path.string()] = std::move(event); } }
        for (auto& [_, event] : batch) {
            if (event.kind == FileEventKind::Renamed && !event.previous_path.empty()) index_.remove(event.previous_path.string());
            if (event.kind == FileEventKind::Removed) { index_.remove(event.path.string()); continue; }
            std::error_code ec; if (!std::filesystem::is_regular_file(event.path, ec)) continue;
            index_.upsert({event.path.string(), std::filesystem::file_size(event.path, ec), sha256_file(event.path)});
        }
    }
    // 停止前把队列中仍可处理的事件写入索引，避免丢失最后一批修改。
    while (true) { FileEvent event{}; { std::lock_guard lock(events_mutex_); if (events_.empty()) break; event = events_.front(); events_.pop(); } if (event.kind == FileEventKind::Renamed && !event.previous_path.empty()) index_.remove(event.previous_path.string()); if (event.kind == FileEventKind::Removed) index_.remove(event.path.string()); else { std::error_code ec; if (std::filesystem::is_regular_file(event.path, ec)) index_.upsert({event.path.string(), std::filesystem::file_size(event.path, ec), sha256_file(event.path)}); } }
}
std::vector<FileEntry> IndexService::search(const std::string& query) const { return index_.search(query); }
std::vector<std::vector<FileEntry>> IndexService::duplicates() const { return index_.duplicates(); }
}







