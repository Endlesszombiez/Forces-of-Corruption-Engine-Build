#include "game/net/float_quantizer.hpp"
#include "game/events/ev_a/set_unit_ability_mode_event.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_zm/leaf_api_zm.hpp"

SetUnitAbilityModeEventClass::SetUnitAbilityModeEventClass() {
    Field_244 = 0;
    Field_248 = 0;
    Flag_24c = 1;
    Float_250 = 0;
    Float_254 = 0;
    Float_258 = 0;
    Flag_25c = 1;
    Flag_25d = 1;
    Mask_260 = 0x3fffff;
    Type = kEventType;
}

void SetUnitAbilityModeEventClass::Execute() {
    // Recovered 0x140430270 retains eligibility and normal ability dispatch.
    leaf::Dispatch_Unit_Ability_Event_ZM(this);
}

// Every field write runs (results combined). The floats use the quantizing
// writer 0x140204bd0. The entry loop runs only when all of the above
// succeeded and stops at the first failed entry.
bool SetUnitAbilityModeEventClass::Pack(BitStreamClass* stream) {
    if (stream == nullptr) return false;
    bool ok = ScheduledEventClass::Pack(stream);
    ok &= stream->Write_Bits(static_cast<std::uint32_t>(Field_244), 7);
    ok &= stream->Write_Bits(static_cast<std::uint32_t>(Field_248), 7);
    ok &= stream->Write_Bits(static_cast<std::uint32_t>(Flag_24c), 1);
    ok &= stream->Write_Bits(static_cast<std::uint32_t>(Flag_25c), 1);
    ok &= stream->Write_Bits(static_cast<std::uint32_t>(Flag_25d), 1);
    ok &= stream->Write_Bits(static_cast<std::uint32_t>(Mask_260), 32);
    ok &= static_cast<bool>(leaf::Write_Quantized_Field(stream, Float_250, 1));
    ok &= static_cast<bool>(leaf::Write_Quantized_Field(stream, Float_254, 2));
    ok &= static_cast<bool>(leaf::Write_Quantized_Field(stream, Float_258, 3));
    if (!ok) return false;
    for (std::int32_t i = 0; i < Field_244; ++i) {
        ok &= stream->Write_Bits(static_cast<std::uint32_t>(Entries_48[i]), 32);
        if (!ok) break;
    }
    return ok;
}
REIMPL_METHOD(0x1404300f0, SetUnitAbilityModeEventClass, Pack);

// Quirk: the first availability check asks for 0x2f (47) bits, although Pack
// writes 49 bits before the floats (7 + 7 + 1 + 1 + 1 + 32). Preserved.
// The float availability check uses the bit-count globals at 0x140b09c5c,
// 0x140b09c6c and 0x140b09c7c (meaning not recovered).
bool SetUnitAbilityModeEventClass::Unpack(BitStreamClass* stream) {
    if (stream == nullptr) return false;
    if (!ScheduledEventClass::Unpack(stream)) return false;
    if (!stream->Can_Read_Bits(0x2f)) return false;
    Field_244 = static_cast<std::int32_t>(stream->Read_Bits(7));
    Field_248 = static_cast<std::int32_t>(stream->Read_Bits(7));
    Flag_24c = static_cast<std::uint8_t>(stream->Read_Bits(1) & 1);
    Flag_25c = static_cast<std::uint8_t>(stream->Read_Bits(1) & 1);
    Flag_25d = static_cast<std::uint8_t>(stream->Read_Bits(1) & 1);
    Mask_260 = static_cast<std::int32_t>(stream->Read_Bits(32));
    const std::int32_t bits = net::Event_Quantizers()[1].Bits +
                              net::Event_Quantizers()[2].Bits +
                              net::Event_Quantizers()[3].Bits;
    if (!stream->Can_Read_Bits(bits)) return false;
    Float_250 = static_cast<float>(leaf::Read_Quantized_Field(stream, 1));
    Float_254 = static_cast<float>(leaf::Read_Quantized_Field(stream, 2));
    Float_258 = static_cast<float>(leaf::Read_Quantized_Field(stream, 3));
    if (Field_244 <= 0) return true;
    if (!stream->Can_Read_Bits(Field_244 * 32)) return false;
    for (std::int32_t i = 0; i < Field_244; ++i) {
        Entries_48[i] = static_cast<std::int32_t>(stream->Read_Bits(32));
    }
    return true;
}
REIMPL_METHOD(0x14042ff50, SetUnitAbilityModeEventClass, Unpack);

namespace events {

EventClass* Create_Set_Unit_Ability_Mode_Event() {
    EventClass* event = new SetUnitAbilityModeEventClass();
    return event;
}
REIMPL_REPLACE(0x14042fe60, Create_Set_Unit_Ability_Mode_Event);

std::int32_t Set_Unit_Ability_Mode_Event_Type() {
    return SetUnitAbilityModeEventClass::kEventType;
}
REIMPL_REPLACE(0x14042fed0, Set_Unit_Ability_Mode_Event_Type);

}  // namespace events
