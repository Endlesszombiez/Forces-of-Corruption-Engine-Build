#pragma once
// SaveGameEventClass (RTTI name): event type 36, parent ScheduledEventClass.
// The wide string at +0x50 is passed by address to a callback whose address is
// the global at 0x140b313d8, together with the int at +0x48.
#include <cstddef>
#include <cstdint>
#include <string>

#include "game/events/event.hpp"

class SaveGameEventClass : public ScheduledEventClass {
public:
    static constexpr std::uintptr_t kVTable = 0x140875390;
    static constexpr std::int32_t kEventType = 36;

    // Inlined into the factory in the original.
    SaveGameEventClass();
    // Scalar deleting destructor (slot 2, 0x14048fad0).
    ~SaveGameEventClass() override;

    // Slot 4 (0x14048fc00): calls the callback at 0x140b313d8 with the id and the name.
    void Execute() override;
    // Slots 5/6 (0x14048fb90 / 0x14048fb20): Pack/Unpack recovered in the .cpp.
    bool Pack(BitStreamClass* stream) override;
    bool Unpack(BitStreamClass* stream) override;

    std::int32_t Unknown_0x48;  // the id passed to the callback; factory sets -1
    std::int32_t Unknown_0x4c;  // not initialized by the factory
    std::wstring Name;          // +0x50, wide string (small-string capacity 7)
};

static_assert(sizeof(SaveGameEventClass) == 0x70);
static_assert(offsetof(SaveGameEventClass, Unknown_0x48) == 0x48);
static_assert(offsetof(SaveGameEventClass, Name) == 0x50);

namespace events {
// EventFactoryClass<SaveGameEventClass, 36>: slot 0 (0x14048fa20) creates the
// event; slot 1 (0x14017d2e0, folded) returns the type.
EventClass* Create_Save_Game_Event();
std::int32_t Save_Game_Event_Type();
}  // namespace events
