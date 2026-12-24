// Leaf group hj: small original routines called from one or two places each.
// Original names are unknown for all of them; the names describe what each
// routine does. Routines that could not be reproduced exactly are listed in
// the group report, not written here.

#include "core/hook.hpp"
#include "game/statics/static_templates.hpp"

#include <cstddef>
#include <cstdint>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_uu/leaf_api_uu.hpp"
#include "game/leaf/leaf_cw/leaf_api_cw.hpp"

// Recovered routines in other leaf groups that this group calls directly.
namespace leaf {
void Set_Lobby_Record_Color_CW(void* self, std::uint64_t identity, std::int32_t requested);  // 0x140078840 (leaf_cw)
void Set_Lobby_Record_Key_CW(void* self, std::uint64_t identity, std::int32_t requested);   // 0x140078970 (leaf_cw)
void Update_Sum_Of_Spans_Div_472(void* object);                                             // 0x14006deb0 (leaf_i)
}  // namespace leaf

namespace {

// Owner of two spans of 0x1d8-byte records: the record span at +0x2d0..+0x2d8
// and the enable byte at +0x344. Original name unknown.
struct Record_Span_HJ {
    std::uint8_t Pad_0[0x60];
    std::uint32_t Flags_60;
    std::uint8_t Pad_64[4];
    std::uint64_t Identity_68;
    std::uint8_t Pad_70[0x24];
    std::int32_t Value_94;
    std::uint8_t Pad_98[8];
    std::int32_t Id_a0;
    std::uint8_t Pad_a4[0x134];
};
static_assert(sizeof(Record_Span_HJ) == 0x1d8);
static_assert(offsetof(Record_Span_HJ, Flags_60) == 0x60);
static_assert(offsetof(Record_Span_HJ, Identity_68) == 0x68);
static_assert(offsetof(Record_Span_HJ, Value_94) == 0x94);
static_assert(offsetof(Record_Span_HJ, Id_a0) == 0xa0);

struct Record_Owner_HJ {
    std::uint8_t Pad_0[0x2d0];
    Record_Span_HJ* Begin_2d0;
    Record_Span_HJ* End_2d8;
    std::uint8_t Pad_2e0[0x64];
    std::uint8_t Enabled_344;
};
static_assert(offsetof(Record_Owner_HJ, Begin_2d0) == 0x2d0);
static_assert(offsetof(Record_Owner_HJ, End_2d8) == 0x2d8);
static_assert(offsetof(Record_Owner_HJ, Enabled_344) == 0x344);

// Number of records in the span: the signed (end - begin) / 0x1d8 that the
// original computes with a 128-bit magic multiply (exact truncation).
std::int64_t Record_Count_HJ(const Record_Owner_HJ* owner) {
    const auto bytes = static_cast<std::int64_t>(reinterpret_cast<std::uintptr_t>(owner->End_2d8) -
                                                 reinterpret_cast<std::uintptr_t>(owner->Begin_2d0));
    return bytes / 0x1d8;
}

// The first record whose id at +0xa0 equals id, or null.
Record_Span_HJ* Find_Record_By_Id_HJ(const Record_Owner_HJ* owner, std::int32_t id) {
    const std::int64_t count = Record_Count_HJ(owner);
    Record_Span_HJ* record = owner->Begin_2d0;
    for (std::int64_t index = 0; index < count; ++index, ++record) {
        if (record->Id_a0 == id) {
            return record;
        }
    }
    return nullptr;
}

// Non-enabled path shared by the three routines below: an empty temporary
// std::string (SSO, size 0, capacity 15) is passed to 0x140078040 with the
// mode and the sign-extended value, then released with the game's tidy when
// its capacity is above 15.
void Call_With_Temporary_Text_HJ(void* self, std::int32_t mode, std::int32_t value) {
    statics::GameString text{};
    text.Size = 0;
    text.Capacity = 0xf;
    leaf::Send_Steam_Chat_UU(self, mode, static_cast<std::int64_t>(value), &text);
    statics::Tidy_Game_String(&text);
}

// ---- 0x14006e530 -----------------------------------------------------------
// Original name unknown. Disabled owner: Call_With_Temporary_Text (mode 6).
// Enabled owner: finds the record whose id matches and tail-calls
// 0x140078840 with the record's identity and the value. Nothing happens when
// no record matches.
void Set_Record_Color_By_Id_HJ(void* self, std::int32_t id, std::int32_t value) {
    auto* owner = static_cast<Record_Owner_HJ*>(self);
    if (owner->Enabled_344 == 0) {
        Call_With_Temporary_Text_HJ(self, 6, value);
        return;
    }
    Record_Span_HJ* record = Find_Record_By_Id_HJ(owner, id);
    if (record == nullptr) {
        return;
    }
    leaf::Set_Lobby_Record_Color_CW(self, record->Identity_68, value);
}
REIMPL_REPLACE(0x14006e530, Set_Record_Color_By_Id_HJ);

// ---- 0x14006e630 -----------------------------------------------------------
// Original name unknown. Same as 0x14006e530 with mode 5 for the disabled
// path and 0x140078970 (key) for the enabled path.
void Set_Record_Key_By_Id_HJ(void* self, std::int32_t id, std::int32_t value) {
    auto* owner = static_cast<Record_Owner_HJ*>(self);
    if (owner->Enabled_344 == 0) {
        Call_With_Temporary_Text_HJ(self, 5, value);
        return;
    }
    Record_Span_HJ* record = Find_Record_By_Id_HJ(owner, id);
    if (record == nullptr) {
        return;
    }
    leaf::Set_Lobby_Record_Key_CW(self, record->Identity_68, value);
}
REIMPL_REPLACE(0x14006e630, Set_Record_Key_By_Id_HJ);

// ---- 0x140071ad0 -----------------------------------------------------------
// Original name unknown. Disabled owner: Call_With_Temporary_Text (mode 4).
// Enabled owner: stores the value at record +0x94 of the record with the
// matching id (when one exists). Both enabled outcomes then tail-call
// 0x14006deb0 (Update_Sum_Of_Spans_Div_472).
void Set_Record_Value_By_Id_HJ(void* self, std::int32_t id, std::int32_t value) {
    auto* owner = static_cast<Record_Owner_HJ*>(self);
    if (owner->Enabled_344 == 0) {
        Call_With_Temporary_Text_HJ(self, 4, value);
        return;
    }
    Record_Span_HJ* record = Find_Record_By_Id_HJ(owner, id);
    if (record != nullptr) {
        record->Value_94 = value;
    }
    leaf::Update_Sum_Of_Spans_Div_472(self);
}
REIMPL_REPLACE(0x140071ad0, Set_Record_Value_By_Id_HJ);

// Wide string with the MSVC std::wstring layout (inline buffer of 8 wchar_t,
// size at +0x10, capacity at +0x18).
struct Wide_Text_HJ {
    union {
        std::uint16_t Buffer[8];
        std::uint16_t* Pointer;
    };
    std::uint64_t Size;
    std::uint64_t Capacity;
};
static_assert(sizeof(Wide_Text_HJ) == 0x20);

// ---- 0x1400719f0 -----------------------------------------------------------
// Original name unknown. Searches the records of the span for one whose
// wide-string name at +0 equals the argument (same length, same code units,
// empty names match). Returns bit 3 of the dword at +0x60 of the first match,
// or false when nothing matches.
bool Find_Record_Bit3_By_Wide_Name_HJ(void* self, const Wide_Text_HJ* name) {
    auto* owner = static_cast<Record_Owner_HJ*>(self);
    const std::int64_t count = Record_Count_HJ(owner);
    const std::uint16_t* name_text = name->Capacity >= 8 ? name->Pointer : name->Buffer;
    Record_Span_HJ* record = owner->Begin_2d0;
    for (std::int64_t index = 0; index < count; ++index, ++record) {
        const auto* record_name = reinterpret_cast<const Wide_Text_HJ*>(record);
        if (record_name->Size != name->Size) {
            continue;
        }
        const std::uint16_t* record_text = record_name->Capacity >= 8 ? record_name->Pointer : record_name->Buffer;
        bool equal = true;
        for (std::uint64_t i = 0; i < name->Size; ++i) {
            if (record_text[i] != name_text[i]) {
                equal = false;
                break;
            }
        }
        if (equal) {
            return ((record->Flags_60 >> 3) & 1) != 0;
        }
    }
    return false;
}
REIMPL_REPLACE(0x1400719f0, Find_Record_Bit3_By_Wide_Name_HJ);

}  // namespace
