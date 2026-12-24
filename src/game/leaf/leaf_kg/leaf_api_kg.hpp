#pragma once
#include <cstdint>
namespace leaf {
float Evaluate_Camera_Noise_Envelope_KG(float time,float fadeIn,float fadeOut); // 0x1407da450
void Blend_Timed_Camera_Entries_KG(void* self,std::int32_t time,void* context); // 0x1407da320
void* Set_Fog_Sub_104_Reset_100_Entry(void* self,float value104,float value10); // 0x1407dae70
void Refresh_Fog_Global_Pair_Entry(void* self); // 0x1407dab30
void Refresh_Fog_Cached_Handles_Entry(void* self); // 0x1407dab80
std::uint32_t Set_Fog_Bounds_And_Matrix_Entry(void* self,const float* first,const float* second); // 0x1407daec0
}
