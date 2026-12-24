#include "path_storage.hpp"
#include <atomic>
#include <cstdlib>
#include <cstring>
namespace engine::saves {
namespace {
struct Holder;constinit std::atomic<Holder*> live{nullptr};
struct Holder {
 game_stl::String Recordings{},Directory{},Component{};
 Holder(){
  Recordings.Capacity=Directory.Capacity=Component.Capacity=15;
  std::memcpy(Recordings.Buffer,Recordings_Name,sizeof Recordings_Name);Recordings.Size=10;
  std::memcpy(Component.Buffer,"Save",5);Component.Size=4;
  live.store(this,std::memory_order_release);
 }
 ~Holder(){
  live.store(nullptr,std::memory_order_release);
  game_stl::Tidy(&Recordings);game_stl::Tidy(&Component);game_stl::Tidy(&Directory);
 }
};
Holder& State(){static Holder holder;return holder;}
game_stl::String* Select(Holder& h,Path_Kind kind){
 switch(kind){case Path_Kind::Recordings:return &h.Recordings;case Path_Kind::Directory:return &h.Directory;case Path_Kind::Component:return &h.Component;}
 std::abort();
}
void Destroy(Path_Kind kind) noexcept{if(auto* holder=live.load(std::memory_order_acquire))game_stl::Tidy(Select(*holder,kind));}
int Initialize(Path_Kind kind,void(*exit)()){Path_Text(kind);return std::atexit(exit);}
}
game_stl::String* Path_Text(Path_Kind kind){return Select(State(),kind);}
const game_stl::String* Peek_Path_Text(Path_Kind kind) noexcept{auto* holder=live.load(std::memory_order_acquire);return holder?Select(*holder,kind):nullptr;}
void Destroy_Recordings_Path() noexcept{Destroy(Path_Kind::Recordings);}
void Destroy_Save_Directory() noexcept{Destroy(Path_Kind::Directory);}
void Destroy_Save_Component() noexcept{Destroy(Path_Kind::Component);}
int Initialize_Recordings_Path(){return Initialize(Path_Kind::Recordings,Destroy_Recordings_Path);}
int Initialize_Save_Directory(){return Initialize(Path_Kind::Directory,Destroy_Save_Directory);}
int Initialize_Save_Component(){return Initialize(Path_Kind::Component,Destroy_Save_Component);}
}
REIMPL_REPLACE(0x1407ef060,engine::saves::Destroy_Recordings_Path);
REIMPL_REPLACE(0x1407e70d0,engine::saves::Destroy_Save_Directory);
REIMPL_REPLACE(0x1407e7060,engine::saves::Destroy_Save_Component);
