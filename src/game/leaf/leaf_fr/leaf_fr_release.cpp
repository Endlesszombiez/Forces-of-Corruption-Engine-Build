#include "game/ui/staging_menu.hpp"
#include "game/ui/tutorial_menu.hpp"
#include "game/ui/video_options.hpp"
#include "game/ui/gui_manager_runtime.hpp"
// Leaf group fr: flag-gated shutdown and release steps, a close-dialog step and
// a 36-byte global copy. Original names are unknown for all of them; the names
// describe what each routine does.

#include "core/hook.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"

#include <cstddef>
#include <cstdint>
#include "game/leaf/leaf_lz/leaf_api_lz.hpp"
#include "game/leaf/leaf_mp/leaf_api_mp.hpp"
#include "game/leaf/leaf_ou/leaf_api_ou.hpp"
#include "game/leaf/leaf_pa/leaf_api_pa.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"

namespace leaf_fr {
namespace {

// Object whose field at +0xa0 is the tutorial state passed to 0x14032edd0.
struct Tutorial_Manager {
    std::uint8_t Unknown00[0xa0];
    std::uint8_t Tutorial[1];
};
static_assert(offsetof(Tutorial_Manager, Tutorial) == 0xa0);

// 36-byte block copied with a plain struct assignment (the original uses two
// 16-byte moves and one dword move over the same bytes).
struct Block_36 {
    std::uint8_t Bytes[0x24];
};
static_assert(sizeof(Block_36) == 0x24);

// ---- 0x1400e4a40 -----------------------------------------------------------
void Shutdown_Subsystem_62180() {
    auto& menu = engine::ui::Tutorial_Menu();
    if (menu.Dialog == -1) return;
    menu.Maps.clear();
    leaf::Clear_Render_Rectangles_MP();
    leaf::Clear_Global_Draw_Text_OU();
    leaf::Clear_Global_Texture_Rectangles_PA();
    leaf::Disable_Entry_By_Id_BP(engine::ui::Primary_GUI_Manager(), menu.Dialog, true);
    menu.Dialog = -1;
}

// ---- 0x1400f2640 -----------------------------------------------------------
// Original name unknown. When the active byte at 0x140a6222d is set, calls
// 0x1400fc9a0, 0x1400fca60 and 0x140102170 (none reads arguments), disables the
// entry whose id is at 0x140a11e28, sets that id to -1 and clears the byte.
void Shutdown_Subsystem_6222d() {
    auto& lobby = engine::ui::Skirmish();
    if (lobby.Dialog == -1) return;
    leaf::Clear_Global_Draw_Text_OU();
    leaf::Clear_Global_Texture_Rectangles_PA();
    leaf::Release_Preview_Texture_LZ();
    leaf::Disable_Entry_By_Id_BP(engine::ui::Primary_GUI_Field<void,0>(),
                                 lobby.Dialog, true);
    lobby.Dialog = -1;
    lobby.Maps.clear();
    lobby.Selected = nullptr;
}

// ---- 0x1401274d0 -----------------------------------------------------------
// Original name unknown. When the active byte at 0x140a62620 is set: frees the
// pointer at 0x140a62628 (if non-null, then clears it), disables the entry whose
// id is at 0x140a12318, sets that id to -1 and clears the active byte. The
// original's delete call leaves edx untouched; operator delete takes the pointer
// only.
void Release_Buffer_And_Slot_12318() {
    if (engine::ui::Video_Options().Active == 0) {
        return;
    }
    void* buffer = engine::ui::Video_Options().Resolutions;
    if (buffer != nullptr) {
        foundation::Deallocate(buffer);
        engine::ui::Video_Options().Resolutions = nullptr;
    }
    leaf::Disable_Entry_By_Id_BP(engine::ui::Primary_GUI_Field<void,0>(),
                                 engine::ui::Video_Options().Id, true);
    engine::ui::Video_Options().Id = -1;
    engine::ui::Video_Options().Active = 0;
}

// ---- 0x1400f4840 -----------------------------------------------------------
// Original name unknown. Copies the 36-byte global block at 0x140a621e8 to
// 0x140a622b8 (no overlap).
void Copy_Global_Block_36() {
    *reimpl::at<Block_36>(0x140a622b8) = *reimpl::at<Block_36>(0x140a621e8);
}

}  // namespace

void Copy_Global_Block_36_Entry() {
    Copy_Global_Block_36();
}

}  // namespace leaf_fr

REIMPL_REPLACE(0x1400e4a40, leaf_fr::Shutdown_Subsystem_62180);
REIMPL_REPLACE(0x1400f2640, leaf_fr::Shutdown_Subsystem_6222d);
REIMPL_REPLACE(0x1401274d0, leaf_fr::Release_Buffer_And_Slot_12318);
REIMPL_REPLACE(0x1400f4840, leaf_fr::Copy_Global_Block_36);

namespace engine::ui {void Close_Video_Options(){leaf_fr::Release_Buffer_And_Slot_12318();}}

namespace engine::ui { void Close_Skirmish() { leaf_fr::Shutdown_Subsystem_6222d(); } }
