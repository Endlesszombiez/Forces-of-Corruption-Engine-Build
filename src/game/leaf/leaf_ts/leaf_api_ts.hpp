#pragma once
#include <cstdint>
namespace leaf {
void Restore_Signal_Listeners_TS(void* self); // 0x140221810
void Queue_Priority_Text_TS(const void* text,const float* color); // 0x1402e0550
std::uintptr_t Draw_Mesh_Passes_TS(void* mesh,void* passes); // 0x1401809b0
std::uint32_t Draw_Buffer_Passes_TS(std::int32_t topology,void* passes); // 0x1401800a0
bool Bind_Index_Buffer_TS(std::uint64_t key); // 0x140176d90
void* GUIGadgetEditboxClass_Delete_TS(void* self,std::uint32_t flags); // 0x1401e4260
bool Query_Production_Time_TS(void* self,void* query,double* result); // 0x14065ba10
void Update_Terrain_Shadow_TS(void* self); // 0x140035560
std::uint32_t Load_Story_Indices_TS(void* self,void* reader); // 0x14045b550
void Associate_Named_Gadget_TS(void* self,void* gadget); // 0x1402de080
void* Fill_Bit_Gap_TS(void* self,void* result,const void* position,std::int64_t count,const std::uint8_t* value); // 0x1403f2980
void Append_Type_Selections_TS(void* self,std::uintptr_t unused,void* object); // 0x14052b690
bool Initialize_Line_Effect_TS(void* self,const float* start,const float* end,const char* texture,const float* color,std::uint32_t mode); // 0x140428b50
void Collect_Eligible_Objects_TS(std::uintptr_t unused,void* type,void* output,void* allowed_type); // 0x14056c540
bool Compute_Path_Edge_Cost_TS(void* self,void* const* start,void* const* end,std::uintptr_t unused,float* result); // 0x1405a6940
void* Take_Blocking_Result_TS(void* self); // 0x140723d00
std::uint32_t Load_Animation_Fields_TS(void* self,void* reader); // 0x140342de0
void Resize_String_Value_Array_TS(void* self,std::int32_t count,std::uint8_t activate,std::uint8_t preserve); // 0x1404798c0
void Process_Script_Suspended_TS(void* self,void* connection,void* packet); // 0x14024ef30
void Refresh_Lua_Search_Path_TS(); // 0x140242f20
void Trim_Overlapping_Paths_TS(std::uintptr_t unused,void* object,float distance); // 0x140684100
bool Begin_Connection_TS(void* self,const void* address,const char* name,void* handler,std::uint16_t port,const char* peer); // 0x140209900
void Service_Connection_TS(void* self); // 0x140209ac0
void Close_Firewall_Ports_TS(void* self,std::uint8_t authorize); // 0x140223b60
void Refresh_Speech_Sample_TS(); // 0x1400f9af0
void Index_Referenced_Objects_TS(void* self,void* object); // 0x1405049e0
void Populate_Steam_Lobbies_TS(void* self,const std::int32_t* count); // 0x140072800
void* Query_Owned_Objects_Inactive_TS(void* self); // 0x1406ae6a0
void Service_Sound_Instances_TS(void* self); // 0x1402d7450
void Draw_Debug_Cross_TS(void* self,const float* center); // 0x140416b40
void Draw_Debug_Path_TS(void* self,void* path); // 0x1405a0d20
bool Turn_Along_Direction_TS(void* self,const float* direction); // 0x140625620
void Configure_Object_Icon_TS(std::uintptr_t unused,void* button,void* object,void* type,std::int32_t quantity,std::uint8_t known,std::uint8_t big,std::uint8_t flag); // 0x1403095c0
std::uint32_t Compute_Path_Widths_TS(void* self,void* output); // 0x1404138b0
void Refresh_Production_Choices_TS(void* self); // 0x1403e6ff0
}
