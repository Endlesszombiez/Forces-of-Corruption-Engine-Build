#pragma once
#include "game/statics/msvc_stl.hpp"
namespace engine::steam {
struct Lobby_Descriptor {
    std::uint64_t Lobby,Owner;
    game_stl::String Text[5];
    std::uint32_t Fields[7];
    std::uint8_t Flag,Padding[3];
};
static_assert(sizeof(Lobby_Descriptor)==0xd0 && offsetof(Lobby_Descriptor,Text)==0x10);
static_assert(offsetof(Lobby_Descriptor,Fields)==0xb0 && offsetof(Lobby_Descriptor,Flag)==0xcc);
using Lobby_Descriptors=game_stl::Vector<Lobby_Descriptor>;
void Initialize_Descriptor(Lobby_Descriptor&) noexcept;
void Destroy_Descriptor(Lobby_Descriptor&) noexcept;
void Copy_Construct_Descriptor(Lobby_Descriptor&,const Lobby_Descriptor&);
void Move_Assign_Descriptor(Lobby_Descriptor&,Lobby_Descriptor&) noexcept;
Lobby_Descriptor* Move_Construct_Descriptors(Lobby_Descriptor*,Lobby_Descriptor*,Lobby_Descriptor*) noexcept;
Lobby_Descriptor* Insert_Descriptor(Lobby_Descriptors&,Lobby_Descriptor*,const Lobby_Descriptor&);
void Append_Descriptor(Lobby_Descriptors&,const Lobby_Descriptor&);
void Clear_Descriptors(Lobby_Descriptors&) noexcept;
void Destroy_Descriptors(void*) noexcept;
struct Lobby_Message {
    std::uint32_t Kind,Padding;
    game_stl::String Text;
    std::uint64_t Value,Identity;
};
static_assert(sizeof(Lobby_Message)==0x38 && offsetof(Lobby_Message,Text)==8 && offsetof(Lobby_Message,Value)==0x28);
struct Message_Queue {
    void* Proxy;
    Lobby_Message** Map;
    std::uint64_t Capacity,Offset,Size;
};
static_assert(sizeof(Message_Queue)==0x28 && offsetof(Message_Queue,Map)==8 && offsetof(Message_Queue,Size)==0x20);
// Shared map growth accesses only the first0x20 bytes, including non-message deques.
void Grow_Deque_Map(void*,std::uint64_t requested);
void Append_Message(Message_Queue&,const Lobby_Message&);
void Pop_Message_Front(Message_Queue&) noexcept;
void Clear_Messages(void*) noexcept;
}
