#pragma once
#include <cstdint>
namespace leaf {
void Count_Ribbon_Primitives_CT(void* self,std::uint32_t* first,std::uint32_t* second,std::uint32_t* third); // 0x140158ff0
void Collect_Active_Particle_Indices_CT(void* self,void* output); // 0x140168a10
void Query_Render_Dimensions_CT(std::uint32_t* width,std::uint32_t* height); // 0x1401784f0
void Reset_Split_Bounds_CT(void* self); // 0x1401a31b0
std::uint32_t Report_Allocated_Render_Resources_CT(); // 0x1401abb60
std::int32_t Find_Effect_Parameter_CT(void* self,const char* name); // 0x1401afbb0
void* Assign_Light_Context_CT(void* self,const void* source); // 0x1401ba950
std::uint8_t Draw_Buffer_36_CT(void* self,std::int32_t topology,std::uint8_t consume); // 0x140185850
std::uint8_t Draw_Buffer_24_CT(void* self,std::int32_t topology,std::uint8_t consume); // 0x140185920
float Ribbon_Point_Opacity_CT(void* self,std::int32_t index); // 0x14015d320
void* Lock_Vertex_Stream_32_CT(void* self,std::int32_t count); // 0x1401b5170
std::uint64_t Find_DirectX_SDK_Media_CT(char* output,std::int32_t capacity); // 0x1401a6ad0
void Clear_Effect_Parameter_Data_CT(void* self); // 0x1401b00c0
void Render_Terrain_Blends_CT(void* self); // 0x1401b5c10
void* Destroy_Split_Tree_Node_CT(void* self,std::uint32_t flags); // 0x1401a49b0
void Reset_Render_Statistics_CT(); // 0x14017b110
void Encode_Ribbon_Segment_Direction_CT(void* self,std::int32_t index); // 0x14015caa0
}
