#pragma once
#include <cstdint>
namespace engine::ui {
// Independent, zero-default original activity bytes. Names follow their existing
// open/close consumers; no flag is enabled to skip startup or dialog behavior.
struct Dialog_Activity_State {
    std::uint8_t Disconnect=0,Battle_End=0,Battle_Load=0;
    std::uint32_t Battle_Load_Started=0;
};
// Dialog handles and active bytes belong to their actual open/close lifecycle.
struct Retreat_Dialog_State {
    std::uint8_t Active=0;
    std::int32_t Dialog=-1;
};
inline Retreat_Dialog_State& Retreat_Dialog(){static Retreat_Dialog_State state;return state;}
struct Planet_Information_State {
    std::uint8_t Active=0;
    std::int32_t Dialog=-1;
};
inline Planet_Information_State& Planet_Information(){static Planet_Information_State state;return state;}
struct Space_Auto_Resolve_State {
    std::uint8_t Active=0;
    std::int32_t Dialog=-1;
    std::uint32_t Context=0, Force_Count=0, Opposing_Force_Count=0;
};
inline Space_Auto_Resolve_State& Space_Auto_Resolve(){static Space_Auto_Resolve_State state;return state;}
struct Auto_Resolve_Vote_State {
    std::uint8_t Active=0;
    std::int32_t Dialog=-1, Mode=0;
    std::uint32_t Started=0;
};
inline Auto_Resolve_Vote_State& Auto_Resolve_Vote(){static Auto_Resolve_Vote_State state;return state;}
struct Battle_End_State {
    std::int32_t Dialog=-1, Mode=0;
    std::uint8_t Forced=0, Continue_Vote=0;
    void* Results=nullptr; // Borrowed from the live auto-resolve owner.
};
inline Battle_End_State& Battle_End(){static Battle_End_State state;return state;}
inline Dialog_Activity_State& Dialog_Activity(){static Dialog_Activity_State state;return state;}
// Original092930 zero-extends the raw byte, including values other than1.
inline std::uint32_t Battle_Load_Activity(){return Dialog_Activity().Battle_Load;}
}
