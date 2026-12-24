#pragma once
#include <cstdint>
class ChunkWriterClass;
namespace leaf {
bool Copy_IPC_Mapping_OO(const char* name, void* source, void* destination); // 0x140201c10
std::int32_t Set_Device_Icon_Cursor_OO(void* object, void* icon, std::int32_t overlay); // 0x1401aa610
float* Least_Threat_In_Rectangle_OO(void* object, float* result, const float* rectangle, std::int32_t limit, void* player_object); // 0x1406558b0
float* Least_Threat_In_Cell_List_OO(void* object, float* result, void* cells, std::int32_t limit, void* player_object); // 0x140655be0
float Average_Threat_In_Rectangle_OO(void* object, const float* rectangle, void* player_object); // 0x140655ed0
float Average_Threat_In_Cell_List_OO(void* object, void* cells, void* player_object); // 0x1406561d0
std::uint32_t Save_Grid_Records_OO(void* object, ChunkWriterClass* writer); // 0x140495720
void** Insertion_Sort_Goals_OO(void** first, void** last, bool (*compare)(void**, void**)); // 0x140720180
std::uintptr_t Make_Goal_Heap_OO(void** first, void** last, bool (*compare)(void**, void**)); // 0x140720360
std::uintptr_t Adjust_Goal_Heap_OO(void** first, std::int64_t top, std::uint64_t length, void** value, bool (*compare)(void**, void**)); // 0x140720cf0
bool Check_Required_Object_Types_OO(void* unused, void* object, void* required_object, void** missing); // 0x140285860
bool Check_Required_Object_Count_OO(void* object, void* player_object, std::int32_t* output); // 0x140523950
bool Has_Active_Force_After_Owner_Change_OO(void* registry, void* change); // 0x1402becb0
void alAssetManager_Destroy_OO(void* object); // 0x140141b10
void LandModeClass_Reset_Hint_Zones_OO(void* object, std::uint8_t preserve); // 0x1403b7540
}
