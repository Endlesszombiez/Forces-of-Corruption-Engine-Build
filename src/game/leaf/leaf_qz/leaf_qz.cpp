#include "game/leaf/leaf_w/leaf_api_w.hpp"
#include "game/players/index_lookup.hpp"
#include "game/ability/ability_runtime.hpp"
#include "game/modes/action_runtime.hpp"
#include "game/ai/plan_manager.hpp"
#include "game/lua/script/member_map.hpp"
#include "game/modes/mode_resource_cleanup.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/completion_callbacks.hpp"
#include "game/story/tutorial_state.hpp"
#include "game/render/draw_text.hpp"
#include "game/render/mesh_object.hpp"
#include "game/render/mesh_readback.hpp"
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "leaf_api_qz.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/chunk/chunk_writer.hpp"
#include <cstddef>
#include <cstdint>
#include "game/leaf/leaf_f/leaf_f.hpp"
#include "game/render/multi_linked_list_member.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_nt/leaf_api_nt.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_lu/leaf_api_lu.hpp"
#include "game/leaf/leaf_cu/leaf_api_cu.hpp"
#include "game/leaf/leaf_qm/leaf_api_qm.hpp"
#include "game/leaf/leaf_mc/leaf_api_mc.hpp"
#include "game/leaf/leaf_mg/leaf_api_mg.hpp"
#include "game/leaf/leaf_oq/leaf_api_oq.hpp"
#include "game/leaf/leaf_oz/leaf_api_oz.hpp"
#include "game/leaf/leaf_av/leaf_api_av.hpp"
#include "game/leaf/leaf_ph/leaf_api_ph.hpp"
#include "game/leaf/leaf_ln/leaf_api_ln.hpp"
#include "game/leaf/leaf_qt/leaf_api_qt.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/leaf/leaf_pa/leaf_api_pa.hpp"
#include "game/leaf/leaf_or/leaf_api_or.hpp"

