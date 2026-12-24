#pragma once
// GalacticSellEventClass (RTTI name): event type 46. The one field is a target
// id at +0x48 that defaults to 0x3fffff (no target); Pack writes it only when
// it is not that value (size 0x50).
#include <cstddef>
#include <cstdint>

#include "game/events/event.hpp"

class GalacticSellEventClass : public ScheduledEventClass {
public:
    static constexpr std::uintptr_t kVTable = 0x140890f70;
    static constexpr std::int32_t kEventType = 46;
    static constexpr std::int32_t kNoTarget = 0x3fffff;

    // Inlined into the factory in the original.
    GalacticSellEventClass();

    // Slot 2 is the shared folded deleting destructor 0x1403af2c0: no own dtor.
    // Slots 4/5/6 (0x1405327a0, 0x140532740, 0x1405326c0): forwarded.
    void Execute() override;
    // Pack: 32-bit +0x48 when it is not kNoTarget.
    bool Pack(BitStreamClass* stream) override;
    bool Unpack(BitStreamClass* stream) override;

    std::int32_t Target_ID;   // +0x48 (32 bits packed when not kNoTarget)
};

static_assert(sizeof(GalacticSellEventClass) == 0x50);
static_assert(offsetof(GalacticSellEventClass, Target_ID) == 0x48);

namespace events {
// Factory 0x140532630; type getter 0x140532680 (own, registered in the .cpp).
EventClass* Create_Galactic_Sell_Event();
std::int32_t Galactic_Sell_Event_Type();
}  // namespace events
