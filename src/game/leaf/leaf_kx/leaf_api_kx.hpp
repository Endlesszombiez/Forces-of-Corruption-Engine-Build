#pragma once
#include <cstdint>
class ChunkReaderClass;
class ChunkWriterClass;
namespace leaf {
// Existing recovered callees whose entry points are exported by their owners.
double Triangle_Area_KX_Entry(const void* a, const void* b, const void* c); // 0x140238350
void* Move_Assign_String_KX_Entry(void* self, void* source); // 0x1400582a0
void Tidy_Two_Strings_KX_Entry(void* unused, void* record); // 0x140250eb0
std::uint32_t Take_Record_Slot_KK_Entry(std::int32_t step, void** record, std::int32_t* next); // 0x1401803f0
void Add_SH_Coefficients_KX(float* destination, const float* source); // 0x140236910
void Evaluate_SH_Color_KX(const float* coefficients, const float* direction, float* color); // 0x140237090
bool Intersect_Triangle_Ray_KX(const void* self, const float* origin, const float* direction, float* output); // 0x140237c60
bool Point_On_Triangle_Plane_KX(const void* self, const float* point); // 0x140238050
std::uint32_t Checksum_Sampled_Lua_States_KX(std::uint32_t checksum, std::uint8_t sample); // 0x140243420
void Remove_Lua_Debug_Subscriptions_KX(void* self, std::int32_t stateIndex, const void* name, std::int32_t eventId); // 0x140252d70
void Rebuild_Pair_Hash_KX(void* self, std::uint64_t requested); // 0x140258d40
void* Construct_Model_Anims_List_KX(void* self); // 0x1402634a0
std::uint32_t Build_Quad_Outline_KX(void* self); // 0x14026b700
void* Construct_Draw_Rect_KX(void* self, float x, float y, float width, float height, float* color, std::uintptr_t unused, float thickness); // 0x14026c4e0
void Apply_Animation_Jitter_KX(void* self, void* target); // 0x140277570
void Move_Object_To_Group_KX(void* self, void* object, std::int32_t groupIndex); // 0x14027f560
std::uint32_t Load_Word_Key_List_KX(void* self, ChunkReaderClass* reader); // 0x140282e90
std::uint32_t Load_Flag_Key_List_KX(void* self, ChunkReaderClass* reader); // 0x1402830c0
bool Save_Timed_Record_Map_KX(void* self, ChunkWriterClass* writer); // 0x140286360
bool Save_Flag_Key_List_KX(void* self, ChunkWriterClass* writer); // 0x1402865e0
void Trace_Scale_Registry_KX(const void* self);
void* Filter_Objects_KX(void* self, std::int32_t category, std::int32_t index, std::int32_t excludedOwner, const float* point, float radius, std::int32_t limit, std::int32_t relatedOwner); // 0x1402a9ff0
bool Split_Pending_Owner_Objects_KX(void* self, void* secondOwner, void* firstOwner); // 0x1402ad100
bool Save_Owner_Records_KX(void* self, ChunkWriterClass* writer); // 0x1402bb820
}
