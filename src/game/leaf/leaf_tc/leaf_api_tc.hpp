#pragma once
#include <cstdint>
namespace leaf {
void* Assign_Wide_Text_TC(void* self,const wchar_t* source,std::uint64_t count); // 0x1400228a0
void* Concatenate_Wide_Text_TC(void* self,const void* prefix,const wchar_t* suffix); // 0x14004a500
void* Insert_Record24_TC(void* self,void* position,const void* value); // 0x1403f2ea0
void* Insert_Record16_TC(void* self,void* position,const void* value); // 0x14013cc80
void Grow_Word_Vector_TC(void* self,std::uint64_t count); // 0x140152b50
void Resize_Owned40_Vector_TC(void* self,std::uint64_t count); // 0x14068ea00
void Append_Curve_Point_TC(void* self,float x,float y); // 0x1402c7460
void* Construct_Async_Socket_TC(void* self,const void* address); // 0x140227110
void Swap_Resource_Command_TC(void* first,void* second); // 0x1403479f0
void* Find_Or_Insert_Qword_TC(void* self,const std::uint64_t* key); // 0x1402dc650
void Tidy_Multi_List_Array_TC(void* self); // 0x1404f9b70
void Grow_Deque_Map_TC(void* self,std::uint64_t extra); // 0x14067d950
bool Append_Timed_Reference_TC(void* self,void* source,float duration); // 0x1405176d0
void Grow_Reference_Vector_TC(void* self,std::uint64_t count); // 0x140045940
void* Insert_Wide_String_TC(void* self,void* position,const void* source); // 0x1400bbab0
void Broadcast_And_Remove_Packet_TC(void*,void* packet,void* sender); // 0x140339720
bool Initialize_Object_Grids_TC(void* self,void* object); // 0x1404faf40
void Reset_UI_Resource_State_TC(void* self); // 0x1403ceb90
bool Create_Owned_Line_TC(void* self,void* owner,const float* start,const float* end,const char* texture,const void* color,float width,const char* alternate,std::uint32_t flags); // 0x140047370
void* Link_Owner_Matching_Objects_TC(void*,void* object); // 0x1403d5050
void Attach_Scoring_Objects_TC(void* self,void* object); // 0x140486220
bool Remove_Object_Attachment_TC(void* self,void* attachment); // 0x1403a54c0
void* Resolve_Model_Hierarchy_TC(void* self); // 0x1403858b0
void Accumulate_Grid_Selection_TC(void* self); // 0x1404fadb0
std::uintptr_t Shutdown_Game_Systems_TC(); // 0x140475540
float Sum_Production_Timing_TC(void* self,std::uint8_t extra,void* object); // 0x14053bb20
void Initialize_Plan_Targets_TC(void* self); // 0x1406bbed0
void Initialize_Particle_Position_TC(void* self,std::int32_t index,std::int32_t mesh_index); // 0x140164b00
} // namespace leaf
