#pragma once
#include <cstdint>

namespace engine::graphics::effects { struct Style; }
namespace engine::graphics::frames {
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
