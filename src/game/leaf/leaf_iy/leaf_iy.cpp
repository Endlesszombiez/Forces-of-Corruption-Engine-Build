#include "game/platform/steam_socket.hpp"
// Leaf group iy: routines skipped by earlier rounds whose callees are now all
// recovered (READY_ROUND.txt). Original names are unknown for most of them;
// the names describe the behaviour. See REPORT.txt for each address.

#include "game/foundation/byte_compare.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_cw/leaf_api_cw.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/static_templates.hpp"
#include "game/statics/tiny_templates.hpp"

#include <cstdarg>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace {

// ---- layouts ---------------------------------------------------------------

// 0x1d8-byte records held in the owner's array: key qword at +0x68, dword at +0x94.
struct Keyed_Record_IY {
    std::uint8_t Pad_00[0x68];
    std::uint64_t Key_68;
    std::uint8_t Pad_70[0x94 - 0x70];
    std::uint32_t Value_94;
    std::uint8_t Pad_98[0x1d8 - 0x98];
};
static_assert(sizeof(Keyed_Record_IY) == 0x1d8);
static_assert(offsetof(Keyed_Record_IY, Key_68) == 0x68);
static_assert(offsetof(Keyed_Record_IY, Value_94) == 0x94);

// Owner of the record array (+0x2d0 begin, +0x2d8 end) and its enable byte.
struct Keyed_Record_Owner_IY {
    std::uint8_t Pad_0000[0x2d0];
    Keyed_Record_IY* Begin_2d0;
    Keyed_Record_IY* End_2d8;
    std::uint8_t Pad_02e0[0x344 - 0x2e0];
    std::uint8_t Enabled_344;
};
static_assert(offsetof(Keyed_Record_Owner_IY, Begin_2d0) == 0x2d0);
static_assert(offsetof(Keyed_Record_Owner_IY, End_2d8) == 0x2d8);
static_assert(offsetof(Keyed_Record_Owner_IY, Enabled_344) == 0x344);

// Owner whose field at +0x960 holds the current hover group.
struct Hover_Owner_IY {
    std::uint8_t Pad_0000[0x960];
    void* Hover_Group_960;
};
static_assert(offsetof(Hover_Owner_IY, Hover_Group_960) == 0x960);

// Wide name at +0x08 (tidied with the wstring helper) and a string at +0x28.
struct Text_And_Name_IY {
    std::uint8_t Pad_00[0x8];
    game_stl::WString Name_08;
    game_stl::String Text_28;
};
static_assert(sizeof(Text_And_Name_IY) == 0x48);
static_assert(offsetof(Text_And_Name_IY, Name_08) == 0x8);
static_assert(offsetof(Text_And_Name_IY, Text_28) == 0x28);

// Two std::string members at +0 and +0x20; stride 0x40 (or 0x60 with a 0x20 tail).
struct Two_String_Record_40_IY {
    game_stl::String First_00;
    game_stl::String Second_20;
};
static_assert(sizeof(Two_String_Record_40_IY) == 0x40);

struct Two_String_Record_60_IY {
    game_stl::String First_00;
    game_stl::String Second_20;
    std::uint8_t Tail_40[0x20];
};
static_assert(sizeof(Two_String_Record_60_IY) == 0x60);

// MSVC map node (left, parent, right, color, isnil) of the 0x30-byte sentinel.
struct Map_Node_30_IY {
    Map_Node_30_IY* Left_00;
    Map_Node_30_IY* Parent_08;
    Map_Node_30_IY* Right_10;
    std::uint8_t Color_18;
    std::uint8_t IsNil_19;
    std::uint8_t Pad_1a[0x30 - 0x1a];
};
static_assert(sizeof(Map_Node_30_IY) == 0x30);

