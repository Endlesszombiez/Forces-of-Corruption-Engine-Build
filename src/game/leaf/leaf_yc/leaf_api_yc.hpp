#pragma once
#include <cstdint>
namespace leaf {
bool Object_Key_Matches_Global_YC(void* self); // 0x140084b40
void Queue_Selection_And_Play_Sound_YC(); // 0x1403474e0
void Update_Blink_Widget_YC(void* self,float delta); // 0x140350840
void Append_Spline_Point_YC(void* self,const float* point); // 0x140155f10
void Reset_Spline_Mesh_YC(void* self); // 0x140153f80
void Play_Selected_Audio_YC(); // 0x140123b40
std::uint32_t TaskForce_Release_Forces_YC(void* self,void* script,void* arguments); // 0x1405fdb00
}

namespace leaf {
bool Register_Galactic_Evaluators_YC(void* self); // 0x14066e380
bool Register_Land_Unit_Evaluators_YC(void* self); // 0x1406d7370
void Issue_Attack_Command_YC(void* self,void* object,void* target,std::uint8_t flag,std::uint8_t playSound); // 0x14003c220
void Drag_Fleet_Unit_YC(void* self,void* source,void* destination,void* context); // 0x1403d63f0
}

namespace leaf {
bool Remove_Task_Of_Type_YC(void* self,void* owner,std::int32_t index,void* type,void* player,std::uint8_t refund); // 0x1404035d0
void Invoke_Instant_Stun_YC(void* self,std::int32_t ability,std::uintptr_t pass_r8,std::uintptr_t pass_r9); // 0x1402f96f0
void Activate_Unit_Entry_YC(void* self,std::int32_t player,std::uintptr_t pass_r8,std::uintptr_t pass_r9); // 0x140533080
}

namespace leaf {
bool Begin_Corruption_Effect_YC(void* self,void* target,void* object,std::uintptr_t pass_r9); // 0x1406f6120
void Begin_Planetary_Bombardment_YC(void* self,std::int32_t player,const float* position); // 0x140528140
}

namespace leaf {
void Lua_Debug_Hook_YC(void* state,void* record); // 0x1402531f0
}

namespace leaf {
std::uintptr_t Select_Gadget_YC(void* self,std::uintptr_t flag,std::uintptr_t pass_r8,std::uintptr_t pass_r9); // 0x14034cf90
}

namespace leaf {
void Move_Selected_Centroid_YC(void* unused,const float* position); // 0x140041ad0
}
namespace leaf {
void Fill_Speech_Event_List_YC(); // 0x14005a6f0
void Fill_Music_Event_List_YC(); // 0x14005b1e0
}
namespace leaf {
void Fill_Neutralize_Hero_List_YC(); // 0x1400d24d0
void Open_Mod_Selection_YC(); // 0x140023840
}
namespace leaf {
void Process_Tutorial_Commands_YC(std::uint32_t tick); // 0x1401053c0
}
namespace leaf {
void Update_Planet_Fleet_Row_YC(void* self,std::int32_t row); // 0x140116070
}
namespace leaf {
std::uintptr_t Update_Planet_Control_YC(void* self,std::int32_t playSound); // 0x1404b2600
}
