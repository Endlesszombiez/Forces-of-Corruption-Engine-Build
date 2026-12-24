#include "game/ui/staging_options.hpp"
#include "game/profile/player_profile.hpp"
#include <string_view>
#include "game/ui/staging_menu.hpp"
#include "game/application/tactical_controls.hpp"
#include "game/saves/dialog_state.hpp"
#include "game/ai/perception_manager.hpp"
#include "game/lua/script/wrapped_object_value.hpp"
#include "game/saves/metadata_storage.hpp"
#include "game/ui/targeting_lines.hpp"
#include "game/ai/scoring_manager.hpp"
#include "game/ai/contrast_settings.hpp"
#include "game/ai/personality_manager.hpp"
#include "game/foundation/campaign_database.hpp"
#include "game/input/imm_runtime.hpp"
#include "game/leaf/leaf_ah/leaf_api_ah.hpp"
#include "game/text/mutable_text.hpp"
#include <cwctype>
#include "game/ai/evaluator_manager.hpp"
#include "game/ai/plan_manager.hpp"
#include "game/ai/template_manager.hpp"
#include "game/ai/goal_manager.hpp"
#include "game/ai/proposal_manager.hpp"
#include "game/ui/targeting_hud.hpp"
#include "game/ai/data_manager.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/foundation/fixed_enums.hpp"
#include "game/modes/perception_grid.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/singleton_registry.hpp"
#include "game/events/queue.hpp"
#include "game/input/ime_candidates.hpp"
#include "game/leaf/leaf_ah/leaf_api_ah.hpp"
#include "game/input/ime_state.hpp"
#include "game/input/ime_reading.hpp"
#include "game/input/ime_locale.hpp"
#include "game/foundation/string_case.hpp"
#include "game/foundation/trigonometry.hpp"
#include "game/profile/player_profile.hpp"
#include "game/localization/database.hpp"
#include "game/io/archive_manager.hpp"
// Leaf group acy. Original names unknown; names describe recovered behavior.
#include "core/hook.hpp"
#include "game/leaf/leaf_acy/leaf_api_acy.hpp"
#include "game/leaf/leaf_held/held_api.hpp"
#include "game/leaf/leaf_aad/leaf_api_aad.hpp"
#include "game/leaf/leaf_aah/leaf_api_aah.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_kf/leaf_api_kf.hpp"
#include "game/leaf/leaf_pb/leaf_api_pb.hpp"
#include "game/leaf/leaf_sl/leaf_api_sl.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_ul/leaf_api_ul.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_uu/leaf_api_uu.hpp"
#include "game/leaf/leaf_wq/leaf_api_wq.hpp"
#include "game/leaf/leaf_ws/leaf_api_ws.hpp"
#include "game/leaf/leaf_xb/leaf_api_xb.hpp"
#include "game/leaf/leaf_xq/leaf_api_xq.hpp"
#include "game/leaf/leaf_xw/leaf_api_xw.hpp"
#include "game/leaf/leaf_yb/leaf_api_yb.hpp"
#include "game/leaf/leaf_yw/leaf_api_yw.hpp"
#include "game/leaf/leaf_zi/leaf_api_zi.hpp"
#include "game/leaf/leaf_zv/leaf_api_zv.hpp"
#include "game/leaf/leaf_zw/leaf_api_zw.hpp"
#include "game/leaf/leaf_zy/leaf_api_zy.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/statics/msvc_stl.hpp"
#include <cstddef>
#include <cstdint>
#include <windows.h>

namespace {
// File-date cache: the changed-path vector is passed at +0x70 (1404752f7).
struct File_Cache_ACY {
    std::uint8_t Unknown00[0x70];
    game_stl::Vector<game_stl::String> Changed_Paths;
};
static_assert(offsetof(File_Cache_ACY, Changed_Paths) == 0x70);

// Global mode manager: current frame +0x10, subplot owner +0xa0.
struct Mode_Manager_ACY {
    std::uint8_t Unknown00[0x10];
    std::uint32_t Frame;
    std::uint8_t Unknown14[0x8c];
    std::uint8_t Subplot_Owner[0x80];
};
static_assert(offsetof(Mode_Manager_ACY, Frame) == 0x10);
static_assert(offsetof(Mode_Manager_ACY, Subplot_Owner) == 0xa0);

// Explore task status: Set_Ref_Field_28 sets its force; the target is +0x48.
struct Explore_Status_ACY {
    std::uint8_t Unknown00[0x48];
    void* Target;
    std::uint16_t State_Flags;
    std::uint8_t Unknown52[2];
    std::uint32_t Start_Frame;
};
static_assert(offsetof(Explore_Status_ACY, Target) == 0x48);
static_assert(offsetof(Explore_Status_ACY, State_Flags) == 0x50);
static_assert(offsetof(Explore_Status_ACY, Start_Frame) == 0x54);

// Selection/command owner at 140a60df0. Unaligned flags are written as dwords
// and words in 140038150; packing preserves their observed offsets.
#pragma pack(push, 1)
struct Command_State_ACY {
    std::uint8_t Unknown00[0x40];
    DynamicVectorClass<void*> Selection;
    std::uint8_t Unknown58[0x20];
    void* Current_Target;
    std::uint8_t Unknown80[0x20];
    void* Previous_Target;
    std::uint8_t UnknownA8[0x10];
    game_stl::Vector<void*> Move_Selection;
    std::uint8_t UnknownD0[0x14];
    std::uint8_t Command_Active;
    std::uint8_t UnknownE5;
    std::uint32_t Command_Flags;
    std::uint16_t Command_Flags_EA;
    std::uint32_t Command_Flags_EC;
    std::uint8_t UnknownF0[0xc];
    std::uint8_t Command_Flag_FC;
    std::uint8_t UnknownFD[0x13];
    std::uint16_t Command_Flags_110;
};
#pragma pack(pop)
static_assert(offsetof(Command_State_ACY, Selection) == 0x40);
static_assert(offsetof(Command_State_ACY, Selection) + offsetof(DynamicVectorClass<void*>, ActiveCount) == 0x50);
static_assert(offsetof(Command_State_ACY, Current_Target) == 0x78);
static_assert(offsetof(Command_State_ACY, Previous_Target) == 0xa0);
static_assert(offsetof(Command_State_ACY, Move_Selection) == 0xb8);
static_assert(offsetof(Command_State_ACY, Command_Active) == 0xe4);
static_assert(offsetof(Command_State_ACY, Command_Flags) == 0xe6);
static_assert(offsetof(Command_State_ACY, Command_Flags_EA) == 0xea);
static_assert(offsetof(Command_State_ACY, Command_Flags_EC) == 0xec);
static_assert(offsetof(Command_State_ACY, Command_Flag_FC) == 0xfc);
static_assert(offsetof(Command_State_ACY, Command_Flags_110) == 0x110);
} // namespace