// Class SteamAsyncSocketImpl (RTTI, vtable 0x1408038f8). The map-like header at
// +0x10 (sentinel head) and +0x18 (count) is the only part this constructor sets
// besides the flags; the other fields are named by their offsets.
struct SteamAsyncSocketImpl {
    void* Vtable_00;
    std::uint32_t Field_08;
    std::uint8_t Pad_0c[4];
    Map_Node_30_IY* Head_10;
    std::uint64_t Count_18;
    std::uint64_t Field_20;
    std::int64_t Field_28;
    std::uint32_t Field_30;
    std::uint8_t Pad_34[4];
    std::uint64_t Field_38;
    std::uint8_t Flag_40;
};
static_assert(offsetof(SteamAsyncSocketImpl, Field_08) == 0x8);
static_assert(offsetof(SteamAsyncSocketImpl, Head_10) == 0x10);
static_assert(offsetof(SteamAsyncSocketImpl, Count_18) == 0x18);
static_assert(offsetof(SteamAsyncSocketImpl, Field_28) == 0x28);
static_assert(offsetof(SteamAsyncSocketImpl, Field_38) == 0x38);
static_assert(offsetof(SteamAsyncSocketImpl, Flag_40) == 0x40);

// ---- memory helpers --------------------------------------------------------

void Store_Qword(void* destination, std::uint64_t value) {
    std::memcpy(destination, &value, sizeof(value));
}

// movups load of 16 bytes followed by the store to destination.
void Copy_16(void* destination, const void* source) {
    std::uint8_t buffer[16];
    std::memcpy(buffer, source, sizeof(buffer));
    std::memcpy(destination, buffer, sizeof(buffer));
}

// Aligned block of the 0x27-padded allocation: the block pointer is kept at [-8].
void* Aligned_From_Block(void* block) {
    auto** aligned = reinterpret_cast<void**>((reinterpret_cast<std::uintptr_t>(block) + 0x27) & ~std::uintptr_t{0x1f});
    aligned[-1] = block;
    return aligned;
}

// std::allocator<T>::allocate(count) for elements of ElementSize bytes. The
// original throws bad_array_new_length (0x1400225f0) when count reaches MaxCount.
template <std::uint64_t MaxCount, std::uint64_t ElementSize>
void* Allocate_Elements(std::uint64_t count) {
    if (count >= MaxCount) leaf::Throw_Bad_Array_New_Length_Entry();
    return game_stl::Allocate_Bytes(count * ElementSize);
}

// std::vector storage reset: frees the old block (capacity in bytes masked to the
// element size) and sets begin, begin + count and begin + capacity.
// Returns the new end pointer, which the original leaves in rax.
template <typename T>
void* Reset_Vector_Storage(void* object, void* begin, std::uint64_t count, std::uint64_t capacity) {
    auto* vector = static_cast<game_stl::Vector<T>*>(object);
    if (vector->First != nullptr) {
        const std::uint64_t bytes = (reinterpret_cast<std::uintptr_t>(vector->End) -
                                     reinterpret_cast<std::uintptr_t>(vector->First)) &
                                    ~static_cast<std::uint64_t>(sizeof(T) - 1);
        game_stl::Deallocate_Bytes(vector->First, bytes);
    }
    auto* first = static_cast<T*>(begin);
    vector->First = first;
    vector->Last = first + count;
    vector->End = first + capacity;
    return vector->End;
}

// std::string operator< (0x14076c5d0 is memcmp): true when the first string is
// less than the second, as the original computes it from the sign bit.
std::uint32_t String_Less_Core(const game_stl::String* first, const game_stl::String* second) {
    const std::uint64_t size = first->Size < second->Size ? first->Size : second->Size;
    std::uint32_t result = static_cast<std::uint32_t>(
        foundation::Compare_Byte_Spans( first->c_str(), second->c_str(), size));
    if (result == 0) {
        if (first->Size < second->Size) return 1;
        result = 0;
    }
    return result >> 31;
}

}  // namespace

