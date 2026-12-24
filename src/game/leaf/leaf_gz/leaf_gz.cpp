#include "game/modes/terrain_grid.hpp"
#include "game/modes/collision_grid.hpp"
#include "game/modes/mode_vectors.hpp"
#include "leaf_api_gz.hpp"
#include "core/hook.hpp"
#include "game/foundation/dynamic_vector_destructors.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ao/leaf_api_ao.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/net/bit_stream.hpp"
#include <cstddef>
#include <cstdint>
#include <string>
#include "game/leaf/leaf_qk/leaf_api_qk.hpp"
#include "game/leaf/leaf_cs/leaf_api_cs.hpp"

namespace {

// ---- 0x1401c3c50 -----------------------------------------------------------
// Same body as leaf_cu's Dispatch_Named_Dialog_Entry_CU (0x1401c3d10). The only
// difference is the final call, which goes to thunk 0x1401cb4e0 (leaf_ao's
// Forward_Nine_To_1401cb500 entry point) instead of 0x1401cb500.
struct DialogEntry {
    std::int32_t ID;
    std::uint8_t Gap4[0xe0 - 4];
    std::uint8_t Removed;
};
static_assert(offsetof(DialogEntry, Removed) == 0xe0);

struct DialogNode {
    DialogNode* Next;
    DialogNode* Previous;
    DialogEntry* Entry;
};
static_assert(offsetof(DialogNode, Entry) == 0x10);

struct DialogOwner {
    std::uint8_t Gap0[0x90];
    DialogNode* Head;
    std::uint64_t Count;
};
static_assert(offsetof(DialogOwner, Head) == 0x90 && offsetof(DialogOwner, Count) == 0x98);

}  // namespace

namespace leaf {

void Dispatch_Named_Dialog_Entry_Thunk(void* self, std::int32_t id, const std::string* name, void* value,
                                       std::uint32_t a5, void* a6, void* a7, std::uint32_t a8,
                                       std::uint8_t a9, std::uint8_t a10, std::uintptr_t a11) {
    auto* owner = static_cast<DialogOwner*>(self);
    if (owner->Count == 0) {
        return;
    }
    auto* head = owner->Head;
    auto* node = head->Next;
    while (node != head) {
        auto* entry = node->Entry;
        if (entry->Removed == 0 && entry->ID == id) {
            if (entry) {
                if (auto* target = leaf::Find_Entry_By_Name(entry, name)) {
                    leaf::Forward_Nine_To_1401cb500(reinterpret_cast<std::uintptr_t>(target), value, a5, a6, a7,
                                                    a8, a9, a10, a11);
                }
            }
            return;
        }
        node = node->Next;
    }
}
}  // namespace leaf

