#include "game/platform/steam_workshop.hpp"
namespace engine::steam {
namespace {Interfaces* Context(){return Shared_Context().Get();}}
const Workshop_Runtime& Workshop_Services(){static const Workshop_Runtime services{Context,Callbacks};return services;}
}
