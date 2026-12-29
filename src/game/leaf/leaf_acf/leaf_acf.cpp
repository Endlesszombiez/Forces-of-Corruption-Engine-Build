#include "game/events/imperial_unrest.hpp"
#include "game/application/development_session.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/players/control_source_query.hpp"
#include "game/leaf/leaf_v/leaf_api_v.hpp"
#include <cmath>
#include <cstdio>
#include <cstring>
#include "game/application/campaign_commands.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/camera/motion_runtime.hpp"
#include "game/config/game_constants.hpp"
#include "game/simulation/random_state.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/modes/manager.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/players/registry_access.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "core/hook.hpp"
#include "game/simulation/work_profile.hpp"
#include "game/leaf/leaf_acf/leaf_api_acf.hpp"
#include "game/collision/collision_common.hpp"
#include "game/core/debug.hpp"
#include "game/foundation/random_hash.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_aaa/leaf_api_aaa.hpp"
#include "game/leaf/leaf_abi/leaf_api_abi.hpp"
#include "game/leaf/leaf_acd/leaf_api_acd.hpp"
#include "game/leaf/leaf_ace/leaf_api_ace.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_lb/leaf_api_lb.hpp"
#include "game/leaf/leaf_ml/leaf_api_ml.hpp"
#include "game/leaf/leaf_mm/leaf_api_mm.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_qt/leaf_api_qt.hpp"
#include "game/leaf/leaf_sg/leaf_api_sg.hpp"
#include "game/leaf/leaf_st/leaf_api_st.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_ud/leaf_api_ud.hpp"
#include "game/leaf/leaf_yc/leaf_api_yc.hpp"
#include "game/statics/msvc_stl.hpp"

#include <cstddef>
#include <cstdint>
#include <xmmintrin.h>

