#pragma once
#include <cstdint>
namespace leaf {
std::uintptr_t Release_Diagnostic_Link_YB(void* self); // 0x1404767c0
bool Check_Object_Key_Owner_YB(void* self); // 0x140084b90
void Initialize_Mode_Camera_YB(void* self, void* options); // 0x1402ccd00
bool Play_First_Owner_Sound_YB(void* self, void* owner); // 0x1403613a0
bool Click_Selected_Mouse_Widget_YB(void* self); // 0x1402e7260
std::uintptr_t Close_Dial_YB(void* self); // 0x1403de450
}
namespace leaf {
std::uintptr_t Activate_Button_YB(void* self, std::uintptr_t pass_rdx, std::uintptr_t pass_r8, std::uintptr_t pass_r9); // 0x14034d470
bool Audition_Selected_SFX_YB(); // 0x14005bb50
void Validate_Siphon_Credits_YB(void* self); // 0x14070e9e0
void Invoke_Instant_Heal_YB(void* self, std::int32_t ability); // 0x1402f9570
void Begin_Production_YB(void* self, std::int32_t type); // 0x1403caae0
bool Play_Timer_Warning_YB(void* self); // 0x1403611f0
void Remove_Production_Item_YB(void* self, std::int32_t kind, std::int32_t index, std::uint8_t refund); // 0x140498820
void Siphon_Credits_YB(void* self); // 0x140498cd0
}
namespace leaf {
void Toggle_Shadow_Blob_YB(void* self, std::uint8_t disable); // 0x1402e7950
void Confirm_Slice_YB(); // 0x1400f5d10
void Invoke_Ability_Target_YB(void* self, std::int32_t ability, std::uint32_t argument); // 0x1402e0920
void Request_Retreat_YB(void* self); // 0x14030e2f0
}
namespace leaf {
void Handle_Button_Highlight_YB(void* self, const void* event); // 0x1401eaa80
void Handle_Radio_Button_YB(void* self, const void* event); // 0x1401f19e0
void Update_Mode_Visibility_YB(void* self); // 0x1403c01e0
}
namespace leaf {
void Handle_Vertical_Scrollbar_YB(void* self, const void* event); // 0x1401ecb90
}
namespace leaf {
void Open_Tutorial_Map_Dialog_YB(); // 0x1400e4300
}
namespace leaf {
void Refresh_Save_Game_List_YB(); // 0x1400bdbb0
void Open_Load_Game_List_YB(void* slots, std::uint8_t recordings); // 0x1400cd970
}
namespace leaf {
void Handle_Audio_Options_YB(const void* event); // 0x140081c20
}
namespace leaf {
void Handle_Listbox_Input_YB(void* self, const void* event); // 0x1401ceca0
}
