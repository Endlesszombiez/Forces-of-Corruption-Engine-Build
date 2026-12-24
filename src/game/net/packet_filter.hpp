#pragma once
#include <cstdint>
#include <cstddef>
class BitStreamClass;
namespace net {
// Wire record ABI. Registration stores a snapshot, not a live view of these fields.
struct PacketFilter { std::uint32_t Value; std::int32_t Bits; std::uint32_t Mask; };
static_assert(sizeof(PacketFilter) == 12 && offsetof(PacketFilter, Mask) == 8);
enum class PacketFilterId { Handshake0, Handshake1, FileTransfer, Fragment, Kind13, Kind9, Kind8, Kind6, Kind7, Kind5, Kind4, Kind3, Kind2 };
PacketFilter* Packet_Filter(PacketFilterId id);
void* Initialize_Packet_Filter(void* record, std::uint32_t value, std::int32_t bits);
void* Register_Packet_Filter(void* record);
std::uintptr_t Remove_Packet_Filter(void* record);
bool Any_Packet_Filter_Matches(std::uint32_t bits, std::int32_t level);
bool Consume_Packet_Filter(const void* record, void* stream);
bool Peek_Packet_Filter(const void* record, void* stream);
bool Write_Packet_Filter(const void* record, void* stream);
} // namespace net
