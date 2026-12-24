#include "game/modes/manager.hpp"
#include "game/story/tutorial_state.hpp"
#include "game/players/registry_access.hpp"
#include "leaf_api_cq.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include <bit>
#include <cstddef>
#include <cstdint>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_rb/leaf_api_rb.hpp"
#include "game/leaf/leaf_ur/leaf_api_ur.hpp"
#include "game/leaf/leaf_aao/leaf_api_aao.hpp"
namespace {
struct PlanetPosition { std::uint8_t Unknown00[0x78]; std::uint32_t X,Y,Z; };
static_assert(offsetof(PlanetPosition,X)==0x78);
static_assert(offsetof(PlanetPosition,Y)==0x7c);
static_assert(offsetof(PlanetPosition,Z)==0x80);
struct PlanetRow { PlanetPosition* Planet; std::uint8_t Unknown08[0x180]; };
static_assert(sizeof(PlanetRow)==0x188);
struct PlanetView {
    std::uint8_t Unknown00[0xde0]; PlanetRow* Rows; std::int32_t Count;
    std::uint8_t Unknowndec[0xc]; std::int32_t Current;
    std::uint8_t Unknowndfc[0x1320]; std::int32_t State;
    std::uint8_t Unknown2120[0x913]; std::uint8_t Locked;
};
static_assert(offsetof(PlanetView,Rows)==0xde0);
static_assert(offsetof(PlanetView,Count)==0xde8);
static_assert(offsetof(PlanetView,Current)==0xdf8);
static_assert(offsetof(PlanetView,State)==0x211c);
static_assert(offsetof(PlanetView,Locked)==0x2a33);
struct WeightedOwner { float Weight; std::int32_t Player; };
static_assert(offsetof(WeightedOwner,Player)==4);
struct TutorialManager { std::uint8_t Unknown00[0xa0]; std::uint8_t Tutorial[1]; };
static_assert(offsetof(TutorialManager,Tutorial)==0xa0);
std::int32_t Add(std::int32_t value,std::uint32_t delta) { return std::bit_cast<std::int32_t>(std::uint32_t(value)+delta); }
void Focus(PlanetView* view,PlanetPosition* planet) {
    // Selection may fail or change the object's coordinates; native ignores its
    // result and reads all three coordinates after the callback returns.
    leaf::Select_Campaign_Planet_AAO(view,planet,std::uint8_t{0});
    const std::uint32_t point[3]={planet->X,planet->Y,planet->Z};
    leaf::Set_Mode_Camera_Position_RB(engine::tutorial::Field<void>(0x0),reinterpret_cast<const float*>(point));
}
void No_Other_Planet(std::uintptr_t text) {
    leaf::Post_Generic_Story_Trigger_UR((*engine::modes::Manager_Field<TutorialManager*,0x38>())->Tutorial,reimpl::at<char>(text));
}
}
namespace leaf {
// Original names unknown. Both routines retain the native full-cycle scan;
// an invalid current index can therefore keep scanning forever.
bool Select_Next_Owned_Planet_CQ(void* self) {
    auto* view=static_cast<PlanetView*>(self);
    if(view->State!=1 || view->Locked) return false;
    std::int32_t current=view->Current;
    std::int64_t row_index=current;
    const auto player=leaf_c::Current_Pointer_Field_4C(::players::Primary_Field<leaf_c::PointerList>());
    for(;;) {
        const auto count=view->Count;
        const auto next=Add(current,1U);
        const auto next_row=row_index+1;
        row_index=next<count ? next_row : 0;
        current=next<count ? next : 0;
        auto* planet=view->Rows[row_index].Planet;
        const auto owner=static_cast<WeightedOwner*>(leaf::Get_Cached_Owner_Value_KR(planet))->Player;
        if(owner==player) { Focus(view,planet); return true; }
        if(current==view->Current) { No_Other_Planet(0x140867f18); return false; }
    }
}
REIMPL_REPLACE(0x1403d6610,Select_Next_Owned_Planet_CQ);
bool Select_Previous_Owned_Planet_CQ(void* self) {
    auto* view=static_cast<PlanetView*>(self);
    if(view->State!=1 || view->Locked) return false;
    auto current=view->Current;
    const auto player=leaf_c::Current_Pointer_Field_4C(::players::Primary_Field<leaf_c::PointerList>());
    for(;;) {
        current=Add(current,0xffffffffU);
        if(current<0) current=Add(view->Count,0xffffffffU);
        auto* planet=view->Rows[std::int64_t(current)].Planet;
        const auto owner=static_cast<WeightedOwner*>(leaf::Get_Cached_Owner_Value_KR(planet))->Player;
        if(owner==player) { Focus(view,planet); return true; }
        if(current==view->Current) { No_Other_Planet(0x140867f28); return false; }
    }
}
REIMPL_REPLACE(0x1403dcf20,Select_Previous_Owned_Planet_CQ);
}
