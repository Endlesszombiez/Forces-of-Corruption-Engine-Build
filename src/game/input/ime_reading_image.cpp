#include "game/input/ime_state.hpp"
#include "game/input/ime_locale.hpp"
#include "core/hook.hpp"
namespace engine::ime {
void Update_Shared_Reading(void* window) {
    auto& s=Shared_State();auto version=Shared_Chinese_Version(0);
    Update_Reading(Reading_State_View(s),static_cast<HWND>(window),version,
        version==0x04010804?Shared_Chinese_Version(1):0,reinterpret_cast<Reading_Function>(s.Reading_String));
}
std::uint32_t Reset_Shared_Extensions() {
    auto& s=Shared_State();return Release_Reading_Module(s.Reading_Module,s.Reading_String,s.Show_Reading_Window);
}
}
REIMPL_REPLACE(0x1401d3320,engine::ime::Update_Shared_Reading);
REIMPL_REPLACE(0x1401d4730,engine::ime::Reset_Shared_Extensions);
