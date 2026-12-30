#pragma once
#include <cstdint>
namespace leaf {
std::uintptr_t Get_Global_Lua_Forward_WD(void* self,void* script,void* args); // 0x140254d70
void Preload_Shader_Patterns_WD(); // 0x14018a850
void Set_Listbox_First_Row_WD(void* self,std::int32_t index); // 0x1401d1760
void Print_Diagnostic_Node_WD(void* self); // 0x1404dbf80
bool All_Game_Players_Ready_WD(void* self); // 0x140336260
void Begin_Enabled_Particle_Updates_WD(void* self,const float* delta); // 0x140174ac0
void* Delete_Object_Tracking_WD(void* self,std::uint32_t flags); // 0x140537d70
bool Is_Ring_Position_Unchanged_WD(void* self); // 0x1404432d0
}
namespace leaf {
void* Construct_Object_Tracking_WD(void* self); // 0x140537b30
void* Find_Planet_WD(void* self,void* script,void* args); // 0x1406970a0
std::uint32_t Stop_GUI_Component_Animation_WD(void* self,void* script,void* args); // 0x1406a80b0
bool Can_Produce_Next_Type_WD(void* self,void* context,double* result); // 0x1406679a0
}
namespace leaf {
void Update_Attack_Target_WD(void* self,void* target); // 0x140706850
std::uint32_t Evaluate_Guarded_Ratio_WD(void* self,void* context,double* output); // 0x140732d00
bool Evaluate_Relative_Production_WD(void* self,void* context,double* output); // 0x14065c8e0
std::uint32_t Prevent_All_Fire_WD(void* self,void* script,void* args); // 0x14057ee20
// Ownership transfers only after a successful enqueue. The ABI entry takes ownership directly.
void Queue_Pending_Lua_Pairs_WD(void* self);
void Destroy_Pending_Lua_Pairs_WD(void* self) noexcept;
std::uint32_t Pending_Lua_Map_Count_WD() noexcept;
void Commit_Pending_Lua_Pairs_WD(void* self); // 0x14024b290
void Set_Comparison_Label_WD(void* owner,void* label,std::int32_t value,void* type,std::uint8_t bright,std::uint8_t flag); // 0x14030a6d0
}
namespace leaf {
float* Randomize_Target_Position_WD(float* output,void* self,const float* source,const float* target,std::uint64_t mask,std::uint32_t category); // 0x140549f80
void Print_Collision_State_WD(void* self); // 0x1406866f0
bool Evaluate_Contained_Object_Value_WD(void* self,void* context,double* output); // 0x1406daf20
}
namespace leaf {
void* Create_Space_Layer_Conversion_WD(); // 0x1405e0c00
void Kill_All_Active_Speech_WD(void* self,std::uint8_t callback); // 0x140321830
std::uint32_t Fix_Player_Color_Clash_WD(void* self,std::uint32_t requested,void* ignored,std::int32_t excluded); // 0x140334330
}
namespace leaf {
void* Construct_Text_Component_WD(void* self,void* owner); // 0x14034a4b0
}
namespace leaf {
void Populate_Ship_Evaluators_WD(void* self); // 0x1406ba320
}
namespace leaf {
void Initialize_Video_Options_WD(); // 0x140126fd0
}
namespace leaf {
bool Evaluate_Group_Relative_Production_WD(void* self,void* context,double* output); // 0x14065d240
}
namespace leaf {
std::uint32_t Set_Thread_Value_WD(void* self,void* script,void* args); // 0x140257090
}
namespace leaf {
bool Avoid_Collision_WD(void* self,float* output,float angular,float linear,float yaw); // 0x1405c8b70
}
namespace leaf {
bool Place_Ring_Formation_WD(void** first,void** last,void* parameters,const float* direction,float radius,float limitDegrees,std::uint8_t apply,void* excluded); // 0x14043b520
}
