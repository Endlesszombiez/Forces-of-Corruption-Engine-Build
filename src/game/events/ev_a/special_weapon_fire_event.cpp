#include "game/net/float_quantizer.hpp"
#include "game/events/ev_a/special_weapon_fire_event.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_aai/leaf_api_aai.hpp"

SpecialWeaponFireEventClass::SpecialWeaponFireEventClass() {
    Mask_48 = 0x3fffff;
    Mask_4c = 0x3fffff;
    Field_50 = -1;
    Type = kEventType;
    reimpl::use_original_vtable(this, kVTable);
}

void SpecialWeaponFireEventClass::Execute() {
    // Original 0x14040a3b0: not recovered; forwarded to the original.
    leaf::Execute_Object_Position_Event_AAI(this);
}

// Every write runs; the results are combined. Flag_60 selects either the
// three floats (quantizing writer 0x140204bd0) or the Mask_4c word.
bool SpecialWeaponFireEventClass::Pack(BitStreamClass* stream) {
    if (stream == nullptr) return false;
    bool ok = ScheduledEventClass::Pack(stream);
    ok &= stream->Write_Bits(static_cast<std::uint32_t>(Mask_48), 32);
    ok &= stream->Write_Bits(static_cast<std::uint32_t>(Field_50), events::Player_Id_Bits());
    ok &= stream->Write_Bits(static_cast<std::uint32_t>(Flag_60), 1);
    if (Flag_60 != 0) {
        ok &= static_cast<bool>(leaf::Write_Quantized_Field(stream, Float_54, 1));
        ok &= static_cast<bool>(leaf::Write_Quantized_Field(stream, Float_58, 2));
        ok &= static_cast<bool>(leaf::Write_Quantized_Field(stream, Float_5C, 3));
    } else {
        ok &= stream->Write_Bits(static_cast<std::uint32_t>(Mask_4c), 32);
    }
    return ok;
}
REIMPL_METHOD(0x14040a2d0, SpecialWeaponFireEventClass, Pack);

// The Player_Id_Bits() check is made once and the field is read with the same
// width. The float path checks the sum of the bit-count globals at 0x140b09c7c,
// 0x140b09c5c and 0x140b09c6c (meaning not recovered).
bool SpecialWeaponFireEventClass::Unpack(BitStreamClass* stream) {
    if (stream == nullptr) return false;
    const bool ok = ScheduledEventClass::Unpack(stream);
    if (!stream->Can_Read_Bits(32)) return false;
    Mask_48 = static_cast<std::int32_t>(stream->Read_Bits(32));
    if (!stream->Can_Read_Bits(events::Player_Id_Bits())) return false;
    Field_50 = static_cast<std::int32_t>(stream->Read_Bits(events::Player_Id_Bits()));
    if (!stream->Can_Read_Bits(1)) return false;
    Flag_60 = static_cast<std::uint8_t>(stream->Read_Bits(1) & 1);
    if (Flag_60 != 0) {
        const std::int32_t bits = net::Event_Quantizers()[3].Bits +
                                  net::Event_Quantizers()[1].Bits +
                                  net::Event_Quantizers()[2].Bits;
        if (!stream->Can_Read_Bits(bits)) return false;
        Float_54 = static_cast<float>(leaf::Read_Quantized_Field(stream, 1));
        Float_58 = static_cast<float>(leaf::Read_Quantized_Field(stream, 2));
        Float_5C = static_cast<float>(leaf::Read_Quantized_Field(stream, 3));
    } else {
        if (!stream->Can_Read_Bits(32)) return false;
        Mask_4c = static_cast<std::int32_t>(stream->Read_Bits(32));
    }
    return ok;
}
REIMPL_METHOD(0x14040a170, SpecialWeaponFireEventClass, Unpack);

namespace events {

EventClass* Create_Special_Weapon_Fire_Event() {
    EventClass* event = new SpecialWeaponFireEventClass();
    return event;
}
REIMPL_REPLACE(0x14040a0c0, Create_Special_Weapon_Fire_Event);

std::int32_t Special_Weapon_Fire_Event_Type() {
    return SpecialWeaponFireEventClass::kEventType;
}
REIMPL_REPLACE(0x14040a120, Special_Weapon_Fire_Event_Type);

}  // namespace events
