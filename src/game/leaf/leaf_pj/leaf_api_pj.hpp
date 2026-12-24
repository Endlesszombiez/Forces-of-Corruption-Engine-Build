#pragma once
#include <cstdint>
namespace leaf {
void* Assign_Pair_Vector_PJ(void* self,const void* source); // 0x14002c5f0
void Copy_Records48_PJ(void* unused,const void* first,const void* last,void* output); // 0x14014e490
void* Copy_DrawText_PJ(void* self,const void* source); // 0x14025afb0
float Update_Query_Time_PJ(void* self); // 0x140288f40
bool Is_Faction_Compatible_PJ(void* self,void* object); // 0x14039b0b0
void* Find_Object_For_Owner_PJ(void* unused,void* object,std::int32_t owner); // 0x1403f7e70
void* Copy_Integer_Quad_Hash_PJ(void* self,const void* source); // 0x14040cf20
void* Copy_Signed_Qword_Hash_PJ(void* self,const void* source); // 0x1404e17e0
void* Append_Mask_Record_PJ(void* self,const void* source); // 0x140537840
std::uint32_t Match_Grid_List_PJ(void* self,void* source,void* selector,void* player,std::uint8_t flag,void* excluded); // 0x140654ce0
bool Evaluate_Target_Radius_PJ(void* self,void* context,double* output,std::uint8_t flag); // 0x1406d7210
}
