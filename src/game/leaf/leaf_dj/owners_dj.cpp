#include "core/hook.hpp"
#include "game/leaf/leaf_ik/leaf_api_ik.hpp"
#include "game/foundation/identity_map.hpp"
#include <cstddef>
#include <cstdint>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_js/leaf_api_js.hpp"
#include "game/leaf/leaf_kt/leaf_api_kt.hpp"
#include "game/leaf/leaf_pn/leaf_api_pn.hpp"

namespace leaf {
// 0x1406b0c70 (leaf_au): points the 0x30-byte pointer vector at its inline
// element and stores `value` there when it is non-zero. Returns `self`.
void* Init_Inline_Holder(void* self, std::uint64_t value);
}  // namespace leaf

namespace leaf_dj {
namespace {

// Pointer vector with one inline element (built by leaf::Init_Inline_Holder).
// Count_28 is a signed byte: the element count. Capacity_29 is only read by
// the grow helper 0x14059ee20, which is not recovered here.
struct PointerVector {
    void** Data_00;
    void* Inline_08;
    std::uint8_t Unknown10[0x18];
    std::int8_t Count_28;
    std::uint8_t Capacity_29;
};
static_assert(offsetof(PointerVector, Data_00) == 0x00);
static_assert(offsetof(PointerVector, Inline_08) == 0x08);
static_assert(offsetof(PointerVector, Count_28) == 0x28);
static_assert(offsetof(PointerVector, Capacity_29) == 0x29);
static_assert(sizeof(PointerVector) == 0x30);

// Owner object whose +0x8 slot holds a PointerVector (original name unknown).
struct HolderOwner {
    std::uint8_t Unknown00[0x8];
    PointerVector* Vector_08;
};
static_assert(offsetof(HolderOwner, Vector_08) == 0x08);

// Observer owner: a 0x110-byte area at +0x40 that the observer-table clear
// helper 0x1403ef3f0 works on, a table at +0x110 cleared by
// foundation::clear_identity_map, an intrusive list head pointer at +0x118
// and a flag byte at +0x164 (original names unknown).
struct ObserverOwner {
    std::uint8_t Unknown00[0x40];
    std::uint8_t Table_40[0xd0];
    std::uint8_t Table_110[0x8];
    struct ObserverNode* Head_118;
    std::uint8_t Unknown120[0x44];
    std::uint8_t Flag_164;
};
static_assert(offsetof(ObserverOwner, Table_40) == 0x40);
static_assert(offsetof(ObserverOwner, Table_110) == 0x110);
static_assert(offsetof(ObserverOwner, Head_118) == 0x118);
static_assert(offsetof(ObserverOwner, Flag_164) == 0x164);

// Node of the list at ObserverOwner::Head_118. The head is a sentinel node.
struct ObserverNode {
    ObserverNode* Next_00;
    ObserverNode* Prev_08;
    void* Value_10;
};
static_assert(offsetof(ObserverNode, Value_10) == 0x10);

// Returns whether `value` is one of the first Count_28 pointers of the
// vector at owner->Vector_08. A null value, null vector, null data pointer
// or non-positive count yields false. Original name unknown.
bool Holder_Vector_Contains(HolderOwner* self, void* value) {
    if (value == nullptr) {
        return false;
    }
    PointerVector* vector = self->Vector_08;
    if (vector == nullptr || vector->Data_00 == nullptr) {
        return false;
    }
    // The original compares the count as a signed byte (jle), so a zero or
    // negative count simply skips the loop.
    for (std::int32_t i = 0; i < vector->Count_28; ++i) {
        if (vector->Data_00[i] == value) {
            return true;
        }
    }
    return false;
}
REIMPL_REPLACE(0x14059efe0, Holder_Vector_Contains);

// Adds `value` to the holder pointer vector at owner->Vector_08. A zero value
// does nothing. With an existing vector the grow/append helper 0x14059ee20
// adds it, otherwise a 0x30-byte vector is allocated and initialized with the
// value as its inline element (a failed allocation stores null). Both paths
// then call 0x14059f260, which recomputes a flag mask from the vectors.
// Original name unknown; declared void because the tail value of 0x14059f260
// is not used by the caller.
// Every path that stores a value ends in 0x14059f260 (a tail jump on the two
// allocation paths, a call followed by ret on the append path), so its rax is
// the result; the zero-value early exit leaves rax unset (0 here).
std::uint64_t Holder_Set_Value(HolderOwner* self, std::uint64_t value) {
    if (value == 0) {
        return 0;
    }
    if (self->Vector_08 != nullptr) {
        leaf::Append_Small_Vector_PN(self->Vector_08, value);
        return leaf::Recompute_Owner_Flags_Plain_Entry(self);
    }
    void* memory = reimpl::call<void*>(0x140769c58, std::size_t{0x30});
    if (memory != nullptr) {
        self->Vector_08 = static_cast<PointerVector*>(leaf::Init_Inline_Holder(memory, value));
    } else {
        self->Vector_08 = nullptr;
    }
    return leaf::Recompute_Owner_Flags_Plain_Entry(self);
}
REIMPL_REPLACE(0x14059f430, Holder_Set_Value);

// Clears the observer tables (both the +0x40 area through 0x1403ef3f0 and the
// +0x110 table through clear_identity_map) and resets the flag at +0x164.
// Original name unknown.
void Observer_Clear_Tables(ObserverOwner* self) {
    foundation::clear_identity_map(reinterpret_cast<foundation::IdentityMap*>(self));
    leaf::Clear_Holder_Pointer_Vector(static_cast<void*>(self->Table_40));
    self->Flag_164 = 0;
}
REIMPL_REPLACE(0x1405a8230, Observer_Clear_Tables);

// For each entry Y of the intrusive list at +0x118, removes this owner from Y
// (0x1405a94e0 with mask -1), then clears the +0x110 table. The loop reloads
// the list head on every step, as the original does. Original name unknown.
void Observer_Unregister_All(ObserverOwner* self) {
    ObserverNode* const head = self->Head_118;
    ObserverNode* node = head->Next_00;
    if (node != head) {
        do {
            leaf::Clear_Hash_Flags_KT(node->Value_10, reinterpret_cast<std::uint64_t>(self), std::uint32_t{0xffffffff});
            node = node->Next_00;
        } while (node != self->Head_118);
    }
    foundation::clear_identity_map(reinterpret_cast<foundation::IdentityMap*>(self->Table_110));
}
REIMPL_REPLACE(0x1405a8ef0, Observer_Unregister_All);

}  // namespace
}  // namespace leaf_dj
namespace leaf { bool Holder_Vector_Contains(void* self, void* value) { return leaf_dj::Holder_Vector_Contains(static_cast<leaf_dj::HolderOwner*>(self), value); } }  // 0x14059efe0
namespace leaf { std::uint64_t Holder_Set_Value(void* self, std::uint64_t value) { return leaf_dj::Holder_Set_Value(static_cast<leaf_dj::HolderOwner*>(self), value); } }  // 0x14059f430
