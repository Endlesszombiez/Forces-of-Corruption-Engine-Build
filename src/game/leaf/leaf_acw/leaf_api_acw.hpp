#pragma once
#include <cstdint>

namespace leaf {
void Refresh_Planet_Summary_Page_ACW(); // 0x1400d9d00
void Rebuild_Planet_Summary_ACW(void* context); // 0x1400d6820
void Update_Planet_Summary_ACW(void* context, std::int32_t frame); // 0x1400d67b0
void Handle_Edit_Character_ACW(void* self, void* message); // 0x1401e6770
void Set_Edit_Text_ACW(void* self, void* text); // 0x1401e7640
void Initialize_Target_Movement_ACW(void* self, void* target, void* task, std::uint8_t flag, std::uint8_t option, std::uint32_t category, float x, std::uint32_t y, std::uint32_t z); // 0x140738f80
void Queue_Mode_Overlays_ACW(void* self); // 0x140365a80
void Handle_Edit_Event_ACW(void* self, void* event); // 0x1401e5e90
void Destroy_IME_Edit_ACW(void* self); // 0x1401f3280
void Process_UPnP_Queue_ACW(); // 0x140225eb0
void Assign_Object_Ship_Name_ACW(std::uintptr_t unused, void* object); // 0x1403c2440
void Handle_IME_Edit_Event_ACW(void* self, void* event); // 0x1401f44c0
void Handle_Edit_Key_ACW(void* self, void* message); // 0x1401e6240
void Handle_Planet_Summary_Event_ACW(void* event); // 0x1400d6490
void Layout_Edit_Text_ACW(void* self); // 0x1401e6c90
void Refresh_IME_Edit_Text_ACW(void* self); // 0x1401f69c0
void Open_Save_Game_Dialog_ACW(); // 0x1400dcfd0
void Handle_Pause_Dialog_Event_ACW(void* event); // 0x1400a3680
}
