#include "game/modes/manager.hpp"
#include "game/events/ev_d/repair_hardpoint_event.hpp"
#include "game/net/bit_stream.hpp"

#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/leaf/leaf_api.hpp"

RepairHardpointEventClass::RepairHardpointEventClass() {
    Object_ID = 0x3fffff;
    Hardpoint = -1;
    Repair_Value = -1;
    Type = kEventType;
    reimpl::use_original_vtable(this, kVTable);
}

// The object is looked up by id (0x1402aca60) in the list at game+0x18, where
// game is the object at 0x140b15418. A valid hardpoint index is checked
// against the object's hardpoint container (+0x2d0, count at +0x10). The
// repair is 0x140387d40 on the result of 0x140396cb0, with flag true.
void RepairHardpointEventClass::Execute() {
    auto* game = *engine::modes::Manager_Field<std::uint8_t*,0x38>();
    auto* object = static_cast<std::uint8_t*>(
        collision::Find_Object_By_Id(*reinterpret_cast<void**>(game + 0x18), static_cast<std::uint32_t>(Object_ID)));
    if (object == nullptr) return;
    if (Hardpoint < 0) return;
    auto* hardpoints = *reinterpret_cast<std::uint8_t**>(object + 0x2d0);
    if (hardpoints == nullptr) return;
    if (Hardpoint >= *reinterpret_cast<std::int32_t*>(hardpoints + 0x10)) return;
    auto* hardpoint = static_cast<std::uint8_t*>(leaf::Vector_Element_Or_Null(object, Hardpoint));
    if (hardpoint == nullptr) return;
    leaf::Set_Id_Membership_CB(hardpoint, true, Repair_Value);
}
REIMPL_METHOD(0x1404308b0, RepairHardpointEventClass, Execute);

// Scheduled base, then Object_ID (32 bits), Hardpoint (6 bits) and
// Repair_Value (Player_Id_Bits). Every write runs.
bool RepairHardpointEventClass::Pack(BitStreamClass* stream) {
    if (stream == nullptr) return false;
    bool ok = ScheduledEventClass::Pack(stream);
    ok &= stream->Write_Bits(static_cast<std::uint32_t>(Object_ID), 0x20);
    ok &= stream->Write_Bits(static_cast<std::uint32_t>(Hardpoint), 6);
    ok &= stream->Write_Bits(static_cast<std::uint32_t>(Repair_Value), events::Player_Id_Bits());
    return ok;
}
REIMPL_METHOD(0x140430830, RepairHardpointEventClass, Pack);

// The fields are read whenever 38 + Player_Id_Bits bits fit, even when the
// base unpack failed; the return value is the base result.
bool RepairHardpointEventClass::Unpack(BitStreamClass* stream) {
    if (stream == nullptr) return false;
    bool ok = ScheduledEventClass::Unpack(stream);
    const std::int32_t bits = events::Player_Id_Bits();
    if (!stream->Can_Read_Bits(0x26 + bits)) return false;
    Object_ID = static_cast<std::int32_t>(stream->Read_Bits(0x20));
    Hardpoint = static_cast<std::int32_t>(stream->Read_Bits(6));
    Repair_Value = static_cast<std::int32_t>(stream->Read_Bits(bits));
    return ok;
}
REIMPL_METHOD(0x140430790, RepairHardpointEventClass, Unpack);

namespace events {

EventClass* Create_Repair_Hardpoint_Event() {
    return new RepairHardpointEventClass();
}
REIMPL_REPLACE(0x1404306f0, Create_Repair_Hardpoint_Event);

std::int32_t Repair_Hardpoint_Event_Type() {
    return RepairHardpointEventClass::kEventType;
}
REIMPL_REPLACE(0x140430740, Repair_Hardpoint_Event_Type);

}  // namespace events
