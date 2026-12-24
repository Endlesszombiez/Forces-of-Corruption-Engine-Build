#pragma once
#include <cstdint>
namespace leaf {
void Mark_Object_For_Removal_ZJ(void* self); // 0x1403a8380
void* Create_Damage_Effect_ZJ(void* self, void* type, void* object, const float* position); // 0x1404ca6c0
void Apply_Or_Queue_Damage_ZJ(void* self, std::uint32_t type, float damage, void* source, float delay, const char* name); // 0x1403ab650
void Queue_Object_Removal_ZJ(void* self, void* object); // 0x1402a64f0
bool Transfer_Contained_Objects_ZJ(void* self, void* target); // 0x14037a060
bool Register_Stacked_Object_ZJ(void* self, void* object); // 0x14035c520
bool Prepare_Formation_Path_ZJ(void* self, std::uint32_t orders); // 0x14041c1a0
void Arrange_Formation_Groups_ZJ(void* command, void* groups, void* excluded); // 0x140438c10
void Queue_Formation_Command_ZJ(void* self, void* command); // 0x14041fd30
void Evade_Damage_Source_ZJ(void* self, void* source); // 0x14058e370
void Apply_Projectile_Damage_ZJ(void* self, void* projectile, void* target, float damage, std::uint8_t flag, const float* position, const char* name, const float* normal, float* fraction, float delay, void* extra, std::uint8_t* output); // 0x1404c73d0
void Apply_Area_Damage_ZJ(void* self, void* projectile, const float* center, void* excluded, const char* excludedBone); // 0x1404c7f70
bool Recreate_Team_ZJ(void* self, std::uint8_t enabled); // 0x1403a2970
}
