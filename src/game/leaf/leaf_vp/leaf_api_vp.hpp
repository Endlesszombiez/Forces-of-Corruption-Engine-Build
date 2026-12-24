#pragma once
// Leaf group vp: self-recursive routines (sorts, tree copies, XML database
// parsers, Lua value printers). Object parameters are untyped; the
// definitions cast them to their own layouts. Original names are unknown.
#include <cstdint>

namespace leaf {
// MSVC std::sort (_Sort_unchecked) instantiations.
void Sort_Wide_Name_Pointers_VP(void** first, void** last, std::int64_t ideal, std::uint8_t predicate);  // 0x1400db150
void Sort_Particle_Pointers_VP(void** first, void** last, std::int64_t ideal, std::uint8_t predicate);  // 0x140175b20
void Sort_Pointers_By_Callback_VP(void** first, void** last, std::int64_t ideal, bool (*predicate)(const void*, const void*));  // 0x1402998c0
void Sort_Float_Key_Triples_VP(void* first, void* last, std::int64_t ideal, std::uint8_t predicate);  // 0x1402c3f50

// std::map helpers.
void Erase_Tree_Releasing_Values_VP(void* tree, void* allocator, void* node);  // 0x1404818c0

// Geometry trees.
void Build_Triangle_Tree_VP(void* node, void* vertices, void* triangles, const float* box, void* indices);  // 0x1401a3390
void Update_Height_Bounds_VP(void* self, void* node);  // 0x1401b7c30

// XML parsing and database entries.
std::uint32_t Parse_Xml_Element_VP(void* parser, void* node);  // 0x14023a6b0
void Parse_Weather_Audio_Entry_VP(void* self, void* node);  // 0x140323f60
void Parse_Weather_System_Entry_VP(void* self, void* node);  // 0x140469480
void Parse_Trade_Route_Line_Entry_VP(void* self, void* node);  // 0x1405c2a10
void Parse_Fx_Database_Entry_VP(void* name, void* node);  // 0x1405eb7d0
void Parse_Graphic_Detail_Entry_VP(void* name, void* node);  // 0x140607260

// Game objects.
bool Collect_Contained_Objects_VP(void* self, void* object, void* output);  // 0x140616540

// Lua values.
bool Lua_Values_Equal_VP(void* left, void* right);  // 0x1405f36c0
void Print_Lua_Value_A_VP(void* self, std::int32_t token, void* value);  // 0x1406d76d0
void Print_Lua_Value_B_VP(void* self, std::int32_t token, void* value);  // 0x1406e26b0
}  // namespace leaf
