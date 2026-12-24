#include "game/core/camera_signal_trace.hpp"
#include "generator.hpp"
#include "game/leaf/leaf_to/leaf_api_to.hpp"
namespace leaf {
void Dispatch_Signal_To_Listeners_TO(void* self, std::uint32_t signal, std::uintptr_t data) {
    auto trace = camera_signal_trace::Capture(self, signal);
    struct Trace { camera_signal_trace::Context* Context; std::uintptr_t Data; } context{&trace,data};
    engine::signals::Dispatch(self,signal,data,{&context,[](void* opaque,const char* phase,void* listener,void* list) noexcept {
        auto& current=*static_cast<Trace*>(opaque);
        camera_signal_trace::Write(*current.Context,phase,listener,list,0,current.Data);
    }});
}
REIMPL_REPLACE(0x140240940, leaf::Dispatch_Signal_To_Listeners_TO);
}