namespace {

// GalacticModeClass (RTTI 0x1408762c0); fields read/written by 0x1404b2ef0.
struct Galactic_Mode_ACF {
    std::uint8_t Unknown00[0x18];
    void* Objects;
    std::uint8_t Unknown20[8];
    void* Story;
    std::uint8_t Unknown30[0x338];
    std::int32_t Previous_Income_Frame;
    std::int32_t Next_Income_Frame;
    std::uint32_t Income_Cycles;
    std::uint32_t Effect_Object_Id;
};
static_assert(offsetof(Galactic_Mode_ACF, Objects) == 0x18);
static_assert(offsetof(Galactic_Mode_ACF, Story) == 0x28);
static_assert(offsetof(Galactic_Mode_ACF, Previous_Income_Frame) == 0x368);
static_assert(offsetof(Galactic_Mode_ACF, Next_Income_Frame) == 0x36c);
static_assert(offsetof(Galactic_Mode_ACF, Income_Cycles) == 0x370);
static_assert(offsetof(Galactic_Mode_ACF, Effect_Object_Id) == 0x374);

// Active GameModeClass: 0x1404b2f43 reads its frame at +0x10.
struct Active_Mode_ACF {
    std::uint8_t Unknown00[0x10];
    std::int32_t Frame;
};
static_assert(offsetof(Active_Mode_ACF, Frame) == 0x10);

// PlayerClass fields at 0x1404b2fb6, 0x1404b3002 and 0x1404b31c5.
struct Player_ACF {
    std::uint8_t Unknown00[0x28];
    game_stl::WString Name;
    std::uint8_t Unknown48[4];
    std::int32_t Id;
    std::uint8_t Unknown50[0x12];
    std::uint8_t Human;
    std::uint8_t Unknown63[0x2fd];
    void* AI;
};
static_assert(offsetof(Player_ACF, Name) == 0x28);
static_assert(offsetof(Player_ACF, Id) == 0x4c);
static_assert(offsetof(Player_ACF, Human) == 0x62);
static_assert(offsetof(Player_ACF, AI) == 0x360);

// AI child returned by 0x1404b06d0; +0x40 owns the budget member at +0x190.
struct AI_Planner_ACF {
    std::uint8_t Unknown00[0x190];
    std::uint8_t Income_Budgets[0x80];
};
static_assert(offsetof(AI_Planner_ACF, Income_Budgets) == 0x190);
struct AI_Child_ACF {
    std::uint8_t Unknown00[0x40];
    AI_Planner_ACF* Planner;
    std::uint8_t Unknown48[0x21];
    std::uint8_t Enabled;
};
static_assert(offsetof(AI_Child_ACF, Planner) == 0x40);
static_assert(offsetof(AI_Child_ACF, Enabled) == 0x69);

// Planet data and GameObjectTypeClass fields used at 0x1404b3109..0x1404b3148.
struct Planet_Data_ACF {
    std::uint8_t Unknown00[0x2a0];
    float Income_Multiplier;
    std::uint8_t Unknown2a4[0x24];
    std::uint8_t Fixed_Income;
};
static_assert(offsetof(Planet_Data_ACF, Income_Multiplier) == 0x2a0);
static_assert(offsetof(Planet_Data_ACF, Fixed_Income) == 0x2c8);
struct Object_Type_ACF {
    std::uint8_t Unknown00[0xbd];
    std::uint8_t Planet;
};
static_assert(offsetof(Object_Type_ACF, Planet) == 0xbd);
struct Object_ACF {
    std::uint8_t Unknown00[0xb8];
    Planet_Data_ACF* Planet;
    std::uint8_t UnknownC0[0x1d8];
    Object_Type_ACF* Type;
};
static_assert(offsetof(Object_ACF, Planet) == 0xb8);
static_assert(offsetof(Object_ACF, Type) == 0x298);
struct Object_List_ACF {
    void* Vtable;
    Object_ACF** Objects;
    std::int32_t Count;
};
static_assert(offsetof(Object_List_ACF, Objects) == 8);
static_assert(offsetof(Object_List_ACF, Count) == 0x10);

// AIGoalSystemClass (RTTI 0x1408bf568); embedded proposal collection +0xd8
// and planner budgets +0x190 are passed by address, never copied here.
struct Goal_System_ACF {
    void** Vtable;
    std::uint8_t Unknown08[0xd0];
    std::uint8_t Proposals[0xa0];
    std::int32_t Work_Budget;
    std::uint8_t Unknown17c[8];
    std::uint8_t Complete;
    std::uint8_t Unknown185[3];
    std::int32_t Evaluations;
    std::int32_t Delay;
    std::uint8_t Planner_Budgets[0x80];
};
static_assert(offsetof(Goal_System_ACF, Vtable) == 0);
static_assert(offsetof(Goal_System_ACF, Proposals) == 0xd8);
static_assert(offsetof(Goal_System_ACF, Work_Budget) == 0x178);
static_assert(offsetof(Goal_System_ACF, Complete) == 0x184);
static_assert(offsetof(Goal_System_ACF, Evaluations) == 0x188);
static_assert(offsetof(Goal_System_ACF, Delay) == 0x18c);
static_assert(offsetof(Goal_System_ACF, Planner_Budgets) == 0x190);

std::int32_t Player_Count_ACF() {
    const auto first = *::players::Primary_Field<std::uintptr_t>();
    const auto last = *::players::Primary_Field<std::uintptr_t, 0x8>();
    return static_cast<std::int32_t>(static_cast<std::int64_t>(last - first) >> 3);
}

void Post_Player_Story_Events_ACF(Galactic_Mode_ACF* mode, std::uint32_t event) {
    if (!mode->Story) return;
    for (std::int32_t index = 0; index < Player_Count_ACF(); ++index) {
        auto* player = static_cast<Player_ACF*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(), index));
        if (player) {
            leaf::Flag_Lookup_Or_Tail_V_Entry(mode->Story, event, player->Id);
        }
    }
}

} // namespace

