#include "game/net/packet_backing.hpp"
#include "game/foundation/memory.hpp"
#include <mutex>
#include <unordered_map>
namespace {
struct BackingRegistry {
    std::mutex Lock;
    std::unordered_map<const void*, net::SharedPacketBacking> Owners;
};
BackingRegistry& registry() { static BackingRegistry value; return value; }
}
net::PacketBacking::PacketBacking(std::size_t bytes) : Data(static_cast<std::uint8_t*>(foundation::Allocate(bytes))) {}
net::PacketBacking::~PacketBacking() { foundation::Deallocate(Data); }
void net::Bind_Packet_Backing(const void* object, SharedPacketBacking backing) {
    auto& state = registry(); std::lock_guard lock(state.Lock);
    state.Owners.insert_or_assign(object, std::move(backing));
}
void net::Reset_Packet_Backing(const void* object) noexcept {
    auto& state = registry(); std::lock_guard lock(state.Lock);
    auto found = state.Owners.find(object);
    if (found != state.Owners.end()) found->second.reset();
}
void net::Release_Packet_Backing(const void* object) noexcept {
    auto& state = registry(); std::lock_guard lock(state.Lock);
    state.Owners.erase(object);
}
