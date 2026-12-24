#pragma once
#include <cstdint>
class ChunkWriterClass;
class ChunkReaderClass;
namespace leaf {
void* Find_Nearest_Eligible_Object_CV(void* self,void* reference,void* excluded); // 0x1402a8dd0
void* Find_Nearest_Eligible_Owner_Object_CV(void* self,void* reference,std::int32_t owner,void* excluded); // 0x1402a9dd0
void* Find_Nearest_Eligible_Any_Owner_Object_CV(void* self,void* reference,void* excluded); // 0x1402a9ee0
void* Find_Nearest_Eligible_Alternate_Object_CV(void* self,void* reference,std::int32_t owner,void* excluded); // 0x1402aa400
float Find_Type_Pair_Multiplier_CV(void* self,std::int32_t row_key,std::int32_t column_key); // 0x1402c7d80
void Broadcast_Effect_Value_CV(float value); // 0x140271840
void Clear_Detached_UI_References_CV(void* self); // 0x1402e9cb0
void Append_Indexed_Pointer_CV(void* self,void* entry,std::int32_t index); // 0x14030adb0
bool Object_Matches_Type_Selection_CV(void* unused,void* object,void* type,std::uint8_t allow_unblocked,std::uint8_t first,std::uint8_t second,std::uint8_t third); // 0x1402e6810
bool Pointer_Records_Contain_ID_CV(void* self,std::int32_t id); // 0x14066efa0
bool Object_Has_Category_CV(void* self,std::int32_t category); // 0x1406950a0
void* Find_Weather_Audio_Loop_CV(void* self,std::uint32_t weather,float intensity); // 0x140323940
void* Find_Weather_Audio_Event_CV(void* self,std::uint32_t weather,float intensity,std::uint32_t* first,std::uint32_t* second); // 0x140323880
std::uint8_t Save_Parameter_Collections_CV(void* self,ChunkWriterClass* writer); // 0x140275730
std::uint32_t Load_Dword_Collection_CV(ChunkReaderClass* reader,void* output); // 0x140298320
void* Find_Second_U64_Value_Slot_CV(void* self,std::uint64_t key); // 0x1402817e0
void* Find_First_U64_Value_Slot_CV(void* self,std::uint64_t key); // 0x140281890
void Release_Raster_Buffers_CV(void* self); // 0x140270280
}
