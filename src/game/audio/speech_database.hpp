#pragma once
#include "game/statics/msvc_stl.hpp"
#include "game/foundation/uint32_pointer_map.hpp"
#include "game/foundation/owned_trivial_vector.hpp"
namespace audio {
struct Speech_Event {
 game_stl::String Name;std::uint32_t Crc,Padding24;
 game_stl::Vector<game_stl::String> Text,Files;std::uint8_t Volume,Padding59[7];
};
struct Speech_Queued {Speech_Event* Event;std::uint8_t Playing,Padding[3];std::uint32_t Language;std::int64_t Handle;};
struct Speech_Manager {
 std::uint8_t Enabled=0,Padding[3]{};std::uint32_t State=0;
 foundation::UInt32PointerMap Map{};game_stl::Vector<Speech_Event*> Events{};game_stl::Vector<Speech_Queued*> Queue{};
 foundation::OwnedTrivialVector<void*> Callbacks;
};
static_assert(sizeof(Speech_Event)==0x60 && offsetof(Speech_Event,Text)==0x28 && offsetof(Speech_Event,Files)==0x40);
static_assert(sizeof(Speech_Queued)==0x18 && sizeof(Speech_Manager)==0x90 && offsetof(Speech_Manager,Callbacks)==0x78);
Speech_Manager& Speech_Database();std::int32_t Initialize_Speech_Database();void Shutdown_Speech_Database();
void Construct_Speech_Manager(Speech_Manager&);void Reset_Speech_Manager(Speech_Manager&,bool clearCallbacks=false,bool notify=true);void Destroy_Speech_Manager(Speech_Manager&);
void Construct_Speech_Event(Speech_Event&,void*);void Destroy_Speech_Event(Speech_Event&) noexcept;void Parse_Speech_Event(Speech_Event&,void*);std::int32_t Speech_Parse_Depth() noexcept;
bool Load_Speech_Database(Speech_Manager&,const game_stl::String&);Speech_Event* Find_Speech_Event(Speech_Manager&,const game_stl::String&);
bool Queue_Speech(Speech_Manager&,Speech_Event*);void Clear_Speech_Queue(Speech_Manager&,std::uint8_t notify);
void Invalidate_Speech_Borrowers(Speech_Event*) noexcept;
void Dispatch_Speech_Callbacks(Speech_Manager&,Speech_Event*,bool guarded);
// Completion flag shared by speech callbacks, story sequences and dialog close.
std::uint8_t& Speech_Completion_Flag() noexcept;
std::uint8_t& Speech_Dispatch_Flag() noexcept;
void Destroy_Speech_Callbacks(void*);void* Delete_Speech_Callbacks(void*,std::uint32_t);
// Coherent storage for the conversation's borrowed event and native state.
struct Speech_Conversation {std::uint32_t Index=0,Padding=0;void* Event=nullptr;std::uint16_t Flags=0;};
void Reset_Speech_Conversation();
const char* const* Speech_Conversation_Names() noexcept;
Speech_Conversation& Speech_Conversation_State() noexcept;std::int32_t& Speech_Conversation_Phase() noexcept;
template<class T,std::size_t Offset=0>T* Speech_Field(){static_assert(Offset<sizeof(Speech_Manager));return reinterpret_cast<T*>(reinterpret_cast<std::uint8_t*>(&Speech_Database())+Offset);}
template<class T,std::size_t Offset=0>T* Speech_Conversation_Field()noexcept{static_assert(Offset<sizeof(Speech_Conversation));return reinterpret_cast<T*>(reinterpret_cast<std::uint8_t*>(&Speech_Conversation_State())+Offset);}
}
