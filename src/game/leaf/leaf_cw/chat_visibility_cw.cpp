#include "game/console/resources.hpp"
#include "leaf_api_cw.hpp"
#include "core/hook.hpp"
namespace leaf {
// Unchanged requests return the input; changed requests return !stored visibility.
std::uint8_t Set_Chat_Display_Visibility_CW(void* object,std::uint8_t visible) {
 return engine::console::Set_Visible(object,visible);
}
REIMPL_REPLACE(0x14007de90,Set_Chat_Display_Visibility_CW);
}
