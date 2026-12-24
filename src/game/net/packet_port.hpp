#pragma once
#include <cstdint>

namespace net {
// A packet handler requests the application default with zero. Raw UDP
// sockets still use zero for an ephemeral bind and validate explicit ports.
std::uint16_t Packet_Port(std::uint16_t requested=0) noexcept;
}
