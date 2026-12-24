#include "game/ui/battle_load.hpp"
#include "game/ui/dialog_activity.hpp"
#include "game/camera/motion_runtime.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/modes/manager.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/input/cursor_manager.hpp"
#include "leaf_api_cw.hpp"
#include "core/hook.hpp"
#include "game/statics/static_templates.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include <cstddef>
#include <cstdint>
#include "game/statics/tiny_templates.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_os/leaf_api_os.hpp"
#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
#include "game/leaf/leaf_pe/leaf_api_pe.hpp"
#include "game/leaf/leaf_uc/leaf_api_uc.hpp"
namespace {
struct DialogObjectCW {void** Vtable;std::uint8_t Gap08[0x290];void* Type;};
struct DialogModeCW {std::uint8_t Gap0[0x2a8];void* Type;};
static_assert(offsetof(DialogObjectCW,Type)==0x298 && offsetof(DialogModeCW,Type)==0x2a8);
}
namespace leaf {
// Original name unknown; closes the object dialog and restores its mode state.
void Close_Active_Object_Dialog_CW() {
    if(!engine::ui::Dialog_Activity().Battle_Load)return;
    if(auto* notification=*engine::ui::Battle_Load_Field<void*>(engine::ui::Battle_Load().Notification)) {
        leaf::Remove_Or_Fade_Audio_UC(audio::Primary_Sound_Manager_Field<void,0x0>(),notification,0.5f);
        *engine::ui::Battle_Load_Field<void*>(engine::ui::Battle_Load().Notification)=nullptr;
    }
    if(auto* object=*engine::ui::Battle_Load_Field<DialogObjectCW*>(engine::ui::Battle_Load().Object))
        (*engine::modes::Manager_Field<DialogModeCW*,0x38>())->Type=object->Type;
    Disable_Entry_By_Id_BP(engine::ui::Primary_GUI_Field<void,0>(),*engine::ui::Battle_Load_Field<std::int32_t>(engine::ui::Battle_Load().Dialog),1);
    *engine::ui::Battle_Load_Field<std::int32_t>(engine::ui::Battle_Load().Dialog)=-1;
    if(auto* object=*engine::ui::Battle_Load_Field<DialogObjectCW*>(engine::ui::Battle_Load().Object)) {
        reinterpret_cast<void(*)(void*)>(object->Vtable[1])(object);
        *engine::ui::Battle_Load_Field<void*>(engine::ui::Battle_Load().Object)=nullptr;
    }
    if(auto* transition=*engine::ui::Battle_Load_Field<void*>(engine::ui::Battle_Load().Preview)) {
        leaf::Clear_Preview_Scene_PC(transition);
        if(auto* current=*engine::ui::Battle_Load_Field<void*>(engine::ui::Battle_Load().Preview)) {
            leaf::Destroy_Preview_Scene_PE(current);
            reimpl::call<void>(0x140769c94,current,std::size_t{0x20});
        }
        *engine::ui::Battle_Load_Field<void*>(engine::ui::Battle_Load().Preview)=nullptr;
    }
    if(static_cast<std::uint8_t>(tiny::Get_Byte_Field<0x34a>(engine::camera::Motion_Field<void,0x0>()))) {
        auto* renderer=engine::input::Get_Cursor_Manager();
        leaf::Request_Cursor_Visibility_OS(renderer,std::int32_t{0});
    }
    *engine::simulation::Synchronizer_Field<std::uint8_t,0x34>()=0;
    *engine::ui::Battle_Load_Field<const char*>(engine::ui::Battle_Load().Progress_Control)=nullptr;
    engine::ui::Dialog_Activity().Battle_Load=0;
    *engine::ui::Battle_Load_Field<float>(engine::ui::Battle_Load().Progress_Base)=0.0f;
    *audio::Primary_Sound_Manager_Field<float,0x98>()=1.0f;
    *engine::ui::Battle_Load_Field<float>(engine::ui::Battle_Load().Progress_Max)=1.0f;
}
REIMPL_REPLACE(0x14008ddc0,Close_Active_Object_Dialog_CW);
}