namespace leaf {
// Callback addresses taken in 1403362d0 and 14033a200. The null path writes AL.
std::uint8_t Broadcast_Packet_Callback_ACY(void* packet, void* context) {
    return context ? held::Formatted_Packet_Callback_HELD(context, packet) : 0;
}
REIMPL_REPLACE(0x14033a490, leaf::Broadcast_Packet_Callback_ACY);

// Rule 15: every return carries only a tested temporary or ignored call result.
void Reload_Changed_AI_Files_ACY(void* self) {
    using Initialize = bool (*)(void*, void*, bool);
    // IAT names checked: ThePerceptionFunctionManagerPtr and System_Initialize.
    void* manager = engine::ai::Perception_Manager_Slot();
    engine::ai::Initialize_Perception_Manager(manager, The_Archive_Manager(), true);
    Load_Goal_Directory_WQ(static_cast<void*>(engine::ai::Goal_Registry_Slot()), 1);
    Load_Goal_Functions_WS(engine::ai::Proposal_Registry_Slot(), 1);
    void* personalities = engine::ai::Get_Personality_Manager();
    Load_AI_Player_Files_XW(personalities, 1);
    Load_Plan_Directories_AAD(static_cast<void*>(engine::ai::Plan_Registry_Slot()), 1);
    Load_AI_Template_Directory_XB(static_cast<void*>(engine::ai::Template_Registry_Slot()), 1);
    Load_Evaluator_Directory_AAD(*&engine::ai::Evaluator_Registry_Slot(), 1);
    Load_Contrast_Definitions_ZW(engine::ai::Contrast_Field<std::uint64_t,0x140b396a0>(), engine::ai::Contrast_Field<std::uint64_t,0x140b396a8>(), engine::ai::Contrast_Field<void,0x140b396b0>());
    Load_Terrain_Effectiveness_WS();
    auto* paths = &static_cast<File_Cache_ACY*>(self)->Changed_Paths;
    Invalidate_Script_Files_YW(paths);
    Reload_Scoring_Script_AAH(engine::ai::Get_Scoring_Manager(), paths);
    auto* modes = *engine::modes::Manager_Field<Mode_Manager_ACY*,0x38>();
    if (modes) {
        // Private recovered leaf_fi routine: exact declared integer return is ignored.
        reimpl::original<std::uint64_t (*)(void*, std::uintptr_t)>(0x14032aa00)(modes->Subplot_Owner, reinterpret_cast<std::uintptr_t>(paths));
    }
}
REIMPL_REPLACE(0x140475260, leaf::Reload_Changed_AI_Files_ACY);

// Callback registered in 140066980; rule 15, both paths are void.
void Reload_AI_Phase_Callback_ACY(std::int32_t phase) {
    if (phase == 1) Reload_Changed_AI_Files_ACY(engine::ai::Get_Data_Manager());
}
REIMPL_REPLACE(0x140065cc0, leaf::Reload_AI_Phase_Callback_ACY);

// Rule 15: the held list refresh returns void, as does the idle path.
void Delete_Save_Confirmation_ACY(std::int32_t phase) {
    if (phase != 1) return;
    const auto selected = engine::saves::Save_Dialog().Selected;
    if (selected == -1) return;
    Delete_Save_Game_UL(&engine::saves::Metadata(), selected);
    Enumerate_Save_Metadata_XQ(&engine::saves::Metadata());
    held::Refresh_Save_Game_List_HELD();
}
REIMPL_REPLACE(0x1400de3e0, leaf::Delete_Save_Confirmation_ACY);

void Initialize_Explore_Status_ACY(void* self, void* force, void* target) {
    Set_Ref_Field_28(self, force);
    auto* status = static_cast<Explore_Status_ACY*>(self);
    status->Target = target;
    status->State_Flags = 0;
    auto* modes = *engine::modes::Manager_Field<Mode_Manager_ACY*,0x38>();
    status->Start_Frame = modes ? modes->Frame : 0;
    Initialize_Moving_Object_List_UU(self);
    Move_Group_To_Least_Threat_ZV(self); // Rule 15: void tail callee.
}
REIMPL_REPLACE(0x1406b02d0, leaf::Initialize_Explore_Status_ACY);

// Callback referenced by 14005d990. Rule 15: residual rax only.
void Reset_Command_State_ACY() {
    auto* state = engine::ui::HUD_Field<Command_State_ACY,0x0>();
    Reset_Command_Mode_ZW(state);
    state->Command_Flags = 0;
    state->Command_Flags_EC = 0;
    state->Command_Flag_FC = 0;
    state->Command_Flags_110 = 0;
    state->Command_Flags_EA = 0;
    state->Command_Active = 0;
    // The three pass-through arguments are unused by the recovered callee.
    Clear_Waypoint_References_UP(state, 0, 0, 0);
    Flush_Resource_References_PB(state);
    auto** object = engine::ui::HUD_Field<void*,0x890>();
    if (*object) {
        Destroy_Object_ZI(*object, 1);
        *object = nullptr;
    }
}
REIMPL_REPLACE(0x140038150, leaf::Reset_Command_State_ACY);

void Delete_Recording_Confirmation_ACY(std::int32_t phase) {
    if (phase != 1) return;
    const auto selected = engine::saves::Load_Dialog().Selected;
    if (selected == -1) return;
    if (engine::saves::Load_Dialog().Recordings) {
        auto* names = *reimpl::at<game_stl::String*>(0x140a61f68);
        (*reimpl::at<BOOL (*)(LPCSTR)>(reimpl::Import::KERNEL32_DeleteFileA))(names[selected].c_str());
        held::Refresh_Recorded_Game_List_HELD();
    } else {
        Delete_Save_Game_UL(&engine::saves::Metadata(), selected);
        Enumerate_Save_Metadata_XQ(&engine::saves::Metadata());
        Refresh_Save_Game_List_YB();
    }
    // Rule 15: all call results are ignored.
}
REIMPL_REPLACE(0x1400bd150, leaf::Delete_Recording_Confirmation_ACY);

// Callback referenced in 14004b250. Rule 15: all calls have ignored results.
void Submit_Selection_Event_ACY() {
    auto* state = engine::ui::HUD_Field<Command_State_ACY,0x0>();
    if (state->Current_Target && state->Current_Target != state->Previous_Target &&
        static_cast<std::uint32_t>(state->Move_Selection.size()) >= 2) {
        Submit_Selection_Move_ZY(state, &state->Move_Selection, 0);
    }
    engine::ui::Clear_Targeting_HUD_Lines(state);
    state->Selection.ActiveCount = 0;
    void* storage = reimpl::call<void*>(0x140769c58, std::uint64_t{0x248});
    void* event = storage ? Construct_Select_Event_TA(storage) : nullptr;
    Collect_Unique_Object_Ids(event, &state->Selection);
    Add_Outgoing_Event_SL(events::Outgoing_Field<void>(), event);
    state->Command_Active = 0;
}
REIMPL_REPLACE(0x140037670, leaf::Submit_Selection_Event_ACY);
} // namespace leaf

// Movement and hero-model initializers; original names inferred from observed behavior.
#include "game/leaf/leaf_kf/leaf_api_kf.hpp"
#include "game/leaf/leaf_zu/leaf_api_zu.hpp"
#include "game/leaf/leaf_zx/leaf_api_zx.hpp"
#include "game/leaf/leaf_zy/leaf_api_zy.hpp"
#include "game/leaf/leaf_aae/leaf_api_aae.hpp"
#include "game/leaf/leaf_aaf/leaf_api_aaf.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_bt/leaf_api_bt.hpp"
#include "game/leaf/leaf_ls/leaf_api_ls.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_oj/leaf_api_oj.hpp"
#include "game/leaf/leaf_pr/leaf_api_pr.hpp"
#include "game/leaf/leaf_rj/leaf_api_rj.hpp"
#include "game/leaf/leaf_ro/leaf_api_ro.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_yp/leaf_api_yp.hpp"
#include "game/leaf/leaf_held/held_api.hpp"
#include "game/statics/singletons.hpp"
#include "game/lua/script/lua_script.hpp"
#include "game/render/model_hierarchy.hpp"
#include <cstddef>
#include <cstdint>

