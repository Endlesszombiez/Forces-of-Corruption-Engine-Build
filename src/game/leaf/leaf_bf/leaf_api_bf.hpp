#pragma once
#include <cstdint>
namespace leaf {
void* Find_Player_By_ID(void*, std::int32_t); // 0x140294d80
void* Collect_Secondary_Objects_By_Type(void*, void*); // 0x1402a88f0
void Notify_Mode_Objects(void*, void*); // 0x1402b09b0
void* Get_Cached_Linked_Object(void*, std::int32_t); // 0x1402cb6f0
void Set_Camera_Control_Mode(void*, std::int32_t); // 0x1402cbb50
void Apply_Object_Camera_Shake(void*, void*, void*, std::uintptr_t); // 0x1402cdbb0
bool Camera_Orientation_Differs(void*, std::int32_t); // 0x1402ce420
std::uint32_t Get_Camera_Bounds(void*, void*, void*); // 0x1402cea10
std::uintptr_t Restore_Camera_State(void*, bool); // 0x1402cf800
void Set_Camera_Bounds(void*, const void*, const void*); // 0x1402d0350
void Save_Camera_State(void*); // 0x1402d0770
void Advance_Damped_Value(void*, float); // 0x1402d0d40
void* Get_First_Playback_Sequence(void*); // 0x1402d1f90
void Clear_Playback_Sequences(void*); // 0x1402d2850
std::int32_t Count_Pending_Notifications(void*); // 0x1402d4160
bool Set_Notification_Target(void*, std::int32_t, void*, void*); // 0x1402d4200
void Toggle_Interface_Timer(void*); // 0x1402e7e40
}
