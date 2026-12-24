#pragma once
// SetGUIIndexEventClass (RTTI name): event type 56, parent ScheduledEventClass.
#include <cstddef>
#include <cstdint>

#include "game/events/event.hpp"

class SetGUIIndexEventClass : public ScheduledEventClass {
public:
    static constexpr std::uintptr_t kVTable = 0x1408a3dd0;
    static constexpr std::int32_t kEventType = 56;

    // Inlined into the factory in the original.
    SetGUIIndexEventClass();

    // Slot 4 (0x1405b12a0): updates galactic GUI data.
    void Execute() override;
    // Slots 5/6 (0x1405b1230 / 0x1405b11a0): Pack/Unpack recovered in the .cpp.
    bool Pack(BitStreamClass* stream) override;
    bool Unpack(BitStreamClass* stream) override;

    std::int32_t Unknown_0x48;  // packed, 32 bits; factory sets -1
    std::int32_t Unknown_0x4c;  // packed, 12 bits; factory sets -1
};

static_assert(sizeof(SetGUIIndexEventClass) == 0x50);
static_assert(offsetof(SetGUIIndexEventClass, Unknown_0x48) == 0x48);
static_assert(offsetof(SetGUIIndexEventClass, Unknown_0x4c) == 0x4c);

namespace events {
// EventFactoryClass<SetGUIIndexEventClass, 56>: slot 0 (0x1405b1120) creates
// the event; slot 1 (0x14017d2b0, folded) returns the type.
EventClass* Create_Set_GUI_Index_Event();
std::int32_t Set_GUI_Index_Event_Type();
}  // namespace events
