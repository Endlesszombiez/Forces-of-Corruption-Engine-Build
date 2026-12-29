#include "frame_pacing.hpp"
#include <windows.h>
#include <stdexcept>
namespace engine::timing {
void Sleep_Frame(std::uint32_t milliseconds){Sleep(milliseconds);}
Frame_Pacer& Frame_Pacing() noexcept {static Frame_Pacer value;return value;}
void Frame_Pacer::Wait(std::int32_t fps,Performance_Counter& counter,Frame_Sleep sleep) {
    if(!sleep)throw std::invalid_argument("Missing frame sleep service");
    if(const auto delay=Next_Delay(fps,counter))sleep(delay);
}
std::uint32_t Frame_Pacer::Next_Delay(std::int32_t fps,Performance_Counter& counter) {
    const auto now=static_cast<std::uint32_t>(counter.Elapsed_Milliseconds());
    const auto previous=Previous;
    if(previous && now>=previous) {
        if(fps<15)fps=15;
        auto period=1000/fps-1;if(period<0)period=0;
        const auto delta=now-previous;
        Previous=now;
        if(delta<static_cast<std::uint32_t>(period))return static_cast<std::uint32_t>(period)-delta;
    }else Previous=now;
    return 0;
}
}
