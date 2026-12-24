#pragma once
#include "game/statics/msvc_stl.hpp"
#include <type_traits>
namespace engine::resources {struct Movie_Database;}
namespace engine::video {
// Native authored lookup key; its movie definition and media remain external.
inline constexpr char kLightLoopMovie[]="Light_Loop";
struct Node {Node* Next;Node* Prev;void* Object;};
struct Playback_State {
 void* File;void* Handle;
 std::uint8_t Loop,Timed_Text,Suppress_Append,Suspend_Gameplay;
 std::uint32_t Credits_Clock;std::uint8_t Padding18[8];
 void (*Completion)();void* Subtitle_Raster;void* Frame_Draw;void* Frame_Raster;void* Credits_Raster;
 void* Definition;float Credits_Scroll;std::uint8_t Sound_Initialized,Receiver,Padding56[2];
 void* Texture;void* Wrapper;void* Rectangle;
 game_stl::List Subtitles,Credits;
};
static_assert(sizeof(Playback_State)==0x90 && offsetof(Playback_State,Completion)==0x20);
static_assert(offsetof(Playback_State,Texture)==0x58 && offsetof(Playback_State,Subtitles)==0x70);
void* Storage_At(std::uintptr_t);
template<class T,std::uintptr_t Address>T* Field(){
 static_assert(Address==0x140a28ca0 || (Address>=0x140b30688 && Address<0x140b30718));
 if constexpr(!std::is_void_v<T>)static_assert(Address==0x140a28ca0 || Address-0x140b30688+sizeof(T)<=sizeof(Playback_State));
 return static_cast<T*>(Storage_At(Address));
}
void* Receiver();
bool Play(const char*,std::uint8_t loop,void(*)(),std::uint8_t suspend,std::uint8_t suppress);
std::uintptr_t Stop(bool invoke_completion=true);
void Update(void (*body)());
void Request_Stop() noexcept;
bool Shutdown() noexcept;
bool Release_Database(engine::resources::Movie_Database&) noexcept;
std::size_t Pending_Cleanup() noexcept;
int Initialize_Lists();
void Destroy_Subtitle_List();
void Destroy_Credits_List();
void Destroy_Name();
void Release_Texture();
void Release_Wrapper();
}
