#include "global_hotkey.h"
#include <utility>
#include <chrono>
#ifdef _WIN32
#include <windows.h>
#endif

namespace aifm {
GlobalHotkey::~GlobalHotkey() { unregister(); }
bool GlobalHotkey::register_ctrl_space(Callback callback) {
    unregister(); callback_ = std::move(callback);
#ifdef _WIN32
    ready_ = false; thread_ = std::thread([this] { thread_id_ = GetCurrentThreadId(); registered_ = RegisterHotKey(nullptr, 0xA1F0, MOD_CONTROL, VK_SPACE) != FALSE; ready_ = true; state_cv_.notify_one(); MSG message{}; while (registered_ && GetMessageW(&message, nullptr, 0, 0) > 0) { if (message.message == WM_HOTKEY && message.wParam == 0xA1F0 && callback_) callback_(); } UnregisterHotKey(nullptr, 0xA1F0); });
    std::unique_lock lock(state_mutex_); state_cv_.wait_for(lock, std::chrono::seconds(2), [this] { return ready_.load(); }); return registered_;
#else
    return false;
#endif
}
void GlobalHotkey::unregister() {
#ifdef _WIN32
    if (registered_) { registered_ = false; PostThreadMessageW(thread_id_, WM_QUIT, 0, 0); }
#else
    registered_ = false;
#endif
    if (thread_.joinable()) thread_.join(); callback_ = nullptr;
}
}







