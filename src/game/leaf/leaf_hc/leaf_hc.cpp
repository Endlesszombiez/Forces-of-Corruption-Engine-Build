#include "game/lua/script/formation_status.hpp"
#include "game/factions/database_runtime.hpp"
// Leaf group hc: retry of routines skipped by earlier groups. Original names
// are unknown unless noted; the names describe what each routine does.

#include "core/hook.hpp"

#include <cstddef>
#include <cstdint>
#include <string>

#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bz/leaf_api_bz.hpp"
#include "game/leaf/leaf_js/leaf_api_js.hpp"
#include "game/leaf/leaf_kf/leaf_api_kf.hpp"
#include "game/leaf/leaf_ui/leaf_api_ui.hpp"

namespace leaf_hc {
namespace {

// Pointer vector with its begin at +0x10 and its end at +0x18.
struct PointerVectorAt10 {
    std::uint8_t Unknown00[0x10];
    void** Begin_10;
    void** End_18;
};
static_assert(offsetof(PointerVectorAt10, Begin_10) == 0x10);
static_assert(offsetof(PointerVectorAt10, End_18) == 0x18);

std::int64_t Pointer_Count_At10(const PointerVectorAt10* vector) {
    return (reinterpret_cast<std::intptr_t>(vector->End_18) -
            reinterpret_cast<std::intptr_t>(vector->Begin_10)) >> 3;
}

// 24-byte record: three qwords.
struct TripleHC {
    std::uint64_t Q0;
    std::uint64_t Q1;
    std::uint64_t Q2;
};
static_assert(sizeof(TripleHC) == 0x18);

// Object at +0x28 holds a pointer whose +0x298 field is a sub-object.
struct NamedLookupOwner28 {
    std::uint8_t Unknown00[0x298];
    void* Target_298;
};
static_assert(offsetof(NamedLookupOwner28, Target_298) == 0x298);

struct NamedLookupHolder {
    std::uint8_t Unknown00[0x28];
    NamedLookupOwner28* Owner_28;
};
static_assert(offsetof(NamedLookupHolder, Owner_28) == 0x28);

// Three floats read through Select_Field_By_Current: X at +0, Y at +4, Z at +8.
struct FloatTripleHC {
    float X_00;
    float Y_04;
    float Z_08;
};
static_assert(offsetof(FloatTripleHC, Z_08) == 0x8);

// BlockingStatus-derived object (FormationBlockStatus): primary vtable at +0,
// secondary vtable at +0x30, five zeroed qwords at +0x38..+0x58.
struct FormationBlockStatusHC {
    std::uint8_t Unknown00[0x30];
    void* Vtable_30;
    std::uint64_t Zero_38;
    std::uint64_t Zero_40;
    std::uint64_t Zero_48;
    std::uint64_t Zero_50;
    std::uint64_t Zero_58;
};
static_assert(offsetof(FormationBlockStatusHC, Vtable_30) == 0x30);
static_assert(offsetof(FormationBlockStatusHC, Zero_58) == 0x58);

}  // namespace

// 0x1404f7770. Original name unknown. Calls 0x140420f70(element, arg) for each
// pointer of the vector at +0x10..+0x18, in order. The count is re-read after
// every call and the element pointer is re-read from the vector each time.
// Same walk as leaf_en::Call_Each_Pointer_Element (0x140426ce0), which calls
// 0x1404f7b40 instead. Nothing happens when the vector is empty.
void Call_Each_Pointer_Element_140420f70(void* self, void* arg) {
    auto* vector = static_cast<PointerVectorAt10*>(self);
    if (Pointer_Count_At10(vector) == 0) return;
    std::uint32_t i = 0;
    do {
        void* element = vector->Begin_10[i];
        leaf::Append_Path_Record_UI(element, arg);
        ++i;
    } while (static_cast<std::uint64_t>(i) < static_cast<std::uint64_t>(Pointer_Count_At10(vector)));
}

// 0x1405177c0. Original name unknown. Three-way compare of the u32 values at
// the two pointers: 1 when left > right, -1 when left < right, 0 when equal.
// Same instructions as leaf_ge::Compare_Uint32_Pointers (0x1401fd240).
std::int32_t Compare_Uint32_Pointers_Three_Way(const void* left, const void* right) noexcept {
    const std::uint32_t a = *static_cast<const std::uint32_t*>(left);
    const std::uint32_t b = *static_cast<const std::uint32_t*>(right);
    return a > b ? 1 : (a < b ? -1 : 0);
}

// 0x1405100a0. Original name unknown. Moves the 24-byte elements in [first, last)
// to dest: each element's three qwords are read, the source qwords are cleared,
// and the qwords are written to the destination. Then it tail-jumps to the range
// routine 0x14050c680 with the end of the destination twice and the owner. Same
// code as Move_Triples_Zeroing_Source (0x1403c17d0), which tail-jumps to
// 0x1403bcb40 instead. The callee is a void range routine (its rax is not
// meaningful on its paths, like the sibling's).
void Move_Triples_Zeroing_Source_14050c680(void* /*owner*/, TripleHC* first, TripleHC* last, TripleHC* dest) {
    TripleHC* out = dest;
    for (TripleHC* source = first; source != last; ++source) {
        const std::uint64_t q0 = source->Q0;
        const std::uint64_t q1 = source->Q1;
        const std::uint64_t q2 = source->Q2;
        source->Q0 = 0;
        source->Q1 = 0;
        source->Q2 = 0;
        out->Q0 = q0;
        out->Q1 = q1;
        out->Q2 = q2;
        ++out;
    }
    leaf::Destroy_Span18_Range_Entry(out, out);  // r8 (owner) is unused by 0x14050c680
}

// 0x140511ec0. FormationBlockStatus constructor (RTTI class name
// .?AVFormationBlockStatus@@ at both vtables). Runs the BlockingStatus base
// constructor 0x1407d8d80 first (it does not read rdx), then sets vtables 0x14087bc88 (+0) and
// 0x14087bd38 (+0x30) and clears +0x38 through +0x58. Returns self. Same code as
// Construct_LandUnitsBlockStatus (0x14072bf90) with different vtables.
void* Construct_FormationBlockStatus(void* self, std::uintptr_t /*rdx: unused, the base constructor clears it*/) {
    return engine::lua::Construct_Formation_Status(self);

}

// 0x140501300. Original name unknown. Zeroes *zero_out, then looks up the first
// element with a flag in the global 0x140a172d0 (First_Element_With_Flag_108),
// stores the id that Find_Named_Id_Case_Insensitive_BZ (0x140371070) returns for
// the owner's sub-object at +0x28 -> +0x298 into *id_out, and writes the three
// floats of that element (fields +0, +8 and +4, via three separate
// Select_Field_By_Current(element, 0) calls, in that order) to xyz_out[0],
// xyz_out[2] and xyz_out[1]. The result is returned through the pointers. The
// original leaves rax at the last Select call's result; the only caller checked
// (0x1404eb020) does not read rax after the call.
void Read_Named_Element_Position(void* self, std::uint32_t* zero_out, std::uint32_t* id_out, float* xyz_out) {
    *zero_out = 0;
    void* element = leaf::First_Element_With_Flag_108((&engine::factions::Primary()));
    auto* holder = static_cast<NamedLookupHolder*>(self);
    *id_out = leaf::Find_Named_Id_Case_Insensitive_BZ(
        holder->Owner_28->Target_298, static_cast<const std::string*>(element));
    const float x = static_cast<const FloatTripleHC*>(leaf::Select_Field_By_Current(element, 0))->X_00;
    const float z = static_cast<const FloatTripleHC*>(leaf::Select_Field_By_Current(element, 0))->Z_08;
    const float y = static_cast<const FloatTripleHC*>(leaf::Select_Field_By_Current(element, 0))->Y_04;
    xyz_out[0] = x;
    xyz_out[2] = z;
    xyz_out[1] = y;
}

}  // namespace leaf_hc

REIMPL_REPLACE(0x1404f7770, leaf_hc::Call_Each_Pointer_Element_140420f70);
REIMPL_REPLACE(0x1405177c0, leaf_hc::Compare_Uint32_Pointers_Three_Way);
REIMPL_REPLACE(0x1405100a0, leaf_hc::Move_Triples_Zeroing_Source_14050c680);
REIMPL_REPLACE(0x140511ec0, leaf_hc::Construct_FormationBlockStatus);
REIMPL_REPLACE(0x140501300, leaf_hc::Read_Named_Element_Position);
