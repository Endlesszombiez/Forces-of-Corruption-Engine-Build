#include "game/ui/dialog_activity.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/players/registry_access.hpp"
#include "leaf_api_cw.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_gz/leaf_api_gz.hpp"
#include "game/leaf/leaf_api.hpp"
#include <bit>
#include <cstdint>
#include <string>
namespace leaf {
std::int32_t Count_Flagged62_And_180(void* self); // shared0x140294b80
// Original names unknown. These helpers update the active disconnect dialog.
void Set_Disconnect_Kick_Buttons_CW(std::uint8_t enabled) {
    const auto players=Count_Flagged62_And_180(::players::Primary_Field<void>());
    if(players<=2 && enabled)return;
    const auto count=std::bit_cast<std::int32_t>(std::uint32_t(players)-1u);
    for(std::int64_t index=0;index<std::int64_t(count);++index) {
        const std::string key=reimpl::at<const char*>(0x140a11370)[index];
        reimpl::call<void>(enabled?0x1401c2a40:0x1401c29e0,engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a112c0),&key);
    }
}
REIMPL_REPLACE(0x14009c3c0,Set_Disconnect_Kick_Buttons_CW);
void Append_Disconnect_Chat_CW(const std::wstring* message,const void* color) {
    if(!engine::ui::Dialog_Activity().Disconnect)return;
    const std::string key="IDC_DISCONNECT_CHAT_LIST";
    auto* next=reimpl::at<std::uint32_t>(0x140a61e74);const auto index=*next;++*next;
    leaf::Dispatch_Named_Dialog_Entry_Thunk(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a112c0),&key,const_cast<std::wstring*>(message),index,const_cast<void*>(color),const_cast<void*>(color),std::uint32_t{0},std::uint8_t{0},std::uint8_t{1},std::uintptr_t{0});
}
REIMPL_REPLACE(0x14009baa0,Append_Disconnect_Chat_CW);
}
