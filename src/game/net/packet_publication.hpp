#pragma once
#include <cstdint>
class PacketClass;
namespace net {
class Connection;
class Sequencer;
// Consumes an acquired primary-pool packet on every path, including rejection
// and exception. Reliable acceptance retains it for retry; it is not an ACK.
bool Send_Acquired_Packet(Connection*,PacketClass*,bool reliable);
// Internal commit report: false before any ownership transfer, true immediately
// upon pending-queue publication or fragmentation's atomic source return/commit.
// It remains valid when the subsequent transport operation throws.
std::uint32_t Queue_Reliable_Tracked(Sequencer&,PacketClass*,std::uint8_t*,bool& consumed);
}
