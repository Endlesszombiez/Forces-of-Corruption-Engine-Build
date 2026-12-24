#include "game/leaf/leaf_g/timeout_predicate.hpp"
#include "game/leaf/leaf_g/ratio_predicate.hpp"
#include "game/ui/named_category_count.hpp"
#include "game/ui/named_metadata.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/audio/music_database.hpp"
#include "game/config/game_constants.hpp"
#include "game/modes/manager.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/audio/lifecycle.hpp"
#include "game/foundation/trigonometry.hpp"
// Leaf group g: small original routines whose owning classes are unknown.
// Each struct below declares only the fields the disassembly touches, at the
// offsets the original uses. Original names are unknown unless noted.
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <string>

#include "core/hook.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/leaf/leaf_w/leaf_api_w.hpp"
#include "game/leaf/leaf_v/leaf_api_v.hpp"
#include "game/leaf/leaf_nm/leaf_api_nm.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_uq/leaf_api_uq.hpp"
#include "game/leaf/leaf_xa/leaf_api_xa.hpp"

namespace {

// Reads the global float/int32 values at run time (they are written by the
// game, not constants in the image).
inline std::int32_t Global_Int32(std::uintptr_t va) {
    return *reimpl::at<std::int32_t>(va);
}

inline float Global_Float(std::uintptr_t va) {
    return *engine::config::Game_Constants_Offset<float>(va);
}

// (DAT_140b0a320 - field) as a 32-bit wrapping subtraction, converted to float
// and divided by DAT_140b0a340 converted to float (divss, single precision).
float Ratio_Of_Global_Minus(std::int32_t field) {
    const auto diff = static_cast<std::int32_t>(static_cast<std::uint32_t>(*engine::simulation::Synchronizer_Field<std::int32_t,0>()) -
                                                static_cast<std::uint32_t>(field));
    return static_cast<float>(diff) / static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>());
}

// ---- 0x1402ad0e0 ----------------------------------------------------------
// Returns field 0x470 when the int32 at 0x478 is at least 1, else null.



// ---- 0x1402bab90 ----------------------------------------------------------
// Rotates the 2D vector v by angle (radians). cos and sin are computed by
// 0x140776150 and 0x140776650 only when the exponent of the angle is above
// 0x1d000000; otherwise cos = 1.0f and sin = the angle itself.
// Both new components use the old values of v (x' = c*x - s*y, y' = c*y + s*x).
void Rotate_Vec2_By_Angle(float* v, float angle) {
    std::uint32_t bits;
    std::memcpy(&bits, &angle, sizeof bits);
    const bool large = (bits & 0x7f800000u) > 0x1d000000u;

    float cosine = 1.0f;
    if (large) {
        cosine = foundation::Cosine(angle);
    }
    float sine = angle;
    if (large) {
        sine = foundation::Sine(angle);
    }

    const float old_x = v[0];
    const float old_y = v[1];
    v[1] = cosine * old_y + sine * old_x;
    v[0] = cosine * old_x - sine * old_y;
}
REIMPL_REPLACE(0x1402bab90, Rotate_Vec2_By_Angle);

// ---- 0x1402d2790 ----------------------------------------------------------
// 0x30-byte element of a pointer vector; field roles unknown.
struct StreamEntry30 {
    void* A;                // +0x00, zeroed before delete
    void* B;                // +0x08, zeroed
    void* C;                // +0x10, zeroed
    std::int32_t D;         // +0x18, set to -1
    void* E;                // +0x20, zeroed
    std::int32_t F;         // +0x28, set to -1
};
static_assert(sizeof(StreamEntry30) == 0x30);
static_assert(offsetof(StreamEntry30, D) == 0x18);
static_assert(offsetof(StreamEntry30, E) == 0x20);
static_assert(offsetof(StreamEntry30, F) == 0x28);

struct StreamEntryList {
    std::uint8_t Pad0[0xc];
    std::int32_t Field_0c;   // +0x0c, set to -1 after a non-empty clear
    std::uint8_t Pad1[0x58];
    StreamEntry30** Begin;   // +0x68
    StreamEntry30** End;     // +0x70
};
static_assert(offsetof(StreamEntryList, Field_0c) == 0x0c);
static_assert(offsetof(StreamEntryList, Begin) == 0x68);
static_assert(offsetof(StreamEntryList, End) == 0x70);

