#include "game/lua/script/target_wrapper.hpp"
#include "game/lua/script/game_object_wrapper.hpp"
#include "game/modes/manager.hpp"
// Leaf group gg: table, vector and pointer-range routines, and two small
// behaviour routines. Original names are unknown for every routine; the names
// below describe what each one does. Each routine has the same instruction shape
// as the recovered sibling listed in ASSIGNMENT.txt, and the differences from the
// sibling (offsets, element sizes, globals, callees) are taken from the target's
// disassembly.
#include <cstddef>
#include <cstdint>
#include <utility>
#include <vector>

#include "core/hook.hpp"
#include "game/gameobject/game_object.hpp"
#include "game/gameobject/go_c/go_c.hpp"
#include "game/statics/static_templates.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_mt/leaf_api_mt.hpp"
#include "game/leaf/leaf_us/leaf_api_us.hpp"

namespace leaf_gg {
namespace {

// ---- Pair-token hash table (copy of the leaf_cu helper, other table globals) ----
struct PairNode {
    PairNode* Next;
    PairNode* Previous;
    std::uint64_t First, Second;
    void* Object;
};
struct PairBucket {
    PairNode* First;
    PairNode* Last;
};
struct PairTable {
    std::uint8_t Gap0[8];
    PairNode* Head;
    std::uint64_t Count;
    PairBucket* Buckets;
    std::uint8_t Gap20[16];
    std::uint64_t Mask;
};
static_assert(sizeof(PairNode) == 0x28 && offsetof(PairTable, Buckets) == 0x18 &&
              offsetof(PairTable, Mask) == 0x30);

std::uint64_t PairHash(std::uint64_t first, std::uint64_t second) {
    return (first ^ 0xdeadbeefULL) + (second ^ 0xdeadbeefULL);
}

// Removes the token (first, *second) owned by self from the table whose global
// pointer is at tableVA, then clears *second. Same algorithm as the recovered
// leaf_cu::Remove_Resource_Token_CU; only the table global differs.
void RemoveToken(void* self, std::uint64_t first, std::uint64_t* second, std::uintptr_t tableVA) {
    if (!*second) return;
    auto* table = *reimpl::at<PairTable*>(tableVA);
    auto* head = table->Head;
    auto* buckets = table->Buckets;
    auto& bucket = buckets[PairHash(first, *second) & table->Mask];
    auto* node = bucket.Last;
    if (node != head) for (;;) {
        if (node->First <= first) {
            if (node->First != first) { node = nullptr; break; }
            if (node->Second <= *second) { if (*second > node->Second) node = nullptr; break; }
        }
        if (node == bucket.First) { node = nullptr; break; }
        node = node->Previous;
    }
    else node = nullptr;
    if (!node) node = head;
    if (node == head || node->Object != self) return;
    auto& erase = buckets[PairHash(node->First, node->Second) & table->Mask];
    if (erase.Last == node) {
        if (erase.First == node) { erase.First = head; erase.Last = head; }
        else erase.Last = node->Previous;
    } else if (erase.First == node) {
        erase.First = node->Next;
    }
    auto* next = node->Next;
    --table->Count;
    node->Previous->Next = next;
    next->Previous = node->Previous;
    reimpl::call<void>(0x140769c94, node, std::uint64_t{0x28});
    *second = 0;
}

// Token objects: the pair (First, Second) sits at a per-table offset.
struct TokenAt38 {
    std::uint8_t Gap0[0x38];
    std::uint64_t First;
    std::uint64_t Second;
};
static_assert(offsetof(TokenAt38, First) == 0x38 && offsetof(TokenAt38, Second) == 0x40);

struct TokenAt60 {
    std::uint8_t Gap0[0x60];
    std::uint64_t First;
    std::uint64_t Second;
};
static_assert(offsetof(TokenAt60, First) == 0x60 && offsetof(TokenAt60, Second) == 0x68);

// Three-pointer vector header at a given offset (begin, end, capacity).
struct TripleQword {
    std::uint64_t Q0, Q1, Q2;
};
static_assert(sizeof(TripleQword) == 0x18);

}  // namespace

// ---- 0x14051fd50 ------------------------------------------------------------
// Original name unknown. Element count of a vector of 40-byte records: begin at
// +0, end at +8, result (end - begin) / 40 with signed division. Sibling
// Count_24_Byte_Records (leaf_ft) has the same shape with divisor 24.
struct Record_Range_40 {
    std::uint8_t* begin;
    std::uint8_t* end;
};

std::ptrdiff_t Count_40_Byte_Records(void* range) {
    auto* records = static_cast<Record_Range_40*>(range);
    return (records->end - records->begin) / 40;
}
REIMPL_REPLACE(0x14051fd50, leaf_gg::Count_40_Byte_Records);

// ---- 0x14057f310 and 0x14060e910 --------------------------------------------
// Original names unknown. Each removes the token (First, Second) owned by self
// from a pair table and clears Second. Sibling: leaf_cu Remove_Resource_Token_CU
// (0x1402589e0). 0x14060e910 differs only in its table global (0x140b39830).
// 0x14057f310 keeps its token pair at +0x60/+0x68 and uses table 0x140b39380.
void Remove_Token_At_60_Table_39380(void* self) {
    engine::lua::Remove_Game_Object_Wrapper_Token(self);
}
REIMPL_REPLACE(0x14057f310, leaf_gg::Remove_Token_At_60_Table_39380);

void Remove_Token_At_38_Table_39830(void* self) {engine::lua::Remove_Target_Wrapper_Token(self);}
REIMPL_REPLACE(0x14060e910, leaf_gg::Remove_Token_At_38_Table_39830);

// ---- 0x140596a40 -------------------------------------------------------------
// Original name unknown. Tidies the vector of 0x30-byte elements at +0x18 (the
// registered Tidy_Vector<0x30>, 0x140148990), then tidies the vector of 16-byte
// elements at +0 and nulls its three pointers. The null-begin path of the original
// still nulls the three pointers, which the template early return does not.
void Tidy_Vector30_At_18_Then_Pair16_At_0(void* self) {
    auto* base = static_cast<std::uint8_t*>(self);
    statics::Tidy_Vector<0x30>(reinterpret_cast<std::uint8_t**>(base + 0x18));
    auto** vector = reinterpret_cast<std::uint8_t**>(base);
    if (vector[0] != nullptr) statics::Tidy_Vector<0x10>(vector);
    vector[0] = nullptr;
    vector[1] = nullptr;
    vector[2] = nullptr;
}
REIMPL_REPLACE(0x140596a40, leaf_gg::Tidy_Vector30_At_18_Then_Pair16_At_0);

// ---- 0x140596ab0 -------------------------------------------------------------
// Tidies the vector of 8-byte elements at +0x20, then the vector of
// 24-byte elements at +0. Each null-First path preserves Last and End;
// original 0x140596ac0 skips the inner header reset as well as its free.
void Tidy_Vector8_At_20_Then_Vector18_At_0(void* self) {
    auto* base = static_cast<std::uint8_t*>(self);
    auto** vector8 = reinterpret_cast<std::uint8_t**>(base + 0x20);
    statics::Tidy_Vector<8>(vector8);
    statics::Tidy_Vector<0x18>(reinterpret_cast<std::uint8_t**>(base));
}
REIMPL_REPLACE(0x140596ab0, leaf_gg::Tidy_Vector8_At_20_Then_Vector18_At_0);

// ---- 0x1406a4330 -------------------------------------------------------------
// Original name unknown. Calls virtual slot 1 (deleting-style, no flags) on each
// non-null pointer of a range whose elements are 16 bytes apart; the pointer is
// the first qword of each element. Sibling: Release_Pointer_Range (0x140048560),
// which steps by 8.
void Release_Pointer_Range_Stride16(void* /*rcx: not used*/, void** first, void** last) {
    for (void** it = first; it != last; it += 2) {
        if (*it != nullptr) {
            void** vtable = *static_cast<void***>(*it);
            reinterpret_cast<void (*)(void*)>(vtable[1])(*it);
        }
    }
}
REIMPL_REPLACE(0x1406a4330, leaf_gg::Release_Pointer_Range_Stride16);

// ---- 0x1406bf230 -------------------------------------------------------------
// Original name unknown. Move-assigns the std::vector at source into the vector
// at self (skipped when they are the same object) and returns self. The element
// size is 4 (the original's alignment mask is 0xfffffffffffffffc). Sibling: Move_Pair_Vector_CK
// (0x14010efd0) with 16-byte elements.
template <std::size_t ElementSize>
void* Move_Vector_Assign(void* self, void* source) {
    // Game-owned storage: freed through the game's allocator (statics::
    // Tidy_Vector, as the original's inlined _Tidy), never the DLL's.
    auto** target = static_cast<std::uint8_t**>(self);
    auto** from = static_cast<std::uint8_t**>(source);
    if (target != from) {
        statics::Tidy_Vector<ElementSize>(target);
        target[0] = from[0];
        target[1] = from[1];
        target[2] = from[2];
        from[0] = nullptr;
        from[1] = nullptr;
        from[2] = nullptr;
    }
    return self;
}
REIMPL_REPLACE(0x1406bf230, leaf_gg::Move_Vector_Assign<4>);
// 0x140586410: the same move assignment for 8-byte elements (sibling of
// 0x14010efd0, mask 0xfffffffffffffff8).
REIMPL_REPLACE(0x140586410, leaf_gg::Move_Vector_Assign<8>);

// ---- 0x140689520 -------------------------------------------------------------
// Original name unknown. Moves the 24-byte elements in [first, last) to dest, one
// by one: each element's three qwords are read, the source qwords are cleared, and
// the qwords are written to dest. Then it calls 0x140688150 with dest, dest and the
// owner (a void range routine). Sibling: Move_Triples_Zeroing_Source (0x1403c17d0),
// which calls 0x1403bcb40 at the same point.
void Move_Triples_Zeroing_Source_Then_Range_Call(void* owner, TripleQword* first, TripleQword* last,
                                               TripleQword* dest) {
    TripleQword* out = dest;
    for (TripleQword* source = first; source != last; ++source) {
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
    leaf::Destroy_Lua_Function_Vectors_MT(out, out);
}
REIMPL_REPLACE(0x140689520, leaf_gg::Move_Triples_Zeroing_Source_Then_Range_Call);

// ---- 0x140566160 -------------------------------------------------------------
// Original name unknown (callers include TeamTargeting and Targeting, per
// gameobject/behavior_data.cpp). Runs 0x140390fc0 on the object, then fills the
// object's +0xf0 record: +0x78 gets this behavior when empty, +0x80 gets the
// object's interface 10 when empty and +0x88 gets interface 11 when empty. The
// interfaces are read through the object's primary vtable slot 2. Sibling:
// TurretBehaviorClass::Initialize_Object (0x140631d00), which uses +0x88/+0x78/+0x80
// and interfaces 9 and 10.
namespace {
void* Object_Get_Interface_Gg(GameObjectClass* object, std::int32_t id) {
    void** vtable = *reinterpret_cast<void***>(object);
    return reinterpret_cast<void* (*)(void*, std::int32_t)>(vtable[2])(object, id);
}
}  // namespace

void Targeting_Fill_Record_Interfaces_10_11(void* self, GameObjectClass* object) {
    if (object == nullptr) return;
    gameobject::Create_Tactical_Combatant_Data(object);
    auto* record = *reinterpret_cast<std::uint8_t**>(reinterpret_cast<std::uint8_t*>(object) + 0xf0);
    if (*reinterpret_cast<void**>(record + 0x78) == nullptr) {
        *reinterpret_cast<void**>(record + 0x78) = self;
    }
    if (*reinterpret_cast<void**>(record + 0x80) == nullptr) {
        *reinterpret_cast<void**>(record + 0x80) = Object_Get_Interface_Gg(object, 10);
    }
    if (*reinterpret_cast<void**>(record + 0x88) == nullptr) {
        *reinterpret_cast<void**>(record + 0x88) = Object_Get_Interface_Gg(object, 11);
    }
}
REIMPL_REPLACE(0x140566160, leaf_gg::Targeting_Fill_Record_Interfaces_10_11);

// ---- 0x140632610 -------------------------------------------------------------
// Original name unknown: an Attach_To_Object whose base attach is the empty routine
// 0x14001fa90 (the folded "return 0" stub), so it only runs the owner-side work.
// Sibling: SpaceObstacleBehaviorClass::Attach_To_Object (0x140632670), which calls
// BehaviorClass::Attach_To_Object (0x1404c2f90) in the same place and then does
// the same manager step. The original has no null check on object.
// The manager is the global pointer at 0x140b15418; its vtable slot 0x238 returns
// a record, which (when non-null) is passed to 0x14053acf0 with the object and true.
void Attach_To_Object_Without_Base_Attach(void* /*self*/, GameObjectClass* object) {
    // 0x14001fa90(self, object): empty routine, omitted.
    void* manager = *engine::modes::Manager_Field<void*,0x38>();
    void** vtable = *static_cast<void***>(manager);
    void* record = reinterpret_cast<void* (*)(void*)>(vtable[0x238 / sizeof(void*)])(manager);
    if (record != nullptr) {
        leaf::Update_Object_Movement_Mask_US(record, object, true);
    }
}
REIMPL_REPLACE(0x140632610, leaf_gg::Attach_To_Object_Without_Base_Attach);

// ---- 0x1405dc490 -------------------------------------------------------------
// Forwards to 0x1405db3d0 on the object at +0xa0 (the remaining register arguments
// pass through) when that object is not null. Same shape as the registered
// Forward_To_Field<0x10, ...> family.
REIMPL_REPLACE(0x1405dc490, (statics::Forward_To_Field<0xa0, 0x1405db3d0>));

// ---- 0x140628e10 -------------------------------------------------------------
// Calls the empty routine 0x14001fa90 with (self, rdx), then tail-jumps to
// 0x140628e60 with (self, rdx). Same shape as the registered
// Call_Both_With_Argument<0x1401d4060, 0x1401e3eb0> (0x1401f84d0).
REIMPL_REPLACE(0x140628e10, (statics::Call_Both_With_Argument<0x14001fa90, 0x140628e60>));

}  // namespace leaf_gg
namespace leaf { void* Move_Dword_Vector_LB_Entry(void* self, void* source) { return leaf_gg::Move_Vector_Assign<4>(self, source); } } // 0x1406bf230
