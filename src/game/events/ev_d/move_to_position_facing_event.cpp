#include "game/events/ev_d/move_to_position_facing_event.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_lg/leaf_api_lg.hpp"
#include "game/leaf/leaf_aac/leaf_api_aac.hpp"

MoveToPositionFacingEventClass::MoveToPositionFacingEventClass() {
    Field_48 = 0;
    Field_4C = 0;
    Field_50 = 0;
    Field_54 = 0;
    Field_58 = 0;
    Object_Count = 0;
    Type = kEventType;
    reimpl::use_original_vtable(this, kVTable);
}

MoveToPositionFacingEventClass::~MoveToPositionFacingEventClass() = default;
REIMPL_DELETING_DESTRUCTOR(0x1403addd0, MoveToPositionFacingEventClass);

void MoveToPositionFacingEventClass::Execute() {
    leaf::Execute_Move_Event_AAC(this);
}

bool MoveToPositionFacingEventClass::Pack(BitStreamClass* stream) {
    return static_cast<bool>(leaf::MoveToPositionFacingEventClass_Pack(this, stream));
}

bool MoveToPositionFacingEventClass::Unpack(BitStreamClass* stream) {
    return static_cast<bool>(leaf::MoveToPositionFacingEventClass_Unpack(this, stream));
}

namespace events {

EventClass* Create_Move_To_Position_Facing_Event() {
    return new MoveToPositionFacingEventClass();
}
REIMPL_REPLACE(0x1403add20, Create_Move_To_Position_Facing_Event);

std::int32_t Move_To_Position_Facing_Event_Type() {
    return MoveToPositionFacingEventClass::kEventType;
}
REIMPL_REPLACE(0x1403add80, Move_To_Position_Facing_Event_Type);

}  // namespace events
