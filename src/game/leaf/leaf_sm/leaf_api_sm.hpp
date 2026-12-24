#pragma once
#include <cstdint>
namespace leaf {
void Destroy_Story_Fields_SM(void* self); // 0x14052d9a0
std::uint64_t Reallocate_Ref_Records24_SM(void* self,std::uint64_t count); // 0x140584870
void* Reallocate_Ref_Records16_SM(void* self,std::uint64_t count); // 0x140104630
void* Insert_Name40_SM(void* self,void* position,void* value); // 0x1403254b0
void* Insert_Name56_SM(void* self,void* position,const void* value); // 0x140388100
void* Insert_Rect32_SM(void* self,void* position,const void* value); // 0x140438330
void* Insert_Name_Map64_SM(void* self,void* position,const void* value); // 0x1404e0d70
void* Insert_Flag12_SM(void* self,void* position,const void* value); // 0x14040b550
void* Grow_Two_String80_SM(void* self,std::uint64_t count,const std::uint8_t* tag); // 0x140250a60
void* Insert_Owned80_SM(void* self,void* position,const void* value); // 0x140729200
void Insert_Qword_Range_SM(void* self,void* position,const void* first,const void* last); // 0x1406be0c0
void* Reset_Storage16_SM(void* self,std::uint64_t count); // 0x14002d360
void Compute_Event_Dependencies_SM(void* self); // 0x140452d70
std::uint32_t Receive_Load_Progress_SM(); // 0x1400ca620
void Send_Load_Progress_SM(float amount); // 0x1400ca410
void Move_Word_Records40_SM(void* self,std::int32_t destination,std::int32_t source,std::uint32_t count); // 0x14021eb10
bool Evaluate_Frame_Time_SM(void*,void* context,double* output); // 0x1406e1f20
bool Evaluate_Nearest_Enemy_SM(void* self,void* context,double* output); // 0x14065bd10
void* Get_Or_Insert_String_Value_SM(void* self,void* key); // 0x1403f3610
void Reward_Story_Elements_SM(void* self); // 0x1404624e0
void Update_Player_List_Color_SM(void* self); // 0x1400b3830
std::uint32_t Load_Terrain_Colors_SM(void* self,void* reader); // 0x1403b9cc0
void Resolve_Shell_References_SM(void* self); // 0x14034d1d0
void Remove_Group_Object_SM(void* self,void* removed); // 0x1406ab4d0
void Reload_Changed_Textures_SM(void* self,std::uint8_t force); // 0x140142bd0
void Render_Bloom_SM(void* self); // 0x140183a30
void Service_Packets_SM(void* self); // 0x140206940
}
