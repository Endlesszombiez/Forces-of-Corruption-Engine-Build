#include "game/signals/dispatcher_resources.hpp"
#include "game/anim/clip_storage.hpp"
// Leaf group ja: small routines that were skipped earlier and whose callees are
// now recovered. Original names are unknown; the names here describe the
// behaviour. REPORT.txt lists the addresses that stay unregistered.

#include "core/hook.hpp"
#include "game/anim/animation_bits.hpp"
#include "game/anim/skeleton_orientation.hpp"
#include "game/foundation/dynamic_vector_destructors.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_ja/leaf_api_ja.hpp"
#include "game/statics/static_templates.hpp"

#include <cstddef>
#include <cstdint>

namespace {

// ---- 0x14019c880: copy-constructs a range of 0x30-byte element pairs ----------
// Each element holds two game vectors of 12-byte triples, one at +0 and one at
// +0x18. Every vector is copied through 0x14019c910 (dest first, then source).
// Returns the end of the destination range (dest itself when the range is empty).
struct Vector_Pair_Element_JA {
    std::uint8_t First_00[0x18];
    std::uint8_t Second_18[0x18];
};
static_assert(sizeof(Vector_Pair_Element_JA) == 0x30);
static_assert(offsetof(Vector_Pair_Element_JA, Second_18) == 0x18);

void* Copy_Construct_Vector_Pair_Range_JA(void* first_pointer, void* last_pointer, void* dest_pointer) {
    const auto* first = static_cast<const Vector_Pair_Element_JA*>(first_pointer);
    const auto* last = static_cast<const Vector_Pair_Element_JA*>(last_pointer);
    auto* dest = static_cast<Vector_Pair_Element_JA*>(dest_pointer);
    for (const Vector_Pair_Element_JA* source = first; source != last; ++source, ++dest) {
        leaf::Copy_Construct_Dword_Triple_Vector_Entry(dest->First_00, source->First_00);
        leaf::Copy_Construct_Dword_Triple_Vector_Entry(dest->Second_18, source->Second_18);
    }
    return dest;
}

// ---- 0x1401bfad0: constructs 18 records of 0x58 bytes ----------------------
// Each record starts with a game wstring that is set to empty (only the first
// qword of its buffer, the size and the capacity 7 are written; the rest of the
// buffer is left as it was). Then: qword 0 at +0x20, dword 0 at +0x28, two
// Float4s set to 1.0 at +0x2c and +0x3c, word 0 at +0x4c and the qword 1.0f at
// +0x50 (its high dword is zero). Returns the object.
struct Record58_JA {
    std::uint64_t Name_Head_00;
    std::uint8_t Name_Rest_08[0x8];
    std::uint64_t Name_Size_10;
    std::uint64_t Name_Capacity_18;
    std::uint64_t Qword_20;
    std::uint32_t Dword_28;
    float Vector4_2c[4];
    float Vector4_3c[4];
    std::uint16_t Word_4c;
    std::uint8_t pad_4e[0x2];
    float Scale_50;
    std::uint32_t Dword_54;
};
static_assert(sizeof(Record58_JA) == 0x58);
static_assert(offsetof(Record58_JA, Name_Capacity_18) == 0x18);
static_assert(offsetof(Record58_JA, Qword_20) == 0x20);
static_assert(offsetof(Record58_JA, Dword_28) == 0x28);
static_assert(offsetof(Record58_JA, Vector4_2c) == 0x2c);
static_assert(offsetof(Record58_JA, Vector4_3c) == 0x3c);
static_assert(offsetof(Record58_JA, Word_4c) == 0x4c);
static_assert(offsetof(Record58_JA, Scale_50) == 0x50);
static_assert(offsetof(Record58_JA, Dword_54) == 0x54);

void* Construct_Record58_Array_JA(void* self) {
    auto* base = static_cast<std::uint8_t*>(self);
    for (int index = 0; index < 0x12; ++index) {
        auto* record = reinterpret_cast<Record58_JA*>(base + 0x58 * index);
        record->Name_Head_00 = 0;
        record->Name_Size_10 = 0;
        record->Name_Capacity_18 = 7;
        record->Qword_20 = 0;
        record->Dword_28 = 0;
        Float4_Set_One(record->Vector4_2c);
        Float4_Set_One(record->Vector4_3c);
        record->Word_4c = 0;
        record->Scale_50 = 1.0f;
        record->Dword_54 = 0;
    }
    return self;
}

// ---- 0x140226370: destroys thirteen game wstrings, then the object's own -----
// The members sit at +0x20 .. +0x1a8 (not a regular stride: 0x188 and 0x1a8
// follow 0x160 and 0x188). Destruction runs from the highest offset down, and
// the object's own wstring at +0 is tidied last through the tail call.
void Destroy_Thirteen_WString_Members_JA(void* self) {
    static constexpr std::uintptr_t kMemberOffsets[] = {
        0x1a8, 0x188, 0x160, 0x140, 0x120, 0x100, 0xe0, 0xc0, 0xa0, 0x80, 0x60, 0x40, 0x20,
    };
    auto* base = static_cast<std::uint8_t*>(self);
    for (std::uintptr_t offset : kMemberOffsets) leaf::Tidy_WString_Member_Entry(base + offset);
    leaf::Tidy_WString_Member_Entry(base);
}

// ---- 0x1401a0ec0: clears two animation-bit blocks and tidies a game string ---
// Order as the original: AnimationBits at +0x78, then +0x68, then the game
// string at +0 (its heap buffer freed only through the game allocator).
void Clear_Two_Animation_Bits_And_String_JA(void* self) {
    auto* base = static_cast<std::uint8_t*>(self);
    clear_animation_auxiliary_storage(reinterpret_cast<AnimationBits*>(base + 0x78));
    clear_animation_auxiliary_storage(reinterpret_cast<AnimationBits*>(base + 0x68));
    statics::Tidy_Game_String(reinterpret_cast<statics::GameString*>(base));
}

// ---- 0x1402218c0: complete destructor of SignalDispatcherClass (vtable 0x140853430)
// Installs the vtable, tidies the element vector at +0x60 (0x40-byte elements),
// frees the 8-byte-element vector at +0x48 (begin, end, capacity; the size is
// the whole bytes rounded down to 8) and clears its three pointers, then tears
// down the hash map at +8 (tail call in the original).
void Destroy_Signal_Dispatcher_Storage_JA(void* self) {
    engine::signals::Destroy_Dispatcher(self);
}

// ---- 0x14020bab0: builds a 3x4 orientation basis from an input record ----------
// Input: direction p (floats at +0xc, +0x10, +0x14) and offset (+0x18, +0x1c,
// +0x20). The basis starts as identity with the offset in the three translation
// slots (3, 7, 11). The second axis is q = (1,0,0) when p.z + (p.y*0 + p.x*0)
// is greater than 0.95, else (0,0,1); the basis is then oriented by orient_resource_basis.
struct Basis_Input_JA {
    std::uint8_t pad_00[0xc];
    float Direction_0c[3];
    float Offset_18[3];
};
static_assert(offsetof(Basis_Input_JA, Direction_0c) == 0xc);
static_assert(offsetof(Basis_Input_JA, Offset_18) == 0x18);

void Init_Orient_Basis_From_Input_JA(const Basis_Input_JA* input, float* basis) {
    basis[0] = 1.0f;
    basis[1] = 0.0f;
    basis[2] = 0.0f;
    basis[3] = input->Offset_18[0];
    basis[4] = 0.0f;
    basis[5] = 1.0f;
    basis[6] = 0.0f;
    basis[7] = input->Offset_18[1];
    basis[8] = 0.0f;
    basis[9] = 0.0f;
    basis[10] = 1.0f;
    basis[11] = input->Offset_18[2];

    const float zero = 0.0f;
    const float xy_term = input->Direction_0c[1] * zero + input->Direction_0c[0] * zero;
    const float test = xy_term + input->Direction_0c[2];
    float second_axis[3] = {0.0f, 0.0f, 1.0f};
    if (test > 0.95f) {
        second_axis[0] = 1.0f;
        second_axis[1] = 0.0f;
        second_axis[2] = 0.0f;
    }
    orient_resource_basis(basis, input->Direction_0c, second_axis);
}

}  // namespace

