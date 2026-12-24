#pragma once
#include <cstdint>

class BitStreamClass;

namespace events {
// Reviewed protocol defaults: highest event tag 0x3b, player capacity 101.
// These widths do not depend on the number of connected players.
inline constexpr std::int32_t kEventTypeBits = 6;
inline constexpr std::int32_t kPlayerIdBits = 7;
std::int32_t Player_Id_Bits();
bool Read_Event_Type(BitStreamClass* stream, std::uint32_t* type);
bool Pack_Event_Header(BitStreamClass* stream, std::int32_t type, std::int32_t player);
bool Unpack_Event_Sender(BitStreamClass* stream, std::int32_t* player);
}  // namespace events
