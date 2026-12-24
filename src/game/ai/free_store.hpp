#pragma once
#include "game/statics/msvc_stl.hpp"
#include "game/render/multi_linked_list_member.hpp"
namespace engine::ai {
enum class Free_Store_Kind { Base, Space, Land, Galactic };
struct Free_Store_Record {game_stl::Vector<void*> References;void* Context;};
struct Free_Store_Hash {
 std::uint8_t Flag,Padding[3];float Load;game_stl::ListNode* Head;std::uint64_t Size;
 game_stl::Vector<std::uint64_t> Buckets;std::uint64_t Mask,Count;
};
struct Free_Store {
 const void* Table;std::uint32_t References;std::uint8_t PaddingC[4];void* Members;void* Context;std::uint32_t Type;std::uint8_t Padding24[4];
 const void* Listener;MultiLinkedListNode* Chain;void* Owner;Free_Store_Hash* Index;std::uint8_t Flag,Padding49[7];
 game_stl::Vector<void*> Contexts;game_stl::Vector<Free_Store_Record> Records;void* Script;
 game_stl::Vector<void*> Pending;Free_Store_Hash FirstMap,SecondMap;game_stl::Vector<void*> Tail;
};
static_assert(sizeof(Free_Store_Record)==0x20&&sizeof(Free_Store_Hash)==0x40&&sizeof(Free_Store)==0x138);
static_assert(offsetof(Free_Store,Listener)==0x28&&offsetof(Free_Store,Owner)==0x38&&offsetof(Free_Store,Index)==0x40);
static_assert(offsetof(Free_Store,Contexts)==0x50&&offsetof(Free_Store,Records)==0x68&&offsetof(Free_Store,Script)==0x80);
static_assert(offsetof(Free_Store,Pending)==0x88&&offsetof(Free_Store,FirstMap)==0xa0&&offsetof(Free_Store,SecondMap)==0xe0&&offsetof(Free_Store,Tail)==0x120);
void Install_Free_Store_Tables(void*,Free_Store_Kind);
const void* Free_Store_Type(Free_Store_Kind) noexcept;
void* Construct_Free_Store(void*,void*,std::uint8_t);
void* Construct_Galactic_Free_Store(void*,void*);
const void* Galactic_Free_Store_Type(void*) noexcept;
void* Destroy_Free_Store(void*);
void* Delete_Free_Store(void*,std::uint32_t);
}
