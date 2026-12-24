#include "fog_resources.hpp"
namespace engine::graphics::fog {
std::uint8_t* Alpha_Table() noexcept {
    static std::uint8_t alpha[256]{};
    return alpha;
}
const char*& White_Texture_Name() noexcept {
    static const char* name="W_Generic_White.tga";
    return name;
}
}
