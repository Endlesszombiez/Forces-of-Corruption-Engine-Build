#pragma once
#include <cstdint>

namespace leaf {
std::uint32_t Load_Hard_Point_ACN(void* self, void* input); // 0x1403863c0
std::uint32_t Load_Game_Object_ACN(void* self, void* input, std::uint8_t compact); // 0x14039c3a0
std::uint32_t Load_Object_Registry_ACN(void* self, void* input, std::uint8_t compact, std::int32_t maximumCategory, std::int32_t player, std::uint8_t inspectOnly, void (*callback)(void*)); // 0x1402b0a20
void Describe_Sync_State_ACN(void* self, void* file, char* output, std::int32_t capacity); // 0x1402b4d70
void Dump_Sync_History_ACN(void* self); // 0x14027c9c0
std::uint32_t Load_Game_Mode_ACN(void* self, void* input, std::uint8_t compact, std::int32_t maximumCategory, std::int32_t player); // 0x14035f970
std::uint32_t Load_Galactic_Mode_ACN(void* self, void* input, std::uint8_t compact, std::int32_t maximumCategory, std::int32_t player); // 0x1404b23c0
std::uint32_t Load_Land_Mode_ACN(void* self, void* input, std::uint8_t compact, std::int32_t maximumCategory, std::int32_t player); // 0x1403b8950
std::uint32_t Load_Space_Mode_ACN(void* self, void* input, std::uint8_t compact, std::int32_t maximumCategory, std::int32_t player); // 0x1404d7da0
}
