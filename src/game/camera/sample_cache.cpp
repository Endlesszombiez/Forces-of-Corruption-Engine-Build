#include "sample_cache.hpp"
namespace engine::camera {
namespace {
// Original a2ab08: published before sampling callbacks, retained on exceptions.
constinit std::int32_t last_sampled_frame{-1};
}
std::int32_t& Last_Sampled_Frame() noexcept {return last_sampled_frame;}
}
