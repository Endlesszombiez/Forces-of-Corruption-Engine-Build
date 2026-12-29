#pragma once
#include "frame_tape.hpp"

namespace engine::graphics::frames {
void Arm(bool eligible,unsigned frame) noexcept;
void Begin() noexcept;
bool Seal() noexcept;
bool Drain(const char* reason) noexcept;
void Service_Idle(unsigned milliseconds) noexcept;
bool Enabled() noexcept;
HRESULT Consume_Failure() noexcept;
void Check_Completion();
void Tick_Begin(unsigned frame) noexcept;
void Tick_End() noexcept;
class Capture {
    bool active;
public:
    Capture(bool eligible,unsigned frame) noexcept : active(eligible && Enabled()) {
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