namespace leaf {

// ---- 0x14019ecb0: tidies animation bits, three dynamic vectors and a string --
// Order as the original: AnimationBits at +0x80 and +0x70, then the dynamic
// vectors at +0x58 (trivial elements, vtable 0x14081bdf0), +0x40 and +0x28
// (vtable 0x14081bde0, Vector3 elements), then the game string at +0.
void Destroy_Anim_Bits_Vectors_And_String_JA(void* self) {engine::animation::Destroy_Raw_Record(self);}


}  // namespace leaf

// Registration: the address of each recovered routine.
REIMPL_REPLACE(0x14019c880, Copy_Construct_Vector_Pair_Range_JA);
REIMPL_REPLACE(0x1401bfad0, Construct_Record58_Array_JA);
REIMPL_REPLACE(0x140226370, Destroy_Thirteen_WString_Members_JA);
REIMPL_REPLACE(0x1401a0ec0, Clear_Two_Animation_Bits_And_String_JA);

REIMPL_REPLACE(0x1402218c0, Destroy_Signal_Dispatcher_Storage_JA);
REIMPL_REPLACE(0x14020bab0, Init_Orient_Basis_From_Input_JA);
namespace leaf { void Destroy_Thirteen_WString_Members_JA_Entry(void* self) { Destroy_Thirteen_WString_Members_JA(self); } }  // 0x140226370
namespace leaf { void* Construct_Record58_Array_LJ_Entry(void* self) { return Construct_Record58_Array_JA(self); } }  // 0x1401bfad0
