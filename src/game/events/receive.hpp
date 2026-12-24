#pragma once
#include <cstdint>
class PacketClass;
namespace net { class Connection; }
namespace events {
// Pops Kind2 reliable/unreliable before Kind3 reliable/unreliable, consuming
// its application filter and optional five-bit count. Zero means one event.
// Returned packet is acquired from the primary pool; caller must return/discard.
PacketClass* Pop_Command_Packet(net::Connection*,std::uint32_t* count);

// Production adapter supplies the actual mode gates. Uses owned primary player,
// connection and factory services; scheduled events retain one queue reference.
// Serialized connection/player/queue lifecycle required. Malformed events discard
// the remaining packet (no payload lengths), preserving prior committed events.
void Dispatch_Received_Events(void* scheduled_queue,bool enabled,std::int32_t mode);
}