namespace leaf {

// ---- 0x14001de90: allocate bytes, always through the aligned path -----------
// Unlike game_stl::Allocate_Bytes there is no size-0 or small-block branch.
void* Allocate_Aligned_Always_IY(std::uint64_t bytes) {
    const std::uint64_t padded = bytes + 0x27;
    if (padded <= bytes) Throw_Bad_Array_New_Length_Entry();
    void* block = game_stl::Game_New(padded);
    if (block == nullptr) game_stl::Invalid_Parameter();
    return Aligned_From_Block(block);
}

// ---- allocation of count elements (see Allocate_Elements) -------------------
void* Allocate_Count_Qwords_IY(void*, std::uint64_t count) {
    return Allocate_Elements<0x2000000000000000, 8>(count);  // 0x140022650
}

void* Allocate_Count_Wchars_IY(void*, std::uint64_t count) {
    return Allocate_Elements<0x8000000000000000, 2>(count);  // 0x1400226c0
}

void* Allocate_Count_Records_80_IY(void*, std::uint64_t count) {
    return Allocate_Elements<0x333333333333334, 0x50>(count);  // 0x140025880
}

void* Allocate_Count_Records_32_IY(void*, std::uint64_t count) {
    return Allocate_Elements<0x800000000000000, 0x20>(count);  // 0x1400258f0
}

void* Allocate_Count_Dwords_IY(void*, std::uint64_t count) {
    return Allocate_Elements<0x4000000000000000, 4>(count);  // 0x140048c40
}

void* Allocate_Count_Records_16_IY(void*, std::uint64_t count) {
    return Allocate_Elements<0x1000000000000000, 0x10>(count);  // 0x140058890
}

void* Allocate_Count_Records_64_IY(void*, std::uint64_t count) {
    return Allocate_Elements<0x400000000000000, 0x40>(count);  // 0x14007cc80
}

// 0x140058830: byte count allocation (no element limit).
void* Allocate_Bytes_IY(void*, std::uint64_t bytes) {
    return game_stl::Allocate_Bytes(bytes);
}

// ---- vector storage and strings ----------------------------------------------

// 0x140048380: vector<uint32_t> storage reset (4-byte elements).
void* Reset_Vector_Dwords_IY(void* self, void* begin, std::uint64_t count, std::uint64_t capacity) {
    return Reset_Vector_Storage<std::uint32_t>(self, begin, count, capacity);
}

// 0x140048410: vector<uint64_t> storage reset (8-byte elements).
void* Reset_Vector_Qwords_IY(void* self, void* begin, std::uint64_t count, std::uint64_t capacity) {
    return Reset_Vector_Storage<std::uint64_t>(self, begin, count, capacity);
}

// 0x140066600: destroys the strings of a vector of 0x20-byte string records, then
// frees its storage and clears the three pointers (only when the block exists).
// Native implementation in game/foundation/string_records.cpp.

// 0x140058230: tidies the string at +0x28 (with its deallocation), then the wstring
// at +0x08 through 0x14001eb00 (game_stl::Tidy for WString).
void Tidy_Text_And_Name_IY(void* self) {
    auto* record = static_cast<Text_And_Name_IY*>(self);
    game_stl::Tidy(&record->Text_28);
    game_stl::Tidy(&record->Name_08);
}

// 0x14004f600: operator< for two std::string objects (self, other).
std::uint32_t String_Less_IY(void* first, void* second) {
    return String_Less_Core(static_cast<const game_stl::String*>(first),
                            static_cast<const game_stl::String*>(second));
}

// 0x14006aee0: operator< of its second and third arguments; the first is unused.
std::uint32_t String_Less_Skip_First_IY(void*, void* first, void* second) {
    return String_Less_Core(static_cast<const game_stl::String*>(first),
                            static_cast<const game_stl::String*>(second));
}

// 0x14007b6d0: wstring move assignment (self takes other's 0x20 bytes, other is
// reset to empty with capacity 7). Returns self.
void* Move_Assign_WString_IY(void* self, void* other) {
    auto* target = static_cast<game_stl::WString*>(self);
    auto* source = static_cast<game_stl::WString*>(other);
    if (target != source) {
        game_stl::Tidy(target);
        std::memcpy(target, source, sizeof(game_stl::WString));
        source->Size = 0;
        source->Capacity = 7;
        source->Buffer[0] = 0;
    }
    return target;
}

// ---- record moves and constructions ------------------------------------------

// 0x1400256e0: move-constructs 0x20-byte strings from [first, last) into the
// destination (the source strings are reset to empty), then destroys the empty
// range at the end (0x140025180). Returns the destination end.
void* Move_Strings_20_IY(void* first_arg, void* last_arg, void* destination, void* allocator) {
    (void)allocator;
    auto* first = static_cast<std::uint8_t*>(first_arg);
    auto* last = static_cast<std::uint8_t*>(last_arg);
    std::uint8_t* out = static_cast<std::uint8_t*>(destination);
    if (first != last) {
        for (std::uint8_t* source = first; source != last; source += 0x20, out += 0x20) {
            Store_Qword(out, 0);
            Store_Qword(out + 0x10, 0);
            Store_Qword(out + 0x18, 0);
            Copy_16(out, source);
            Copy_16(out + 0x10, source + 0x10);
            Store_Qword(source + 0x10, 0);
            Store_Qword(source + 0x18, 0xf);
            source[0] = 0;
        }
    }
    statics::Destroy_Range_Strings<0x20>(out, out);
    return out;
}

// 0x14007cad0: move-constructs the two strings of each 0x40-byte record from
// [first, last) into the destination, resetting the sources; the tail destroys
// the empty range at the destination end (0x140079450).
void Move_Range_Two_Strings_40_IY(void* allocator, void* first_arg, void* last_arg, void* destination) {
    (void)allocator;
    auto* first = static_cast<std::uint8_t*>(first_arg);
    auto* last = static_cast<std::uint8_t*>(last_arg);
    std::uint8_t* out = static_cast<std::uint8_t*>(destination);
    if (first != last) {
        for (std::uint8_t* source = first; source != last; source += 0x40, out += 0x40) {
            Store_Qword(out, 0);
            Store_Qword(out + 0x10, 0);
            Store_Qword(out + 0x18, 0);
            Copy_16(out, source);
            Copy_16(out + 0x10, source + 0x10);
            Store_Qword(source + 0x10, 0);
            Store_Qword(source + 0x18, 0xf);
            source[0] = 0;
            Store_Qword(out + 0x20, 0);
            Store_Qword(out + 0x30, 0);
            Store_Qword(out + 0x38, 0);
            Copy_16(out + 0x20, source + 0x20);
            Copy_16(out + 0x30, source + 0x30);
            Store_Qword(source + 0x30, 0);
            Store_Qword(source + 0x38, 0xf);
            source[0x20] = 0;
        }
    }
    statics::Destroy_Range_Two_Strings<0x20, 0x0, 0x40>(out, out);
}

// 0x14007ca40: value-constructs `count` 0x60-byte records (two empty strings at
// +0 and +0x20, the rest zero) at destination. Returns the end pointer.
void* Default_Construct_Records_60_IY(void* allocator, void* destination, std::uint64_t count) {
    (void)allocator;
    auto* records = static_cast<Two_String_Record_60_IY*>(destination);
    for (std::uint64_t i = 0; i < count; ++i) {
        Two_String_Record_60_IY* record = records + i;
        std::memset(record, 0, sizeof(*record));
        game_stl::Construct_Empty(&record->First_00);
        game_stl::Construct_Empty(&record->Second_20);
    }
    Two_String_Record_60_IY* end = records + count;
    statics::Destroy_Range_Two_Strings<0x20, 0x0, 0x60>(reinterpret_cast<std::uint8_t*>(end),
                                                        reinterpret_cast<std::uint8_t*>(end));
    return end;
}

// ---- owners and objects ------------------------------------------------------

// 0x140044e90: sets the hover group at +0x960. The old group gets opacity 0, the
// new group opacity 1.0 (through 0x140044f00, the leaf_cw entry point).
void Set_Hover_Group_IY(void* self, void* group) {
    auto* owner = static_cast<Hover_Owner_IY*>(self);
    void* old_group = owner->Hover_Group_960;
    if (group == old_group) return;
    if (old_group != nullptr) leaf::Set_Group_Hover_Opacity_CW(self, old_group, 0.0f);
    if (group != nullptr) {
        owner->Hover_Group_960 = group;
        leaf::Set_Group_Hover_Opacity_CW(self, group, 1.0f);
        return;
    }
    owner->Hover_Group_960 = nullptr;
}

// 0x1400787c0: when the owner's enable byte is set, stores `value` at +0x94 of the
// first record of the array whose qword key at +0x68 equals key, then refreshes
// the owner through 0x14006deb0.
void Set_Record_Value_By_Key_IY(void* self, std::uint64_t key, std::uint32_t value) {
    auto* owner = static_cast<Keyed_Record_Owner_IY*>(self);
    if (owner->Enabled_344 == 0) return;
    const std::intptr_t bytes = reinterpret_cast<std::intptr_t>(owner->End_2d8) -
                                reinterpret_cast<std::intptr_t>(owner->Begin_2d0);
    const std::intptr_t count = bytes / 0x1d8;
    for (std::intptr_t i = 0; i < count; ++i) {
        Keyed_Record_IY* record = owner->Begin_2d0 + i;
        if (record->Key_68 == key) {
            record->Value_94 = value;
            break;
        }
    }
    Update_Sum_Of_Spans_Div_472(self);
}

// 0x14006b370: constructor of SteamAsyncSocketImpl. Sets the vtable, the header
// fields and a sentinel map node (0x30 bytes, colour 1, isnil 1).
void* Construct_SteamAsyncSocketImpl(void* self) {
    return engine::steam::Construct_Steam_Socket(self);
}

}  // namespace leaf

