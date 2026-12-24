#pragma once
#include <cstdint>
namespace leaf {
std::int32_t Initialize_AI_Log_Window_VX(); // 0x14001aa10
bool Region_Overlaps_At_Time_VX(void* self,const float* rect,std::uint32_t time,std::int32_t skip_a,std::int32_t skip_b); // 0x1406b1ad0
void Handle_Unit_Drag_VX(void* event,void* control); // 0x1403467d0
void Set_Static_Localized_Text_VX(const char* key); // 0x140106a20
bool Bind_Effect_By_Name_VX(void* self,const char* name); // 0x14018b4d0
void Remove_Diagnostics_Node_VX(void* self,void* object); // 0x1404764d0
void Select_Listbox_Text_VX(void* self,const void* text); // 0x1401d1270
bool Lua_Maps_Equal_VX(void* left,void* right); // 0x1405f3990
void Print_Resolution_State_VX(void* self); // 0x140687ae0
}
namespace leaf {
void Update_Production_Owner_VX(void* unused,void* object,std::uint32_t state,void* owner); // 0x1403fe750
void Dispatch_Special_Choice_VX(void* self,std::int32_t index); // 0x1403caf30
void Refresh_Recharge_Preserving_Fraction_VX(void* self,std::int32_t ability); // 0x14042f320
std::uint64_t Get_Usable_Unit_Ability_VX(void* unused,void* object,void** type,std::uint8_t secondary); // 0x1402f62f0
void* Find_Ability_Target_Value_VX(void* self,void* target,std::int32_t index); // 0x140397e00
bool Evaluate_Normalized_Income_VX(void* self,void* holder,double* result); // 0x14065cb60
void Update_Unit_Shadow_VX(void* self); // 0x1403a8ff0
}
namespace leaf {
std::uint32_t Load_Animated_Model_VX(void* self,void* input); // 0x140264cd0
void Reposition_Off_Grid_Units_VX(void* self); // 0x1402aada0
bool Can_Build_Type_VX(void* self,void* type,void* producer,std::uint8_t inclusive); // 0x140497140
void Reveal_Unit_And_Team_VX(void* self,void* object,void* info); // 0x1404310d0
void* Construct_Clash_Type_Enum_VX(); // 0x140480c30
void Preload_Shader_Pattern_VX(const char* pattern); // 0x14018a880
}
namespace leaf {
void* Wait_For_Groundbase_VX(void* self,void* script,void* parameters); // 0x14069a6f0
void Update_Audio_Listener_VX(void* self,std::uint32_t tick,const float* position,const float* front,const float* up); // 0x14021caf0
void Remove_Listbox_Row_VX(void* self,std::int32_t id,std::uint8_t refresh); // 0x1401d0c90
}
namespace leaf {
void* Construct_Minimap_VX(void* self); // 0x140268370
void Build_Quantized_Bounds_Tree_VX(void* self,void* triangles,void* vertices); // 0x1401a21a0
}
