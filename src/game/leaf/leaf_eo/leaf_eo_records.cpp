#include "game/ui/command_bar_runtime.hpp"
// Leaf group eo: name record routines. The owner keeps two 0x28-byte records
// at +0x178 (a game string at +0 followed by two dwords at +0x20 and +0x24), a
// count at +0x1c8, an index at +0x1cc and a flag at +0x1d0. Original names are
// unknown; the names describe what each routine does.

#include "core/hook.hpp"

#include <cstddef>
#include <cstdint>

#include "game/leaf/leaf_co/leaf_api_co.hpp"
#include "game/statics/static_templates.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_aaj/leaf_api_aaj.hpp"

namespace leaf_eo {
namespace {

struct NameRecord {
    statics::GameString Name_00;
    std::int32_t A_20;
    std::int32_t B_24;
};
static_assert(sizeof(NameRecord) == 0x28);
static_assert(offsetof(NameRecord, A_20) == 0x20);
static_assert(offsetof(NameRecord, B_24) == 0x24);

struct NameRecordOwner {
    std::uint8_t Unknown00[0x178];
    NameRecord Records_178[2];
    std::int32_t Count_1c8;
    std::int32_t Index_1cc;
    std::uint8_t Armed_1d0;
    std::uint8_t Unknown1d1[0x1d4 - 0x1d1];
    float Float_1d4;
    float Float_1d8;
    float Float_1dc;
};
static_assert(offsetof(NameRecordOwner, Records_178) == 0x178);
static_assert(offsetof(NameRecordOwner, Count_1c8) == 0x1c8);
static_assert(offsetof(NameRecordOwner, Index_1cc) == 0x1cc);
static_assert(offsetof(NameRecordOwner, Armed_1d0) == 0x1d0);
static_assert(offsetof(NameRecordOwner, Float_1d4) == 0x1d4);
static_assert(offsetof(NameRecordOwner, Float_1d8) == 0x1d8);
static_assert(offsetof(NameRecordOwner, Float_1dc) == 0x1dc);

// Global object at 0x140b27f60 that the dispatch routines act on.
constexpr std::uintptr_t kDispatchObject = 0x140b27f60;

// ---- 0x140447000 -----------------------------------------------------------
// Original name unknown. When armed (+0x1d0) and the count is 2, takes the
// record selected by the index at +0x1cc. Its A value (+0x20) of zero selects
// the named action with flag 1, value 0.5 and flags 3; a non-zero A value calls
// 0x1402f55a0 with (name, A, B, 0, 1, 0) instead. The name is the record's game
// string.
void Dispatch_Armed_Record(void* self_void) {
    auto* self = static_cast<NameRecordOwner*>(self_void);
    if (self->Armed_1d0 == 0 || self->Count_1c8 != 2) {
        return;
    }
    NameRecord& record = self->Records_178[self->Index_1cc];
    const char* name = record.Name_00.c_str();
    if (record.A_20 == 0) {
        // 0.5f is the float constant at 0x1408007c0 (0x3f000000).
        leaf::Dispatch_Named_Action_CO(engine::ui::Command_Bar(), name, std::uint8_t{1}, 0.5f, 3u,
                                       nullptr);
    } else {
        leaf::Flash_Command_Component_AAJ(engine::ui::Command_Bar(), name, record.A_20,
                           static_cast<std::uint32_t>(record.B_24), nullptr, std::uint8_t{1},
                           std::uint8_t{0});
    }
}

// ---- 0x140446180 -----------------------------------------------------------
// Original name unknown. While the count is below 2 and the source string is not
// empty, copies the source string into the record at the count and stores the two
// dwords there (the copy is skipped when the record's string is the source itself).
// Then the count is incremented, and reaching 2 dispatches the record (0x140447000).
void Append_Name_Record(void* self_void, const statics::GameString* text, std::int32_t a, std::int32_t b) {
    auto* self = static_cast<NameRecordOwner*>(self_void);
    if (self->Count_1c8 >= 2 || text->Size == 0) {
        return;
    }
    NameRecord& slot = self->Records_178[self->Count_1c8];
    if (static_cast<const void*>(&slot) != static_cast<const void*>(text)) {
        // string::assign(data, size) of the record's game string (0x140022730).
        leaf::Assign_String_TA(static_cast<void*>(&slot.Name_00), text->c_str(), text->Size);
    }
    slot.A_20 = a;
    slot.B_24 = b;
    self->Count_1c8 += 1;
    if (self->Count_1c8 == 2) {
        Dispatch_Armed_Record(self);
    }
}

// ---- 0x140447170 -----------------------------------------------------------
// Original name unknown. Returns the sub-object at +0x90 when the flag is set and
// the sub-object at +0xa8 otherwise. The sizes of the sub-objects are not known;
// only their addresses are used.
struct SubRecordHolder {
    std::uint8_t Unknown00[0x90];
    std::uint8_t Sub_90[0xa8 - 0x90];
    std::uint8_t Sub_a8[0x18];
};
static_assert(offsetof(SubRecordHolder, Sub_90) == 0x90);
static_assert(offsetof(SubRecordHolder, Sub_a8) == 0xa8);

void* Select_Sub_Record(void* self_void, std::uint8_t flag) {
    auto* self = static_cast<SubRecordHolder*>(self_void);
    if (flag != 0) {
        return self->Sub_90;
    }
    return self->Sub_a8;
}

// ---- 0x14044aea0 -----------------------------------------------------------
// Original name unknown. Clears the count and index (one qword store of zero),
// stores the first float argument at +0x1d8, the second at +0x1d4 and +0x1dc, and
// sets the flag at +0x1d0.
void Reset_Float_Pair_And_Arm(void* self_void, float first, float second) {
    auto* self = static_cast<NameRecordOwner*>(self_void);
    self->Count_1c8 = 0;
    self->Index_1cc = 0;
    self->Float_1d8 = first;
    self->Float_1d4 = second;
    self->Float_1dc = second;
    self->Armed_1d0 = 1;
}

}  // namespace

}  // namespace leaf_eo

REIMPL_REPLACE(0x140446180, leaf_eo::Append_Name_Record);
REIMPL_REPLACE(0x140447000, leaf_eo::Dispatch_Armed_Record);
REIMPL_REPLACE(0x140447170, leaf_eo::Select_Sub_Record);
REIMPL_REPLACE(0x14044aea0, leaf_eo::Reset_Float_Pair_And_Arm);
