#pragma once
#include <cstdint>
#include <string>
namespace leaf {
std::int32_t Unlock_Vertex_Buffer_TY(); // 0x14013d6f0
void* Construct_C_String_TY(void* self,const char* text); // 0x14008c6e0
void Join_And_Delete_Thread_TY(void* self); // 0x140223970
void* Destroy_Packet_Owner_TY(void* self); // 0x1402090b0
void Draw_Enabled_Render_TY(void* self); // 0x14028c520
void Copy_Dword_Range_TY(void* self,const std::uint32_t* first,const std::uint32_t* last); // 0x140536e60
void Append_Reference_TY(void* self,void* value); // 0x14066eec0
void* Collect_Two_Pointers_TY(void* self,void* output); // 0x1406ac6f0
void* Append_String_TY(void* self,const void* source,std::uint64_t length); // 0x14005d900
void* Concatenate_And_Move_String_TY(void* output,void* left,const void* right); // 0x14043e9e0
void* Copy_Text_Triple_TY(void* self,const void* source); // 0x140478af0
void Clip_Polygon_Range_TY(void* self,const float* plane); // 0x14019bd20
void Resize_Qwords_Zero_TY(void* self,std::uint64_t count); // 0x1400e5160
void Resize_Pairs_Zero_TY(void* self,std::uint64_t count); // 0x140058950
void* Copy_Record24_Vector_TY(void* self,const void* source); // 0x1406bf2d0
void Parse_Effect_Setting_TY(void* self,std::int32_t field,const void* input); // 0x1404666d0
}

namespace leaf {
std::uint32_t Get_Text_Entry_TY(void* self,std::int32_t index,void* text,void* pair_a,void* pair_b); // 0x1401ce760
void Set_Pointer_Mode_TY(void* self,const char* key,const char* text,std::int32_t a,std::int32_t b,std::int32_t c); // 0x140262a00
bool Set_Animation_Name_TY(void* self,void* name,std::int32_t index); // 0x140276c40
bool Erase_Wide_Dynamic_Element_TY(void* self,std::int32_t index); // 0x1402269d0
void Get_Gadget_Wide_Name_TY(void* self,std::int32_t id,const std::string* key,void* output); // 0x1401c23c0
std::uint32_t Load_Qword_References_TY(void* input,void* output); // 0x14040a6b0
std::uint32_t Load_Global_References_TY(void* input); // 0x14053c390
}

namespace leaf {
void Mark_Map_Download_Ready_TY(); // 0x1400c9190
void* Get_Singleton_Token_TY(); // 0x140047780
void Select_Grid_Position_TY(void* self,void* input); // 0x1404fafd0
void Clear_Editbox_Changed_TY(void* self); // 0x1401f42a0
void Set_Render_Layout_TY(void* self,std::int32_t mode); // 0x1401815f0
void* Copy_Reference_Text_Block_TY(void* self,const void* source); // 0x140138690
void* Find_Localized_Text_TY(void* self,std::uint32_t key,std::uint8_t* found); // 0x1401fb370
void* Collect_Matching_Pairs_TY(void* self,void* key); // 0x1406c0a00
}

namespace leaf {
float Compute_Order_Range_TY(void* self); // 0x140566f50
void Update_Persistent_Position_TY(void* unused,void* source,void* target,std::uint8_t add); // 0x14042f160
float Compute_Total_Income_TY(void* self,void* object,void* target); // 0x1403f83b0
void Collect_Available_Types_TY(void* unused,void* output,void* object); // 0x140618cb0
void Flush_Resources_TY(void* self); // 0x140143f90
void Reset_Formation_TY(void* self); // 0x140410b80
void Set_Localized_Text_TY(void* self,std::uint32_t key,const void* text); // 0x1401faa80
void* Get_Network_Player_Snapshot_TY(void* self); // 0x1403354a0
void Send_Record_Flag_TY(void* self,void* record); // 0x140334be0
void Send_Record_Selected_TY(void* self,void* record); // 0x140336940
}

namespace leaf {
void* Construct_Shadow_Blob_TY(void* self); // 0x14012f3e0
void* Copy_Clan_Vector_TY(void* self,const void* source); // 0x14007a750
float Get_Object_Ratio_TY(void* unused,std::int32_t index,void* input); // 0x140727cd0
void Initialize_Firewall_TY(void* self); // 0x140223a60
bool Create_Line_Effect_TY(void* self,void* scene,const float* start,const float* end,const char* texture,const float* color,std::uint32_t mode); // 0x1404289a0
}

namespace leaf {
void Update_Tech_Sliders_TY(); // 0x1400ed280
void Dispatch_Or_Queue_Story_Event_TY(void* self,std::int32_t kind,void* player,void* first,void* second); // 0x14032e5f0
void Track_Eligible_Object_TY(void* self,void* object); // 0x1404d3070
void Shutdown_Packet_Handler_TY(void* self); // 0x140205870
void Split_Escaped_Lines_TY(const void* input,void* output); // 0x14026e070
void Wrap_Gadget_Text_TY(void* self,const void* input,void* output); // 0x1401cd540
}

namespace leaf {
void Reset_Spatial_Index_TY(void* self); // 0x1405a4750
bool Insert_Timed_Modifier_TY(void* self,const float* value,const std::int32_t* key,const void* object_key,const char* name,float duration); // 0x14038c850
void Add_Timed_Reference_TY(void* self,void* input,std::uint8_t flag); // 0x14058a5d0
}
namespace leaf {
void Collect_Production_Info_TY(void* self,void* output); // 0x140594b30
bool Initialize_Cable_TY(void* self,void* object); // 0x1406f34d0
void* Get_Wrapper_Name_TY(void* self); // 0x140578e00
}
namespace leaf {
void Collect_Effect_Parameters_TY(void* self); // 0x1401af630
}
