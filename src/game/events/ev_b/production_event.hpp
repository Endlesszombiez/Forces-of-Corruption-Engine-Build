#pragma once
// ProductionEventClass (RTTI name): event type 7 (size 0x60). Fields are not
// initialized by the factory. Packed widths: 16 bits at +0x48, 32 at +0x4c,
// 8 at +0x50, 1 at +0x54, 4 at +0x58 and 4 at +0x5c (0xf reads back as -1 at
// +0x58 and +0x5c). The original names are not known.
#include <cstddef>
#include <cstdint>

#include "game/events/event.hpp"

class ProductionEventClass : public ScheduledEventClass {
public:
    static constexpr std::uintptr_t kVTable = 0x1408901b8;
    static constexpr std::int32_t kEventType = 7;

    // Inlined into the factory in the original.
    ProductionEventClass();
    static void* operator new(std::size_t bytes);
    static void operator delete(void* object) noexcept;

    // Slot 2 is the shared folded deleting destructor 0x1403acf20: no own dtor.
    // Slots 4/5/6 execute the native scheduler and wire implementations.
    void Execute() override;
    bool Pack(BitStreamClass* stream) override;
    bool Unpack(BitStreamClass* stream) override;

    std::int32_t Field_0x48;   // 16 bits packed
    std::int32_t Field_0x4c;   // 32 bits packed
    std::int32_t Field_0x50;   // 8 bits packed
    std::uint8_t Flag_0x54;    // 1 bit packed
    std::int32_t Field_0x58;   // 4 bits packed
    std::int32_t Field_0x5c;   // 4 bits packed
};

static_assert(sizeof(ProductionEventClass) == 0x60);
static_assert(offsetof(ProductionEventClass, Field_0x48) == 0x48);
static_assert(offsetof(ProductionEventClass, Flag_0x54) == 0x54);
static_assert(offsetof(ProductionEventClass, Field_0x58) == 0x58);

namespace events {
// Factory 0x140523f10; the type getter 0x1401e5e80 is a shared folded stub.
EventClass* Create_Production_Event();
std::int32_t Production_Event_Type();
}  // namespace events
