#pragma once
#include <cstdint>
namespace leaf {
std::int32_t Refresh_Global_Scaled_Count_SP(); // 0x1404b1ff0
bool Connection_Error_Callback_SP(void* object,std::int32_t error); // 0x14020a6f0
void* Delete_AI_Build_Task_Reference_List_SP(void* object,std::uint32_t flags); // 0x140524d20
void Reallocate_Empty_Record16_Vector_SP(void* object,std::uint64_t requested); // 0x1403ee4c0
bool Handle_Key_Release_SP(void* object,std::int32_t key); // 0x140033580
void Pack_Terrain_Normal_SP(void* object); // 0x1401524a0
}
namespace leaf {
void Assign_Words24_Vector_SP(void* object,const void* first,const void* last); // 0x1403666d0
void Assign_Record104_Vector_SP(void* object,const void* first,const void* last); // 0x14040a860
void Assign_Named40_Vector_SP(void* object,void* first,void* last); // 0x1405a5a80
}
namespace leaf {
void Set_Player_Relations_SP(void* object); // 0x140294360
void Reset_Player_Relations_SP(void* object); // 0x140297300
std::uint64_t Read_Xml_Name_Values_SP(void* object,void* cursor); // 0x1401c6c10
void Set_Word40_Dynamic_Capacity_SP(void* object,std::int32_t requested,std::uint8_t set_count,std::uint8_t copy_old); // 0x14021ec90
}
namespace leaf {
void* Get_Cursor_Position_SP(void* object,void* output); // 0x14034c7a0
void Draw_Spline_Points_SP(void* object); // 0x1401581a0
std::int32_t Collect_Retreatable_Units_SP(void* object,std::int32_t owner); // 0x140534d90
void Apply_Render_Bindings_SP(void* object,void* context_a,void* context_b); // 0x1401af410
void Detach_All_Behaviors_SP(void* object); // 0x1403a52f0
}
namespace leaf {
bool Check_Path_Facing_SP(void* object,std::uint32_t* error); // 0x1405adb50
bool Add_Weighted_Object_Key_SP(void* object,void* unit,void* list); // 0x14070be20
void Create_Object_Link_Line_SP(void* object,std::uint32_t id,std::uint32_t index); // 0x1403fce00
}
namespace leaf {
bool Receive_Sequenced_Packet_SP(void* object,void* packet); // 0x14023c650
void Collect_Marshaller_Records_SP(void* object,void* owner); // 0x14072a3b0
}
namespace leaf {
void Emit_Particle_Vertices_SP(void* object,void* camera,void* output,std::uint8_t advance); // 0x140162c60
}
namespace leaf {
void Position_Command_Components_SP(void* object); // 0x140301d00
}
namespace leaf {
void Set_Camera_Transition_Keys_SP(void* object,void* unit,void* origin_unit,const float* destination,float* out_camera); // 0x1404a0b00
}
