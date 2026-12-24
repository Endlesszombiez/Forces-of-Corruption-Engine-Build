#pragma once
#include "game/foundation/uint32_pointer_map.hpp"
#include "game/foundation/string_container_cleanup.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/io/dynamic_vector.hpp"
namespace audio {
struct SoundFileTree {foundation::StringTreeLinks* Head;std::uint64_t Count;};
struct SoundFileList {game_stl::ListNode* Head;std::uint64_t Count;};
struct SFXIdentifiers {std::uint32_t Playback;std::int32_t Event;};
struct SoundManagerStorage {
    std::uint8_t Enabled,Pad1[3];std::uint32_t Counter;union {std::uint64_t Epoch;SFXIdentifiers Ids;};
    foundation::UInt32PointerMap Resources;
    game_stl::Vector<void*> Definitions;
    DynamicVectorClass<void*> Active;
    std::uint32_t Flags;std::int32_t Indices[4];
    std::uint8_t Flag,Pad95[3];float Gain;std::uint8_t Pad9c[4];
    game_stl::String Name;game_stl::Vector<unsigned char> Pending;
    SoundFileTree Files;SoundFileList FileList;
};
static_assert(sizeof(SoundManagerStorage)==0xf8);
static_assert(offsetof(SoundManagerStorage,Resources)==0x10 && offsetof(SoundManagerStorage,Definitions)==0x50);
static_assert(offsetof(SoundManagerStorage,Active)==0x68 && offsetof(SoundManagerStorage,Flags)==0x80);
static_assert(offsetof(SoundManagerStorage,Flag)==0x94 && offsetof(SoundManagerStorage,Gain)==0x98);
static_assert(offsetof(SoundManagerStorage,Name)==0xa0 && offsetof(SoundManagerStorage,Pending)==0xc0);
static_assert(offsetof(SoundManagerStorage,Files)==0xd8 && offsetof(SoundManagerStorage,FileList)==0xe8);
}
namespace audio {
void Initialize_Sound_Manager_Storage(void* manager);
void Destroy_Sound_Manager_Storage(void* manager) noexcept;
void Bind_Active_Sound_Array(void* array) noexcept;
void Destroy_Active_Sound_Array(void* array) noexcept;
void* Delete_Active_Sound_Array(void* array,std::uint32_t flags) noexcept;
}
namespace leaf_ha {void Reset_Object_D4CF0(void* manager);}
