#include "game/ui/gui_manager_runtime.hpp"
#include "game/platform/steam_lobby.hpp"
#include "leaf_api_cw.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/statics/static_templates.hpp"
#include <cstdint>
#include "game/leaf/leaf_cz/leaf_api_cz.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_wh/leaf_api_wh.hpp"
namespace leaf {
void Close_Load_Game_Dialog_CW() {
    if(!*reimpl::at<std::uint8_t>(0x140a6207d))return;
    Disable_Entry_By_Id_BP(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a11adc),1);
    *reimpl::at<std::int32_t>(0x140a11adc)=-1;
    if(*reimpl::at<std::uint8_t>(0x140a6207e)) {
        leaf::Broadcast_Save_Game_Selection_WH(*reimpl::at<std::int32_t>(0x140a11ae0));
    } else {
        auto* lobby=static_cast<void*>(engine::steam::Get_Lobby());
        leaf::Set_Id_And_Refresh(lobby,*reimpl::at<std::int32_t>(0x140a11ae0));
    }
    *reimpl::at<std::uint8_t>(0x140a6207d)=0;
}
REIMPL_REPLACE(0x1400ce370,Close_Load_Game_Dialog_CW);
}
