#pragma once
#include <cstdint>

namespace leaf {
std::int32_t Parse_Alternate_Suffix(const char* text); // 0x14013f8c0
void Set_Render_Flags(void* self, std::uint32_t flags); // 0x140149a90
void Get_Light_Faded_Color(void* self, float* color); // 0x14014b4e0
float Get_Light_Distance_Attenuation(void* self, float distance); // 0x14014b570
void Update_Terrain_Decal_Age(void* self); // 0x140152650
void Set_Renderable_Scene(void* self, void* scene); // 0x140153f20
void* Get_Particle_Linked_Definition(void* self, std::int32_t which); // 0x1401614e0
void* Get_Current_Particles(void* self); // 0x140172d30
void Cache_Vertex_Shader_Constants(std::uint32_t first, const void* values, std::uint32_t count); // 0x140177860
void Apply_Pending_Texture_Quality(); // 0x140178b10
void Flush_Vertex_Shader_Constants(); // 0x14017aed0
void Flush_Dirty_Transforms(std::uint8_t force); // 0x14017f710
void* Get_Shared_Vertex_Buffer_32(); // 0x14017fb30
void* Init_Vertex_Buffer_36(void* self, std::uint32_t format); // 0x140185320
void* Init_Vertex_Buffer_24(void* self, std::uint32_t format); // 0x140185390
void Release_Texture_Source_Data(void* self); // 0x1401865b0
} // namespace leaf
