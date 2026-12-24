#pragma once
class PacketClass;
namespace events {
// Consumes the acquired source batch. Each remote connection receives its own
// Assign copy. Earlier recipient sends remain committed if a later one throws.
// Connection/player/pool lifecycle changes must wait until publication returns.
void Broadcast_Packet(PacketClass*,bool reliable);
}
