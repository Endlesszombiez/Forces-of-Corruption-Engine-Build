#pragma once

namespace engine::graphics::frames {
// The owner must not publish a snapshot between a dynamic lock and
// its unlock. The fill callback may still be writing the returned bytes.
bool Has_Open_Uploads() noexcept;
}
