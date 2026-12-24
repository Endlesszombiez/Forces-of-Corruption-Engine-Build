#pragma once
#include <cstddef>
#include <cstdint>
#include <memory>
namespace net {
// External ownership records preserve the recovered object layouts. A pool and
// each packet borrowing its slab retain the same buffer until their last release.
struct PacketBacking {
    explicit PacketBacking(std::size_t bytes);
    ~PacketBacking();
    PacketBacking(const PacketBacking&) = delete;
    PacketBacking& operator=(const PacketBacking&) = delete;
    std::uint8_t* Data;
};
using SharedPacketBacking = std::shared_ptr<PacketBacking>;
void Bind_Packet_Backing(const void* object, SharedPacketBacking backing);
void Reset_Packet_Backing(const void* object) noexcept;
void Release_Packet_Backing(const void* object) noexcept;
}
