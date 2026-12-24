#pragma once
#include <cstdint>
namespace leaf {
void* Copy_Draw_Primitive_LU(void* self,const void* source); // 0x14026ec70
void* Construct_Draw_Primitive_LU(void* self,float left,float top,float right,float bottom); // 0x14026ecf0
bool Destroy_Draw_Primitive_LU(void* self); // 0x14026edd0
void* Register_Draw_Primitive_LU(void* object); // 0x14026f3c0
void* Destroy_Raster_Owner_LU(void* self); // 0x14026ff60
void Refresh_Light_Directions_LU(void* self); // 0x1402774f0
void Destroy_Key_List_LU(void* self); // 0x14027ea70
void* Construct_Selection_Record_LU(void* self); // 0x14029a070
void* Destroy_Selection_Record_LU(void* self); // 0x14029aa30
void* Type_String_Or_Default_LU(void* self,std::uint32_t index); // 0x1402c8160
void* Clear_Type_Collections_LU(void* self); // 0x1402c90f0
std::uintptr_t Forward_Position_Key_LU(void* self,float* position,float x,float y,float z,std::uint8_t polar,void* object,std::uint8_t flag,std::uint8_t attached); // 0x1402cd8f0
std::uintptr_t Forward_Rotation_Key_LU(void* self,float* position,float x,float y,float z,std::uint8_t polar,void* object,std::uint8_t flag,std::uint8_t attached); // 0x1402cd910
void Destroy_Named_Record_LU(void* self); // 0x1402db920
void* Erase_Tree_Node30_LU(void* self,void* value); // 0x140320270
void* Move_String_Records40_LU(void* first,void* last,void* output); // 0x140325d50
void Remove_Object_From_Group_LU(void* self,void* value); // 0x14035cf20
void Rebuild_Global_Object_List_LU(void* self,std::uint8_t populate); // 0x14035e7f0
void* Construct_Special_Ability_Manager_LU(void* self); // 0x14037b430
void* Scale_Word_Pair_LU(void* self,const void* value); // 0x1403b7e60
void* Construct_State_Record_LU(void* self); // 0x1403c5c90
void* Construct_Formation_LU(void* self); // 0x14040d0d0
void* Construct_Waypoint_Line_LU(void* self); // 0x1404285a0
void* Construct_Repair_Hardpoint_Event_LU(void* self); // 0x140430750
void Append_Object_To_Global_Vector_LU_Entry(void* self); // 0x140502c50
}
