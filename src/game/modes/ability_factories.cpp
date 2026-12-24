#include "ability_factories.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ng/leaf_api_ng.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/foundation/thread_text.hpp"
#include "game/core/debug.hpp"
#include <cctype>
namespace engine::modes {
namespace {
struct Owner {
 foundation::UInt32PointerMap Map{};
 Owner(){foundation::Initialize_UInt32_Pointer_Map(&Map);}
 ~Owner(){foundation::Destroy_UInt32_Pointer_Map(&Map);}
};
Owner& Registry(){static Owner owner;return owner;}
const Ability_Factory_Definition definitions[]={
 {"Absorb_Blaster_Ability",0x14068a020},
 {"Arc_Sweep_Attack_Ability",0x14068a050},
 {"Base_Destruction_Ability",0x14068a0b0},
 {"Base_Power_Ability",0x14068a0e0},
 {"Battlefield_Modifier_Ability",0x14068a110},
 {"Bounty_On_Faction_Ability",0x14068a1d0},
 {"Cable_Ability",0x14068a230},
 {"Cancel_Special_Ability",0x14068a260},
 {"Combat_Bonus_Ability",0x14068a2c0},
 {"Concentrate_Fire_Attack_Ability",0x14068a2f0},
 {"Corruption_Ability",0x14068a380},
 {"Corrupt_Planet_Ability",0x14068a320},
 {"Demolition_Ability",0x14068a3b0},
 {"Detect_Hero_Ability",0x14068a3e0},
 {"Earthquake_Attack_Ability",0x14068a440},
 {"Eat_Attack_Ability",0x14068a470},
 {"Eliminate_Hero_Ability",0x14068a4a0},
 {"Enable_Radar_Ability",0x14068a500},
 {"Enable_Ability",0x14068a4d0},
 {"Energy_Weapon_Attack_Ability",0x14068a530},
 {"Enhance_Defense_Ability",0x14068a560},
 {"Find_Weakness_Ability",0x14068a590},
 {"Force_Healing_Ability",0x14068a620},
 {"Force_Lightning_Ability",0x14068a650},
 {"Force_Telekinesis_Ability",0x14068a6b0},
 {"Force_Whirlwind_Ability",0x14068a6e0},
 {"Galactic_Sabotage_Ability",0x14068a710},
 {"Galactic_Stealth_Ability",0x14068a740},
 {"Galaxy_Wide_Upgrade_Ability",0x14068a770},
 {"Garrison_Upgrade_Ability",0x14068a7a0},
 {"Generic_Attack_Ability",0x14068a7d0},
 {"Grenade_Attack_Ability",0x14068a800},
 {"Hack_Ability",0x14068a830},
 {"Hero_Assassin_Ability",0x14068a890},
 {"Hero_Protection_Ability",0x14068a8c0},
 {"Income_Stream_Ability",0x14068a8f0},
 {"Income_Stream_Mod_Ability",0x14068a920},
 {"Ion_Cannon_Shot_Attack_Ability",0x14068a980},
 {"Lucky_Shot_Attack_Ability",0x14068aa10},
 {"Maximum_Firepower_Attack_Ability",0x14068aa40},
 {"Neutralize_Hero_Ability",0x14068aaa0},
 {"Personal_Flame_Thrower_Ability",0x14068ab00},
 {"Planet_Destruction_Ability",0x14068ab30},
 {"Planet_Income_Bonus_Ability",0x14068ab60},
 {"Planet_Income_Gambling_Ability",0x14068ab90},
 {"Political_Control_Bonus_Ability",0x14068abc0},
 {"Political_Control_Protection_Ability",0x14068abf0},
 {"Political_Transition_Bonus_Ability",0x14068ac20},
 {"Redirect_Blaster_Ability",0x14068acb0},
 {"Reduce_Production_Price_Ability",0x14068ace0},
 {"Reduce_Production_Time_Ability",0x14068ad10},
 {"Reduce_Technology_Price_Ability",0x14068ad40},
 {"Remove_Corruption_Ability",0x14068ada0},
 {"Repair_Ability",0x14068add0},
 {"Retreat_Prevention_Ability",0x14068ae00},
 {"Retreat_Protection_Ability",0x14068ae30},
 {"Sabotage_Political_Control_Ability",0x14068ae90},
 {"Siphon_Credits_Ability",0x14068af20},
 {"Slicer_Ability",0x14068af50},
 {"Starbase_Upgrade_Ability",0x14068b010},
 {"System_Spy_Ability",0x14068b100},
 {"Tractor_Beam_Attack_Ability",0x14068b160},
 {"Vehicle_Thief_Ability",0x14068b190},
 {"Weatherproof_Ability",0x14068b1c0},
 {"Attack_Action",0x14068a080},
 {"Move_Action",0x14068aa70},
 {"Special_Ability_Action",0x14068afb0},
 {"Unit_Ability",0x14068afe0},
 {"Stealth_Ability",0x14068b040},
 {"Black_Market_Ability",0x14068a170},
 {"Stun_Ability",0x14068b070},
 {"Radioactive_Contaminate_Ability",0x14068ac80},
 {"Berserker_Ability",0x14068a140},
 {"Force_Sight_Ability",0x14068a680},
 {"Saber_Throw_Ability",0x14068ae60},
 {"Force_Cloak_Ability",0x14068a5c0},
 {"Super_Laser_Ability",0x14068b0d0},
 {"Laser_Defense_Ability",0x14068a9b0},
 {"Force_Confuse_Ability",0x14068a5f0},
 {"Leech_Shields_Ability",0x14068a9e0},
 {"Tactical_Bribe_Ability",0x14068b130},
 {"Cluster_Bomb_Ability",0x14068a290},
 {"Hack_Super_Weapon_Ability",0x14068a860},
 {"Sensor_Jamming_Ability",0x14068aec0},
 {"Remote_Bomb_Ability",0x14068ad70},
 {"Infection_Ability",0x14068a950},
 {"Proximity_Mines_Ability",0x14068ac50},
 {"Drain_Life_Ability",0x14068a410},
 {"Blast_Ability",0x14068a1a0},
 {"Buzz_Droids_Ability",0x14068a200},
 {"Shield_Flare_Ability",0x14068aef0},
 {"Summon_Ability",0x14068b0a0},
 {"Corrupt_Systems_Ability",0x14068a350},
 {"Spawn_Ability",0x14068af80},
 {"Permanent_Weapon_Swap_Ability",0x14068aad0},
};
struct Text {
 game_stl::String Value;
 explicit Text(const game_stl::String& input){game_stl::Construct_Empty(&Value);try{leaf::Assign_String_TA(&Value,input.c_str(),input.Size);}catch(...){game_stl::Tidy(&Value);throw;}}
 explicit Text(const char* input){game_stl::Construct_Empty(&Value);try{leaf::Assign_String_TA(&Value,input,std::char_traits<char>::length(input));}catch(...){game_stl::Tidy(&Value);throw;}}
 ~Text(){game_stl::Tidy(&Value);}
};
std::uint32_t Key(const game_stl::String& input){Text copy(input);auto* chars=copy.Value.Capacity>=16?copy.Value.Pointer:copy.Value.Buffer;for(std::uint64_t i=0;i<copy.Value.Size;++i)chars[i]=static_cast<char>(std::toupper(static_cast<unsigned char>(chars[i])));return leaf::crc32_bytes_Entry(chars,static_cast<std::uint32_t>(copy.Value.Size),0);}
void Insert(foundation::UInt32PointerMap& map,const game_stl::String& name,std::uint64_t factory){const auto key=Key(name);foundation::UInt32PointerResult result{};leaf::Insert_Unsigned_Default_Qword_NG(&map,&result,&key);result.Node->Value=factory;}
}
std::span<const Ability_Factory_Definition> Ability_Factory_Definitions() noexcept{return definitions;}
foundation::UInt32PointerMap* Ability_Factories(){return &Registry().Map;}
int Initialize_Ability_Factories(){Ability_Factories();return 0;}
void Destroy_Ability_Factories() noexcept{foundation::Clear_UInt32_Pointer_Map(&Registry().Map);}
void Register_Ability_Factory(const game_stl::String& name,std::uint64_t factory){Insert(*Ability_Factories(),name,factory);}
void Register_Ability_Factories(){
 auto& live=*Ability_Factories();if(live.Count)return;
 Owner staged;
 for(const auto& entry:definitions){Text name(entry.Name);Insert(staged.Map,name.Value,reinterpret_cast<std::uint64_t>(Existing_Ability_Factory(entry.Identity)));}
 std::swap(live,staged.Map);
}
void* Create_Named_Ability(const game_stl::String& name,void* context){
 if(!name.Size)return nullptr;
 auto* map=Ability_Factories();if(!map->Count)Register_Ability_Factories();
 auto* node=foundation::Find_UInt32_Pointer_Map(map,Key(name));
 if(!node){Debug_Printf("Unknown ability type '%s'\n",name.c_str());return nullptr;}
 if(!node->Value)return nullptr;
 // The existing wrappers take no arguments; native scratch registers were unused.
 auto* object=reinterpret_cast<Ability_Factory>(node->Value)();
 if(object&&context){try{(*static_cast<void(***)(void*,void*)>(object))[1](object,context);}catch(...){(*static_cast<void*(***)(void*,std::uint32_t)>(object))[0](object,1);throw;}}
 return object;
}
}
