#pragma once
#include <cstdint>
namespace leaf {
void* Pick_Global_Object_ST(const float* point); // 0x140037720
std::uintptr_t Move_Append_Keyed_Text_ST(void* self,void* value); // 0x14051f7e0
void Reset_Pair64_Storage_ST(void* self,void* storage,std::uint64_t count,std::uint64_t capacity); // 0x140619de0
void Discard_And_Grow_Dwords_ST(void* self,std::uint64_t count); // 0x1401a4af0
void Grow_Filled_Dwords_ST(void* self,std::uint64_t count,const std::uint32_t* value); // 0x1403ee880
void Grow_String_Vector_ST(void* self,std::uint64_t count); // 0x140147cf0
void Discard_And_Grow_Owned40_ST(void* self,std::uint64_t count); // 0x140378f70
void Grow_Record40_Vector_ST(void* self,std::uint64_t count); // 0x140596540
void* Grow_Insert_String_ST(void* self,std::uint64_t extra,std::uintptr_t,std::uint64_t position,const char* text,std::uint64_t length); // 0x140057d10
void* Append_WString_ST(void* self,const wchar_t* text,std::uint64_t length); // 0x14002d480
void Assign_Member_WString_And_Tidy_ST(void*,void* object,void* source); // 0x1404344d0
void* Find_Current_Global_Child_ST(void* self,std::int32_t id); // 0x1404b06d0
void Remove_Global_Child_ST(void* self,void* object); // 0x1404b0a10
void* Copy_Reference_Collections_ST(void* self,const void* source); // 0x1400ccd60
void* Select_Hierarchy_Name_ST(void*,void* output,void* object,const void* names); // 0x14048cf60
std::int32_t Detect_Language_ST(); // 0x140200090
void Detach_Retreat_Object_ST(void* self,void* object); // 0x14033fd40
bool Add_Persistent_Position_ST(void* self,void* type,const float* point,std::uint32_t kind,std::uint32_t value); // 0x1404b6c70
bool Add_Persistent_Object_ST(void* self,void* object); // 0x1404b7090
void Read_Two_Name_Records_ST(void* self,void* packet,void* stream); // 0x14024e230
void Apply_Circle_Border_ST(void* self,void* object); // 0x14056af70
bool Is_Animation_At_End_ST(void* object); // 0x14039a180
void* Destroy_Packet_Reference_List_ST(void* self); // 0x1402095d0
std::uint32_t Initialize_Packet_Handler_ST(void* self,std::uint16_t port,std::uint8_t usePrivate); // 0x1402056d0
void Position_Interface_Object_ST(void* self,const void* data); // 0x14031d5d0
bool Set_Pending_Object_ST(void* self,void* object,float value,std::int32_t delay); // 0x1403f6520
void Validate_Galactic_Ability_ST(void* self); // 0x14070af70
void Draw_Animated_Spline_ST(void* self); // 0x140154c30
}
