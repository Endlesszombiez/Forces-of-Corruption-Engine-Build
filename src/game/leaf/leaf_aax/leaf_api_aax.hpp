#pragma once

namespace leaf {
void Invoke_Load_Progress_Callback_AAX(void* self, float value); // 0x140360d70
bool Load_Tactical_Map_AAX(void* self, int kind, void* planet_object, unsigned int player_id, const char* override_name, unsigned char load_flag); // 0x14028fda0
bool Begin_Ready_Battle_AAX(void* self); // 0x14028f590
void Reward_Link_Tactical_AAX(void* self); // 0x14045f9c0
void Restore_Tactical_Units_AAX(void* self, void* source_ids, void* spawn_objects, const float* default_position, const float* default_orientation, unsigned char exclude_special, const float* destination, int* primary_id, float* primary_position, unsigned char unload); // 0x1402a00b0
} // namespace leaf
