#include "game/ui/gui_manager_runtime.hpp"
#include "game/audio/sfx_manager.hpp"
#include "leaf_api_cw.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_bf/leaf_api_bf.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include <cstddef>
#include <cstdint>
#include <string>
#include "game/leaf/leaf_cz/leaf_api_cz.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
namespace leaf {
// Original name unknown; refreshes the sample counters in the active dialog.
void Refresh_Sample_Counts_CW() {
    const auto completed=leaf::Count_Entries_Type_2_Or_3(audio::Primary_Sound_Manager_Field<void,0x0>());
    const auto pending=Count_Pending_Notifications(audio::Primary_Sound_Manager_Field<void,0x0>());
    char buffer[128];
    static_cast<int>(leaf::Format_Narrow_Unbounded_Flagged_IY(buffer,"%d//%d//%d",pending,completed,*audio::Primary_Sound_Manager_Field<std::int32_t,0x78>()));
    alignas(std::wstring) std::byte storage[sizeof(std::wstring)];
    std::wstring* text;
    {const std::string narrow=buffer;text=static_cast<std::wstring*>(Construct_Wide_From_UTF8_BP(storage,&narrow));}
    {const std::string key="IDC_TEXT_SAMPLE_COUNTS";
     leaf::Set_Gadget_Text_NY(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a10b98),&key,text);}
    text->~basic_string();
}
REIMPL_REPLACE(0x14005d630,Refresh_Sample_Counts_CW);
}
