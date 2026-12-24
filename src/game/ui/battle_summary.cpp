#include "game/modes/resources.hpp"
#include "game/ui/battle_summary.hpp"
#include "game/statics/msvc_stl.hpp"
#include "core/hook.hpp"
#include <cstring>
namespace engine::ui {
Battle_Summary_Tree::Battle_Summary_Tree(){
    Head=game_stl::Game_New(0x30);
    std::memset(Head,0,0x30);
    auto** links=static_cast<void**>(Head);links[0]=links[1]=links[2]=Head;
    auto* flags=static_cast<unsigned char*>(Head);flags[0x18]=flags[0x19]=1;
}
Battle_Summary_Tree::~Battle_Summary_Tree(){reimpl::original<void(*)(void*)>(0x14008c770)(this);}
engine::modes::Vote_Resources* Battle_Result_Votes(){
    struct Owner {
        engine::modes::Vote_Resources Resources{};
        Owner(){engine::modes::Construct_Vote_Resources(&Resources);}
        ~Owner(){engine::modes::Destroy_Vote_Resources(&Resources);}
    };
    static Owner owner;return &owner.Resources;
}
Battle_Summary_State& Battle_Summary_Lists(){static Battle_Summary_State state;return state;}
}
