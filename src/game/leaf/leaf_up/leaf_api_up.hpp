#pragma once
#include <cstdint>
namespace leaf {
void Refill_Lua_Array_Pool_UP(); // 0x140248890
void Draw_Camera_Group_UP(void* self); // 0x140362c30
bool Set_Text_Cursor_UP(void* self,std::uint8_t enabled); // 0x14007ee80
bool Start_Connection_UP(void* self); // 0x140207d40
void Post_Tutorial_Selection_UP(void* self,void* object,std::int32_t player); // 0x14032f1b0
void Post_Story_Value_UP(void* self,void* object,std::int32_t value); // 0x140327110
std::uintptr_t Format_Object_Name_UP(void* self,void* output); // 0x140581c60
std::uint32_t Collision_Cell_Index_UP(void* self,const std::int32_t* point,std::int32_t layer); // 0x14050e6c0
std::uint32_t Collision_Cell_Value_UP(void* self,const std::int32_t* point,std::int32_t object,std::int32_t layer); // 0x14050ead0
void Remove_Lobby_Player_UP(void* self,void* key); // 0x140073e40
std::uint32_t Get_Selected_Player_UP(void* self,void* text,void* first,void* second,std::uintptr_t* extra); // 0x1401ce9b0
void Initialize_Player_Mode_UP(void* self,void* mode); // 0x140285760
void Notify_Filtered_Events_UP(void* self,void* argument); // 0x14037bcb0
std::int32_t Count_Matching_Events_UP(void* self,std::int32_t kind,void* argument); // 0x14037bf50
std::uintptr_t Dispatch_Named_Event_UP(void* self,const char* name,void* argument,std::uintptr_t pass_r9); // 0x14037c430
bool Activate_Pending_Events_UP(void* self,void* argument); // 0x14037d7f0
bool Query_Events_UP(void* self,void* argument); // 0x14037ce30
void Clear_Selection_Notify_UP(void* self,std::uintptr_t pass_rdx,std::uintptr_t pass_r8,std::uintptr_t pass_r9); // 0x1402e7780
void Initialize_Global_Perception_Grid_UP(const float* minimum,const float* maximum,std::int32_t width,std::int32_t height); // 0x1404dcfd0
void Clear_Terrain_Shadows_UP(); // 0x140136eb0
void Destroy_Path_Storage_UP(void* self); // 0x140440d90
void Clear_Waypoint_References_UP(void* self,std::uintptr_t pass_rdx,std::uintptr_t pass_r8,std::uintptr_t pass_r9); // 0x14003e8b0
void Resize_Grid_Arrays_UP(void* self); // 0x14067cc40
void Copy_Object_Ids_UP(void* self,void* input,void* object); // 0x1403c4a30
bool Is_Collision_Compatible_UP(void* self,void* object,void* target); // 0x1406835c0
std::uint32_t Remove_Owner_Modifiers_UP(void* self,void* object); // 0x1407046e0
void Remove_Surface_Effect_UP(void* self,void* object); // 0x1405efbe0
void Update_Local_Profile_UP(void* self,void* profile,std::uint8_t changed); // 0x1403330e0
void* Find_Localized_Text_UP(void* self,const char* key); // 0x1401fa460
void Log_Lua_Message_UP(void* self,const char* format,...); // 0x140248420
void* Copy_Internet_Player_UP(void* self,const void* source); // 0x14007ae70
void Resize_Internet_Players_UP(void* self,std::uint32_t requested,std::uint8_t set_count,std::uint8_t preserve); // 0x14002ced0
void* Construct_Icon_Component_UP(void* self,void* owner); // 0x1403492e0
bool Set_Pending_Request_UP(void* self,std::int32_t id,std::int32_t mode,std::int32_t index,const void* first,void* second,std::uintptr_t context,const void* extra,std::uint8_t flag168,std::uint32_t value16c,std::uint8_t flag170,std::uint8_t flag171,std::uint32_t value174,std::uint8_t flag179,std::uint8_t flag17a); // 0x14028bd70
std::uint32_t Update_Trade_Route_Modifier_UP(void* self,void* object,void* input,std::int32_t* output); // 0x1403f6df0
void Append_Nested_Strings_UP(void* self,void* source); // 0x140451330
} // namespace leaf
