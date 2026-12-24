#pragma once
#include <windows.h>
#include <cstdint>
namespace engine::graphics {
// The reset service must perform the host's actual device/resource restoration.
// Native hosts supply owned effect quality; legacy binding still uses legacy water.
using Display_Reset=HRESULT(*)();
struct Display_Mode_Result {
 HRESULT Reset_Status;
 BOOL Window_Positioned;
};
Display_Mode_Result Change_Display_Mode(std::int32_t width,std::int32_t height,
 std::int32_t refresh,Display_Reset reset);
}
