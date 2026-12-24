#pragma once
#include "game/statics/msvc_stl.hpp"
#include <cstddef>
#include <cstdint>
namespace engine::graphics {
struct Radar_Event {
 game_stl::String Name;std::uint32_t Hash,Pad24;
 game_stl::String Model;void* Resource;float Scale,Duration;
 std::uint8_t Single,Persistent,Pad5a[6];
};
struct Radar_Node {
 Radar_Node *Left,*Parent,*Right;std::uint8_t Color,Nil,Pad1a[6];
 std::uint32_t Hash,Pad24;Radar_Event* Value;
};
struct Radar_Manager {
 void* Minimap;std::int32_t Mode;std::uint32_t Colors[19];
 std::uint32_t *Palette,*Palettes;void* Reference;std::uint32_t State;
 float SpaceBounds[4];std::uint32_t Pad84;
 game_stl::String SpaceTexture;void* SpaceResource;float SpaceFowColor[4];std::uint32_t Padc0;
 float AsteroidColor[4],AsteroidBorderColor[4],LandBounds[4];std::uint32_t Padf4;
 game_stl::String LandTexture;void* LandResource;float LandFowColor[4];std::uint32_t Pad130;std::int32_t Index;
 void* Scene;Radar_Node* Head;std::uint64_t Count;
 std::uint8_t Camera[0x308];game_stl::String ScratchName;std::uint32_t ScratchHash,Pad47c;
 game_stl::String ScratchModel;void* ScratchResource;float ScratchScale,ScratchDuration;
 std::uint8_t ScratchSingle,ScratchPersistent,Pad4b2[6];Radar_Event* Current;
 game_stl::Vector<void*> Entries;float ScratchColor[4];std::uint32_t State4e8;
 std::uint8_t Enabled,Loaded,Pad4ee[2];game_stl::String Filename;
 std::uint64_t Timestamp;std::uint32_t State518;std::uint8_t Active,UseEvents,Pad51e[2];
};
static_assert(sizeof(Radar_Event)==0x60 && sizeof(Radar_Node)==0x30 && sizeof(Radar_Manager)==0x520);
static_assert(offsetof(Radar_Manager,Palettes)==0x60 && offsetof(Radar_Manager,Scene)==0x138 && offsetof(Radar_Manager,Head)==0x140);
static_assert(offsetof(Radar_Manager,Camera)==0x150 && offsetof(Radar_Manager,ScratchName)==0x458 && offsetof(Radar_Manager,Current)==0x4b8);
static_assert(offsetof(Radar_Manager,Entries)==0x4c0 && offsetof(Radar_Manager,Loaded)==0x4ed && offsetof(Radar_Manager,Filename)==0x4f0);
// Process-owned mutable minimap fraction; original static initializer is 1.0f.
// Kept outside database reset/destruction, matching the independent image cell.
float& Minimap_Visible_Fraction() noexcept;
Radar_Manager& Radar_Database();
std::int32_t Initialize_Radar_Database();
void Shutdown_Radar_Database();
bool Load_Radar_Database(Radar_Manager&,const game_stl::String&,bool reuse);
template<class T,std::size_t Offset=0>T* Radar_Field(){static_assert(Offset<sizeof(Radar_Manager));return reinterpret_cast<T*>(reinterpret_cast<std::uint8_t*>(&Radar_Database())+Offset);}
void Parse_Radar_Database(Radar_Manager&,void* cursor);
std::int32_t Radar_Parse_Depth() noexcept;
void Construct_Radar_Manager(Radar_Manager&);
void Reset_Radar_Manager(Radar_Manager&,bool preserve);
void Destroy_Radar_Manager(Radar_Manager&);
// A failed release leaves the object owned and attached for a later retry.
void Destroy_Radar_Event(Radar_Event*&);
}
