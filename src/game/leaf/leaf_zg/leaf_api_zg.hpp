#pragma once
#include <cstdint>
namespace leaf {
void Rebuild_Objective_Panel_ZG(void* self,std::uint8_t sound); // 0x1402fdef0
void Evaluate_Plan_Attack_Abilities_ZG(void* self,void* context); // 0x140726710
void Award_Destroyed_Object_Bounty_ZG(void* object); // 0x140392600
void Add_Localized_Screen_Text_ZG(void* self,const char* key,float duration,void* type,std::uint8_t hidden,const float* color,std::uint8_t gated); // 0x1402dff30
void Build_Corruption_Requirement_ZG(void* self,void* widget); // 0x1402eedc0
void Build_Mission_Description_ZG(void* self); // 0x1402f37d0
std::int32_t Reset_D3D_Device_ZG(); // 0x140179dc0
void Update_GUI_Elements_ZG(void* self,float delta); // 0x140301750
std::uintptr_t Post_Load_Object_ZG(void* self,std::uint8_t mode); // 0x1403a0930
void Remove_Type_From_Command_ZG(void* self,void* type); // 0x1405fdd90
void* Copy_Terrain_Track_Descriptor_ZG(void* self,const void* source); // 0x1405eb1e0
std::uint32_t Update_Fogged_Behavior_ZG(void* self,void* object,std::int32_t frame); // 0x14053ddc0
std::uintptr_t Reset_Command_Widget_ZG(void* self); // 0x14030a8b0
void Update_Selected_Sell_Button_ZG(void* widget); // 0x140347170
std::uint8_t Save_Script_Member_ZG(void* self,void* script,void* writer); // 0x1406d0530
void Spawn_Named_Panel_Model_ZG(void* self,const void* name,const float* position); // 0x140355b80
std::uint32_t Complete_Retreat_ZG(void* self); // 0x140340750
void Set_Hierarchy_Particle_Transition_ZG(void* self,const char* prefix,float value,float duration); // 0x140266630
void Create_Localized_Type_Labels_ZG(void* self,void* type,std::uint8_t alternate); // 0x1402de200
std::uint8_t Save_Evaluator_Map_ZG(void* self,void* writer,std::uint8_t mode); // 0x14064ee60
}
