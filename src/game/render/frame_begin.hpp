#pragma once
#include <windows.h>
#include <cstdint>
namespace engine::graphics {
// The provider applies host quality decisions and resource gating, then returns
// whether this frame needs the vendor lighting workaround. Quality ownership is
// not part of frame/device state. The full engine supplies its legacy provider.
using Frame_Start_Policy=bool(*)();
using Frame_Start_Recovery=std::int32_t(*)();
bool Begin_Render_Frame(void* target,void* depth,std::uint8_t clear,std::uint8_t color,
    std::uint8_t stencil,std::uint32_t face,Frame_Start_Policy,Frame_Start_Recovery);
std::uintptr_t Run_Global_Render_Effect();
HRESULT Clear_Render_Rectangle(std::uint32_t flags,const float* start,const float* end);
}
