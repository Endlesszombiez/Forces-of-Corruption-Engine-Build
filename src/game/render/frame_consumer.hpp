#pragma once
#include "frame_tape.hpp"
#include <condition_variable>
#include <mutex>
#include <optional>
#include <thread>

namespace engine::graphics::frames {
// Only the producer may submit or reclaim. A single consumer retains its
// thread identity for this entire device/scene generation. Neither thread
// holds the mailbox lock during device calls or Present.
class Consumer {
    std::mutex mutex;
    std::condition_variable changed;
    std::thread thread;
    std::optional<Tape::Playback> pending;
    bool stopping=false;

    void Run() noexcept {
        std::unique_lock lock(mutex);
        for (;;) {
            changed.wait(lock,[this]{ return pending || stopping; });
            if (!pending) return;
            auto packet=*pending;
            lock.unlock();
            packet.Execute();
            lock.lock();
            pending.reset();
            changed.notify_one();
        }
    }
public:
    bool Start() noexcept {
        if (thread.joinable()) return true;
        stopping=false;
        try { thread=std::thread(&Consumer::Run,this); }
        catch (...) { return false; }
        return true;
    }
    void Submit(Tape::Playback packet) noexcept {
        std::lock_guard lock(mutex);
        if (pending || stopping || !thread.joinable()) std::terminate();
        pending.emplace(packet);
        changed.notify_one();
    }
    bool Ready(unsigned milliseconds) noexcept {
        std::unique_lock lock(mutex);
        if (!pending || !milliseconds) return !pending;
        return changed.wait_for(lock,std::chrono::milliseconds(milliseconds),[this]{return !pending;});
    }
    void Join_Frame() noexcept {
        std::unique_lock lock(mutex);
        changed.wait(lock,[this]{return !pending;});
    }
    void Stop() noexcept {
        if (!thread.joinable()) return;
        {
            std::lock_guard lock(mutex);
            stopping=true;
            changed.notify_one();
        }
        thread.join();
    }
    ~Consumer() { Stop(); }
};
}
