#include "game/net/float_quantizer.hpp"
#include "game/events/ev_b/tactical_special_ability_with_dummy_target_event.hpp"
#include "game/net/bit_stream.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_zz/leaf_api_zz.hpp"

TacticalSpecialAbilityWithDummyTargetEventClass::TacticalSpecialAbilityWithDummyTargetEventClass() {
    Type = kEventType;
    Target_ID = kNoTarget;
    Target_Count = 0;
    Field_0x24c = 0;
    Field_0x250 = 0;
    Field_0x254 = 0;
    Dummy_Target_IDs[0] = 0.0f;
    Dummy_Target_IDs[1] = 0.0f;
    Dummy_Target_IDs[2] = 0.0f;
    Dummy_Target_Param = 0;
}

void TacticalSpecialAbilityWithDummyTargetEventClass::Execute() {
    leaf::Initialize_Barrage_Target_ZZ(this);
}

// Every write runs after a failed one (AND chain); the target list is written
// in full. A null stream returns false here; the original would go on to write
// into the null stream (it crashes there), which is not reproduced.
bool TacticalSpecialAbilityWithDummyTargetEventClass::Pack(BitStreamClass* stream) {
    if (stream == nullptr) return false;
    bool ok = ScheduledEventClass::Pack(stream);
    ok &= stream->Write_Bits(static_cast<std::uint32_t>(Target_Count), 7);
    for (std::int32_t i = 0; i < Target_Count; ++i) {
        ok &= stream->Write_Bits(static_cast<std::uint32_t>(Target_List[i]), 0x20);
    }
    ok &= stream->Write_Bits(static_cast<std::uint32_t>(Target_ID), 0x20);
    ok &= stream->Write_Bits(static_cast<std::uint32_t>(Field_0x24c), 0x20);
    ok &= stream->Write_Bits(static_cast<std::uint32_t>(Field_0x250), 7);
    ok &= stream->Write_Bits(static_cast<std::uint32_t>(Field_0x254), 0x20);
    ok &= static_cast<bool>(leaf::Write_Quantized_Field(stream, Dummy_Target_IDs[0], 1));
    ok &= static_cast<bool>(leaf::Write_Quantized_Field(stream, Dummy_Target_IDs[1], 2));
    ok &= static_cast<bool>(leaf::Write_Quantized_Field(stream, Dummy_Target_IDs[2], 3));
    ok &= stream->Write_Bits(static_cast<std::uint32_t>(Dummy_Target_Param), events::Player_Id_Bits());
    return ok;
}
REIMPL_METHOD(0x140429800, TacticalSpecialAbilityWithDummyTargetEventClass, Pack);

// Each field after the count has its own check before its read; a failed check
// returns false at that point. A zero count skips the id list and the four
// fields after it. The final check covers the sum of the globals 0x140b09c5c,
// 0x140b09c6c, 0x140b09c7c (not named yet) and events::Player_Id_Bits().
bool TacticalSpecialAbilityWithDummyTargetEventClass::Unpack(BitStreamClass* stream) {
    if (stream == nullptr) return false;
    if (!ScheduledEventClass::Unpack(stream)) return false;
    if (!stream->Can_Read_Bits(7)) return false;
    Target_Count = static_cast<std::int32_t>(stream->Read_Bits(7));
    if (Target_Count != 0) {
        if (!stream->Can_Read_Bits(Target_Count * 0x20)) return false;
        for (std::int32_t i = 0; i < Target_Count; ++i) {
            Target_List[i] = static_cast<std::int32_t>(stream->Read_Bits(0x20));
        }
        if (!stream->Can_Read_Bits(0x20)) return false;
        Target_ID = static_cast<std::int32_t>(stream->Read_Bits(0x20));
        if (!stream->Can_Read_Bits(0x20)) return false;
        Field_0x24c = static_cast<std::int32_t>(stream->Read_Bits(0x20));
        if (!stream->Can_Read_Bits(7)) return false;
        Field_0x250 = static_cast<std::int32_t>(stream->Read_Bits(7));
        if (!stream->Can_Read_Bits(0x20)) return false;
        Field_0x254 = static_cast<std::int32_t>(stream->Read_Bits(0x20));
    }
    const std::uint32_t total = static_cast<std::uint32_t>(net::Event_Quantizers()[1].Bits) +
                                static_cast<std::uint32_t>(net::Event_Quantizers()[2].Bits) +
                                static_cast<std::uint32_t>(net::Event_Quantizers()[3].Bits) +
                                static_cast<std::uint32_t>(events::Player_Id_Bits());
    if (!stream->Can_Read_Bits(static_cast<std::int32_t>(total))) return false;
    Dummy_Target_IDs[0] = static_cast<float>(leaf::Read_Quantized_Field(stream, 1));
    Dummy_Target_IDs[1] = static_cast<float>(leaf::Read_Quantized_Field(stream, 2));
    Dummy_Target_IDs[2] = static_cast<float>(leaf::Read_Quantized_Field(stream, 3));
    Dummy_Target_Param = static_cast<std::int32_t>(stream->Read_Bits(events::Player_Id_Bits()));
    return true;
}
REIMPL_METHOD(0x140429510, TacticalSpecialAbilityWithDummyTargetEventClass, Unpack);

namespace events {

EventClass* Create_Tactical_Special_Ability_With_Dummy_Target_Event() {
    return new TacticalSpecialAbilityWithDummyTargetEventClass();
}
REIMPL_REPLACE(0x140429260, Create_Tactical_Special_Ability_With_Dummy_Target_Event);

std::int32_t Tactical_Special_Ability_With_Dummy_Target_Event_Type() {
    return TacticalSpecialAbilityWithDummyTargetEventClass::kEventType;
}
REIMPL_REPLACE(0x1404292d0, Tactical_Special_Ability_With_Dummy_Target_Event_Type);

}  // namespace events
