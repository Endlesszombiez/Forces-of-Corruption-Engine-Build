#include "game/ui/audio_options.hpp"
#include "game/render/lightning.hpp"
#include "game/audio/lifecycle.hpp"
#include "game/net/float_quantizer.hpp"
// Leaf group ir: small original routines from leaf_ir/ASSIGNMENT.txt that earlier
// workers skipped. Every direct callee is recovered and called through its leaf::
// entry point (leaf_api_ir.hpp, leaf_bk/leaf_api_bk.hpp), a msvc_stl helper, or
// original runtime code called with reimpl::call. Original names are unknown for
// most of them; the names describe what each routine does.
#include "game/foundation/byte_compare.hpp"
#include <cstdarg>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <new>

#include "core/hook.hpp"
#include "game/leaf/leaf_is/leaf_api_is.hpp"
#include "game/leaf/leaf_bk/leaf_api_bk.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/static_templates.hpp"
#include "game/statics/tiny_templates.hpp"

namespace {

// ---- 0x140015110 ------------------------------------------------------------
// Original name unknown. Runs the float-quantizer initializer (0x140241890) on
// the twelve 16-byte entries at 0x140b09c40, then tail-calls the quantized-field
// initializer (0x140241940) on the table head with 32 bits.
// The engine owns and fully initializes all protocol fields, avoiding the
// original interval where only field zero had a width.
void Initialize_Quantizer_Table_Then_Bits_32() {
    net::Reset_Event_Quantizers();
}
REIMPL_REPLACE(0x140015110, Initialize_Quantizer_Table_Then_Bits_32);

// ---- 0x140019430 ------------------------------------------------------------
// CRT dynamic initializer. Sets the two float4 globals at 0x140a2a8e0 and
// 0x140a2a8f0 to one, then allocates a 0x30-byte circular list head (next, prev
// and self pointers point at the node, flags 1 and 1 at +0x18), stores it at
// 0x140a2a928, clears 0x140a2a870 and the byte at 0x140a2a878, and registers
// the atexit function 0x1407f2b20. Returns atexit's result.
struct Circular_Head_30 {
    Circular_Head_30* Next_00;
    Circular_Head_30* Prev_08;
    Circular_Head_30* Self_10;
    std::uint8_t Flag_18;
    std::uint8_t Flag_19;
    std::uint8_t Pad_1a[0x16];
};
static_assert(sizeof(Circular_Head_30) == 0x30);
static_assert(offsetof(Circular_Head_30, Flag_18) == 0x18);

std::int32_t Init_Float4_Pair_And_List_Head_At_Exit() {engine::graphics::Lightning_Templates();return 0;}
REIMPL_REPLACE(0x140019430, Init_Float4_Pair_And_List_Head_At_Exit);

// ---- 0x14001a000 ------------------------------------------------------------
// CRT dynamic initializer. Allocates 50000 elements of 0x1c bytes behind an
// 8-byte count cookie (0x155cc8 bytes), zeroes the first two qwords of every
// element (the other twelve bytes stay uninitialized), stores the element pointer
// at 0x140b31cd0 (null when the allocation fails) and the count at 0x140b31cd8,
// then registers the atexit destructor 0x1407f4350.
#pragma pack(push, 4)
struct Zeroed_Pair_Element_1c {
    std::uint64_t First_00;
    std::uint64_t Second_08;
    std::uint8_t Unknown_10[0xc];
};
#pragma pack(pop)
static_assert(sizeof(Zeroed_Pair_Element_1c) == 0x1c);

std::int32_t Init_Pair_Table_50000_At_Exit() {
    constexpr std::uint32_t kCount = 50000;
    auto* block = static_cast<std::uint64_t*>(reimpl::call<void*>(0x140769c9c, std::uint64_t{0x155cc8}));
    Zeroed_Pair_Element_1c* elements = nullptr;
    if (block != nullptr) {
        block[0] = kCount;
        elements = reinterpret_cast<Zeroed_Pair_Element_1c*>(block + 1);
        for (std::uint32_t i = 0; i < kCount; ++i) {
            elements[i].First_00 = 0;
            elements[i].Second_08 = 0;
        }
    }
    *reimpl::at<Zeroed_Pair_Element_1c*>(0x140b31cd0) = elements;
    *reimpl::at<std::uint32_t>(0x140b31cd8) = kCount;
    return reimpl::call<std::int32_t>(0x140769ee4, reimpl::at<void>(0x1407f4350));
}
REIMPL_REPLACE(0x14001a000, Init_Pair_Table_50000_At_Exit);

// ---- 0x14001a070 ------------------------------------------------------------
// CRT dynamic initializer. Allocates 50000 elements of 0x18 bytes (0x124f80
// bytes, no cookie), sets each element's int at +0 to 1, its qword at +8 to 0,
// its dword at +0x10 to 0 and its byte at +0x14 to 0, stores the array pointer at
// 0x140b31ce8 (null on failure) and the count at 0x140b31cf0, then registers the
// atexit destructor 0x1407f4370.
struct Flagged_Element_18 {
    std::int32_t Flag_00;
    std::uint8_t Pad_04[4];
    std::uint64_t Field_08;
    std::uint32_t Field_10;
    std::uint8_t Field_14;
    std::uint8_t Pad_15[3];
};
static_assert(sizeof(Flagged_Element_18) == 0x18);

std::int32_t Init_Flagged_Table_50000_At_Exit() {
    constexpr std::uint32_t kCount = 50000;
    auto* elements = static_cast<Flagged_Element_18*>(reimpl::call<void*>(0x140769c9c, std::uint64_t{0x124f80}));
    if (elements != nullptr) {
        for (std::uint32_t i = 0; i < kCount; ++i) {
            elements[i].Flag_00 = 1;
            elements[i].Field_08 = 0;
            elements[i].Field_10 = 0;
            elements[i].Field_14 = 0;
        }
    }
    *reimpl::at<Flagged_Element_18*>(0x140b31ce8) = elements;
    *reimpl::at<std::uint32_t>(0x140b31cf0) = kCount;
    return reimpl::call<std::int32_t>(0x140769ee4, reimpl::at<void>(0x1407f4370));
}
REIMPL_REPLACE(0x14001a070, Init_Flagged_Table_50000_At_Exit);

// ---- 0x14001e830 ------------------------------------------------------------
// Copy constructor of std::exception (vtable 0x1407ff7f8): stores the vtable,
// zeroes the 16-byte message data, copies the source message through
// __std_exception_copy (0x14076af54), returns this. Same body as the shared
// template in statics/static_templates.hpp.
REIMPL_REPLACE(0x14001e830, (statics::Copy_Construct_Exception<0x1407ff7f8>));

// ---- 0x14001eaa0 ------------------------------------------------------------
// std::string::_Tidy_deallocate of the game's MSVC string: frees the heap buffer
// when capacity >= 16, then size 0, capacity 15 and an empty buffer.
void Tidy_String_Member(game_stl::String* text) {
    game_stl::Tidy(text);
}
REIMPL_REPLACE(0x14001eaa0, Tidy_String_Member);

// ---- 0x14001eb00 ------------------------------------------------------------
// std::wstring::_Tidy_deallocate: frees the heap buffer when capacity >= 8
// (bytes = (capacity + 1) * 2), then size 0, capacity 7 and an empty buffer.
void Tidy_WString_Member(game_stl::WString* text) {
    game_stl::Tidy(text);
}
REIMPL_REPLACE(0x14001eb00, Tidy_WString_Member);

// ---- 0x1400225f0 ------------------------------------------------------------
// Throws std::bad_array_new_length. The exception object is built on the stack
// by 0x14001e800 (18-byte object: vtable, message pointer, _DoFree) and thrown
// through _CxxThrowException (0x14076b00c) with ThrowInfo 0x1409cad90. Never
// returns.
void Throw_Bad_Array_New_Length() {
    throw std::bad_array_new_length{};
}
REIMPL_REPLACE(0x1400225f0, Throw_Bad_Array_New_Length);

// ---- 0x1400229d0, 0x14002d600, 0x140048da0, 0x140025a00, 0x140058900, 0x14007cd90 ----
// std::allocator::deallocate for element sizes 8, 2, 4, 32, 16 and 64 (rcx is the
// allocator, unused). The byte count is count * element size, then the aligned
// deallocation tail of game_stl::Deallocate_Bytes.
void Deallocate_Count_Stride_8(void* /*allocator*/, void* pointer, std::uint64_t count) {
    game_stl::Deallocate_Bytes(pointer, count * 8);
}
REIMPL_REPLACE(0x1400229d0, Deallocate_Count_Stride_8);

void Deallocate_Count_Stride_2(void* /*allocator*/, void* pointer, std::uint64_t count) {
    game_stl::Deallocate_Bytes(pointer, count * 2);
}
REIMPL_REPLACE(0x14002d600, Deallocate_Count_Stride_2);

void Deallocate_Count_Stride_4(void* /*allocator*/, void* pointer, std::uint64_t count) {
    game_stl::Deallocate_Bytes(pointer, count * 4);
}
REIMPL_REPLACE(0x140048da0, Deallocate_Count_Stride_4);

void Deallocate_Count_Stride_32(void* /*allocator*/, void* pointer, std::uint64_t count) {
    game_stl::Deallocate_Bytes(pointer, count * 32);
}
REIMPL_REPLACE(0x140025a00, Deallocate_Count_Stride_32);

void Deallocate_Count_Stride_16(void* /*allocator*/, void* pointer, std::uint64_t count) {
    game_stl::Deallocate_Bytes(pointer, count * 16);
}
REIMPL_REPLACE(0x140058900, Deallocate_Count_Stride_16);

void Deallocate_Count_Stride_64(void* /*allocator*/, void* pointer, std::uint64_t count) {
    game_stl::Deallocate_Bytes(pointer, count * 64);
}
REIMPL_REPLACE(0x14007cd90, Deallocate_Count_Stride_64);

// ---- 0x14007cd50 ------------------------------------------------------------
// std::allocator::deallocate with a byte count (rcx is the allocator, unused).
void Deallocate_Bytes_Allocator(void* /*allocator*/, void* pointer, std::uint64_t bytes) {
    game_stl::Deallocate_Bytes(pointer, bytes);
}
REIMPL_REPLACE(0x14007cd50, Deallocate_Bytes_Allocator);

// ---- 0x14004f5b0 ------------------------------------------------------------
// Compares a game std::string with a C string: returns true when they differ.
// The C string length must equal the string's size and memcmp (0x14076c5d0) must
// report equal for the string to match; the original returns memcmp's zero as
// the equal case.
bool Text_Differs_From_String(game_stl::String* text, const char* other) {
    const std::size_t length = std::strlen(other);
    if (text->Size != length) {
        return true;
    }
    const int compared = foundation::Compare_Byte_Spans( text->c_str(), other, length);
    return compared != 0;
}
REIMPL_REPLACE(0x14004f5b0, Text_Differs_From_String);

// ---- 0x1400501e0 ------------------------------------------------------------
// Never returns: raises std::_Xout_of_range("invalid string position") (0x140740900).
void Throw_Invalid_String_Position() {
    reimpl::call<void>(0x140740900, reimpl::at<const char>(0x1408022e0));
}
REIMPL_REPLACE(0x1400501e0, Throw_Invalid_String_Position);

// Shared CRT scanners are owned by foundation/scanning.cpp.

// ---- 0x14006a440 ------------------------------------------------------------
// Original name unknown. When the owner's field at +0x10 is set, stores value at
// dst through the tagged-record reset (0x14006bde0); otherwise initializes dst as
// an int/word record with (0, 0) (0x140202370). Returns dst.
struct Owner_14006a440 {
    std::uint8_t Pad_00[0x10];
    void* Field_10;
};
static_assert(offsetof(Owner_14006a440, Field_10) == 0x10);

void* Store_Qword_Or_Init_Record(void* self, void* dst, std::uint64_t value) {
    auto* owner = static_cast<Owner_14006a440*>(self);
    if (owner->Field_10 != nullptr) {
        leaf::Reset_Tagged_Then_Store_Qword_Entry(owner->Field_10, dst, value);
    } else {
        leaf_f::Init_Int_Word_Record(static_cast<leaf_f::IntWordRecord*>(dst), 0, 0);
    }
    return dst;
}
REIMPL_REPLACE(0x14006a440, Store_Qword_Or_Init_Record);

// ---- 0x140082580 ------------------------------------------------------------
// Original name unknown. Fills the four floats at 0x140a61c00 with the scale
// entries 0..3 of the owner at 0x140a7d0a0 (0x14021cef0).
void Fill_Four_Scale_Entries() {
    float* out = engine::ui::Audio_Options().Saved_Scales;
    for (std::uint32_t i = 0; i < 4; ++i) {
        out[i] = leaf::Scale_Entry_Or_One_Entry(audio::Primary_Audio_Field<void,0x0>(), i);
    }
}
REIMPL_REPLACE(0x140082580, Fill_Four_Scale_Entries);

// ---- 0x1400bac60 ------------------------------------------------------------
// Original name unknown. Compares two game std::wstrings: false when their sizes
// differ, otherwise true when every wchar_t matches (the loop runs over the left
// string's size).
bool WString_Equal_Same_Size(game_stl::WString* left, game_stl::WString* right) {
    const wchar_t* left_data = left->c_str();
    const wchar_t* right_data = right->c_str();
    if (left->Size != right->Size) {
        return false;
    }
    for (std::uint64_t i = 0; i < left->Size; ++i) {
        if (left_data[i] != right_data[i]) {
            return false;
        }
    }
    return true;
}
REIMPL_REPLACE(0x1400bac60, WString_Equal_Same_Size);

// ---- 0x1400f4fa0 ------------------------------------------------------------
// Original name unknown. Constructor of a 0x70-byte record: index -1, an empty
// std::string at +8, byte 0 at +0x28, zeroed words at +0x2c and +0x34, an empty
// std::wstring at +0x40 (capacity 7), and zeroed qwords at +0x60 and +0x68.
// Returns this.
struct Unidentified_Record_70 {
    std::int32_t Index_00;
    std::uint8_t Pad_04[4];
    game_stl::String Name_08;
    std::uint8_t Flag_28;
    std::uint8_t Unknown_29[3];
    std::uint8_t Unknown_2c[8];
    std::uint8_t Unknown_34[8];
    std::uint8_t Unknown_3c[4];
    game_stl::WString Name_40;
    std::uint8_t Unknown_60[8];
    std::uint8_t Unknown_68[8];
};
static_assert(sizeof(Unidentified_Record_70) == 0x70);
static_assert(offsetof(Unidentified_Record_70, Name_08) == 0x08);
static_assert(offsetof(Unidentified_Record_70, Flag_28) == 0x28);
static_assert(offsetof(Unidentified_Record_70, Unknown_2c) == 0x2c);
static_assert(offsetof(Unidentified_Record_70, Unknown_34) == 0x34);
static_assert(offsetof(Unidentified_Record_70, Name_40) == 0x40);
static_assert(offsetof(Unidentified_Record_70, Unknown_60) == 0x60);
static_assert(offsetof(Unidentified_Record_70, Unknown_68) == 0x68);

void* Construct_Unidentified_Record_70(void* self) {
    auto* record = static_cast<Unidentified_Record_70*>(self);
    record->Index_00 = -1;
    std::memset(record->Name_08.Buffer, 0, 8);
    record->Name_08.Size = 0;
    record->Name_08.Capacity = 0xf;
    record->Flag_28 = 0;
    std::memset(record->Unknown_2c, 0, 8);
    std::memset(record->Unknown_34, 0, 8);
    std::memset(record->Name_40.Buffer, 0, 8);
    record->Name_40.Size = 0;
    record->Name_40.Capacity = 7;
    std::memset(record->Unknown_60, 0, 8);
    std::memset(record->Unknown_68, 0, 8);
    return self;
}
REIMPL_REPLACE(0x1400f4fa0, Construct_Unidentified_Record_70);

}  // namespace

namespace leaf {
void Tidy_String_Member_Entry(void* text) { Tidy_String_Member(static_cast<game_stl::String*>(text)); }
void Tidy_WString_Member_Entry(void* text) { Tidy_WString_Member(static_cast<game_stl::WString*>(text)); }
void Throw_Bad_Array_New_Length_Entry() { Throw_Bad_Array_New_Length(); }
}  // namespace leaf

