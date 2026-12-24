#pragma once
#include <cstdint>
namespace leaf {
void Destroy_Raster_RI(void* self); // 0x1401c0720
std::uintptr_t Clear_Pair_References_RI(void* self); // 0x14014ed50
void Reset_Composite_Ranges_RI(void* self); // 0x14021c230
std::uintptr_t Destroy_Lua_Record_RI(void* self); // 0x140242a10
std::uintptr_t Set_Control_Style_RI(void* self, std::uintptr_t, std::uint8_t enabled, float scale, std::uint32_t value); // 0x14034bb80
std::uint32_t Update_Event_Mask_A_RI(void* self, void* event); // 0x1403ccf30
std::uint32_t Update_Event_Mask_B_RI(void* self, void* event); // 0x1403cd120
void* Construct_Targeting_Priority_Manager_RI(void* self,const void* name); // 0x140483ae0
std::uint32_t Intersect_Model_RI(void* self,void* query); // 0x14038f900
void Destroy_Reference_Vector_RI(void* self); // 0x140491010
bool Compare_Projected_Positions_RI(void* first,void* second); // 0x14043b210
bool Contains_Or_Rejects_Target_RI(void* self,void* target); // 0x1406b8710
std::uintptr_t Destroy_Record_References_RI(void* self); // 0x140586290
std::uint32_t Evaluate_Context_Positive_RI(void* self,void* target); // 0x140670be0
float Get_Modified_Mode_Value_RI(void* self); // 0x140385ae0
void Detach_Object_Collections_RI(void* self,void* object); // 0x1402b68d0
void Sort_Three_Inspection_Records_RI(void* a,void* b,void* c,bool (*compare)(void*,void*)); // 0x14010cfd0
std::uintptr_t Set_Reference_And_Attach_RI(void* self,void* value,void* reference); // 0x140512090
void Notify_Behaviors_And_Players_RI(void* self); // 0x140394510
std::uint32_t Update_Context_Hash_RI(void* first,void* second,void* third); // 0x1405f11a0
std::uintptr_t Set_Paired_Component_Text_RI(void*,void* text); // 0x1403deac0
std::uintptr_t Set_Target_Reference_RI(void* self,void* reference); // 0x14057ac10
void Dispatch_Selected_Object_RI(void* self,void* selection,std::uint8_t active); // 0x1402f64e0
} // namespace leaf
