#include "game/leaf/leaf_ea/leaf_api_ea.hpp"
// Leaf group ea: small object routines. Original names are unknown for all of
// them; the names describe what each routine does.

#include "core/hook.hpp"

#include <cstddef>
#include <cstdint>

#include "game/io/dynamic_vector.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/leaf/leaf_js/leaf_api_js.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"

namespace leaf_ea {
namespace {

// Object whose byte at +0x62 is consulted by 0x14052bdf0.
struct FlagObject62 {
    std::uint8_t Unknown00[0x62];
    std::uint8_t Flag62;
};
static_assert(offsetof(FlagObject62, Flag62) == 0x62);

// Object found by name through 0x14052ef90; its byte at +0x4f is set.
struct FlagObject4F {
    std::uint8_t Unknown00[0x4f];
    std::uint8_t Flag4F;
};
static_assert(offsetof(FlagObject4F, Flag4F) == 0x4f);

// Owner of a DynamicVectorClass of pointers at +0x8 (VTable at +8, data at
// +0x10, ActiveCount at +0x18, VectorMax:31 at +0x1c).
struct OwnedPointerVector {
    std::uint8_t Unknown00[0x8];
    DynamicVectorClass<void*> Items;
};
static_assert(offsetof(OwnedPointerVector, Items) == 0x8);
static_assert(sizeof(OwnedPointerVector) == 0x20);

// Destination whose dword at +0x48 receives the id of a source.
struct IdOwner48 {
    std::uint8_t Unknown00[0x48];
    std::int32_t Id48;
};
static_assert(offsetof(IdOwner48, Id48) == 0x48);

// Source object carrying a dword id at +0x50.
struct IdSource50 {
    std::uint8_t Unknown00[0x50];
    std::int32_t Id50;
};
static_assert(offsetof(IdSource50, Id50) == 0x50);

// Count holder: pointer at +0x28 to a parent whose pointer at +0x1a8 is a
// child with a dword count at +0x8.
struct CountChild {
    std::uint8_t Unknown00[0x8];
    std::int32_t Count08;
};
static_assert(offsetof(CountChild, Count08) == 0x8);

struct CountParent {
    std::uint8_t Unknown00[0x1a8];
    CountChild* Child1a8;
};
static_assert(offsetof(CountParent, Child1a8) == 0x1a8);

struct CountHolder {
    std::uint8_t Unknown00[0x28];
    CountParent* Parent28;
};
static_assert(offsetof(CountHolder, Parent28) == 0x28);

// Owner whose vector of dwords starts at +0x50 (begin) and +0x58 (end), with
// a key at +0x28 and a flag byte at +0x68.
struct IdVectorOwner {
    std::uint8_t Unknown00[0x28];
    std::uintptr_t Key28;
    std::uint8_t Unknown30[0x20];
    std::uint8_t IdVector50[0x10];
    std::uint8_t Unknown60[0x8];
    std::uint8_t Flag68;
};
static_assert(offsetof(IdVectorOwner, Key28) == 0x28);
static_assert(offsetof(IdVectorOwner, IdVector50) == 0x50);
static_assert(offsetof(IdVectorOwner, Flag68) == 0x68);

}  // namespace

// 0x14052bdf0. Original name unknown. Returns true when 0x1402814d0(self)
// returns exactly 1 and the byte at +0x62 is zero. Otherwise false.
bool Is_Enabled_Without_Flag62(void* self) {
    // 0x1402814d0 is tiny::Qword_Field_Nonzero<0x360> (cmp qword [rcx+0x360], 0;
    // setne al), so its boolean result is exactly the original's al == 1 test.
    if (!tiny::Qword_Field_Nonzero<0x360>(self)) {
        return false;
    }
    const auto* object = static_cast<const FlagObject62*>(self);
    return object->Flag62 == 0;
}

// 0x14052ef70. Original name unknown. Looks up the object named by text through
// 0x14052ef90 (which copies the string into a local buffer first). When found,
// stores the low byte of value at its +0x4f.
void Set_Flag4F_By_Name(void* self, const char* text, std::uint8_t value) {
    auto* found = reinterpret_cast<FlagObject4F*>(leaf::Find_Upper_Name_Entry(self, text));
    if (found != nullptr) {
        found->Flag4F = value;
    }
}

// 0x140531000. Original name unknown. Appends a pointer to the dynamic vector
// at self+8. When the count has reached the maximum (signed 31-bit), grows it
// by max(maximum / 10, 10) through 0x140047aa0 (activate = 0, preserve = 1).
void Add_Pointer_To_Owned_Vector(void* self, void* value) {
    auto* owner = static_cast<OwnedPointerVector*>(self);
    DynamicVectorClass<void*>& items = owner->Items;
    if (items.ActiveCount >= static_cast<std::int32_t>(items.VectorMax)) {
        const std::int32_t maximum = static_cast<std::int32_t>(items.VectorMax);
        // 0x66666667 multiply and shift: maximum / 10 (truncated toward zero).
        std::int32_t extra = maximum / 10;
        if (extra < 10) {
            extra = 10;
        }
        const auto new_capacity = static_cast<std::uint32_t>(maximum + extra);
        leaf::Resize_Pointer_Vector_BV(static_cast<void*>(&items), new_capacity, 0, 1);
    }
    items.Vector[items.ActiveCount] = value;
    items.ActiveCount += 1;
}

// 0x140532980. Original name unknown. When the source is non-null, copies its
// dword id at +0x50 into self+0x48. Null source is a no-op.
void Copy_Id48_From_Source(void* self, const void* source) {
    if (source == nullptr) {
        return;
    }
    static_cast<IdOwner48*>(self)->Id48 = static_cast<const IdSource50*>(source)->Id50;
}

// 0x14053d830. Original name unknown. True when self+0x28 -> +0x1a8 names a
// child whose dword at +0x8 is non-zero. A null child gives false.
bool Is_Child_Count_Nonzero(const void* self) {
    const auto* holder = static_cast<const CountHolder*>(self);
    const CountChild* child = holder->Parent28->Child1a8;
    if (child == nullptr) {
        return false;
    }
    return child->Count08 != 0;
}

// 0x140537190. Original name unknown. When key is non-null and equals the
// pointer at +0x28, truncates the dword vector at +0x50 to zero entries
// through 0x1401584e0 and sets the flag at +0x68 to 1.
void Clear_Id_Vector_If_Key_Matches(void* self, std::uintptr_t key) {
    if (key == 0) {
        return;
    }
    auto* owner = static_cast<IdVectorOwner*>(self);
    if (key != owner->Key28) {
        return;
    }
    leaf::Resize_Zero_Dwords_UA(static_cast<void*>(owner->IdVector50), std::uint64_t{0});
    owner->Flag68 = 1;
}

}  // namespace leaf_ea

REIMPL_REPLACE(0x14052bdf0, leaf_ea::Is_Enabled_Without_Flag62);
REIMPL_REPLACE(0x14052ef70, leaf_ea::Set_Flag4F_By_Name);
REIMPL_REPLACE(0x140531000, leaf_ea::Add_Pointer_To_Owned_Vector);
REIMPL_REPLACE(0x140532980, leaf_ea::Copy_Id48_From_Source);
REIMPL_REPLACE(0x14053d830, leaf_ea::Is_Child_Count_Nonzero);
REIMPL_REPLACE(0x140537190, leaf_ea::Clear_Id_Vector_If_Key_Matches);
