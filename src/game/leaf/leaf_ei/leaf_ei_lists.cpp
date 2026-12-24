#include "game/players/credit_queues.hpp"
#include "game/modes/startup_bridges.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/players/ship_names.hpp"
#include "game/ai/perception_runtime.hpp"
// Leaf group ei: list, vector and owner-registry routines. Original names are
// unknown for all of them; the names describe what each routine does.

#include "game/players/registry_access.hpp"
#include "core/hook.hpp"

#include <cstddef>
#include <cstdint>

#include "game/collision/collision_common.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_nu/leaf_api_nu.hpp"
#include "game/leaf/leaf_vt/leaf_api_vt.hpp"

namespace leaf_ei {
namespace {

// Node of the global intrusive list at 0x140b31918 (sentinel pointer stored in
// that global). Value is a dword at +0x10, key a qword at +0x18.
struct KeyedValueNode {
    KeyedValueNode* Next00;
    std::uint8_t Unknown08[0x8];
    std::int32_t Value10;
    std::uint8_t Unknown14[0x4];
    std::uintptr_t Key18;
};
static_assert(offsetof(KeyedValueNode, Value10) == 0x10);
static_assert(offsetof(KeyedValueNode, Key18) == 0x18);

// Object whose two dwords at +0x48 and +0x4c are cleared (0x1404e67d0).
struct DwordPairObject {
    std::uint8_t Unknown00[0x48];
    std::int32_t Dword48;
    std::int32_t Dword4C;
};
static_assert(offsetof(DwordPairObject, Dword4C) == 0x4c);

struct DwordPairListNode {
    DwordPairListNode* Next00;
    std::uint8_t Unknown08[0x10];
    DwordPairObject* Object18;
};
static_assert(offsetof(DwordPairListNode, Object18) == 0x18);

// Owner with a list sentinel pointer at +0x10 and a flag byte at +0x60.
struct DwordPairListOwner {
    std::uint8_t Unknown00[0x10];
    DwordPairListNode* Sentinel10;
    std::uint8_t Unknown18[0x48];
    std::uint8_t Flag60;
};
static_assert(offsetof(DwordPairListOwner, Sentinel10) == 0x10);
static_assert(offsetof(DwordPairListOwner, Flag60) == 0x60);

// Holder of a pointer array (data at +0x10, count dword at +0x18) found at +0xc8
// of the object passed to 0x1404f3f50.
struct PointerArrayHolder {
    std::uint8_t Unknown00[0x10];
    void** Items10;
    std::int32_t Count18;
};
static_assert(offsetof(PointerArrayHolder, Count18) == 0x18);

struct PointerArrayOwner {
    std::uint8_t Unknown00[0xc8];
    PointerArrayHolder* Holder_C8;
};
static_assert(offsetof(PointerArrayOwner, Holder_C8) == 0xc8);

// Object whose child at +0x28 owns a child at +0x108, which is a
// DynamicVectorClass<void*> at +0x8 (0x1404f4820).
struct OwnedPointerVector {
    std::uint8_t Unknown00[0x8];
    DynamicVectorClass<void*> Items;
};
static_assert(offsetof(OwnedPointerVector, Items) == 0x8);
static_assert(sizeof(OwnedPointerVector) == 0x20);

struct VectorHolder {
    std::uint8_t Unknown00[0x108];
    OwnedPointerVector* Vector108;
};
static_assert(offsetof(VectorHolder, Vector108) == 0x108);

struct VectorOwner {
    std::uint8_t Unknown00[0x28];
    VectorHolder* Holder28;
};
static_assert(offsetof(VectorOwner, Holder28) == 0x28);

}  // namespace

// 0x1404d9e60 and 0x1404d9df0. Original names unknown. Same loop; only the callee
// differs. The first argument (rcx) is not read. For each entry i of the global
// owner registry (0x140a16fd0, count = (end - begin) / 8 from the globals at
// 0x140a16fd0 and 0x140a16fd8), calls the registry lookup
// collision::Find_Owner_By_Index and, when the entry is non-null, calls
// Callee(entry, arg).
template <std::uintptr_t Callee>
void Notify_Registry_Entries(void* /*unused rcx*/, void* arg) {
    const auto begin = *::players::Primary_Field<std::uintptr_t>();
    const auto end = *::players::Primary_Field<std::uintptr_t, 0x8>();
    const auto count = static_cast<std::int32_t>(static_cast<std::int64_t>(end - begin) >> 3);
    for (std::int32_t i = 0; i < count; ++i) {
        void* entry = collision::Find_Owner_By_Index(::players::Primary_Field<void>(), i);
        if (entry != nullptr) {
            if constexpr(Callee==0x140285760)leaf::Initialize_Player_Mode_UP(entry,arg);
            else engine::players::credits::Release_Player(entry,arg);
        }
    }
}

void Notify_Mode_Start(void* registry,void* mode){Notify_Registry_Entries<0x140285760>(registry,mode);}

// 0x1404dd500. Original name unknown. Walks the global intrusive list (its sentinel
// pointer is the global at 0x140b31918) and returns the dword at +0x10 of the first
// node whose qword key at +0x18 equals key. Returns -1 when no node matches.
std::int32_t Find_Value_By_Key_In_Global_List(std::uintptr_t key) {
    KeyedValueNode* sentinel = reinterpret_cast<KeyedValueNode*>(engine::ai::Global_Perception_Evaluators().Head);
    for (KeyedValueNode* node = sentinel->Next00; node != sentinel; node = node->Next00) {
        if (node->Key18 == key) {
            return node->Value10;
        }
    }
    return -1;
}

// 0x1404e67d0. Original name unknown. Clears the flag byte at +0x60, then for each
// node of the list at +0x10 zeroes the dwords at +0x48 and +0x4c of the object at
// the node's +0x18. The loop starts from the first node (the sentinel is not
// visited).
void Clear_Dword_Pairs_For_Each_Entry(void* self) {
    auto* owner = static_cast<DwordPairListOwner*>(self);
    DwordPairListNode* sentinel = owner->Sentinel10;
    owner->Flag60 = 0;
    for (DwordPairListNode* node = sentinel->Next00; node != sentinel; node = node->Next00) {
        node->Object18->Dword48 = 0;
        node->Object18->Dword4C = 0;
    }
}

// 0x1404f3f50. Original name unknown. The first argument (rcx) is not read. Returns
// false when the owner (second argument) is null, or its holder at +0xc8 is null, or
// the holder's count is <= 0. Otherwise calls 0x14039ae40 on each non-null entry of
// the holder's pointer array and returns false at the first call that returns false,
// or true when every call did.
bool Every_Entry_Passes_Check(void* /*unused rcx*/, const void* self) {
    if (self == nullptr) {
        return false;
    }
    const auto* owner = static_cast<const PointerArrayOwner*>(self);
    PointerArrayHolder* holder = owner->Holder_C8;
    if (holder == nullptr || holder->Count18 <= 0) {
        return false;
    }
    for (std::int32_t i = 0; i < holder->Count18; ++i) {
        void* entry = holder->Items10[i];
        if (entry != nullptr && !static_cast<bool>(leaf::Is_Noncombat_Hero_VT(entry))) {
            return false;
        }
    }
    return true;
}

// 0x1404f4820. Original name unknown. Appends the pointer to the DynamicVectorClass
// reached as owner -> +0x28 -> +0x108 (a null vector means no-op). When the count
// has reached the maximum (signed 31-bit), grows the vector to max + max(max / 10, 10)
// through 0x1404f5b00 (activate 0, preserve 1), the same growth rule as
// leaf_ea's owned-vector append.


}  // namespace leaf_ei

REIMPL_REPLACE(0x1404d9df0, leaf_ei::Notify_Mode_Start);
REIMPL_REPLACE(0x1404d9e60, (leaf_ei::Notify_Registry_Entries<0x1402857f0>));
REIMPL_REPLACE(0x1404dd500, leaf_ei::Find_Value_By_Key_In_Global_List);
REIMPL_REPLACE(0x1404e67d0, ::players::ship_names::Reset_Cursors);
REIMPL_REPLACE(0x1404f3f50, leaf_ei::Every_Entry_Passes_Check);
// 4f4820 moved to behaviors/perception_entries.cpp.

namespace leaf_ei {
void Notify_Mode_Stop(void* registry,void* mode) {
    Notify_Registry_Entries<0x1402857f0>(registry,mode);
}
}
