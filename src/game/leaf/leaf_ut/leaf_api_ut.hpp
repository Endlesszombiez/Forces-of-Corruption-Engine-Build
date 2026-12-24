#pragma once
// Assigned leaf UT entry points; object layouts are private to leaf_ut.cpp.
#include <cstdint>
namespace leaf {
std::uint32_t Format_No_RTTI_UT(std::uintptr_t value,void* output); // 0x14024c300
void Clear_Weather_Audio_UT(void* self); // 0x140325150
std::uintptr_t Stop_Garrison_Vehicle_UT(void* self); // 0x140636030
void Find_Active_Spatial_Ids_UT(void* self,const void* shape,void* output); // 0x1405d8380
void* Copy_String_Record_UT(void* self,const void* source); // 0x140341c40
void Register_And_Clear_Goals_UT(void* self); // 0x140720110
void* Make_Planet_Name_UT(void* output,const void* type); // 0x1404dc450
void Draw_Terrain_Path_UT(void* self); // 0x14067a840
std::uintptr_t Select_Global_Cursor_UT(void*,std::uint32_t index,std::uint8_t force); // 0x140038f80
void Attach_Shadow_UT(void* self,void* parent,const std::uint32_t* position,float radius,std::uint32_t mode); // 0x140264000
void Set_Shadow_Enabled_UT(void* self,std::uint8_t enabled); // 0x14014adf0
void* Assign_Texture_With_Owned_Rect_UT(void* self,const void* source); // 0x14025b410
void Queue_Player_Transition_UT(void*,void* first,void* second); // 0x14028f250
void Attach_Cinematic_Weight_UT(void* self,void* object,void* type,float weight,void* owner); // 0x14069cb00
void* Trim_Text_TLS_UT(const char* text); // 0x140200350
void Set_Listener_Target_UT(void* self,void* target); // 0x1407251f0
void* Append_Filtered_Locomotor_UT(void* self,void* value,void* object); // 0x140554310
void Build_Lua_Callstack_UT(void* state,void* output); // 0x140252a60
void Describe_Lua_Local_UT(void* self,const void* name,std::int32_t* type,void* text); // 0x1402526a0
void* Construct_Terrain_Decal_UT(void* self); // 0x14014ee40
void* Construct_Text_Crawl_UT(void* self,void* source); // 0x1406b6140
void Remove_Last_Spline_Section_UT(void* self); // 0x14015b0d0
bool Read_Collision_Path_State_UT(void* self,void* reader,std::uint8_t* overall); // 0x140684a20
bool Collision_Within_Time_UT(void* self,void* other); // 0x140683790
void Raise_Matching_List_Value_UT(void* self,float value); // 0x14064c1b0
void Compact_Animation_Tracks_UT(void* self); // 0x1401a0600
bool Read_Animation_Tracks_UT(void* self,void* input,std::uintptr_t,std::int32_t index); // 0x1401a0ab0
void Reset_Movement_Previews_UT(void* self); // 0x140441750
void Append_Console_Line_UT(void* self,const void* input); // 0x140475c90
void Set_Network_Profile_UT(void* self,const void* name,std::int32_t kind); // 0x14033a060
void Log_Masked_Stack_UT(std::uint32_t mask,const char* format,...); // 0x14027d160
std::uintptr_t Wrap_Text_Lines_UT(const void* text,float maximum,void* font,std::uint8_t extra,void* output,std::int32_t divisor); // 0x14026deb0
bool Reevaluate_Ground_Production_UT(void* self,void* object,std::uint32_t limit); // 0x140402490
bool Initialize_Broadcaster_UT(void* self,std::uint16_t port,std::uint32_t kind,std::uint32_t mode); // 0x1403362d0
void Update_Selection_Position_UT(void* self,const float* screen,std::uint8_t commit,void* object); // 0x1403c1400
}
