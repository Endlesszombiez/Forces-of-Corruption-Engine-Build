#include "game/events/event_wire.hpp"
#include "game/net/bit_stream.hpp"
#include "core/hook.hpp"

std::int32_t events::Player_Id_Bits() { return kPlayerIdBits; }

bool events::Read_Event_Type(BitStreamClass* stream, std::uint32_t* type) {
    if (!stream || !type || !stream->Can_Read_Bits(kEventTypeBits)) return false;
    *type = stream->Read_Bits(kEventTypeBits);
    return true;
}
REIMPL_REPLACE(0x140512790, events::Read_Event_Type);

bool events::Pack_Event_Header(BitStreamClass* stream, std::int32_t type, std::int32_t player) {
    if (!stream) return false;
    // Both writes run, including when only the shorter first field fits.
    bool ok = stream->Write_Bits(static_cast<std::uint32_t>(type), kEventTypeBits);
    ok &= stream->Write_Bits(static_cast<std::uint32_t>(player), kPlayerIdBits);
    return ok;
}

bool events::Unpack_Event_Sender(BitStreamClass* stream, std::int32_t* player) {
    if (!stream || !player || !stream->Can_Read_Bits(kPlayerIdBits)) return false;
    *player = static_cast<std::int32_t>(stream->Read_Bits(kPlayerIdBits));
    return true;
}
