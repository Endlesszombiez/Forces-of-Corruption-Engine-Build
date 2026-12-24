#pragma once
#include <cstdint>
namespace leaf {
std::uint8_t Evaluate_Default_Context_Ratio_WS(void* self,void* request,double* output); // 0x14072d5f0
void* Delete_Task_Force_Adjusted_WS(void* self,std::uint32_t flags); // 0x1405f96a0
std::uint8_t Evaluate_Default_Copied_Context_WS(void* self,void* request,double* output); // 0x1406dbcf0
void Dispatch_Selected_Ability_WS(void* object); // 0x1403476a0
void* Construct_Object_Scale_Record_WS(void* self,void* object); // 0x140549d70
void Play_Environment_By_Mode_WS(void* self,std::uint8_t force); // 0x14028e800
bool Create_Load_Renderable_Mesh_WS(void* unused,void* input,void* output); // 0x1401441d0
void Reload_Weather_If_Changed_WS(void* self); // 0x140323720
void Move_Selected_Fleet_WS(void* self); // 0x1403d5530
bool Open_Terrain_Speech_WS(); // 0x14005be30
void* Construct_Named_Weighted_List_WS(void* self,const void* name); // 0x14054da90
void* Construct_Locomotor_State_Enum_WS(); // 0x1405e2e30
bool Can_Build_Type_WS(void* self,void* type,std::uint8_t enforce,std::uint32_t* reason,std::int64_t* limit); // 0x140288d70
void Update_Light_Loop_WS(void* self); // 0x140305c40
void Attach_Revealed_Unit_WS(void* self,void* object); // 0x140430f30
bool Update_Movement_Collision_WS(void* self); // 0x140682170
void Load_Terrain_Effectiveness_WS(); // 0x1405f3160
void* GUI_Component_Play_Anim_WS(void*,void*,void*); // 0x1406a7d70
std::uintptr_t Update_Ability_Widget_WS(void*); // 0x1403e8890
std::uint32_t Load_Goal_Functions_WS(void*,std::uint8_t); // 0x1405e6190
std::uintptr_t Apply_Graphics_Options_WS(); // 0x140080950
void Close_Story_Dialog_WS(); // 0x140107900
float Compute_Formation_Delays_WS(void*,void*); // 0x140411c40
void Build_Formation_Neighbors_WS(void*); // 0x1404149b0
std::uint8_t Evaluate_Normalized_By_Type_WS(void*,void*,double*); // 0x14065b000
void Apply_Invulnerability_WS(void*,void*); // 0x1404cc010
void* Evaluate_In_Galactic_Context_WS(void*,void*,void*); // 0x14069e1b0
bool Find_Object_Path_WS(void*,const void*,void*); // 0x1403f0010
void Update_Ability_Buttons_WS(void*,std::int32_t,std::int32_t,std::uint32_t,float,float,std::uint8_t,std::uint8_t); // 0x14030e660
// Return false before changing any slot if the gesture cannot be resolved.
bool Try_Drop_Fleet_Unit_WS(void* bar,void* target,void* item,void* group,bool clear_item);
void Drop_Fleet_Unit_WS(void*,void*,void*,void*); // 0x1403d0790
}
