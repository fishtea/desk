#pragma once
#include <functional>
#include <thread>
#include <atomic>
#include <condition_variable>
#include <mutex>

namespace aifm {
class GlobalHotkey {
public:
    using Callback = std::function<void()>;
    ~GlobalHotkey();
    bool register_ctrl_space(Callback callback);
    void unregister();
    bool registered() const noexcept { return registered_; }
private:
    std::atomic_bool registered_{false};
    std::atomic_bool ready_{false};
    unsigned long thread_id_{0};
    std::mutex state_mutex_;
    std::condition_variable state_cv_;
    Callback callback_;
    std::thread thread_;
};
}






