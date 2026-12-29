#include "mesh_packet.hpp"
#include "render_thread.hpp"
#include "game/application/development_session.hpp"
#include <algorithm>
#include <cstdio>
#include <exception>

namespace engine::graphics::shader_jobs {
namespace {
enum class Mode { Off, Run, Verify };
Mode Setting() noexcept {
    static const auto setting=[]() noexcept {
        try {
            if (development::Background() && development::Environment("EAW_FORK_WORKERS")!="0") {
                auto value=development::Environment("EAW_FORK_SHADER_PACKETS");
                if (value=="verify") return Mode::Verify;
                if (value=="1") return Mode::Run;
            }
        } catch (...) {}
        return Mode::Off;
    }();
    return setting;
}
Pipeline& Queue() noexcept {
    static Pipeline queue;
    return queue;
}
long long Ns(Clock::duration elapsed) noexcept {
    return std::chrono::duration_cast<std::chrono::nanoseconds>(elapsed).count();
}
}

Frame::Frame(unsigned sync) noexcept : previous(active), exceptions(0) {
    const auto setting=Setting();
    if (setting==Mode::Off || !Is_Render_Thread()) return;
    active=this;
    // A nested draw does not replace the outer frame's capture.
    if (previous) return;
    verify=setting==Mode::Verify;
    exceptions=std::uncaught_exceptions();
    input=Queue().Begin(sync);
    result=Queue().Result();
}
Frame::~Frame() {
    active=previous;
    if (!input || exceptions!=std::uncaught_exceptions()) return;
    Queue().Seal();
    if (!input->count && !requests[0] && !requests[1]) return;
    std::fprintf(stderr,"Fork shaders sync=%u prior=%u ready=%d unique=%u inv=%u/%u mul=%u/%u sh=%u/%u combined=%u/%u verify=%d mismatch=%u\n",
        input->source,result ? result->source : 0u,int(result!=nullptr),input->count,
        hits[0],requests[0],hits[1],requests[1],hits[2],requests[2],hits[3],requests[3],
        int(verify),mismatches);
}

Update::Update() noexcept {
    if (Setting()==Mode::Off || active || !Is_Render_Thread()) return;
    if (Queue().Dispatch()) begin=Clock::now();
}
Update::~Update() {
    if (begin==Clock::time_point{}) return;
    const auto end=Clock::now();
    if (const auto* result=Queue().Result()) {
        const auto overlap=(std::min)(result->end,end)-(std::max)(result->start,begin);
        std::fprintf(stderr,"Fork shader work source=%u ops=%u worker=%lld overlap=%lld\n",
            result->source,result->count,Ns(result->end-result->start),(std::max)(0LL,Ns(overlap)));
    } else std::fputs("Fork shader work outstanding\n",stderr);
}

void Reset() noexcept {
    if (Setting()==Mode::Off) return;
    for (auto* frame=active;frame;frame=frame->previous) frame->Cancel();
    for (auto* current=scene;current;current=current->previous) {
        current->input=nullptr;
        current->submitted=false;
    }
    Mesh_Jobs().Reset();
    Queue().Reset();
}
}
