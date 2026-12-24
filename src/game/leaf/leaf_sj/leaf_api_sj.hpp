#pragma once
#include <cstdint>
namespace leaf {
std::uint32_t Parse_Xml_Header_SJ(void* self); // 0x140239e90
void* Delete_Signal_List_SJ(void* self,std::uint32_t flags); // 0x140241790
bool Send_Connection_Packet_SJ(void* self,void* source); // 0x14023d060
void* Lookup_Object_Value_SJ(void* self,std::uintptr_t argument); // 0x1406b9040
void* Concat_Prefix_String_SJ(void* output,const char* prefix,const void* suffix); // 0x140325360
void* Reallocate_Wide_Replace_SJ(void* self,std::uint64_t added,std::uintptr_t unused,std::uint64_t offset,std::uint64_t removed,const wchar_t* source,std::uint64_t count); // 0x140201430
void Reset_Records80_Storage_SJ(void* self,std::uint64_t requested); // 0x140379710
void* Insert_Triple_SJ(void* self,void* position,const void* value); // 0x1406527d0
void* Insert_Shape_SJ(void* self,void* position,const void* value); // 0x1403553b0
void* Insert_Name_Pair_SJ(void* self,void* position,const void* value); // 0x140513b00
void* Insert_Named_Value_SJ(void* self,void* position,void* value); // 0x140514250
void* Insert_Record116_SJ(void* self,void* position,const void* value); // 0x14037e100
void Grow_Records24_SJ(void* self,std::uint64_t requested); // 0x1403eeb10
void Grow_Reference_Records_SJ(void* self,std::uint64_t requested); // 0x140584b90
void Grow_Lua_Vectors_SJ(void* self,std::uint64_t requested); // 0x1406884c0
void Grow_Records48_SJ(void* self,std::uint64_t requested); // 0x140596320
void Grow_Connection_Records_SJ(void* self,std::uint64_t requested); // 0x14024c9f0
void Grow_Deque_Map_SJ(void* self,std::uint64_t additional); // 0x14050fec0
bool Position_Object_Markers_SJ(void* self,void* object,const void* point,std::uint8_t shifted); // 0x1403060a0
void Remove_Connection_Record_SJ(void* self,std::int32_t index); // 0x14024fc30
void Reconcile_Object_Path_SJ(void* self,void* oldObject,void* newObject); // 0x140410350
void Apply_Amount_Effect_SJ(void* self,void* object); // 0x140708430
bool Apply_Enabled_Effect_SJ(void* self,void* object,void* target,std::uintptr_t pass_r9); // 0x140709140
void Update_Fogged_Models_SJ(void* self); // 0x1404ec2e0
void Remove_Command_Object_SJ(void* self,void* object); // 0x1402e9d60
void Update_Component_Positions_SJ(void* self); // 0x14034da70
bool Evaluate_Path_Motion_SJ(void* self,void* path,std::uint32_t tick,const float* position,const float* angles,float speed,float* outputPosition,float* outputAngles,float* outputSpeed); // 0x14063c340
}
