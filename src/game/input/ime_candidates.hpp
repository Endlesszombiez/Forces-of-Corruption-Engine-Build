#pragma once
#include "game/input/ime_state.hpp"
namespace engine::ime {
struct Candidate_Api {
    void* (*Get_Context)(void*);
    void (*Release_Context)(void*,void*);
    std::uint32_t (*Candidate_List)(void*,void*,std::uint32_t);
};
const Candidate_Api& Windows_Candidate_Api();
enum class Candidate_Result { Updated,Empty,Unavailable,Failed };
Candidate_Result Update_Candidates(State_Owner&,void* window,std::uint32_t chinese_version,
                                    const Candidate_Api& = Windows_Candidate_Api());
Candidate_Result Update_Shared_Candidates(void* window);
}
