#include "animation_catalog.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "core/hook.hpp"
#include <cstdlib>
#include <cstring>
#include <iterator>
namespace engine::animation {
namespace {
constexpr const char* names[]={
    "IDLE",
    "SPACE_IDLE",
    "MOVE",
    "TURNL",
    "TURNR",
    "ATTACK",
    "ATTACKIDLE",
    "DIE",
    "ROTATE",
    "SPECIAL_A",
    "SPECIAL_B",
    "SPECIAL_C",
    "TURNL_BEGIN",
    "TURNL_END",
    "TURNR_BEGIN",
    "TURNR_END",
    "MOVESTART",
    "MOVE_ENDONE",
    "MOVE_ENDTWO",
    "MOVE_ENDTHREE",
    "MOVE_ENDFOUR",
    "TURNL_HALF",
    "TURNL_QUARTER",
    "TURNR_HALF",
    "TURNR_QUARTER",
    "DEPLOY",
    "UNDEPLOY",
    "CINEMATIC",
    "BLOCK_BLASTER",
    "REDIRECT_BLASTER",
    "IDLE_BLOCKBLASTER",
    "FW_ATTACK",
    "FW_DIE",
    "FTK_ATTACK",
    "FTK_HOLD",
    "FTK_RELEASE",
    "FTK_DIE",
    "FB_ATTACK",
    "FB_HOLD",
    "FB_RELEASE",
    "FL_ATTACK",
    "FL_DIE",
    "FORCE_RUN",
    "LAND",
    "TAKEOFF",
    "FLAME_ATTACK",
    "DEMOLITION",
    "BOMBTOSS",
    "JUMP",
    "FLYIDLE",
    "FLYLAND",
    "FLYLANDIDLE",
    "FLYLANDDROP",
    "HC_WIN",
    "HC_LOSE",
    "HC_DRAW",
    "SHIELD_ON",
    "SHIELD_OFF",
    "CA_DIE",
    "DEPLOYED_CA_DIE",
    "DEPLOYED_DIE",
    "FIRE_MOVE",
    "FIRE_DIE",
    "POUND_ATTACK",
    "EAT_ATTACK",
    "EATEN_DIE",
    "WALKMOVE",
    "CROUCHMOVE",
    "OPEN",
    "HOLD",
    "CLOSE",
    "CROUCHIDLE",
    "CROUCHTURNL",
    "CROUCHTURNR",
    "BUILD",
    "TRANS",
    "SELF_DESTRUCT",
    "ATTENTION",
    "CELEBRATE",
    "FLINCHL",
    "FLINCHR",
    "FLINCHF",
    "FLINCHB",
    "ATTACKFLINCHL",
    "ATTACKFLINCHR",
    "ATTACKFLINCHF",
    "ATTACKFLINCHB",
    "TALK",
    "TALKGESTURE",
    "TALKQUESTION",
    "HACKING",
    "REPAIRING",
    "CHOKE",
    "CHOKEDEATH",
    "TROOPDROP",
    "ROPESLIDE",
    "ROPELAND",
    "ROPE_DROP",
    "ROPE_LIFT",
    "ALARM",
    "WARNING",
    "CRUSHED",
    "POWERDOWN",
    "POWERUP",
    "SPINMOVE",
    "FORCE_REVEAL_BEGIN",
    "FORCE_REVEAL_LOOP",
    "FORCE_REVEAL_END",
    "SWORD_THROW",
    "SWORD_CONTROL",
    "SWORD_CATCH",
    "SWORDSPIN",
    "CONTAMINATE_ATTACK",
    "CONTAIMINATE_LOOP",
    "CONTAMINATE_RELEASE",
    "WALK",
    "PAD_BUILD",
    "PAD_SELL",
    "HEAL",
};
static_assert(std::size(names)==Animation_Group_Count);
struct Strings {
    game_stl::String Values[Animation_Group_Count];
    Strings(){for(auto& v:Values)game_stl::Construct_Empty(&v);}
    void Clear() noexcept{for(std::size_t i=Animation_Group_Count;i;--i)game_stl::Tidy(&Values[i-1]);}
    ~Strings(){Clear();}
};
struct Catalog;
Catalog* live=nullptr;
struct Catalog {
    Strings Storage;bool Ready=false;
    Catalog(){live=this;}
    ~Catalog(){live=nullptr;}
    void Ensure(){
        if(Ready)return;
        Strings staged;
        for(std::size_t i=0;i<Animation_Group_Count;++i)leaf::Assign_String_TA(&staged.Values[i],names[i],std::strlen(names[i]));
        for(std::size_t i=0;i<Animation_Group_Count;++i){Storage.Values[i]=staged.Values[i];game_stl::Construct_Empty(&staged.Values[i]);}
        Ready=true;
    }
};
Catalog& Owned(){static Catalog catalog;return catalog;}
}
game_stl::String* Animation_Group_Names(){auto& catalog=Owned();catalog.Ensure();return catalog.Storage.Values;}
const game_stl::String* Peek_Animation_Group_Names() noexcept{return live&&live->Ready?live->Storage.Values:nullptr;}
void Destroy_Animation_Group_Names() noexcept{if(live){live->Storage.Clear();live->Ready=false;}}
}
namespace leaf {
void Destroy_Static_String_Table_ADE(){engine::animation::Destroy_Animation_Group_Names();}
REIMPL_REPLACE(0x1407ee6f0,Destroy_Static_String_Table_ADE);
std::int32_t Initialize_Animation_Names_UJ(){
    (void)engine::animation::Animation_Group_Names();
    static const int registered=std::atexit(Destroy_Static_String_Table_ADE);
    return registered;
}
REIMPL_REPLACE(0x140015a80,Initialize_Animation_Names_UJ);
}
