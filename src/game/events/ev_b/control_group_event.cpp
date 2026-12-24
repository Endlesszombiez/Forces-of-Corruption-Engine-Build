#include "game/events/ev_b/control_group_event.hpp"
#include "game/net/bit_stream.hpp"

#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ox/leaf_api_ox.hpp"
#include "game/leaf/leaf_ou/leaf_api_ou.hpp"

ControlGroupEventClass::ControlGroupEventClass() {
    Type = kEventType;
    Group_ID = 0;
    Use_Byte_Call = false;
    Byte_Arg = 0;
}

// The player lookup (0x140294bc0, recovered as collision::Find_Owner_By_Index
// on the owner registry at 0x140a16fd0) is the same as in QuitGameEventClass;
// the player class is not recovered.
void ControlGroupEventClass::Execute() {
    std::uint8_t* player = static_cast<std::uint8_t*>(collision::Find_Owner_By_Index(collision::Owner_Manager(), PlayerID));
    if (player == nullptr || Group_ID < 0 || Group_ID >= 10) return;
    if (Use_Byte_Call) {
        leaf::Assign_Selection_Group_OX(player, Group_ID, Byte_Arg);
        return;
    }
    leaf::Select_Control_Group_OU(player, Group_ID);
}
REIMPL_METHOD(0x1404361f0, ControlGroupEventClass, Execute);

// The byte argument is written only when Use_Byte_Call is set; a failed write
// does not stop the later ones (AND chain).
bool ControlGroupEventClass::Pack(BitStreamClass* stream) {
    if (stream == nullptr) return false;
    bool ok = ScheduledEventClass::Pack(stream);
    ok &= stream->Write_Bits(static_cast<std::uint32_t>(Group_ID), 4);
    ok &= stream->Write_Bits(static_cast<std::uint32_t>(Use_Byte_Call), 1);
    if (Use_Byte_Call) {
        ok &= stream->Write_Bits(static_cast<std::uint32_t>(Byte_Arg), 1);
    }
    return ok;
}
REIMPL_METHOD(0x140436160, ControlGroupEventClass, Pack);

// Nothing is read when the base unpack fails. Without Use_Byte_Call the
// stream ends after the group and flag bits.
bool ControlGroupEventClass::Unpack(BitStreamClass* stream) {
    if (stream == nullptr) return false;
    if (!ScheduledEventClass::Unpack(stream)) return false;
    if (!stream->Can_Read_Bits(5)) return false;
    Group_ID = static_cast<std::int32_t>(stream->Read_Bits(4));
    Use_Byte_Call = (stream->Read_Bits(1) & 1) != 0;
    if (!Use_Byte_Call) return true;
    if (!stream->Can_Read_Bits(1)) return false;
    Byte_Arg = static_cast<std::uint8_t>(stream->Read_Bits(1) & 1);
    return true;
}
REIMPL_METHOD(0x1404360a0, ControlGroupEventClass, Unpack);

namespace events {

EventClass* Create_Control_Group_Event() {
    return new ControlGroupEventClass();
}
REIMPL_REPLACE(0x140436000, Create_Control_Group_Event);

std::int32_t Control_Group_Event_Type() {
    return ControlGroupEventClass::kEventType;
}

}  // namespace events
