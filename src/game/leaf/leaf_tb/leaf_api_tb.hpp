#pragma once
#include <cstdint>
namespace leaf {
void Update_Tactical_Command_Bar_TB(void* self); // 0x140312570
void* Insert_Ref_Vector_TB(void* self,void* position,const void* value); // 0x140144900
void* Insert_Combatant_Vector_TB(void* self,void* position,const void* value); // 0x140607da0
void* Insert_String_Vector_Record_TB(void* self,void* position,const void* value); // 0x140340f30
void* Insert_Triple_Vector_TB(void* self,void* position,const void* value); // 0x140152790
void Set_Camera_Ray_Target_TB(void* self,const float* target); // 0x14044a1a0
void Rebuild_Event_Buckets_TB(void* self); // 0x140530180
void Hide_Panel_Widgets_TB(void* self); // 0x1402e77c0
void* Insert_Quad_Vector_TB(void* self,void* position,const void* value); // 0x140231760
void Register_Frame_Information_TB(void* self,std::int32_t player,std::uint32_t frame,std::uint32_t commands,std::uint32_t checksum); // 0x14027d400
void* Grow_String_One_Character_TB(void* self,std::uint64_t added,std::uintptr_t unused,std::uint8_t character); // 0x14004f6f0
void Grow_Record104_Vector_TB(void* self,std::uint64_t requested,const std::uint8_t* value); // 0x14040bbe0
bool Append_Timed_Record_TB(void* self,const std::uint32_t* key,const void* value,const char* tag,float seconds); // 0x1404b4310
void* Grow_Dword_Vector_TB(void* self,std::uint64_t requested,const std::int32_t* value); // 0x140652bd0
void* Insert_Qword_Vector_TB(void* self,void* position,const std::uint64_t* value); // 0x140045580
void* Construct_Filled_Dword_Vector_TB(void* self,std::uint64_t count,const std::int32_t* value); // 0x140653010
void Resize_Named_References_TB(void* self,std::uint64_t requested); // 0x14051fc60
void* Construct_Land_Mode_TB(void* self); // 0x1403b5210
void* Tree_Vector_Value_TB(void* self,const std::uint32_t* key); // 0x140476d10
void* Tree_Qword_Value_TB(void* self,const std::uint32_t* key); // 0x1402dc560
void* Grow_Zero_Dword_Vector_TB(void* self,std::uint64_t requested); // 0x140147c20
void Create_Adjacent_Route_Links_TB(void* self,void* owner,void* routes); // 0x1403f7490
std::uintptr_t Apply_Effect_Passes_TB(void* self,void* first,void* second); // 0x14018b570
std::uint64_t Enqueue_Named_Record_TB(void* self,const void* value); // 0x1400711f0
void* Destroy_Scene_TB(void* self); // 0x140266a90
void Update_Player_Ping_TB(void* self); // 0x14027d0e0
std::int32_t Draw_Indexed_Packet_TB(void* self); // 0x1401bba40
std::uintptr_t Set_Radial_Blur_TB(float blend,float blur); // 0x140181bd0
bool Receive_Optional_Packet_TB(void* packet,void* object); // 0x14023c630
}
