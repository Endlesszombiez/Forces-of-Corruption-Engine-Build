#pragma once
// ChatEventClass (RTTI name): event type 16, a chat message from a player.
// EventClass (0x28 bytes) + std::wstring text (0x20 bytes) + a flag byte
// (0x50 bytes).
#include <cstddef>
#include <cstdint>
#include <string>

#include "game/events/event.hpp"

class ChatEventClass : public EventClass {
public:
    static constexpr std::uintptr_t kVTable = 0x14086bb18;
    static constexpr std::int32_t kEventType = 16;

    // Inlined into the factory in the original.
    ChatEventClass();
    // Slot 2: scalar deleting destructor (0x14044d210), own.
    ~ChatEventClass() override;

    void Execute() override;                          // slot 4 (0x14044d340)
    bool Pack(BitStreamClass* stream) override;       // slot 5 (0x14044d2d0)
    bool Unpack(BitStreamClass* stream) override;     // slot 6 (0x14044d260)
    // Slot 8: folded "return true" (0x14017dc70), declared inline.
    bool Unknown_Slot_8() override { return true; }

    std::wstring Text;      // +0x28 the message text
    bool Restricted;        // +0x48 when set, the event is delivered only if the sender relation check passes
};

static_assert(sizeof(ChatEventClass) == 0x50);
static_assert(offsetof(ChatEventClass, Text) == 0x28);
static_assert(offsetof(ChatEventClass, Restricted) == 0x48);

namespace events {
// EventFactoryClass<ChatEventClass, 16>: slot 0 creates the event, slot 1
// returns the type.
EventClass* Create_Chat_Event();
// Get_type 0x14007c040 is a folded constant stub shared by several events.
inline std::int32_t Chat_Event_Type() { return ChatEventClass::kEventType; }
}  // namespace events
