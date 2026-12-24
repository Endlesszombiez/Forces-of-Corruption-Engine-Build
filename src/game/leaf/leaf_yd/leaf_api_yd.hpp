#pragma once
#include <cstdint>
namespace leaf {
void Append_Holder_Ribbon_Point_YD(void* self,const float* position); // 0x1405ebc90
std::uintptr_t Water_Render_YD(void* self,void* context); // 0x140194e90
void Select_Camera_Tracks_YD(void* self,void* object); // 0x1402cc700
bool Click_Mouse_Widget_YD(void* self); // 0x1402e7350
std::uintptr_t Drop_Fleet_YD(void* self,std::uintptr_t second,std::uintptr_t third); // 0x14034d940
std::uintptr_t Activate_Dial_YD(void* self); // 0x1403de9b0
void Weather_Fade_To_YD(void* self,float intensity); // 0x140323340
std::uint32_t Load_AI_Hints_YD(void* self,void* reader); // 0x1403b8bc0
void* Create_Type_Wrapper_YD(void* type,void* script); // 0x1406051b0
}
namespace leaf {
void Clear_Reference_Ownership_YD(void* self); // 0x1406c2320
std::int32_t Set_Technology_Level_YD(void* self,std::int32_t level,std::uint8_t unlock,std::uint8_t announce); // 0x140288980
void Retreat_Clicked_YD(std::uintptr_t unused,void* button); // 0x14030d5d0
void Convert_Area_Ability_YD(void* self,std::uint32_t kind); // 0x1402f9270
void Cancel_Production_YD(void* self,void* control); // 0x1403cb2f0
}
namespace leaf {
void Neutralize_Hero_Event_YD(void* eventPointer); // 0x1400d2250
std::uintptr_t Save_Game_Confirmed_YD(std::int32_t choice); // 0x1400df8c0
void Build_Swept_Bounds_YD(void* self,std::int32_t start,std::int32_t finish,void* idsPointer,float expansion,bool(*callback)(void*,void*,void*)); // 0x1406b4810
}
namespace leaf {
void Drop_Fleet_Between_Slots_YD(void* self); // 0x1403d4c80
void Play_Arrival_Audio_YD(void* self,void* receiver,void* player); // 0x140343810
}
namespace leaf {
void Dialog_Button_Input_YD(void* self,void* input); // 0x1401e8970
void Horizontal_Scrollbar_Input_YD(void* self,void* input); // 0x1401d7cf0
}

namespace leaf {
void Open_Load_Map_Dialog_YD(); // 0x1400bf9b0
void Refresh_SFX_List_YD(); // 0x1400e6e60
void Update_Planet_Income_Row_YD(std::int32_t index,std::uint32_t row); // 0x1401122a0
}
