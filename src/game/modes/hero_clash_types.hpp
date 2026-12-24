#pragma once
#include "game/statics/msvc_stl.hpp"
#include "game/foundation/name_references.hpp"
#include "game/foundation/named_reference_registry.hpp"
#include "game/foundation/string_container_cleanup.hpp"
namespace engine::modes {
struct Hero_Clash_Type {
 game_stl::String Name;std::uint32_t Tag,ClashType;float Range;std::uint32_t Pad2c;
 game_stl::Vector<void*> Items;foundation::Name_Reference_Vector Involved;
 std::uint8_t PlayConversation,Pad69[3];float CombatDistance,DamageAmount,DamagePercentage,FirstChance,SecondChance,FirstMultiplier,SecondMultiplier;
 foundation::Name_Reference FirstHero;std::int32_t FirstAnimations[4];foundation::Name_Reference SecondHero;std::int32_t SecondAnimations[4];
 foundation::Named_Reference FirstSpeech,SecondSpeech;game_stl::Vector<void*> Actions;
};
struct Hero_Clash_Tag {foundation::StringTreeLinks Links;std::uint32_t Key,Pad24;game_stl::String Name;};
struct Hero_Clash_Registry {foundation::StringTreeLinks* Head;std::uint64_t Size;game_stl::Vector<Hero_Clash_Type*> Types;std::int32_t Depth;std::uint32_t Padding;};
static_assert(sizeof(Hero_Clash_Type)==0x130&&offsetof(Hero_Clash_Type,Actions)==0x118&&offsetof(Hero_Clash_Type,FirstSpeech)==0xc8);
static_assert(sizeof(Hero_Clash_Tag)==0x48&&offsetof(Hero_Clash_Registry,Depth)==0x28);
Hero_Clash_Registry* Hero_Clash_Types();
int Initialize_Hero_Clash_Types();
void Clear_Hero_Clash_Types();
void Destroy_Hero_Clash_Types();
void Destroy_Hero_Clash_Type(Hero_Clash_Type&);
void Parse_Hero_Clash_Type(Hero_Clash_Type&,void* cursor);
bool Load_Hero_Clash_Types(const char* filename);
}
