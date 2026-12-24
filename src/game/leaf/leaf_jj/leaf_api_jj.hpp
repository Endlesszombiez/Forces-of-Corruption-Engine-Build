#pragma once

// Entry points defined in other leaf groups' files that leaf_jj calls directly
// (their originals sit in anonymous namespaces, so each owner file has a
// one-line leaf:: entry appended at its end).

#include <cstdint>

namespace leaf {
void Refresh_Audio_Options_Volumes_JJ(); // 140082d90

// 0x140153850 (leaf_iz/leaf_iz.cpp, appended entry): replaces the storage of a 16-bit vector
// and returns the new end.
std::uint16_t* Assign_Word_Vector_Storage_IZ_Entry(void* self, std::uint16_t* data, std::uint64_t count,
                                                   std::uint64_t capacity);  // 0x140153850

// 0x14007a960 (leaf_jj/leaf_jj.cpp): std::wstring copy constructor of self from source; returns self.
void* Copy_Construct_WString(void* self, const void* source);  // 0x14007a960

// 0x14007f700 (leaf_jj/leaf_jj.cpp): erases the wchar at position of a std::wstring; writes the
// iterator of that position to out and returns out.
void* Erase_One_WChar_At(void* self, void* out, void* position);  // 0x14007f700

// 0x140173400 (leaf_q/leaf_q.cpp, appended entry): slot address of the owner for an index.
void* Select_Slot_Address_By_Index_Entry(void* self, std::uint32_t index);  // 0x140173400

}  // namespace leaf

namespace leaf { void Reserve_Checksum_File_Strings(void*,std::uint64_t); }
