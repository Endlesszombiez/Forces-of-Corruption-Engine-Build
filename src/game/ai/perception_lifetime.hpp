#pragma once
#include "game/foundation/identity_map.hpp"
#include "game/statics/msvc_stl.hpp"
namespace engine::ai {
struct Flag_Node {Flag_Node* Next;Flag_Node* Previous;std::uint64_t Key;game_stl::String Name;std::uint8_t Value;};
struct Flag_Map {std::uint16_t Traits;std::uint8_t Padding[2];float Load;Flag_Node* Head;std::uint64_t Size;game_stl::Vector<Flag_Node*> Buckets;std::uint64_t Mask,Count;};
struct Perception {std::uint8_t Base[0x38];foundation::IdentityMap Evaluators;Flag_Map Flags;game_stl::Vector<std::uint8_t[0x30]> Names;};
struct Space_Perception {Perception Base;void* Listener_Table;void* Chain;game_stl::Vector<void*> Objects;};
static_assert(sizeof(Space_Perception)==0xf8 && offsetof(Space_Perception,Listener_Table)==0xd0 && offsetof(Space_Perception,Chain)==0xd8 && offsetof(Space_Perception,Objects)==0xe0);
struct Galactic_Shared {std::int32_t Users;game_stl::Vector<void*> Active,Inactive;};
static_assert(sizeof(Flag_Node)==0x40 && sizeof(Flag_Map)==0x40 && sizeof(Perception)==0xd0);
Galactic_Shared& Galactic_Perception_Shared() noexcept;
void Release_Galactic_Vector(bool active);
void Destroy_Travel_Weights(void*);
void Install_Tactical_Manager_Table(void*);
void Install_Serviced_Table(void*);
void Install_Perception_Table(void*,bool galactic=false);
void* New_Tactical_Manager(void* player);
bool Is_Space_Perception(void*);
void Install_Space_Perception_Tables(void*);
void* Construct_Land_Perception(void*,void*);
void* Delete_Land_Perception(void*,unsigned);
void* Construct_Space_Perception(void*,void*);
void* Delete_Space_Perception(void*,unsigned);
void* Construct_Perception(void*,void*);
void Destroy_Perception(void*);
void* Delete_Perception(void*,unsigned);
void* Delete_Galactic_Perception(void*,unsigned);
void* Delete_Serviced_System(void*,unsigned);
}
