#include "game/saves/command_callbacks.hpp"
#include "game/players/registry_access.hpp"
#include "game/events/ev_c/save_game_event.hpp"

#include "game/net/bit_stream.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_tx/leaf_api_tx.hpp"

namespace {

// Callback pointer (global 0x140b313d8) called by SaveGameEventClass::Execute.
engine::saves::Save_Command_Callback save_callback() {
    return engine::saves::Save_Command_Handler();
}

}  // namespace

SaveGameEventClass::SaveGameEventClass() {
    Type = kEventType;
    Unknown_0x48 = -1;
    reimpl::use_original_vtable(this, kVTable);
}

// The original destroys the wide string, then the base chain.
SaveGameEventClass::~SaveGameEventClass() = default;
REIMPL_DELETING_DESTRUCTOR(0x14048fad0, SaveGameEventClass);

// Events from another player (PlayerID differs from the local player id) reset
// the id to -1 before the callback runs; the callback is a tail jump in the original.
void SaveGameEventClass::Execute() {
    const std::int32_t local_player = static_cast<std::int32_t>(leaf::Current_Pointer_Field_4C(::players::Primary_Field<void>()));
    if (PlayerID != local_player) {
        Unknown_0x48 = -1;
    }
    save_callback()(Unknown_0x48, &Name);
}
REIMPL_METHOD(0x14048fc00, SaveGameEventClass, Execute);

// The name is written by 0x140204fb0 (a std::wstring writer that is not the
// same routine as Write_Wide_String at 0x1402050f0; called as the original does).
// The write runs even when the base failed.
bool SaveGameEventClass::Pack(BitStreamClass* stream) {
    if (stream == nullptr) return false;
    bool ok = ScheduledEventClass::Pack(stream);
    ok &= static_cast<bool>(leaf::Write_Wide_Text_TX(stream, &Name));
    ok &= stream->Write_Bits(static_cast<std::uint32_t>(Unknown_0x48), 7);
    return ok;
}
REIMPL_METHOD(0x14048fb90, SaveGameEventClass, Pack);

// The name and the 7-bit id are read only when the base and the name succeeded.
bool SaveGameEventClass::Unpack(BitStreamClass* stream) {
    if (stream == nullptr || !ScheduledEventClass::Unpack(stream)) return false;
    if (!stream->Read_Wide_String(Name)) return false;
    Unknown_0x48 = static_cast<std::int32_t>(stream->Read_Bits(7));
    return true;
}
REIMPL_METHOD(0x14048fb20, SaveGameEventClass, Unpack);

namespace events {

EventClass* Create_Save_Game_Event() {
    return new SaveGameEventClass();
}
REIMPL_REPLACE(0x14048fa20, Create_Save_Game_Event);

// Type getter 0x14017d2e0 is folded (shared by two events): not registered.
std::int32_t Save_Game_Event_Type() {
    return SaveGameEventClass::kEventType;
}

}  // namespace events
