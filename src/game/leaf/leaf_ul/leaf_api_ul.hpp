#pragma once
#include <cstdint>
namespace leaf {
void Register_Hardpoint_Target_In_Range_UL(); // 0x14001b1c0
void Register_Space_Conflict_Begin_UL(); // 0x14001c5f0
bool Find_Nearest_Neutral_Distance_UL(void* self,void* script,double* distance); // 0x14072d590
bool Read_Shadow_State_UL(void* self,void* reader,std::uint8_t* overall); // 0x140680f20
void Replace_Story_Planet_Names_UL(void* self,const void* match,const void* replacement); // 0x14045def0
void Clear_Deleted_Target_UL(void* self,void* object,void* target); // 0x1405661f0
void Update_Shadow_Target_UL(void* self,void* object,std::uint32_t frame); // 0x1406fbb20
bool Evaluate_Player_Name_UL(void* self,void* script,double* output); // 0x14065e090
bool Evaluate_Production_Count_UL(void* self,void* script,double* output); // 0x1407364d0
void Reset_Grid_Storage_UL(void* self); // 0x1405a3960
void Set_Edit_Text_UL(void* self,const void* text,void* source,std::uint8_t image,std::uint8_t flag); // 0x140278c70
void Accumulate_Plan_Object_States_UL(void* self,void* object); // 0x14072aad0
void Destroy_AutoResolve_UL(void* self); // 0x1404910c0
void Remove_NAT_Mapping_UL(void* self,std::uint16_t port,const void* protocol); // 0x140224370
void Parse_Listbox_UL(void* parser,void* owner,void* iterator); // 0x1401de400
bool Save_Game_Name_Unchanged_UL(); // 0x1400df590
std::uint32_t Delete_Save_Game_UL(void* self,std::int32_t index); // 0x1400545f0
void* Insert_Key_List_Record_UL(void* self,void* position,const void* value); // 0x1403c4b00
void Resize_Terrain_Shadows_UL(void* self,std::uint32_t count,std::uint8_t set_count,std::uint8_t preserve); // 0x140139f20
void Set_Lobby_Map_UL(void* self,const void* name); // 0x140070f70
void Replace_Draw_Text_UL(void* self,const void* text,std::int32_t index); // 0x14007ec00
bool Compress_And_Send_UL(void* self,const void* name); // 0x14022ed30
void Refresh_Battle_Units_UL(); // 0x14008b840
bool Launch_Selected_Mod_UL(); // 0x1400248b0
bool Open_Firewall_Port_UL(void* self,std::uint16_t port,const void* protocol); // 0x1402234e0
void* Copy_Internet_Players_UL(void* self); // 0x14006f070
void Flush_Render_Batches_UL(void* self,std::int32_t buffer); // 0x14013aaa0
void Initialize_Perception_Grid_UL(void* self,const float* minimum,const float* maximum,std::int32_t width,std::int32_t height); // 0x140657fc0
void Create_Player_Sky_UL(void* self); // 0x1400356b0
void Rebuild_Tiled_Control_UL(void* self); // 0x1401f2360
bool Update_Movement_Speed_UL(void* self); // 0x140638f40
void Subdivide_Spline_Path_UL(void* self,const float* from,const float* to,float amplitude,float spacing,void* object,std::int32_t mode,std::uint8_t ground_last,std::uint8_t keep_last); // 0x1404c9990
void* Find_First_Archive_File_UL(void* self,const char* pattern,void* find_data); // 0x140217e80
}
