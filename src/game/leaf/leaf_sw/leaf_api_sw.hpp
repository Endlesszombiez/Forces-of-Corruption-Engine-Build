#pragma once
#include <cstdint>
namespace leaf {
void* Insert_Words16_SW(void* self,void* position,const void* value); // 0x140117a40
void* Insert_Dword_SW(void* self,void* position,const void* value); // 0x1402c2bf0
void Grow_Zero_Qwords_SW(void* self,std::uint64_t requested); // 0x1402219e0
void Reset_Qword_Capacity_SW(void* self,std::uint64_t requested); // 0x140378eb0
void* Grow_String_Append_SW(void* self,std::uint64_t added,std::uintptr_t /*unused*/,const void* text,std::uint64_t length); // 0x14004f860
void* Concatenate_Strings_SW(void* result,const void* left,const void* right); // 0x14046a6c0
void* Replace_String_Range_SW(void* self,std::uint64_t position,std::uint64_t erased,const void* source,std::uint64_t length); // 0x140092a00
void Resize_Record80_SW(void* self,std::uint64_t count); // 0x140126ed0
void Resize_Texture_Rects_SW(void* self,std::uint64_t count); // 0x1401d2060
void Resize_Cache_Tables_SW(void* self,std::uint32_t ids,std::uint32_t records); // 0x14059ebb0
std::uintptr_t Append_Grouped_Shape_SW(void* self,const void* value); // 0x140356410
std::uintptr_t Append_Interface_Reference_SW(void* self,const void* value); // 0x14051f9e0
void Select_Named_Item_SW(void* self,std::uintptr_t pass_rdx,void* source,void* key); // 0x1402924d0
void Detach_Typed_Memberships_SW(std::uintptr_t /*unused*/,void* object); // 0x140220ef0
void Set_Typed_Name_Index_SW(void* self,const char* name); // 0x140265f20
void Activate_Scale_Up_SW(void* self); // 0x140350df0
void Dispatch_Fleet_Widget_SW(void* first,void* second); // 0x140347a40
void Reset_Motion_Transition_Thunk_SW(void* self,float duration,float blend); // 0x1402cb770
void Remove_Inactive_Child_SW(void* self,void* object,std::uintptr_t pass_r8,std::uintptr_t pass_r9); // 0x1404af9b0
void Fill_Spline_List_SW(void* self,std::uintptr_t unused,const std::uint32_t* triple); // 0x140190ca0
void* Construct_Text_Record_SW(void* self,const void* text,void* source,std::uint8_t flag_a,std::uint8_t flag_b,std::uint32_t mode); // 0x14026cd80
void Queue_Completed_Pair_Event_SW(); // 0x14008c270
void* Insert_Record104_SW(void* self,void* position,const void* value); // 0x14040b350
void* Pick_Fleet_Widget_SW(void* self,const float* pixel); // 0x1403cd4a0
std::uintptr_t Position_Fleet_Hint_SW(void* self); // 0x1403ddee0
void Flush_Spline_Draw_List_SW(); // 0x1401954f0
bool Sample_Orbit_Endpoint_SW(void* self,std::int32_t index,std::int32_t frame,float* output); // 0x14049c810
void Apply_Animated_Lighting_SW(void* self); // 0x140277830
}
