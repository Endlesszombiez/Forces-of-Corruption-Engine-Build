#pragma once
#include <cstdint>
#include <string>
namespace leaf {
void Remove_Indexed_Goal_Object_CX(void* self,void* target);
void Notify_Active_Goal_CX(void* self);
void* Copy_Goal_Record_Range_CX(void* allocator,const void* first,const void* last,void* output);
void Queue_Goal_Pointer_CX(void* self,void* value);
bool Is_Enabled_Unblocked_Goal_CX(void* self,std::uint64_t key);
bool Add_Goal_Value_CX(void* self,std::uint64_t first,std::uint64_t second,float delta);
void Decrement_Blocked_Goal_CX(void* self,std::uint64_t key);
bool Validate_Probability_Pair_CX(const void* self);
bool Can_Target_Infection_CX(const void* source,void* target,std::uint64_t mask);
void Close_Cable_Lua_Controller_CX(void*,void* self);
void* Resolve_Cable_Object_CX(void* self,void* source);
void Append_Garrison_Pointer_CX(void* self,void* value);
void* Construct_Absorb_Blaster_CX(void* self); //0x1406ee780
void* Construct_Arc_Sweep_Attack_CX(void* self); //0x1406eeae0
void* Construct_Base_Destruction_CX(void* self); //0x1406ef7b0
void* Construct_Battlefield_Modifier_CX(void* self); //0x1406f01a0
void* Construct_Bounty_On_Faction_CX(void* self); //0x1406f19b0
void* Construct_Combat_Bonus_CX(void* self); //0x1406f4140
void* Construct_Concentrate_Fire_Attack_CX(void* self); //0x1406f52c0
void* Construct_Corrupt_Planet_CX(void* self); //0x1406f6080
void* Construct_Detect_Hero_CX(void* self); //0x1406f6ab0
void* Construct_Earthquake_Attack_CX(void* self); //0x1406f7170
void* Construct_Enable_Ability_CX(void* self); //0x1406f8e50
void* Construct_Enable_Radar_CX(void* self); //0x1406f94a0
void* Construct_Enhance_Defense_CX(void* self); //0x1406fa860
void* Construct_Find_Weakness_CX(void* self); //0x1406fb0e0
void* Construct_Force_Telekinesis_CX(void* self); //0x1406fe0e0
void* Construct_Galactic_Stealth_CX(void* self); //0x1406ff1b0
void* Construct_Hero_Assassin_CX(void* self); //0x1407021f0
void* Construct_Hero_Protection_CX(void* self); //0x140703090
void* Construct_Income_Stream_CX(void* self); //0x1407037d0
void Increment_Blocked_Goal_CX(void* self,std::uint64_t key);
void Resize_Goal_Records_CX(void* self,std::uint64_t size);
void Apply_Force_Healing_CX(void* self,void* object);
void* Construct_Squadron_Combatant_CX(void* self,void* object);
void* Construct_Company_Combatant_CX(void* self,void* object);
void* Construct_Eat_Attack_CX(void* self);
void* Construct_Force_Whirlwind_CX(void* self);
void* Construct_Cable_Attack_CX(void* self);
void* Construct_Force_Lightning_CX(void* self);
void* Construct_Energy_Weapon_Attack_CX(void* self);
float Query_Goal_Record_Weight_CX(const void* self,std::uint32_t key); //0x140612ee0 additional helper
bool Spawn_Infection_Effect_CX(void* self,void* object,void* context);
bool Spawn_Grenade_Effect_CX(void* self,void* object,void* context);
void Update_AI_Plan_Ranges_CX(void* self); //0x1406c5de0
std::uint32_t Refresh_AI_Plan_Activation_CX(void* self); //0x1406c4a50
std::uint32_t Load_AI_Personality_Properties_CX(void* self,void* cursor); //0x1406cc2e0
bool Remove_Find_Weakness_Modifiers_CX(void* self,void* object,std::int32_t player); //0x1406faf60
std::uint8_t Remove_Bounty_Faction_Modifiers_CX(void* self,void* object,std::int32_t player); //0x1406f20b0
void* Construct_Infection_CX(void* self);
void* Construct_Demolition_CX(void* self);
void* Construct_Force_Healing_CX(void* self);
void* Construct_Galaxy_Wide_Upgrade_CX(void* self);
void* Construct_Garrison_Upgrade_CX(void* self);
void* Construct_Generic_Attack_CX(void* self);
void* Construct_Grenade_Attack_CX(void* self);
void* Construct_Hack_CX(void* self);
void* Create_Space_Location_Evaluator_CX(void* source);
void* Create_Space_Unit_Evaluator_CX(void* source);
void* Create_Space_Player_Evaluator_CX(void* source);
void* Create_Land_Player_Evaluator_CX(void* source);
void* Create_Land_Location_Evaluator_CX(void* source);
void* Create_Space_Player_Evaluator_For_Target_CX(void* target,void* player);
void* Create_Land_Player_Evaluator_For_Target_CX(void* target,void* player);
void* Create_Unbound_Land_Unit_CX(void* owner);
void* Create_Land_Unit_Evaluator_CX(void* object,void* target);
void* Choose_Random_Eligible_Target_CX(void* self,void* candidates); //0x1407025d0
void* Create_Planet_Enemy_Force_Evaluator_CX(void* object);
void* Create_Planet_Friendly_Force_Evaluator_CX(void* object);
void* Create_Root_Lookup_By_Name_CX(const std::string* name);
void* Create_Root_Lookup_By_Index_CX(std::int32_t index);
void* Create_Game_Force_Evaluator_CX(std::int32_t first,std::int32_t second);
void* Construct_Fogged_Planet_Force_Evaluator_CX(void*,void*,std::uint32_t,void*,const std::uint32_t*,std::uint32_t); //0x1406d83c0
void Destroy_Space_Location_Evaluator_CX(void* self); //0x1406d1b60
void* Construct_Base_Combatant_CX(void* self,void* object,std::uint8_t mode); //0x1406cb700
void Destroy_AI_Goal_System_CX(void* self); //0x1406c7a30
void Build_Category_Diagnostic_Children_CX(void* self); //0x1406c8510
void* Create_Hint_Evaluator_CX(const std::string* name,void* input); //0x1406deb90
}
