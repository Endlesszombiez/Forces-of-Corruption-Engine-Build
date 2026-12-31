#pragma once
#include "frame_tape.hpp"
#include "frame_lifecycle.hpp"
#include "camera_geometry.hpp"

namespace engine::graphics::frames {
// Device barriers only transfer submission ownership. Only explicit safe
// points may present, run deferred releases, or recreate the device.
HRESULT Readback() noexcept;
void Arm(bool eligible,unsigned frame) noexcept;
void Begin() noexcept;
bool Seal() noexcept;
bool Drain(const char* reason) noexcept;
void Resources_Restored() noexcept;
bool Ready(unsigned milliseconds) noexcept;
long long Publication_Time() noexcept;
bool Enabled() noexcept;
// Only scheduled local space frames may publish or sample a world range.
// The owner checks scene identity and effective camera before calling Reuse.
inline thread_local bool scene_reuse=false;
// Hidden restore verification can require fresh extraction at a natural
// endpoint. It never changes the interpolation clock or tick admission.
inline thread_local bool verify_endpoints=false;
void Open_Body() noexcept;
bool Reuse_Body(unsigned long long serial,float alpha) noexcept;
bool Sample_Tactical_Body(void* layer) noexcept;
// ACT-only, advisory checks. Never pin a slot or authorize a draw here.
// World_Source and World_Sample still validate at actual use.
const char* Repeat_Source_Veto(unsigned frame,long long publication,unsigned long long* serial=nullptr) noexcept;
const char* Repeat_Layer_Veto(void* layer,unsigned frame,unsigned long long serial) noexcept;
// Private verification of a completed offscreen world. Never changes
// Present status or eligibility for displayed-frame or motion evidence.
inline thread_local bool offscreen_worlds=false,offscreen_views=false;
bool Open_World(float alpha) noexcept;
bool Reuse_World(unsigned long long source,float alpha) noexcept;
// A translated view still collects its own visible set, sorting, camera
// state and draw commands. Its sole dependency is the pinned source data.
bool Pin_View(unsigned long long source,float alpha) noexcept;
void Prepare_Camera_Order(const Tape* source,const Tape& destination) noexcept;
inline bool Translated_View(const Camera_Geometry& a,const Camera_Geometry& b) noexcept {
    // Projection, clip configuration, viewport and all lens fields must
    // agree. The two frusta are derived anew from the translated eye.
    constexpr auto lens=offsetof(Camera_Geometry,Inverse)-offsetof(Camera_Geometry,Near);
    if (a.Orthographic || b.Orthographic || a.HasClip || b.HasClip || a.TailFlag!=b.TailFlag ||
        std::memcmp(&a.Near,&b.Near,lens) || std::memcmp(a.Projection,b.Projection,sizeof a.Projection)) return false;
    float distance=0;
    for (unsigned i=0;i<12;i+=4) {
        if (std::memcmp(a.Transform+i,b.Transform+i,3*sizeof(float)) ||
            std::memcmp(a.Inverse+i,b.Inverse+i,3*sizeof(float))) return false;
        const float delta=b.Transform[i+3]-a.Transform[i+3];
        distance+=delta*delta;
    }
    return distance>0 && distance<=4096.f;
}
void Reject_World(const char* why) noexcept;
HRESULT Consume_Failure() noexcept;
std::int32_t Present_Window(std::int32_t (*present)());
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
