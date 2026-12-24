#pragma once
#include <cstdint>
namespace engine::ui {
struct Land_Auto_Resolve_State {
    std::uint8_t Active=0;
    std::int32_t Dialog=-1;
};
inline Land_Auto_Resolve_State& Land_Auto_Resolve(){static Land_Auto_Resolve_State state;return state;}
inline std::uint32_t Land_Auto_Resolve_Activity(){return Land_Auto_Resolve().Active;}
void Release_Land_Auto_Resolve();
}
