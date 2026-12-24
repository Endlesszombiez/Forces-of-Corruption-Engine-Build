#pragma once

// Entry point used by this group. The definition is appended at the end of leaf_ka.cpp
// (the original 0x1403abe40 sits in that file's anonymous namespace).

namespace leaf {

// Entry of 0x1403abe40 (leaf_ka.cpp, anonymous): heading clamp toward a source vector.
void Clamp_Heading_Toward_Source_Entry(void* object, const void* source, float limit, bool enable_z, bool enable_y);

// Entries of 0x1402d1e50 and 0x140320a50 (name lookups in bucket maps, leaf_kc.cpp).
void* Find_Name_Value_Sentinel18(void* map, const void* key);
void* Find_Name_Value_Sentinel10(void* map, const void* key);

}  // namespace leaf

namespace leaf {void Tidy_Shadow_Material_Strings(void* self) noexcept;}