namespace leaf {

// Rule 15: every return holds residual RAX from calls or loop temporaries.
void GalacticModeClass_Update_ACF(void* self, std::int32_t frame) {
    auto* mode = static_cast<Galactic_Mode_ACF*>(self);
    Update_Planet_Control_YC(self, frame);
    Update_Game_Mode_ACD(self); // Direct base call; the callee does not read EDX.
    if (tiny::Get_Byte_Field<0x34a>(engine::camera::Motion_Field<void,0x0>())) {
        Update_Cinematic_State_ABI(engine::camera::Motion_Field<void,0x0>());
    }
    auto* active = *engine::modes::Manager_Field<Active_Mode_ACF*,0x38>();
    const std::int32_t current_frame = active ? active->Frame : 0;
    std::int32_t income_frame = mode->Next_Income_Frame;
    if (income_frame <= current_frame) {
        if (mode->Objects && Player_Count_ACF() > 0) {
            std::int32_t index = 0;
            do {
                auto* player = static_cast<Player_ACF*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(), index));
                if (player) {
                    Debug_Printf("* List of Player %S income sources:\012", player->Name.c_str());
                    const float income = Sum_Production_Income_UD(self, player, 1);
                    // UCOMISS/JP enters this branch for NaN as well as nonzero.
                    if (income != 0.0f) {
                        static const bool myrkr_day=engine::development::Background()&&
                            engine::development::Environment("EAW_FORK_MYRKR_DAY")=="1";
                        const bool watch=myrkr_day||engine::application::Captured_Continuation_Active();
                        float before=0;
                        if(watch)std::memcpy(&before,reinterpret_cast<const char*>(player)+0x70,sizeof before);
                        const float balance=Player_Add_Credits_NF(player, income, 0);
                        bool budgeted=false;
                        if ( ::players::Control_Source_Present<bool, void*>(player) == true && player->Human == 0) {
                            auto* child = static_cast<AI_Child_ACF*>(Find_Current_Global_Child_ST(player->AI, 0));
                            if (child && child->Enabled != 0) {
                                Update_Weighted_Physics_LB(child->Planner->Income_Budgets, income);
                                budgeted=true;
                            }
                        }
                        if(watch){
                            std::fprintf(stderr,"Fork captured income: due=%d frame=%d player=%d ai_budget=%u before=%.9g income=%.9g after=%.9g\n",
                                income_frame,current_frame,player->Id,unsigned(budgeted),before,income,balance);
                            std::fflush(stderr);
                        }
                    }
                }
                ++index;
            } while (index < Player_Count_ACF());
            income_frame = mode->Next_Income_Frame;
        }
        mode->Previous_Income_Frame = income_frame;
        const auto interval = Round_Scaled_Count_SG(engine::simulation::Synchronizer_Field<void,0x0>(), *engine::config::Game_Constants_Field<float,0x180>());
        mode->Next_Income_Frame = static_cast<std::int32_t>(static_cast<std::uint32_t>(mode->Next_Income_Frame) + static_cast<std::uint32_t>(interval));
        ++mode->Income_Cycles;
        const float origin[3] = {0.0f, 0.0f, 0.0f}; // Original stack +0x40..+0x4b.
        auto* objects = static_cast<Object_List_ACF*>(Filter_Objects_KX(mode->Objects, 3, -1, -1, origin, 0.0f, 0x7fffffff, -1));
        if (objects && objects->Count > 0) {
            std::int32_t index = 0;
            do {
                auto* object = objects->Objects[index];
                if (object && object->Planet && object->Type->Planet == 1) {
                    auto* planet = object->Planet;
                    if (planet->Fixed_Income == 0) {
                        planet->Income_Multiplier = foundation::random_range(engine::simulation::Random_State_Field<std::uint32_t>(), *engine::config::Game_Constants_Field<float,0x18c>(), *engine::config::Game_Constants_Field<float,0x190>());
                    } else {
                        planet->Income_Multiplier = 1.0f;
                    }
                }
                ++index;
            } while (index < objects->Count);
        }
        if (objects && objects->Count > 0)
            engine::unrest::Day(mode->Objects, reinterpret_cast<void* const*>(objects->Objects), objects->Count, mode->Income_Cycles);
        Set_Component_Flash_ML(engine::ui::Command_Bar_At<void,0x140b27f60>(), 0x3d, 1, 0, 1);
        Post_Player_Story_Events_ACF(mode, 10);
    }
    if (frame % 30 == 0) {
        Post_Player_Story_Events_ACF(mode, 8);
        if (mode->Effect_Object_Id != 0x3fffff) {
            // Recovered in collision/object_lookup.cpp without a header declaration.
            void* object = collision::Find_Object_By_Id(mode->Objects, mode->Effect_Object_Id);
            if (object) {
                void* type = Find_Name_Record_String_BX(foundation::Type_Directory_Field<void,0x0>(), engine::config::Game_Constants_Field<const std::string,0x12070>());
                if (type) Create_Attached_Effect_AAA(object, type, nullptr);
            }
            mode->Effect_Object_Id = 0x3fffff;
        }
    }
}
REIMPL_REPLACE(0x1404b2ef0, leaf::GalacticModeClass_Update_ACF);

