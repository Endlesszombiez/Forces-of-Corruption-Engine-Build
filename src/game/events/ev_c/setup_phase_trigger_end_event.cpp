#include "game/modes/manager.hpp"
#include "game/events/ev_c/setup_phase_trigger_end_event.hpp"

#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/statics/tiny_templates.hpp"

SetupPhaseTriggerEndEventClass::SetupPhaseTriggerEndEventClass() {
    Type = kEventType;
    reimpl::use_original_vtable(this, kVTable);
}

// Does nothing without a game object. Otherwise sets the sending player's
// flag at +0x184 (player lookup 0x140294bc0), and passes the object from
// 0x14035e4c0 to 0x1403bed70 (a tail call in the original).
void SetupPhaseTriggerEndEventClass::Execute() {
    auto* game = *engine::modes::Manager_Field<std::uint8_t*,0x38>();
    if (game == nullptr) return;
    // Player lookup by id (0x140294bc0, recovered as collision::Find_Owner_By_Index).
    auto* player = static_cast<std::uint8_t*>(collision::Find_Owner_By_Index(collision::Owner_Manager(), PlayerID));
    if (player == nullptr) return;
    player[0x184] = 1;
    void* object = reinterpret_cast<void*>(tiny::Get_Qword_Field<0x1f0>(game));
    if (object == nullptr) return;
    leaf::Update_Global_List_Flag_36(object);
}
REIMPL_METHOD(0x1405aef60, SetupPhaseTriggerEndEventClass, Execute);

// Same as the shared bodies at 0x140437f90 / 0x140437f80 (registered in
// events/shared_slots.cpp): a null stream check, then the base version.
bool SetupPhaseTriggerEndEventClass::Pack(BitStreamClass* stream) {
    if (stream == nullptr) return false;
    return ScheduledEventClass::Pack(stream);
}

bool SetupPhaseTriggerEndEventClass::Unpack(BitStreamClass* stream) {
    if (stream == nullptr) return false;
    return ScheduledEventClass::Unpack(stream);
}

namespace events {

EventClass* Create_Setup_Phase_Trigger_End_Event() {
    return new SetupPhaseTriggerEndEventClass();
}
REIMPL_REPLACE(0x1405aeef0, Create_Setup_Phase_Trigger_End_Event);

// Type getter 0x14007c060 is folded (shared by six events): not registered.
std::int32_t Setup_Phase_Trigger_End_Event_Type() {
    return SetupPhaseTriggerEndEventClass::kEventType;
}

}  // namespace events
