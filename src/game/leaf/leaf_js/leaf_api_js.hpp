#pragma once

// Entry points of leaf group js used by other files (see the registrations in leaf_js.cpp).

#include <cstdint>

namespace leaf {

// 0x140397350 (leaf_ad): ORs the flags of a child object and its children.
std::uint32_t Or_Of_Child_Results(void* self);

// 0x14052ef90: value stored under the crc32 of the upper-cased name (0 when absent).
std::uint64_t Find_Upper_Name_Entry(void* map, const char* name);

// 0x14050c680: destroys a range of 0x18-byte vector records ([first, last)).
void Destroy_Span18_Range_Entry(void* first, void* last);

// 0x14059f260: recomputes the owner's flags seeded with the stored flags; returns them.
std::uint32_t Recompute_Owner_Flags_Plain_Entry(void* owner);

// 0x1405db3f0: copy constructor of a string record with a tag; returns dst.
void* Copy_String_Tag_Entry(void* dst, const void* src);

void Replace_Named_Value_Storage_JS(void* vector,void* first,std::uint64_t count,std::uint64_t capacity);
}  // namespace leaf
