#pragma once
#include "frame_tape.hpp"
#include "frame_lifecycle.hpp"

namespace engine::graphics::frames {
// Device barriers only transfer submission ownership. Only explicit safe
// points may present, run deferred releases, or recreate the device.
HRESULT Readback() noexcept;
void Arm(bool eligible,unsigned frame) noexcept;
void Begin() noexcept;
bool Seal() noexcept;
bool Drain(const char* reason) noexcept;
bool Ready(unsigned milliseconds) noexcept;
long long Publication_Time() noexcept;
bool Enabled() noexcept;
// Only scheduled local space frames may publish or sample a world range.
// The owner checks scene identity and effective camera before calling Reuse.
inline thread_local bool scene_reuse=false;
bool Open_World(float alpha) noexcept;
bool Reuse_World(unsigned long long source,float alpha) noexcept;
void Reject_World(const char* why) noexcept;
HRESULT Consume_Failure() noexcept;
HRESULT Check_Submission(HRESULT status) noexcept;
void Check_Completion();
bool Before_Frame() noexcept;
inline void Poll_Presentation(const char* why) {
    if (awaiting && Ready(0)) Complete(why);
    Check_Completion();
}
void Tick_Begin(unsigned frame) noexcept;
void Tick_End() noexcept;
class Capture {
    bool active;
public:
    Capture(bool eligible,unsigned frame) noexcept : active(eligible && Enabled() && Before_Frame()) {
        if (active) Arm(true,frame);
    }
    bool Publish() noexcept {
        if (!std::exchange(active,false)) return false;
        return Seal();
    }
    ~Capture() { if (active) Arm(false,0); }
    Capture(const Capture&)=delete;
};
class Step {
    bool enabled;
public:
    explicit Step(unsigned sync) noexcept : enabled(Enabled()) {
        if (enabled) Tick_Begin(sync);
    }
    ~Step() { if (enabled) Tick_End(); }
    Step(const Step&)=delete;
};
}