// Takes the (unnamed) global stream object at 0x140a7d0b0 through 0x14022bf10
// first, then deletes every element from the front: each non-null element is
// zeroed, deleted with the sized operator delete (0x30), and the slot is
// removed by a memmove of the tail. The -1 at +0x0c is stored only when the
// list was not empty.
void Clear_Stream_Entry_List(void* self) {
    audio::Clear_Music_Playback(*static_cast<audio::Music_Manager*>(self), true);
}
REIMPL_REPLACE(0x1402d2790, Clear_Stream_Entry_List);

// ---- 0x1402d5240 ----------------------------------------------------------
// Forwards to 0x1402d5440 with mode 2 and a zero fifth argument. Returns 0
// without forwarding when the second argument is null. The fifth argument is
// a float and the sixth a byte, both passed on the stack.
std::int32_t Forward_To_1402d5440(void* first, void* second, void* third, void* fourth,
                                  float fifth, std::uint8_t sixth) {
    if (second == nullptr) {
        return 0;
    }
    return static_cast<std::int32_t>(leaf::Start_SFX_Event_XA(first, second, std::uint32_t{2}, static_cast<const float*>(third),
                                      nullptr, fourth, fifth, sixth));
}
REIMPL_REPLACE(0x1402d5240, Forward_To_1402d5440);

// ---- 0x1402f6270 ----------------------------------------------------------
// The first argument is overwritten (mov rcx, rdx) before the tail jump, so it
// is unused. Returns whatever 0x1403973b0 returns (a pointer).
void* Tail_To_1403973b0_If_Nonnull(void* /*unused*/, void* object) {
    if (object == nullptr) {
        return nullptr;
    }
    return static_cast<void*>(leaf::GameObject_Get_Effective_Type_OV(object));
}
REIMPL_REPLACE(0x1402f6270, Tail_To_1403973b0_If_Nonnull);

// ---- 0x140331cc0 ----------------------------------------------------------
struct FlagElement {
    std::uint8_t Pad0[0x108];
    std::uint8_t Flag_108;
};
static_assert(offsetof(FlagElement, Flag_108) == 0x108);

struct FlagElementList {
    std::uint8_t Pad0[0x10];
    FlagElement** Items;   // +0x10
    std::int32_t Count;    // +0x18
};
static_assert(offsetof(FlagElementList, Items) == 0x10);
static_assert(offsetof(FlagElementList, Count) == 0x18);

// First element whose byte at +0x108 is nonzero, or null. Elements are
// dereferenced without a null check, as in the original.
void* First_Element_With_Flag_108(void* self) {
    auto* list = static_cast<FlagElementList*>(self);
    for (std::int32_t i = 0; i < list->Count; ++i) {
        FlagElement* element = list->Items[i];
        if (element->Flag_108 != 0) {
            return element;
        }
    }
    return nullptr;
}
REIMPL_REPLACE(0x140331cc0, First_Element_With_Flag_108);

// ---- 0x140347af0 ----------------------------------------------------------
// Global table of 72-byte records at 0x140a174e8; the first qword of record
// `index` points to an object. Calls 0x14034cac0 with the object's field at
// +0x90 when it is set, else returns 0.
struct TableObject90 {
    std::uint8_t Pad0[0x90];
    void* Field_90;
};
static_assert(offsetof(TableObject90, Field_90) == 0x90);

std::int32_t Table72_Field90_Dispatch(std::int32_t index) {
    if (index<0 || static_cast<std::size_t>(index)>=engine::ui::kNamedMetadataCount) return 0;
    auto* object=static_cast<TableObject90*>(engine::ui::Named_Binding(index));
    if (!object) return 0;
    void* argument = object->Field_90;
    if (argument == nullptr) {
        return 0;
    }
    return static_cast<std::int32_t>(tiny::Get_Dword_Field<0x8>(argument));
}
REIMPL_REPLACE(0x140347af0, Table72_Field90_Dispatch);
extern "C" std::int32_t Owned_Named_Category_Count(std::int32_t index){return Table72_Field90_Dispatch(index);}

