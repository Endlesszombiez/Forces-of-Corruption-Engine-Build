#pragma once
#include <cstdint>
#include <string>
class ChunkReaderClass;
namespace leaf {
void Append_Unteamed_Object_CC(void* self, void* object); // 0x1403f53a0
bool First_Eligible_Team_Object_Is_Hostile_CC(void* unused, void* object); // 0x1403fa370
void Remove_Object_Mode_Name_Pair_CC(void* self, void* object, std::uint8_t land); // 0x140448cb0
bool Faction_Selection_Mode_Matches_CC(void* self, void* object, std::uint32_t mode); // 0x140455ce0
void Apply_Global_Option_Overrides_CC(void* out, std::int32_t mode, std::uint8_t preserve); // 0x1404acf00
std::uint32_t Load_Object_Key_Record_CC(void* self, ChunkReaderClass* reader); // 0x1404ad5b0
void Advance_Fog_Ages_CC(void* self); // 0x1404c1560
void Assign_Registered_Owned_Cstr_CC(void* self, const std::string* text); // 0x1404c5360
std::uint32_t Load_Dword_Micro_Vector_CC(ChunkReaderClass* reader, void* vector); // 0x1404d0d70
void* Create_Indexed_Formation_CC(void* self); // 0x1404f6fb0
void Mark_Player_Quit_And_Queue_CC(std::int32_t index); // 0x1404994c0
}
