#pragma once
#include <cstdint>
namespace leaf {
std::int32_t Save_Record_Sort_Key_CN(const void* self,std::int32_t index); // 0x140054cc0
char* Lowercase_Without_Extension_CN(char* output,const char* input); // 0x140143800
void Plane_From_Three_Points_CN(float* result,const float* a,const float* b,const float* c); // 0x140153730
void* Find_Particle_Linked_Definition_CN(void* self,void* definition); // 0x140173f60
void Smooth_Damp_Four_Components_CN(void* self,float dt); // 0x140175f60
char* Localize_Audio_Suffix_CN(char* input,std::int32_t language); // 0x140200240
std::int32_t Write_Shared_Ring_CN(void* self,const void* input,std::uint32_t size,std::uint32_t timeout); // 0x140201ef0
bool Ray_Sphere_Intersection_CN(const void* ray,const void* sphere,void* hit); // 0x14020c280
void Kick_Players_By_Category_CN(void* self,std::int32_t category); // 0x140070720
std::int32_t Starting_Tech_Level_CN(); // 0x1400ed4b0
std::int32_t Maximum_Tech_Level_CN(); // 0x1400ed610
void Aggregate_Renderable_Bounds_CN(void* self); // 0x14014d8a0
void Spline_Render_Counts_CN(void* self,std::uint32_t* first,std::uint32_t* second,std::uint32_t* third); // 0x140155100
void Remove_Callback_Context_CN(void* self,void* callback,void* context); // 0x1402067f0
bool Close_Shared_Memory_CN(void* self); // 0x140201b60
}
