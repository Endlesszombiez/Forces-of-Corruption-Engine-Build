#pragma once
// TacticalSpecialAbilityWithDummyTargetEventClass (RTTI name): event type 57
// (size 0x268). Target_ID starts at 0x3fffff. Packed: 7-bit count at +0x4c,
// that many 32-bit ids from +0x50, 32 bits at +0x48, +0x24c and +0x254, 7 bits
// at +0x250, the three floats at +0x258..+0x260 quantized to 1/2/3 bits, and
// the player id width (events::Player_Id_Bits) for +0x264. The original names
// are not known.
#include <cstddef>
#include <cstdint>

#include "game/events/event.hpp"

class TacticalSpecialAbilityWithDummyTargetEventClass : public ScheduledEventClass {
public:
    static constexpr std::uintptr_t kVTable = 0x140869ce8;
    static constexpr std::int32_t kEventType = 57;
    static constexpr std::int32_t kNoTarget = 0x3fffff;

    // Inlined into the factory in the original.
    TacticalSpecialAbilityWithDummyTargetEventClass();

    // Slot 2 is the shared folded deleting destructor 0x140429370: no own dtor.
    // Slots 4/5/6 (0x140429cb0, 0x140429800, 0x140429510) use the native compiler table.
    void Execute() override;
    bool Pack(BitStreamClass* stream) override;
    bool Unpack(BitStreamClass* stream) override;

    std::int32_t Target_ID;          // +0x48 (32 bits packed); kNoTarget at construction
    std::int32_t Target_Count;       // +0x4c (7 bits packed)
    std::int32_t Target_List[0x7f];  // +0x50 32-bit ids (up to +0x24c)
    std::int32_t Field_0x24c;        // 32 bits packed
    std::int32_t Field_0x250;        // 7 bits packed
    std::int32_t Field_0x254;        // 32 bits packed
    float Dummy_Target_IDs[3];         // +0x258, +0x25c, +0x260 (quantized, 1, 2 and 3 bits)
    std::int32_t Dummy_Target_Param;   // +0x264 (width events::Player_Id_Bits())
};

static_assert(sizeof(TacticalSpecialAbilityWithDummyTargetEventClass) == 0x268);
static_assert(offsetof(TacticalSpecialAbilityWithDummyTargetEventClass, Target_ID) == 0x48);
static_assert(offsetof(TacticalSpecialAbilityWithDummyTargetEventClass, Target_List) == 0x50);
static_assert(offsetof(TacticalSpecialAbilityWithDummyTargetEventClass, Field_0x24c) == 0x24c);
static_assert(offsetof(TacticalSpecialAbilityWithDummyTargetEventClass, Dummy_Target_IDs) == 0x258);
static_assert(offsetof(TacticalSpecialAbilityWithDummyTargetEventClass, Dummy_Target_Param) == 0x264);

namespace events {
// Factory 0x140429260; type getter 0x1404292d0 (own, registered in the .cpp).
EventClass* Create_Tactical_Special_Ability_With_Dummy_Target_Event();
std::int32_t Tactical_Special_Ability_With_Dummy_Target_Event_Type();
}  // namespace events
