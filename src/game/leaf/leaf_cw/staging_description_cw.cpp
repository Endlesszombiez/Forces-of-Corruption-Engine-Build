#include "leaf_api_cw.hpp"
#include "core/hook.hpp"
#include "game/ui/staging_menu.hpp"
#include "game/ui/control_images.hpp"
#include "game/ui/control_notification.hpp"
#include "game/render/player_palette.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include "game/leaf/leaf_vz/leaf_api_vz.hpp"

namespace engine::ui {
void Refresh_Campaign_Preview(int dialog, resources::Campaign_Record* record) {
    if (!record) return;
    auto* gui = engine::ui::Primary_GUI_Manager();
    const std::string text("IDC_CAMPAIGN_DESCRIPTION"), image("IDC_IMAGE"), background("Galactic_Back.tga");
    game_stl::WString description{};
    engine::ui::Control_Wide_Guard cleanup(description);
    leaf::Get_Localized_Name_VZ(record, &description);
    leaf::Set_Gadget_Text_NY(gui, dialog, &text, &description);

    // Campaign and tutorial dialogs use the galactic branch of the map preview (0x1400facb0).
    // Use the selected record directly so the markers match the sorted row.
    const auto* rgb = engine::graphics::Palette_Color(1);
    const float tint[4] = {rgb[0], rgb[1], rgb[2], 1.0f};
    leaf::Set_Gadget_Image_By_Name_BS(gui, dialog, &image, &background, tint, 2, 1);
    engine::ui::Rebuild_Control_Images(record, dialog, "IDC_IMAGE");
}
}
namespace leaf {
void Refresh_Staging_Map_Description_CW() {
    auto& menu = engine::ui::Tutorial_Menu();
    engine::ui::Refresh_Campaign_Preview(menu.Dialog, menu.Selected());
}
REIMPL_REPLACE(0x1400e4c70,Refresh_Staging_Map_Description_CW);
}