REIMPL_REPLACE(0x14001de90, leaf::Allocate_Aligned_Always_IY);
REIMPL_REPLACE(0x140022650, leaf::Allocate_Count_Qwords_IY);
REIMPL_REPLACE(0x1400226c0, leaf::Allocate_Count_Wchars_IY);

REIMPL_REPLACE(0x1400256e0, leaf::Move_Strings_20_IY);
REIMPL_REPLACE(0x140025880, leaf::Allocate_Count_Records_80_IY);
REIMPL_REPLACE(0x1400258f0, leaf::Allocate_Count_Records_32_IY);
REIMPL_REPLACE(0x140044e90, leaf::Set_Hover_Group_IY);
REIMPL_REPLACE(0x140048380, leaf::Reset_Vector_Dwords_IY);
REIMPL_REPLACE(0x140048410, leaf::Reset_Vector_Qwords_IY);
REIMPL_REPLACE(0x140048c40, leaf::Allocate_Count_Dwords_IY);

REIMPL_REPLACE(0x14004f600, leaf::String_Less_IY);
REIMPL_REPLACE(0x140058230, leaf::Tidy_Text_And_Name_IY);
REIMPL_REPLACE(0x140058830, leaf::Allocate_Bytes_IY);
REIMPL_REPLACE(0x140058890, leaf::Allocate_Count_Records_16_IY);
REIMPL_REPLACE(0x14006aee0, leaf::String_Less_Skip_First_IY);
REIMPL_REPLACE(0x14006b370, leaf::Construct_SteamAsyncSocketImpl);
REIMPL_REPLACE(0x1400787c0, leaf::Set_Record_Value_By_Key_IY);
REIMPL_REPLACE(0x14007b6d0, leaf::Move_Assign_WString_IY);
REIMPL_REPLACE(0x14007ca40, leaf::Default_Construct_Records_60_IY);
REIMPL_REPLACE(0x14007cad0, leaf::Move_Range_Two_Strings_40_IY);
REIMPL_REPLACE(0x14007cc80, leaf::Allocate_Count_Records_64_IY);