namespace {
template<class Fn> Fn Slot_Init_ACY(void* object, std::size_t slot) {
    return (*static_cast<Fn* const*>(object))[slot];
}
// RefCountClass slots 0/1: AddRef and Release, uint32(receiver), shared ref_count.hpp.
void Assign_Reference_Init_ACY(void*& field, void* replacement) {
    if (field == replacement) return;
    if (field) Slot_Init_ACY<std::uint32_t (*)(void*)>(field, 1)(field);
    field = replacement;
    if (replacement) Slot_Init_ACY<std::uint32_t (*)(void*)>(replacement, 0)(replacement);
}
// SpaceMovementBlockStatus: constructor 140738870 and initializer stores below.
struct Space_Status_Init_ACY {
    std::uint8_t Base[0x30];
    std::uint8_t Listener[0x10];
    std::uint8_t Finished, Attack, Repeat;
    std::uint8_t Pad43[0x0d];
    void* Target;
    std::uint8_t Pad58[8];
    float Distance;
    std::uint32_t Category, Avoidance;
};
static_assert(offsetof(Space_Status_Init_ACY, Listener) == 0x30);
static_assert(offsetof(Space_Status_Init_ACY, Finished) == 0x40);
static_assert(offsetof(Space_Status_Init_ACY, Attack) == 0x41);
static_assert(offsetof(Space_Status_Init_ACY, Repeat) == 0x42);
static_assert(offsetof(Space_Status_Init_ACY, Target) == 0x50);
static_assert(offsetof(Space_Status_Init_ACY, Distance) == 0x60);
static_assert(offsetof(Space_Status_Init_ACY, Category) == 0x64);
static_assert(offsetof(Space_Status_Init_ACY, Avoidance) == 0x68);
// SpaceAmbushBlockStatus: constructor 14073a0b0 and 14073a5a0 stores.
struct Ambush_Status_Init_ACY {
    std::uint8_t Base[0x44];
    std::uint16_t Flags;
    std::uint8_t Pad46[2];
    void* Target;
    std::int32_t Direction;
    float Distance, Angle;
    std::uint8_t Pad5c[4];
    void* Results;
};
static_assert(offsetof(Ambush_Status_Init_ACY, Flags) == 0x44);
static_assert(offsetof(Ambush_Status_Init_ACY, Target) == 0x48);
static_assert(offsetof(Ambush_Status_Init_ACY, Direction) == 0x50);
static_assert(offsetof(Ambush_Status_Init_ACY, Distance) == 0x54);
static_assert(offsetof(Ambush_Status_Init_ACY, Angle) == 0x58);
static_assert(offsetof(Ambush_Status_Init_ACY, Results) == 0x60);
// LandMovementBlockStatus: constructor 14073baf0, movement initializers below.
struct Land_Status_Init_ACY {
    std::uint8_t Base[0x30];
    std::uint8_t Listener[0x10];
    std::uint8_t Finished;
    std::uint8_t Pad41[7];
    void* Target;
    float Distance;
    std::uint8_t Pathfind, Pad55, Attack;
    std::uint8_t Pad57[0x11];
    float Position[3];
    std::uint8_t Pad74[4];
    void* StartRegion;
    void* EndRegion;
    std::uint32_t Category;
};
static_assert(offsetof(Land_Status_Init_ACY, Listener) == 0x30);
static_assert(offsetof(Land_Status_Init_ACY, Finished) == 0x40);
static_assert(offsetof(Land_Status_Init_ACY, Target) == 0x48);
static_assert(offsetof(Land_Status_Init_ACY, Distance) == 0x50);
static_assert(offsetof(Land_Status_Init_ACY, Pathfind) == 0x54);
static_assert(offsetof(Land_Status_Init_ACY, Attack) == 0x56);
static_assert(offsetof(Land_Status_Init_ACY, Position) == 0x68);
static_assert(offsetof(Land_Status_Init_ACY, StartRegion) == 0x78);
static_assert(offsetof(Land_Status_Init_ACY, EndRegion) == 0x80);
static_assert(offsetof(Land_Status_Init_ACY, Category) == 0x88);
// GameObjectClass: embedded signal generator at +38, position at +78.
struct Target_Init_ACY {
    std::uint8_t Base[0x38];
    std::uint8_t SignalGenerator[0x40];
    float Position[3];
};
static_assert(offsetof(Target_Init_ACY, SignalGenerator) == 0x38);
static_assert(offsetof(Target_Init_ACY, Position) == 0x78);
// The TaskForce +f0 lookup (1405f6fb0) yields the owner of the region manager.
struct Region_Owner_Init_ACY { std::uint8_t Pad00[0x38]; void* Manager; };
struct Path_Context_Init_ACY { std::uint8_t Pad00[0x28]; Region_Owner_Init_ACY* Owner; };
static_assert(offsetof(Region_Owner_Init_ACY, Manager) == 0x38);
static_assert(offsetof(Path_Context_Init_ACY, Owner) == 0x28);
void* Region_Manager_Init_ACY(void* force) {
    auto* task_force = static_cast<game::TaskForceClass*>(force);
    return static_cast<Path_Context_Init_ACY*>(leaf::Get_Target_Child_Value_UB(task_force->UnknownF0))->Owner->Manager;
}
void* Signal_Source_Init_ACY(void* target) {
    return target ? static_cast<Target_Init_ACY*>(target)->SignalGenerator : nullptr;
}
bool Is_Task_Force_Init_ACY(void* object) {
    // LuaVar slot 4, Get_Type_Info; TaskForceClass type record 140a441e0.
    return object && luascript::Is_Kind_Of(static_cast<luascript::LuaVar*>(object), luascript::type_info::kTaskForceClass);
}
// Hero-model owner: 1405dafa0 and 1405db2c0 show these owned members.
struct Hero_Descriptor_Init_ACY {
    std::uint8_t Pad00[0x138];
    game_stl::String ModelName;
    game_stl::String BoneName;
};
static_assert(offsetof(Hero_Descriptor_Init_ACY, ModelName) == 0x138);
static_assert(offsetof(Hero_Descriptor_Init_ACY, BoneName) == 0x158);
struct Hero_Model_Init_ACY {
    std::uint8_t Pad00[0x60];
    void* Scene;
    void* Model;
    void* Camera;
    std::uint8_t Pad78[0x20];
    void* Scene2D;
    std::uint8_t Pada0[0x0c];
    float Width, Height;
    std::uint8_t Padb4[0x34];
    Hero_Descriptor_Init_ACY* Descriptor;
};
static_assert(offsetof(Hero_Model_Init_ACY, Scene) == 0x60);
static_assert(offsetof(Hero_Model_Init_ACY, Model) == 0x68);
static_assert(offsetof(Hero_Model_Init_ACY, Camera) == 0x70);
static_assert(offsetof(Hero_Model_Init_ACY, Scene2D) == 0x98);
static_assert(offsetof(Hero_Model_Init_ACY, Width) == 0xac);
static_assert(offsetof(Hero_Model_Init_ACY, Height) == 0xb0);
static_assert(offsetof(Hero_Model_Init_ACY, Descriptor) == 0xe8);
struct Camera_Init_ACY { std::uint8_t Pad00[0x40]; void* Projection; };
static_assert(offsetof(Camera_Init_ACY, Projection) == 0x40);
struct Hierarchy_Init_ACY { std::uint8_t Pad00[0x13c]; float Tint[4]; };
static_assert(offsetof(Hierarchy_Init_ACY, Tint) == 0x13c);
} // namespace

namespace leaf {
// Rule 15: every return is residual; the initializer has no result.
void Initialize_Space_Position_ACY(void* self, void* force, const float* position, float distance, std::uint32_t category, std::uint32_t avoidance) {
    auto* status = static_cast<Space_Status_Init_ACY*>(self);
    if (!Is_Task_Force_Init_ACY(force)) { status->Finished = 1; return; }
    Set_Ref_Field_28(self, force);
    status->Category = category;
    status->Avoidance = avoidance;
    status->Distance = distance;
    Move_Selected_Objects_ZU(self, position, 1);
}
REIMPL_REPLACE(0x140738ee0, leaf::Initialize_Space_Position_ACY);

// Rule 15; an invalid force/target leaves this status unchanged.
void Initialize_Space_Ambush_ACY(void* self, void* force, void* target, std::int32_t direction, float distance, float angle) {
    if (!force || !Is_Task_Force_Init_ACY(force) || !target) return;
    auto* status = static_cast<Ambush_Status_Init_ACY*>(self);
    Set_Ref_Field_28(self, force);
    status->Distance = distance;
    status->Angle = angle;
    status->Target = target;
    status->Direction = direction;
    status->Flags = 0;
    status->Results = nullptr;
    Move_Group_Direction_ZX(self, 1);
}
REIMPL_REPLACE(0x14073a5a0, leaf::Initialize_Space_Ambush_ACY);

// Rule 15. RefCountClass slots 1/0 at 140739163/170 release/acquire target.
void Initialize_Space_Target_ACY(void* self, void* force, void* target, std::uint8_t attack, std::uint8_t repeat, std::uint32_t hardpoint, float distance, std::uint32_t category, std::uint32_t avoidance) {
    auto* status = static_cast<Space_Status_Init_ACY*>(self);
    if (!target || !Is_Task_Force_Init_ACY(force)) { status->Finished = 1; return; }
    Set_Ref_Field_28(self, force);
    Assign_Reference_Init_ACY(status->Target, target);
    status->Repeat = repeat;
    status->Category = category;
    status->Avoidance = avoidance;
    status->Attack = attack;
    status->Distance = distance;
    void* source = Signal_Source_Init_ACY(status->Target);
    Attach_Signal_If_Present_QP(statics::Signal_Generator(), source, status->Listener, 0x1a);
    source = Signal_Source_Init_ACY(status->Target);
    Attach_Signal_If_Present_QP(statics::Signal_Generator(), source, status->Listener, 0x10);
    Move_Selected_Behaviors_AAE(self, status->Target, 1, hardpoint);
}
REIMPL_REPLACE(0x1407390e0, leaf::Initialize_Space_Target_ACY);

// Rule 15. TaskForceClass slots 4/46; region-manager slot 9; RefCountClass slots 0/1.
void Initialize_Land_Position_ACY(void* self, void* force, const float* position, float distance, std::uint8_t pathfind, std::uint32_t category) {
    auto* status = static_cast<Land_Status_Init_ACY*>(self);
    if (!Is_Task_Force_Init_ACY(force)) { status->Finished = 1; return; }
    Set_Ref_Field_28(self, force);
    status->Pathfind = pathfind;
    status->Distance = distance;
    status->Position[0] = position[0];
    status->Position[1] = position[1];
    status->Position[2] = position[2];
    status->Category = category;
    status->Attack = 0;
    if (status->Pathfind) {
        void* manager = Region_Manager_Init_ACY(force);
        // signature from call site 14073c430: RCX=manager, RDX=position; RAX is region.
        // Original snapshots this slot before TaskForce::Get_Position (slot 46, 1405fcc60).
        using Find_Region = void* (*)(void*, const float*);
        auto* region_vtable = *static_cast<Find_Region* const*>(manager);
        float force_position[4]; // rsp+20..30; Get_Position writes three floats.
        const float* current = static_cast<game::TaskForceClass*>(force)->Get_Position(force_position);
        void* region = region_vtable[9](manager, current);
        Assign_Reference_Init_ACY(status->StartRegion, region);
        // signature from call site 14073c465: RCX=manager, RDX=status Position; RAX region.
        region = Slot_Init_ACY<void* (*)(void*, const float*)>(manager, 9)(manager, status->Position);
        Assign_Reference_Init_ACY(status->EndRegion, region);
        if (status->Pathfind && status->StartRegion && status->EndRegion && status->StartRegion != status->EndRegion) {
            Recompute_Group_Path_AAF(self, 1);
            return;
        }
    }
    Move_Group_To_Position_ZX(self, status->Position, 1);
}
REIMPL_REPLACE(0x14073c360, leaf::Initialize_Land_Position_ACY);

// Rule 15. TaskForceClass slots 4/46; region-manager slot 9; RefCountClass slots 0/1.
void Initialize_Land_Target_ACY(void* self, void* force, void* target, float distance, std::uint8_t pathfind, std::uint8_t attack, std::uint32_t category) {
    auto* status = static_cast<Land_Status_Init_ACY*>(self);
    if (!target || !Is_Task_Force_Init_ACY(force)) { status->Finished = 1; return; }
    Set_Ref_Field_28(self, force);
    Assign_Reference_Init_ACY(status->Target, target);
    status->Pathfind = pathfind;
    status->Category = category;
    status->Attack = attack;
    status->Distance = distance;
    void* source = Signal_Source_Init_ACY(status->Target);
    Attach_Signal_If_Present_QP(statics::Signal_Generator(), source, status->Listener, 0x1a);
    source = Signal_Source_Init_ACY(status->Target);
    Attach_Signal_If_Present_QP(statics::Signal_Generator(), source, status->Listener, 0x10);
    if (status->Pathfind) {
        void* manager = Region_Manager_Init_ACY(force);
        // signature from call site 14073c63c: RCX=manager, RDX=force position; RAX region.
        using Find_Region = void* (*)(void*, const float*);
        auto* region_vtable = *static_cast<Find_Region* const*>(manager);
        float force_position[4]; // rsp+20..30; callee 1405fcc60 writes three floats.
        const float* current = static_cast<game::TaskForceClass*>(force)->Get_Position(force_position);
        void* region = region_vtable[9](manager, current);
        Assign_Reference_Init_ACY(status->StartRegion, region);
        // signature from call site 14073c675: RCX=manager, RDX=target Position; RAX region.
        region = Slot_Init_ACY<void* (*)(void*, const float*)>(manager, 9)(manager, static_cast<Target_Init_ACY*>(status->Target)->Position);
        Assign_Reference_Init_ACY(status->EndRegion, region);
    }
    if (status->Pathfind && status->StartRegion && status->EndRegion && status->StartRegion != status->EndRegion) {
        Recompute_Group_Path_AAF(self, 1);
        return;
    }
    Issue_Attack_Order_To_Members_ZY(self, status->Target, 1);
}
REIMPL_REPLACE(0x14073c4f0, leaf::Initialize_Land_Target_ACY);

// Rule 15. Owned scene/model/camera use RefCountClass slots 0/1.
void Build_Hero_Model_ACY(void* self) {
    auto* owner = static_cast<Hero_Model_Init_ACY*>(self);
    Detach_Hero_Pair_RJ(self);
    reimpl::original<void (*)(void*, std::int32_t)>(0x1405dac50)(self, localization::Current_As<std::int32_t>());
    if (!owner->Descriptor) return;
    if (!owner->Model) {
        char filename[0x110]; // rsp+70 through the next local at rsp+180.
        const char* prefix = *reimpl::at<const char*>(0x140a44120); // Data\Art\Models\ prefix.
        char* end = filename;
        do { *end++ = *prefix; } while (*prefix++ != '\0');
        --end;
        const char* name = owner->Descriptor->ModelName.c_str();
        do { *end++ = *name; } while (*name++ != '\0');
        void* model = Load_Model_Animations_YP(filename, nullptr);
        Assign_Reference_Init_ACY(owner->Model, model);
        if (!owner->Model) return;
    }
    void* hierarchy = game::Get_Hierarchy_Model(owner->Model);
    if (!hierarchy) return;
    if (!owner->Camera) {
        void* storage = reimpl::call<void*>(0x140769c58, std::uint64_t{0x48});
        void* camera = storage ? Construct_Camera_BT(storage) : nullptr;
        Assign_Reference_Init_ACY(owner->Camera, camera);
    }
    if (!owner->Scene) {
        void* storage = reimpl::call<void*>(0x140769c58, std::uint64_t{0x288});
        void* scene = storage ? alSimpleScene_Construct_OJ(storage) : nullptr;
        Assign_Reference_Init_ACY(owner->Scene, scene);
        if (!owner->Scene) return;
    }
    if (!owner->Scene2D) {
        void* storage = reimpl::call<void*>(0x140769c58, std::uint64_t{0xa8});
        owner->Scene2D = storage ? Scene2dClass_Construct_RO(storage) : nullptr;
    }
    const std::int32_t bone = Find_Owner_String_Index_RW(hierarchy, owner->Descriptor->BoneName.c_str());
    if (bone >= 0) {
        std::uint32_t transform[12]; // 48-byte output at rsp+40, next local starts rsp+70.
        alHModel_Copy_Matrix_NF(hierarchy, bone, transform);
        if (owner->Width != 0.0f && owner->Height != 0.0f)
            Set_Sub_Floats_LS_Entry(owner->Camera, owner->Width, owner->Height);
        Copy_Block48_LS_Entry(owner->Camera, transform);
        // signature from call site 1405db202: RCX=scene, RDX=camera projection; ignored result.
        Slot_Init_ACY<void (*)(void*, void*)>(owner->Scene, 18)(owner->Scene, static_cast<Camera_Init_ACY*>(owner->Camera)->Projection);
    }
    // signature from call site 1405db212: RCX=scene, RDX=hierarchy; ignored result, slot 21.
    Slot_Init_ACY<void (*)(void*, void*)>(owner->Scene, 21)(owner->Scene, hierarchy);
    Set_Model_Animation_State_RO(owner->Model, 0, 0, 1, 0.0f, 1.0f, 0.0f, 0);
    auto* model = static_cast<Hierarchy_Init_ACY*>(game::Get_Hierarchy_Model(owner->Model));
    model->Tint[0] = 1.0f;
    model->Tint[1] = 1.0f;
    model->Tint[2] = 1.0f;
    model->Tint[3] = 1.0f;
    held::Refresh_Rendered_Texture_HELD(self);
    held::Rebuild_Text_Texture_HELD(self);
    Bind_Model_Text_PR(self);
}
REIMPL_REPLACE(0x1405dafa0, leaf::Build_Hero_Model_ACY);
} // namespace leaf

