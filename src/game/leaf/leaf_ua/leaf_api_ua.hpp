#pragma once
#include <cstdint>
namespace leaf {
void Update_Global_Drag_Selection_UA(void* component); // 0x140346970
void Append_Dword_UA(void* self,const std::uint32_t* value); // 0x14008cb30
void Apply_Lighting_And_Render_Options_UA(void* self,std::uint32_t mode); // 0x1402754f0
void Append_Triple_UA(void* self,const void* value); // 0x14022fc80
void* Assign_String_UA(void* self,const void* source); // 0x1401dc3c0
bool Allocate_And_Load_Geometry_UA(void* self,void* input); // 0x140189a30
void Set_Shadow_Source_UA(void* self,void* source); // 0x14012fd80
void* Format_Player_Name_UA(void* result,const void* player); // 0x1404dc500
void Assign_Global_Dwords_UA(const void* source); // 0x1402168a0
void Append_Referenced_Object_UA(void* self,void* object); // 0x1406c6630
void Draw_With_Render_State_UA(void* mesh,std::uint32_t index,std::int32_t pass_r8,std::int32_t pass_r9); // 0x140180930
void* Make_Lua_Table_With_Reference_UA(void* object); // 0x140486860
void Refresh_Gadget_Text_UA(void* self); // 0x1401f8500
void Resize_String_UA(void* self,std::uint64_t count,char fill); // 0x140201910
std::uintptr_t Copy_Mapped_Wide_Text_UA(void* self,std::uint32_t key,void* result); // 0x1401cead0
void Resize_Zero_Dwords_UA(void* self,std::uint64_t count); // 0x1401584e0
std::uint32_t Has_Effect_Categories_UA(void* self,void* source,void* target); // 0x1405b20c0
void Append_Empty_Parallel_Records_UA(void* self); // 0x1404100b0
void* Assign_Gadget_State_UA(void* self,void* source); // 0x1401cb2a0
void Resize_Strings_UA(void* self,std::uint64_t count); // 0x140253a40
void Resize_String_Pairs_UA(void* self,std::uint64_t count); // 0x14007cf60
bool Initialize_Connection_Handler_UA(void* self,const char* name,void* handler,std::uint16_t port); // 0x140207b20
void* Insert_String_Range_UA(void* self,std::uint64_t position,const char* source,std::uint64_t count); // 0x140320520
void* Create_Movement_Coordinator_UA(void* self); // 0x140426010
void Blend_Line_Color_UA(void* self,float amount); // 0x1405c31a0
void* Copy_Indexed_Name_And_Bounds_UA(void* self,void* result,std::int32_t index,void* bounds); // 0x140054b50
void Assign_Tooltip_State_UA(void* self,const void* source); // 0x1405c5df0
void Initialize_Collision_Cells_UA(void* self,std::int32_t width,std::int32_t height,float cellWidth,float cellHeight); // 0x1405116c0
void Select_Cinematic_Lighting_UA(void* self,std::uint8_t enable); // 0x1402769a0
bool Erase_Configuration_UA(void* self,std::int32_t index); // 0x1400f50b0
void Remove_Global_Configuration_UA(std::int32_t id); // 0x1400ba890
void* Delete_Custom_Image_UA(void* self,std::uint32_t flags); // 0x1401e9b40
void* Delete_Vertical_Scrollbar_UA(void* self,std::uint32_t flags); // 0x1401ebe90
std::uint32_t Dispatch_Input_To_List_UA(void* self,std::uint32_t kind,std::int32_t key,const float* point,std::uint32_t value); // 0x1401c3660
void Reset_Parallel_Tracking_UA(void* self); // 0x1403f21e0
std::uint32_t Set_Keyed_Modifier_UA(void* self,const std::uint32_t* value,const std::int32_t* index,void* key,const char* name,float duration); // 0x1403fe810
std::uint32_t Append_To_Matching_Lists_UA(void* self,void* object); // 0x1404d2bd0
void Broadcast_Record_Removal_UA(void* self,void* record); // 0x140339630
void Attach_Indexed_Object_UA(void* self,void* object,std::int32_t index); // 0x14012d770
void Reattach_IME_Render_Members_UA(void* self); // 0x1401f3b80
void* Reset_Goal_And_Fractions_UA(void* self,std::uintptr_t pass_rdx,std::uintptr_t pass_r8,std::uintptr_t pass_r9); // 0x1406b87e0
void Update_Interface_Entries_UA(void* self,std::uint8_t kind); // 0x1403023b0
void Clear_Active_Sfx_UA(void* self); // 0x1402d6f20
void Remove_Object_Sfx_UA(void* self,void* object); // 0x1402d4250
void* Construct_Base_Component_UA(void* self,void* owner); // 0x140348350
void* Construct_Listbox_UA(void* self); // 0x1401cad80
void Prepend_Record104_UA(void* self,const void* value); // 0x1404205b0
void* Construct_Perception_Grid_Entry_UA(void* self); // 0x140653100
void Rebuild_Goal_Target_Map_UA(void* self); // 0x1406b9580
std::uint32_t Format_String_UA(void* self,const char* format,...); // 0x140200cd0
void Add_Lua_Search_Directory_UA(const char* directory); // 0x140242cd0
std::uint32_t Load_Story_Dialog_UA(const char* name,char* supplied); // 0x14047d9c0
void* Build_User_Data_Path_UA(void* result,const char* relative); // 0x140057290
std::int32_t Add_Megafile_UA(void* self,const void* name,std::uint32_t mode,std::uint32_t flags); // 0x140216b50
void Compute_Path_Heading_UA(void* self,void* path,std::uint32_t index,const float* point,std::uint8_t obstacle,std::uint8_t force,float* result,float* steering); // 0x140639550
void Shutdown_Nat_Utility_UA(void* self); // 0x1402231b0
void* Compute_Owner_Color_UA(void* self,float* output); // 0x1405013b0
void* Copy_Construct_Model_UA(void* self,const void* source); // 0x14012b330
void Generate_Instantiated_Goals_UA(void* self); // 0x1406cb120
bool Fit_Camera_To_Box_UA(void* self,const float* direction,const void* bounds,const void* camera,std::uint8_t debug); // 0x140140780
bool Parse_Gui_Texture_Configuration_UA(void* self,void* cursor); // 0x1401c5d20
}
