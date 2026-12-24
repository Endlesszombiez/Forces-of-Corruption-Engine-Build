#pragma once
#include <cstdint>
namespace leaf {
void Destroy_Owned_Pair_Tree_VO(void* self, void* allocator, void* root); // 0x140241a00
void* Copy_Record24_Tree_VO(void* self, void* source, void* parent, std::uint8_t tag); // 0x14010c340
std::uintptr_t Search_Name_Recursive_VO(void* self, std::uint32_t kind, const char* name, std::uint32_t* found, std::uint32_t* index); // 0x140217c40
void Gather_Overlapping_Objects_VO(void* self, const void* rectangle, void* output); // 0x1406b0e60
void Gather_Eligible_Children_VO(void* self, void* objects, void* output); // 0x1406f6c20
bool Dispatch_Child_Event_VO(void* self, void* object, void* argument, const void* name); // 0x1402e6fe0
bool Has_Unit_Ability_VO(void* object, std::int32_t ability); // 0x1403986b0
void Print_Task_Value_VO(void* self, std::uint32_t key, void* value); // 0x14064e620
void Print_Goal_Value_VO(void* self, std::uint32_t key, void* value); // 0x1406d4660
void Print_Plan_Value_VO(void* self, std::uint32_t key, void* value); // 0x1406e4070
void Sort_Reverse_Goal_Weights_VO(std::uint32_t* end, std::uint32_t* begin, std::int64_t budget, void* weights); // 0x1406c76f0
void Gather_Matching_Files_VO(void* output, const char* directory, const char* pattern); // 0x14004f350
void Parse_Terrain_Decal_FX_VO(void* self, void* cursor); // 0x1405f0880
void Parse_SFX_Event_VO(void* self, void* cursor, void* presets); // 0x140522910
void Parse_Black_Market_Item_VO(void* self, void* cursor); // 0x1405b0170
void Parse_Hero_Clash_Type_VO(void* self, void* cursor); // 0x140480f00
float Get_Fleet_Size_VO(void* self, std::uint8_t include); // 0x140395d10
void Sort_Records16_VO(void* begin, void* end, std::int64_t budget, std::uintptr_t (*compare)(const void*, const void*)); // 0x1402d9170
void Join_Selected_Lobby_VO(void* self); // 0x1400266c0
std::uint8_t Load_Lua_Value_VO(void* reader, void** destination, void* script); // 0x14024ab30
std::uint32_t Load_Windows_Font_VO(void* self, std::int32_t category, const void* name, std::int32_t height, std::uint8_t bold, std::uint8_t italic, std::uint8_t pixels, float stretch); // 0x1402706c0
}
