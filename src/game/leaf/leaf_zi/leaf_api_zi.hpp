#pragma once
#include <cstdint>
namespace leaf {
void Destroy_Object_ZI(void* self, std::uint8_t effects); // 0x140391310
bool Schedule_Hero_Respawn_ZI(void* self, void* respawn, float delay, std::uint8_t ignoreContainer); // 0x14048eb10
void* Hero_Return_Type_ZI(void* object);
void Hero_Lost_In_Jump_ZI(void* object);
void Hero_Defeated_ZI(void* self, void* killer); // 0x1403a01f0
std::int32_t Adjust_Owner_Death_Counter_ZI(void* self, std::int32_t delta); // 0x1402820b0
void Transfer_Or_Destroy_Flagship_Members_ZI(void* self, void* source, void* killer); // 0x140379df0
void* Create_Object_ZI(void* registry, void* type, std::int32_t owner, const void* position, const void* orientation, std::uint8_t initialize, std::uint8_t dead); // 0x14029f810
void* Create_Team_ZI(void* registry, void* objects, void* type, std::uint8_t tactical, void* output, std::uint8_t dead); // 0x1402a5a60
void* Create_At_Source_ZI(void* registry, void* type, void* source, const void* orientation, const void* position, std::int32_t owner, void* fallback); // 0x1402b3be0
bool Create_Type_Members_ZI(void* registry, void* type, const void* position, const void* orientation, std::int32_t owner, void* source, void* output, std::uint8_t registerMembers, std::uint8_t disable, std::uint8_t special); // 0x14029e960
bool Create_Type_At_Object_ZI(void* registry, void* type, void* object, std::int32_t owner, void* source, void* output, std::uint8_t registerMembers, std::uint8_t disable, std::uint8_t special); // 0x14029ef20
void Set_Capture_Owner_ZI(void* self, std::int32_t owner, std::int32_t selector); // 0x140501050
void Spawn_Hard_Point_Effect_ZI(void* self, std::uint8_t sound); // 0x140384a30
void Destroy_Hard_Point_ZI(void* self, std::int32_t cause, std::uint8_t suppress); // 0x140386660
float Damage_Hard_Point_ZI(void* self, void* object, std::int32_t cause, float damage); // 0x140387f50
void Build_Object_Lost_ZI(void* self, void* object, void* lost); // 0x14042e6d0
void* Create_Death_Object_ZI(void* registry, void* source, std::int32_t kind, std::int32_t variant); // 0x14029f270
void Kill_Object_ZI(void* self, std::int32_t cause, void* killer, void* source, std::int32_t variant, std::int32_t owner); // 0x14039bdb0
bool Damage_Object_ZI(void* self, std::int32_t cause, float damage, void* killer, void* source, std::int32_t variant, std::int32_t owner); // 0x1403ab890
bool Spawn_Ability_Object_ZI(void* self, std::int32_t ability, std::uintptr_t unused, const float* position, std::int32_t target); // 0x1403a3e20
bool Deploy_Type_Members_ZI(void* self, void* type, void* owner, const float* start, const float* end, std::uint8_t registerMembers); // 0x140595a30
}