// ---- 0x14034c630 ----------------------------------------------------------
struct TextOwner {
    std::uint8_t Pad0[0x80];
    std::string* Text;   // +0x80
};
static_assert(offsetof(TextOwner, Text) == 0x80);

// Character data of the string at +0x80, or null when that pointer is null
// or the string is empty. The original returns the heap pointer when the
// capacity exceeds 15, else the inline buffer; c_str() yields the same.
const char* Text_CStr_Or_Null(void* self) {
    auto* owner = static_cast<TextOwner*>(self);
    std::string* text = owner->Text;
    if (text == nullptr || text->empty()) {
        return nullptr;
    }
    return text->c_str();
}
REIMPL_REPLACE(0x14034c630, Text_CStr_Or_Null);

// ---- 0x14035f790 (leaf) ---------------------------------------------------
struct Flag30Object {
    std::uint8_t Pad0[0x30];
    std::uint8_t Flag_30;
};
static_assert(offsetof(Flag30Object, Flag_30) == 0x30);

struct Flag30Owner {
    std::uint8_t Pad0[0x1f0];
    Flag30Object* Child;   // +0x1f0
};
static_assert(offsetof(Flag30Owner, Child) == 0x1f0);

}  // namespace

namespace leaf {

// Byte at +0x30 of the object at +0x1f0, zero-extended; 0 when that pointer
// is null.
std::uint32_t Byte_30_Of_Ptr_1F0_Or_Zero(void* self) {
    auto* owner = static_cast<Flag30Owner*>(self);
    if (owner->Child == nullptr) {
        return 0;
    }
    return owner->Child->Flag_30;
}
REIMPL_REPLACE(0x14035f790, leaf::Byte_30_Of_Ptr_1F0_Or_Zero);

}  // namespace leaf

namespace {

// ---- 0x140373500 ----------------------------------------------------------
struct PairOwner {
    std::uint8_t Pad0[0x2124];
    std::int32_t Field_2124;
    std::int32_t Field_2128;   // used for index 2
    std::int32_t Field_212c;   // used for index 1
};
static_assert(offsetof(PairOwner, Field_2124) == 0x2124);
static_assert(offsetof(PairOwner, Field_2128) == 0x2128);
static_assert(offsetof(PairOwner, Field_212c) == 0x212c);

// Index 2 returns Field_2128 and index 1 returns Field_212c when that value is
// non-negative. Any other case, including a negative value, returns
// Field_2124.
std::int32_t Field_Pair_By_Index(void* self, std::int32_t index) {
    auto* owner = static_cast<PairOwner*>(self);
    if (index == 2) {
        if (owner->Field_2128 >= 0) {
            return owner->Field_2128;
        }
    } else if (index == 1) {
        if (owner->Field_212c >= 0) {
            return owner->Field_212c;
        }
    }
    return owner->Field_2124;
}
REIMPL_REPLACE(0x140373500, Field_Pair_By_Index);

// ---- 0x140373670 (leaf) ---------------------------------------------------
struct Entry16 {
    std::uint64_t Key_00;
    void* Value_08;
};
static_assert(sizeof(Entry16) == 0x10);
static_assert(offsetof(Entry16, Value_08) == 0x08);

struct EntryListOwner {
    std::uint8_t Pad0[0xc40];
    Entry16* Entries;       // +0xc40
    std::int32_t Count_c48; // +0xc48
};
static_assert(offsetof(EntryListOwner, Entries) == 0xc40);
static_assert(offsetof(EntryListOwner, Count_c48) == 0xc48);

}  // namespace

namespace leaf {

// Value of entry `index` (16-byte records), or null when index is negative or
// not below the count.
void* Entry_Value_At_Or_Null(void* self, std::int32_t index) {
    auto* owner = static_cast<EntryListOwner*>(self);
    if (index < 0 || index >= owner->Count_c48) {
        return nullptr;
    }
    return owner->Entries[index].Value_08;
}
REIMPL_REPLACE(0x140373670, leaf::Entry_Value_At_Or_Null);

}  // namespace leaf

