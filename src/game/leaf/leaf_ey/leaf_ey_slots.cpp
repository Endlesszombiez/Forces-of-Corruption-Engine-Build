#include "game/foundation/type_tag_registry.hpp"
// Leaf group ey: routines on the slot owner (three registered slot ids at
// +0x2464, +0x2608 and +0x27a8, each with its own parallel fields). Original
// names are unknown for all of them; the names describe what each routine does.

#include "core/hook.hpp"

#include <cstddef>
#include <cstdint>

#include "game/core/debug.hpp"
#include "game/statics/static_templates.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_sz/leaf_api_sz.hpp"

namespace leaf_ey {
namespace {

using statics::GameString;

// Owner of the slot tables. Only the fields these routines touch are named.
struct SlotEntry {  // 24-byte element of the table at +0x1c88.
    std::uint8_t Unknown00[0x10];
    std::int32_t Count_10;  // positive when the entry is active
    std::uint8_t Unknown14[4];
};
static_assert(sizeof(SlotEntry) == 0x18);

struct SlotOwner {
    std::uint8_t Unknown00[0xf8];
    statics::GameString Text_F8;
    std::int32_t Key_118;
    std::uint8_t Unknown11C[0x19f0 - 0x11c];
    statics::GameString* Items_19F0;  // array of statics::GameString, 0x20 bytes each
    std::int32_t Count_19F8;
    std::uint8_t Unknown19FC[0x1c88 - 0x19fc];
    SlotEntry Slots_1C88[7];  // element k is Slots_1C88[k + 1]; index -1 is Slots_1C88[0]
    std::uint8_t Unknown1D30[0x2464 - 0x1d30];
    std::int32_t Id_2464;
    float Float_2468;
    std::uint8_t Unknown246C[0x2490 - 0x246c];
    std::uint32_t Value_2490;
    std::int32_t Value_2494;
    std::uint32_t Value_2498;
    std::uint8_t Unknown249C[0x24c0 - 0x249c];
    statics::GameString Copy_24C0;
    std::uint8_t Unknown24E0[0x2500 - 0x24e0];
    std::int32_t Value_2500;
    std::uint8_t Unknown2504[0x2578 - 0x2504];
    statics::GameString Text_2578;
    std::uint8_t Unknown2598[0x2608 - 0x2598];
    std::int32_t Id_2608;
    float Float_260C;
    std::uint8_t Unknown2610[0x2630 - 0x2610];
    std::uint32_t Value_2630;
    std::int32_t Value_2634;
    std::uint32_t Value_2638;
    std::uint8_t Unknown263C[0x2660 - 0x263c];
    statics::GameString Copy_2660;
    std::uint8_t Unknown2680[0x26a0 - 0x2680];
    std::int32_t Value_26A0;
    std::uint8_t Unknown26A4[0x2718 - 0x26a4];
    statics::GameString Text_2718;
    std::uint8_t Unknown2738[0x27a8 - 0x2738];
    std::int32_t Id_27A8;
    float Float_27AC;
    std::uint8_t Unknown27B0[0x27d0 - 0x27b0];
    std::uint32_t Value_27D0;
    std::int32_t Value_27D4;
    std::uint32_t Value_27D8;
    std::uint8_t Unknown27DC[0x2800 - 0x27dc];
    statics::GameString Copy_2800;
    std::uint8_t Unknown2820[0x2840 - 0x2820];
    std::int32_t Value_2840;
    std::uint8_t Unknown2844[0x28b8 - 0x2844];
    statics::GameString Text_28B8;
};
static_assert(offsetof(SlotOwner, Text_F8) == 0xf8);
static_assert(offsetof(SlotOwner, Key_118) == 0x118);
static_assert(offsetof(SlotOwner, Items_19F0) == 0x19f0);
static_assert(offsetof(SlotOwner, Count_19F8) == 0x19f8);
static_assert(offsetof(SlotOwner, Slots_1C88) == 0x1c88);
static_assert(offsetof(SlotOwner, Id_2464) == 0x2464);
static_assert(offsetof(SlotOwner, Float_2468) == 0x2468);
static_assert(offsetof(SlotOwner, Value_2490) == 0x2490);
static_assert(offsetof(SlotOwner, Value_2494) == 0x2494);
static_assert(offsetof(SlotOwner, Value_2498) == 0x2498);
static_assert(offsetof(SlotOwner, Copy_24C0) == 0x24c0);
static_assert(offsetof(SlotOwner, Value_2500) == 0x2500);
static_assert(offsetof(SlotOwner, Text_2578) == 0x2578);
static_assert(offsetof(SlotOwner, Id_2608) == 0x2608);
static_assert(offsetof(SlotOwner, Float_260C) == 0x260c);
static_assert(offsetof(SlotOwner, Value_2630) == 0x2630);
static_assert(offsetof(SlotOwner, Value_2634) == 0x2634);
static_assert(offsetof(SlotOwner, Value_2638) == 0x2638);
static_assert(offsetof(SlotOwner, Copy_2660) == 0x2660);
static_assert(offsetof(SlotOwner, Value_26A0) == 0x26a0);
static_assert(offsetof(SlotOwner, Text_2718) == 0x2718);
static_assert(offsetof(SlotOwner, Id_27A8) == 0x27a8);
static_assert(offsetof(SlotOwner, Float_27AC) == 0x27ac);
static_assert(offsetof(SlotOwner, Value_27D0) == 0x27d0);
static_assert(offsetof(SlotOwner, Value_27D4) == 0x27d4);
static_assert(offsetof(SlotOwner, Value_27D8) == 0x27d8);
static_assert(offsetof(SlotOwner, Copy_2800) == 0x2800);
static_assert(offsetof(SlotOwner, Value_2840) == 0x2840);
static_assert(offsetof(SlotOwner, Text_28B8) == 0x28b8);

// ---- 0x1403712a0 -----------------------------------------------------------
// Original name unknown. For an index from 0 to 5 it tests the entries from that
// index down to 0 and returns the first one whose count is positive. Any other
// index (including -1), or no positive entry, returns the entry at index -1.
void* Find_Slot_At_Or_Below(void* self_void, std::int32_t index) {
    auto* self = static_cast<SlotOwner*>(self_void);
    if (static_cast<std::uint32_t>(index) > 5) {
        return &self->Slots_1C88[0];
    }
    // The count tested for index k is the dword at +0x1c98 + k * 24, i.e. the
    // +0x10 field of Slots_1C88[k], while the result is Slots_1C88[k + 1]
    // (fixed in review: the count is 8 bytes before the returned record).
    for (std::int32_t k = index; k >= 0; --k) {
        if (self->Slots_1C88[k].Count_10 > 0) {
            return &self->Slots_1C88[k + 1];
        }
    }
    return &self->Slots_1C88[0];
}

// ---- 0x1403712e0 -----------------------------------------------------------
// Original name unknown. Looks up the int32 key at +0x118 in the table at the
// global 0x140b2c240 through 0x14036ff30, which returns a pointer to a std::string,
// and returns that string's text.
const char* Keyed_Text_Via_Table(void* self_void) {
    auto* self = static_cast<SlotOwner*>(self_void);
    auto* table = &foundation::Type_Tags();
    const statics::GameString* text = static_cast<const statics::GameString*>(leaf::Find_Or_Insert_String_SZ(table, reinterpret_cast<const std::uint32_t *>(&self->Key_118)));
    return text->c_str();
}

// ---- 0x140371330 -----------------------------------------------------------
// Original name unknown. Returns the float of the slot whose id is `id`; -1 and
// unknown ids give 0.0.
float Get_Slot_Float_By_Id(void* self_void, std::int32_t id) {
    auto* self = static_cast<SlotOwner*>(self_void);
    if (id == -1) return 0.0f;
    if (id == self->Id_2464) return self->Float_2468;
    if (id == self->Id_2608) return self->Float_260C;
    if (id == self->Id_27A8) return self->Float_27AC;
    return 0.0f;
}

// ---- 0x140371370 -----------------------------------------------------------
// Original name unknown. Returns the text of the slot whose id is `id` (the
// string's characters, which for a short string are inside the object). -1 and
// unknown ids give null.
const char* Get_Slot_Text_By_Id(void* self_void, std::int32_t id) {
    auto* self = static_cast<SlotOwner*>(self_void);
    if (id == -1) return nullptr;
    if (id == self->Id_2464) return self->Text_2578.c_str();
    if (id == self->Id_2608) return self->Text_2718.c_str();
    if (id == self->Id_27A8) return self->Text_28B8.c_str();
    return nullptr;
}

// ---- 0x140371490 -----------------------------------------------------------
// Original name unknown. Dword of the slot whose id is `id`; -1 and unknown ids
// give 0.
std::uint32_t Get_Slot_U32_2498_By_Id(void* self_void, std::int32_t id) {
    auto* self = static_cast<SlotOwner*>(self_void);
    if (id == -1) return 0;
    if (id == self->Id_2464) return self->Value_2498;
    if (id == self->Id_2608) return self->Value_2638;
    if (id == self->Id_27A8) return self->Value_27D8;
    return 0;
}

// ---- 0x1403714d0 -----------------------------------------------------------
// Original name unknown. Int32 of the slot whose id is `id`; -1 and unknown ids
// give -1.
std::int32_t Get_Slot_I32_2494_By_Id(void* self_void, std::int32_t id) {
    auto* self = static_cast<SlotOwner*>(self_void);
    if (id == -1) return -1;
    if (id == self->Id_2464) return self->Value_2494;
    if (id == self->Id_2608) return self->Value_2634;
    if (id == self->Id_27A8) return self->Value_27D4;
    return -1;
}

// ---- 0x140371550 -----------------------------------------------------------
// Original name unknown. Dword of the slot whose id is `id`; -1 and unknown ids
// give 0.
std::uint32_t Get_Slot_U32_2490_By_Id(void* self_void, std::int32_t id) {
    auto* self = static_cast<SlotOwner*>(self_void);
    if (id == -1) return 0;
    if (id == self->Id_2464) return self->Value_2490;
    if (id == self->Id_2608) return self->Value_2630;
    if (id == self->Id_27A8) return self->Value_27D0;
    return 0;
}

// ---- 0x140371730 -----------------------------------------------------------
// Original name unknown. Copy-constructs into `out` the string of the slot whose
// id is `id` (0x14001e680), and returns `out`. -1 and unknown ids write an empty
// string (null pointer, size 0, capacity 15) into `out` instead.
void* Copy_Slot_Text_By_Id(void* self_void, void* out, std::int32_t id) {
    auto* self = static_cast<SlotOwner*>(self_void);
    const statics::GameString* source = nullptr;
    if (id != -1) {
        if (id == self->Id_2464) {
            source = &self->Copy_24C0;
        } else if (id == self->Id_2608) {
            source = &self->Copy_2660;
        } else if (id == self->Id_27A8) {
            source = &self->Copy_2800;
        }
    }
    if (source != nullptr) {
        leaf::Copy_String_Construct(out, source);
    } else {
        auto* text = static_cast<statics::GameString*>(out);
        text->Pointer = nullptr;
        text->Size = 0;
        text->Capacity = 0xf;
    }
    return out;
}

// ---- 0x1403717c0 -----------------------------------------------------------
// Original name unknown. Int32 of the slot whose id is `id`; -1 and unknown ids
// give -1.
std::int32_t Get_Slot_I32_2500_By_Id(void* self_void, std::int32_t id) {
    auto* self = static_cast<SlotOwner*>(self_void);
    if (id == -1) return -1;
    if (id == self->Id_2464) return self->Value_2500;
    if (id == self->Id_2608) return self->Value_26A0;
    if (id == self->Id_27A8) return self->Value_2840;
    return -1;
}

// ---- 0x140371a90 -----------------------------------------------------------
// Original name unknown. When the owner's list is empty, the text of the owner's
// own string at +0xf8 goes to a debug print (empty in retail) and `out` becomes an
// empty string. Otherwise an index at or past the end is clamped to the last
// element (a negative index is not clamped, as in the original), and that element
// is copy-constructed into `out` (0x14001e680). Returns `out`.
void* Copy_Indexed_Text_Clamped(void* self_void, void* out, std::int32_t index) {
    auto* self = static_cast<SlotOwner*>(self_void);
    auto* text = static_cast<statics::GameString*>(out);
    if (self->Count_19F8 == 0) {
        Debug_Printf("WARNING!  %s does not have enemy spawn text defined! (This may be intentional)\012", self->Text_F8.c_str(), index);
        text->Pointer = nullptr;
        text->Size = 0;
        text->Capacity = 0xf;
        return out;
    }
    if (index >= self->Count_19F8) {
        index = self->Count_19F8 - 1;
    }
    statics::GameString* item = self->Items_19F0 + index;
    leaf::Copy_String_Construct(out, item);
    return out;
}

}  // namespace
}  // namespace leaf_ey

REIMPL_REPLACE(0x1403712a0, leaf_ey::Find_Slot_At_Or_Below);
REIMPL_REPLACE(0x1403712e0, leaf_ey::Keyed_Text_Via_Table);
REIMPL_REPLACE(0x140371330, leaf_ey::Get_Slot_Float_By_Id);
REIMPL_REPLACE(0x140371370, leaf_ey::Get_Slot_Text_By_Id);
REIMPL_REPLACE(0x140371490, leaf_ey::Get_Slot_U32_2498_By_Id);
REIMPL_REPLACE(0x1403714d0, leaf_ey::Get_Slot_I32_2494_By_Id);
REIMPL_REPLACE(0x140371550, leaf_ey::Get_Slot_U32_2490_By_Id);
REIMPL_REPLACE(0x140371730, leaf_ey::Copy_Slot_Text_By_Id);
REIMPL_REPLACE(0x1403717c0, leaf_ey::Get_Slot_I32_2500_By_Id);
REIMPL_REPLACE(0x140371a90, leaf_ey::Copy_Indexed_Text_Clamped);