// Rule 15: EAX on every exit is a stored counter/call result, not a return.
void AIGoalSystemClass_Update_ACF(void* self) {
    auto* goals = static_cast<Goal_System_ACF*>(self);
    ServicedAISystemClass_Schedule_MM(self);
    if (goals->Delay > 0) {
        --goals->Delay;
        return;
    }
    { engine::simulation::Work_Profile::Span scope(engine::simulation::Work_Profile::Generate); Generate_Instantiated_Goals_UA(self); }
    if (goals->Complete == 0) return;
    Recompute_Planner_Budgets_QT(goals->Planner_Budgets);
    { engine::simulation::Work_Profile::Span scope(engine::simulation::Work_Profile::Select); Select_All_Goal_Categories_ACE(self, goals->Proposals); }
    const float evaluations = static_cast<float>(goals->Evaluations);
    goals->Complete = 0;
    const float denominator = static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>()) * 5.0f; // 0x140803520
    const float rounded = std::ceil(evaluations / denominator); // ceilf
    goals->Work_Budget = _mm_cvtt_ss2si(_mm_set_ss(rounded));
    const std::int32_t count = Player_Count_ACF(); // Captured before Count_Flagged62_And_180.
    const auto excluded = Count_Flagged62_And_180(::players::Primary_Field<void>());
    const auto players = static_cast<std::int32_t>(static_cast<std::uint32_t>(count) - static_cast<std::uint32_t>(excluded));
    goals->Evaluations = 0;
    const auto divisor = players > 1 ? players : 1;
    const float scaled = 20.0f / static_cast<float>(divisor); // 0x1408007e8
    auto budget = _mm_cvtt_ss2si(_mm_set_ss(scaled + 0.5f)); // 0x1408007c0
    if (goals->Work_Budget < budget) budget = goals->Work_Budget;
    goals->Work_Budget = budget > 1 ? budget : 1;
    // AIGoalSystemClass slot 11 (+0x58). All implementations read only RCX:
    // Galactic 0x1406b8630, Land 0x1406b87b0, Space 0x1406b8950 return
    // CVTTSS2SI EAX; base 0x14017d070 returns zero EAX. No XMM arguments.
    using Service_Delay = std::int32_t (*)(void*);
    goals->Delay = reinterpret_cast<Service_Delay>(goals->Vtable[11])(self);
}
REIMPL_REPLACE(0x1406cacd0, leaf::AIGoalSystemClass_Update_ACF);

} // namespace leaf
