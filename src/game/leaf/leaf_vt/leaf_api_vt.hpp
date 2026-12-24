#pragma once
#include <cstdint>
namespace leaf {
void Destroy_Perception_Bindings_VT(void* self); // 0x1403ef220
void Format_Command_Message_VT(void* self,const char* prefix,const char* format,char* arguments); // 0x14007dbf0
void Destroy_Tree_Cull_VT(void* self); // 0x14020e440
void* Copy_Object_Key_Map_VT(void* self,const void* source); // 0x140496640
bool Can_Apply_Special_Action_VT(void* self,void* source,void* target); // 0x140717b50
bool Can_Apply_Attached_Action_VT(void* self,void* source,void* target); // 0x140706410
std::uint32_t All_Contained_Noncombat_Heroes_VT(void* self,void* object); // 0x140434630
std::uintptr_t Is_Noncombat_Hero_VT(void* object); // 0x14039ae40
void Print_Task_Bindings_VT(void* self,void* bindings); // 0x14064cc50
void Print_Lua_Bindings_C_VT(void* self,void* bindings); // 0x14066da80
void Print_Lua_Bindings_B_VT(void* self,void* bindings); // 0x140730670
std::uint32_t Load_Target_State_VT(void* self,void* context,void* reader); // 0x1406af4e0
std::uint32_t Load_Path_State_VT(void* self,void* context,void* reader); // 0x1406a12f0
bool Dispatch_Primary_Events_VT(void* self,void* object,void* argument); // 0x1402e5740
bool Dispatch_Secondary_Events_VT(void* self,void* object,void* argument); // 0x1402e6b20
std::uintptr_t Remove_Scene_Node_VT(void* self,void* object); // 0x14047fbe0
void* Get_Players_In_Game_VT(void* self,void* name); // 0x140335ae0
void Update_Path_Displays_VT(void* self); // 0x1405392d0
void Sort_Ascending_Values_VT(void* first,void* last,std::int64_t budget,std::uint8_t unused); // 0x14016e840
std::uint32_t Load_Global_Lua_Names_VT(void* reader); // 0x1402563a0
void Remove_Named_Text_VT(void* self,const char* name); // 0x1402ff290
void Commit_Slice_VT(void* self,std::int32_t index); // 0x1403e4450
void Write_Particle_Vertices_VT(void* self,const void* camera,void* output); // 0x140170130
void Refresh_Contained_Controls_VT(void* self); // 0x1403e2cf0
}