// Space and land TaskForce movement bindings (original class names from RTTI).
#include "game/leaf/leaf_ac/leaf_api_ac.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_ru/leaf_api_ru.hpp"
#include "game/leaf/leaf_vr/leaf_api_vr.hpp"
#include "game/leaf/leaf_wi/leaf_api_wi.hpp"
#include "game/lua/script/lua_script.hpp"
#include <cmath>
#include <cstring>

namespace {

// TaskForceClass: +e8 points at its definition; +f0 is its current plan.
// Evidence: 1406e7966 / 1406ec43c and 1406ecfc6.
struct Force_Definition_Large_ACY {
    std::uint8_t Unknown00[0x28];
    game_stl::String Name;
};
static_assert(offsetof(Force_Definition_Large_ACY, Name) == 0x28);
struct Force_Large_ACY {
    std::uint8_t Unknown00[0xe8];
    Force_Definition_Large_ACY* Definition;
    void* Plan;
};
static_assert(offsetof(Force_Large_ACY, Definition) == 0xe8);
static_assert(offsetof(Force_Large_ACY, Plan) == 0xf0);

// GameObjectClass: position and orientation triples, read at 1406eca84.
struct Object_Position_Large_ACY {
    std::uint8_t Unknown00[0x78];
    float Position[3];
    float Orientation[3];
};
static_assert(offsetof(Object_Position_Large_ACY, Position) == 0x78);
static_assert(offsetof(Object_Position_Large_ACY, Orientation) == 0x84);

// GameMode slot 63 writes exactly six floats (Land 1403b8020,
// Space 1404d7780): center followed by half-extents.
struct Mode_Bounds_Large_ACY { float Center[3]; float Half_Extents[3]; };
static_assert(offsetof(Mode_Bounds_Large_ACY, Center) == 0);
static_assert(offsetof(Mode_Bounds_Large_ACY, Half_Extents) == 0xc);
static_assert(sizeof(Mode_Bounds_Large_ACY) == 0x18);

luascript::LuaVar* Cast_Large_ACY(luascript::LuaVar* value, std::uintptr_t type) {
    return value && luascript::Is_Kind_Of(value, type) ? value : nullptr;
}

// LuaVar slots 0/1/4 are AddRef/Release/Get_Type_Info, declared in lua_script.hpp.
luascript::LuaUserVar* Retained_Status_Large_ACY(luascript::LuaUserVar* raw, std::uintptr_t type) {
    if (!raw) return nullptr;
    raw->AddRef();
    auto* status = static_cast<luascript::LuaUserVar*>(Cast_Large_ACY(raw, type));
    if (status) status->AddRef();
    raw->Release();
    return status;
}

const char* Force_Name_Large_ACY(void* self) {
    return static_cast<Force_Large_ACY*>(self)->Definition->Name.c_str();
}

// Both Move_To implementations perform the same four independent type tests.
// AITargetLocation slot 13 and TaskForce slot 46 use their shared declarations;
// the latter's stack output is 16 bytes at rsp+40, with three floats written.
bool Destination_Large_ACY(void* self, luascript::LuaScriptClass* script,
                          luascript::LuaTable* params, float* destination,
                          luascript::LuaVar*& position_ref, const char* invalid_message) {
    auto* target = static_cast<luascript::AITargetLocationWrapper*>(
        Cast_Large_ACY(params->Value.First[0], luascript::type_info::kAITargetLocationWrapper));
    auto* object = static_cast<luascript::GameObjectWrapper*>(
        Cast_Large_ACY(params->Value.First[0], luascript::type_info::kGameObjectWrapper));
    auto* force = Cast_Large_ACY(params->Value.First[0], luascript::type_info::kTaskForceClass);
    auto* position = static_cast<luascript::PositionWrapper*>(
        Cast_Large_ACY(params->Value.First[0], luascript::type_info::kPositionWrapper));
    position_ref = position;
    if (position) position->AddRef();
    const float* source;
    float query[4];
    if (target && target->Target) {
        source = target->Target->Get_Position();
    } else if (object && ::engine::lua::Wrapped_Object_Value<void*>(object)) {
        source = static_cast<Object_Position_Large_ACY*>(
            ::engine::lua::Wrapped_Object_Value<void*>(object))->Position;
    } else if (force) {
        source = reinterpret_cast<game::TaskForceClass*>(force)->Get_Position(query);
    } else if (position) {
        source = &position->X;
    } else {
        if (!target && !object)
            leaf::Script_Error_VR(script, invalid_message, Force_Name_Large_ACY(self));
        return false;
    }
    destination[0] = source[0];
    destination[1] = source[1];
    destination[2] = source[2];
    return true;
}

std::uint32_t Float_Bits_Large_ACY(float value) {
    std::uint32_t bits;
    std::memcpy(&bits, &value, sizeof bits);
    return bits;
}

} // namespace

