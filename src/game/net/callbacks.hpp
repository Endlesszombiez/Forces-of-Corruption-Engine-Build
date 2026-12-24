#pragma once
#include "game/foundation/owned_trivial_vector.hpp"

namespace net {
// Three independent registries live in PacketHandlerClass. Registration and
// dispatch require the handler's existing external synchronization.
struct CallbackPairs {
    foundation::OwnedTrivialVector<void*> Callbacks;
    foundation::OwnedTrivialVector<void*> Contexts;
    void Add(void* callback, void* context);
    void Remove(void* callback, void* context);
    bool Dispatch_Packet(void* packet);
    bool Dispatch_Raw(void* bytes, std::uint32_t length, void* address);
    void Dispatch_Error(void* handler, void* address);
private:
    void Validate() const;
};
static_assert(sizeof(CallbackPairs) == 0x30);
static_assert(offsetof(CallbackPairs,Contexts) == 0x18);
inline CallbackPairs& Raw_Callbacks(void* handler) noexcept {
    return *reinterpret_cast<CallbackPairs*>(static_cast<unsigned char*>(handler)+0x28);
}
inline CallbackPairs& Packet_Callbacks(void* handler) noexcept {
    return *reinterpret_cast<CallbackPairs*>(static_cast<unsigned char*>(handler)+0x58);
}
inline CallbackPairs& Error_Callbacks(void* handler) noexcept {
    return *reinterpret_cast<CallbackPairs*>(static_cast<unsigned char*>(handler)+0xe8);
}
void Initialize_Callback_Pairs(void* storage) noexcept;
void Destroy_Callback_Pairs(void* storage) noexcept;
}