namespace {

// ---- 0x1403751a0 ----------------------------------------------------------
struct PointerListOwner {
    std::uint8_t Pad0[0xef0];
    void** Begin;   // +0xef0
    void** End;     // +0xef8
};
static_assert(offsetof(PointerListOwner, Begin) == 0xef0);
static_assert(offsetof(PointerListOwner, End) == 0xef8);

// True when some element of the pointer list equals key. The count is the
// byte span shifted by 3, truncated to 32 bits as in the original.
bool List_Contains_Pointer(void* self, void* key) {
    auto* owner = static_cast<PointerListOwner*>(self);
    const auto span = reinterpret_cast<std::intptr_t>(owner->End) - reinterpret_cast<std::intptr_t>(owner->Begin);
    const auto count = static_cast<std::int32_t>(span >> 3);
    for (std::int32_t i = 0; i < count; ++i) {
        if (owner->Begin[i] == key) {
            return true;
        }
    }
    return false;
}
REIMPL_REPLACE(0x1403751a0, List_Contains_Pointer);

// ---- 0x140375220 ----------------------------------------------------------
struct FlagTarget {
    std::uint8_t Pad0[0x2c8];
    std::uint8_t Flag_2c8;
};
static_assert(offsetof(FlagTarget, Flag_2c8) == 0x2c8);

struct FlagLink {
    std::uint8_t Pad0[0xb8];
    FlagTarget* Target_b8;
};
static_assert(offsetof(FlagLink, Target_b8) == 0xb8);

struct FlagOwner {
    std::uint8_t Pad0[0xb9];
    std::uint8_t Byte_b9;
};
static_assert(offsetof(FlagOwner, Byte_b9) == 0xb9);

// Returns the 64-bit value the original leaves in rax. When `other` has a
// target whose byte at 0x2c8 is 1, the original clears only the low byte of
// the target pointer (xor al, al), so the caller's bool test sees 0 while the
// upper bits keep the pointer. Otherwise it returns the zero-extended byte at
// +0xb9 of self.
std::uint64_t Flag_B9_Or_Linked_2C8(void* self, void* other) {
    if (other != nullptr) {
        FlagTarget* target = static_cast<FlagLink*>(other)->Target_b8;
        if (target != nullptr && target->Flag_2c8 == 1) {
            return reinterpret_cast<std::uintptr_t>(target) & ~std::uintptr_t{0xff};
        }
    }
    return static_cast<FlagOwner*>(self)->Byte_b9;
}
REIMPL_REPLACE(0x140375220, Flag_B9_Or_Linked_2C8);

// ---- 0x140380b10 ----------------------------------------------------------
struct RatioOwner110 {
    std::uint8_t Pad0[0x110];
    std::int32_t Field_110;
};
static_assert(offsetof(RatioOwner110, Field_110) == 0x110);

// Ratio from Ratio_Of_Global_Minus(field 0x110), zeroed when below 0.1f, is at
// most the float global at 0x140b27024. False when the field is negative.
// Comparisons are ordered as in the original (NaN gives false).
bool Ratio_110_At_Most_Limit(void* self) {
    auto* owner = static_cast<RatioOwner110*>(self);
    if (owner->Field_110 < 0) {
        return false;
    }
    float ratio = Ratio_Of_Global_Minus(owner->Field_110);
    if (ratio < 0.1f) {   // 0x1408007b4 = 0.1f
        ratio = 0.0f;
    }
    return ratio <= (*engine::config::Game_Constants_Field<float,0x11824>());
}
REIMPL_REPLACE(0x140380b10, Ratio_110_At_Most_Limit);

// ---- 0x140380bb0 ----------------------------------------------------------
struct RatioOwner104 {
    std::uint8_t Pad0[0x104];
    std::int32_t Field_104;
};
static_assert(offsetof(RatioOwner104, Field_104) == 0x104);

// True when the ratio from field 0x104 is below the float global at
// 0x140b2701c. False when the field is negative.
bool Ratio_104_Below_Limit(void* self) {
    auto* owner = static_cast<RatioOwner104*>(self);
    if (owner->Field_104 < 0) {
        return false;
    }
    return Ratio_Of_Global_Minus(owner->Field_104) < (*engine::config::Game_Constants_Field<float,0x1181c>());
}
REIMPL_REPLACE(0x140380bb0, Ratio_104_Below_Limit);

// ---- 0x14039a370 (leaf) ---------------------------------------------------
struct ByteD1Object {
    std::uint8_t Pad0[0xd1];
    std::uint8_t Byte_d1;
};
static_assert(offsetof(ByteD1Object, Byte_d1) == 0xd1);

struct ByteD1Owner {
    std::uint8_t Pad0[0x298];
    ByteD1Object* Child;   // +0x298
};
static_assert(offsetof(ByteD1Owner, Child) == 0x298);

}  // namespace

