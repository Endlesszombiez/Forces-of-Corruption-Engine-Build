#pragma once
#include <cstdint>
namespace leaf {
void* Assign_String_TA(void* self,const char* source,std::uint64_t count); // 0x140022730
void* Insert_Dword_Reallocate_TA(void* self,void* position,const std::uint32_t* value); // 0x140045480
void* Grow_Qwords_Fill_TA(void* self,std::uint64_t count,const std::uint64_t* value); // 0x1404d1160
void* Grow_Qwords_Zero_TA(void* self,std::uint64_t count); // 0x1400e5090
void* Insert_Record72_TA(void* self,void* position,const void* value); // 0x1401b0a30
void* Insert_Reference_Reallocate_TA(void* self,void* position,void* const* value); // 0x1404d0e10
void Grow_Animation_Flags_TA(void* self,std::uint64_t count); // 0x140148070
void Grow_String_Pairs_TA(void* self,std::uint64_t count); // 0x140079da0
void Resize_Lua_Tuples_TA(void* self,std::uint64_t count); // 0x140582c70
void Resize_Member_Records_TA(void* self,std::uint64_t count); // 0x14051fb70
void Resize_Records10_TA(void* self,std::uint64_t count); // 0x1401a4d60
void* Tree_Vector_Value_TA(void* self,const std::int32_t* key); // 0x1403f3520
void* Construct_Select_Event_TA(void* self); // 0x1403ac9d0
void* Destroy_Loading_Thread_TA(void* self); // 0x140092850
std::uintptr_t Validate_Activation_Ranges_TA(void* self); // 0x140702110
bool Path_Has_Flag16_TA(void* self); // 0x1403970c0
void Set_View_Position_TA(void* self,std::uintptr_t pass_rdx,std::uintptr_t pass_r8,std::uintptr_t pass_r9); // 0x1402b3e00
void* Construct_Space_Mode_TA(void* self); // 0x1404d6ba0
void* Get_Object_Vector_Cache_TA(void* self,void* object); // 0x1404eb320
void Handle_Invasion_Selection_TA(void* self); // 0x1403d62a0
void Send_Debugger_Output_TA(void* self,std::uint32_t kind); // 0x140250040
std::uint8_t Screen_Terrain_Point_TA(void* self,std::int32_t x,std::int32_t y,float* output); // 0x1403bb2d0
std::uintptr_t Draw_Ribbon_TA(void* self); // 0x140154f00
void Test_Save_Pointer_Linkage_TA(); // 0x1401fed20
void Initialize_Direction_Samples_TA(); // 0x140231e70
void Append_Production_Costs_TA(void* self,void* object,void* input,void* output,void* reference); // 0x14061ad20
bool Remove_Group_Object_TA(void* self,void* object); // 0x1405ff610
}
