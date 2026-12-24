#pragma once
#include <cstdint>

namespace leaf {
void Set_Matrix_And_Enable_SQ(const std::uint32_t* values); // 0x14013d850
std::uintptr_t Set_Render_State_28_SQ(std::uint8_t enabled); // 0x14013d940
void Grow_Triple_Vector_SQ(void* self,std::uint64_t count); // 0x140189b30
void Grow_Flagged_Record_Vector_SQ(void* self,std::uint64_t count); // 0x14059f4c0
void Grow_Owned_Vector_Records_SQ(void* self,std::uint64_t count); // 0x1404d1290
void Grow_Keyed_String_Vector_SQ(void* self,std::uint64_t count); // 0x1404da290
void Reset_Keyed_Text_Capacity_SQ(void* self,std::uint64_t count); // 0x140379430
void* Insert_Record20_Reallocate_SQ(void* self,void* position,void* value); // 0x140673130
void* Insert_WString_Reallocate_SQ(void* self,void* position,void* value); // 0x14007f0b0
void* Reallocate_String_Replacement_SQ(void* self,std::uint64_t added,std::uintptr_t,std::uint64_t position,std::uint64_t erased,const void* text,std::uint64_t length); // 0x140092680
void* Insert_Keyed_Text_Reallocate_SQ(void* self,void* position,void* value); // 0x14037b120
void Grow_Two_String_Records_SQ(void* self,std::uint64_t count,const std::uint8_t* tag); // 0x140079ee0
void Assign_Pair16_Vector_SQ(void* self,void* first,void* last); // 0x1400f6000
void Assign_Reference_Vector_SQ(void* self,void* first,void* last); // 0x140250830
void* Insert_Weighted_Reference_Reallocate_SQ(void* self,void* position,void* value); // 0x1406c6d00
void Grow_Owned40_Vector_SQ(void* self,std::uint64_t count); // 0x14068d400
void Grow_Name_Hash_Vector_SQ(void* self,std::uint64_t count); // 0x1404e1010
bool Send_Code_Packet_SQ(void* self,std::uint32_t code); // 0x14023d110
bool Connection_Error_Callback_SQ(std::int32_t error,void* object); // 0x14020a1d0
void Destroy_Render_Task_Lists_SQ(void* self); // 0x140149330
void* Sample_Anchor_Position_SQ(void* self,void* result,std::int32_t frame); // 0x14049de50
void Update_Packed_Color_SQ(void* self); // 0x14012ff60
void Parse_Lens_Flare_Entries_SQ(void* self,void* cursor); // 0x1404831a0
void Update_Scrolling_Image_SQ(void* self,void* input); // 0x1401ebb60
void Invade_Dialog_Callback_SQ(void* event); // 0x1400a7de0
void* Clone_Line_SQ(void* self); // 0x14037e930
void Insert_Reversed_References_SQ(void* self,void* position,void* reverse_first,void* reverse_last); // 0x1406519b0
void Process_Thread_Names_SQ(void* self,void* packet,void* reader); // 0x14024f950
std::uintptr_t Draw_Stream_Passes_SQ(std::int32_t stream,std::uint32_t first,std::int32_t indices,std::uint32_t start_index,std::uint32_t vertex_count,std::uint32_t primitive_count,std::int32_t primitive,void* effect); // 0x140180730
void Draw_Skinned_Mesh_SQ(void* self,void* indices,std::uint32_t primitive_count); // 0x1401b4f30
void* Destroy_Simple_Scene_SQ(void* self); // 0x1401b2770
void Select_Weighted_State_SQ(void* self,std::uint32_t* out_a,std::uint32_t* out_b); // 0x1406ac1b0
void Reward_Invade_Planet_SQ(void* self); // 0x14045f5c0
bool Interpolate_Path_SQ(void* self,void* path,std::uint32_t tick,const float* position,const float* angles,float speed,float* out_position,float* out_angles,float* out_speed); // 0x140641010
void Update_Galactic_Command_Bar_SQ(void* self); // 0x140317d00
}