namespace leaf {

// Byte at +0xd1 of the object at +0x298, zero-extended; 0 when that pointer
// is null.
std::uint32_t Byte_D1_Of_Ptr_298_Or_Zero(void* self) {
    auto* owner = static_cast<ByteD1Owner*>(self);
    if (owner->Child == nullptr) {
        return 0;
    }
    return owner->Child->Byte_d1;
}
REIMPL_REPLACE(0x14039a370, leaf::Byte_D1_Of_Ptr_298_Or_Zero);

}  // namespace leaf

namespace {

// ---- 0x14039b140 ----------------------------------------------------------
struct Inner100 {
    std::uint8_t Pad0[0x2a4];
    std::uint8_t Flag_2a4;
    std::uint8_t Pad1[0x2bc - 0x2a5];
    std::uint32_t Field_2bc;
};
static_assert(offsetof(Inner100, Flag_2a4) == 0x2a4);
static_assert(offsetof(Inner100, Field_2bc) == 0x2bc);

struct Inner220 {
    std::uint8_t Pad0[0x20];
    std::uint32_t Field_20;
};
static_assert(offsetof(Inner220, Field_20) == 0x20);

struct TimeoutOwner {
    std::uint8_t Pad0[0x100];
    Inner100* Ptr_100;
    std::uint8_t Pad1[0x220 - 0x108];
    Inner220* Ptr_220;
};
static_assert(offsetof(TimeoutOwner, Ptr_100) == 0x100);
static_assert(offsetof(TimeoutOwner, Ptr_220) == 0x220);

// Value is Field_20 of the object at +0x220 when set, else Field_2bc of the
// object at +0x100 (false when that is null or its flag at 0x2a4 is zero).
// True when (int)(float(DAT_140b0a340) * scale + value) is below DAT_140b0a320.
bool Timeout_Check_Field_2BC(void* self) {
    auto* owner = static_cast<TimeoutOwner*>(self);
    std::uint32_t value;
    if (owner->Ptr_220 != nullptr) {
        value = owner->Ptr_220->Field_20;
    } else {
        Inner100* inner = owner->Ptr_100;
        if (inner == nullptr || inner->Flag_2a4 == 0) {
            return false;
        }
        value = inner->Field_2bc;
    }
    const float scaled = static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>()) * (*engine::config::Game_Constants_Field<float,0x12094>());
    const auto truncated = static_cast<std::int32_t>(scaled);   // cvttss2si
    const auto sum = static_cast<std::int32_t>(static_cast<std::uint32_t>(truncated) + value);
    return sum < *engine::simulation::Synchronizer_Field<std::int32_t,0>();
}
REIMPL_REPLACE(0x14039b140, Timeout_Check_Field_2BC);

// ---- 0x1403a9880 (leaf) ---------------------------------------------------
struct RefreshOwner {
    std::uint8_t Pad0[0x333];
    std::uint8_t Flag_333;
};
static_assert(offsetof(RefreshOwner, Flag_333) == 0x333);

}  // namespace

