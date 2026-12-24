#pragma once
#include <cstdint>
namespace leaf {
std::uint64_t Lua_Sell_Object_AAJ(void* self,void* script); // 0x14057f740
bool Reload_Matching_Script_AAJ(void* self,const void* names); // 0x14052fa90
std::int32_t Remove_All_Contained_AAJ(void* self,void* source); // 0x1404b7350
bool Attach_Effect_At_Matching_Bone_AAJ(void*,void* self,void* type,const void* names); // 0x14048e6b0
void* Construct_For_Player_AAJ(void*,void* input,std::int32_t player,void* planet); // 0x1403f6650
bool Queue_Ground_Target_AAJ(void* self,void* target,void* context); // 0x14042d0f0
bool Queue_Space_Target_AAJ(void* self,void* target,void* context); // 0x1406463f0
std::uintptr_t Start_Mode_And_Refund_AAJ(void* self); // 0x14035cfc0
void Destroy_Fleet_Members_AAJ(void* self); // 0x1406cbbf0
void Visit_All_Fleet_Objects_AAJ(void* self); // 0x14068eda0
bool Update_Launch_Travel_AAJ(void* self,void* state,std::uint32_t* status); // 0x1405cbc10
std::uint32_t Update_Orbit_Entry_AAJ(void* self,void* object,std::uint32_t frame); // 0x14063f210
void Apply_Type_Aura_AAJ(void* self,void* type); // 0x1404d0800
double Benchmark_Fill_Rate_AAJ(); // 0x140182100
std::uint32_t Update_Locomotor_AAJ(void* self,void* pass_rdx,std::uint32_t frame); // 0x140641910
bool Replace_Object_Type_AAJ(void* self,void* incoming); // 0x14070f070
void Flash_Command_Component_AAJ(void* self,const char* name,std::int32_t kind,std::uint32_t index,const char* text,std::uint8_t arrow,std::uint8_t follow); // 0x1402f55a0
// Production hardpoint-index phase of AAJ; does not run other postprocessing.
void Rebuild_Type_Hardpoint_Indices_AAJ(void* self);
void Postprocess_Object_Type_AAJ(void* self); // 0x1403782a0
bool Update_Launch_Approach_AAJ(void* self,void* state,std::uint32_t* status); // 0x1405cc970
void Destroy_Planetary_Data_AAJ(void* self); // 0x1404b5fb0
void Update_Weapon_AAJ(void* self,std::uint32_t elapsed); // 0x140387400
void Set_Command_UI_Mode_AAJ(void* self,std::int32_t mode); // 0x140306290
}
