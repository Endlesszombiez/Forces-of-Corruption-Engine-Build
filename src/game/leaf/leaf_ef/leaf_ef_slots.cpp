#include "game/modes/manager.hpp"
#include "game/simulation/frame_synchronizer.hpp"
// Leaf group ef: sequence slot routines. Original names are unknown; the names
// describe what each routine does. A slot is a 0x20-byte record that counts
// down a number of steps (Remaining10) and advances an offset (Offset14) by a
// step (Step18). Id1c holds an object id; 0x3fffff means no object.

#include "core/hook.hpp"

#include <cstddef>
#include <cstdint>

#include "game/events/ev_d/object_lookup_access.hpp"

namespace leaf_ef {
namespace {

constexpr std::int32_t kNoObjectId = 0x3fffff;

struct SequenceSlot {
    std::uint8_t Unknown00[0x8];
    std::int32_t Base08;       // global base value (0 when the global is unset)
    std::int32_t Start0C;      // base plus the scaled first argument
    std::int32_t Remaining10;  // steps left
    std::int32_t Offset14;     // running offset
    std::int32_t Step18;       // scaled second argument, added per step
    std::int32_t Id1c;         // object id (0x3fffff = none)
};
static_assert(sizeof(SequenceSlot) == 0x20);
static_assert(offsetof(SequenceSlot, Base08) == 0x8);
static_assert(offsetof(SequenceSlot, Start0C) == 0xc);
static_assert(offsetof(SequenceSlot, Remaining10) == 0x10);
static_assert(offsetof(SequenceSlot, Offset14) == 0x14);
static_assert(offsetof(SequenceSlot, Step18) == 0x18);
static_assert(offsetof(SequenceSlot, Id1c) == 0x1c);

// Source whose dword at +0x50 becomes the slot's object id.
struct SlotSource {
    std::uint8_t Unknown00[0x50];
    std::int32_t Id50;
};
static_assert(offsetof(SlotSource, Id50) == 0x50);

// Global sequence state at 0x140b15418 (a pointer to this object).
struct SequenceGlobal {
    std::uint8_t Unknown00[0x10];
    std::int32_t Value10;  // base value used by the slot routines
    std::uint8_t Unknown14[0x4];
    void* Registry18;      // object registry searched by id
};
static_assert(offsetof(SequenceGlobal, Value10) == 0x10);
static_assert(offsetof(SequenceGlobal, Registry18) == 0x18);

// Base value from the global, or 0 when the global pointer is null.
std::int32_t Global_Base_Value() {
    const SequenceGlobal* global = *engine::modes::Manager_Field<SequenceGlobal*,0x38>();
    return global != nullptr ? global->Value10 : 0;
}

// Original name unknown. Clears the slot: the id becomes 0x3fffff, the
// step count and offset become zero (the original zeroes the qword at +0x10)
// and the step at +0x18 becomes zero.
void Reset_Sequence_Slot(void* self_void) {
    auto* self = static_cast<SequenceSlot*>(self_void);
    self->Id1c = kNoObjectId;
    self->Remaining10 = 0;
    self->Offset14 = 0;
    self->Step18 = 0;
}

// Original name unknown. Returns null when the id is 0x3fffff; otherwise looks
// the id up in the registry at global+0x18 through 0x1402aca60 (recovered as
// collision::Find_Object_By_Id). A null global is not checked, as in the
// original.
void* Get_Sequence_Slot_Object(void* self_void) {
    auto* self = static_cast<SequenceSlot*>(self_void);
    if (self->Id1c == kNoObjectId) {
        return nullptr;
    }
    const SequenceGlobal* global = *engine::modes::Manager_Field<SequenceGlobal*,0x38>();
    return collision::Find_Object_By_Id(global->Registry18, static_cast<std::uint32_t>(self->Id1c));
}

// Original name unknown. Takes one step: decrements the count; while it is
// still positive the offset advances by the step, otherwise the slot is
// cleared (id 0x3fffff, count and offset zero).
void Advance_Sequence_Slot(void* self_void) {
    auto* self = static_cast<SequenceSlot*>(self_void);
    self->Remaining10 -= 1;
    if (self->Remaining10 > 0) {
        self->Offset14 += self->Step18;
        return;
    }
    self->Id1c = kNoObjectId;
    self->Remaining10 = 0;
    self->Offset14 = 0;
}

// Original name unknown. Starts the slot. The base is the global value (0 if
// the global is unset). Start = base + (float)value * scale_a + 0.5 truncated;
// the step is the same scaling of scale_b (truncated, with +0.5); the count is
// count - 1, clamped at zero; the id is the dword at +0x50 of the source. The
// value in the global is an int32 (read at run time), and both scale factors
// are float arguments. The 0.5 constants are read from .rdata at 0x1408007c0.
void Start_Sequence_Slot(void* self_void, const void* source_void, float scale_a, std::int32_t count,
                         float scale_b) {
    auto* self = static_cast<SequenceSlot*>(self_void);
    const auto* source = static_cast<const SlotSource*>(source_void);
    const std::int32_t base = Global_Base_Value();
    const float global_value = static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>());

    self->Base08 = base;
    self->Start0C = static_cast<std::int32_t>(static_cast<std::int64_t>(global_value * scale_a + 0.5f)) + base;

    std::int32_t remaining = count - 1;
    if (remaining < 0) {
        remaining = 0;
    }
    self->Remaining10 = remaining;

    const std::int32_t step = static_cast<std::int32_t>(static_cast<std::int64_t>(global_value * scale_b + 0.5f));
    self->Step18 = step;
    self->Offset14 = step + base;
    self->Id1c = source->Id50;
}

// Original name unknown. True when the remaining count is positive and the
// unsigned offset at +0x14 is not above the global base value (0 when the
// global is unset).
bool Sequence_Slot_Offset_Reached(void* self_void) {
    auto* self = static_cast<SequenceSlot*>(self_void);
    if (self->Remaining10 <= 0) {
        return false;
    }
    const auto base = static_cast<std::uint32_t>(Global_Base_Value());
    return static_cast<std::uint32_t>(self->Offset14) <= base;
}

}  // namespace

}  // namespace leaf_ef

REIMPL_REPLACE(0x1404914a0, leaf_ef::Reset_Sequence_Slot);
REIMPL_REPLACE(0x1404914c0, leaf_ef::Get_Sequence_Slot_Object);
REIMPL_REPLACE(0x140491750, leaf_ef::Advance_Sequence_Slot);
REIMPL_REPLACE(0x140491770, leaf_ef::Start_Sequence_Slot);
REIMPL_REPLACE(0x140491aa0, leaf_ef::Sequence_Slot_Offset_Reached);
