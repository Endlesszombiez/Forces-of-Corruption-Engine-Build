// Leaf group dh: pending command record. Called by leaf_dd through
// reimpl::call, so both routines are exported as leaf:: (see leaf_api_dh.hpp).
// Original names are unknown; the names describe behavior.

#include "core/hook.hpp"

#include <cstddef>
#include <cstdint>
#include <xmmintrin.h>

#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_dh/leaf_api_dh.hpp"
#include "game/leaf/leaf_os/leaf_api_os.hpp"
#include "game/leaf/leaf_sx/leaf_api_sx.hpp"
#include "game/leaf/leaf_yf/leaf_api_yf.hpp"

namespace leaf {
namespace {

// Pending command: id at +0x24c (-1 means none), mode +0x250, aux +0x254,
// time +0x258 and scale +0x25c.
struct PendingCommand {
    std::uint8_t Unknown00[0x24c];
    std::int32_t Id24c;
    std::int32_t Mode250;
    std::int32_t Aux254;
    float Time258;
    float Scale25c;
};
static_assert(offsetof(PendingCommand, Id24c) == 0x24c);
static_assert(offsetof(PendingCommand, Mode250) == 0x250);
static_assert(offsetof(PendingCommand, Aux254) == 0x254);
static_assert(offsetof(PendingCommand, Time258) == 0x258);
static_assert(offsetof(PendingCommand, Scale25c) == 0x25c);

// 0x30-byte record filled by 0x140395590 (initialized by Init_Record30_Default).
struct PendingSource {
    std::uint64_t Unknown00;
    std::uint32_t Unknown08;
    std::int32_t Id0c;
    std::int32_t Mode10;
    std::int32_t Aux14;
    float Time18;
    float Scale1c;
    std::uint8_t Unknown20[0x10];
};
static_assert(sizeof(PendingSource) == 0x30);
static_assert(offsetof(PendingSource, Id0c) == 0x0c);
static_assert(offsetof(PendingSource, Scale1c) == 0x1c);

}  // namespace

// 0x140557c20. When target is non-null: if the pending id is not -1, calls
// 0x1403a92f0(target, id, aux, mode == 1, 0.0f, scale, (int)time, 0, 0, 0).
// The pending id is then reset to -1 (the reset also happens when there was no
// call).
void Flush_Pending_Command_To_Target(void* self, void* target) {
    if (target == nullptr) {
        return;
    }
    auto* pending = static_cast<PendingCommand*>(self);
    if (pending->Id24c != -1) {
        const std::int32_t time = _mm_cvttss_si32(_mm_set_ss(pending->Time258));
        leaf::Change_Object_Animation_YF(target, pending->Id24c, pending->Aux254, pending->Mode250 == 1,
                           0.0f, pending->Scale25c, time, std::uint32_t{0}, std::uint8_t{0},
                           std::uint8_t{0});
    }
    pending->Id24c = -1;
}

// 0x1405591b0. When source is non-null, reads a record from source through
// 0x140395590 and copies its id, mode, aux, time and scale into the pending
// command. The record is initialized with Init_Record30_Default and released
// with 0x140278e80.
void Load_Pending_From_Source(void* self, void* source) {
    if (source == nullptr) {
        return;
    }
    PendingSource record{};
    Init_Record30_Default(&record);
    leaf::Copy_Animation_Request_SX(source, static_cast<void*>(&record));
    auto* pending = static_cast<PendingCommand*>(self);
    pending->Id24c = record.Id0c;
    pending->Mode250 = record.Mode10;
    pending->Aux254 = record.Aux14;
    pending->Time258 = record.Time18;
    pending->Scale25c = record.Scale1c;
    leaf::Reset_Animation_Request_OS(static_cast<void*>(&record));
}

}  // namespace leaf

REIMPL_REPLACE(0x140557c20, leaf::Flush_Pending_Command_To_Target);
REIMPL_REPLACE(0x1405591b0, leaf::Load_Pending_From_Source);
