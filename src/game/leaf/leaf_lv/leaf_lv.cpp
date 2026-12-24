#include "game/simulation/frame_synchronizer.hpp"
// Original names unknown except the RTTI class names. See REPORT.txt for
// receiver/target evidence and the routines left unregistered.
#include "core/hook.hpp"
#include "game/leaf/leaf_lv/leaf_api_lv.hpp"

#include <cstddef>
#include <cstdint>

namespace {

// Steam call-result dispatch is owned by game/platform/steam_call_result.cpp.
// alRenderable parent link, initialized by 14013f590 and walked by
// 14013fde0/14013fe60. alBlob inherits this layout.
struct Renderable {
    std::uint8_t Padding[0xb0];
    void* Parent;
};
static_assert(offsetof(Renderable, Parent) == 0xb0);

// alTerrain's renderer is allocated by 14013eb30, constructed by 14018e060
// with the alD3dTerrainRender vtable 14081b610, and stored by 140133470.
struct Terrain {
    std::uint8_t Padding[0xd8];
    void* Renderer;
};
static_assert(offsetof(Terrain, Renderer) == 0xd8);
struct Render_Context {
    std::uint8_t Padding[0x14];
    std::uint8_t Flags;
};
static_assert(offsetof(Render_Context, Flags) == 0x14);

// Command-bar callback installed by 14030ae50 (argument 11), supplied as
// LAB_1400a3540 by 14004b250. That target reads no entry arguments and
// forwards to the void option-dialog actions 1400a3560/1400a2fe0.
using Command_Bar_Callback = void (*)(void*);
struct Command_Bar {
    std::uint8_t Padding[0x27f0];
    Command_Bar_Callback Options;
};
static_assert(offsetof(Command_Bar, Options) == 0x27f0);

template <typename Fn>
Fn Virtual_Slot(void* object, std::size_t slot) {
    return (*reinterpret_cast<Fn* const*>(object))[slot];
}


} // namespace

namespace leaf {

// Entry body and registration moved to game/platform native module.


void alTerrain_Submit_Render_LV(void* self, void* context) {
    if ((static_cast<Render_Context*>(context)->Flags & 1) != 0) {
        void* renderer = static_cast<Terrain*>(self)->Renderer;
        // alD3dTerrainRender slot 2, 14018ee70: (this, render context), void.
        Virtual_Slot<void (*)(void*, void*)>(renderer, 2)(renderer, context);
    }
}
REIMPL_REPLACE(0x140132350, leaf::alTerrain_Submit_Render_LV);








void Invoke_Command_Bar_Options_LV(void* self) {
    const auto callback = static_cast<Command_Bar*>(self)->Options;
    if (callback != nullptr) callback(self);
}
REIMPL_REPLACE(0x14030ac30, leaf::Invoke_Command_Bar_Options_LV);

void FrameSyncEvent_Execute_LV(void* self) {
 engine::simulation::Dispatch_Frame_Sync(self);
}
REIMPL_REPLACE(0x1404c1e50, leaf::FrameSyncEvent_Execute_LV);

} // namespace leaf
