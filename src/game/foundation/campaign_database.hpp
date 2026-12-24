#pragma once
#include "game/statics/msvc_stl.hpp"
namespace engine::resources {
struct Campaign_Links {Campaign_Links *Left,*Parent,*Right;std::uint8_t Color,Is_Nil,Padding[6];};
static_assert(sizeof(Campaign_Links)==0x20&&offsetof(Campaign_Links,Is_Nil)==0x19);
struct Campaign_Tree {Campaign_Links* Head;std::uint64_t Size;};
struct Campaign_File_Node {Campaign_Links Links;std::uint32_t CRC,Padding;game_stl::String Filename;std::uint64_t Timestamp;};
struct Campaign_Object_Node {Campaign_Links Links;std::uint32_t CRC,Padding;void* Value;};
struct Campaign_Database {std::uint8_t Ready,Padding[7];Campaign_Tree Objects;game_stl::String Filename;Campaign_Tree Files;};
static_assert(sizeof(Campaign_Tree)==0x10&&offsetof(Campaign_Tree,Size)==8);
static_assert(sizeof(Campaign_File_Node)==0x50&&offsetof(Campaign_File_Node,CRC)==0x20&&offsetof(Campaign_File_Node,Filename)==0x28&&offsetof(Campaign_File_Node,Timestamp)==0x48);
static_assert(sizeof(Campaign_Object_Node)==0x30&&offsetof(Campaign_Object_Node,CRC)==0x20&&offsetof(Campaign_Object_Node,Value)==0x28);
static_assert(sizeof(Campaign_Database)==0x48&&offsetof(Campaign_Database,Ready)==0&&offsetof(Campaign_Database,Objects)==8&&offsetof(Campaign_Database,Filename)==0x18&&offsetof(Campaign_Database,Files)==0x38);
void Construct_Campaign_Database(Campaign_Database&);
// Also reclaims unpublished partial loads; the legacy Ready-gated clear remains separate.
void Clear_Campaign_Database(Campaign_Database&) noexcept;
// Original shutdown contract: clear only when Ready is exactly 1.
void Clear_Ready_Campaign_Database(Campaign_Database&);
void Destroy_Campaign_Database(Campaign_Database&) noexcept;
Campaign_Database* Campaigns();
void Destroy_Campaigns() noexcept;
inline constexpr char Campaign_Manifest[]=".\\Data\\XML\\CampaignFiles.xml";
inline constexpr char Campaign_Root[]=".\\Data\\XML\\";
}
