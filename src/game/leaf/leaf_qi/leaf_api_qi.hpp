#pragma once
#include <cstdint>
namespace leaf {
void* Insert_Tree_Node_QI(void* self, const void* location, void* value); // 0x14004fe80
void Clamp_Graphics_Sliders_QI(); // 0x1400811f0
void* Find_Tree_Hint_QI(void* self, void* output, void* hint, const void* key_value); // 0x1400e90a0
void Append_Story_Text_QI(const void* text); // 0x140106360
void Append_Story_Recap_QI(const void* input); // 0x1401093b0
void Restore_Paused_State_QI(std::uint8_t resume, std::uint8_t release); // 0x1400a3560
void Drain_Remote_Packets_QI(); // 0x1400caa60
bool Check_Model_Visibility_QI(void* self, const void* view); // 0x14012fbe0
std::uint8_t Write_Settings_Chunks_QI(void* self, void* writer); // 0x140134850
void* Copy_View_State_QI(void* destination,const void* source); // 0x140140510
bool Point_In_Quad_QI(void* self,float* point); // 0x14014f8e0
void Advance_Spline_Lifetime_QI(void* self,float elapsed); // 0x140158ab0
void Ensure_Render_Settings_QI(void* self); // 0x1401619b0
void Reserve_Records28_QI(void* self,std::uint64_t capacity); // 0x1401708b0
void* Construct_HModel_QI(void* self); // 0x14012b080
void* Construct_Light_Source_QI(void* self); // 0x14014a0b0
void* Construct_Particle_Group_QI(void* self); // 0x140170e10
void* Construct_D3d_Effect_QI(void* self); // 0x1401ae0f0
void* Construct_Combobox_QI(void* self); // 0x1401e77b0
void Load_Bone_Record_QI(void* self,std::int32_t index,void* reader); // 0x140145cb0
void* Partition_By_Object_Key_QI(void* result,void* begin,void* end,std::uint8_t /*predicate*/); // 0x1401b0c20
void Decode_Vertex_Arrays_QI(void* self,const void* vertices,std::int32_t count,std::int32_t format); // 0x1401b49c0
bool Intersect_Transformed_Box_QI(const void* segment,const float* bounds,const void* matrix,void* output); // 0x14020c850
std::uint8_t* Hash_Insert_Move_QI(void* self,void* key); // 0x14021b410
std::uint8_t* Hash_Insert_Copy_QI(void* self,const void* key); // 0x14021b5b0
} // namespace leaf
