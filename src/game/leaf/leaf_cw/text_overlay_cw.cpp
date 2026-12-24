#include "game/ui/ui_scenes.hpp"
#include "game/text/font_manager.hpp"
#include "leaf_api_cw.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <string>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_vs/leaf_api_vs.hpp"
namespace {
struct TextOverlayCW {std::uint8_t Enabled;std::uint8_t Gap01[7];void* Font;std::uint8_t Gap10[8];void** Items;std::int32_t Count;std::uint32_t Allocation;};
static_assert(offsetof(TextOverlayCW,Font)==8 && offsetof(TextOverlayCW,Items)==0x18 && offsetof(TextOverlayCW,Count)==0x20 && offsetof(TextOverlayCW,Allocation)==0x24);
}
namespace leaf {
// Original name unknown. Disabling destroys the renderables but retains font
// and vector storage; repeated enable requests normalize Enabled to one.
void Set_Text_Overlay_Enabled_CW(void* object,std::uint8_t enabled) {
    auto* self=static_cast<TextOverlayCW*>(object);
    if(enabled) {
        if(!self->Font) {
            const std::string name="Fixedsys";
            self->Font=static_cast<void*>(leaf::Find_Or_Load_Font_VS(engine::text::Font_Manager(),&name,std::uint32_t{9},std::uint8_t{0},std::uint8_t{0},std::uint8_t{0},1.0f));
        }
        self->Enabled=1;return;
    }
    if(self->Enabled)while(self->Count!=0) {
        Remove_From_Six_Render_Lists_CE(engine::ui::Overlay_UI_Scene<void*>(),self->Items[0]);
        auto* item=self->Items[0];
        if(item)reinterpret_cast<void(*)(void*,std::uint32_t)>((*static_cast<void***>(item))[0])(item,1);
        const auto count=self->Count;
        if(count>0) {
            const auto remaining=std::uint32_t(count)-1u;
            if(remaining) {
                if(self->Allocation&0x80000000u)std::memmove(self->Items,self->Items+1,std::size_t(remaining)*8u);
                else for(std::uint64_t index=0;index<remaining;++index)self->Items[index]=self->Items[index+1];
            }
            --self->Count;
        }
    }
    self->Enabled=0;
}
REIMPL_REPLACE(0x140050240,Set_Text_Overlay_Enabled_CW);
}
