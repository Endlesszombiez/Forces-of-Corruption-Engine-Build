#include "game/ui/notifications.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/players/registry_access.hpp"
#include "game/events/ev_d/chat_event.hpp"
#include "game/net/bit_stream.hpp"

#include <string>

#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_tx/leaf_api_tx.hpp"
#include "game/leaf/leaf_xt/leaf_api_xt.hpp"

ChatEventClass::ChatEventClass() {
    Type = kEventType;
    reimpl::use_original_vtable(this, kVTable);
}

ChatEventClass::~ChatEventClass() = default;
REIMPL_DELETING_DESTRUCTOR(0x14044d210, ChatEventClass);

void ChatEventClass::Execute() {
    // Sender lookup by PlayerID, before the flag test (the call is made even
    // when the flag is clear).
    auto* sender = static_cast<std::uint8_t*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(), PlayerID));
    if (Restricted) {
        if (sender == nullptr) return;
        const std::int32_t local = static_cast<std::int32_t>(leaf::Current_Pointer_Field_4C(::players::Primary_Field<void>()));
        // Relation check between the sender and the local player (0x1402823c0).
        if (!static_cast<bool>(leaf::Flag_Table_Is_Clear(sender, local))) return;
    }

    // Shared chat hook installed by the native notification owner.
    // It is called with the event before the local-player test.
    const auto hook = engine::ui::Chat_Notification_Callback();
    if (hook == nullptr) return;
    hook(this);

    // Remote senders only: post the GUI_Common_Chat_Receive message to the
    // GUI (0x1402d5010 on the object at 0x140b27e60; not recovered).
    if (PlayerID != static_cast<std::int32_t>(leaf::Current_Pointer_Field_4C(::players::Primary_Field<void>()))) {
        std::string message("GUI_Common_Chat_Receive");
        leaf::Play_Named_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(), &message, 0.0f, 0, 0);
    }
}
REIMPL_METHOD(0x14044d340, ChatEventClass, Execute);

// Base, then Text (helper 0x140204fb0 takes the wide string by reference; it is
// not the registered Write_Wide_String), then the Restricted bit. Every write
// runs even after a failed one.
bool ChatEventClass::Pack(BitStreamClass* stream) {
    if (stream == nullptr) return false;
    bool ok = EventClass::Pack(stream);
    ok &= static_cast<bool>(leaf::Write_Wide_Text_TX(stream, &Text));
    ok &= stream->Write_Bits(static_cast<std::uint32_t>(Restricted), 1);
    return ok;
}
REIMPL_METHOD(0x14044d2d0, ChatEventClass, Pack);

// The Restricted bit is read only when the base and Text both succeeded; the
// result of that read is not checked.
bool ChatEventClass::Unpack(BitStreamClass* stream) {
    if (stream == nullptr) return false;
    bool ok = EventClass::Unpack(stream);
    if (!ok) return false;
    ok = stream->Read_Wide_String(Text);
    if (!ok) return false;
    Restricted = (stream->Read_Bits(1) & 1u) != 0;
    return true;
}
REIMPL_METHOD(0x14044d260, ChatEventClass, Unpack);

namespace events {

EventClass* Create_Chat_Event() {
    return new ChatEventClass();
}
REIMPL_REPLACE(0x14044d170, Create_Chat_Event);

}  // namespace events