namespace {
// SpecialAbilityClass-derived definitions: validation loads/stores provide the field evidence.
// Validators retain the base RAX unless a warning replaces it (rule 8: zero).
// Comparison constants: 1.0f at 0x1407ffaf8, -1.0f at 0x14080080c.
// Default stores use immediate IEEE bits: 0x3f800000 = 1, 0x41200000 = 10.
struct Ability {
    std::uint8_t Pad_0[0x18];
    game_stl::String Name;
    std::uint8_t Pad_38[0x4];
    std::int32_t Effect;
    std::uint8_t Pad_40[0x20];
    std::uint64_t Categories;
    std::uint8_t Pad_68[0x10];
    std::int32_t Type_Count;
    std::uint8_t Pad_7c[0xfc];
    union { float Value_178; std::int32_t Political_Change; };
    float Value_17c;
    float Value_180;
    float Value_184;
    float Value_188;
    std::uint8_t Pad_18c[0x14];
    float Min_Range;
    float Max_Range;
    std::uint8_t Pad_1a8[0x18];
    std::int32_t Animation;
    std::uint8_t Pad_1c4[0x4];
    float Distance;
    float Infect_Seconds;
    float Infection_Duration;
    std::uint8_t Pad_1d4[0x14];
    float Explode_Timer;
};
static_assert(offsetof(Ability, Name) == 0x18);
static_assert(offsetof(Ability, Effect) == 0x3c);
static_assert(offsetof(Ability, Categories) == 0x60);
static_assert(offsetof(Ability, Type_Count) == 0x78);
static_assert(offsetof(Ability, Value_178) == 0x178);
static_assert(offsetof(Ability, Political_Change) == 0x178);
static_assert(offsetof(Ability, Value_17c) == 0x17c);
static_assert(offsetof(Ability, Value_180) == 0x180);
static_assert(offsetof(Ability, Value_184) == 0x184);
static_assert(offsetof(Ability, Value_188) == 0x188);
static_assert(offsetof(Ability, Min_Range) == 0x1a0);
static_assert(offsetof(Ability, Max_Range) == 0x1a4);
static_assert(offsetof(Ability, Animation) == 0x1c0);
static_assert(offsetof(Ability, Distance) == 0x1c8);
static_assert(offsetof(Ability, Infect_Seconds) == 0x1cc);
static_assert(offsetof(Ability, Infection_Duration) == 0x1d0);
static_assert(offsetof(Ability, Explode_Timer) == 0x1e8);
// The original buffers span rsp+0x20 to rsp+0x120 (256 bytes).
void Warn(Ability* self, char* buffer, std::uintptr_t format) {
    leaf::Format_Narrow_Unbounded_Flagged_IY(buffer, reimpl::at<const char>(format), self->Name.c_str());
    leaf::Log_Warn_Message_Popup(buffer, 0, 0);
}
}
namespace leaf {
std::uintptr_t PoliticalControlBonusAbilityClass_Validate_QZ(void* self) {
    auto* a = static_cast<Ability*>(self);
    char buffer[0x100];
    std::uintptr_t result = Validate_Special_Ability_NT(self);
    if (a->Political_Change < 1) { result = 0; Warn(a, buffer, 0x1408c9c40); a->Political_Change = 1; }
    if (a->Effect == 6 && a->Value_17c <= 0.0f) { result = 0; Warn(a, buffer, 0x1408c9cd0); a->Value_17c = 10.0f; return result; }
    if (a->Effect != 6 && a->Value_17c > 0.0f) { result = 0; Warn(a, buffer, 0x1408c9d20); a->Value_17c = 0.0f; }
    return result;
}
REIMPL_REPLACE(0x140708fc0, leaf::PoliticalControlBonusAbilityClass_Validate_QZ);

std::uintptr_t CorruptSystemsAbilityClass_Validate_QZ(void* self) {
    auto* a = static_cast<Ability*>(self);
    std::uintptr_t result = Validate_Special_Ability_NT(self);
    if (a->Value_178 < 0.0f) { result = 0; engine::abilities::Warn("Error: (%s) Activation_Min_Range cannot be less than zero.",a->Name.c_str()); a->Value_178 = 0.0f; }
    if (a->Value_17c < 0.0f) { result = 0; engine::abilities::Warn("Error: (%s) Activation_Max_Range cannot be less than zero.",a->Name.c_str()); a->Value_17c = 0.0f; }
    if (a->Value_180 <= 0.0f) { result = 0; engine::abilities::Warn("Error: (%s) Duration_In_Seconds must be greater than zero.",a->Name.c_str()); a->Value_180 = 1.0f; }
    if (a->Value_184 < 0.0f) { result = 0; engine::abilities::Warn("Error: (%s) Shield_Drain_Per_Second cannot be less than zero.",a->Name.c_str()); a->Value_184 = 0.0f; }
    return result;
}
REIMPL_REPLACE(0x14071d8c0, leaf::CorruptSystemsAbilityClass_Validate_QZ);

std::uintptr_t AbsorbBlasterAbilityClass_Validate_QZ(void* self) {
    auto* a = static_cast<Ability*>(self);
    auto warning=[&](const char* format){engine::abilities::Warn(format,a->Name.c_str());};
    std::uintptr_t result = Validate_Special_Ability_NT(self);
    if (a->Categories == 0 && a->Type_Count < 1) { result = 0; warning("Warning: (%s) You should really specify a value for either Applicable_Unit_Categories\nor Applicable_Unit_Types, otherwise this ability won't be able to absorb fire from any sources.");  }
    if (a->Value_178 < 0.0f || a->Value_178 > 1.0f) { result = 0; warning("Error: (%s) Absorb_Chance must be between 0 and 1."); a->Value_178 = 0.0f; }
    if (a->Value_17c < 0.0f || a->Value_17c > 1.0f) { result = 0; warning("Error: (%s) Damage_Absorb_Percentage must be between 0 and 1."); a->Value_17c = 0.0f; }
    if (a->Value_180 < 0.0f) { result = 0; warning("Error: (%s) Damage_Absorb_Amount must be 0 or greater."); a->Value_180 = 0.0f; }
    return result;
}
REIMPL_REPLACE(0x1406ee9a0, leaf::AbsorbBlasterAbilityClass_Validate_QZ);

std::uintptr_t PlanetIncomeGamblingAbilityClass_Validate_QZ(void* self) {
    auto* a = static_cast<Ability*>(self);
    std::uintptr_t result = Validate_Special_Ability_NT(self);
    if (a->Value_178 < 0.0f) { result = 0; engine::abilities::Warn("Error: (%s) Evaluation_Interval_In_Secs cannot be less than zero. Set it to 0.0\nif you don't want the ability to evaluate.",a->Name.c_str()); a->Value_178 = 0.0f; }
    if (a->Value_17c < -1.0f || a->Value_17c > 0.0f) { result = 0; engine::abilities::Warn("Error: (%s) Min_Income_Modifier must be between -1.0 and 0.0",a->Name.c_str()); a->Value_17c = 0.0f; }
    if (a->Value_180 < 0.0f) { result = 0; engine::abilities::Warn("Error: (%s) Max_Income_Modifier cannot be less than 0.0",a->Name.c_str()); a->Value_180 = 0.0f; }
    if (a->Value_184 < 0.0f || a->Value_184 > 1.0f) { result = 0; engine::abilities::Warn("Error: (%s) Chance_To_Win must be between 0.0 and 1.0",a->Name.c_str()); a->Value_184 = 0.0f; }
    return result;
}
REIMPL_REPLACE(0x140708880, leaf::PlanetIncomeGamblingAbilityClass_Validate_QZ);

std::uintptr_t InfectionAbilityClass_Validate_QZ(void* self) {
    auto* a = static_cast<Ability*>(self);
    std::uintptr_t result = Validate_Special_Ability_NT(self);
    if (a->Value_178 < 0.0f) { result = 0; engine::abilities::Warn("Error: (%s) Activation_Min_Range cannot be less than zero.",a->Name.c_str()); a->Value_178 = 0.0f; }
    if (a->Value_17c < 0.0f) { result = 0; engine::abilities::Warn("Error: (%s) Activation_Max_Range cannot be less than zero.",a->Name.c_str()); a->Value_178 = 0.0f; /* Original clears minimum, not maximum. */ }
    if (a->Infect_Seconds < 0.0f) { result = 0; engine::abilities::Warn("Error: (%s) Seconds_To_Infect cannot be less than zero.",a->Name.c_str()); a->Infect_Seconds = 0.0f; }
    if (a->Distance <= 0.0f) { result = 0; engine::abilities::Warn("Error: (%s) Distance_To_Infect cannot be less than or equal to zero.",a->Name.c_str()); a->Distance = 10.0f; }
    if (a->Infection_Duration <= 0.0f) { result = 0; engine::abilities::Warn("Error: (%s) Duration_Of_Infection cannot be less than or equal to zero.",a->Name.c_str()); a->Infection_Duration = 1.0f; }
    return result;
}
REIMPL_REPLACE(0x1406cccc0, leaf::InfectionAbilityClass_Validate_QZ);

std::uintptr_t GrenadeAttackAbilityClass_Validate_QZ(void* self) {
    auto* a = static_cast<Ability*>(self);
    auto warn=[&](const char* format){engine::abilities::Warn(format,a->Name.c_str());};
    std::uintptr_t result = Validate_Special_Ability_NT(self);
    if (a->Categories == 0 && a->Type_Count < 1) { result = 0; warn("Warning: (%s) You should really specify a value for either Applicable_Unit_Categories\nor Applicable_Unit_Types, otherwise this ability won't be able to activate.");  }
    if (a->Min_Range < 0.0f) { result = 0; warn("Error: (%s) Activation_Min_Range cannot be less than zero."); a->Min_Range = 0.0f; }
    if (a->Max_Range < 0.0f) { result = 0; warn("Error: (%s) Activation_Max_Range cannot be less than zero."); a->Max_Range = 0.0f; }
    if (a->Animation == -1) { result = 0; warn("Warning: (%s) Grenade_Toss_Anim is ANIM_INVALID!\nYou should assign a valid animation.");  }
    if (a->Explode_Timer <= 0.0f) { result = 0; warn("Error: (%s) Grenade_Explode_Timer_In_Secs must be greater than zero! Defaulting to 10.0 seconds."); a->Explode_Timer = 10.0f; }
    return result;
}
REIMPL_REPLACE(0x140701000, leaf::GrenadeAttackAbilityClass_Validate_QZ);

std::uintptr_t StunAbilityClass_Validate_QZ(void* self) {
    auto* a = static_cast<Ability*>(self);
    std::uintptr_t result = Validate_Special_Ability_NT(self);
    if (a->Value_178 < 0.0f) { result = 0; engine::abilities::Warn("Error: (%s) Activation_Min_Range cannot be less than zero.",a->Name.c_str()); a->Value_178 = 0.0f; }
    // Original maximum-range error clears the minimum-range field.
    if (a->Value_17c < 0.0f) { result = 0; engine::abilities::Warn("Error: (%s) Activation_Max_Range cannot be less than zero.",a->Name.c_str()); a->Value_178 = 0.0f; }
    if (a->Value_180 < 0.0f) { result = 0; engine::abilities::Warn("Error: (%s) Stun_Time_In_Secs cannot be less than zero.",a->Name.c_str()); a->Value_180 = 0.0f; }
    if (a->Value_184 < 0.0f) { result = 0; engine::abilities::Warn("Error: (%s) Stun_Range cannot be less than zero.",a->Name.c_str()); a->Value_184 = 0.0f; }
    if (a->Value_188 < 0.0f) { result = 0; engine::abilities::Warn("Error: (%s) Stun_Travel_Time_In_Secs cannot be less than zero.",a->Name.c_str()); a->Value_188 = 0.0f; }
    return result;
}
REIMPL_REPLACE(0x1407122f0, leaf::StunAbilityClass_Validate_QZ);

}
namespace {
struct MoveAction {
    std::uint8_t Pad_0[0xc8];
    std::uint32_t Coordinates[7];
    std::uint8_t Flags[6];
    std::uint8_t Pad_ea[0x2];
    std::uint32_t Value_Ec;
    std::uint32_t Value_F0;
    std::uint8_t Tail[0x4];
};
static_assert(offsetof(MoveAction, Coordinates) == 0xc8);
static_assert(offsetof(MoveAction, Flags) == 0xe4);
static_assert(offsetof(MoveAction, Value_Ec) == 0xec);
static_assert(offsetof(MoveAction, Value_F0) == 0xf0);
static_assert(sizeof(MoveAction) == 0xf8);
struct DrawTextLayout {
    void* Vtable;
    std::uint8_t Pad_8[0x38];
    void* Member_Vtable;
    std::uint32_t State;
    std::uint8_t Pad_4c[0x4];
    std::uint8_t Text_Record[0x50];
    float First[4];
    float Second[4];
    void* Texture;
};
static_assert(offsetof(DrawTextLayout, Vtable) == 0x0);
static_assert(offsetof(DrawTextLayout, Member_Vtable) == 0x40);
static_assert(offsetof(DrawTextLayout, State) == 0x48);
static_assert(offsetof(DrawTextLayout, Text_Record) == 0x50);
static_assert(offsetof(DrawTextLayout, First) == 0xa0);
static_assert(offsetof(DrawTextLayout, Second) == 0xb0);
static_assert(offsetof(DrawTextLayout, Texture) == 0xc0);
static_assert(sizeof(DrawTextLayout) == 0xc8);
struct StoryVectors {
    std::uint8_t Pad_0[0x360];
    game_stl::Vector<game_stl::String> First;
    game_stl::Vector<game_stl::String> Second;
    game_stl::Vector<std::uint32_t> Third;
    game_stl::Vector<std::uint32_t> Fourth;
};
static_assert(offsetof(StoryVectors, First) == 0x360);
static_assert(offsetof(StoryVectors, Second) == 0x378);
static_assert(offsetof(StoryVectors, Third) == 0x390);
static_assert(offsetof(StoryVectors, Fourth) == 0x3a8);
struct NamedMap {
    std::uint8_t Pad_0[0x10];
    game_stl::Vector<void*> References;
    game_stl::String Name;
    std::uint8_t Pad_48[0x8];
    std::uint8_t Map[0x58];
    game_stl::Vector<void*> Pointers;
};
static_assert(offsetof(NamedMap, References) == 0x10);
static_assert(offsetof(NamedMap, Name) == 0x28);
static_assert(offsetof(NamedMap, Map) == 0x50);
static_assert(offsetof(NamedMap, Pointers) == 0xa8);
static_assert(sizeof(NamedMap) == 0xc0);
struct Clash {
    std::uint8_t Pad_0[0x18];
    game_stl::Vector<game_stl::ListNode> Records;
    game_stl::Vector<void*> Actions;
    std::uint64_t Count;
};
static_assert(offsetof(Clash, Records) == 0x18);
static_assert(offsetof(Clash, Actions) == 0x30);
static_assert(offsetof(Clash, Count) == 0x48);
static_assert(sizeof(Clash) == 0x50);
struct Mesh {
    std::uint8_t Pad_0[0x10];
    std::uint8_t Links[0x30];
    game_stl::Vector<std::uint32_t> First;
    game_stl::Vector<std::uint32_t> Second;
    std::uint8_t Pad_70[0x10];
    std::uint8_t Dynamic[0x40];
    std::uint8_t Geometry[0x50];
};
static_assert(offsetof(Mesh, Links) == 0x10);
static_assert(offsetof(Mesh, First) == 0x40);
static_assert(offsetof(Mesh, Second) == 0x58);
static_assert(offsetof(Mesh, Dynamic) == 0x80);
static_assert(offsetof(Mesh, Geometry) == 0xc0);
static_assert(sizeof(Mesh) == 0x110);
struct GridOwner {
    std::uint8_t Pad_0[0x190];
    std::int32_t Count;
    std::uint8_t Pad_194[0x4];
    void** Records;
    void* Grid;
    std::uint8_t Pad_1a8[0x8];
    void* Buffer;
};
static_assert(offsetof(GridOwner, Count) == 0x190);
static_assert(offsetof(GridOwner, Records) == 0x198);
static_assert(offsetof(GridOwner, Grid) == 0x1a0);
static_assert(offsetof(GridOwner, Buffer) == 0x1b0);
struct Evaluator {
    std::uint8_t Pad_0[0x90];
    game_stl::String Name;
};
static_assert(offsetof(Evaluator, Name) == 0x90);
struct StoryValues {
    std::uint8_t Pad_0[0x360];
    std::uint32_t First;
    std::uint32_t Second;
    std::uint8_t Pad_368[0x4];
    std::uint8_t Enabled;
};
static_assert(offsetof(StoryValues, First) == 0x360);
static_assert(offsetof(StoryValues, Second) == 0x364);
static_assert(offsetof(StoryValues, Enabled) == 0x36c);
struct StoryNames {
    std::uint8_t Pad_0[0x378];
    game_stl::Vector<game_stl::String> Names;
};
static_assert(offsetof(StoryNames, Names) == 0x378);
struct Request {
    std::uint8_t Pad_0[0x1c];
    std::int32_t Player;
    std::uint8_t Pad_20[0x8];
    std::int32_t Count;
};
static_assert(offsetof(Request, Player) == 0x1c);
static_assert(offsetof(Request, Count) == 0x28);
struct ModeRecord {
    std::uint8_t Pad_0[0x4];
    std::int32_t First;
    std::int32_t Second;
};
static_assert(offsetof(ModeRecord, First) == 0x4);
static_assert(offsetof(ModeRecord, Second) == 0x8);
struct PlayerType {
    std::uint8_t Pad_0[0x20a8];
    std::uint8_t Flag;
};
static_assert(offsetof(PlayerType, Flag) == 0x20a8);
struct PlayerRecord {
    std::uint8_t Pad_0[0x68];
    PlayerType* Type;
};
static_assert(offsetof(PlayerRecord, Type) == 0x68);
template<class T> void Free_Vector_Dwords(game_stl::Vector<T>& v) {
    if (!v.First) return;
    const auto bytes = (reinterpret_cast<std::uintptr_t>(v.End) - reinterpret_cast<std::uintptr_t>(v.First)) & ~std::uint64_t{3};
    game_stl::Deallocate_Bytes(v.First, bytes);
    v.First = v.Last = v.End = nullptr;
}
template<class T> void Free_Vector(game_stl::Vector<T>& v) {
    if (v.First) game_stl::Free_Storage(&v);
}
}
namespace leaf {
void* MoveActionClass_Clone_QZ(void* self) {
 return engine::modes::Clone_Action(self,engine::modes::Action_Kind::Move);
}
REIMPL_REPLACE(0x1405ea330, leaf::MoveActionClass_Clone_QZ);

void* DrawTextClass_Clone_QZ(void* self) {
    return engine::graphics::Clone_Draw_Text(self);
}
REIMPL_REPLACE(0x14025b580, leaf::DrawTextClass_Clone_QZ);

void* StoryEventSingleObjectNameClass_Delete_QZ(void* self, std::uint32_t flags) {
    auto* a = static_cast<StoryVectors*>(self);
    Free_Vector(a->Third);
    Free_Vector_Dwords(a->Second);
    Tidy_Vector_Of_Strings_IY(&a->First);
    StoryEventClass_Destroy_PH(self);
    if (flags & 1) game_stl::Game_Delete(self, 0x3b0);
    return self;
}
REIMPL_REPLACE(0x140450f90, leaf::StoryEventSingleObjectNameClass_Delete_QZ);

void* StoryEventDestroyClass_Delete_QZ(void* self, std::uint32_t flags) {
    auto* a = static_cast<StoryVectors*>(self);
    Free_Vector(a->Fourth);
    Free_Vector(a->Third);
    Tidy_Vector_Of_Strings_IY(&a->Second);
    Tidy_Vector_Of_Strings_IY(&a->First);
    StoryEventClass_Destroy_PH(self);
    if (flags & 1) game_stl::Game_Delete(self, 0x3c8);
    return self;
}
REIMPL_REPLACE(0x140450d40, leaf::StoryEventDestroyClass_Delete_QZ);

void* TaskForceDefinitionClass_Delete_QZ(void* self, std::uint32_t flags) {
    auto* a = static_cast<NamedMap*>(self);
    Free_Vector(a->Pointers);
    if(*reinterpret_cast<void**>(a->Map+8)){engine::lua::Tidy_Member_Map(a->Map);*reinterpret_cast<void**>(a->Map+8)=nullptr;*reinterpret_cast<std::uint64_t*>(a->Map+0x10)=0;}
    game_stl::Tidy(&a->Name);
    Tidy_Reference_Vector_MC(&a->References);
    engine::ai::Install_Plan_Reference_Base(self);
    if (flags & 1) game_stl::Game_Delete(self, 0xc0);
    return self;
}
REIMPL_REPLACE(0x14066f9a0, leaf::TaskForceDefinitionClass_Delete_QZ);

void* ActionDrivenHeroClashClass_Delete_QZ(void* self, std::uint32_t flags) {
    auto* a = static_cast<Clash*>(self);
    reimpl::use_original_vtable(self, 0x1408bd978);
    ActionDrivenHeroClashClass_Clear_Actions_OZ(self);
    a->Actions.Last = a->Actions.First;
    a->Count = 0;
    Free_Vector(a->Actions);
    Free_Vector(a->Records);
    Clear_HeroClashInterface(self);
    if (flags & 1) game_stl::Game_Delete(self, 0x50);
    return self;
}
REIMPL_REPLACE(0x1406aad00, leaf::ActionDrivenHeroClashClass_Delete_QZ);

void* alD3dMesh_Delete_QZ(void* self, std::uint32_t flags) { return engine::graphics::Delete_Mesh_Object(self,flags); }

std::uintptr_t Clear_Grid_Owner_QZ(void* self, std::uint8_t keep) {
    auto* a = static_cast<GridOwner*>(self);
    if (a->Records) {
        for (std::uint32_t i = 0; static_cast<std::int32_t>(i) < a->Count; ++i) {
            void* record = a->Records[i];
            if (record) {
                engine::modes::Reset_Buffered_Record(record);
                game_stl::Game_Delete(record, 0x58);
            }
        }
        game_stl::Game_Delete(a->Records, 0); // Sized delete ignores rdx (rule 8).
        a->Records = nullptr;
        a->Count = 0;
    }
    if (a->Buffer) { game_stl::Game_Delete(a->Buffer, 0); a->Buffer = nullptr; }
    if (a->Grid) {
        void* grid = a->Grid;
        engine::modes::Release_Fow_Grid_Resources(grid);
        game_stl::Game_Delete(grid, 0x1390);
        a->Grid = nullptr;
    }
    return Clear_Tactical_Perception_Grid_MG(keep);
}
REIMPL_REPLACE(0x140365540, leaf::Clear_Grid_Owner_QZ);

std::uint32_t RootLookupPerceptualEvaluatorClass_Load_QZ(void* self, void* input) {
    auto* r = static_cast<ChunkReaderClass*>(input);
    // AND AL,1 preserves the upper 24 bits of the base loader result.
    if (r->Cur_Chunk_Id() != 0x10000) return Load_Perceptual_Evaluator_QT(self, input) & 0xffffff01U;
    std::uint8_t success = 1;
    auto* a = static_cast<Evaluator*>(self);
    while (r->Open_Micro_Chunk()) {
        if (r->Cur_Micro_Chunk_Id() == 0) r->Read_String(reinterpret_cast<std::string*>(&a->Name), nullptr);
        else success = 0;
        r->Close_Micro_Chunk();
    }
    foundation::enqueue_completion_callback(reinterpret_cast<void*>(reimpl::original<void(*)(void*)>(0x1406df330)), self);
    return success & 1;
}
REIMPL_REPLACE(0x1406df860, leaf::RootLookupPerceptualEvaluatorClass_Load_QZ);

std::uint8_t StoryEventElapsedClass_Save_QZ(void* self, void* output) {
    auto* w = static_cast<ChunkWriterClass*>(output);
    auto* a = static_cast<StoryValues*>(self);
    std::uint8_t ok = w->Begin_Chunk(0x19) & 1;
    ok &= StoryEventClass_Save(self, output);
    ok &= static_cast<std::uint8_t>(w->End_Chunk());
    ok &= static_cast<std::uint8_t>(w->Begin_Chunk(0x1a));
    ok &= static_cast<std::uint8_t>(w->Begin_Micro_Chunk(0x17));
    ok &= static_cast<std::uint8_t>(w->Write(&a->First, 4, nullptr));
    ok &= static_cast<std::uint8_t>(w->End_Micro_Chunk());
    ok &= static_cast<std::uint8_t>(w->Begin_Micro_Chunk(0x2a));
    ok &= static_cast<std::uint8_t>(w->Write(&a->Second, 4, nullptr));
    ok &= static_cast<std::uint8_t>(w->End_Micro_Chunk());
    ok &= static_cast<std::uint8_t>(w->Begin_Micro_Chunk(0x18));
    ok &= static_cast<std::uint8_t>(w->Write(&a->Enabled, 1, nullptr));
    ok &= static_cast<std::uint8_t>(w->End_Micro_Chunk());
    return static_cast<std::uint8_t>(w->End_Chunk()) & ok;
}
REIMPL_REPLACE(0x140463580, leaf::StoryEventElapsedClass_Save_QZ);

std::uint8_t StoryEventHeroMoveClass_Save_QZ(void* self, void* output) {
    auto* w = static_cast<ChunkWriterClass*>(output);
    auto* a = static_cast<StoryNames*>(self);
    std::uint8_t ok = w->Begin_Chunk(0x19) & 1;
    ok &= StoryEventClass_Save(self, output);
    ok &= static_cast<std::uint8_t>(w->End_Chunk());
    ok &= static_cast<std::uint8_t>(w->Begin_Chunk(0x1a));
    std::uint32_t i = 0;
    if (a->Names.Last - a->Names.First != 0) do {
        ok &= static_cast<std::uint8_t>(w->Begin_Micro_Chunk(0x25));
        ok &= static_cast<std::uint8_t>(w->Write_String(a->Names.First[i].c_str(), nullptr));
        ok &= static_cast<std::uint8_t>(w->End_Micro_Chunk());
        ++i;
    } while (i < static_cast<std::uint64_t>(a->Names.Last - a->Names.First));
    return static_cast<std::uint8_t>(w->End_Chunk()) & ok;
}
REIMPL_REPLACE(0x140463800, leaf::StoryEventHeroMoveClass_Save_QZ);

std::int32_t SpaceRetreatCoordinatorClass_Request_State_QZ(void* self, std::int32_t player) {
    auto* a = static_cast<Request*>(self);
    void* mode = engine::modes::Manager_Field<void,0x0>();
    if (player == -1 || Is_Unblocked_Tactical_Owner_NA(mode)) return 1;
    if (leaf_f::Has_Kind3_Pointer_Not_Kind1(static_cast<leaf_f::KindOwner*>(mode))) return 1;
    if (reimpl::original<bool(*)(void*)>(0x14028af80)(mode)) return 1;
    if (Next_Mode_Record_PA(mode) && static_cast<ModeRecord*>(Next_Mode_Record_PA(mode))->First != player &&
        static_cast<ModeRecord*>(Next_Mode_Record_PA(mode))->Second != player) return 1;
    if (a->Count > 0) return 2;
    if (a->Player != -1 && a->Player != player) return 5;
    auto* record = ::players::Native_Index_Lookup<PlayerRecord*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(), player);
    if (record && record->Type->Flag &&
        leaf::Pointer_List_Does_Not_Contain_W(engine::tutorial::Field<void>(0x0), record->Type))
        return Player_Activity_State_OR(record);
    return 1;
}
REIMPL_REPLACE(0x1405334e0, leaf::SpaceRetreatCoordinatorClass_Request_State_QZ);

}
