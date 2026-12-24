#include "modal_state.hpp"
#include "game/leaf/leaf_pa/leaf_api_pa.hpp"
#include "game/leaf/leaf_xk/leaf_api_xk.hpp"
#include "game/leaf/leaf_ns/leaf_api_ns.hpp"
#include "core/hook.hpp"
#include <array>
namespace engine::ui {
void* Modal_State_Pointer() noexcept {
 // Recovered writable extent through +0x83; static defaults are byte1=1,index6c=-1.
 alignas(8) static constinit std::array<unsigned char,0x88> state=[]() constexpr {
  std::array<unsigned char,0x88> v{};v[1]=1;for(unsigned i=0x6c;i<0x70;++i)v[i]=0xff;return v;
 }();return state.data();
}
void Reset_Modal_State(){leaf::Reset_Modal_Rectangles_PA(Modal_State());}
int Fade_On_Command(){leaf::Fade_To_Black_NS(Modal_State());return 0;}
int Fade_Off_Command(){leaf::Fade_To_Clear_NS(Modal_State());return 0;}
int Letter_Box_On_Command(){leaf::Prepare_Transition_XK(Modal_State());return 0;}
int Letter_Box_Off_Command(){leaf::Restart_Modal_Rectangles_PA(Modal_State());return 0;}
namespace {std::uint64_t Destroy_Modal(){Reset_Modal_State();return 0;}}
}
REIMPL_REPLACE(0x140542f40,engine::ui::Letter_Box_On_Command);
REIMPL_REPLACE(0x140542f20,engine::ui::Letter_Box_Off_Command);
REIMPL_REPLACE(0x140542060,engine::ui::Fade_On_Command);
REIMPL_REPLACE(0x140542040,engine::ui::Fade_Off_Command);
REIMPL_REPLACE(0x1407f16e0,engine::ui::Destroy_Modal);
