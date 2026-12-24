#pragma once
#include "game/foundation/campaign_record.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/ui/named_control.hpp"
#include <string>
#include <vector>

namespace engine::ui {
struct Tutorial_Menu_State {
    std::int32_t Dialog = -1;
    // Row ids index borrowed records even after the localized display names are sorted.
    std::vector<resources::Campaign_Record*> Maps;

    resources::Campaign_Record* Selected() const {
        if (Dialog == -1 || Maps.empty()) return nullptr;
        const std::string list("IDC_STAGING_MAP_LIST");
        auto id = Selected_Named_Listbox_Row_Id(Primary_GUI_Manager(), Dialog, &list);
        return id >= 0 && static_cast<std::size_t>(id) < Maps.size() ? Maps[id] : nullptr;
    }
};
inline Tutorial_Menu_State& Tutorial_Menu() {
    static Tutorial_Menu_State state;
    return state;
}
}
