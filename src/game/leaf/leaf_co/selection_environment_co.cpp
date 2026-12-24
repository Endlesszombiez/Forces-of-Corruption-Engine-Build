#include "game/config/game_constants.hpp"
#include "game/simulation/random_state.hpp"
#include "game/foundation/byte_memory.hpp"
#include "game/leaf/leaf_co/leaf_api_co.hpp"
#include "game/leaf/leaf_cl/leaf_api_cl.hpp"
#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/foundation/random_hash.hpp"
#include "core/hook.hpp"
#include <bit>
#include <cstddef>
#include <string>
#include "game/leaf/leaf_lu/leaf_api_lu.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
namespace {
struct SelectionCO {
    std::uint8_t Unknown00[0x570];std::int32_t Blocked;
    std::uint8_t Unknown574[0x590-0x574];void* Selected;
    std::uint32_t CurrentValue,PreviousValue;std::uint8_t Dirty;
    std::uint8_t Unknown5a1[0x5c4-0x5a1];std::uint16_t Transition;
    std::uint8_t Unknown5c6[2];float EnterTime,LeaveTime;
    std::uint8_t Unknown5d0[0x211c-0x5d0];std::int32_t State;
};
static_assert(offsetof(SelectionCO, Blocked)==0x570);
static_assert(offsetof(SelectionCO, Selected)==0x590);
static_assert(offsetof(SelectionCO, CurrentValue)==0x598);
static_assert(offsetof(SelectionCO, PreviousValue)==0x59c);
static_assert(offsetof(SelectionCO, Dirty)==0x5a0);
static_assert(offsetof(SelectionCO, Transition)==0x5c4);
static_assert(offsetof(SelectionCO, EnterTime)==0x5c8);
static_assert(offsetof(SelectionCO, LeaveTime)==0x5cc);
static_assert(offsetof(SelectionCO, State)==0x211c);
struct EnvironmentCO { std::string Name;std::uint8_t Unknown20[0x198-0x20]; };
static_assert(sizeof(EnvironmentCO)==0x198);
struct SceneCO {
    std::uint8_t Unknown00[0x90];EnvironmentCO* Environments;std::int32_t Count;
    std::uint8_t Unknown9c[4];std::int32_t Selected;
};
static_assert(offsetof(SceneCO, Environments)==0x90);
static_assert(offsetof(SceneCO, Count)==0x98);
static_assert(offsetof(SceneCO, Selected)==0xa0);
struct IconTypeCO {
    std::uint8_t Unknown00[0xfa0];void* DefaultIcon;
    std::uint8_t Unknownfa8[0x14e0-0xfa8];void* AbilityIcon;
};
static_assert(offsetof(IconTypeCO, DefaultIcon)==0xfa0);
static_assert(offsetof(IconTypeCO, AbilityIcon)==0x14e0);
struct IconObjectCO {
    std::uint8_t Unknown00[0x110];void* Children;
    std::uint8_t Unknown118[0x298-0x118];IconTypeCO* Type;
    std::uint8_t Unknown2a0[0x2b0-0x2a0];IconObjectCO* Parent;
    std::uint8_t Unknown2b8[0x348-0x2b8];std::int8_t ContainmentTag;
    std::uint8_t Unknown349[0x35b-0x349];std::int8_t ParentTag;
    std::uint8_t Unknown35c[0x391-0x35c];std::int8_t Tag391,Tag392;
    std::uint8_t Unknown393[0x3a2-0x393];std::uint8_t Flags3a2;
};
static_assert(offsetof(IconObjectCO, Children)==0x110);
static_assert(offsetof(IconObjectCO, Type)==0x298);
static_assert(offsetof(IconObjectCO, Parent)==0x2b0);
static_assert(offsetof(IconObjectCO, ContainmentTag)==0x348);
static_assert(offsetof(IconObjectCO, ParentTag)==0x35b);
static_assert(offsetof(IconObjectCO, Tag391)==0x391);
static_assert(offsetof(IconObjectCO, Tag392)==0x392);
static_assert(offsetof(IconObjectCO, Flags3a2)==0x3a2);
}
namespace leaf {
// Original name unknown. The blocked-change path starts a leave transition.
bool Change_UI_Selection_CO(void* self,void* selected) {
    auto* state=static_cast<SelectionCO*>(self);
    state->Dirty=0;
    const bool same=selected==state->Selected;
    if (same) { if (state->State!=1) return false; }
    else {
        if (state->Blocked) {
            state->CurrentValue=state->PreviousValue;
            state->Transition=0x100;
            return false;
        }
        state->LeaveTime=*engine::config::Game_Constants_Field<float,0x13b8>();
    }
    Clear_UI_Entries_BW(self);
    state->Selected=selected;
    if (!selected) return false;
    if (!same) {
        state->Transition=1;
        state->EnterTime=*engine::config::Game_Constants_Field<float,0x13b4>();
    }
    return true;
}
REIMPL_REPLACE(0x140305fd0, Change_UI_Selection_CO);

// Original name unknown. Cinematic is skipped by advancing one slot only.
void Select_Random_Environment_CO(void* self) {
    auto* scene=static_cast<SceneCO*>(self);
    const auto initial_count=scene->Count;
    scene->Selected=0;
    std::int32_t selected=0;
    if (initial_count!=1) {
        selected=foundation::random_integer(engine::simulation::Random_State_Field<std::uint32_t>(),0,std::bit_cast<std::int32_t>(static_cast<std::uint32_t>(initial_count)-1U));
        scene->Selected=selected;
        if (foundation::Compare_Strings(scene->Environments[selected].Name.c_str(),"Cinematic")==0)
            selected=std::bit_cast<std::int32_t>(static_cast<std::uint32_t>(selected)+1U);
        const auto count=scene->Count;
        if (selected>=count) selected=0;
        if (selected<0) selected=0;
        selected=selected<count?selected:std::bit_cast<std::int32_t>(static_cast<std::uint32_t>(count)-1U);
    }
    scene->Selected=selected;
    leaf::Refresh_Light_Directions_LU(self);
    leaf::Apply_Animated_Lighting_SW(self);
}
REIMPL_REPLACE(0x140277030, Select_Random_Environment_CO);

// Original name unknown. Resolve parent/containment before choosing an ability
// icon, falling back to the queried type's default icon.
void* Select_Type_Icon_CO(void* type,void* object) {
    auto* owner=static_cast<IconTypeCO*>(type);
    auto* target=static_cast<IconObjectCO*>(object);
    if (!target) return owner->DefaultIcon;
    if (target->Tag391!=-1 || target->Tag392!=-1) return owner->DefaultIcon;
    if (auto* parent=target->Parent) {
        if (parent->ParentTag!=-1 || (parent->Flags3a2&8)) return owner->DefaultIcon;
        target=parent;
    }
    if (target->ContainmentTag!=-1) {
        if (!target->Children) return nullptr;
        target=static_cast<IconObjectCO*>(Get_First_Node_Link(target->Children));
    }
    std::uint32_t ability=0;
    if (Find_Active_Type_Ability_CL(target,&ability) && owner->AbilityIcon) return owner->AbilityIcon;
    if (target && target->Type->DefaultIcon) return target->Type->DefaultIcon;
    return owner->DefaultIcon;
}
REIMPL_REPLACE(0x1403738b0, Select_Type_Icon_CO);
}
