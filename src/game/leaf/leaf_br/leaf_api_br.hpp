#pragma once
#include <cstdint>
namespace leaf {
void Set_Object_Position_Pair(void* object, const float* position); // 0x1403a8710
void Collect_Unique_Object_Ids(void* event, const void* objects); // 0x1403acdd0
bool Check_Target_With_Script_Override(void* script, void* object, void* target, void* context); // 0x14048d820
bool Check_Target_Exclusion_With_Script_Override(void* script, void* object, void* target, void* context); // 0x14048e100
std::uint32_t Insert_Position_Key(void* track, const void* key); // 0x140499c60
std::uint32_t Insert_Rotation_Key(void* track, const void* key); // 0x140499dd0
void Set_Object_Reference_Ids(void* object, std::uint32_t id50, std::uint32_t id48, std::uint32_t id4c, std::int32_t kind, std::uint32_t value5c, std::uint32_t value54, std::uint32_t value58); // 0x1405afb60
bool Get_Path_Segment_Delta(void* path, std::uint32_t index, float* out); // 0x1405c5850
void Update_Cinematic_Movement_Sounds(void* object, std::uint8_t start); // 0x1403a7bb0
float Set_Object_Health_Clamped(void* object, float health); // 0x1403a89d0
bool Apply_Named_Object_Effect(void* effect, void* source, void* target, std::uint8_t quiet, std::uint8_t skip_visuals); // 0x14048cca0
bool Remove_Named_Object_Effect(void* effect, void* source, void* target, std::uint8_t quiet); // 0x14048e920
bool Parse_Named_Property(void* owner, const void* name, void* value, void* parser, const void* descriptors, const void* lookup, std::uint32_t count, void* target, std::uint8_t flag); // 0x1405180d0
}
