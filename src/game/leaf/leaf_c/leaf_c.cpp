#include "game/ui/command_bar_runtime.hpp"
#include "game/profile/player_profile.hpp"
#include "game/players/registry_access.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"

#include "core/hook.hpp"
#include "game/leaf/leaf_api.hpp"

namespace leaf_c {

// 0x14028aa00. Compares Items[0 .. Count-2] (the last item is never tested)
// and returns the item after the first match. Null when Count <= 1 or no
// match. Count is decremented in 32 bits, as in the original.


// 0x14028af60. True for Kind 1, 2 and 4. The (Kind - 1) <= 3 test rejects 0
// and values that wrap, and 3 is excluded explicitly.
bool Kind_Is_1_2_Or_4(Kind18Object* self) {
    const auto kind = static_cast<std::uint32_t>(self->Kind);
    return (kind - 1u) <= 3u && kind != 3u;
}

// 0x1402ad080. Address of entry `index` (72 bytes each). No bounds check.
Entry72* Entry72_At(Entry72Owner* self, std::int32_t index) {
    return &self->Entries[index];
}

// 0x140294d30. First item whose Key_68 equals `key`, scanning all Count
// items in order; null when none matches.
Keyed68Object* Find_By_Key68(KeyedArrayOwner* self, void* key) {
    for (std::int32_t i = 0; i < self->Count; ++i) {
        Keyed68Object* element = self->Items[i];
        if (element->Key_68 == key) {
            return element;
        }
    }
    return nullptr;
}

// 0x140396cb0. Element `index` of the vector at +0x2d0; null when there is no
// vector or the index is negative or >= ActiveCount.


// 0x14034c770. Follows the +0x28 parent links to the last node (the node
// itself when it has no parent) and returns that node's slot `index`.
std::uint64_t Root_Slot(ParentSlotNode* self, std::int32_t index) {
    ParentSlotNode* root = self;
    for (ParentSlotNode* node = self->Parent; node != nullptr; node = node->Parent) {
        root = node;
    }
    return root->Slots[index];
}

// 0x14034ce60. True when bit 2 of Flags is set on this node or on any node
// reached through the +0x88 parent links.
bool Has_Flag2_In_Chain(FlagNode* self) {
    for (FlagNode* node = self; node != nullptr; node = node->Parent) {
        if ((node->Flags & 2u) != 0) {
            return true;
        }
    }
    return false;
}

// 0x140370320. Bit `bit` of the bitmap in Tables[table]; table -1 means 4.
// `bit` is sign-extended for the byte index (arithmetic shift) and masked to
// three bits for the mask.
bool Bit_Test_Table(BitTableOwner* self, std::int32_t bit, std::int32_t table) {
    if (table == -1) {
        table = 4;
    }
    const std::uint8_t* bits = self->Tables[table].Bits;
    const std::int64_t byte_index = static_cast<std::int64_t>(bit) >> 3;
    const std::uint32_t mask = 1u << (static_cast<std::uint32_t>(bit) & 7u);
    return (static_cast<std::uint32_t>(bits[byte_index]) & mask) != 0;
}

// 0x140347b50. First qword of entry `index` in the 72-byte-entry global table.
std::uint64_t Global_Table72_Value(std::int32_t index) {
    return reinterpret_cast<std::uint64_t>(engine::ui::Named_Binding(index));
}

// 0x14033e340. Returns the address of one of this node's fields. The global
// list (0x140a16fd0) must be non-empty per the call to 0x140294af0. If the
// current element's Flag_3c0 is clear, the function returns Field_a8 unless
// the global byte at 0x140a7c475 is set and `flag` is not 1. Otherwise, if
// the current element's Key_68 is this node it returns Field_e8. Failing
// that, Flag_108 set gives Field_a8, Flag_20a8 set gives Field_f8, and the
// default is Field_a8. Original name unknown.
void* Select_Field_By_Current(TaggedNode* self, std::uint8_t flag) {
    PointerList* list = ::players::Primary_Field<PointerList>();
    if (static_cast<std::int32_t>(leaf::Count_Active_Players_BT(list)) == 0) {
        return static_cast<void*>(self->Field_a8);
    }
    auto* element = static_cast<Keyed68Object*>(Current_Pointer(list));
    if (element->Flag_3c0 == 0) {
        if (*player_profile::Field<std::uint8_t>(&PlayerProfileClass::RedGreenFactionColors) == 0) {
            return static_cast<void*>(self->Field_a8);
        }
        if (flag == 1) {
            return static_cast<void*>(self->Field_a8);
        }
    }
    element = static_cast<Keyed68Object*>(Current_Pointer(list));
    if (element->Key_68 == static_cast<void*>(self)) {
        return static_cast<void*>(self->Field_e8);
    }
    if (self->Flag_108 != 0) {
        return static_cast<void*>(self->Field_a8);
    }
    if (self->Flag_20a8 != 0) {
        return static_cast<void*>(self->Field_f8);
    }
    return static_cast<void*>(self->Field_a8);
}

}  // namespace leaf_c

void* leaf::Select_Field_By_Current(void* node, std::uint8_t flag) {
    return leaf_c::Select_Field_By_Current(static_cast<leaf_c::TaggedNode*>(node), flag);
}



REIMPL_REPLACE(0x14028af60, leaf_c::Kind_Is_1_2_Or_4);
REIMPL_REPLACE(0x1402ad080, leaf_c::Entry72_At);
REIMPL_REPLACE(0x140294d30, leaf_c::Find_By_Key68);

REIMPL_REPLACE(0x14034c770, leaf_c::Root_Slot);
REIMPL_REPLACE(0x14034ce60, leaf_c::Has_Flag2_In_Chain);
REIMPL_REPLACE(0x140370320, leaf_c::Bit_Test_Table);
REIMPL_REPLACE(0x140347b50, leaf_c::Global_Table72_Value);
REIMPL_REPLACE(0x14033e340, leaf_c::Select_Field_By_Current);
