#include "game/render/render_state.hpp"
#include "game/render/device_cache.hpp"
#include "game/render/transform_state.hpp"
#include "game/render/device_state.hpp"
// Leaf group fu: device render-state wrapper and cached D3DX matrices. The
// device is the global object at 0x140a6d480 (IDirect3DDevice9); its vtable
// slot is the offset / 8, as in the other leaf groups. Original names are
// unknown for all routines here.

#include "core/hook.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_fu/leaf_api_fu.hpp"

#include <cstdint>
#include <cstring>

namespace leaf {
namespace {

// IDirect3DDevice9 method used here (slot 0x218 / 8 = 67).
using Device_Set_Texture_Stage_State_Fn = std::int32_t (*)(void*, std::uint32_t, std::uint32_t,
                                                           std::uint32_t);

// Object at global 0x140a6d480 (the device).
void* Device() {
    return *engine::graphics::Device_Field<void*>();
}

// The bits of a float argument (movd), kept exactly as the original passes them.
std::uint32_t Float_Bits(float value) {
    std::uint32_t bits = 0;
    std::memcpy(&bits, &value, sizeof bits);
    return bits;
}

}  // namespace

// ---- 0x140177b90 -----------------------------------------------------------
// Original name unknown. Increments the counter at 0x140a72754, then tail-jumps
// to device slot 0x218 (SetTextureStageState) with (device, stage, type, value
// bits), where the float value arrives in xmm2. It returns that HRESULT.


// 0x140177aa0 (added in review; callee now exported). Original name unknown.
// Counts the call (0x140a72754) and, when the cached value of render state
// `state` (dword table at 0x140a70b30) differs, stores it and calls the
// device's SetRenderState (vtable slot 57) with the float's bits. Then, when
// the byte at 0x140a6e655 is set and state 0x89 was set to 1, runs the
// one-time setup 0x140197540.
// Returns the SetRenderState HRESULT left in rax (0 on a cache hit, where
// the original leaves its entry rax); 0x140196b20 tail-jumps here.
std::int32_t Set_Render_State_Cached(std::int32_t state, float value) {
    std::int32_t result = 0;
    ++*engine::graphics::Device_Cache_Field<std::int32_t,0x1d04>();
    const std::uint32_t bits = Float_Bits(value);
    std::uint32_t* cache = engine::graphics::Device_Cache_Field<std::uint32_t,0xe0>();
    if (bits != cache[state]) {
        cache[state] = bits;
        void* device = Device();
        using SetRenderStateFn = std::int32_t (*)(void*, std::uint32_t, std::uint32_t);
        auto* vtable = *static_cast<SetRenderStateFn**>(device);
        result = vtable[57](device, static_cast<std::uint32_t>(state), bits);
    }
    if (*engine::graphics::Lighting_Workaround_Storage() != 0 && state == 0x89 && bits == 1) {
        One_Time_Setup_Table();
    }
    return result;
}
}  // namespace leaf

REIMPL_REPLACE(0x140177aa0, leaf::Set_Render_State_Cached);
