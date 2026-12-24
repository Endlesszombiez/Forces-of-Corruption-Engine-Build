#include "game/render/galactic_camera.hpp"
#include "game/modes/manager.hpp"
#include "leaf_api_cw.hpp"
#include "core/hook.hpp"
#include "game/statics/static_templates.hpp"
#include <cstddef>
#include <cstdint>
#include "game/statics/tiny_templates.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_op/leaf_api_op.hpp"
namespace {
struct DragModeCW;
struct DragModeVTableCW {
    void* Slots00[0xf0/8];std::uint8_t (*FirstMode)(DragModeCW*);std::uint8_t (*SecondMode)(DragModeCW*);
    void* Slots100[(0x1e8-0x100)/8];void* (*Camera)(DragModeCW*);
};
struct DragModeCW {DragModeVTableCW* VTable;std::uint8_t Unknown08[0x2c9];std::uint8_t BlockDrag;};
struct DragOwnerCW {std::uint8_t Unknown00[0xec];std::uint8_t DragActive;};
static_assert(offsetof(DragModeVTableCW,FirstMode)==0xf0 && offsetof(DragModeVTableCW,SecondMode)==0xf8 && offsetof(DragModeVTableCW,Camera)==0x1e8);
static_assert(offsetof(DragModeCW,BlockDrag)==0x2d1 && offsetof(DragOwnerCW,DragActive)==0xec);
DragModeCW* CurrentDragModeCW() {return *engine::modes::Manager_Field<DragModeCW*,0x38>();}
}
namespace leaf {
// Original name unknown. Start the mode-specific camera mouse gesture.
void Begin_Camera_Drag_CW(void* self) {
    auto* owner=static_cast<DragOwnerCW*>(self);
    if(auto* mode=CurrentDragModeCW()) {
        if(mode->BlockDrag==1)return;
        if(mode->VTable->FirstMode(mode)==1) {
            if(statics::Is_Key_Down<0x11>())leaf::Mark_Pending_OP(self);
            else {
                auto* current=CurrentDragModeCW();
                tiny::Store_Byte_Field<0x10d, 0x1>(current->VTable->Camera(current));
            }
            owner->DragActive=1;return;
        }
        if(auto* current=CurrentDragModeCW())if(current->VTable->SecondMode(current)==1)
            tiny::Store_Byte_Field<0x48, 0x1>(engine::graphics::Galactic_Camera<void>());
    }
    owner->DragActive=1;
}
REIMPL_REPLACE(0x140039170,Begin_Camera_Drag_CW);
}
