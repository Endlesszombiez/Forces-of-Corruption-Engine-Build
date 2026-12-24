#include "cursor_manager.hpp"
#include "game/application/background_cursor.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/render/device_state.hpp"
#include "core/hook.hpp"
#include <windows.h>
#include <d3d9.h>
#include <cstring>
#include <new>
#include <stdexcept>
namespace game {std::uint32_t crc32_bytes(const void*,std::uint32_t,std::uint32_t) noexcept;}
namespace engine::input {
namespace {
constexpr const char* names[]={
 "POINTER_NORMAL",
 "POINTER_WAIT",
 "POINTER_SELECT",
 "POINTER_MOVE",
 "POINTER_CAN_GRAB",
 "POINTER_GRABBING",
 "POINTER_DRAG",
 "POINTER_DROP",
 "POINTER_COMBINE",
 "POINTER_CANT_SELECT",
 "POINTER_CANT_MOVE",
 "POINTER_CANT_DROP",
 "POINTER_CANT_GRAB",
 "POINTER_CANT_COMBINE",
 "POINTER_CANT_ATTACK",
 "POINTER_ATTACK",
 "POINTER_ATTACK_MOVE",
 "POINTER_ATTACK_OUT_OF_RANGE",
 "POINTER_ATTACK_WITH_SPECIAL_WEAPON_0",
 "POINTER_ATTACK_WITH_SPECIAL_WEAPON_1",
 "POINTER_ATTACK_WITH_SPECIAL_WEAPON_2",
 "POINTER_ATTACK_WITH_SPECIAL_WEAPON_INVALID",
 "POINTER_DRAG_SELECT_MODE",
 "POINTER_MAP_SCROLLING_MODE",
 "POINTER_MAP_ROTATING_MODE",
 "POINTER_MOVIE_MODE",
 "POINTER_WAYPOINT_FOLLOW",
 "POINTER_WAYPOINT_PLACEMENT",
 "POINTER_TACTICAL_BUILD",
 "POINTER_TACTICAL_SELL",
 "POINTER_GUARD",
 "POINTER_BARRAGE",
 "POINTER_PLACE_BEACON",
 "POINTER_BOMBING_RUN_TARGET",
 "POINTER_REINFORCEMENTS_LANDING_POINT",
 "POINTER_ATTACK_ONLY_MODE_UNIT_TARGETED",
 "POINTER_ATTACK_ONLY_MODE_NO_UNIT_TARGETED",
 "POINTER_MOVE_ONLY_MODE_PASSABLE_TARGETED",
 "POINTER_MOVE_ONLY_MODE_NO_PASSABLE_TARGETED",
 "POINTER_TARGET_SPECIAL_ABILITY_TO_ENEMY_OBJECT",
 "POINTER_TARGET_SPECIAL_ABILITY_TO_ENEMY_OBJECT_INVALID",
 "POINTER_TARGET_SPECIAL_ABILITY_TO_FRIENDLY_OBJECT",
 "POINTER_TARGET_SPECIAL_ABILITY_TO_FRIENDLY_OBJECT_INVALID",
 "POINTER_TARGET_SPECIAL_ABILITY_TO_PASSABLE_TERRAIN",
 "POINTER_TARGET_SPECIAL_ABILITY_TO_PASSABLE_TERRAIN_INVALID",
 "POINTER_TARGET_SPECIAL_ABILITY_TO_SPACE_POSITION",
 "POINTER_TARGET_SPECIAL_ABILITY_TO_SPACE_POSITION_INVALID",
 "POINTER_GARRISON_IN",
 "POINTER_GARRISON_OUT",
 "POINTER_TARGET_SPECIAL_ABILITY_TO_BRIBE_ENEMY_OBJECT",
 "POINTER_TARGET_SPECIAL_ABILITY_CANT_BRIBE_ENEMY_OBJECT",
 "POINTER_TARGET_SPECIAL_ABILITY_BLAST",
 "POINTER_REPAIR_HARDPOINT"
};
std::uintptr_t Show_Device(bool show){if(!engine::application::Desktop_Cursor_Allowed())return 0;if(auto* device=graphics::Device())return static_cast<std::uint32_t>(device->ShowCursor(show));return 0;}
std::uintptr_t Show_System(bool show){if(!engine::application::Desktop_Cursor_Allowed())return 0;for(int n=0;n<=101;++n){const auto result=ShowCursor(show);if(show?result>0:result<1)break;}return Show_Device(show);}
struct Owner {
 Cursor_Manager* Value=nullptr;
 ~Owner(){Shutdown();}
 void Shutdown(){if(Value){Destroy_Cursor_Manager(Value);foundation::Deallocate_Sized(Value,sizeof(Cursor_Manager));Value=nullptr;}}
};
Owner& Current(){static Owner owner;return owner;}
}
const char* Cursor_Mode_Name(std::uint32_t index) noexcept{return index<53?names[index]:nullptr;}
std::uint32_t Find_Cursor_Mode(const void* self,const char* name) noexcept {
 if(name){const auto crc=game::crc32_bytes(name,static_cast<std::uint32_t>(std::strlen(name)),0);const auto& m=*static_cast<const Cursor_Manager*>(self);for(std::uint32_t i=0;i<53;++i)if(m.Records[i].Crc==crc)return i;}return 0xffffffffu;
}
void* Construct_Cursor_Manager(void* self){
 auto& m=*::new(self) Cursor_Manager{};
 for(auto& r:m.Records){game_stl::Construct_Empty(&r.Texture);graphics::Initialize_Texture_References(r.Frames);}
 m.Existing=1;m.Visible=1;m.Requested_Selection=-1;
 try{for(std::uint32_t i=0;i<53;++i){auto& r=m.Records[i];r.Crc=game::crc32_bytes(names[i],static_cast<std::uint32_t>(std::strlen(names[i])),0);leaf::Assign_String_TA(&r.Texture,"DEFAULTPOINTER_00.TGA",21);r.Index=static_cast<std::int32_t>(i);r.Delay=5;}}
 catch(...){for(auto& r:m.Records)game_stl::Tidy(&r.Texture);throw;}
 return self;
}
std::uint32_t* Force_Software_Cursor_Field() noexcept {static std::uint32_t force=0;return &force;}
std::uintptr_t Show_Cursor_Visibility(bool show){return Show_System(show);}
std::uintptr_t Request_Cursor_Visibility(void* self,std::uint8_t show,std::uint32_t main_thread){
 auto& m=*static_cast<Cursor_Manager*>(self);if(!m.Initialized)return 0;
 m.Visible=show;const auto thread=GetCurrentThreadId();
 if(thread!=main_thread){m.Pending_Visibility=1;return thread;}
 m.Pending_Visibility=0;
 if(m.Hardware)return m.Active?Show_System(show!=0):thread;
 return Show_System(false);
}
std::uintptr_t Stop_Cursor_Resources(void* self){
 auto& m=*static_cast<Cursor_Manager*>(self);const bool show=m.Initialized==1 || m.Active || m.Drawable;
 // A cookie-backed vector owns all capacity slots; Heap-backed storage owns
 // only active entries. Null each released slot before any later vector tidy.
 if(m.Drawable){using Delete=void*(*)(void*,std::uint32_t);(*static_cast<Delete**>(m.Drawable))[0](m.Drawable,1);m.Drawable=nullptr;}
 m.Texture=nullptr;
 for(auto& r:m.Records){auto& v=r.Frames;const auto count=(v.Flags&0x80000000u)?v.Count:static_cast<std::int32_t>(v.Flags&0x7fffffffu);
  if(v.Data)for(std::int32_t i=0;i<count;++i)if(auto* p=v.Data[i]){(*reinterpret_cast<std::uint32_t(***)(void*)>(p))[1](p);v.Data[i]=nullptr;}
  v.Count=0;
 }
 m.Active=0;m.Initialized=0;return show?Show_System(true):0;
}
void Destroy_Cursor_Manager(void* self){
 auto& m=*static_cast<Cursor_Manager*>(self);Stop_Cursor_Resources(self);
 for(std::size_t i=53;i;){auto& r=m.Records[--i];graphics::Tidy_Texture_References(&r.Frames);game_stl::Tidy(&r.Texture);}
}
void* Peek_Cursor_Manager() noexcept{return Current().Value;}
void* Get_Cursor_Manager(){auto& owner=Current();if(!owner.Value){auto* memory=foundation::Allocate(sizeof(Cursor_Manager));try{Construct_Cursor_Manager(memory);}catch(...){foundation::Deallocate(memory);throw;}owner.Value=static_cast<Cursor_Manager*>(memory);}return owner.Value;}
void Shutdown_Cursor_Manager(){Current().Shutdown();}
std::uintptr_t Refresh_Cursor(void* self,std::uint32_t main_thread,Cursor_Selection select){
 auto& m=*static_cast<Cursor_Manager*>(self);if(!m.Initialized||!m.Active||!m.Visible)return 0;
 if(!select)throw std::invalid_argument("Missing cursor selection service");
 if(GetCurrentThreadId()==main_thread){Show_System(m.Hardware!=0);Show_Device(m.Hardware!=0);}else m.Pending_Visibility=1;
 const auto index=m.Selection;m.Selection=-1;return select(self,index,0);
}
}
REIMPL_REPLACE(0x14004fba0,engine::input::Get_Cursor_Manager);

namespace leaf {std::uintptr_t Stop_Texture_Manager_RN(void* self){return engine::input::Stop_Cursor_Resources(self);}}
REIMPL_REPLACE(0x140263300,leaf::Stop_Texture_Manager_RN);