namespace leaf {

void* Space_Task_Force_Move_To_ACY(void* self, void* script_arg, void* params_arg) {
    auto* script = static_cast<luascript::LuaScriptClass*>(script_arg);
    auto* params = static_cast<luascript::LuaTable*>(params_arg);
    if (((reinterpret_cast<std::uintptr_t>(params->Value.Last) - reinterpret_cast<std::uintptr_t>(params->Value.First)) & ~std::uintptr_t{7}) == 0) {
        Script_Error_VR(script, "SpaceTaskForceClass::Move_To -- No destination set for TaskForce %s", Force_Name_Large_ACY(self));
        return nullptr;
    }
    float destination[4]; // Original 16-byte stack region; fourth float stays unwritten.
    luascript::LuaVar* position_ref;
    if (!Destination_Large_ACY(self, script, params, destination, position_ref,
                               "SpaceTaskForceClass::Move_To -- Parameter 1 is not a valid destination for TaskForce %s")) return nullptr;
    luascript::LuaTable* result = nullptr;
    float distance = 1.0e18f; // .rdata 140800804, verified.
    bool valid = true;
    if (params->Value.size() > 1) {
        auto* number = static_cast<luascript::LuaNumber*>(Cast_Large_ACY(params->Value.First[1], luascript::type_info::kLuaNumber));
        if (!number) {
            Script_Error_VR(script, "SpaceTaskForceClass::Move_To -- parameter 2 is not a valid number.");
            valid = false;
        } else {
            number->AddRef();
            distance = static_cast<float>(number->Value);
            number->Release();
        }
    }
    std::uint32_t avoidance = 0x3f;
    if (valid && (((reinterpret_cast<std::uintptr_t>(params->Value.Last) - reinterpret_cast<std::uintptr_t>(params->Value.First)) & ~std::uintptr_t{7}) == 0x18)) {
        auto* text = static_cast<luascript::LuaString*>(Cast_Large_ACY(params->Value.First[2], luascript::type_info::kLuaString));
        if (!text) {
            Script_Error_VR(script, "SpaceTaskForceClass::Move_To -- invalid type for parameter 3.  Expected string.");
            valid = false;
        } else {
            text->AddRef();
            void* manager = foundation::Fixed_Enum_Slot(foundation::Fixed_Enum::Space_Collision);
            // signature from call site 1406e7c93: rcx manager, rdx string,
            // r8 points at avoidance; AL is the success predicate.
            using Lookup = bool (*)(void*, game_stl::String*, std::uint32_t*);
            const bool found = (*static_cast<Lookup**>(manager))[4](manager, &text->Value, &avoidance);
            if (!found) {
                Script_Error_VR(script, "SpaceTaskForceClass::Move_To -- unknown space collision type %s for avoidance parameter.", text->Value.c_str());
                valid = false;
            } else avoidance = ~avoidance;
            text->Release();
        }
    }
    if (valid) {
        auto* memory = game_stl::Game_New(0x80);
        auto* raw = memory ? static_cast<luascript::LuaUserVar*>(Construct_SpaceMovementBlockStatus_Entry(memory)) : nullptr;
        raw->Pool_Index = 0x817; // The original also dereferences a failed allocation.
        auto* status = Retained_Status_Large_ACY(raw, 0x140a44ad8);
        engine::application::Observe_Space_Plan(script, self, "move", nullptr, destination);
        Initialize_Space_Position_ACY(status, self, destination, distance, 0, avoidance);
        if (static_cast<std::uint8_t>(Flag_Check_Child_Record_Entry(status)) == 0)
            result = luascript::Return_Variable(static_cast<luascript::LuaUserVar*>(self), status);
        if (status) status->Release();
    }
    if (position_ref) position_ref->Release();
    return result;
}
REIMPL_REPLACE(0x1406e7940, leaf::Space_Task_Force_Move_To_ACY);

void* Land_Task_Force_Move_To_ACY(void* self, void* script_arg, void* params_arg) {
    auto* script = static_cast<luascript::LuaScriptClass*>(script_arg);
    auto* params = static_cast<luascript::LuaTable*>(params_arg);
    if (((reinterpret_cast<std::uintptr_t>(params->Value.Last) - reinterpret_cast<std::uintptr_t>(params->Value.First)) & ~std::uintptr_t{7}) == 0) {
        Script_Error_VR(script, "LandTaskForceClass::Move_To -- No destination set for TaskForce %s", Force_Name_Large_ACY(self));
        return nullptr;
    }
    float destination[4]; // Original 16-byte stack region; fourth float stays unwritten.
    luascript::LuaVar* position_ref;
    if (!Destination_Large_ACY(self, script, params, destination, position_ref,
                               "LandTaskForceClass::Move_To -- Parameter 1 is not a valid destination for TaskForce %s")) return nullptr;
    std::uint32_t next = 1;
    float distance = 1.0e18f; // .rdata 140800804.
    std::uint8_t pathfind = 0;
    if (static_cast<std::int32_t>(params->Value.size()) > 1) {
        auto* number = static_cast<luascript::LuaNumber*>(Cast_Large_ACY(params->Value.First[1], luascript::type_info::kLuaNumber));
        if (number) {
            number->AddRef();
            next = 2;
            distance = static_cast<float>(number->Value);
            number->Release();
        }
    }
    bool valid = true;
    if (static_cast<std::int32_t>(params->Value.size()) > static_cast<std::int32_t>(next)) {
        auto* boolean = static_cast<luascript::LuaBool*>(Cast_Large_ACY(params->Value.First[next], luascript::type_info::kLuaBool));
        if (!boolean) {
            Script_Error_VR(script, "LandTaskForceClass::Move_To -- Unexpected type for parameter %d.", next);
            valid = false;
        } else {
            boolean->AddRef();
            pathfind = static_cast<std::uint8_t>(boolean->Value);
            boolean->Release();
        }
    }
    luascript::LuaTable* result = nullptr;
    if (valid) {
        auto* memory = game_stl::Game_New(0x90);
        auto* raw = memory ? static_cast<luascript::LuaUserVar*>(Construct_LandMovementBlockStatus_Entry(memory)) : nullptr;
        raw->Pool_Index = 0x819;
        auto* status = Retained_Status_Large_ACY(raw, 0x140a44b08);
        Initialize_Land_Position_ACY(status, self, destination, distance, pathfind, 0);
        if (static_cast<std::uint8_t>(Get_Byte_40_After_Optional_Refresh_Entry(status)) == 0 && status) {
            result = luascript::Alloc_Lua_Table();
            luascript::Push(result, status);
        }
        if (status) status->Release();
    }
    if (position_ref) position_ref->Release();
    return result;
}
REIMPL_REPLACE(0x1406ec410, leaf::Land_Task_Force_Move_To_ACY);

void* Land_Task_Force_Prepare_Ambush_ACY(void* self, void* script_arg, void* params_arg) {
    auto* script = static_cast<luascript::LuaScriptClass*>(script_arg);
    auto* params = static_cast<luascript::LuaTable*>(params_arg);
    const std::uint64_t count = params->Value.size();
    if (count - 4 > 1) {
        Script_Error_VR(script, "Prepare_Ambush -- Invalid number of parameters.  Expected 4, got %d.", count);
        return nullptr;
    }
    auto* target = static_cast<luascript::AITargetLocationWrapper*>(Cast_Large_ACY(params->Value.First[0], luascript::type_info::kAITargetLocationWrapper));
    if (target) target->AddRef();
    auto* wrapper = static_cast<luascript::GameObjectWrapper*>(Cast_Large_ACY(params->Value.First[0], luascript::type_info::kGameObjectWrapper));
    if (wrapper) wrapper->AddRef();
    Object_Position_Large_ACY* object = nullptr;
    if (target) object = reinterpret_cast<Object_Position_Large_ACY*>(target->Target->Get_Target_Object());
    else if (wrapper) object = static_cast<Object_Position_Large_ACY*>(::engine::lua::Wrapped_Object_Value<void*>(wrapper));
    luascript::LuaTable* result = nullptr;
    if (!object) {
        Script_Error_VR(script, "Prepare_Ambush -- Parameter 1 is not a valid destination for TaskForce %s", Force_Name_Large_ACY(self));
    } else {
        auto* direction = static_cast<luascript::LuaString*>(Cast_Large_ACY(params->Value.First[1], luascript::type_info::kLuaString));
        if (!direction) {
            Script_Error_VR(script, "Prepare_Ambush -- Parameter 2 is not a valid string");
        } else {
            direction->AddRef();
            float yaw = object->Orientation[2];
            if (object->Orientation[0] == 0.0f && object->Orientation[1] == 0.0f && yaw == 0.0f) yaw = 0.0f;
            // Original single precision order: pi * 2 / 360, then yaw.
            float radians = 3.1415927410125732f * 2.0f;
            radians = radians / 360.0f;
            radians = radians * yaw;
            const bool tiny = (Float_Bits_Large_ACY(radians) & 0x7f800000u) <= 0x1d000000u;
            const float sine = tiny ? radians : foundation::Sine(radians);
            const float cosine = tiny ? 1.0f : foundation::Cosine(radians);
            float vector[3];
            bool recognized = true;
            using Compare = std::int32_t (*)(const char*, const char*);
            auto compare = foundation::Compare_Case_Insensitive;
            if (compare(direction->Value.c_str(), reimpl::at<const char>(0x1408c26f4)) == 0) {
                vector[0] = -sine; vector[1] = cosine; vector[2] = 0.0f;
            } else if (compare(direction->Value.c_str(), reimpl::at<const char>(0x1408c26fc)) == 0) {
                vector[0] = sine; vector[1] = -cosine; vector[2] = 0.0f;
            } else if (compare(direction->Value.c_str(), reimpl::at<const char>(0x1408c2704)) == 0) {
                vector[0] = cosine; vector[1] = sine; vector[2] = 0.0f;
            } else if (compare(direction->Value.c_str(), reimpl::at<const char>(0x1408c270c)) == 0) {
                vector[0] = -cosine; vector[1] = -sine; vector[2] = -0.0f;
            } else {
                Script_Error_VR(script, "Prepare_Ambush -- Unrecognized direction %s.", direction->Value.c_str());
                recognized = false;
            }
            if (recognized) {
                auto* distance = static_cast<luascript::LuaNumber*>(Cast_Large_ACY(params->Value.First[2], luascript::type_info::kLuaNumber));
                if (distance) distance->AddRef();
                // comisd 0,value; jae rejects ordered nonpositive values; NaN passes.
                if (!distance || 0.0 >= distance->Value) {
                    Script_Error_VR(script, "Prepare_Ambush -- Parameter 3 is not a positive number.");
                } else {
                    const float offset = static_cast<float>(distance->Value);
                    auto* threshold = static_cast<luascript::LuaNumber*>(Cast_Large_ACY(params->Value.First[3], luascript::type_info::kLuaNumber));
                    if (!threshold) {
                        Script_Error_VR(script, "Prepare_Ambush -- Parameter 4 is not a valid number.");
                    } else {
                        threshold->AddRef();
                        const float tolerance = static_cast<float>(threshold->Value);
                        std::uint8_t pathfind = 0;
                        bool valid = true;
                        if (((reinterpret_cast<std::uintptr_t>(params->Value.Last) - reinterpret_cast<std::uintptr_t>(params->Value.First)) & ~std::uintptr_t{7}) == 0x28) {
                            auto* boolean = static_cast<luascript::LuaBool*>(Cast_Large_ACY(params->Value.First[4], luascript::type_info::kLuaBool));
                            if (!boolean) {
                                Script_Error_VR(script, "Prepare_Ambush -- Parameter 5 is not a boolean.");
                                valid = false;
                            } else {
                                boolean->AddRef();
                                pathfind = static_cast<std::uint8_t>(boolean->Value);
                                boolean->Release();
                            }
                        }
                        if (valid) {
                            float scale = Scale_By_Lookup_Or_One(GameObject_Get_Effective_Type_OV(object), reinterpret_cast<std::uint64_t>(object));
                            if (0.0f >= scale) scale = Get_Object_Scale_WI(GameObject_Get_Effective_Type_OV(object), object);
                            float destination[4]; // Original 16-byte stack region; fourth float stays unwritten.
                            destination[2] = vector[2] * offset + object->Position[2];
                            destination[1] = vector[1] * offset + object->Position[1];
                            destination[0] = vector[0] * offset + object->Position[0];
                            const bool direct = 0.0f >= scale;
                            bool found = direct;
                            if (!direct) {
                                float rectangle[4] = {0.0f, 0.0f, scale, scale};
                                for (;;) {
                                    void* mode = *engine::modes::Manager_Field<void*,0x38>();
                                    Mode_Bounds_Large_ACY out;
                                    // GameModeClass slot 63: signature from call site 1406ecf2e,
                                    // rcx=mode, rdx=24-byte output; RAX points at six floats.
                                    // Implementations 1403b8020 / 1404d7780 confirm the layout.
                                    using Bounds = Mode_Bounds_Large_ACY* (*)(void*, Mode_Bounds_Large_ACY*);
                                    auto* bounds = (*static_cast<Bounds**>(mode))[63](mode, &out);
                                    if (std::fabs(destination[0] - bounds->Center[0]) > bounds->Half_Extents[0] ||
                                        std::fabs(destination[1] - bounds->Center[1]) > bounds->Half_Extents[1] ||
                                        std::fabs(destination[2] - bounds->Center[2]) > bounds->Half_Extents[2]) break;
                                    rectangle[0] = destination[0] - scale / 2.0f;
                                    rectangle[1] = destination[1] - scale / 2.0f;
                                    void* player = reimpl::original<void* (*)(void*)>(0x1405f7020)(static_cast<Force_Large_ACY*>(self)->Plan);
                                    float threat = Sum_Rectangle_Threats_RU(*engine::modes::Tactical_Perception_Grid_Field<void*>(), rectangle, ~std::uint64_t{0}, player, 0, 0.0f, nullptr, nullptr);
                                    if (tolerance >= threat) { found = true; break; }
                                    destination[0] = destination[0] + vector[0] * scale;
                                    destination[1] = destination[1] + vector[1] * scale;
                                    destination[2] = destination[2] + vector[2] * scale;
                                }
                            }
                            if (found) {
                                auto* raw = reimpl::original<luascript::LuaUserVar* (*)(std::uint32_t)>(0x1406eacb0)(0x819);
                                auto* status = Retained_Status_Large_ACY(raw, 0x140a44b08);
                                Initialize_Land_Position_ACY(status, self, destination, tolerance, pathfind, 0);
                                if (direct || static_cast<std::uint8_t>(Get_Byte_40_After_Optional_Refresh_Entry(status)) == 0)
                                    result = luascript::Return_Variable(static_cast<luascript::LuaUserVar*>(self), status);
                                if (status) status->Release();
                            }
                        }
                        threshold->Release();
                    }
                }
                if (distance) distance->Release();
            }
            direction->Release();
        }
    }
    if (wrapper) wrapper->Release();
    if (target) target->Release();
    return result;
}
REIMPL_REPLACE(0x1406ec8b0, leaf::Land_Task_Force_Prepare_Ambush_ACY);

} // namespace leaf

