#pragma once
// TacticalSuperWeaponEventClass (RTTI name): event type 38, parent
// ScheduledEventClass.
#include <cstddef>
#include <cstdint>

#include "game/events/event.hpp"

class TacticalSuperWeaponEventClass : public ScheduledEventClass {
public:
    static constexpr std::uintptr_t kVTable = 0x1408a65f8;
    static constexpr std::int32_t kEventType = 38;

    // Inlined into the factory in the original.
    TacticalSuperWeaponEventClass();

    // Slot 4 (0x1405d6cd0): not recovered, forwards to the original.
    void Execute() override;
    // Slots 5/6 (0x1405d6c60 / 0x1405d6bd0): Pack/Unpack recovered in the .cpp.
    bool Pack(BitStreamClass* stream) override;
    bool Unpack(BitStreamClass* stream) override;

    std::int32_t Unknown_0x48;  // packed, 32 bits; factory sets 0x3fffff
    std::int32_t Unknown_0x4c;  // packed, 2 bits; mode 1 or 2 in Execute; factory zeroes it
};

static_assert(sizeof(TacticalSuperWeaponEventClass) == 0x50);
static_assert(offsetof(TacticalSuperWeaponEventClass, Unknown_0x48) == 0x48);
static_assert(offsetof(TacticalSuperWeaponEventClass, Unknown_0x4c) == 0x4c);

namespace events {
// EventFactoryClass<TacticalSuperWeaponEventClass, 38>: slot 0 (0x1405d6b40)
// creates the event; slot 1 (0x1405d6b90) returns the type.
EventClass* Create_Tactical_Super_Weapon_Event();
std::int32_t Tactical_Super_Weapon_Event_Type();
}  // namespace events
