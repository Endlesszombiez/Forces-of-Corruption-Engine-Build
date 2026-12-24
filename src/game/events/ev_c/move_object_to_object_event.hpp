#pragma once
// MoveObjectToObjectEventClass (RTTI name): event type 3, parent
// ScheduledEventClass. No fields initialized by the factory.
#include <cstddef>
#include <cstdint>

#include "game/events/event.hpp"

class MoveObjectToObjectEventClass : public ScheduledEventClass {
public:
    static constexpr std::uintptr_t kVTable = 0x140866c18;
    static constexpr std::int32_t kEventType = 3;

    // Inlined into the factory in the original.
    static void* operator new(std::size_t);
    static void operator delete(void*) noexcept;
    MoveObjectToObjectEventClass();

    // Slot 4 (0x1403af410): looks up the object with id Unknown_0x48 and
    // passes it with the id in Unknown_0x4c to 0x14039f580.
    void Execute() override;
    // Slots 5/6 (0x1403af3a0 / 0x1403af310): body in the .cpp, registered by the ev_a class at the same address.
    bool Pack(BitStreamClass* stream) override;
    bool Unpack(BitStreamClass* stream) override;

    std::int32_t Unknown_0x48;  // object id, packed as 32 bits
    std::int32_t Unknown_0x4c;  // second id, packed as 32 bits
};

static_assert(sizeof(MoveObjectToObjectEventClass) == 0x50);
static_assert(offsetof(MoveObjectToObjectEventClass, Unknown_0x48) == 0x48);
static_assert(offsetof(MoveObjectToObjectEventClass, Unknown_0x4c) == 0x4c);

namespace events {
// EventFactoryClass<MoveObjectToObjectEventClass, 3>: slot 0 (0x1403af250)
// creates the event; slot 1 (0x14018ced0, folded) returns the type.
void* Construct_Move_Object_To_Object_Event(void*);
EventClass* Create_Move_Object_To_Object_Event();
std::int32_t Move_Object_To_Object_Event_Type();
}  // namespace events
