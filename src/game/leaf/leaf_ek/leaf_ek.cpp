#include "game/render/effect_include.hpp"
// Leaf group ek: small original virtual methods (VIRTUAL_ROUND.txt). Every
// function takes `this` first. Class names come from RTTI. The original
// method names are unknown for the slot functions, so each function is named
// <Class>_<What it does>.
#include <cstddef>
#include <cstdint>

#include "core/hook.hpp"

namespace leaf_ek {

// ---- alD3dIncludeHandler slot 1: Close --------------------------------------

// 0x1401ba6d0: alD3dIncludeHandler slot 1. This is ID3DInclude::Close(pData):
// when pData is not null it is freed through the game's operator delete
// (0x140769c94, one argument, no size). Returns 0 (S_OK) on every path. The
// `this` argument is not read.
std::int32_t alD3dIncludeHandler_Close(void* self, void* data) {
    return engine::graphics::Close_Effect_Include(self,data);
}

}  // namespace leaf_ek
