#include "core/hook.hpp"
#include "game/anim/matrix_math.hpp"
#include "game/render/transform_state.hpp"
#include "game/leaf/leaf_fu/leaf_api_fu.hpp"
#include "game/leaf/leaf_ll/leaf_api_ll.hpp"
#include "mesh_packet.hpp"
#include "mesh_world.hpp"
namespace {
using namespace engine::graphics::shader_jobs;
void Shader_Inverse(void* output, float* determinant, const void* matrix) noexcept {
    auto serial=[&]() noexcept { engine::math::Matrix_Inverse(output,determinant,matrix); };
    if (!scene || !active || determinant || !scene->Resolve({Op::Inverse,matrix},output,serial)) serial();
}
void Shader_Product(void* output, const void* left, const void* right) noexcept {
    auto serial=[&]() noexcept { engine::math::Matrix_Multiply(output,left,right); };
    if (!scene || !active || !scene->Resolve({Op::Product,left,right},output,serial)) serial();
    if (auto* capture=engine::graphics::mesh_world::active;
        capture && capture->serial==engine::graphics::frames::Serial()) {
        auto& transforms=engine::graphics::Transforms();
        if (left==transforms.World_Upload && right==transforms.View)
            capture->products.View(left,right,output);
        else if (left==transforms.Matrices[3] && right==transforms.Projection)
            capture->products.Project(left,right,output);
    }
}
}
namespace leaf {
// Native D3D9-layout matrix caches. Recovered dirty-flag flow is retained;
// matrix arithmetic and storage are independent of the original image.

// ---- 0x14017f7c0 -----------------------------------------------------------
// Original name unknown. Dirty flag 0x140a6eb62. When set, computes the inverse
// of 0x140a6eee4 into 0x140a6f31c (D3DX helper 0x1407a87cd(out, 0, src)) and
// clears the flag. Returns 0x140a6f31c.
void* Cached_Inverse_Of_EEE4() {
    std::uint8_t& dirty = *engine::graphics::Transform_Field<std::uint8_t,0x2>();
    void* out = engine::graphics::Transform_Field<void,0x7bc>();
    if (dirty != 0) {
        Shader_Inverse( out, nullptr,
                            engine::graphics::Transform_Field<void,0x384>());
        dirty = 0;
    }
    return out;
}

// ---- 0x14017f810 -----------------------------------------------------------
// Original name unknown. Dirty flag 0x140a6eb68. When set, computes
// 0x140a6eee4 * 0x140a6ef24 into 0x140a6f49c (helper 0x1407a87c7(out, a, b))
// and clears the flag. Returns 0x140a6f49c.
void* Cached_Product_EEE4_EF24() {
    std::uint8_t& dirty = *engine::graphics::Transform_Field<std::uint8_t,0x8>();
    void* out = engine::graphics::Transform_Field<void,0x93c>();
    if (dirty != 0) {
        Shader_Product( out, engine::graphics::Transform_Field<void,0x384>(),
                            engine::graphics::Transform_Field<void,0x3c4>());
        dirty = 0;
    }
    return out;
}

// ---- 0x14017f8b0 -----------------------------------------------------------
// Original name unknown. Dirty flag 0x140a6eb64. When set, computes the inverse
// of 0x140a6eea4 into 0x140a6f39c (helper 0x1407a87cd(out, 0, src)), then
// transposes it in place (helper 0x1407a87c1(out, out)) and clears the flag.
// Returns 0x140a6f39c.
void* Cached_Transposed_Inverse_EEA4() {
    std::uint8_t& dirty = *engine::graphics::Transform_Field<std::uint8_t,0x4>();
    void* out = engine::graphics::Transform_Field<void,0x83c>();
    if (dirty != 0) {
        Shader_Inverse( out, nullptr,
                            engine::graphics::Transform_Field<void,0x344>());
        engine::math::Matrix_Transpose( out, out);
        dirty = 0;
    }
    return out;
}

// ---- 0x14017f910 -----------------------------------------------------------
// Original name unknown. Dirty flag 0x140a6eb65. When set, computes
// 0x140a6eea4 * 0x140a6eee4 into 0x140a6f3dc (helper 0x1407a87c7(out, a, b))
// and clears the flag. Returns 0x140a6f3dc.
void* Cached_Product_EEA4_EEE4() {
    std::uint8_t& dirty = *engine::graphics::Transform_Field<std::uint8_t,0x5>();
    void* out = engine::graphics::Transform_Field<void,0x87c>();
    if (dirty != 0) {
        Shader_Product( out, engine::graphics::Transform_Field<void,0x344>(),
                            engine::graphics::Transform_Field<void,0x384>());
        dirty = 0;
    }
    return out;
}

// ---- 0x14017f960 -----------------------------------------------------------
// Original name unknown. Dirty flag 0x140a6eb66. When set, first refreshes
// 0x140a6f3dc as in the routine above if its flag 0x140a6eb65 is set (that flag
// is cleared either way), then computes 0x140a6f3dc * 0x140a6ef24 into
// 0x140a6f41c and clears the flag. Returns 0x140a6f41c.
void* Cached_Product_Of_D_And_EF24() {
    std::uint8_t& dirty = *engine::graphics::Transform_Field<std::uint8_t,0x6>();
    void* out = engine::graphics::Transform_Field<void,0x8bc>();
    if (dirty != 0) {
        std::uint8_t& dirty_d = *engine::graphics::Transform_Field<std::uint8_t,0x5>();
        if (dirty_d != 0) {
            Shader_Product( engine::graphics::Transform_Field<void,0x87c>(),
                                engine::graphics::Transform_Field<void,0x344>(), engine::graphics::Transform_Field<void,0x384>());
        }
        dirty_d = 0;
        Shader_Product( out, engine::graphics::Transform_Field<void,0x87c>(),
                            engine::graphics::Transform_Field<void,0x3c4>());
        dirty = 0;
    }
    return out;
}

// ---- 0x14017f9e0 -----------------------------------------------------------
// Original name unknown. Dirty flag 0x140a6eb67. When set, refreshes 0x140a6f3dc
// as above if flag 0x140a6eb65 is set (cleared either way), then computes the
// inverse of 0x140a6f3dc into 0x140a6f45c and clears the flag. Returns
// 0x140a6f45c.
void* Cached_Inverse_Of_D() {
    std::uint8_t& dirty = *engine::graphics::Transform_Field<std::uint8_t,0x7>();
    void* out = engine::graphics::Transform_Field<void,0x8fc>();
    if (dirty != 0) {
        std::uint8_t& dirty_d = *engine::graphics::Transform_Field<std::uint8_t,0x5>();
        if (dirty_d != 0) {
            Shader_Product( engine::graphics::Transform_Field<void,0x87c>(),
                                engine::graphics::Transform_Field<void,0x344>(), engine::graphics::Transform_Field<void,0x384>());
        }
        dirty_d = 0;
        Shader_Inverse( out, nullptr,
                            engine::graphics::Transform_Field<void,0x87c>());
        dirty = 0;
    }
    return out;
}

// ---- 0x14017fa70 -----------------------------------------------------------
// Original name unknown. Dirty flag 0x140a6eb69 is cleared on entry. When it
// was set and flag 0x140a6eb63 is also set, the inverse of 0x140a6eea4 is
// stored in 0x140a6f35c (helper 0x1407a87cd(out, 0, src)); flag 0x140a6eb63 is
// cleared either way. Then 0x140a6f4dc * 0x140a6f35c is stored in 0x140a6f4ec
// (helper 0x1407a87bb(out, a, b)). Returns 0x140a6f4ec.
void* Cached_Product_4DC_35C() {
    std::uint8_t& dirty = *engine::graphics::Transform_Field<std::uint8_t,0x9>();
    void* out = engine::graphics::Transform_Field<void,0x98c>();
    if (dirty != 0) {
        dirty = 0;
        std::uint8_t& dirty_inverse = *engine::graphics::Transform_Field<std::uint8_t,0x3>();
        if (dirty_inverse != 0) {
            Shader_Inverse( engine::graphics::Transform_Field<void,0x7fc>(),
                                nullptr, engine::graphics::Transform_Field<void,0x344>());
        }
        dirty_inverse = 0;
        engine::math::Vector4_Transform( out, engine::graphics::Transform_Field<void,0x97c>(),
                            engine::graphics::Transform_Field<void,0x7fc>());
    }
    return out;
}

void* Get_Lazy_Inverse_Matrix() {
    std::uint8_t* dirty = engine::graphics::Transform_Field<std::uint8_t,0x3>();
    void* matrix = engine::graphics::Transform_Field<void,0x7fc>();
    if (*dirty != 0) {
        Shader_Inverse( matrix, nullptr,
                            engine::graphics::Transform_Field<void,0x344>());
        *dirty = 0;
    }
    return matrix;
}

}
REIMPL_REPLACE(0x14017f7c0, leaf::Cached_Inverse_Of_EEE4);
REIMPL_REPLACE(0x14017f810, leaf::Cached_Product_EEE4_EF24);
REIMPL_REPLACE(0x14017f8b0, leaf::Cached_Transposed_Inverse_EEA4);
REIMPL_REPLACE(0x14017f910, leaf::Cached_Product_EEA4_EEE4);
REIMPL_REPLACE(0x14017f960, leaf::Cached_Product_Of_D_And_EF24);
REIMPL_REPLACE(0x14017f9e0, leaf::Cached_Inverse_Of_D);
REIMPL_REPLACE(0x14017fa70, leaf::Cached_Product_4DC_35C);
REIMPL_REPLACE(0x14017f860, leaf::Get_Lazy_Inverse_Matrix);
