#pragma once
#include <cstdint>
#include <string>
namespace leaf {
void Clear_Hardware_Profile_Registry_CU(); // 0x14025fd10
bool Euler_Angles_Within_CU(const float*,const float*,float); // 0x14020ae40
void* Initialize_Three_Empty_Records_CU(void*); // 0x1402115c0
void* Assign_Referenced_Record_CU(void*,const void*); // 0x140263c40
void Set_Default_Hardware_Options_CU(void*); // 0x14025d7c0
bool Write_Length_Byte_String_CU(void*,const char*); // 0x140204c90
bool Skip_Xml_Whitespace_CU(void*); // 0x14023ae00
void Release_Update_Lock_CU(void*); // 0x140229fa0
void Select_List_Item_By_ID_CU(void*,std::int32_t); // 0x1401d1370
void Reset_List_Scroll_CU(void*); // 0x1401d1690
void Find_Next_Text_Boundary_CU(void*,std::int32_t,std::int32_t*); // 0x1401d2350
void Remove_Resource_Token_CU(void*); // 0x1402589e0
void Remove_Alternate_Resource_Token_CU(void*); // 0x1402599e0
void Resize_Reference_String_Records_CU(void*,std::uint64_t); // 0x1402490c0
void Resize_Hash_Records_CU(void*,std::uint64_t); // 0x140257710
bool Decrement_Hashed_Count_CU(void*,std::uint64_t); // 0x14022bab0
bool Update_Nearest_Ray_Plane_Hit_CU(const void*,const void*,void*); // 0x14020c180
std::uint32_t Lua_Set_Hook_CU(void*,void*,std::int32_t,std::uint32_t); // 0x1407bb640
std::uint32_t Lua_Get_Stack_CU(void*,std::int32_t,void*); // 0x1407bb5c0
void Enable_Lua_Debug_Hooks_CU(void*,std::uint8_t); // 0x140251650
void Disable_Lua_Debug_Hooks_CU(void*); // 0x1402517b0
std::int32_t Query_Last_Lua_Stack_Line_CU(void*,std::int32_t); // 0x140252060
float* Lookup_Second_Color_CU(void*,float*,std::uint32_t);
float* Lookup_First_Color_CU(void*,float*,std::uint32_t);
void Dispatch_Named_Dialog_Entry_CU(void*,std::int32_t,const std::string*,void*,std::uint32_t,void*,void*,std::uint32_t,std::uint8_t,std::uint8_t,std::uintptr_t);
void Query_Projection_Extents_CU(void*,float*,float*,float*,float*,std::uint32_t*,std::uint32_t*);
float Cubic_Curve_Speed_CU(void*,float);
void** Create_Winsock_Async_Socket_CU(void** output,const void* configuration); //0x140227030
float Restore_Audio_Fade_Channel_CU(void* self,std::uint32_t index); //0x14021cfa0
void Reset_Lua_Debugger_State_CU(); //0x140253640
void* Construct_Trackbar_Slider_CU(void* self); //0x1401d49e0
char* Format_Game_Build_Timestamp_CU(std::uint8_t timeOnly,std::uint8_t dateOnly); //0x14021d7e0
void* Copy_And_Register_Text_Record_CU(void* self,const void* source); //0x14026ccb0
void Build_Frustum_Query_Chain_CU(void* self,const void* planes); //0x14020e9f0
void Destroy_Secondary_Render_Vector_Items_CU(void* self,void* vector); //0x1401f7020
void Append_Numeric_Token_CU(void* self,std::int32_t value); //0x140203ee0
}
