#include "game/platform/steam_persona.hpp"
#include "game/timing/clock.hpp"
namespace engine::steam {
namespace {Interfaces* Context(){return Shared_Context().Get();}}
const Persona_Runtime& Persona_Services(){
    static const Persona_Runtime services{Context,engine::timing::Clock_Elapsed};return services;
}
}
