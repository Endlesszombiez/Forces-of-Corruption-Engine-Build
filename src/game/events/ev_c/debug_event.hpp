#pragma once
// DebugEventClass (RTTI name): event type 11, parent ScheduledEventClass.
// Its message is a std::string at +0x48 (factory writes size 0 and capacity 15).
#include <cstddef>
#include <cstdint>
#include <string>

#include "game/events/event.hpp"

class DebugEventClass : public ScheduledEventClass {
public:
    static constexpr std::uintptr_t kVTable = 0x140875f88;
    static constexpr std::int32_t kEventType = 11;

    // Complete native construction is shared by the factory and placement entry.
    DebugEventClass();
    // Scalar deleting destructor (slot 2, 0x1404ad130): destroys the message.
    ~DebugEventClass() override;

    // Slot 4 (0x1404ad280): hands the message to the owned console debug callback.
    void Execute() override;
    // Slots 5/6 (0x1404ad230 / 0x1404ad1d0): Pack/Unpack recovered in the .cpp.
    bool Pack(BitStreamClass* stream) override;
    bool Unpack(BitStreamClass* stream) override;

    std::string Text;  // +0x48, the debug message
};

static_assert(sizeof(DebugEventClass) == 0x68);
static_assert(offsetof(DebugEventClass, Text) == 0x48);

namespace events {
// EventFactoryClass<DebugEventClass, 11>: slot 0 (0x1404ad090) creates the
// event; slot 1 (0x1401eaa70, folded) returns the type.
EventClass* Create_Debug_Event();
std::int32_t Debug_Event_Type();
}  // namespace events
