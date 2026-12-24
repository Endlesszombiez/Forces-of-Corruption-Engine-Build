#include "game/render/memory_usage.hpp"
namespace engine::graphics {
namespace { float memory_usage=0; }
float* Memory_Usage_Field() noexcept { return &memory_usage; }
}
