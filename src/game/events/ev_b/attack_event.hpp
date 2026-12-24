#pragma once
// AttackEventClass (RTTI name): event type 6, an attack order on a list of
// target object ids. Fields follow the factory (0x258 bytes): a target id and
// a second id at +0x48/+0x4c, three flags at +0x50..+0x52, a fixed array of
// 32-bit target ids at +0x54 and the count at +0x250.
#include <cstddef>
#include <cstdint>

#include "game/events/event.hpp"

class AttackEventClass : public ScheduledEventClass {
public:
    static constexpr std::uintptr_t kVTable = 0x140866c90;
    static constexpr std::int32_t kEventType = 6;
    static constexpr std::int32_t kMaxTargets = 0x7f;

    // Inlined into the factory in the original.
    AttackEventClass();

    // Native compiler table retains the complete ScheduledEvent/owned-target lifetime.
    // Slot 4 (0x1403af790): complete native attack event dispatcher.
    void Execute() override;
    // Slot 5 (0x1403af670) and slot 6 (0x1403af550): native bitstream codec.
    // Pack: 32-bit +0x48, 32-bit +0x4c, 1-bit +0x50, +0x51, +0x52, 32-bit
    // count +0x250, then count 32-bit target ids.
    bool Pack(BitStreamClass* stream) override;
    bool Unpack(BitStreamClass* stream) override;

    std::int32_t Target_ID;          // +0x48 (32 bits packed); object id looked up by Execute
    std::int32_t Target_Param;       // +0x4c (32 bits packed); passed on by Execute
    bool Flag_0x50;                  // +0x50 (1 bit packed)
    bool Flag_0x51;                  // +0x51 (1 bit packed)
    bool Flag_0x52;                  // +0x52 (1 bit packed); passed to 0x14038d730
    std::uint8_t Unknown_0x53;       // +0x53 padding (not written by the factory)
    std::int32_t Target_List[kMaxTargets];  // +0x54 target object ids (up to +0x250)
    std::int32_t Target_Count;       // +0x250
};

static_assert(sizeof(AttackEventClass) == 0x258);
static_assert(offsetof(AttackEventClass, Target_ID) == 0x48);
static_assert(offsetof(AttackEventClass, Flag_0x50) == 0x50);
static_assert(offsetof(AttackEventClass, Flag_0x52) == 0x52);
static_assert(offsetof(AttackEventClass, Target_List) == 0x54);
static_assert(offsetof(AttackEventClass, Target_Count) == 0x250);

namespace events {
// Placement construction preserves untouched command-list/padding bytes.
void* Construct_Attack_Event(void* self);
// Factory 0x1403af460 creates the event; the type getter 0x14018cee0 is the
// shared folded stub (not registered).
EventClass* Create_Attack_Event();
std::int32_t Attack_Event_Type();
}  // namespace events
