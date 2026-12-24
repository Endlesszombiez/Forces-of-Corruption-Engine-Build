#include "deferred_dialog.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/leaf/leaf_ao/leaf_api_ao.hpp"
#include "core/hook.hpp"
namespace engine::ui {
namespace {constinit Deferred_Dialog_State state;}
Deferred_Dialog_State& Deferred_Dialog() noexcept {return state;}
bool Deferred_Dialog_Ready() {
    if(!Deferred_Dialog().Active) return false;
    return leaf::Entry_Float_Is_One(Primary_GUI_Manager(),Deferred_Dialog().Id);
}
}
REIMPL_REPLACE(0x14009acb0,engine::ui::Deferred_Dialog_Ready);
