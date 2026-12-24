#pragma once
#include <cstdint>
namespace leaf {
std::uintptr_t Draw_Mesh_Passes_TX(void* mesh,void* passes); // 0x14013d770
void Set_Shield_Border_TX(void* self,void* object); // 0x14056ba00
void Push_Dword_TX(void* self,const std::uint32_t* value); // 0x14051fa50
std::uint32_t Set_Named_Type_Fraction_TX(const void* text,float fraction); // 0x140531070
void* Assign_Wide_String_TX(void* self,const void* source); // 0x14007f690
std::uint32_t Copy_Version_String_TX(void* self); // 0x14021e320
bool Remove_Current_Player_Selection_TX(void* object); // 0x140038100
void* Delete_Galactic_Evaluator_TX(void* self,std::uint32_t flags); // 0x140666010
void* Select_Static_Grid_Position_TX(void* self,void* input); // 0x1404f9c60
void Destroy_Ability_Manager_TX(void* self); // 0x14037b460
void* Assign_Name_Value_Pair_TX(void* self,const void* source); // 0x1405175b0
void* Assign_Triple_Name_TX(void* self,const void* source); // 0x140517630
void* Copy_Id_Name_Range_TX(const void* first,const void* last,void* destination); // 0x1403669a0
void* Append_String_TX(void* self,const void* source); // 0x140600b60
void* Append_C_String_TX(void* self,const char* source); // 0x1406895a0
std::uint32_t Read_Dword_Vector_TX(void* reader,void* vector); // 0x140652630
void Append_Weighted_Key_TX(void* self,void* key,double weight); // 0x14068d970
void* Collect_Referenced_Object_TX(void* self); // 0x1406af930
std::uintptr_t Add_Timed_Object_TX(void*,void* object,float delta,void* owner); // 0x14069d000
bool Spend_Budget_TX(void* self,float amount); // 0x14053b900
std::int64_t Set_AI_Flag_TX(void* self,std::uint8_t value); // 0x14044cd90
void* Load_Cube_Texture_TX(const char* name); // 0x14013de10
void* Copy_Line_Effect_TX(void* self); // 0x1404287a0
void Deque_Push_Qword_TX(void* self,const std::uint64_t* value); // 0x1406b6070
void Set_Ground_Position_TX(void* self,const float* position,float angle); // 0x1403bff00
void Resize_Record104_Vector_TX(void* self,std::uint64_t count); // 0x140425c30
void Send_Record_Packet_TX(void* self,void* record); // 0x140334ae0
void Copy_Owner_Names_TX(void* self,const void* source); // 0x14028d690
void Append_Global_Name_TX(void* text); // 0x140270020
void* Copy_Dynamic_Id_Names_TX(void* self,const void* source); // 0x14002c480
void Resize_Reference_Vector_TX(void* self,std::uint64_t count,std::uintptr_t pass_r8,std::uintptr_t pass_r9); // 0x140048df0
bool Set_Slot_Name_TX(void* self,void* text,std::int32_t index); // 0x140276b30
std::uint32_t Find_Matching_Item_Indices_TX(void* self,const char* pattern,void* output); // 0x14012d5d0
void Resize_Record24_Vector_TX(void* self,std::uint64_t count); // 0x1403c1850
void* Get_Display_Name_TX(void* self); // 0x140398160
std::uint32_t Write_Wide_Text_TX(void* self,const void* text); // 0x140204fb0
void* Find_List_Text_TX(void* self,const char* pattern,std::uint8_t search); // 0x140474c50
std::uintptr_t Reset_Text_State_TX(void* self); // 0x1401c0e60
void Rename_And_Clear_Buffers_TX(void* self,const void* text); // 0x1402c0af0
void Parse_Rectangle_TX(void*,std::int32_t* pixels,float* normalized,void* iterator,std::uint8_t centered); // 0x1401df720
void* Assign_Pooled_Record_TX(void* self,const void* source); // 0x14026cf90
float* Screen_To_Ground_TX(void*,float* output,const float* screen); // 0x1400440f0
void Cache_Effect_Parameters_TX(void* self); // 0x1401aff70
bool Queue_Playback_TX(void* self,void* target,std::int32_t kind,std::uint8_t preserve,std::uint8_t force); // 0x1402d21f0
void Update_Connection_Quality_TX(); // 0x14009c540
bool Read_Reference_State_TX(void* self,void* reader,std::uint8_t* overall); // 0x1405c7930
std::uint32_t Erase_Matching_Key_Records_TX(void* self,const void* key); // 0x1405efc90
std::uint32_t Draw_Stream_Passes_TX(std::int32_t topology,void* passes,std::uintptr_t pass_r8,std::uintptr_t pass_r9); // 0x14017fdb0
void Remove_Incompatible_Attachments_TX(void* self); // 0x1403a0580
void Append_Indented_Format_TX(std::int32_t indent,const char* format,...); // 0x140216150
bool Remove_Archive_Id_TX(void* self,std::int32_t id); // 0x140217030
void Scroll_Camera_TX(void* self,float delta); // 0x1402ce520
void* Reconstruct_Path_TX(void* self,std::uint64_t from,std::uint64_t to); // 0x140690f10
bool Gather_Script_Strings_TX(void* self,std::int32_t key,void* output); // 0x1405f42f0
void Append_Outline_Edge_TX(void* self,std::int32_t index); // 0x14015a2d0
std::uint32_t Stop_Owner_Key_Sounds_TX(void* self,void* owner,void* key,float fade); // 0x1402d5c00
std::uint32_t Load_Animation_State_TX(void* self,void* reader); // 0x140343030
std::int32_t Start_3D_Sample_TX(void* self,const void* name,std::int32_t id,std::uintptr_t pass_r9,const float* position,float distance,float volume,std::uint8_t category,std::int32_t priority,std::int32_t loop,float pitch,float fade); // 0x14022a500
void Match_Proximity_Rules_TX(void* self,std::int32_t tick); // 0x14056c790
}
