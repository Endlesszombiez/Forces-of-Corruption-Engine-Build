#pragma once
#include <cstdint>
namespace leaf {
void Normalize_Plan_Weights_QS(void* self); // 0x1406137b0
void Handle_Steering_Signal_QS(void* self, void* source, std::int32_t signal, void* replacement); // 0x1404f77e0
std::uint8_t Save_Mode_State_QS(void* self, void* writer); // 0x1402bba70
void Update_Effect_Duration_QS(void* self, void* object, void* target); // 0x140706d90
bool Advance_Cable_State_QS(void* self, void* object); // 0x1406f3180
void Merge_Pending_References_QS(void* self); // 0x1404e5140
std::uintptr_t Set_Combat_Target_QS(void* self, void* target, void* context, std::uint8_t flag, std::uint8_t force); // 0x140569160
void Reset_Tactical_Combatant_QS(void* self); // 0x140380750
void* Add_Task_Force_With_Signals_QS(void* self, void* script, void* arguments); // 0x1406e9240
void Refresh_Mode_Cameras_QS(void* self); // 0x1402b6aa0
}