#include "game/leaf/leaf_abm/leaf_api_abm.hpp"
#include "game/leaf/leaf_abs/leaf_api_abs.hpp"
#include "game/leaf/leaf_abv/leaf_api_abv.hpp"
#include "game/leaf/leaf_aca/leaf_api_aca.hpp"
#include "game/leaf/leaf_ace/leaf_api_ace.hpp"
#include "game/leaf/leaf_acr/leaf_api_acr.hpp"
#include "game/leaf/leaf_bj/leaf_api_bj.hpp"
#include "game/leaf/leaf_by/leaf_api_by.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_kp/leaf_api_kp.hpp"
#include "game/leaf/leaf_kw/leaf_api_kw.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include "game/leaf/leaf_oh/leaf_api_oh.hpp"
#include "game/leaf/leaf_pn/leaf_api_pn.hpp"
#include "game/leaf/leaf_pt/leaf_api_pt.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include "game/leaf/leaf_sa/leaf_api_sa.hpp"
#include "game/leaf/leaf_sx/leaf_api_sx.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_tn/leaf_api_tn.hpp"
#include "game/leaf/leaf_vd/leaf_api_vd.hpp"
#include "game/leaf/leaf_vi/leaf_api_vi.hpp"
#include "game/leaf/leaf_vz/leaf_api_vz.hpp"
#include "game/leaf/leaf_held/held_api.hpp"
#include <windows.h>
#include <cstring>

