#pragma once
#include <cstdint>
namespace leaf {
void* Assign_CString_UB(void* self,const char* value); // 0x1401dc3a0
void Dispatch_Optional_Signal_UB(void*,void* object,std::uint32_t signal,std::uintptr_t data); // 0x140220ed0
void* Append_Pair32_UB(void* self,const void* value); // 0x14051fa20
void Set_Transition_State2_UB(void* self,std::uint8_t notify); // 0x1402ce9c0
void* Reset_IME_Span_UB(void* self,void* first); // 0x1401f6700
void Close_Active_Audio_UB(void* self); // 0x14021cde0
void* Make_Cell_Name_UB(void* self,std::int32_t x,std::int32_t y); // 0x1404dc570
void Destroy_Mutex_Owner_UB(void* self); // 0x140216ac0
void* Assign_Dword_Vector_UB(void* self,const void* source); // 0x1401a4930
void Resize_Animation_Flags_UB(void* self,std::uint64_t count); // 0x140148ba0
void Resize_Zero_Words_UB(void* self,std::uint64_t count); // 0x140170cd0
void* Assign_Name_Record_UB(void* self,const void* source); // 0x140058330
bool Append_Dynamic_String_UB(void* self,const void* value); // 0x140214940
void* Assign_Dynamic_Keyed_Text_UB(void* self,const void* source); // 0x140478180
void Set_Deferred_Callback_UB(std::int32_t index,void* callback); // 0x140689200
void Attach_Refcounted_Child_UB(void* self,void* child); // 0x1405f5ff0
void Set_Random_History_Name_UB(const char* name); // 0x1401fffd0
void* Uppercase_Thread_String_UB(const void* source); // 0x140200ad0
void Set_Miles_Provider_UB(); // 0x14021d380
void Send_Network_Byte_String_UB(void* self,std::uint8_t code,const char* text); // 0x1403397c0
void Send_Network_Code4_UB(void* self); // 0x14033a3e0
std::uint32_t Load_Float_Tokens_UB(void*,void* reader,void* output); // 0x140657a00
void Resize_Bit_Vector_UB(void* self,std::uint64_t count,std::uint8_t value); // 0x14067e0c0
void* Find_Highest_Priority_Crc_UB(void* self,const void* name); // 0x140356a30
void Set_Event_Value_UB(void* self,void* event,std::uint32_t value); // 0x14037dc10
bool Named_List_Contains_Object_UB(void* self,void* owner,void* object); // 0x14048df60
void Notify_Enabled_Objects_UB(void* self); // 0x1402b6f10
void* Get_Target_Child_Value_UB(void* self); // 0x1405f6fb0
void Clear_Galactic_Goals_UB(void* self); // 0x1406b8860
void* Construct_Vertical_Scrollbar_UB(void* self); // 0x1401ebd30
void* Construct_Tree_Cull_UB(void* self); // 0x14020e370
void* Create_Travel_Weights_UB(void* source,std::uint8_t enabled); // 0x1406625e0
bool Match_Faction_Mask_UB(void* self,std::uint32_t* result,void* object); // 0x14038e390
void Emit_Offset_Path_Corner_UB(void* self,std::int32_t index); // 0x14015a650
void Initialize_Move_Order_UB(void* self,void* target,const void* ids,const std::uint32_t* point,float duration,void* context,std::uint32_t key); // 0x1407235c0
void Accumulate_Weighted_Objects_UB(void*,void* object,void* key,void* entries,void* output); // 0x14072b240
void* Get_Key_Vector_UB(void* self,std::uint64_t key); // 0x1403bee10
void Process_Add_Breakpoint_UB(void*,void*,void* input); // 0x14024d860
void Wrap_Wide_Text_UB(const void* text,float maximum,std::int32_t divisor,void* font,std::uint8_t extra,void* output); // 0x14026e460
void* Assign_Path_Records_UB(void* self,const void* source); // 0x14040dbc0
void* Insert_Wide_Character_UB(void* self,void* result,const wchar_t* position,std::uint16_t value); // 0x14007f7a0
std::uint64_t Query_Event_State_UB(void* self,void* event); // 0x14037be10
std::uint32_t Draw_Buffer_With_State_UB(std::int32_t topology,std::uint32_t effect,std::uint32_t pass_r8,std::int32_t pass_r9); // 0x14017ff60
void Draw_All_Group_Members_UB(void* self); // 0x14025c8c0
std::uint32_t Load_Action_Set_Map_UB(void* self,void* input,std::uint8_t bypass); // 0x1403b9ed0
void* Construct_Ship_Name_Manager_UB(void* self); // 0x1404e59a0
std::uint32_t Load_Ship_Name_Manager_UB(void* self,void* input); // 0x1404e64e0
void* Construct_Editbox_UB(void* self); // 0x1401e4040
void Copy_Local_Profile_UB(void* self); // 0x14033a4b0
void* Delete_Terrain_Shadow_UB(void* self,std::uint32_t flags); // 0x140138a30
void* Construct_Pointer_Manager_UB(void* self); // 0x140262010
void* Assign_Configuration_Record_UB(void* self,const void* source); // 0x140272760
void* Construct_Internet_Player_UB(void* self); // 0x14002c1f0
void Rebuild_Collision_Grid_UB(void* self); // 0x14050fcd0
void* Remove_Fogged_Model_UB(void* self,void* object); // 0x1404eacf0
float Compute_Production_Income_UB(void* self,void* object,std::uint8_t untaxed); // 0x1403f68b0
void* Collect_Owner_Unit_Ids_UB(void* self,void* owner); // 0x1406c0520
void Collect_Battle_Sides_UB(void* self,void* first,void* second,void* preferred,std::uint8_t pathfinder); // 0x1402bce30
float* Compute_Path_Heading_UB(void* self,float* output,void* path,std::uint32_t index,const float* point,std::uint8_t adjust,std::uint8_t force,std::uint8_t advance,void* alternate); // 0x14061d890
void Advance_Movement_Toward_Point_UB(void* self,const float* target,float velocity,float* angular,float* linear,float* yaw); // 0x1405caaf0
void Initialize_Combatants_UB(void* self); // 0x140609270
}

// Existing leaf_dt owner called by this group.
namespace leaf_dt {
void GalacticGoalSystemClass_Clear_Subobjects_190_38_D8(void* self); // original 0x1406cafb0
}
