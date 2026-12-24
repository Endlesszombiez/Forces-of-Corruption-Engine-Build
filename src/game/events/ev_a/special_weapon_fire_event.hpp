#pragma once
// SpecialWeaponFireEventClass (RTTI name): event type 25, 0x68 bytes, parent ScheduledEventClass.
#include <cstddef>
#include <cstdint>

#include "game/events/event.hpp"
#include "game/net/bit_stream.hpp"

class SpecialWeaponFireEventClass : public ScheduledEventClass {
public:
    static constexpr std::uintptr_t kVTable = 0x1408697d0;
    static constexpr std::int32_t kEventType = 25;

    // Inlined into the factory in the original.
    SpecialWeaponFireEventClass();

    void Execute() override;                       // slot 4, original 0x14040a3b0, not recovered
    bool Pack(BitStreamClass* stream) override;    // slot 5, original 0x14040a2d0
    bool Unpack(BitStreamClass* stream) override;  // slot 6, original 0x14040a170

    std::int32_t Mask_48;                    // +0x48, bit mask (meaning unknown); 32 bits
    std::int32_t Mask_4c;                    // +0x4c, bit mask; 32 bits, present only when Flag_60 is 0
    std::int32_t Field_50;                   // +0x50, -1 until set; Player_Id_Bits() bits
    float Float_54;                          // +0x54, quantized float (1 bit), when Flag_60 != 0
    float Float_58;                          // +0x58, quantized float (2 bits), when Flag_60 != 0
    float Float_5C;                          // +0x5c, quantized float (3 bits), when Flag_60 != 0
    std::uint8_t Flag_60;                    // +0x60, 1 bit: selects the float or the Mask_4c path
    std::uint8_t Unset_61[7];                // +0x61, not written by the factory
};

static_assert(sizeof(SpecialWeaponFireEventClass) == 0x68);
static_assert(offsetof(SpecialWeaponFireEventClass, Mask_48) == 0x48);
static_assert(offsetof(SpecialWeaponFireEventClass, Mask_4c) == 0x4c);
static_assert(offsetof(SpecialWeaponFireEventClass, Field_50) == 0x50);
static_assert(offsetof(SpecialWeaponFireEventClass, Float_54) == 0x54);
static_assert(offsetof(SpecialWeaponFireEventClass, Flag_60) == 0x60);

namespace events {
// EventFactoryClass<SpecialWeaponFireEventClass, 25>: slot 0 (0x14040a0c0) creates the event.
EventClass* Create_Special_Weapon_Fire_Event();
// Slot 1 (0x14040a120) returns the type.
std::int32_t Special_Weapon_Fire_Event_Type();
}  // namespace events
