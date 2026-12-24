#pragma once
#include "game/statics/msvc_stl.hpp"
#include "game/foundation/campaign_vectors.hpp"
namespace engine::resources {
struct Campaign_Vector {void* Vtable;void* Data;std::uint64_t CountAndCapacity;};
static_assert(offsetof(Campaign_Vector,Vtable)==0);
static_assert(offsetof(Campaign_Vector,Data)==8);
static_assert(offsetof(Campaign_Vector,CountAndCapacity)==0x10);
static_assert(sizeof(Campaign_Vector)==0x18);
// CampaignDataClass: constructor stores; DynamicVector RTTI checked at each vtable.
#pragma pack(push, 4)
struct Campaign_Record {
    game_stl::String Name;std::uint32_t Id,DefaultValue;game_stl::String Description,UnusedText,MapName,CampaignName,StoryName;
    std::uint8_t Initialized,Flag1,Flag2,Flag3;float Scale;std::uint32_t Zero;float Range;
    Campaign_Vector Overrides[3];std::uint8_t NameReferences[0x20];game_stl::Vector<game_stl::String> Strings;game_stl::Vector<void*> Objects;
    Campaign_Vector Routes,StartingForces,AdditionalForces,NameOverrides,PlayerOverrides;
    game_stl::String Key;std::uint32_t Crc;std::uint8_t Gap20c[4];std::uint64_t Zeros210[3];
    std::uint8_t Enabled;std::uint8_t Gap229[3];std::uint32_t Mode;std::uint64_t Limit;std::uint32_t Credits;std::uint8_t Gap23c[4];
    game_stl::String Text;std::uint8_t Flag260;std::uint8_t Gap261[7];std::uint64_t Zeros268[3];
    std::uint32_t Value280;float Multiplier284;std::uint32_t Value288;std::uint8_t Gap28c[4];std::uint64_t Zeros290[12];
    std::uint32_t Value2f0;float Multiplier2f4;std::uint32_t Value2f8;std::uint8_t Gap2fc[4];std::uint64_t Zeros300[9];
    Campaign_Vector StringVector;std::uint64_t Zeros360[3];std::uint8_t Flag378,Flag379,Flag37a;std::uint8_t Tail37b[5];
};
#pragma pack(pop)
static_assert(offsetof(Campaign_Record,Name)==0x0);
static_assert(offsetof(Campaign_Record,Id)==0x20);
static_assert(offsetof(Campaign_Record,DefaultValue)==0x24);
static_assert(offsetof(Campaign_Record,Description)==0x28);
static_assert(offsetof(Campaign_Record,UnusedText)==0x48);
static_assert(offsetof(Campaign_Record,MapName)==0x68);
static_assert(offsetof(Campaign_Record,CampaignName)==0x88);
static_assert(offsetof(Campaign_Record,StoryName)==0xa8);
static_assert(offsetof(Campaign_Record,Initialized)==0xc8);
static_assert(offsetof(Campaign_Record,Flag1)==0xc9);
static_assert(offsetof(Campaign_Record,Flag2)==0xca);
static_assert(offsetof(Campaign_Record,Flag3)==0xcb);
static_assert(offsetof(Campaign_Record,Scale)==0xcc);
static_assert(offsetof(Campaign_Record,Zero)==0xd0);
static_assert(offsetof(Campaign_Record,Range)==0xd4);
static_assert(offsetof(Campaign_Record,Overrides)==0xd8);
static_assert(offsetof(Campaign_Record,NameReferences)==0x120);
static_assert(offsetof(Campaign_Record,Strings)==0x140);
static_assert(offsetof(Campaign_Record,Objects)==0x158);
static_assert(offsetof(Campaign_Record,Routes)==0x170);
static_assert(offsetof(Campaign_Record,StartingForces)==0x188);
static_assert(offsetof(Campaign_Record,AdditionalForces)==0x1a0);
static_assert(offsetof(Campaign_Record,NameOverrides)==0x1b8);
static_assert(offsetof(Campaign_Record,PlayerOverrides)==0x1d0);
static_assert(offsetof(Campaign_Record,Key)==0x1e8);
static_assert(offsetof(Campaign_Record,Crc)==0x208);
static_assert(offsetof(Campaign_Record,Zeros210)==0x210);
static_assert(offsetof(Campaign_Record,Enabled)==0x228);
static_assert(offsetof(Campaign_Record,Mode)==0x22c);
static_assert(offsetof(Campaign_Record,Limit)==0x230);
static_assert(offsetof(Campaign_Record,Credits)==0x238);
static_assert(offsetof(Campaign_Record,Text)==0x240);
static_assert(offsetof(Campaign_Record,Flag260)==0x260);
static_assert(offsetof(Campaign_Record,Zeros268)==0x268);
static_assert(offsetof(Campaign_Record,Value280)==0x280);
static_assert(offsetof(Campaign_Record,Multiplier284)==0x284);
static_assert(offsetof(Campaign_Record,Value288)==0x288);
static_assert(offsetof(Campaign_Record,Zeros290)==0x290);
static_assert(offsetof(Campaign_Record,Value2f0)==0x2f0);
static_assert(offsetof(Campaign_Record,Multiplier2f4)==0x2f4);
static_assert(offsetof(Campaign_Record,Value2f8)==0x2f8);
static_assert(offsetof(Campaign_Record,Zeros300)==0x300);
static_assert(offsetof(Campaign_Record,StringVector)==0x348);
static_assert(offsetof(Campaign_Record,Zeros360)==0x360);
static_assert(offsetof(Campaign_Record,Flag378)==0x378);
static_assert(offsetof(Campaign_Record,Flag379)==0x379);
static_assert(offsetof(Campaign_Record,Flag37a)==0x37a);
static_assert(sizeof(Campaign_Record)==0x380);
std::int32_t Campaign_Parse_Depth() noexcept;
}
