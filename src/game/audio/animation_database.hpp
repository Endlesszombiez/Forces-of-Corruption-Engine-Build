#pragma once
#include "game/statics/msvc_stl.hpp"
#include <cstdint>
namespace audio {
struct SoundManagerStorage;
struct Animation_Record {std::uint32_t Kind;float Frame;std::int32_t Bone;std::uint32_t Padding;game_stl::String Name;std::uint64_t Sound;};
struct Animation_Node {Animation_Node* Left;Animation_Node* Parent;Animation_Node* Right;std::uint8_t Color,Nil,Padding[6];std::uint32_t Key,Padding24;game_stl::Vector<Animation_Record> Records;};
struct Animation_Mapper {std::uint8_t Loaded=0,Padding[7]{};game_stl::String Filename{};std::uint64_t Timestamp=0;Animation_Node* Head=nullptr;std::uint64_t Count=0;};
static_assert(sizeof(Animation_Record)==0x38 && offsetof(Animation_Record,Name)==0x10 && sizeof(Animation_Node)==0x40 && offsetof(Animation_Node,Records)==0x28);
static_assert(sizeof(Animation_Mapper)==0x40 && offsetof(Animation_Mapper,Filename)==8 && offsetof(Animation_Mapper,Head)==0x30);
Animation_Mapper& Animation_Database();std::int32_t Initialize_Animation_Database();void Shutdown_Animation_Database() noexcept;
void Construct_Animation_Mapper(Animation_Mapper&);void Clear_Animation_Mapper(Animation_Mapper&) noexcept;void Destroy_Animation_Mapper(Animation_Mapper&) noexcept;
bool Load_Animation_Database(Animation_Mapper&,const game_stl::String&,std::uint8_t incremental);
void Destroy_Animation_Records(void*) noexcept;void Destroy_Animation_Range(void*,std::uint8_t*,std::uint8_t*) noexcept;
void Erase_Animation_Tree(void*,void*,void*) noexcept;
void Clear_Animation_SFX_Borrows(const SoundManagerStorage&) noexcept;
template<class T,std::size_t Offset=0>T* Animation_Field(){static_assert(Offset<sizeof(Animation_Mapper));return reinterpret_cast<T*>(reinterpret_cast<std::uint8_t*>(&Animation_Database())+Offset);}
}
