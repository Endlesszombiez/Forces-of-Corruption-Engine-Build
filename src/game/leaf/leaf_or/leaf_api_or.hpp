#pragma once
#include <cstdint>
namespace leaf {
void Destroy_Text_Node_Range_OR(void* unused, void* range); // 0x1401bebf0
bool SignalGenerator_Attach_OR(void* self, std::int32_t key, void* listener); // 0x1402406c0
std::uint8_t SignalGenerator_Save_OR(void* self, void* writer); // 0x140240bb0
std::int32_t Player_Activity_State_OR(void* self); // 0x140282750
void* Register_Object_And_Children_OR(void* self, void* target, std::int32_t index); // 0x1402bd360
std::uintptr_t Apply_Camera_Noise_OR(void* self, const float* position, void* source, std::uint8_t fixedDistance); // 0x1402cdc00
bool GameMode_Player_Has_Active_Ability_OR(void* self, std::int32_t player); // 0x14035f7b0
bool Position_Is_Outside_Protection_OR(void* unused, std::int32_t player, const float* position); // 0x140494540
std::uintptr_t Rebuild_Camera_Shake_Sequence_OR(void* self); // 0x14049fd70
bool Object_Is_Visible_Or_Special_OR(void* self, std::int32_t player); // 0x14050b5a0
bool Locomotor_Parent_Offset_Position_OR(void* self, float* output); // 0x14062c180
std::uintptr_t CommandBar_Map_Click_OR(void* self, std::uint8_t pressed, std::uint8_t button, std::uint8_t dispatch); // 0x1402fdce0
}
