#pragma once
// SetAbilityAutofireEventClass (RTTI name): event type 58 (size 0x70). Holds a
// list of object ids (DynamicVectorClass<int> at +0x48, count at +0x58), the
// count of ids in the packed form at +0x60, an ability id at +0x64 and an
// enable flag at +0x68.
#include <cstddef>
#include <cstdint>

#include "game/events/event.hpp"
#include "game/io/dynamic_vector.hpp"

class SetAbilityAutofireEventClass : public ScheduledEventClass {
public:
    static constexpr std::uintptr_t kVTable = 0x140876600;
    static constexpr std::int32_t kEventType = 58;

    // 0x1404b3580; also inlined into the original factory.
    SetAbilityAutofireEventClass();
    // Slot 2 (0x1404b35c0): own scalar deleting destructor.
    ~SetAbilityAutofireEventClass() override;

    void Execute() override;                           // slot 4, recovered
    // Slot 5 (0x1404b3790) and slot 6 (0x1404b3610): native wire methods.
    // Pack: 7-bit count +0x60, that many 32-bit ids, 7-bit +0x64, then 1-bit
    // +0x68 when +0x64 was written.
    bool Pack(BitStreamClass* stream) override;
    bool Unpack(BitStreamClass* stream) override;

    // Embedded DynamicVectorClass<int> (vtable 0x1407ff900, Vector at +0x50,
    // ActiveCount at +0x58, VectorMax/IsAllocated at +0x5c).
    foundation::OwnedTrivialVector<std::int32_t> Object_IDs;   // +0x48
    std::int32_t Id_Count;                         // +0x60 (7 bits packed)
    std::int32_t Ability_ID;                       // +0x64 (7 bits packed)
    std::uint8_t Enable_Flag;                      // +0x68 (1 bit packed)
};

static_assert(sizeof(SetAbilityAutofireEventClass) == 0x70);
static_assert(offsetof(SetAbilityAutofireEventClass, Object_IDs) == 0x48);
static_assert(offsetof(SetAbilityAutofireEventClass, Id_Count) == 0x60);
static_assert(offsetof(SetAbilityAutofireEventClass, Ability_ID) == 0x64);
static_assert(offsetof(SetAbilityAutofireEventClass, Enable_Flag) == 0x68);

namespace events {
// 0x1404b3900: shared recovered initializer; source has pointers at +8 and
// count at +0x10. Appends each object ID at +0x50; does not clear prior IDs.
bool Initialize_Ability_Autofire(void* event, void* source, std::uint32_t ability, std::uint8_t enabled);
// Factory 0x1404b3510; type getter 0x1404b3570 (own, registered in the .cpp).
EventClass* Create_Set_Ability_Autofire_Event();
std::int32_t Set_Ability_Autofire_Event_Type();
}  // namespace events
