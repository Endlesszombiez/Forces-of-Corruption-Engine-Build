#pragma once
#include <cstddef>
#include <cstdint>

namespace leaf {
std::int32_t Skirmish_Timer_From_Slider_KJ(); // 0x1400eceb0
void Clear_Staging_Record_KJ(void* self); // 0x1400f4ff0
std::int32_t Detail_Level_From_Slider_KJ(); // 0x140127c30
void* Construct_Shadow_Blob_Owner_KJ(void* self); // 0x140138110
void Emit_Colored_Quad_KJ(void* self, void** cursor); // 0x14013b4e0
void* Copy_Construct_Renderable_KJ(void* self, const void* source); // 0x14013f660
void* Construct_Float_Defaults_KJ(void* self); // 0x140140100
std::uint64_t Save_Particle_Linked_Context_KJ(void* self); // 0x14016aa70
void* Destroy_D3d_Texture_KJ(void* self); // 0x140185e50
void* Construct_D3d_Mesh_KJ(void* self); // 0x140186730
void* Construct_Vector_Pairs_KJ(void* unused, void* destination, std::uint64_t count); // 0x14019d070
void* Construct_Quantized_Records_KJ(void* unused, void* destination, std::uint64_t count); // 0x1401a1d00
std::uint32_t Format_Guid_KJ(const void* self, char* buffer, std::int32_t count); // 0x1401a7fd0
std::uint32_t Format_Guid_Alias_KJ(const void* self, char* buffer, std::int32_t count); // 0x1401a80a0
std::uint32_t Parse_Guid_KJ(const char* text, void* destination); // 0x1401a8170
void* Construct_Terrain_Patch_KJ(void* self, void* terrain, void* owner); // 0x1401b57a0
std::uint8_t Find_Gadget_Flag_KJ(void* self, std::int32_t id, const void* key); // 0x1401c2b10
bool Grow_Wide_Buffer_KJ(void* self, std::int32_t requested); // 0x1401d24f0
void Destroy_Gui_Gadget_KJ(void* self); // 0x1401e3cb0
char* Tokenize_In_Place_KJ(std::int32_t* offset, char* text, const char* delimiters); // 0x1402010e0

// One-line exports appended to the three owning translation units.
void Reserve_Copy_Vector12_KJ_Entry(void* self, std::uint64_t capacity); // 0x140153a90
std::int32_t Format_Guid_Checked_KJ_Entry(char* buffer, std::size_t count, const char* format, const std::uint32_t* fields); // 0x1401a84b0
std::int32_t Scan_Guid_KJ_Entry(const char* buffer, const char* format, std::uint32_t* first, std::uint32_t* fields); // 0x1401a8510
} // namespace leaf
