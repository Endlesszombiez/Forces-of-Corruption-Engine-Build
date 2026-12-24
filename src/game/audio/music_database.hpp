#pragma once
#include "game/statics/msvc_stl.hpp"
#include "game/foundation/uint32_pointer_map.hpp"
#include <cstddef>
namespace audio {
struct Music_Event {
 game_stl::String Name;game_stl::Vector<game_stl::String> Files;std::int32_t Index;
 std::uint8_t Volume,Loop,InternalLoop,Padding;float FadeIn,FadeOut;
};
struct Music_Playback {
 Music_Event* Event;std::uint32_t Started,State,Updated,StreamId;std::int32_t Track;std::uint32_t Padding;
 Music_Event* Previous;std::int32_t PreviousKind;std::uint32_t Padding2c;
};
struct Music_Manager {
 std::uint8_t Enabled,Padding[3];std::int32_t Paused;std::uint32_t NextId;std::int32_t Kind;
 foundation::UInt32PointerMap Map;game_stl::Vector<Music_Event*> Events;game_stl::Vector<Music_Playback*> Playbacks;
 std::uint8_t Suspended,Pad81[7];game_stl::Vector<std::uint32_t> State;
};
static_assert(sizeof(Music_Event)==0x48 && sizeof(Music_Playback)==0x30 && sizeof(Music_Manager)==0xa0);
static_assert(offsetof(Music_Manager,Map)==0x10 && offsetof(Music_Manager,Events)==0x50 && offsetof(Music_Manager,Playbacks)==0x68 && offsetof(Music_Manager,State)==0x88);
Music_Manager& Music_Database();
std::int32_t Initialize_Music_Database();void Shutdown_Music_Database();std::int32_t Clear_Primary_Music_Playback();
void Construct_Music_Manager(Music_Manager&);void Reset_Music_Manager(Music_Manager&);void Destroy_Music_Manager(Music_Manager&);
void Clear_Music_Playback(Music_Manager&,bool closeStreams);
void Construct_Music_Event(Music_Event&,void* cursor,std::int32_t index);void Destroy_Music_Event(Music_Event&) noexcept;
void Parse_Music_Event(Music_Event&,void* cursor);std::int32_t Music_Parse_Depth() noexcept;
bool Load_Music_Database(Music_Manager&,const game_stl::String&);
Music_Event* Find_Music_Event(Music_Manager&,const game_stl::String&);
void* Find_Music_Event_Text(void*,const std::string&);
void Invalidate_Music_Borrowers(Music_Event*) noexcept;
void*& Saved_Music_Event() noexcept;std::int32_t& Saved_Music_Kind() noexcept;
template<class T,std::size_t Offset=0>T* Music_Field(){static_assert(Offset<sizeof(Music_Manager));return reinterpret_cast<T*>(reinterpret_cast<std::uint8_t*>(&Music_Database())+Offset);}
template<class T>T* Saved_Music_Event_Field(){static_assert(sizeof(T)==sizeof(void*));return reinterpret_cast<T*>(&Saved_Music_Event());}
template<class T>T* Saved_Music_Kind_Field(){static_assert(sizeof(T)==4);return reinterpret_cast<T*>(&Saved_Music_Kind());}
}
