#include "game/events/ev_b/attack_event.hpp"
#include "game/application/tactical_controls.hpp"
#include "game/net/bit_stream.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_zl/leaf_api_zl.hpp"

AttackEventClass::AttackEventClass() {
    Type = kEventType;
    Target_ID = 0;
    Target_Param = 0;
    Flag_0x50 = false;
    Flag_0x51 = false;
    Flag_0x52 = false;
    Target_Count = 0;
}

void AttackEventClass::Execute() {
    engine::application::Observe_Space_Player_Attack_Dispatch(*this,false);
    leaf::Execute_Attack_Event_ZL(this);
    engine::application::Observe_Space_Player_Attack_Dispatch(*this,true);
}

// The base result is combined with every later write by AND; the writes still
// run after a failed base pack. The target list stops at the first failed write.
bool AttackEventClass::Pack(BitStreamClass* stream) {
    if (!stream || Target_Count < 0 || Target_Count > kMaxTargets) return false;
    bool ok = ScheduledEventClass::Pack(stream);
    ok &= stream->Write_Bits(static_cast<std::uint32_t>(Target_ID), 0x20);
    ok &= stream->Write_Bits(static_cast<std::uint32_t>(Target_Param), 0x20);
    ok &= stream->Write_Bits(static_cast<std::uint32_t>(Flag_0x50), 1);
    ok &= stream->Write_Bits(static_cast<std::uint32_t>(Flag_0x51), 1);
    ok &= stream->Write_Bits(static_cast<std::uint32_t>(Flag_0x52), 1);
    ok &= stream->Write_Bits(static_cast<std::uint32_t>(Target_Count), 0x20);
    if (ok) {
        for (std::int32_t i = 0; i < Target_Count; ++i) {
            ok &= stream->Write_Bits(static_cast<std::uint32_t>(Target_List[i]), 0x20);
            if (!ok) break;
        }
    }
    return ok;
}
REIMPL_METHOD(0x1403af670, AttackEventClass, Pack);

// Keep the native fixed fields and reject an invalid list before reading IDs.
bool AttackEventClass::Unpack(BitStreamClass* stream) {
    if (stream == nullptr) return false;
    bool ok = ScheduledEventClass::Unpack(stream);
    constexpr int fixed_bits = 32 + 32 + 3 + 32;  // ID, parameter, flags, count
    if (!stream->Can_Read_Bits(fixed_bits)) return false;
    Target_ID = static_cast<std::int32_t>(stream->Read_Bits(0x20));
    Target_Param = static_cast<std::int32_t>(stream->Read_Bits(0x20));
    Flag_0x50 = (stream->Read_Bits(1) & 1) != 0;
    Flag_0x51 = (stream->Read_Bits(1) & 1) != 0;
    Flag_0x52 = (stream->Read_Bits(1) & 1) != 0;
    const auto count = stream->Read_Bits(0x20);
    if (!ok || count > kMaxTargets || (count && !stream->Can_Read_Bits(count * 32))) return false;
    Target_Count = static_cast<std::int32_t>(count);
    for (std::int32_t i = 0; i < Target_Count; ++i) {
        Target_List[i] = static_cast<std::int32_t>(stream->Read_Bits(0x20));
    }
    return true;
}
REIMPL_METHOD(0x1403af550, AttackEventClass, Unpack);

namespace events {

void* Construct_Attack_Event(void* self) { return ::new(self) AttackEventClass(); }

EventClass* Create_Attack_Event() {
    return new AttackEventClass();
}
REIMPL_REPLACE(0x1403af460, Create_Attack_Event);

std::int32_t Attack_Event_Type() {
    return AttackEventClass::kEventType;
}

}  // namespace events
