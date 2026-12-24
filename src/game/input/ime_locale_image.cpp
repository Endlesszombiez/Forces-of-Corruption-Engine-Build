#include "game/input/ime_state.hpp"
#include "game/input/ime_locale.hpp"
#include "core/hook.hpp"
namespace engine::ime {
std::uintptr_t Refresh_Shared_Locale() {
    return Refresh_Locale(Locale(),*engine::ime::State_Alias<HKL>(engine::ime::Shared_State().Layout),*engine::ime::State_Alias<std::uint8_t>(engine::ime::Shared_State().Candidate_Vertical),
                          *engine::ime::State_Alias<FARPROC>(engine::ime::Shared_State().Reading_String)!=nullptr);
}
std::uint32_t Shared_Chinese_Version(std::uint32_t index) {
    return Chinese_Version(Locale().Version,*engine::ime::State_Alias<HKL>(engine::ime::Shared_State().Layout),*engine::ime::State_Alias<FARPROC>(engine::ime::Shared_State().Reading_String)!=nullptr,index);
}
std::uintptr_t Probe_Shared_Mapping(std::uint32_t version) {
    return Probe_Mapping(*engine::ime::State_Alias<HKL>(engine::ime::Shared_State().Layout),version,*engine::ime::State_Alias<std::uint8_t>(engine::ime::Shared_State().Reading_Horizontal));
}
void* Shared_Locale_Label() { return Locale_Label(*engine::ime::State_Alias<std::uint8_t>(engine::ime::Shared_State().Enabled)!=0); }
}
REIMPL_REPLACE(0x1401d2d90,engine::ime::Refresh_Shared_Locale);
REIMPL_REPLACE(0x1401d2fe0,engine::ime::Shared_Chinese_Version);
REIMPL_REPLACE(0x1401d3ad0,engine::ime::Probe_Shared_Mapping);
REIMPL_REPLACE(0x1401d2fc0,engine::ime::Shared_Locale_Label);
