#pragma once
#include <cstdint>

namespace leaf {
std::uintptr_t Set_Render_Color_Forward_ACP(const float* color); // 0x14013d960
std::int32_t Set_Render_Range_Forward_ACP(float first, float second); // 0x14013d980
std::uint32_t Leave_Render_Counter_Forward_ACP(); // 0x14013ef60
void alScene_Apply_Render_Settings_ACP(void* self); // 0x140199b80
void Apply_Video_Options_ACP(); // 0x14012a150
void Open_Video_Confirmation_ACP(); // UI portion of 0x14012a150
void Handle_Video_Options_Event_ACP(void* event); // 0x140127530
void MovingVsMovingCollisionDiagnosticsNodeClass_Print_ACP(void* self); // 0x14067e260
void alSimpleScene_Render_ACP(void* self, std::uint32_t flags); // 0x1401b2ae0
}
