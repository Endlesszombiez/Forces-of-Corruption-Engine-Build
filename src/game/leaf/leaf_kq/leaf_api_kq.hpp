#pragma once
#include <cstdint>
class BitStreamClass;
namespace leaf {
bool Evaluate_Spline_KQ(void*, float, float*, std::int32_t*, std::int32_t*);  // 0x14022fe70
bool Find_Name_Values_KQ(void*, const char*, std::uint32_t*, std::uint32_t*, std::uint32_t*, std::uint32_t*);  // 0x140239500
void* Construct_Packet_KQ(void*, std::int32_t, void*);  // 0x14023bc40
bool Packet_Chain_Complete_KQ(void*);  // 0x14023d9a0
int Set_Wrapper_Metatable_KQ(void*);  // 0x14024bfb0
void* Construct_String_At_KQ(void*, void*, const void*);  // 0x14024ce00
bool Add_Unique_Pair_KQ(void*, std::int32_t, void*);  // 0x14027f9a0
void Remove_Object_Ids_KQ(void*, void*);  // 0x140285f80
void* Rebuild_Key_Vector_KQ(void*, std::uint64_t);  // 0x140289190
void Destroy_Player_Queue_KQ(void*);  // 0x1402c08e0
void Reset_Map_Vectors_KQ(void*);  // 0x1402d1cf0
void* Find_Name_Hash_KQ(void*, const char*);  // 0x1402d48e0
void Clear_Named_Slot_KQ(void*, const char*);  // 0x1402f8dd0
std::uint8_t Add_Object_By_Level_KQ(void*, void*, std::int32_t, std::int32_t);  // 0x14030aca0
bool Save_Name_Hashes_KQ(void*, void*);  // 0x1403212b0
void* Delete_Ambient_Entries_KQ(void*, std::uint32_t);  // 0x140322bf0
void* Delete_Weather_Intermittent_KQ(void*, std::uint32_t);  // 0x140322d50
void* Delete_Weather_Loop_KQ(void*, std::uint32_t);  // 0x140322eb0
void Update_Intermittent_Effect_KQ(void*);  // 0x140325190
// Appended entry points in the owning source files.
bool Masked_Bits_Field_Matches_Stream_KQ_Entry(const void*, BitStreamClass*);
void* Allocate_Record30_Storage_KQ_Entry(std::uintptr_t, std::uint64_t);
void* Reset_Key_Record_Vector_KQ_Entry(void*, void*, std::uint64_t, std::uint64_t);
void Tidy_String_Pair_KQ_Entry(void*);
void Destroy_Event_Queue_KQ_Entry(void*);
}
