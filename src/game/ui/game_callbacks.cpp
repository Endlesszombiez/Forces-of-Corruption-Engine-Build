#include "game/ui/land_auto_resolve.hpp"
#include "game/ui/dialog_activity.hpp"
#include "game/ui/game_callbacks.hpp"
#include "game/modes/manager.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/statics/static_templates.hpp"
#include "core/hook.hpp"
#include <array>
#include <stdexcept>
#include "game/leaf/leaf_vj/leaf_api_vj.hpp"
#include "game/leaf/leaf_tt/leaf_api_tt.hpp"
#include "game/leaf/leaf_tg/leaf_api_tg.hpp"
#include "game/leaf/leaf_vd/leaf_api_vd.hpp"
#include "game/leaf/leaf_ym/leaf_api_ym.hpp"
#include "game/leaf/leaf_ys/leaf_api_ys.hpp"
#include "game/leaf/leaf_ws/leaf_api_ws.hpp"
#include "game/leaf/leaf_zp/leaf_api_zp.hpp"
#include "game/leaf/leaf_zv/leaf_api_zv.hpp"
#include "game/leaf/leaf_ve/leaf_api_ve.hpp"

namespace engine::ui {
namespace {
constexpr std::array<std::uintptr_t,19> SlotIds{
    0x140b155f8,0x140b15600,0x140b15608,0x140b15610,
    0x140b15618,0x140b15620,0x140b15628,0x140b15630,
    0x140b15638,0x140b15640,0x140b15648,0x140b15650,
    0x140b15658,0x140b15660,0x140b311c8,0x140b311d0,
    0x140b311d8,0x140b311e0,0x140b311e8
};
std::array<void*,SlotIds.size()> Slots{};
template<class F>void Set(std::uintptr_t id,F callback) {
    Game_Callback_Slot(id)=reinterpret_cast<void*>(callback);
}
}
void*& Game_Callback_Slot(std::uintptr_t id) {
    if(id==0x140b15488) return *engine::modes::Manager_Field<void*,0xa8>();
    for(std::size_t i=0;i<SlotIds.size();++i)if(SlotIds[i]==id)return Slots[i];
    throw std::invalid_argument("Unknown game callback slot");
}
bool Game_Callback_Blocks(std::uintptr_t id) {
    // Recovered predicates return a byte; some recovered consumers declared a
    // wider return. Only the observed low byte decides whether it blocks.
    auto callback=*Game_Callback_Field<std::uint32_t(*)()>(id);
    return callback && static_cast<std::uint8_t>(callback())!=0;
}
void Notify_Space_Battle_Callback(std::uintptr_t id) {
    if(Game_Callback_Blocks(0x140b15618)) {
        auto callback=*Game_Callback_Field<void(*)()>(id);
        if(callback)callback();
    }
}
// These are existing recovered callback bodies, including guarded dependencies
// inside their dialogs. Installation alone does not prove callback execution.
void Release_Land_Auto_Resolve() {
    auto& state=Land_Auto_Resolve();if(!state.Active)return;
    reimpl::call<void>(0x1401c1d20,engine::ui::Primary_GUI_Manager(),static_cast<std::uint32_t>(state.Dialog),true);
    state.Dialog=-1;state.Active=0;
}
void Install_Land_Battle_Callbacks() {
    Set(0x140b155f8,&Land_Auto_Resolve_Activity);
    Set(0x140b15600,&Release_Land_Auto_Resolve);
    Set(0x140b15608,&leaf::Set_Auto_Resolve_Forces_VJ);
    Set(0x140b15610,&leaf::Refresh_Auto_Resolve_Forces_TT);
}
REIMPL_REPLACE(0x140084a70,Install_Land_Battle_Callbacks);
void Install_Space_Battle_Callbacks() {
    Set(0x140b15618,&tiny::Get_Global_Byte<0x140a61f00>);
    Set(0x140b15620,&statics::Release_Global_Registration<0x140a61f00,0x140a78510,0x140a11518,0x1401c1d20>);
    Set(0x140b15628,&leaf::Set_Auto_Resolve_Context_VJ);
    Set(0x140b15630,&leaf::Refresh_Auto_Resolve_Forces_TG);
}
REIMPL_REPLACE(0x1400a9800,Install_Space_Battle_Callbacks);
void Install_Auto_Resolve_Vote_Callbacks() {
    Set(0x140b15638,&leaf::Initialize_Auto_Resolve_Vote_VD);
    Set(0x140b15640,&tiny::Get_Global_Byte<0x140a61c38>);
}
REIMPL_REPLACE(0x140086ff0,Install_Auto_Resolve_Vote_Callbacks);
void Install_Story_Payload_Callbacks() {
    Set(0x140b311c8,&leaf::Show_Story_Dialog_YM);
    Set(0x140b311d0,&tiny::Get_Global_Byte<0x140a622e0>);
}
REIMPL_REPLACE(0x140105240,Install_Story_Payload_Callbacks);
void Install_Story_Summary_Callbacks() {
    Set(0x140b311d8,&leaf::Show_Story_Summary_YS);
    Set(0x140b311e0,&tiny::Get_Global_Byte<0x140a62320>);
    Set(0x140b311e8,&leaf::Close_Story_Dialog_WS);
}
REIMPL_REPLACE(0x140107b70,Install_Story_Summary_Callbacks);
void Install_Battle_Load_Callbacks() {
    Set(0x140b15648,&leaf::Activate_Battle_Load_ZP);
    Set(0x140b15650,&engine::ui::Battle_Load_Activity);
    Set(0x140b15488,&leaf::Activate_Battle_Load_Record_ZP);
}
REIMPL_REPLACE(0x14008e880,Install_Battle_Load_Callbacks);
void Install_Battle_Result_Callbacks() {
    Set(0x140b15658,&leaf::Open_Battle_End_Dialog_ZV);
    Set(0x140b15660,&leaf::Show_Auto_Resolve_Result_VE);
}
REIMPL_REPLACE(0x140085380,Install_Battle_Result_Callbacks);
}
