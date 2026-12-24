#pragma once
#include "game/statics/msvc_stl.hpp"
namespace engine::graphics {
struct Surface_FX_Record {
 game_stl::String Particle,Sound,Decal,Track,LeftBone,RightBone;
 float Damage,Defense,FOWRange,FireRange;game_stl::String StatusIcon;
 float Speed,TerrainDamage,TerrainDelay,MinimumEnergy;
 std::uint8_t AttachToMesh,Padding101[7];
};
struct Surface_FX_Definition {Surface_FX_Record Records[18];std::int32_t Trigger;std::uint8_t Padding1294[4];};
struct Surface_FX_Manager {
 std::uint8_t Loaded,Padding[7];game_stl::String Filename;std::uint64_t Timestamp;Surface_FX_Definition** Entries;
};
static_assert(sizeof(Surface_FX_Record)==0x108 && offsetof(Surface_FX_Record,StatusIcon)==0xd0);
static_assert(sizeof(Surface_FX_Definition)==0x1298 && offsetof(Surface_FX_Definition,Trigger)==0x1290);
static_assert(sizeof(Surface_FX_Manager)==0x38 && offsetof(Surface_FX_Manager,Entries)==0x30);
void Construct_Surface_FX_Manager(Surface_FX_Manager&) noexcept;
void Clear_Surface_FX_Manager(Surface_FX_Manager&) noexcept;
void Destroy_Surface_FX_Manager(Surface_FX_Manager&) noexcept;
Surface_FX_Manager& Surface_FX_Database();
std::int32_t Initialize_Surface_FX_Database();
void Shutdown_Surface_FX_Database() noexcept;
std::uint64_t Surface_FX_Slot_Count(const Surface_FX_Manager&) noexcept;
Surface_FX_Definition* Find_Surface_FX(Surface_FX_Manager&,std::int32_t) noexcept;
void Parse_Surface_FX(void*,void*);
std::int32_t Surface_FX_Parse_Depth() noexcept;
const Surface_FX_Record* Surface_FX_Parse_Record() noexcept;
bool Load_Surface_FX(Surface_FX_Manager&,const game_stl::String&,bool reload);
// Runtime records borrow definitions. Reload preserves definition addresses;
// normal replacement and Clear require runtime records to be destroyed first.
void* Create_Surface_FX_Runtime(Surface_FX_Manager&,std::int32_t);
std::uint64_t Emit_Surface_FX(Surface_FX_Manager&,std::int32_t,const void*,std::uint32_t);
std::uint64_t Emit_Surface_FX_Impact(Surface_FX_Manager&,std::int32_t,const void*);
}
