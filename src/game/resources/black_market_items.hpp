#pragma once
#include "game/foundation/named_reference_registry.hpp"
namespace engine::resources {
inline constexpr char Black_Market_Filename[]="BlackMarketItems.xml";
struct Black_Market_Item {
 void* Table;game_stl::String Name;float Uncommon_Multiplier;std::uint32_t Padding2c;
 foundation::Named_Reference Faction;std::int32_t Tech_Level;std::uint32_t Padding5c;
 DynamicVectorClass<game_stl::String> Ability_Names;DynamicVectorClass<std::uint32_t> Ability_Hashes;
 std::int32_t Base_Cost;std::uint32_t Padding94;game_stl::String Icon;
 std::uint32_t Name_CRC,Paddingbc;game_stl::String Localized_Name,Localized_Description;
 DynamicVectorClass<game_stl::String> Unit_Names;std::int32_t Tutorial_Tech_Level,Tutorial_Base_Cost;
};
using Black_Market_List=DynamicVectorClass<Black_Market_Item*>;
static_assert(sizeof(Black_Market_Item)==0x120&&offsetof(Black_Market_Item,Faction)==0x30&&offsetof(Black_Market_Item,Tech_Level)==0x58);
static_assert(offsetof(Black_Market_Item,Ability_Names)==0x60&&offsetof(Black_Market_Item,Ability_Hashes)==0x78&&offsetof(Black_Market_Item,Base_Cost)==0x90);
static_assert(offsetof(Black_Market_Item,Icon)==0x98&&offsetof(Black_Market_Item,Name_CRC)==0xb8&&offsetof(Black_Market_Item,Unit_Names)==0x100&&offsetof(Black_Market_Item,Tutorial_Tech_Level)==0x118);
Black_Market_List& Black_Market_Items();
void Construct_Black_Market_List(Black_Market_List&);
void Clear_Black_Market_Items(Black_Market_List&);
void Destroy_Black_Market_List(Black_Market_List&);
void Shutdown_Black_Market_Items();
void* Construct_Black_Market_Item(void*,void* cursor);
void Destroy_Black_Market_Item(void*);
void* Delete_Black_Market_Item(void*,std::uint32_t flags);
void Parse_Black_Market_Item(void*,void* cursor);
int Black_Market_Parse_Depth() noexcept;
bool Load_Black_Market_Items(Black_Market_List&,const game_stl::String&);
// Reuses the recovered AX first-match key lookup; indexed access remains unchecked.
void* Find_Black_Market_Item(Black_Market_List&,std::uint32_t key);
void* Black_Market_Item_At(void*,std::int32_t index);
}
