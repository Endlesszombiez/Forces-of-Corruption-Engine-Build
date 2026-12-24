#include "game/events/ev_c/tactical_super_weapon_event.hpp"

#include "game/net/bit_stream.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_yu/leaf_api_yu.hpp"

TacticalSuperWeaponEventClass::TacticalSuperWeaponEventClass() {
    Type = kEventType;
    Unknown_0x48 = 0x3fffff;
    Unknown_0x4c = 0;
    reimpl::use_original_vtable(this, kVTable);
}

void TacticalSuperWeaponEventClass::Execute() {
    leaf::Set_Ability_Autofire_YU(this);
}

// Both writes run after the base; the results are combined.
bool TacticalSuperWeaponEventClass::Pack(BitStreamClass* stream) {
    if (stream == nullptr) return false;
    bool ok = ScheduledEventClass::Pack(stream);
    ok &= stream->Write_Bits(static_cast<std::uint32_t>(Unknown_0x48), 32);
    ok &= stream->Write_Bits(static_cast<std::uint32_t>(Unknown_0x4c), 2);
    return ok;
}
REIMPL_METHOD(0x1405d6c60, TacticalSuperWeaponEventClass, Pack);

// The 34-bit check runs even when the base failed; the base result is returned.
bool TacticalSuperWeaponEventClass::Unpack(BitStreamClass* stream) {
    if (stream == nullptr) return false;
    const bool ok = ScheduledEventClass::Unpack(stream);
    if (!stream->Can_Read_Bits(0x22)) return false;
    Unknown_0x48 = static_cast<std::int32_t>(stream->Read_Bits(32));
    Unknown_0x4c = static_cast<std::int32_t>(stream->Read_Bits(2));
    return ok;
}
REIMPL_METHOD(0x1405d6bd0, TacticalSuperWeaponEventClass, Unpack);

namespace events {

EventClass* Create_Tactical_Super_Weapon_Event() {
    return new TacticalSuperWeaponEventClass();
}
REIMPL_REPLACE(0x1405d6b40, Create_Tactical_Super_Weapon_Event);

std::int32_t Tactical_Super_Weapon_Event_Type() {
    return TacticalSuperWeaponEventClass::kEventType;
}
REIMPL_REPLACE(0x1405d6b90, Tactical_Super_Weapon_Event_Type);

}  // namespace events