namespace {

REIMPL_REPLACE(0x1401c3c50, leaf::Dispatch_Named_Dialog_Entry_Thunk);

// ---- 0x1402719f0 and 0x140271a00 -------------------------------------------
// Both tail-jump to a recovered routine on self->+8 when that pointer is set
// and return otherwise. The float arguments stay in xmm1-xmm3 and on the stack.
struct ForwardOwner {
    std::uint8_t Pad0[8];
    void* Target_08;
};
static_assert(offsetof(ForwardOwner, Target_08) == 0x8);

void Forward_Interval_Ratio_If_Owned(void* self, float p2, float p3, float p4, float p5, float p6, float p7) {
    auto* owner = static_cast<ForwardOwner*>(self);
    if (owner->Target_08 != nullptr) {
        leaf::Set_Interval_Ratio_And_Refresh(owner->Target_08, p2, p3, p4, p5, p6, p7);
    }
}
REIMPL_REPLACE(0x1402719f0, Forward_Interval_Ratio_If_Owned);

void Forward_Transform_Tail_If_Owned(void* self, float a, float b, float c, float d) {
    auto* owner = static_cast<ForwardOwner*>(self);
    if (owner->Target_08 != nullptr) {
        leaf::Set_Transform_Tail(owner->Target_08, a, b, c, d);
    }
}
REIMPL_REPLACE(0x140271a00, Forward_Transform_Tail_If_Owned);

// ---- 0x1403657c0 -----------------------------------------------------------
// Original name unknown. Calls vtable slot 72 (index 0x240) of self with the
// index still in edx; if that returns true and the element at index (0 <= index
// < count at +0x190) of the array at +0x198 is nonnull, calls 0x1404c1970 on it.
struct WordTableOwner {
    std::uint8_t Pad0[0x190];
    std::int32_t Count_190;
    std::uint8_t Pad194[0x198 - 0x194];
    void** Items_198;
};
static_assert(offsetof(WordTableOwner, Count_190) == 0x190 && offsetof(WordTableOwner, Items_198) == 0x198);

void Decay_Table_At_Index_If_Ready(void* self, std::int32_t index) {
    using Method = bool (*)(void*, std::int32_t);
    const bool ready = (*static_cast<Method**>(self))[72](self, index);
    if (!ready) {
        return;
    }
    auto* owner = static_cast<WordTableOwner*>(self);
    if (owner->Items_198 == nullptr || index < 0 || index >= owner->Count_190) {
        return;
    }
    void* element = owner->Items_198[index];
    if (element == nullptr) {
        return;
    }
    leaf::Decay_Table_And_Clear_Flag50(element);
}
REIMPL_REPLACE(0x1403657c0, Decay_Table_At_Index_If_Ready);

// ---- 0x14042a140 -----------------------------------------------------------
// Original name unknown. Claims a chain slot for a record found by 0x14042a330
// (not recovered; called through reimpl::call). Returns true when the slot was
// claimed (Int_20 set to 2).
struct ChainSlot {
    std::uint8_t Pad0[0x10];
    void* Ptr_10;
    void* Ptr_18;
    std::int32_t Int_20;
};
static_assert(offsetof(ChainSlot, Ptr_10) == 0x10 && offsetof(ChainSlot, Ptr_18) == 0x18 &&
              offsetof(ChainSlot, Int_20) == 0x20);

struct ChainHolder {
    std::uint8_t Pad0[0x148];
    ChainSlot* Slot_148;
};
static_assert(offsetof(ChainHolder, Slot_148) == 0x148);

struct ChainRecord {
    std::uint8_t Pad0[0x298];
    void* Bits_298;
    std::uint8_t Pad2a0[0x396 - 0x2a0];
    std::uint8_t Byte_396;
};
static_assert(offsetof(ChainRecord, Bits_298) == 0x298 && offsetof(ChainRecord, Byte_396) == 0x396);

struct ChainOwner {
    std::uint8_t Pad0[0x28];
    ChainHolder* Holder_28;
};
static_assert(offsetof(ChainOwner, Holder_28) == 0x28);

bool Try_Claim_Chain_Slot(void* self) {
    if (!leaf::Check_Global_Chain_Flags()) {
        return false;
    }
    auto* owner = static_cast<ChainOwner*>(self);
    if (owner->Holder_28->Slot_148->Int_20 != 0) {
        return false;
    }
    auto* record = static_cast<ChainRecord*>(leaf::Nearest_Other_Faction_Object_QK(self));
    if (record == nullptr) {
        return false;
    }
    if (owner->Holder_28 == nullptr) {
        return false;
    }
    if (record->Byte_396 == 0xff) {
        return false;
    }
    if (!leaf_c::Bit_Test_Table(reinterpret_cast<leaf_c::BitTableOwner*>(record->Bits_298), 100, -1)) {
        return false;
    }
    if (!leaf::Check_Global_Chain_Flags()) {
        return false;
    }
    ChainSlot* slot = owner->Holder_28->Slot_148;
    if (slot->Int_20 != 0 || slot->Ptr_10 != nullptr) {
        return false;
    }
    slot->Ptr_10 = record;
    slot->Ptr_18 = record->Bits_298;
    slot->Int_20 = 2;
    return true;
}
REIMPL_REPLACE(0x14042a140, Try_Claim_Chain_Slot);

// ---- 0x140492540 ----------------------------------------------------------
// Releases the owned buffer of the object, then runs the destructor body of the
// DynamicVectorClass<PlayerBombingRunClass> that sits at +0x18 (the original
// tail-jumps to 0x140492460, the template destructor instance).
struct OwnedBufferWithVector {
    std::uint8_t Pad0[0x18];
    foundation::AnyDynamicVector Vector_18;
};
static_assert(offsetof(OwnedBufferWithVector, Vector_18) == 0x18);

void Release_Owned_Buffer_Then_Destroy_Vector(void* self) {
    leaf::Release_Owned_Buffer(self);
    engine::modes::Destroy_Player_Runs(
        &static_cast<OwnedBufferWithVector*>(self)->Vector_18);
}
REIMPL_REPLACE(0x140492540, Release_Owned_Buffer_Then_Destroy_Vector);

// ---- 0x14059f330 ----------------------------------------------------------
// Original name unknown. Recomputes a flag word and stores it in the record.
// The record holds two lists at +0 and +8 (count as a signed byte at +0x28 of
// each), the flag word at +0x10 and the stored value at +0x14. Also drops the
// second list when it is empty and sets a global dirty byte on change.
struct HolderFlags {
    std::uint8_t Pad0[0x1694];
    std::uint32_t Bits_1694;
};
static_assert(offsetof(HolderFlags, Bits_1694) == 0x1694);

struct HolderChild {
    std::uint8_t Pad0[0x298];
    HolderFlags* Flags_298;
};
static_assert(offsetof(HolderChild, Flags_298) == 0x298);

struct HolderList {
    void** Items_00;
    std::uint8_t Pad08[0x28 - 0x08];
    std::int8_t Count_28;
};
static_assert(offsetof(HolderList, Count_28) == 0x28);

struct HolderRecord {
    HolderList* Primary_00;
    HolderList* Secondary_08;
    std::uint32_t Flags_10;
    std::uint32_t Value_14;
};
static_assert(offsetof(HolderRecord, Secondary_08) == 0x08 && offsetof(HolderRecord, Flags_10) == 0x10 &&
              offsetof(HolderRecord, Value_14) == 0x14);

void Update_Holder_Flags(void* self, void* value) {
    auto* record = static_cast<HolderRecord*>(self);
    if (record->Secondary_08 == nullptr || value == nullptr) {
        return;
    }
    if (leaf::Remove_Compact_Pointer_CS(record->Secondary_08, value) && record->Secondary_08->Count_28 == 0) {
        if (record->Secondary_08 != nullptr) {
            leaf::Reset_Inline_Buffer30(record->Secondary_08, 1);
        }
        record->Secondary_08 = nullptr;
    }

    std::uint32_t flags = record->Flags_10;
    if (record->Primary_00 != nullptr && record->Primary_00->Count_28 > 0) {
        const std::int8_t count = record->Primary_00->Count_28;
        for (std::int32_t i = 0; i < count; ++i) {
            flags |= leaf::Or_Of_Child_Results(record->Primary_00->Items_00[i]);
        }
    }
    if (record->Secondary_08 != nullptr && record->Secondary_08->Count_28 > 0) {
        const std::int8_t count = record->Secondary_08->Count_28;
        for (std::int32_t i = 0; i < count; ++i) {
            auto* child = static_cast<HolderChild*>(record->Secondary_08->Items_00[i]);
            flags |= child->Flags_298->Bits_1694;
        }
    }

    std::uint32_t result = flags & 0xfffffffeu;
    if (result == 0) {
        result = flags;
    }
    if (result != record->Value_14) {
        record->Value_14 = result;
        engine::modes::Collision_Grid().Dirty = 1;
    }
}
REIMPL_REPLACE(0x14059f330, Update_Holder_Flags);

// ---- 0x14056ae30 ----------------------------------------------------------
// Original name unknown. For each row in [first, last] of column `column` in a
// table of 28-byte cells (width at 0x140b36b90, height at 0x140b36b94, base at
// 0x140b36ba8), applies the holder update that matches the kind stored at
// owner+0x28 -> +0x1c8 +8: kind 1 sets the value when the cell does not hold the
// owner, kind 2 runs 0x14059f330 when it does.
struct KindRecord {
    std::uint8_t Pad0[8];
    std::int32_t Kind_08;
};
static_assert(offsetof(KindRecord, Kind_08) == 0x8);

struct HolderOwnerRef {
    std::uint8_t Pad0[0x1c8];
    KindRecord* Kind_1c8;
};
static_assert(offsetof(HolderOwnerRef, Kind_1c8) == 0x1c8);

struct RangeOwner {
    std::uint8_t Pad0[0x28];
    HolderOwnerRef* Owner_28;
};
static_assert(offsetof(RangeOwner, Owner_28) == 0x28);

void Apply_Holder_Range(void* self, std::int32_t column, std::int32_t first, std::int32_t last) {
    auto* owner = static_cast<RangeOwner*>(self);
    if (owner->Owner_28 == nullptr || owner->Owner_28->Kind_1c8 == nullptr) {
        return;
    }
    const std::int32_t height = engine::modes::Terrain_Grid().Height;
    if (column >= height || column < 0 || first > last) {
        return;
    }
    for (std::int32_t row = first; row <= last; ++row) {
        const std::int32_t width = engine::modes::Terrain_Grid().Width;
        if (row < 0 || row >= width || static_cast<std::uint32_t>(column) >= static_cast<std::uint32_t>(height)) {
            continue;
        }
        const auto index = static_cast<std::int32_t>(static_cast<std::uint32_t>(column) * static_cast<std::uint32_t>(width) +
                                                     static_cast<std::uint32_t>(row));
        std::uint8_t* base = reinterpret_cast<std::uint8_t*>(engine::modes::Terrain_Grid().Cells);
        void* element = base + static_cast<std::int64_t>(index) * 0x1c;
        if (element == nullptr) {
            continue;
        }
        void* holder = owner->Owner_28;
        const std::int32_t kind = owner->Owner_28->Kind_1c8->Kind_08;
        if (kind == 1) {
            if (!leaf::Holder_Vector_Contains(element, holder)) {
                leaf::Holder_Set_Value(element, reinterpret_cast<std::uintptr_t>(holder));
            }
        } else if (kind == 2) {
            if (leaf::Holder_Vector_Contains(element, holder)) {
                Update_Holder_Flags(element, holder);
            }
        }
    }
}
REIMPL_REPLACE(0x14056ae30, Apply_Holder_Range);

// ---- 0x14061d220 ----------------------------------------------------------
// Original name unknown. Returns how many of the range entries 0x11..0x14 of
// the table at owner+0x28 -> +0x2a0 -> +0xb0 hold at least one item (0 when any
// link in that chain is null).
struct RangeLinkB {
    std::uint8_t Pad0[0xb0];
    void* Table_b0;
};
static_assert(offsetof(RangeLinkB, Table_b0) == 0xb0);

struct RangeLinkA {
    std::uint8_t Pad0[0x2a0];
    RangeLinkB* Link_2a0;
};
static_assert(offsetof(RangeLinkA, Link_2a0) == 0x2a0);

struct RangeLinkOwner {
    std::uint8_t Pad0[0x28];
    RangeLinkA* Link_28;
};
static_assert(offsetof(RangeLinkOwner, Link_28) == 0x28);

std::uint32_t Count_Range_Flags(void* self) {
    auto* owner = static_cast<RangeLinkOwner*>(self);
    RangeLinkA* first = owner->Link_28;
    if (first->Link_2a0 == nullptr) {
        return 0;
    }
    void* table = first->Link_2a0->Table_b0;
    if (table == nullptr) {
        return 0;
    }
    std::uint32_t count = 0;
    for (std::int32_t index = 0x11; index <= 0x14; ++index) {
        if (static_cast<std::uint32_t>(leaf::Pointer_Range_Count(table, index)) != 0) {
            ++count;
        }
    }
    return count;
}
REIMPL_REPLACE(0x14061d220, Count_Range_Flags);

}  // namespace
