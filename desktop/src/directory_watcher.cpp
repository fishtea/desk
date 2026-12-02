#include "directory_watcher.h"
#include <thread>
#include <utility>
#ifdef _WIN32
#include <windows.h>
#endif
namespace aifm {
struct DirectoryWatcher::Impl { std::filesystem::path root; Callback callback; std::thread engine;
#ifdef _WIN32
    HANDLE handle{INVALID_HANDLE_VALUE};
#endif
};
DirectoryWatcher::~DirectoryWatcher() { stop(); }
bool DirectoryWatcher::start(const std::filesystem::path& root, Callback callback) {
    stop(); if (!std::filesystem::is_directory(root)) return false; impl_ = new Impl{root, std::move(callback)};
#ifdef _WIN32
    impl_->handle = CreateFileW(root.wstring().c_str(), FILE_LIST_DIRECTORY, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr, OPEN_EXISTING, FILE_FLAG_BACKUP_SEMANTICS, nullptr);
    if (impl_->handle == INVALID_HANDLE_VALUE) { delete impl_; impl_ = nullptr; return false; }
    running_ = true; impl_->engine = std::thread([this] { BYTE buffer[64 * 1024]; DWORD bytes = 0; while (running_ && ReadDirectoryChangesW(impl_->handle, buffer, sizeof(buffer), TRUE, FILE_NOTIFY_CHANGE_FILE_NAME | FILE_NOTIFY_CHANGE_LAST_WRITE | FILE_NOTIFY_CHANGE_SIZE, &bytes, nullptr, nullptr)) { DWORD offset = 0; std::filesystem::path pending_old; while (offset < bytes) { auto* item = reinterpret_cast<FILE_NOTIFY_INFORMATION*>(buffer + offset); std::wstring name(item->FileName, item->FileNameLength / sizeof(wchar_t)); const auto full = impl_->root / name; FileEventKind kind = FileEventKind::Modified; std::filesystem::path previous; if (item->Action == FILE_ACTION_ADDED) kind = FileEventKind::Added; else if (item->Action == FILE_ACTION_REMOVED) kind = FileEventKind::Removed; else if (item->Action == FILE_ACTION_RENAMED_OLD_NAME) { pending_old = full; if (!item->NextEntryOffset) break; offset += item->NextEntryOffset; continue; } else if (item->Action == FILE_ACTION_RENAMED_NEW_NAME) { kind = FileEventKind::Renamed; previous = pending_old; pending_old.clear(); } if (impl_->callback) impl_->callback({kind, full, previous}); if (!item->NextEntryOffset) break; offset += item->NextEntryOffset; } } }); return true;
#else
    delete impl_; impl_ = nullptr; return false;
#endif
}
void DirectoryWatcher::stop() { running_ = false; if (!impl_) return;
#ifdef _WIN32
    if (impl_->handle != INVALID_HANDLE_VALUE) { CancelIoEx(impl_->handle, nullptr); CloseHandle(impl_->handle); impl_->handle = INVALID_HANDLE_VALUE; }
#endif
    if (impl_->engine.joinable()) impl_->engine.join(); delete impl_; impl_ = nullptr;
}
}