namespace leaf {

// When the flag at +0x333 is not 0xff: calls virtual slot 2 (offset 0x10) of
// self with id 1; if that gives a child, calls its slot 0x188/8 (returns a
// 32-bit id) and then its slot 0x138/8 with that id. Then, when the global
// manager at 0x140b15418 gives a non-null result from its slot 0x228/8, calls
// 0x140426d50 (manager result, self) and tail-calls 0x14039bcb0 (self).
// Virtual slots are called through the vtable with the signatures read from
// the register use; the classes are not identified.
void Refresh_Object_Then_Forward(void* self) {
    auto* owner = static_cast<RefreshOwner*>(self);
    if (owner->Flag_333 == 0xff) {
        return;
    }

    using SlotFn = void* (*)(void*, std::int32_t);
    using IdFn = std::uint32_t (*)(void*);
    using SetIdFn = void (*)(void*, std::uint32_t);
    using ManagerFn = void* (*)(void*);

    void** self_vtable = *static_cast<void***>(self);
    void* child = reinterpret_cast<SlotFn>(self_vtable[2])(self, 1);
    if (child != nullptr) {
        void** child_vtable = *static_cast<void***>(child);
        const std::uint32_t id = reinterpret_cast<IdFn>(child_vtable[0x188 / 8])(child);
        reinterpret_cast<SetIdFn>(child_vtable[0x138 / 8])(child, id);
    }

    void* manager = *engine::modes::Manager_Field<void*,0x38>();
    if (manager != nullptr) {
        void** manager_vtable = *static_cast<void***>(manager);
        void* target = reinterpret_cast<ManagerFn>(manager_vtable[0x228 / 8])(manager);
        if (target != nullptr) {
            leaf::Remove_Object_From_Coordinators_NM(target, self);
            leaf::Ensure_Movement_Coordinator_UQ(self);
        }
    }
}
REIMPL_REPLACE(0x1403a9880, leaf::Refresh_Object_Then_Forward);

// ---- 0x140396380 (leaf) ---------------------------------------------------
// Calls virtual slot 2 (offset 0x10) of self with id 0x16. A non-null result
// goes to 0x140404be0; a non-null return from that is returned. Otherwise
// tail-calls 0x1403973b0 with self, returning its result.


}  // namespace leaf

// Untyped entry point for other groups (leaf_api.hpp).
void* leaf::First_Element_With_Flag_108(void* self) {
    return ::First_Element_With_Flag_108(self);
}

namespace leaf {

// Entry point for other groups (0x1402d2790 is registered above).
void Clear_Stream_Entry_List(void* self) {
    ::Clear_Stream_Entry_List(self);
}

}  // namespace leaf

namespace leaf {
bool List_Contains_Pointer(void* self, void* key) { return ::List_Contains_Pointer(self, key); }
}

namespace leaf {
std::int32_t Field_Pair_By_Index(void* self, std::int32_t index) { return ::Field_Pair_By_Index(self, index); }
}

namespace leaf {
void* Tail_To_1403973b0_If_Nonnull(void* unused, void* object) { return ::Tail_To_1403973b0_If_Nonnull(unused, object); }
}

namespace leaf {
std::int32_t Forward_To_1402d5440(void* first, void* second, void* third, void* fourth, float fifth,
                                  std::uint8_t sixth) {  // 0x1402d5240
    return ::Forward_To_1402d5440(first, second, third, fourth, fifth, sixth);
}
}  // namespace leaf
namespace leaf { std::uint64_t Flag_B9_Or_Linked_2C8_Entry(void* self, void* other) { return Flag_B9_Or_Linked_2C8(self, other); } }  // 0x140375220


namespace leaf { const char* Text_CStr_Or_Null_Entry(void* self) { return Text_CStr_Or_Null(self); } }  // 0x14034c630
namespace leaf { void Rotate_Vec2_By_Angle_KS_Entry(float* value, float angle) { Rotate_Vec2_By_Angle(value, angle); } }  // 0x1402bab90

namespace leaf {
bool Ratio_104_Below_Limit_Entry(void* self) {
    return ::Ratio_104_Below_Limit(self);
}
}

namespace leaf {
bool Timeout_Check_Field_2BC_Entry(void* self) {
    return ::Timeout_Check_Field_2BC(self);
}
}

namespace leaf {
bool Ratio_110_At_Most_Limit_Entry(void* self) {
    return ::Ratio_110_At_Most_Limit(self);
}
}
