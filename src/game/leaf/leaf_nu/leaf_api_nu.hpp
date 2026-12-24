#pragma once
#include <cstdint>

namespace leaf {
void Resize_Record32_Vector_NU(void* self, std::uint32_t capacity, std::uint8_t set_count, std::uint8_t copy_old); // 0x1403fde60
void Resize_Qword_Vector_NU(void* self, std::uint32_t capacity, std::uint8_t set_count, std::uint8_t copy_old); // 0x1404f5b00
void Resize_Record48_Vector_NU(void* self, std::uint32_t capacity, std::uint8_t set_count, std::uint8_t copy_old); // 0x1402b7230
void Shift_Terrain_Colors_NU(void* self, std::int32_t dx, std::int32_t dy); // 0x140131db0
bool Open_Music_Stream_NU(void* self, const void* name, float volume, float fade_in, float fade_out, std::uint8_t loop, std::uint32_t id); // 0x14022c030
void Resize_Packet_Pool_NU(void* self, std::uint32_t count, std::int32_t bytes); // 0x1402090f0
std::uint32_t Load_Saved_State_NU(void* self, void* reader); // 0x140340140
void Update_Emitter_Links_NU(void* self, void* origin, void* links); // 0x1403fbfe0
std::uint8_t Save_Tactical_AI_Manager_NU(void* self, void* writer, std::uint8_t flag); // 0x1405f5830
void Destroy_Trade_Route_Line_NU(void* self); // 0x1405c22e0
void Rebuild_Weather_Groups_NU(void* self); // 0x1403239f0
bool Evaluate_Planet_Relative_Value_NU(void* self, void* context, double* output); // 0x14065f200
} // namespace leaf
