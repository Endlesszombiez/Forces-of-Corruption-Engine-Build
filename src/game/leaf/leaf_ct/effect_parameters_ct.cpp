#include "game/render/effect_parameters.hpp"
#include "leaf_api_ct.hpp"
#include "core/hook.hpp"
#include <cstddef>
#include <cstdint>
namespace leaf {
// Original name unknown. Owned parameter buffers are deleted; capacity stays.
void Clear_Effect_Parameter_Data_CT(void* self) {
    engine::graphics::Clear_Effect_Parameter_Values(self);
}
// Registered by render/effect_parameters.cpp.
}
