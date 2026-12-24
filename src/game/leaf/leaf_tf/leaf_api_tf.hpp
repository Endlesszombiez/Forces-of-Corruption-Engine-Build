#pragma once
#include <cstdint>
namespace leaf {
void Update_Video_Option_Controls_TF(); // 0x140128130
void Rebuild_Window_Border_TF(void* self); // 0x1401f8660
std::uint32_t Read_Lobby_Info_TF(void* self,std::uint64_t lobby,void* output); // 0x1400750e0
std::uint32_t Query_Order_Range_TF(void* self,void* object,void* target,float* range); // 0x1404160a0
void Update_Language_Sample_Text_TF(); // 0x1400e8990
void Broadcast_Map_Download_State_TF(); // 0x1400c8d80
void Initialize_Particle_TF(void* self,std::int32_t index,std::int32_t mesh_index); // 0x140164690
void Populate_Language_List_TF(); // 0x1400e6ac0
void Update_Production_Icons_TF(); // 0x14031a940
void* Copy_Text_Crawl_TF(void* self,const void* source); // 0x1405d8840
bool Update_Catalog_By_Crc_TF(void* self,void* source); // 0x140238be0
void Initialize_Perception_Nodes_TF(void* self); // 0x1404dbca0
std::uint32_t Append_Object_Action_TF(void* self,void* object); // 0x140711720
void Draw_Cached_Vertices_TF(void* self); // 0x1402ce700
void* Insert_String_Integer_TF(void* self,void* result,void* input); // 0x14006ab50
void* Initialize_Effect_Defaults_TF(void* self); // 0x1405c20b0
void* Reset_Render_Children_TF(void* self); // 0x1401d0fe0
float Maximum_Production_Time_TF(void* self,void* key); // 0x140525200
std::uint32_t Load_Id_List_TF(void* self,void* unused,void* input); // 0x1406a55b0
void Draw_Ribbon_List_TF(void* self,void* flags,void* context); // 0x140190db0
void* Return_Budget_Threshold_TF(void* self); // 0x1406bd300
void* Return_Object_Dead_TF(void* self); // 0x1406a6210
void* Return_Flag44_TF(void* self); // 0x14073ade0
void Set_Object_Float34_TF(float value); // 0x14013eba0
}
