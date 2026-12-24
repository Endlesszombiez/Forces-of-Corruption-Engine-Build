#pragma once
#include <cstdint>
namespace leaf {
void* Insert_Qword_SX(void* self,void* pos,const void* value); // 0x140144760
void* Insert_Record16_SX(void* self,void* pos,const void* value); // 0x1403f3190
void* Insert_Dword_SX(void* self,void* pos,const void* value); // 0x14025cd90
void* Insert_Record24_SX(void* self,void* position,const void* value); // 0x1404b54f0
void Grow_Zeroed_Words_SX(void* self,std::uint64_t count); // 0x140147ab0
void Reset_Dword_Capacity_SX(void* self,std::uint64_t count); // 0x140216930
void Reset_Record12_Capacity_SX(void* self,std::uint64_t count); // 0x1402cb530
void* Grow_String_Fill_SX(void* self,std::uint64_t extra,std::uintptr_t ,std::uint64_t count,char ch); // 0x140057b80
void* Append_Wide_Fill_SX(void* self,std::uint64_t count,std::uint16_t ch); // 0x1402015c0
void* Insert_Binding_SX(void* self,void* position,const void* value); // 0x14014e890
void Emit_Selected_Geometry_SX(void* self,std::uintptr_t unused,std::uint32_t material,std::uint32_t layerMaterial,std::uint32_t state); // 0x140194ef0
void Emit_Active_Splines_SX(void* self,std::uintptr_t unused,const std::uint32_t* triple); // 0x140192390
void Interpolate_Orbital_Position_SX(void* self,const void* start,const void* finish,std::int32_t frame,float position,float* output,bool useA); // 0x14049a610
void Append_Line_Segment_SX(void* self,float distance,float time,const float* size,const float* color); // 0x14037e650
std::uintptr_t Append_Name_Pair_SX(void* self,const void* value); // 0x14051f970
void Populate_Story_Type_Map_SX(); // 0x140451cd0
void* Find_Selection_Type_SX(void* self,std::int32_t type,std::int32_t ownerIndex); // 0x140479320
void Clear_Contained_GUI_Indices_SX(void* ,void* object); // 0x1403ccdd0
bool Draw_Buffer_Range_SX(void* self,std::int32_t primitive,void* indices,std::uint8_t consume); // 0x140185a80
void Draw_Index_Mesh_SX(void* self); // 0x1401b6110
std::uintptr_t Copy_Animation_Request_SX(void* self,void* output); // 0x140395590
void* Peek_Complete_Packet_SX(void* self); // 0x14023cc10
std::uintptr_t Post_Frame_Event_SX(void* self,std::uint8_t force); // 0x14027d6a0
void Update_Combo_Hover_SX(void* self,const void* mouse); // 0x1401e99e0
void Parse_Tactical_Camera_Entries_SX(void* context,void* cursor); // 0x14047fe60
void Set_Widescreen_Aspect_SX(std::uint8_t wide,float ratio); // 0x14025e390
std::uint32_t Draw_Global_Quad_SX(std::uintptr_t ,std::uintptr_t pass_rdx,std::uintptr_t pass_r8,std::uintptr_t pass_r9); // 0x140185cf0
} // namespace leaf