namespace {
// Original name unknown: the staging-dialog callback reads event kind, the
// control's narrow name, its checked flag and selection index at these offsets.
struct Staging_Event_UI_ACY {
    std::int32_t Kind;
    std::uint32_t Pad04;
    game_stl::String Name;
    std::uint8_t Checked;
    std::uint8_t Pad29[7];
    std::int32_t Index;
};
static_assert(offsetof(Staging_Event_UI_ACY, Kind) == 0);
static_assert(offsetof(Staging_Event_UI_ACY, Name) == 8);
static_assert(offsetof(Staging_Event_UI_ACY, Checked) == 0x28);
static_assert(offsetof(Staging_Event_UI_ACY, Index) == 0x30);
}
namespace leaf {
void Handle_Campaign_Staging_Event_ACY(void* event) {
    auto& menu = engine::ui::Custom_Campaign();
    const auto& input = *static_cast<Staging_Event_UI_ACY*>(event);
    const std::string_view control(input.Name.c_str(), input.Name.Size);
    if (input.Kind == 0 || (input.Kind == 1 && control == "IDC_CANCEL_BUTTON")) {
        engine::ui::Close_Custom_Campaign();
        Initialize_Single_Player_Menu_VD();
    } else if (input.Kind == 1 && control == "IDC_SELECT_OPTIONS" && menu.Scenario) {
        engine::ui::Open_Staging_Options(1);
    } else if (input.Kind == 1 && control == "IDC_PLAY_BUTTON") {
        if (Start_Staging_Faction_ABM(menu.Faction) & 0xff) engine::ui::Close_Custom_Campaign();
    } else if (input.Kind == 2 && input.Checked) {
        if (control == "IDC_RADIO_CUSTOM_EASY") menu.Difficulty = 0;
        if (control == "IDC_RADIO_CUSTOM_MEDIUM") menu.Difficulty = 1;
        if (control == "IDC_RADIO_CUSTOM_HARD") menu.Difficulty = 2;
    } else if (input.Kind == 7 && control == "IDC_FACTION_COMBO") {
        Refresh_Faction_Controls_TN();
    } else if (input.Kind == 11 && control == "IDC_STAGING_MAP_LIST") {
        if (auto* selected = menu.Selected()) {
            Assign_String_TA(player_profile::Field<game_stl::String>(&PlayerProfileClass::LastScenarioMap),
                             selected->Name.c_str(), selected->Name.Size);
            player_profile::Global().Save();
            engine::ui::Refresh_Campaign_Preview(menu.Dialog, selected);
        }
        Refresh_Faction_Controls_TN();
    }
}
REIMPL_REPLACE(0x1400950f0, leaf::Handle_Campaign_Staging_Event_ACY);
}

namespace {
// GUIGadgetIMEEditboxClass (RTTI vtable 140850bb8). The edit buffer's
// data/length/cursor and surrounding state follow 1401f55b4..1401f6255.
struct Edit_Buffer_UI_ACY {
    wchar_t* Data;
    std::uint8_t Pad08[4];
    std::int32_t Length;
    std::uint8_t Pad10[0x18];
    std::uint8_t CompositionStarted;
    std::uint8_t Pad29[3];
    std::int32_t Cursor;
};
static_assert(offsetof(Edit_Buffer_UI_ACY, Data) == 0);
static_assert(offsetof(Edit_Buffer_UI_ACY, Length) == 0xc);
static_assert(offsetof(Edit_Buffer_UI_ACY, CompositionStarted) == 0x28);
static_assert(offsetof(Edit_Buffer_UI_ACY, Cursor) == 0x2c);
static_assert(sizeof(Edit_Buffer_UI_ACY) == 0x30);
struct Editbox_UI_ACY {
    std::uint8_t Pad00[0x78];
    std::uint8_t Enabled;
    std::uint8_t Pad79[0xa3];
    std::uint32_t DirtyFlags;
    std::int32_t Limit;
    std::uint8_t Pad124[0x11c];
    void* TextRenderer;
    std::uint8_t Pad248[0x48];
    std::uint8_t Active;
    std::uint8_t RestoreActivation;
    std::uint8_t Pad292[6];
    Edit_Buffer_UI_ACY Buffer;
    std::uint8_t Insert;
    std::uint8_t Pad2c9[3];
    std::int32_t Selection;
};
static_assert(offsetof(Editbox_UI_ACY, Enabled) == 0x78);
static_assert(offsetof(Editbox_UI_ACY, DirtyFlags) == 0x11c);
static_assert(offsetof(Editbox_UI_ACY, Limit) == 0x120);
static_assert(offsetof(Editbox_UI_ACY, TextRenderer) == 0x240);
static_assert(offsetof(Editbox_UI_ACY, Active) == 0x290);
static_assert(offsetof(Editbox_UI_ACY, RestoreActivation) == 0x291);
static_assert(offsetof(Editbox_UI_ACY, Buffer) == 0x298);
static_assert(offsetof(Editbox_UI_ACY, Insert) == 0x2c8);
static_assert(offsetof(Editbox_UI_ACY, Selection) == 0x2cc);
struct Activation_Event_UI_ACY {
    std::int32_t Kind;
    std::uint32_t Value4;
    std::uint32_t Value8;
    std::uint8_t Flag;
    std::uint8_t Pad0d[3];
    std::uint64_t Value10;
    std::uint32_t Value18;
    std::uint8_t Pad1c[4];
    game_stl::WString Text;
};
static_assert(offsetof(Activation_Event_UI_ACY, Kind) == 0);
static_assert(offsetof(Activation_Event_UI_ACY, Value4) == 4);
static_assert(offsetof(Activation_Event_UI_ACY, Value8) == 8);
static_assert(offsetof(Activation_Event_UI_ACY, Flag) == 0xc);
static_assert(offsetof(Activation_Event_UI_ACY, Value10) == 0x10);
static_assert(offsetof(Activation_Event_UI_ACY, Value18) == 0x18);
static_assert(offsetof(Activation_Event_UI_ACY, Text) == 0x20);
static_assert(sizeof(Activation_Event_UI_ACY) == 0x40);
using Candidates_UI_ACY = wchar_t[10][256];

template<class Fn> Fn UI_Slot_ACY(void* object, std::size_t slot) {
    return (*reinterpret_cast<Fn**>(object))[slot];
}
std::int32_t Wide_Length_UI_ACY(const wchar_t* text) {
    return (*reimpl::at<decltype(&lstrlenW)>(reimpl::Import::KERNEL32_lstrlenW))(text);
}
void* IME_Context_UI_ACY(void* window) {
    return engine::ime::Get_Context(window);
}
void Release_IME_Context_UI_ACY(void* window, void* context) {
    engine::ime::Release_Context(window,context);
}
std::int32_t Read_IME_Composition_UI_ACY(void* context, std::uint32_t kind, void* output, std::uint32_t bytes) {
    return engine::ime::Composition_String(context,kind,output,bytes);
}
std::uint16_t* Mutable_Element_UI_ACY(void* buffer, std::int32_t index) {
    return leaf::IME_Buffer_Element_AH(buffer, index);
}
void Reset_Activation_Event_UI_ACY(Activation_Event_UI_ACY* event, std::int32_t kind) {
    event->Kind = kind;
    event->Value4 = 0;
    event->Value8 = 0;
    event->Flag = 0;
    event->Value10 = 0;
    event->Value18 = 0;
}
}

