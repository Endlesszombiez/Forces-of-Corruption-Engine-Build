#pragma once
// TauntEventClass (RTTI name): event type 50, a player taunt. EventClass
// (0x28 bytes) plus one 32-bit taunt id (0x30 bytes).
#include <cstddef>
#include <cstdint>

#include "game/events/event.hpp"

class TauntEventClass : public EventClass {
public:
    static constexpr std::uintptr_t kVTable = 0x1408792a0;
    static constexpr std::int32_t kEventType = 50;

    // Inlined into the factory in the original; the taunt id is not set there.
    TauntEventClass();
    // Slot 2: folded deleting destructor (0x1404c1ee0, shared), declared with
    // no body; the members are plain data.
    ~TauntEventClass() override = default;

    void Execute() override;                       // slot 4 (0x1404d6b50)
    bool Pack(BitStreamClass* stream) override;    // slot 5 (0x1404d6af0)
    bool Unpack(BitStreamClass* stream) override;  // slot 6 (0x1404d6a90)
    // Slot 8: folded "return true" (0x14017dc70), declared inline.
    bool Unknown_Slot_8() override { return true; }

    std::int32_t Taunt_ID;   // +0x28 32 bits in the stream
};

static_assert(sizeof(TauntEventClass) == 0x30);
static_assert(offsetof(TauntEventClass, Taunt_ID) == 0x28);

namespace events {
EventClass* Create_Taunt_Event();
std::int32_t Taunt_Event_Type();
}  // namespace events
