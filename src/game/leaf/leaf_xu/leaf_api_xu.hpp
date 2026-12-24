#pragma once
#include <cstdint>
namespace leaf {
void Refresh_Server_List_XU(std::int32_t dialog); // 0x1400c1ce0
bool Load_Map_Environment_XU(void* self,void* reader,std::uint8_t flag,std::int32_t kind,std::uint32_t extra); // 0x1404d80b0
void Build_Movement_Spline_XU(void* self,void* object); // 0x1404c91a0
std::uintptr_t Render_Terrain_Effects_XU(void* self,void* context); // 0x140192ea0
void Update_Widget_Animation_XU(void* self,float delta); // 0x14034ff70
void Build_Rectangle_Tree_XU(void* self,void* pointers,std::int32_t axis,std::uint32_t first,std::uint32_t last); // 0x1406b1000
std::uint32_t Load_Named_State_XU(void* self,void* reader); // 0x1405a9100
void Build_Direction_Spline_XU(void* unused,void* object); // 0x14058c7a0
bool Initialize_Mode_Managers_XU(void* self,std::int32_t mode,std::int32_t tactical); // 0x14035e560
void* Copy_Effect_Description_XU(void* self,const void* source); // 0x14010e5f0
void* Get_Target_Location_Wrapper_XU(void* target,void* script,std::uint8_t flag); // 0x14060e0a0
void Notify_Game_Speed_Changed_XU(void* self); // 0x14004a040
void Display_Current_Event_XU(); // 0x140065560
void* Construct_Land_Task_Force_XU(void* self); // 0x1406e8b80
bool Register_Game_Force_Evaluators_XU(void* self); // 0x1406e3d40
void Broadcast_Save_Game_List_XU(void* self); // 0x140078640
bool Initialize_Tactical_Evaluators_Thunk_XU(void* self); // 0x140734770
bool Add_Selected_Object_XU(void* self,void* object,std::uint8_t append,std::uint8_t audio); // 0x14003a1b0
std::uint32_t Load_Saved_State_XU(void* self,void* reader); // 0x14055c660
void Stop_Team_Members_XU(void* self,std::uint32_t owner); // 0x14062fee0
void Advance_Spline_Times_XU(void* self,float delta); // 0x1401562c0
}
