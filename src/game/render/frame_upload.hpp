#pragma once
#include <cstdint>

namespace engine::graphics::effects { struct Style; }
namespace engine::graphics::frames {
// Only the internal listener batch can hand over pooled VB24 scratch.
// The owner drops this identity before publishing. Neither the pool nor
// any producer mapping descriptor travels with the render commands.
class Quad_Fill {
    const void* buffer=nullptr;
    const void* base=nullptr;
    unsigned bytes=0;
    std::uint64_t serial=0,generation=0;
public:
    void Begin(const void* resource,const void* mapping,unsigned size,unsigned stride,
               std::uint64_t packet,std::uint64_t device) noexcept {
        *this={};
        if (!resource || !mapping || !size || stride!=24 || size%24 || !packet || !device) return;
        buffer=resource;
        base=mapping;
        bytes=size;
        serial=packet;
        generation=device;
    }
    bool Matches(const void* resource,const void* mapping,unsigned size,
                 std::uint64_t packet,std::uint64_t device) const noexcept {
        return base && resource==buffer && mapping==base && bytes==size &&
            packet==serial && device==generation;
    }
    bool Contains(const void* output,unsigned count) const noexcept {
        if (!base || !output || !count) return false;
        const auto offset=reinterpret_cast<std::uintptr_t>(output)-reinterpret_cast<std::uintptr_t>(base);
        return offset<bytes && !(offset%24) && count<=(bytes-offset)/96;
    }
};
// The owner must not publish a snapshot between a dynamic lock and
// its unlock. The fill callback may still be writing the returned bytes.
bool Has_Open_Uploads() noexcept;
// During an exceptional batch unwind, drop uncommitted scratch without
// attempting to decode incomplete semantic records or replay their bytes.
bool Discard_Upload(const void* buffer) noexcept;
// Register only a complete subrange of an owner-side staged vertex lock.
// False leaves the caller responsible for writing ordinary vertex bytes.
bool Stage_Quads(void* output,unsigned count,float alpha,std::uint64_t epoch,
                 const effects::Style* style=nullptr) noexcept;
}
