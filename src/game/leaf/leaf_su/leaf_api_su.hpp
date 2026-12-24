#pragma once
#include <cstdint>
namespace leaf {
bool Load_Keyed_Text_SU(void* object,void* input); // 0x14037c5b0
void* Insert_Record80_SU(void* object,void* position,const void* value); // 0x140025210
void* Insert_TextureRect_SU(void* object,void* position,const void* value); // 0x1401c9de0
void* Insert_Qword_SU(void* object,void* position,const void* value); // 0x140298770
std::uintptr_t Grow_Three_Vector_Records_SU(void* object,std::uint64_t count,const std::uint8_t* tag); // 0x1401a1820
std::uintptr_t Grow_Filled_Qwords_SU(void* object,std::uint64_t count,const std::uint64_t* value); // 0x14072c300
std::uintptr_t Grow_Zero_Bytes_SU(void* object,std::uint64_t count); // 0x140079c50
void* Grow_Qword_Copy_SU(void* object,std::uint64_t count,const std::uint64_t* value); // 0x140663400
std::uintptr_t Reset_Owned24_Capacity_SU(void* object,std::uint64_t count); // 0x140379290
void Resize_Lua80_SU(void* object,std::uint64_t count); // 0x1406c63f0
void Resize_Key_String_SU(void* object,std::uint64_t count); // 0x1404e0a30
void Resize_Triple_Vectors_SU(void* object,std::uint64_t count); // 0x1406598b0
void Resize_References_SU(void* object,std::uint64_t count); // 0x140022a20
void* Clone_Named_Line_SU(void* object,const void* name); // 0x140467640
std::uint32_t* Get_Or_Insert_Uint_SU(void* object,const std::uint32_t* key); // 0x1404b6a10
void Append_Point_SU(void* object,float x,float y); // 0x1402c7380
void* Find_Obfuscated_Key_SU(void* object,void** result,void* const* key); // 0x1406be900
std::uintptr_t Append_Registered_String_SU(void* object,void* value); // 0x14051f890
void* Append_Name_Record_SU(void* object,void* value); // 0x14051f790
std::uintptr_t Append_Global_Named_Record_SU(std::uintptr_t,void* value); // 0x14025d770
std::uintptr_t Draw_Stream_Passes_SU(std::int32_t stream,std::uint32_t first,std::int32_t indices,std::uint32_t start_index,std::uint32_t vertex_count,std::uint32_t primitive_count,std::int32_t primitive,void* effect); // 0x14013d750
void Stop_Thread_SU(void* object); // 0x14022e560
bool Send_Raw_Packet_SU(void* object,void* data,std::int32_t length,void* address,std::int32_t* error); // 0x1402062b0
std::uint32_t Queue_Reliable_Packet_SU(void* object,void* value,std::uint8_t* would_block); // 0x14023c9a0
void Unreachable_Port_Callback_SU(void* object,void* handler,const void* address); // 0x14023c910
std::uintptr_t Render_Terrain_Passes_SU(void* object,void* input,void* argument); // 0x140190770
void Flash_Type_Command_Button_SU(void* object,void* type); // 0x1402f5000
bool Update_Object_Key_Lists_SU(void* self,void* required,void* object,void* remove,void* add); // 0x14070c080
void Validate_Detection_Ability_SU(void* object); // 0x1406f70a0
}
