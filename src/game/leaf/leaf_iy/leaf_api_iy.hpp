#pragma once
// Leaf group iy: entry points of this group's routines. Object parameters are
// untyped; the definitions cast them to their own layouts.
#include <cstdint>

namespace leaf {
// Allocation (std::allocator-style count checks, game allocator, 4 KiB aligned tail).
void* Allocate_Aligned_Always_IY(std::uint64_t bytes);                 // 0x14001de90
void* Allocate_Count_Qwords_IY(void* unused, std::uint64_t count);     // 0x140022650
void* Allocate_Count_Wchars_IY(void* unused, std::uint64_t count);     // 0x1400226c0
void* Allocate_Count_Records_80_IY(void* unused, std::uint64_t count); // 0x140025880
void* Allocate_Count_Records_32_IY(void* unused, std::uint64_t count); // 0x1400258f0
void* Allocate_Count_Dwords_IY(void* unused, std::uint64_t count);     // 0x140048c40
void* Allocate_Count_Records_16_IY(void* unused, std::uint64_t count); // 0x140058890
void* Allocate_Count_Records_64_IY(void* unused, std::uint64_t count); // 0x14007cc80
void* Allocate_Bytes_IY(void* unused, std::uint64_t bytes);           // 0x140058830

// Formatting wrappers (common stdio options; the variadic arguments start after format).
std::int32_t Format_Wide_Counted_IY(wchar_t* buffer, std::uint64_t count, const wchar_t* format, ...);             // 0x140022b30
std::int32_t Format_Narrow_Unbounded_Flagged_IY(char* buffer, const char* format, ...);                          // 0x140048ec0
std::int32_t Format_Wide_Counted_Flagged_IY(wchar_t* buffer, std::uint64_t count, const wchar_t* format, ...);  // 0x140087710

// Vector storage and string helpers.
void* Reset_Vector_Dwords_IY(void* self, void* begin, std::uint64_t count, std::uint64_t capacity);   // 0x140048380
void* Reset_Vector_Qwords_IY(void* self, void* begin, std::uint64_t count, std::uint64_t capacity);   // 0x140048410
void Tidy_Vector_Of_Strings_IY(void* self);                                                           // 0x140066600
void Tidy_Text_And_Name_IY(void* self);                                                               // 0x140058230
std::uint32_t String_Less_IY(void* first, void* second);                                              // 0x14004f600
std::uint32_t String_Less_Skip_First_IY(void* unused, void* first, void* second);                     // 0x14006aee0
void* Move_Assign_WString_IY(void* self, void* other);                                                // 0x14007b6d0

// Record moves and constructions.
void* Move_Strings_20_IY(void* first, void* last, void* destination, void* allocator);                // 0x1400256e0
void Move_Range_Two_Strings_40_IY(void* allocator, void* first, void* last, void* destination);        // 0x14007cad0
void* Default_Construct_Records_60_IY(void* allocator, void* destination, std::uint64_t count);       // 0x14007ca40

// Owner setters and objects.
void Set_Hover_Group_IY(void* self, void* group);                                                     // 0x140044e90
void Set_Record_Value_By_Key_IY(void* self, std::uint64_t key, std::uint32_t value);                  // 0x1400787c0
void* Construct_SteamAsyncSocketImpl(void* self);                                                     // 0x14006b370
}  // namespace leaf
