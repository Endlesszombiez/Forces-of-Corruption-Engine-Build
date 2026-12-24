#include "core/hook.hpp"
#include "game/render/model_hierarchy.hpp"
#include "game/render/model_access.hpp"
#include "game/statics/static_templates.hpp"
#include "game/leaf/leaf_mt/leaf_api_mt.hpp"
namespace leaf {
std::uint32_t ModelClass_Get_Bounds_MT(void* self, void* output) {
    if (!output) return 0;
    auto* out = static_cast<std::uint32_t*>(output);
    auto* model = static_cast<game::ModelHierarchyOwner*>(self)->Model;
    if (model) {
        // alRenderable slot 4; alHModel implementation 14012ef90 returns descriptor a12370.
        auto* type = model->VTable->Get_Type(model);
        while (type) {
            if (type == engine::graphics::Hierarchy_Type<game::RenderTypeDescriptor>()) {
                statics::Copy_Six_Ints<0x120>(reinterpret_cast<const std::uint8_t*>(model), out);
                return out[5]; // 14012dc60 leaves the final copied dword in eax.
            }
            type = type->Parent;
        }
    }
    // Default center is zero and half-extents are one. Preserve the original eax (2.0 bits).
    out[4] = 0x40000000; out[5] = 0x40000000;
    out[0] = 0; out[1] = 0; out[2] = 0;
    out[4] &= 0x7fffffff; out[3] = 0x40000000; out[5] &= 0x7fffffff;
    auto* floats = static_cast<float*>(output);
    floats[3] *= 0.5f; floats[5] *= 0.5f; floats[4] *= 0.5f;
    return 0x40000000;
}
REIMPL_REPLACE(0x140264920, leaf::ModelClass_Get_Bounds_MT);
}
