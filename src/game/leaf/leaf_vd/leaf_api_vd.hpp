#pragma once
#include <cstdint>
namespace leaf {
void Initialize_Retreat_Dialog_VD(); // 0x1400dc410
void Initialize_Single_Player_Menu_VD(); // 0x1400e9450
void* Create_Emitter_Type_Conversion_VD(); // 0x1402641c0
void Reload_Shaders_VD(std::uint8_t force); // 0x14018a530
void* Load_Shader_File_VD(const char* name,const char* extension); // 0x14018ada0
void Add_Internet_Player_VD(void* self,void* player); // 0x140071630
void Reset_World_Fog_VD(void* self,std::uintptr_t pass_rdx,std::uintptr_t pass_r8,std::uintptr_t pass_r9); // 0x1404d7d10
float Draw_Selection_Timers_VD(void* self); // 0x14003c9e0
void Initialize_Auto_Resolve_Vote_VD(std::int32_t mode); // 0x140086550
void Initialize_Host_Options_VD(std::uint8_t flag); // 0x1400a5640
void Update_List_Row_Rendering_VD(void* self); // 0x1401d02a0
std::uint32_t Start_Map_Transfers_VD(); // 0x1400cb330
}
