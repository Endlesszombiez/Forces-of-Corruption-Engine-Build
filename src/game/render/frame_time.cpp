#include "frame_time.hpp"
#include "frame_completion.hpp"
#include "render_statistics.hpp"
#include "primitive_buffers.hpp"
#include "game/timing/clock.hpp"
#include "game/leaf/leaf_aaf/leaf_api_aaf.hpp"
#include "core/hook.hpp"
namespace engine::graphics {
float Current_Render_Frame_Time() noexcept {
 return static_cast<float>(timing::Clock_Ticks()-timing::Clock_Origin())*0.001f;
}
float& Last_Render_Frame_Time() noexcept {
 // C++ owns the local-static guard/TLS; no original module TLS index, CRT
 // initialization thunk, epoch or frame timestamp remains in this chain.
 static float previous=Current_Render_Frame_Time();return previous;
}
HRESULT Advance_Render_Frame_Time(){
 auto& previous=Last_Render_Frame_Time();const float now=Current_Render_Frame_Time();
 const auto status=Complete_Render_Frame();
 Advance_Render_Statistics(now-previous);Reset_Primitive_Buffer_Ranges();
 previous=now;return status;
}
}
namespace leaf {
void Advance_Frame_Time_AAF(){engine::graphics::Advance_Render_Frame_Time();}
}
REIMPL_REPLACE(0x14013ce50,leaf::Advance_Frame_Time_AAF);
