#include "game/platform/steam_browser.hpp"
namespace engine::steam {
namespace {Interfaces* Context(){return Shared_Context().Get();}}
const Browser_Runtime& Browser_Services(){static const Browser_Runtime services{Context,Callbacks};return services;}
}
