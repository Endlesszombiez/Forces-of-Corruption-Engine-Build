#pragma once
// TacticalSellEventClass (RTTI name): event type 34, selling a tactical
// object of the sending player.
#include <cstddef>
#include <cstdint>

#include "game/events/event.hpp"

class TacticalSellEventClass : public ScheduledEventClass {
public:
    static constexpr std::uintptr_t kVTable = 0x1408b56e8;
    static constexpr std::int32_t kEventType = 34;

    // Inlined into the factory in the original.
    TacticalSellEventClass();
    // Slot 2: folded deleting destructor (0x1403af2c0, shared), declared with
    // no body; the members are plain data.
    ~TacticalSellEventClass() override = default;

    void Execute() override;                       // slot 4 (0x140689920)
    bool Pack(BitStreamClass* stream) override;    // slot 5 (0x1406898c0)
    bool Unpack(BitStreamClass* stream) override;  // slot 6 (0x140689840)

    std::int32_t Object_ID;   // +0x48 the object, 0x3fffff when none (32 bits)
};

static_assert(sizeof(TacticalSellEventClass) == 0x50);
static_assert(offsetof(TacticalSellEventClass, Object_ID) == 0x48);

namespace events {
EventClass* Create_Tactical_Sell_Event();
std::int32_t Tactical_Sell_Event_Type();
}  // namespace events
