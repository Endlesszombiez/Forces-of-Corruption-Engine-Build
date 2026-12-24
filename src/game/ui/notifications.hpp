#pragma once
#include "game/statics/msvc_stl.hpp"
#include "game/io/dynamic_vector.hpp"
namespace engine::ui {
enum class Notification_Kind {Chat,Status};
using Notification_Event_Callback=void(*)(void*);
using Notification_Click_Callback=void(*)(void*,float,float);
struct Notification_Record {
    void* Text;std::uint32_t Expiry;float X,Y;std::uint8_t Padding14[4];
    void* Icon;float IconX,IconY,Width,Height;
    Notification_Click_Callback Callback;void* Context;
};
static_assert(sizeof(Notification_Record)==0x40);
struct Notification_Owner {
    game_stl::String Name;std::int32_t Height;std::uint8_t Padding24[4];void* Font;
    DynamicVectorClass<Notification_Record> Entries;
    float X,Y,PreviousX,PreviousY;std::uint8_t Upwards,Fixed,Callbacks,Padding5B;
    float Interpolation,SnapScale;std::uint32_t Duration;std::int32_t Limit;
};
static_assert(sizeof(Notification_Owner)==0x70);
static_assert(offsetof(Notification_Owner,Entries)==0x30);
static_assert(offsetof(Notification_Owner,Interpolation)==0x5c);
static_assert(offsetof(Notification_Owner,Duration)==0x64);
Notification_Owner* Notifications(Notification_Kind);
Notification_Event_Callback& Chat_Notification_Callback() noexcept;
Notification_Event_Callback& Speed_Notification_Callback() noexcept;
void Initialize_Notifications(Notification_Kind);
void Destroy_Notifications(Notification_Kind);
void Configure_Notifications(Notification_Owner&,const std::uint32_t*,const std::uint32_t*,std::uint8_t,std::uint8_t,std::uint8_t,const char*,std::int32_t);
void Set_Notification_Parameters(Notification_Owner&,float,float,std::uint32_t,std::int32_t);
std::uintptr_t Clear_Notifications(Notification_Owner&);
void* Reset_Notifications(Notification_Owner&);
void Destroy_Notification_Owner(Notification_Owner&);
void Append_Notification(Notification_Owner&,const void*,const float*,const char*,std::uint64_t,std::uint64_t);
void Update_Notifications(Notification_Owner&,std::uint32_t);
bool Click_Notification(Notification_Owner&,std::int32_t,const float*);
bool Notification_UI_Faded();
bool Shutdown_Notifications() noexcept;
void Retry_Notification_Cleanup();
std::size_t Pending_Notification_Cleanup() noexcept;
void Clear_Notification_Scene_Borrowers();
bool Release_Notification_Font_Borrowers(void* manager);
}