namespace leaf {
// GUIGadgetIMEEditboxClass slot 2; AL is the defined return width, including
// the WM_ACTIVATE paths where saved R12D's upper bits are indeterminate.
bool Handle_IME_Editbox_Message_ACY(void* self, void* window, std::uint32_t message,
                                   std::uint64_t wparam, std::uint64_t lparam) {
    auto* edit = static_cast<Editbox_UI_ACY*>(self);
    if (!edit->Enabled || (!edit->Active && (!edit->RestoreActivation || message != 6))) return false;
    if (Handle_Edit_Mouse_ACR(self, message, wparam, lparam)) return true;
    if (!*engine::ime::State_Alias<std::uint8_t>(engine::ime::Shared_State().Enabled)) return false;
    if (message <= 0x100) {
        if (message == 0x100) return static_cast<std::uint8_t>(Handle_Editbox_Key_ABV(self, wparam)) != 0;
        if (message != 6) return false;
        if (static_cast<std::uint16_t>(wparam) != 0 && !edit->RestoreActivation) return false;
        Activation_Event_UI_ACY event;
        event.Text.Pointer = nullptr;
        event.Text.Size = 0;
        event.Text.Capacity = 7;
        struct Guard {game_stl::WString& Text;~Guard(){game_stl::Tidy(&Text);}} guard{event.Text};
        Reset_Activation_Event_UI_ACY(&event, static_cast<std::uint16_t>(wparam) == 0 ? 0x12 : 0x11);
        // Signature from call site 1401f567a / 1401f574f: slot 14,
        // RCX=GUIGadgetIMEEditboxClass receiver, RDX=0x40-byte event.
        UI_Slot_ACY<void (*)(void*, void*)>(self, 14)(self, &event);
        edit->RestoreActivation = static_cast<std::uint16_t>(wparam) == 0;
        wchar_t* data = event.Text.Capacity >= 8 ? event.Text.Pointer : event.Text.Buffer;
        Reset_Activation_Event_UI_ACY(&event, -1);
        event.Text.Size = 0;
        *data = 0;
        return false;
    }
    if (message == 0x102) {
        bool changed = false;
        const auto ch = static_cast<std::uint16_t>(wparam);
        switch (ch) {
            case 2: case 4: case 5: case 6: case 7: case 9: case 10: case 11:
            case 12: case 14: case 15: case 16: case 17: case 18: case 19: case 20:
            case 21: case 23: case 25: case 26: case 27: case 28: case 29: return false;
            case 32: return Handle_Editbox_Character_ACA(self, wparam);
            default: break;
        }
        if (!(std::iswctype(static_cast<wint_t>(ch),0x117)!=0) ||
            (edit->Limit != -1 &&
             (edit->Limit < 1 || edit->Limit <= edit->Buffer.Length))) return false;
        changed = edit->Buffer.Cursor != edit->Selection;
        if (changed) leaf::Erase_IME_Selection_AH(self);
        bool inserted;
        if (!edit->Insert && edit->Buffer.Cursor < edit->Buffer.Length) {
            *Mutable_Element_UI_ACY(&edit->Buffer, edit->Buffer.Cursor) = static_cast<wchar_t>(ch);
            inserted = true;
        } else {
            char byte = static_cast<char>(wparam);
            wchar_t wide[10]{};
            const auto page = engine::ime::Current_Codepage();
            const auto converted=MultiByteToWideChar(page,0,&byte,1,wide,10);
            inserted = converted==1 && Insert_Wide_Character_KP(&edit->Buffer, edit->Buffer.Cursor, wide[0]);
        }
        if (inserted) {
            Update_Hook_Origin_KW(self, static_cast<std::uint32_t>(edit->Buffer.Cursor) + 1, 1);
            changed = true;
        }
        if (changed) {
            Layout_Edit_Renderers_ABS(self);
            // Signature from call site 1401f596b: slot 27, RCX=self only.
            UI_Slot_ACY<void (*)(void*)>(self, 27)(self);
        }
        return changed;
    }
    if (message == 0x101 || message == 0x104 || message == 0x105) {
        if (message != 0x104) {
            std::uint32_t key = 0;
            std::uint64_t old_state = 0;
            if ((engine::ime::Shared_State().Alt_State & 0x80000000ull) == 0 && wparam != 0x12 &&
                (*reimpl::at<decltype(&GetAsyncKeyState)>(reimpl::Import::USER32_GetAsyncKeyState))(0x12) >= 0) {
                key = 0x12; old_state = engine::ime::Shared_State().Alt_State;
            } else if ((engine::ime::Shared_State().Control_State & 0x80000000ull) == 0 && wparam != 0x11 &&
                (*reimpl::at<decltype(&GetAsyncKeyState)>(reimpl::Import::USER32_GetAsyncKeyState))(0x11) >= 0) {
                key = 0x11; old_state = engine::ime::Shared_State().Control_State;
            } else if ((engine::ime::Shared_State().Shift_State & 0x80000000ull) == 0) {
                if (wparam == 0x10) { engine::ime::Shared_State().Shift_State = lparam; return false; }
                if ((*reimpl::at<decltype(&GetAsyncKeyState)>(reimpl::Import::USER32_GetAsyncKeyState))(0x10) >= 0) {
                    key = 0x10; old_state = engine::ime::Shared_State().Shift_State;
                }
            }
            if (key) {
                const std::uint64_t state = (static_cast<std::uint32_t>(old_state) & 0x1ff0000u) | 0xc0000001ull;
                HWND focus = (*reimpl::at<decltype(&GetFocus)>(reimpl::Import::USER32_GetFocus))();
                (*reimpl::at<decltype(&PostMessageW)>(reimpl::Import::USER32_PostMessageW))(focus, 0x101, key, static_cast<LPARAM>(state));
            }
        }
        if (wparam == 0x10) engine::ime::Shared_State().Shift_State = lparam;
        else if (wparam == 0x11) engine::ime::Shared_State().Control_State = lparam;
        else if (wparam == 0x12) engine::ime::Shared_State().Alt_State = lparam;
        return false;
    }
    if (message == 0x10d) {
        edit->Buffer.CompositionStarted = 1;
        float color[4];
        Float4_Set_One(color);
        color[3] = 0.0f;
        // Signature from call site 1401f5ac3: embedded renderer slot 5,
        // RCX=&self->TextRenderer, RDX=16-byte color.
        UI_Slot_ACY<void (*)(void*, const float*)>(&edit->TextRenderer, 5)(&edit->TextRenderer, color);

        return false;
    }
    if (message == 0x10e) {
        Remove_IME_Composition_ACE(self, window, 1, 0);
        Reset_UI_Text_Input();
        Set_Editbox_Selection_Style_PT(self, 0);
        *engine::ime::State_Alias<std::uint8_t>(engine::ime::Shared_State().Reading_Visible) = 0;
        Layout_Edit_Renderers_ABS(self);
        return false;
    }
    if (message == 0x282) {
        switch (wparam) {
            case 4:
                *engine::ime::State_Alias<std::uint8_t>(engine::ime::Shared_State().Candidates.Visible) = 0;
                if (!*engine::ime::State_Alias<std::uint8_t>(engine::ime::Shared_State().Reading_Visible)) {
                    *engine::ime::State_Alias<std::uint32_t>(engine::ime::Shared_State().Candidates.Count) = 0;
                    std::memset(engine::ime::State_Alias<void>(engine::ime::Shared_State().Rows), 0, 0x1400);
                }
                Layout_Edit_Renderers_ABS(self);
                return true;
            case 6: case 8:
                Update_IME_Status_PN(window);
                Layout_Edit_Renderers_ABS(self);
                return false;
            case 14: {
                if (!*engine::ime::State_Alias<std::uint8_t>(engine::ime::Shared_State().Candidates.Visible)) engine::ime::Update_Shared_Reading(window);
                const auto version = Get_Chinese_IME_Version_OH(0);
                switch (version) {
                    case 0x4010804: case 0x4020404: case 0x4020804: case 0x4030404: case 0x4040404: {
                        const bool handled = lparam - 1 <= 1;
                        Layout_Edit_Renderers_ABS(self);
                        return handled;
                    }
                    case 0x5000404: case 0x5010404: case 0x5020404: case 0x5030804: case 0x6000404:
                        if (lparam - 0x10 <= 1 || lparam - 0x1a <= 2) {
                            Layout_Edit_Renderers_ABS(self);
                            return true;
                        }
                        Layout_Edit_Renderers_ABS(self);
                        return false;
                    default: return false;
                }
            }
            case 3: case 5: break;
            default: return true;
        }
        engine::ime::Update_Shared_Candidates(window);
        Layout_Edit_Renderers_ABS(self);
        return true;
    }
    if (message != 0x10f) return false;
    void* context = IME_Context_UI_ACY(window);
    if (!context) return true;
    engine::ime::Owned_Context_Lease lease(window,context);
    wchar_t composition[257];
    if ((lparam & 0x800) != 0) {
        const std::int32_t bytes = Read_IME_Composition_UI_ACY(context, 0x800, composition, 0x200);
        if (bytes > 0) {
            composition[static_cast<std::uint32_t>(bytes) / 2] = 0;
            std::uint32_t length = 0;
            while (composition[length]) ++length;
            Remove_IME_Composition_ACE(self, window, 0, length);
            Assign_Mutable_Wide_Buffer_BY(engine::ime::State_Alias<void>(engine::ime::Shared_State().Composition), composition);
            Feed_Global_Wide_Text_AH(self);
            Reset_UI_Text_Input();
        }
    }
    if ((lparam & 8) != 0) {
        const std::int32_t bytes = Read_IME_Composition_UI_ACY(context, 8, composition, 0x200);
        if (bytes > 0) {
            composition[static_cast<std::uint32_t>(bytes) / 2] = 0;
            std::uint32_t length = 0;
            while (composition[length]) ++length;
            Remove_IME_Composition_ACE(self, window, 0, length);
            Assign_Mutable_Wide_Buffer_BY(engine::ime::State_Alias<void>(engine::ime::Shared_State().Composition), composition);
            auto* attributes = engine::ime::State_Alias<std::uint8_t>(engine::ime::Shared_State().Input.Attributes);
            const auto attribute_bytes = Read_IME_Composition_UI_ACY(context, 0x10, attributes, 0x100);
            if (attribute_bytes > 0 && attribute_bytes < 0x100) attributes[attribute_bytes] = 0;
            if (static_cast<std::uint16_t>(Get_Global_Word_SA()) == 0x404 && Get_Chinese_IME_Version_OH(0) == 0) {
                engine::ime::Publish_Composition_Reading(engine::ime::Shared_State(),
                    +[](HKL layout,std::uint32_t version,std::uint8_t& horizontal) {
                        return engine::ime::Probe_Mapping(layout,version,horizontal);
                    });
            }
            auto cursor = Read_IME_Composition_UI_ACY(context, 0x80, nullptr, 0);
            engine::ime::Set_Composition_Cursor(engine::ime::Shared_State(),cursor);
            if (*engine::ime::State_Alias<std::uint8_t>(engine::ime::Shared_State().Korean)) {
                for (std::int32_t index = 0; index < Wide_Length_UI_ACY(*engine::ime::State_Alias<wchar_t*>(engine::ime::Shared_State().Composition)); ++index)
                    Handle_Editbox_Character_ACA(self, *Mutable_Element_UI_ACY(engine::ime::State_Alias<void>(engine::ime::Shared_State().Composition), index));
                const std::int32_t trailing = Wide_Length_UI_ACY(*engine::ime::State_Alias<wchar_t*>(engine::ime::Shared_State().Composition) +
                    *engine::ime::State_Alias<std::int32_t>(engine::ime::Shared_State().Input));
                for (std::int32_t index = 0; index < trailing; ++index) Handle_Editbox_Character_ACA(self, 0x25);
            }
        }
        edit->DirtyFlags = 0xf;
        // Signature from call site 1401f6255: slot 25, RCX=self only.
        UI_Slot_ACY<void (*)(void*)>(self, 25)(self);
    }
    if ((lparam & 0x20) != 0) {
        if (!engine::ime::Read_Clauses(engine::ime::Shared_State(),context)) {
            lease.Release();
            return true;
        }
    }
    lease.Release();
    Layout_Edit_Renderers_ABS(self);
    return true;
}
REIMPL_REPLACE(0x1401f5590, leaf::Handle_IME_Editbox_Message_ACY);
}
