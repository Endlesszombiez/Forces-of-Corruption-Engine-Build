#include "game/events/ev_c/game_options_event.hpp"

#include "game/net/bit_stream.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_yf/leaf_api_yf.hpp"

GameOptionsEventClass::GameOptionsEventClass() {
    Type = kEventType;
    Unknown_0x48 = 0;
    Unknown_0x4c = 0;
}

void GameOptionsEventClass::Execute() {
    leaf::Apply_Difficulty_Event_YF(this);
}

// Both 32-bit writes run; the results are combined.
bool GameOptionsEventClass::Pack(BitStreamClass* stream) {
    if (stream == nullptr) return false;
    bool ok = ScheduledEventClass::Pack(stream);
    ok &= stream->Write_Bits(static_cast<std::uint32_t>(Unknown_0x48), 32);
    ok &= stream->Write_Bits(static_cast<std::uint32_t>(Unknown_0x4c), 32);
    return ok;
}
REIMPL_METHOD(0x14044d600, GameOptionsEventClass, Pack);

// Each field is read only when its 32 bits are available; a short stream returns false.
bool GameOptionsEventClass::Unpack(BitStreamClass* stream) {
    if (stream == nullptr || !ScheduledEventClass::Unpack(stream)) return false;
    if (!stream->Can_Read_Bits(32)) return false;
    Unknown_0x48 = static_cast<std::int32_t>(stream->Read_Bits(32));
    if (!stream->Can_Read_Bits(32)) return false;
    Unknown_0x4c = static_cast<std::int32_t>(stream->Read_Bits(32));
    return true;
}
REIMPL_METHOD(0x14044d560, GameOptionsEventClass, Unpack);

namespace events {

EventClass* Create_Game_Options_Event() {
    return new GameOptionsEventClass();
}
REIMPL_REPLACE(0x14044d4d0, Create_Game_Options_Event);

std::int32_t Game_Options_Event_Type() {
    return GameOptionsEventClass::kEventType;
}
REIMPL_REPLACE(0x14044d520, Game_Options_Event_Type);

}  // namespace events
