#include "game/render/effect_state_manager.hpp"
// alD3dEffectStateManager virtual methods. The vtable (0x14081b158) is
// IUnknown-shaped: slot 0 QueryInterface, slot 2 Release. The other slots
// forward their dword arguments to original routines and return S_OK.
#include <cstdint>

#include "core/hook.hpp"
#include "game/leaf/leaf_ak/leaf_api_ak.hpp"
#include "game/leaf/leaf_dl/leaf_dl.hpp"
#include "game/leaf/leaf_ag/leaf_api_ag.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_mf/leaf_api_mf.hpp"
#include "game/leaf/leaf_ms/leaf_api_ms.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"

namespace leaf_dl {

namespace {

// IUnknown: {00000000-0000-0000-C000-000000000046}.
constexpr Guid kIidUnknown{0x0000000000000000ull, 0x46000000000000c0ull};
// Second accepted IID, as its two qwords (the original compares them inline).
constexpr Guid kIidSecond{0x4fa76dbc79aab587ull, 0xcec58117fa37de82ull};

constexpr std::int32_t kS_OK = 0;
constexpr std::int32_t kE_NOINTERFACE = static_cast<std::int32_t>(0x80004002u);

}  // namespace

// Slot 0. Accepts IUnknown or the second IID (either qword pair in full).
// On a match *ppv = this and the result is S_OK; otherwise *ppv = null and
// E_NOINTERFACE. Native successful queries acquire the required COM reference.
std::int32_t alD3dEffectStateManager_QueryInterface(AlD3dEffectStateManager* self, const Guid* riid,
                                                    void** ppv) {
    return reinterpret_cast<engine::graphics::Effect_State_Manager*>(self)->QueryInterface(*reinterpret_cast<const GUID*>(riid),ppv);
}
REIMPL_REPLACE(0x1401b5240, leaf_dl::alD3dEffectStateManager_QueryInterface);

// Slot 2. Releases one reference. When the count reaches zero the object
// is freed through the native allocator with a 16-byte
// sized delete. Returns the count that remains (zero when freed).
std::uint32_t alD3dEffectStateManager_Release(AlD3dEffectStateManager* self) {
    return reinterpret_cast<engine::graphics::Effect_State_Manager*>(self)->Release();
}
REIMPL_REPLACE(0x1401b52a0, leaf_dl::alD3dEffectStateManager_Release);

// Slot 6. Forwards two dwords (arguments 2 and 3) to 0x140177bf0.
std::int32_t alD3dEffectStateManager_Forward_Pair_Slot6(AlD3dEffectStateManager*, std::uint32_t a,
                                                       std::uint32_t b) {
    leaf::Forward_U32_U32_To_Global_Slot53(a, b);
    return kS_OK;
}
REIMPL_REPLACE(0x1401b5330, leaf_dl::alD3dEffectStateManager_Forward_Pair_Slot6);

// Slot 7. Forwards two dwords to 0x140177a30.
std::int32_t alD3dEffectStateManager_Forward_Pair_Slot7(AlD3dEffectStateManager*, std::uint32_t a,
                                                       std::uint32_t b) {
    leaf::Set_Render_State_MS(a, b);
    return kS_OK;
}
REIMPL_REPLACE(0x1401b5350, leaf_dl::alD3dEffectStateManager_Forward_Pair_Slot7);

// Slot 9. Forwards three dwords to 0x140177b60.
std::int32_t alD3dEffectStateManager_Forward_Triple_Slot9(AlD3dEffectStateManager*, std::uint32_t a,
                                                         std::uint32_t b, std::uint32_t c) {
    leaf::Count_And_Forward_Three_To_Global_Slot67(a, b, c);
    return kS_OK;
}
REIMPL_REPLACE(0x1401b5390, leaf_dl::alD3dEffectStateManager_Forward_Triple_Slot9);

// Slot 10. Forwards three dwords to 0x140177b10.
std::int32_t alD3dEffectStateManager_Forward_Triple_Slot10(AlD3dEffectStateManager*, std::uint32_t a,
                                                          std::uint32_t b, std::uint32_t c) {
    leaf::Cache_Sampler_State_MF(a, b, c);
    return kS_OK;
}
REIMPL_REPLACE(0x1401b53b0, leaf_dl::alD3dEffectStateManager_Forward_Triple_Slot10);

// Slot 12. Forwards one dword to 0x140177db0.
std::int32_t alD3dEffectStateManager_Forward_Single_Slot12(AlD3dEffectStateManager*, std::uint32_t a) {
    leaf::Set_Global_FVF_RX(a);
    return kS_OK;
}
REIMPL_REPLACE(0x1401b5410, leaf_dl::alD3dEffectStateManager_Forward_Single_Slot12);

}  // namespace leaf_dl
