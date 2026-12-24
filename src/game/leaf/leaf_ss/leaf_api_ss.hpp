#pragma once
#include <cstdint>
namespace leaf {
void* Delete_Adjusted_Scene_SS(void* self,std::uint32_t flags); // 0x14019a2fc
void* Insert_Qword_Reallocate_SS(void* self,void* position,const void* value); // 0x14016bfb0
void* Insert_Pair32_Reallocate_SS(void* self,void* position,const void* value); // 0x14050c710
void* Insert_Record20_Reallocate_SS(void* self,void* position,const void* value); // 0x14027d820
void* Insert_Record16_Reallocate_SS(void* self,void* position,const void* value); // 0x140619fb0
void Resize_RefPair_Reallocate_SS(void* self,std::uint64_t count); // 0x1402496e0
void* Insert_Record52_Reallocate_SS(void* self,void* position,const void* value); // 0x14054df80
void* Insert_NameRecord40_Reallocate_SS(void* self,void* position,const void* value); // 0x1405143e0
void Resize_ScriptRecord64_Reallocate_SS(void* self,std::uint64_t count); // 0x140241bb0
void Resize_LuaRecord80_Reallocate_SS(void* self,std::uint64_t count); // 0x1406be530
void* Insert_NameString48_Reallocate_SS(void* self,void* position,void* value); // 0x1405148d0
std::uint32_t Packet_Thread_Loop_SS(void* self); // 0x1402060b0
void Initialize_Processor_Power_SS(); // 0x140048f20
bool Broadcaster_Player_Active_By_Name_SS(void* self,const void* name); // 0x1403360b0
void Dump_Effect_Parameters_SS(void* self); // 0x1401aef10
void Extract_Path_Basename_SS(void*,const void* path,void* output); // 0x140078b40
void FreeStore_Receive_Movement_Signal_SS(void* self,void*,std::uint32_t signal); // 0x14071fe60
void* Sample_Mesh_World_Position_SS(void* self,float* position,float* normal,std::uint8_t alternate); // 0x14014ce10
void Refresh_Player_List_Dialog_SS(void* self); // 0x1400b3950
void Dispatch_Contained_GUI_Index_SS(void* context,void* object,void* type,std::int32_t index); // 0x1403e0eb0
void Update_Bandwidth_Rates_SS(std::uint32_t now); // 0x14021e7b0
void Update_Selection_Component_Position_SS(void* self,const float* requested); // 0x1402fcf70
void* Find_Filtered_Cached_Object_SS(void* self,std::int32_t category,std::int32_t mask,const void* excluded,const void* included); // 0x14073f710
std::uint32_t Read_Named_Records_SS(void* self,void* input); // 0x1404c5da0
void Advance_Pack_Position_SS(void* self); // 0x140406e30
void Update_Path_Speed_SS(void* self,void* target); // 0x140421cc0
void Rebuild_Object_Grid_SS(void* self,const float* bounds,std::int32_t cell_size,std::uint32_t mode,std::uint32_t mask,std::uint8_t flag); // 0x1404fa7b0
std::uintptr_t Draw_Buffer_Effect_SS(std::int32_t vertex_buffer,std::uint32_t first,std::int32_t index_buffer,std::int32_t start_index,std::uint32_t vertices,std::int32_t count,std::int32_t kind,void* effect); // 0x140180b90
std::uintptr_t Draw_Distortion_Effect_SS(void* self); // 0x140183d80
void Reset_Motion_Transition_SS(void* self,float duration,float blend); // 0x14049abe0
void Update_Scrollbar_Mouse_SS(void* self,void* input); // 0x1401ed890
void* Reassemble_Packet_SS(void* self,std::uint8_t requeue); // 0x14023dab0
void Rebuild_Text_Textures_SS(void* self); // 0x14026d3c0
void Issue_Transport_Orders_SS(void* unused,void* source,void* destination); // 0x1403d5640
}
