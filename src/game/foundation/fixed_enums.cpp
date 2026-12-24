#include "core/hook.hpp"
#include "game/leaf/leaf_uv/leaf_api_uv.hpp"
#include "game/leaf/leaf_ti/leaf_api_ti.hpp"
#include "game/leaf/leaf_xs/leaf_api_xs.hpp"
#include "fixed_enums.hpp"
#include "enum_conversion.hpp"
#include "game/leaf/leaf_vu/leaf_api_vu.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include <array>
#include <span>
#include <cstring>
#include <memory>
#include <stdexcept>
extern "C" void Visibility_Qword_Boundary(void*,void*,std::int64_t*);
REIMPL_REPLACE(0x1405114f0,Visibility_Qword_Boundary);
namespace leaf_ds {std::uintptr_t DynamicBitfieldConversionClass_Forward_Then_Return(void*,std::uintptr_t,std::uintptr_t);}
namespace foundation {
namespace {
struct Text {game_stl::String Value;explicit Text(const char* text){game_stl::Construct_Empty(&Value);leaf::Assign_String_TA(&Value,text,std::strlen(text));}~Text(){game_stl::Tidy(&Value);}};
struct Free_Enum {void operator()(void* p)const{if(p)Destroy_UInt_Enum(p,1);}};
struct Definition {const char* Name;std::int32_t First;std::span<const char* const> Values;const std::int32_t* IDs=nullptr;};
const char* const sellable[]={"Sellable_Default","Sellable_Always","Sellable_Never"};
const char* const queues[]={"Land","Space","Tactical_Units","Tactical_Upgrades"};
const char* const activation[]={"Global_Automatic","Combat_Automatic","Galactic_Automatic","Space_Automatic","Ground_Automatic","Ground_Activated","Hero_Detected","Combat_Imminent","Special_Attack","Take_Damage","User_Input","Skirmish_Automatic"};
const char* const environments[]={"Temperate","Arctic","Desert","Forest","Swamp","Volcanic","Urban","Space"};
const char* const victory[]={"Galactic_All_Planets_Controlled","Galactic_Opponent_Controls_No_Planets","Galactic_Credits_Accrued","Galactic_Super_Weapon_Destruction","Galactic_Percentage_Control","Galactic_Conquer_Enemy_Homeworld_And_Leader","Galactic_Super_Weapon_Destroys_Last_Enemy_Planet","Galactic_Super_Weapon_Kills_Enemy_Leader","Galactic_Kill_Enemy_Leader","Galactic_Control_Named_Planets","Galactic_Cycles_Elapsed","SUB_TACTICAL_ALL_ENEMY_UNITS_DESTROYED","SUB_TACTICAL_ALL_CAPABLE_ENEMY_UNITS_RETREATED","SUB_TACTICAL_LAND_ALL_ROGUE_FACTION_BASE_COMPONENTS_DESTROYED","SUB_TACTICAL_LAND_ALL_ENEMY_BASE_COMPONENTS_DESTROYED","SUB_TACTICAL_SPACE_ENEMY_STARBASE_DESTROYED","SUB_TACTICAL_STORY_MODE_TRIGGERED_VICTORY","SUB_TACTICAL_ENEMY_LEADER","SKIRMISH_ALL_ENEMY_UNITS_DESTROYED","SKIRMISH_ALL_ENEMY_BASE_COMPONENTS_DESTROYED","SKIRMISH_ENEMY_COMMAND_HQ_DESTROYED","SKIRMISH_CONTROL_POINT_DOMINATION","SKIRMISH_SPACE_ENEMY_STARBASE_DESTROYED"};
const char* const damage[]={"Damage_Debug_Chear","Damage_Normal","Damage_Force_Whirlwind","Damage_Force_Telekinesis","Damage_Force_Lightning","Damage_Force_Corruption","Damage_Hard_Point_Self_Destruct","Damage_Fire","Damage_Cable_Attack","Damage_Explosion","Damage_Asteroid","Damage_Cable_Attack_Deployed","Damage_Normal_Deployed","Damage_Vehicle_Thief","Damage_Crush","Damage_Eat","Damage_Redirected","Damage_Wampa","Damage_Infection","Damage_Remote_Bomb","Damage_Drain_Life"};
const std::int32_t damage_ids[]={0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,18,20,21,22};
const char* const hardpoint[]={"Engine","Shield_Generator","Gravity_Well","Fighter_Bay","Tractor_Beam","Weapon_Laser","Weapon_Missile","Weapon_Torpedo","Weapon_Ion_Cannon","Weapon_Mass_Driver","Weapon_Special","Dummy_Art"};
const std::int32_t hardpoint_ids[]={0,1,2,3,4,5,6,7,8,9,10,12};
const char* const move_action[]={"Invalid","Move_To_Target","Move_Past_Target","Dodge_Shot_From_Target"};
const char* const alignment[]={"Light","Neutral","Dark"};
const char* const occupation[]={"None","1x1"};
const std::int32_t occupation_ids[]={-1,0};
const char* const difficulty[]={"Easy","Normal","Hard"};
const char* const visibility[]={"Planet_Ownership","Starbase_Level","Ground_Base_Level","Credit_Income","Fleet_Presence","Num_Fleets","Fleet_Contents","Num_Ground_Companies","Ground_Company_Contents","Special_Structures","Political_Control","Political_Control_Breakdown","Object_Under_Production","Enemy_Minor_Stealth_Heroes","Enemy_Major_Stealth_Heroes","Credit_Income_Breakdown","Most_Powerful_Ship","Force_Sensitive_Heroes","Super_Weapons","Evil_Default","Good_Default","Planet_Owner","Maximum"};
const std::int32_t visibility_ids[]={1,2,4,8,16,32,64,128,256,512,1024,2048,4096,8192,16384,32768,65536,131072,262144,0,17,0x9fff,-1};
// The native assembly slot1 preserves the exact incoming caller-home DWORD.
// Bitfields retain mask parsing and bit decomposition in the other slots.
void* bitfield_table[]={reinterpret_cast<void*>(Destroy_UInt_Enum),reinterpret_cast<void*>(Visibility_Qword_Boundary),reinterpret_cast<void*>(leaf_ds::DynamicBitfieldConversionClass_Forward_Then_Return),reinterpret_cast<void*>(leaf::Get_Named_Integer_XS),reinterpret_cast<void*>(leaf::Parse_Enum_Mask_UV),reinterpret_cast<void*>(leaf::Format_Flag_Names_TI)};
const char* const subgame_modes[]={"Galactic","Land","Space"};
const char* const goal_applications[]={"Friendly","Enemy","Neutral","Contested","Global","Friendly_Unit","Enemy_Unit","Friendly_Structure","Enemy_Structure","Tactical_Location","Friendly_Build_Pad","Enemy_Build_Pad","Friendly_Cash_Point","Enemy_Cash_Point","Friendly_Reinforcement_Point","Enemy_Reinforcement_Point"};
const std::int32_t goal_application_ids[]={1,2,4,8,16,32,64,128,256,512,1024,2048,4096,8192,16384,32768};
const char* const goal_states[]={"Inactive","Active","Executing","Finished"};
const char* const cell_passability[]={"Invalid","None","Clear","Steep","Obstacle","RebelWall","EmpireWall","Water","Shield","InfantryOnly","Impassable"};
const std::int32_t cell_passability_ids[]={-1,0,1,2,4,8,16,32,64,128,256};
const char* const space_collision[]={"None","Moving","Static","Asteroid","Ion_Storm","Nebula","All"};
const std::int32_t space_collision_ids[]={0,1,2,4,8,16,63};
const char* const reachability[]={"Friendly_only","Enemy_destination","Enemy_undefended","Single_Hop_Disconnected","Any","No_Threat","Low_Threat","Medium_Threat","High_Threat","Any_Threat","Friendly_Ignore_Threat"};
const std::int32_t reachability_ids[]={0,2,3,4,5,6,7,8,9,10,1};
const char* const model_animation[]={
 "Idle", // 0
 "Space Idle", // 1
 "Move", // 2
 "Turn Left", // 3
 "Turn Right", // 4
 "Attack", // 5
 "Attack Idle", // 6
 "Die", // 7
 "Rotate", // 8
 "Special A", // 9
 "Special B", // 10
 "Special C", // 11
 "Transition To Left Turn", // 12
 "Transition From Left Turn", // 13
 "Transition To Right Turn", // 14
 "Transition From Right Turn", // 15
 "Transition To Move", // 16
 "Transition From Move 0", // 17
 "Transition From Move 40", // 18
 "Transition From Move 80", // 19
 "Transition From Move 120", // 20
 "Turn Left Half", // 21
 "Turn Left Quarter", // 22
 "Turn Right Half", // 23
 "Turn Right Quarter", // 24
 "Deploy", // 25
 "Undeploy", // 26
 "Cinematic", // 27
 "Block_Blaster", // 28
 "Redirect_Blaster", // 29
 "Idle_Blockblaster", // 30
 "FW_Attack", // 31
 "FW_Die", // 32
 "FTK_Attack", // 33
 "FTK_Hold", // 34
 "FTK_Release", // 35
 "FTK_Die", // 36
 "FB_Attack", // 37
 "FB_Hold", // 38
 "FB_Release", // 39
 "FL_Attack", // 40
 "FL_Die", // 41
 "Force_Run", // 42
 "Land", // 43
 "Takeoff", // 44
 "Flame_Attack", // 45
 "Demolition", // 46
 "Bombtoss", // 47
 "Jump", // 48
 "FlyIdle", // 49
 "FlyLand", // 50
 "FlyLandIdle", // 51
 "FlyLandDrop", // 52
 "HC_WIN", // 53
 "HC_LOSE", // 54
 "HC_DRAW", // 55
 "SHIELD_ON", // 56
 "SHIELD_OFF", // 57
 "CA_Die", // 58
 "Deployed_CA_Die", // 59
 "Deployed_Die", // 60
 "FIRE_MOVE", // 61
 "Fire_Die", // 62
 "Pound_Attack", // 63
 "Eat_Attack", // 64
 "Eaten_Die", // 65
 "Move by walking", // 66
 "Move while crouched", // 67
 "Structure Open", // 68
 "Structure Hold", // 69
 "Structure Close", // 70
 "Idle Crouch", // 71
 "Turn Left Crouch", // 72
 "Turn Right Crouch", // 73
 "Build", // 74
 "Transition_Ownership", // 75
 "Self_Destruct", // 76
 "Attention", // 77
 "Celebrate", // 78
 "Flinch_Left", // 79
 "Flinch_Right", // 80
 "Flinch_Front", // 81
 "Flinch_Back", // 82
 "Attack_Flinch_Left", // 83
 "Attack_Flinch_Right", // 84
 "Attack_Flinch_Front", // 85
 "Attack_Flinch_Back", // 86
 "Talk", // 87
 "Talk_Gesture", // 88
 "Talk_Question", // 89
 "Choke", // 92
 "Choke_Die", // 93
 "Deploy Troopers", // 94
 "Rope Slide", // 95
 "Rope Land", // 96
 "Drop Rope", // 97
 "Lift Rope", // 98
 "Alarm", // 99
 "Warning", // 100
 "Crushed", // 101
 "Power_Down", // 102
 "Power_Up", // 103
 "SpinMove", // 104
 "Force_Revel_Begin", // 105
 "Force_Revel_Loop", // 106
 "Force_Revel_End", // 107
 "Saber_Throw", // 108
 "Saber_Control", // 109
 "Saber_Catch", // 110
 "SwordSpin", // 111
 "Contaminate_Attack", // 112
 "Contaminate_Loop", // 113
 "Contaminate_Release", // 114
 "Deployed_Walk", // 115
 "Pad_Build", // 116
 "Pad_Sell", // 117
 "Heal", // 118
};
const std::int32_t model_animation_ids[]={0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40,41,42,43,44,45,46,47,48,49,50,51,52,53,54,55,56,57,58,59,60,61,62,63,64,65,66,67,68,69,70,71,72,73,74,75,76,77,78,79,80,81,82,83,84,85,86,87,88,89,92,93,94,95,96,97,98,99,100,101,102,103,104,105,106,107,108,109,110,111,112,113,114,115,116,117,118};
const char* const locomotor_state[]={
 "None", // 0
 "Fly Towards Target", // 1
 "Fly Turning Left", // 2
 "Fly Turning Right", // 3
 "Fly Exit Hyperspace", // 4
 "Fly Start Hyperspace", // 5
 "Fly stopping", // 6
 "Fly stopped", // 7
 "Move follow leader", // 8
 "Hover Moving", // 12
 "Hover Stopping", // 13
 "Hover Stopped", // 14
 "Walk Start Turn", // 15
 "Walk Turning", // 16
 "Walk End Turn", // 17
 "Walk Start Move", // 18
 "Walk Moving", // 19
 "Walk End Move", // 20
 "Pre Stopped", // 21
 "Walk Stopped", // 22
 "Walk Stop For Turn", // 23
 "Deploying", // 24
 "Deployed", // 25
 "Undeploying", // 26
 "Fighter_Moving", // 27
 "Fighter_Idle", // 28
 "Fighter_Idle_Combat", // 29
 "Fighter_Directed_Combat", // 30
 "Fighter_Dead_Stop", // 31
 "Bike_Turning_In_Place", // 32
 "Bike_Start_Move", // 33
 "Bike_Moving", // 34
 "Bike_End_Move", // 35
 "Bike_Pre_Stopped", // 36
 "Bike_Stopped", // 37
 "Land_Fly_Circling", // 38
 "Land_Fly_No_Path", // 39
 "Fly Hyperspace Away", // 40
 "Walk Recovery Turning", // 41
 "Walk Recovery Moving", // 42
};
const std::int32_t locomotor_state_ids[]={0,1,2,3,4,5,6,7,8,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40,41,42};
const char* const formation_formup_wait[]={"WaitForAll","WaitForFront","WaitNone"};
const char* const unit_ability[]={
 "DEFEND", // 1
 "DEPLOY", // 2
 "INTERDICT", // 3
 "HARASS", // 4
 "BARRAGE", // 5
 "HUNT", // 6
 "FORCE_TELEKINESIS", // 13
 "FORCE_WHIRLWIND", // 14
 "FORCE_LIGHTNING", // 15
 "FLAME_THROWER", // 16
 "JET_PACK", // 17
 "CAPTURE_VEHICLE", // 18
 "TARGETED_INVULNERABILITY", // 19
 "TARGETED_HACK", // 20
 "TARGETED_REPAIR", // 21
 "STICKY_BOMB", // 22
 "AREA_EFFECT_STUN", // 23
 "AREA_EFFECT_HEAL", // 24
 "AREA_EFFECT_CONVERT", // 25
 "DISTRACT", // 26
 "SPREAD_OUT", // 7
 "AFTERBURNER", // 8
 "TURBO", // 9
 "LURE", // 10
 "ROCKET_ATTACK", // 11
 "AVOID_DANGER", // 12
 "CABLE_ATTACK", // 27
 "FOW_REVEAL_PING", // 28
 "POWER_TO_WEAPONS", // 29
 "TRACTOR_BEAM", // 30
 "ENERGY_WEAPON", // 31
 "MISSILE_SHIELD", // 32
 "INVULNERABILITY", // 33
 "LUCKY_SHOT", // 34
 "HARMONIC_BOMB", // 35
 "UNTARGETED_STICKY_BOMB", // 36
 "CONCENTRATE_FIRE", // 37
 "DEPLOY_TROOPERS", // 38
 "SELF_DESTRUCT", // 39
 "REPLENISH_WINGMEN", // 44
 "SPRINT", // 40
 "WEAKEN_ENEMY", // 42
 "ION_CANNON_SHOT", // 41
 "SPOILER_LOCK", // 43
 "MAXIMUM_FIREPOWER", // 45
 "EJECT_VEHICLE_THIEF", // 46
 "FIRE_LOBBING_SUPERWEAPON", // 47
 "STEALTH", // 48
 "STUN", // 49
 "RADIOACTIVE_CONTAMINATE", // 50
 "BERSERKER", // 51
 "FORCE_SIGHT", // 52
 "SABER_THROW", // 53
 "FORCE_CLOAK", // 54
 "SUPER_LASER", // 55
 "LASER_DEFENSE", // 56
 "FORCE_CONFUSE", // 57
 "LEECH_SHIELDS", // 58
 "TACTICAL_BRIBE", // 59
 "SWAP_WEAPONS", // 60
 "CLUSTER_BOMB", // 61
 "FULL_SALVO", // 62
 "SENSOR_JAMMING", // 63
 "PLACE_REMOTE_BOMB", // 64
 "DETONATE_REMOTE_BOMB", // 65
 "INFECTION", // 66
 "PROXIMITY_MINES", // 67
 "STIM_PACK", // 68
 "DRAIN_LIFE", // 69
 "BLAST", // 70
 "BUZZ_DROIDS", // 71
 "SHIELD_FLARE", // 72
 "SUMMON", // 73
 "CORRUPT_SYSTEMS", // 74
 "DEPLOY_SQUAD", // 75
};
const std::int32_t unit_ability_ids[]={1,2,3,4,5,6,13,14,15,16,17,18,19,20,21,22,23,24,25,26,7,8,9,10,11,12,27,28,29,30,31,32,33,34,35,36,37,38,39,44,40,42,41,43,45,46,47,48,49,50,51,52,53,54,55,56,57,58,59,60,61,62,63,64,65,66,67,68,69,70,71,72,73,74,75};
const char* const space_layer[]={"None","Capital","Frigate","Corvette","StaticObject","Land","SuperCapital"};
const std::int32_t space_layer_ids[]={0,1,2,4,8,16,32};
const char* const light_effect[]={"None","Color_Flash","Linear_Pulse","Smooth_Pulse","Two_Way_Pulse","Continuous_Smooth_Pulse"};
const char* const unit_collision[]={"None","Landing Transport","Build Pad","Low Obstacle","Medium Obstacle","High Obstacle","Infantry","Bike","Vehicle","Large Vehicle","Giant Vehicle"};
const char* const formation_grouping[]={"Solo","SameOrder","Standard"};
const char* const action_relevance[]={"Constant","Distance_From_Target_Curve","Health_Percentage_Curve","Distance_From_Target_Curve_Times_Health_Percentage_Curve"};
const char* const clash_type[]={"Melee_Duel","Action_Driven"};
const char* const edge_annotation[]={"None","Dynamic Obstacle Front","Dynamic Obstacle Back","Dynamic Obstacle Side"};
const char* const arrangement[]={"None","Rows","Dartboard"};
const char* const emitter_type[]={"Engines","Turbo_Engines","Ion_Stun","Missile_Shield","Sprint_Ability_Effect","Power_To_Weapons_Effect"};
const std::int32_t emitter_ids[]={0,1,2,7,4,5};
const char* const corruption_type[]={"Corruption_None","Corruption_Intimidation","Corruption_Piracy","Corruption_Kidnapping","Corruption_Racketeering","Corruption_Corrupt_Militia","Corruption_Bribery","Corruption_Black_Market","Corruption_Bonded_Citizens"};
const Definition definitions[]={ {"SellableType",0,sellable},{"ProductionQueueType",0,queues},{"AbilityActivationType",1,activation},{"MapEnvironmentType",0,environments},{"VictoryType",0,victory},{"DamageType",0,damage,damage_ids},{"HardPointType",0,hardpoint,hardpoint_ids},{"MoveActionType",0,move_action},{"ForceAlignmentType",0,alignment},{"UnitOccupationType",0,occupation,occupation_ids},{"DifficultyLevelType",0,difficulty},{"VisibilityLevelType",0,visibility,visibility_ids},{"SubGameModeType",0,subgame_modes},{"AIGoalApplicationType",0,goal_applications,goal_application_ids},{"InstantiatedGoalStateType",0,goal_states},{"CellPassabilityType",0,cell_passability,cell_passability_ids},{"SpaceCollisionType",0,space_collision,space_collision_ids},{"AIGoalReachabilityType",0,reachability,reachability_ids},{"ModelAnimType",0,model_animation,model_animation_ids},{"LocomotorStateType",0,locomotor_state,locomotor_state_ids},{"FormationFormupWaitType",0,formation_formup_wait},{"UnitAbilityType",1,unit_ability,unit_ability_ids},{"SpaceLayerType",0,space_layer,space_layer_ids},{"LightEffectType",0,light_effect},{"UnitCollisionClassType",-1,unit_collision},{"FormationGroupingType",0,formation_grouping},{"ActionRelevanceType",0,action_relevance},{"ClashType",0,clash_type},{"EdgeAnnotationType",0,edge_annotation},{"ContainerArrangementType",-1,arrangement},{"ModelEmitterType",0,emitter_type,emitter_ids},{"CorruptionType",-1,corruption_type} };
struct Owner {std::array<void*,static_cast<unsigned>(Fixed_Enum::Count)> Slots{};Owner(){Initialize_Conversion_Names();}~Owner(){for(auto* value:Slots)if(value)Destroy_UInt_Enum(value,1);}};
Owner& State(){static Owner owner;return owner;}
}
void* Create_Fixed_Enum(Fixed_Enum kind){
 const auto& definition=definitions[static_cast<unsigned>(kind)];Text name(definition.Name);auto* raw=Allocate(sizeof(UInt_Enum));
 try{Construct_UInt_Enum(raw,&name.Value);}catch(...){Deallocate(raw);throw;}
 std::unique_ptr<void,Free_Enum> result(raw);unsigned index=0;
 for(auto* value:definition.Values){Text text(value);auto id=definition.IDs?definition.IDs[index]:definition.First+static_cast<std::int32_t>(index);++index;if(!leaf::Register_Enum_Name_VU(raw,id,&text.Value))throw std::logic_error("Duplicate fixed enum entry");}
 if(kind==Fixed_Enum::Visibility||kind==Fixed_Enum::Goal_Application||kind==Fixed_Enum::Cell_Passability||kind==Fixed_Enum::Space_Collision||kind==Fixed_Enum::Space_Layer)*static_cast<void***>(raw)=bitfield_table;
 return result.release();
}
void*& Fixed_Enum_Slot(Fixed_Enum kind){return State().Slots[static_cast<unsigned>(kind)];}
bool Initialize_Fixed_Enum(Fixed_Enum kind){auto& slot=Fixed_Enum_Slot(kind);if(!slot)slot=Create_Fixed_Enum(kind);return true;}
void Destroy_Fixed_Enum(Fixed_Enum kind){auto& slot=Fixed_Enum_Slot(kind);auto* value=slot;slot=nullptr;if(value)Destroy_UInt_Enum(value,1);}
void Destroy_Fixed_Enums(){for(unsigned i=0;i<static_cast<unsigned>(Fixed_Enum::Count);++i)Destroy_Fixed_Enum(static_cast<Fixed_Enum>(i));}
}
