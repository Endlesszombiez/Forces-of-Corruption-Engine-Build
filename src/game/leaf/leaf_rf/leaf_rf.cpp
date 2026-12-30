#include "game/leaf/leaf_l/flag_value_positive.hpp"
#include "game/modes/fighter_cells.hpp"
#include "game/ai/perception_tokens.hpp"
#include "game/leaf/leaf_re/leaf_api_re.hpp"
#include "game/ability/ability_runtime.hpp"
#include "game/ai/plan_manager.hpp"
#include "game/lua/script/player_wrapper.hpp"
#include "game/modes/perception_grid.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/completion_callbacks.hpp"
// leaf_rf: recovered from the original x64 instruction streams.
#include "core/hook.hpp"
#include "game/leaf/leaf_rf/leaf_api_rf.hpp"
#include "game/chunk/chunk_writer.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/foundation/reference_fixups.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_f/leaf_f.hpp"
#include "game/leaf/leaf_jz/leaf_api_jz.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_ln/leaf_api_ln.hpp"
#include "game/leaf/leaf_lt/leaf_api_lt.hpp"
#include "game/leaf/leaf_mc/leaf_api_mc.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
#include "game/leaf/leaf_nq/leaf_api_nq.hpp"
#include "game/leaf/leaf_nt/leaf_api_nt.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_pa/leaf_api_pa.hpp"
#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
#include "game/leaf/leaf_pi/leaf_api_pi.hpp"
#include "game/leaf/leaf_ql/leaf_api_ql.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_qt/leaf_api_qt.hpp"
#include "game/leaf/leaf_qy/leaf_api_qy.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/singletons.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace {
using String = game_stl::String;
template<class T> using Vector = game_stl::Vector<T>;
// Original names of fields not identified by diagnostics are descriptive.
// GalacticPlayerPerceptualEvaluatorClass: save payload at +a8..b4.
struct GalacticEvaluator {
    std::uint8_t Pad_0[0xa8];
    std::uint32_t Player;
    std::uint32_t Faction;
    std::uint32_t Team;
    std::uint32_t Flags;
};
static_assert(offsetof(GalacticEvaluator, Player) == 0xa8);
static_assert(offsetof(GalacticEvaluator, Faction) == 0xac);
static_assert(offsetof(GalacticEvaluator, Team) == 0xb0);
static_assert(offsetof(GalacticEvaluator, Flags) == 0xb4);
// StoryEventObjectiveTimeoutClass, vtable 14086de40.
struct ObjectiveTimeout {
    std::uint8_t Pad_0[0x360];
    std::uint32_t Timeout;
    std::uint32_t Elapsed;
    std::uint8_t Pad_368[0x4];
    std::uint8_t Active;
    std::uint8_t Pad_36d[0x3];
    String Objective;
};
static_assert(offsetof(ObjectiveTimeout, Timeout) == 0x360);
static_assert(offsetof(ObjectiveTimeout, Elapsed) == 0x364);
static_assert(offsetof(ObjectiveTimeout, Active) == 0x36c);
static_assert(offsetof(ObjectiveTimeout, Objective) == 0x370);
// StoryEventConstructLevelClass, vtable 14086d580.
struct ConstructLevel {
    std::uint8_t Pad_0[0x360];
    std::uint32_t Level;
    std::uint32_t Count;
    Vector<String> Types;
};
static_assert(offsetof(ConstructLevel, Level) == 0x360);
static_assert(offsetof(ConstructLevel, Count) == 0x364);
static_assert(offsetof(ConstructLevel, Types) == 0x368);
// StoryEventAINotificationClass / StoryEventHeroMoveClass string vectors.
struct StoryNames {
    std::uint8_t Pad_0[0x360];
    Vector<String> SourceTypes;
    Vector<String> TargetTypes;
};
static_assert(offsetof(StoryNames, SourceTypes) == 0x360);
static_assert(offsetof(StoryNames, TargetTypes) == 0x378);
// List nodes serialized as key and payload.
struct SaveNode {
    SaveNode* Next;
    SaveNode* Previous;
    std::uint32_t Key;
    std::uint8_t Pad_14[0x4];
    void* Value;
};
static_assert(offsetof(SaveNode, Next) == 0x0);
static_assert(offsetof(SaveNode, Previous) == 0x8);
static_assert(offsetof(SaveNode, Key) == 0x10);
static_assert(offsetof(SaveNode, Value) == 0x18);
static_assert(sizeof(SaveNode) == 0x20);
// SpaceModeClass list at +348.
struct SpaceMode {
    std::uint8_t Pad_0[0x348];
    SaveNode* Head;
};
static_assert(offsetof(SpaceMode, Head) == 0x348);
// HintPerceptualEvaluatorClass, vtable 1408c16e0.
struct HintEvaluator {
    std::uint8_t Pad_0[0x88];
    String Name;
    std::uint64_t ListState;
    SaveNode* Head;
};
static_assert(offsetof(HintEvaluator, Name) == 0x88);
static_assert(offsetof(HintEvaluator, ListState) == 0xa8);
static_assert(offsetof(HintEvaluator, Head) == 0xb0);
// PlayerPerceptualEvaluatorClass identity subobject and saved player.
struct PlayerEvaluator {
    std::uint8_t Pad_0[0x88];
    std::uint8_t Identity[0x10];
    void* Player;
};
static_assert(offsetof(PlayerEvaluator, Identity) == 0x88);
static_assert(offsetof(PlayerEvaluator, Player) == 0x98);
// PlanDefinitionClass, vtable 1408b4a78; final base vtable RefCountClass.
struct PlanDefinition {
    void* Vtable;
    std::uint8_t Pad_8[0x8];
    Vector<void*> Entries;
    Vector<void*> References;
    String Name;
    std::uint8_t Map[0x58];
    Vector<void*> Pointers;
    std::uint8_t Pad_d0[0x10];
};
static_assert(offsetof(PlanDefinition, Vtable) == 0x0);
static_assert(offsetof(PlanDefinition, Entries) == 0x10);
static_assert(offsetof(PlanDefinition, References) == 0x28);
static_assert(offsetof(PlanDefinition, Name) == 0x40);
static_assert(offsetof(PlanDefinition, Map) == 0x60);
static_assert(offsetof(PlanDefinition, Pointers) == 0xb8);
static_assert(sizeof(PlanDefinition) == 0xe0);
// SpawnAbilityClass, diagnostics establish these field meanings.
struct SpawnAbility {
    std::uint8_t Pad_0[0x18];
    String Name;
    std::uint8_t Pad_38[0x28];
    std::uint64_t ApplicableCategories;
    std::uint8_t Pad_68[0x10];
    std::int32_t ApplicableTypeCount;
    std::uint8_t Pad_7c[0xfc];
    float ActivationMinRange;
    float ActivationMaxRange;
    std::uint8_t Pad_180[0x10];
    float CreationDelay;
    float RechargeTime;
    std::uint8_t Pad_198[0x20];
    float SelfDestructRadius;
};
static_assert(offsetof(SpawnAbility, Name) == 0x18);
static_assert(offsetof(SpawnAbility, ApplicableCategories) == 0x60);
static_assert(offsetof(SpawnAbility, ApplicableTypeCount) == 0x78);
static_assert(offsetof(SpawnAbility, ActivationMinRange) == 0x178);
static_assert(offsetof(SpawnAbility, ActivationMaxRange) == 0x17c);
static_assert(offsetof(SpawnAbility, CreationDelay) == 0x190);
static_assert(offsetof(SpawnAbility, RechargeTime) == 0x194);
static_assert(offsetof(SpawnAbility, SelfDestructRadius) == 0x1b8);
// BerserkerAbilityClass, vtable 1408cbc28.
struct BerserkerAbility {
    std::uint8_t Pad_0[0x18];
    String Name;
    std::uint8_t Pad_38[0x28];
    std::uint64_t ApplicableCategories;
    std::uint8_t Pad_68[0x10];
    std::int32_t ApplicableTypeCount;
    std::uint8_t Pad_7c[0xfc];
    float ActivationMinRange;
    float ActivationMaxRange;
    float Speed;
    float Damage;
    float DamageRange;
    float Duration;
};
static_assert(offsetof(BerserkerAbility, Name) == 0x18);
static_assert(offsetof(BerserkerAbility, ApplicableCategories) == 0x60);
static_assert(offsetof(BerserkerAbility, ApplicableTypeCount) == 0x78);
static_assert(offsetof(BerserkerAbility, ActivationMinRange) == 0x178);
static_assert(offsetof(BerserkerAbility, ActivationMaxRange) == 0x17c);
static_assert(offsetof(BerserkerAbility, Speed) == 0x180);
static_assert(offsetof(BerserkerAbility, Damage) == 0x184);
static_assert(offsetof(BerserkerAbility, DamageRange) == 0x188);
static_assert(offsetof(BerserkerAbility, Duration) == 0x18c);
// RedirectBlasterAbilityClass, vtable 1408ca030.
struct RedirectAbility {
    std::uint8_t Pad_0[0x18];
    String Name;
    std::uint8_t Pad_38[0x28];
    std::uint64_t ApplicableCategories;
    std::uint8_t Pad_68[0x10];
    std::int32_t ApplicableTypeCount;
    std::uint8_t Pad_7c[0xfc];
    float RedirectChance;
    float BlockChance;
    float ReactionArc;
    float MaxRedirectionAngle;
};
static_assert(offsetof(RedirectAbility, Name) == 0x18);
static_assert(offsetof(RedirectAbility, ApplicableCategories) == 0x60);
static_assert(offsetof(RedirectAbility, ApplicableTypeCount) == 0x78);
static_assert(offsetof(RedirectAbility, RedirectChance) == 0x178);
static_assert(offsetof(RedirectAbility, BlockChance) == 0x17c);
static_assert(offsetof(RedirectAbility, ReactionArc) == 0x180);
static_assert(offsetof(RedirectAbility, MaxRedirectionAngle) == 0x184);
// ArcSweepAttackAbilityClass, vtable 1408c4f00.
struct ArcSweepAbility {
    std::uint8_t Pad_0[0x18];
    String Name;
    std::uint8_t Pad_38[0x28];
    std::uint64_t ApplicableCategories;
    std::uint8_t Pad_68[0x10];
    std::int32_t ApplicableTypeCount;
    std::uint8_t Pad_7c[0xfc];
    float ActivationChance;
    float ActivationMinRange;
    float ActivationMaxRange;
    float Damage;
    float DamagePercentage;
    std::uint8_t Pad_18c[0x4];
    std::int32_t AttackAnimation;
    std::uint8_t Pad_194[0x4];
    std::int32_t AnimationLimit;
};
static_assert(offsetof(ArcSweepAbility, Name) == 0x18);
static_assert(offsetof(ArcSweepAbility, ApplicableCategories) == 0x60);
static_assert(offsetof(ArcSweepAbility, ApplicableTypeCount) == 0x78);
static_assert(offsetof(ArcSweepAbility, ActivationChance) == 0x178);
static_assert(offsetof(ArcSweepAbility, ActivationMinRange) == 0x17c);
static_assert(offsetof(ArcSweepAbility, ActivationMaxRange) == 0x180);
static_assert(offsetof(ArcSweepAbility, Damage) == 0x184);
static_assert(offsetof(ArcSweepAbility, DamagePercentage) == 0x188);
static_assert(offsetof(ArcSweepAbility, AttackAnimation) == 0x190);
static_assert(offsetof(ArcSweepAbility, AnimationLimit) == 0x198);

// Read-only image constants verified: 1407ffaf8 = 1.0f,
// 1408007f4 = 360.0f, 1408524f8 = 180.0f, 1408b8570 = 5.0.
// Spawn radius uses immediate 0x41200000 (10.0f).
// Buffer occupies [rsp+20,rsp+120) in all four original validators.
void Warn(char* buffer, const String& name, std::uintptr_t format) {
    leaf::Format_Narrow_Unbounded_Flagged_IY(buffer, reimpl::at<const char>(format), name.c_str());
    leaf::Log_Warn_Message_Popup(buffer, 0, 0); // CODEX_INDIRECT rule 8.
}
std::uint8_t Save_Field(ChunkWriterClass* writer, std::uint8_t id, const void* field, std::int32_t bytes) {
    std::uint8_t ok = writer->Begin_Micro_Chunk(id);
    ok &= static_cast<std::uint8_t>(writer->Write(field, bytes, nullptr));
    ok &= static_cast<std::uint8_t>(writer->End_Micro_Chunk());
    return ok;
}
std::uint8_t Save_Text(ChunkWriterClass* writer, std::uint8_t id, const String& text) {
    std::uint8_t ok = writer->Begin_Micro_Chunk(id);
    ok &= static_cast<std::uint8_t>(writer->Write_String(text.c_str(), nullptr));
    ok &= static_cast<std::uint8_t>(writer->End_Micro_Chunk());
    return ok;
}
std::uint8_t Save_Story_Base(void* self, ChunkWriterClass* writer) {
    std::uint8_t ok = writer->Begin_Chunk(0x19) & 1;
    ok &= leaf::StoryEventClass_Save(self, writer); // Direct base call, no vtable dispatch.
    ok &= static_cast<std::uint8_t>(writer->End_Chunk());
    ok &= static_cast<std::uint8_t>(writer->Begin_Chunk(0x1a));
    return ok;
}
std::uint64_t String_Count(const Vector<String>& v) {
    return static_cast<std::uint64_t>((static_cast<std::intptr_t>(reinterpret_cast<std::uintptr_t>(v.Last) - reinterpret_cast<std::uintptr_t>(v.First))) >> 5);
}
std::uint8_t Save_Strings(ChunkWriterClass* writer, Vector<String>& strings, std::uint8_t id) {
    std::uint8_t ok = 1;
    if (String_Count(strings) != 0) {
        std::uint32_t i = 0;
        do {
            ok &= static_cast<std::uint8_t>(writer->Begin_Micro_Chunk(id));
            ok &= static_cast<std::uint8_t>(writer->Write_String(strings.First[i].c_str(), nullptr));
            ok &= static_cast<std::uint8_t>(writer->End_Micro_Chunk());
            ++i;
        } while (static_cast<std::uint64_t>(i) < String_Count(strings));
    }
    return ok;
}
} // namespace

namespace leaf {
std::uint8_t GalacticPlayerPerceptualEvaluatorClass_Save_RF(void* self, void* output, std::uint8_t mode) {
    auto* writer = static_cast<ChunkWriterClass*>(output);
    auto* object = static_cast<GalacticEvaluator*>(self);
    std::uint8_t ok = TacticalObjectPerceptualEvaluatorClass_Save_QY(self, output, mode);
    ok &= static_cast<std::uint8_t>(writer->Begin_Chunk(0x20000));
    ok &= static_cast<std::uint8_t>(Save_Field(writer, 0, &object->Player, 4));
    ok &= static_cast<std::uint8_t>(Save_Field(writer, 1, &object->Team, 4));
    ok &= static_cast<std::uint8_t>(Save_Field(writer, 2, &object->Faction, 4));
    ok &= static_cast<std::uint8_t>(Save_Field(writer, 3, &object->Flags, 4));
    ok &= static_cast<std::uint8_t>(writer->End_Chunk());
    return ok;
}
REIMPL_REPLACE(0x14066d5a0, leaf::GalacticPlayerPerceptualEvaluatorClass_Save_RF);

std::uint32_t PlayerPerceptualEvaluatorClass_Load_RF(void* self, void* input) {
    auto* reader = static_cast<ChunkReaderClass*>(input);
    auto* object = static_cast<PlayerEvaluator*>(self);
    if (reader->Cur_Chunk_Id() != 0x10000) return Load_Perceptual_Evaluator_QT(self, input) & 0xffffff01u; // Original AND AL,1 preserves the upper EAX bits.
    std::uint8_t ok = 1;
    while (reader->Open_Micro_Chunk()) {
        const auto id = reader->Cur_Micro_Chunk_Id();
        if (id == 0) {
            std::uint64_t saved=0;
            object->Player=nullptr;
            const auto read=reader->Read(&saved,sizeof saved,nullptr);
            ok &= static_cast<std::uint8_t>(read);
            if (read && saved) foundation::enqueue_reference_fixup(reinterpret_cast<std::uintptr_t>(&object->Player), saved, 0, 0);
        } else if (id == 1) {
            std::uint64_t saved = 0;
            ok &= static_cast<std::uint8_t>(reader->Read(&saved, 8, nullptr));
            foundation::register_saved_identity(saved, self ? reinterpret_cast<std::uintptr_t>(&object->Identity) : 0);
        }
        reader->Close_Micro_Chunk();
    }
    foundation::enqueue_completion_callback(reinterpret_cast<void*>(reimpl::original<void(*)(void*)>(0x1406dfab0)), self);
    return ok & 1;
}
REIMPL_REPLACE(0x1406e0e70, leaf::PlayerPerceptualEvaluatorClass_Load_RF);

std::uint32_t SpaceModeClass_Save_RF(void* self, void* output, std::uint8_t mode) {
    if (mode) return 1;
    auto* writer = static_cast<ChunkWriterClass*>(output);
    auto* object = static_cast<SpaceMode*>(self);
    std::uint8_t ok = writer->Begin_Chunk(0) & 1;
    void* system = engine::modes::fighter_cells::Get();
    ok &= static_cast<std::uint8_t>(reimpl::original<bool(*)(void*, void*)>(0x1404fad30)(system, output));
    ok &= static_cast<std::uint8_t>(writer->End_Chunk());
    for (SaveNode* node = object->Head->Next; node != object->Head; node = node->Next) {
        ok &= static_cast<std::uint8_t>(writer->Begin_Chunk(1));
        ok &= static_cast<std::uint8_t>(writer->Begin_Chunk(2));
        ok &= static_cast<std::uint8_t>(Save_Field(writer, 0, &node->Key, 4));
        ok &= static_cast<std::uint8_t>(writer->End_Chunk());
        ok &= static_cast<std::uint8_t>(writer->Begin_Chunk(3));
        ok &= static_cast<std::uint8_t>(Save_Timed_Collections_PI(node->Value, writer));
        ok &= static_cast<std::uint8_t>(writer->End_Chunk());
        ok &= static_cast<std::uint8_t>(writer->End_Chunk());
    }
    return ok;
}
REIMPL_REPLACE(0x1404d89a0, leaf::SpaceModeClass_Save_RF);

void* PlanDefinitionClass_Delete_RF(void* self, std::uint32_t flags) {
    auto* object = static_cast<PlanDefinition*>(self);
    if (object->Pointers.First) game_stl::Free_Storage(&object->Pointers);
    engine::ai::Destroy_Plan_Reference_Map(&object->Map);
    game_stl::Tidy(&object->Name);
    Tidy_Reference_Vector_MC(&object->References);
    if (object->Entries.First) game_stl::Free_Storage(&object->Entries);
    engine::ai::Install_Plan_Reference_Base(self);
    if (flags & 1) game_stl::Game_Delete(self, 0xe0);
    return self;
}
REIMPL_REPLACE(0x14066ed20, leaf::PlanDefinitionClass_Delete_RF);

std::uint8_t StoryEventObjectiveTimeoutClass_Save_RF(void* self, void* output) {
    auto* writer = static_cast<ChunkWriterClass*>(output);
    auto* object = static_cast<ObjectiveTimeout*>(self);
    std::uint8_t ok = Save_Story_Base(self, writer);
    ok &= static_cast<std::uint8_t>(Save_Field(writer, 0x17, &object->Timeout, 4));
    ok &= static_cast<std::uint8_t>(Save_Field(writer, 0x2a, &object->Elapsed, 4));
    ok &= static_cast<std::uint8_t>(Save_Field(writer, 0x18, &object->Active, 1));
    ok &= static_cast<std::uint8_t>(Save_Text(writer, 0x30, object->Objective));
    ok &= static_cast<std::uint8_t>(writer->End_Chunk());
    return ok;
}
REIMPL_REPLACE(0x140463910, leaf::StoryEventObjectiveTimeoutClass_Save_RF);

std::uint8_t StoryEventConstructLevelClass_Save_RF(void* self, void* output) {
    auto* writer = static_cast<ChunkWriterClass*>(output);
    auto* object = static_cast<ConstructLevel*>(self);
    std::uint8_t ok = Save_Story_Base(self, writer);
    ok &= static_cast<std::uint8_t>(Save_Strings(writer, object->Types, 0x25));
    ok &= static_cast<std::uint8_t>(Save_Field(writer, 0x27, &object->Count, 4));
    ok &= static_cast<std::uint8_t>(Save_Field(writer, 0x29, &object->Level, 4));
    ok &= static_cast<std::uint8_t>(writer->End_Chunk());
    return ok;
}
REIMPL_REPLACE(0x140463310, leaf::StoryEventConstructLevelClass_Save_RF);

std::uint8_t StoryEventAINotificationClass_Save_RF(void* self, void* output) {
    auto* writer = static_cast<ChunkWriterClass*>(output);
    auto* object = static_cast<StoryNames*>(self);
    std::uint8_t ok = Save_Story_Base(self, writer);
    ok &= static_cast<std::uint8_t>(Save_Strings(writer, object->TargetTypes, 0x25));
    ok &= static_cast<std::uint8_t>(Save_Strings(writer, object->SourceTypes, 0x28));
    ok &= static_cast<std::uint8_t>(writer->End_Chunk());
    return ok;
}
REIMPL_REPLACE(0x140462da0, leaf::StoryEventAINotificationClass_Save_RF);

std::uint8_t HintPerceptualEvaluatorClass_Save_RF(void* self, void* output, std::uint8_t mode) {
    auto* writer = static_cast<ChunkWriterClass*>(output);
    auto* object = static_cast<HintEvaluator*>(self);
    std::uint8_t ok = static_cast<std::uint8_t>(PerceptualEvaluatorClass_Save_NQ(self, output, mode));
    ok &= static_cast<std::uint8_t>(writer->Begin_Chunk(0x10000));
    std::uint8_t list_ok = 0;
    if (reinterpret_cast<std::uintptr_t>(self) != std::uintptr_t{0} - 0xa8 && output) {
        list_ok = writer->Begin_Chunk(0) & 1;
        for (SaveNode* node = object->Head->Next; node != object->Head; node = node->Next) {
            std::uint8_t node_ok = writer->Begin_Chunk(0) & 1;
            node_ok &= static_cast<std::uint8_t>(Save_Field(writer, 1, &node->Key, 4));
            node_ok &= static_cast<std::uint8_t>(Save_Field(writer, 2, &node->Value, 8));
            node_ok &= static_cast<std::uint8_t>(writer->End_Chunk());
            list_ok &= static_cast<std::uint8_t>(node_ok);
        }
        list_ok &= static_cast<std::uint8_t>(writer->End_Chunk());
    }
    const std::uint8_t begun = writer->Begin_Chunk(1);
    ok &= static_cast<std::uint8_t>(static_cast<std::uint8_t>(begun & list_ok));
    ok &= static_cast<std::uint8_t>(Save_Text(writer, 2, object->Name));
    ok &= static_cast<std::uint8_t>(writer->End_Chunk());
    ok &= static_cast<std::uint8_t>(writer->End_Chunk());
    return ok;
}
REIMPL_REPLACE(0x1406df180, leaf::HintPerceptualEvaluatorClass_Save_RF);

void SpawnAbilityClass_Validate_RF(void* self) {
    Validate_Special_Ability_NT(self); // Direct base validation.
    auto* object = static_cast<SpawnAbility*>(self);
    auto warn=[&](const char* format){engine::abilities::Warn(format,object->Name.c_str());};
    if (object->ActivationMinRange < 0.0f) {
        warn("Error: (%s) Activation_Min_Range cannot be less than zero.");
        object->ActivationMinRange = 0.0f;
    }
    if (object->ActivationMaxRange < 0.0f) {
        warn("Error: (%s) Activation_Max_Range cannot be less than zero.");
        object->ActivationMaxRange = 0.0f;
    }
    if (object->CreationDelay < 0.0f) {
        warn("Error: (%s) Creation_Delay_In_Seconds cannot be less than zero.");
        object->CreationDelay = 0.0f;
    }
    if (object->RechargeTime < 0.0f) {
        warn("Error: (%s) Recharge_Time cannot be less than zero.");
        object->RechargeTime = 0.0f;
    }
    if (object->SelfDestructRadius <= 0.0f) {
        warn("Error: (%s) Self_Destruct_Radius cannot be less than or equal to zero.");
        object->SelfDestructRadius = 10.0f;
    }
}
REIMPL_REPLACE(0x14071e5b0, leaf::SpawnAbilityClass_Validate_RF);

void BerserkerAbilityClass_Validate_RF(void* self) {
    Validate_Special_Ability_NT(self); // Direct base validation.
    auto* object = static_cast<BerserkerAbility*>(self);
    auto warn=[&](const char* format){engine::abilities::Warn(format,object->Name.c_str());};
    if (object->ActivationMinRange < 0.0f) {
        warn("Error: (%s) Activation_Min_Range cannot be less than zero.");
        object->ActivationMinRange = 0.0f;
    }
    // Original 1407138da clears the minimum again when the maximum is invalid.
    if (object->ActivationMaxRange < 0.0f) {
        warn("Error: (%s) Activation_Max_Range cannot be less than zero.");
        object->ActivationMinRange = 0.0f;
    }
    if (object->Speed <= 0.0f) {
        warn("Error: (%s) Berserker_Speed cannot be less than or equal to zero.");
        object->Speed = 1.0f;
    }
    if (object->Damage <= 0.0f) {
        warn("Error: (%s) Berserker_Damage cannot be less than or equal to zero.");
        object->Damage = 1.0f;
    }
    if (object->DamageRange <= 0.0f) {
        warn("Error: (%s) Berserker_Damage_Range cannot be less than or equal to zero.");
        object->DamageRange = 1.0f;
    }
    if (object->Duration <= 0.0f) {
        warn("Error: (%s) Berserker_Duration_In_Secs cannot be less than or equal to zero.");
        object->Duration = 1.0f;
    }
}
REIMPL_REPLACE(0x140713850, leaf::BerserkerAbilityClass_Validate_RF);

void RedirectBlasterAbilityClass_Validate_RF(void* self) {
    Validate_Special_Ability_NT(self); // Direct base validation.
    auto* object = static_cast<RedirectAbility*>(self);
    auto warn=[&](const char* format){engine::abilities::Warn(format,object->Name.c_str());};
    if (object->ApplicableCategories == 0 && object->ApplicableTypeCount <= 0)
        warn("Warning: (%s) You should really specify a value for either Applicable_Unit_Categories\nor Applicable_Unit_Types, otherwise this ability won't be able to block/redirect fire from any sources.");
    if (object->RedirectChance < 0.0f || object->RedirectChance > 1.0f) {
        warn("Error: (%s) Redirect_Chance must be between 0 and 1.");
        object->RedirectChance = 0.0f;
    }
    if (object->BlockChance < 0.0f || object->BlockChance > 1.0f) {
        warn("Error: (%s) Block_Chance must be between 0 and 1.");
        object->BlockChance = 0.0f;
    }
    if (object->ReactionArc < 0.0f || object->ReactionArc > 360.0f) {
        warn("Error: (%s) Reaction_Arc_In_Degrees must be between 0 and 360.");
        object->ReactionArc = 0.0f;
    }
    if (object->MaxRedirectionAngle < 0.0f || object->MaxRedirectionAngle > 180.0f) {
        warn("Error: (%s) Max_Projectile_Redirection_Angle_In_Degrees must be between 0 and 180.");
        const float value = object->MaxRedirectionAngle;
        // MINSS chooses its second operand for equality or unordered.
        object->MaxRedirectionAngle = value < 0.0f ? 0.0f : (180.0f < value ? 180.0f : value);
    }
}
REIMPL_REPLACE(0x14070a0d0, leaf::RedirectBlasterAbilityClass_Validate_RF);

void ArcSweepAttackAbilityClass_Validate_RF(void* self) {
    // The native prefix is identical to Generic Attack, including repair order.
    GenericAttackAbility_Validate_RE(self);
    auto* object = static_cast<ArcSweepAbility*>(self);
    if (object->AnimationLimit < 0) object->AnimationLimit = 0xffff;
}
REIMPL_REPLACE(0x1406ef580, leaf::ArcSweepAttackAbilityClass_Validate_RF);

// std::codecvt_utf8<wchar_t,1114111,0> slot 7. EAX is a status, not bool.
// The original encodes each 16-bit code unit independently, including surrogates.
std::uint32_t Codecvt_Utf8_Out_RF(void*, std::uint8_t* state, const std::uint16_t* first,
    const std::uint16_t* last, const std::uint16_t** next, std::uint8_t* output,
    std::uint8_t* output_end, std::uint8_t** output_next) {
    *next = first;
    *output_next = output;
    auto* current = *next;
    while (current != last && output != output_end) {
        const std::uint32_t value = *current;
        std::uint32_t trailing;
        std::uint8_t lead;
        if (value < 0x80) { trailing = 0; lead = static_cast<std::uint8_t>(value); }
        else if (value < 0x800) { trailing = 1; lead = static_cast<std::uint8_t>((value >> 6) | 0xc0); }
        else { trailing = 2; lead = static_cast<std::uint8_t>((value >> 12) | 0xe0); }
        if (*state == 0) { *state = 1; output = *output_next; }
        const auto remaining = static_cast<std::intptr_t>(reinterpret_cast<std::uintptr_t>(output_end) - reinterpret_cast<std::uintptr_t>(output));
        if (remaining < static_cast<std::int64_t>(trailing + 1)) break;
        ++*next;
        **output_next = lead;
        ++*output_next;
        output = *output_next;
        if (trailing != 0) {
            std::uint32_t shift = trailing * 6;
            do {
                shift -= 6;
                --trailing;
                *output = static_cast<std::uint8_t>(((value >> shift) & 0x3f) | 0x80);
                output = *output_next + 1;
                *output_next = output;
            } while (trailing != 0);
        }
        current = *next;
    }
    return first == *next ? 1u : 0u;
}
REIMPL_REPLACE(0x140582920, leaf::Codecvt_Utf8_Out_RF);

// std::codecvt_utf8<wchar_t,1114111,0> slot 6. Accepts the original legacy
// five/six-byte forms, truncates valid decoded values to 16 bits, no surrogate pair.
std::uint32_t Codecvt_Utf8_In_RF(void*, std::uint8_t* state, const std::uint8_t* first,
    const std::uint8_t* last, const std::uint8_t** next, std::uint16_t* output,
    std::uint16_t* output_end, std::uint16_t** output_next) {
    *next = first;
    *output_next = output;
    auto* current = *next;
    while (current != last && output != output_end) {
        std::uint32_t value = *current;
        if (value < 0x80) {
            *next = current + 1;
        } else {
            if (value < 0xc0) { *next = current + 1; return 2; }
            std::uint32_t trailing;
            if (value < 0xe0) { value &= 0x1f; trailing = 1; }
            else if (value < 0xf0) { value &= 0x0f; trailing = 2; }
            else if (value < 0xf8) { value &= 7; trailing = 3; }
            else { trailing = 5 - (value < 0xfc ? 1u : 0u); value &= 3; }
            const auto remaining = static_cast<std::intptr_t>(reinterpret_cast<std::uintptr_t>(last) - reinterpret_cast<std::uintptr_t>(current));
            if (remaining < static_cast<std::int64_t>(trailing + 1)) break;
            auto* continuation = current + 1;
            *next = continuation;
            do {
                const std::uint32_t byte = *continuation;
                if (byte - 0x80u > 0x3f) return 2;
                value = (value << 6) | (byte & 0x3f);
                --trailing;
                ++continuation;
                *next = continuation;
            } while (trailing != 0);
        }
        if (*state == 0) *state = 1;
        if (value > 0x10ffff) return 2;
        **output_next = static_cast<std::uint16_t>(value);
        ++*output_next;
        current = *next;
        output = *output_next;
    }
    return first == current ? 1u : 0u;
}
REIMPL_REPLACE(0x1405824a0, leaf::Codecvt_Utf8_In_RF);
} // namespace leaf

namespace {
// GameObjectTypeClass fields touched by hero filtering and evaluators.
struct ObjectType {
    std::uint8_t Pad_0[0x88];
    std::uint8_t Mode88;
    std::uint8_t Mode89;
    std::uint8_t Pad_8a[0x6e];
    String Name;
    std::uint8_t Pad_118[0x4];
    std::uint32_t TypeId;
    std::uint8_t Pad_120[0x1528];
    std::uint64_t Categories;
    std::uint8_t Pad_1650[0x7d0];
    float TargetProperty;
};
static_assert(offsetof(ObjectType, Mode88) == 0x88);
static_assert(offsetof(ObjectType, Mode89) == 0x89);
static_assert(offsetof(ObjectType, Name) == 0xf8);
static_assert(offsetof(ObjectType, TypeId) == 0x11c);
static_assert(offsetof(ObjectType, Categories) == 0x1648);
static_assert(offsetof(ObjectType, TargetProperty) == 0x1e20);
// GameObjectClass / player object prefix: accesses proven by these routines.
struct Object {
    std::uint8_t Pad_0[0x18];
    std::uint8_t Reference[0x20];
    std::uint8_t Signal[0x10];
    std::int32_t PlayerIndex;
    std::int32_t Id;
    std::int32_t Key;
    std::uint8_t Pad_54[0x244];
    ObjectType* Type;
    std::uint8_t Pad_2a0[0x28];
    ObjectType** Types;
    std::int32_t TypeCount;
    std::uint8_t Pad_2d4[0x5f];
    std::int8_t Kind333;
    std::uint8_t Pad_334[0x27];
    std::int8_t Kind35b;
    std::uint8_t Pad_35c[0x12];
    std::int8_t Kind36e;
    std::uint8_t Pad_36f[0x22];
    std::int8_t State391;
    std::uint8_t Pad_392[0xe];
    std::uint8_t Flags;
};
static_assert(offsetof(Object, Reference) == 0x18);
static_assert(offsetof(Object, Signal) == 0x38);
static_assert(offsetof(Object, PlayerIndex) == 0x48);
static_assert(offsetof(Object, Id) == 0x4c);
static_assert(offsetof(Object, Key) == 0x50);
static_assert(offsetof(Object, Type) == 0x298);
static_assert(offsetof(Object, Types) == 0x2c8);
static_assert(offsetof(Object, TypeCount) == 0x2d0);
static_assert(offsetof(Object, Kind333) == 0x333);
static_assert(offsetof(Object, Kind35b) == 0x35b);
static_assert(offsetof(Object, Kind36e) == 0x36e);
static_assert(offsetof(Object, State391) == 0x391);
static_assert(offsetof(Object, Flags) == 0x3a0);
// TacticalUnitAITargetLocationClass receiver and compared location.
struct TargetLocation {
    std::uint8_t Pad_0[0x28];
    Object* Target;
};
static_assert(offsetof(TargetLocation, Target) == 0x28);
// PlayerWrapper cache node: ordered pair key and wrapper value.
struct PairNode {
    PairNode* Next;
    PairNode* Previous;
    std::uint64_t First;
    std::uint64_t Second;
    void* Value;
};
static_assert(offsetof(PairNode, Next) == 0x0);
static_assert(offsetof(PairNode, Previous) == 0x8);
static_assert(offsetof(PairNode, First) == 0x10);
static_assert(offsetof(PairNode, Second) == 0x18);
static_assert(offsetof(PairNode, Value) == 0x20);
static_assert(sizeof(PairNode) == 0x28);
// MSVC hash bucket endpoints.
struct PairBucket {
    PairNode* First;
    PairNode* Last;
};
static_assert(offsetof(PairBucket, First) == 0x0);
static_assert(offsetof(PairBucket, Last) == 0x8);
static_assert(sizeof(PairBucket) == 0x10);
// PlayerWrapper global pair hash map at *140b397c8 (rip 0x1406018ce + 0x537efa).
struct PairMap {
    std::uint8_t Pad_0[0x8];
    PairNode* Head;
    std::uint64_t Size;
    PairBucket* Buckets;
    std::uint8_t Pad_20[0x10];
    std::uint64_t Mask;
};
static_assert(offsetof(PairMap, Head) == 0x8);
static_assert(offsetof(PairMap, Size) == 0x10);
static_assert(offsetof(PairMap, Buckets) == 0x18);
static_assert(offsetof(PairMap, Mask) == 0x30);
// PlayerWrapper, original vtable 1408aa210.
struct PlayerWrapper {
    void* Vtable;
    std::uint8_t Pad_8[0x20];
    std::uint64_t First;
    std::uint64_t Second;
};
static_assert(offsetof(PlayerWrapper, Vtable) == 0x0);
static_assert(offsetof(PlayerWrapper, First) == 0x28);
static_assert(offsetof(PlayerWrapper, Second) == 0x30);
static_assert(sizeof(PlayerWrapper) == 0x38);
// AIFreeStoreClass node whose pointed object supplies the signed key at +50.
struct ObjectNode {
    ObjectNode* Next;
    ObjectNode* Previous;
    Object* Value;
};
static_assert(offsetof(ObjectNode, Next) == 0x0);
static_assert(offsetof(ObjectNode, Previous) == 0x8);
static_assert(offsetof(ObjectNode, Value) == 0x10);
// AIFreeStoreClass hash bucket.
struct ObjectBucket {
    ObjectNode* First;
    ObjectNode* Last;
};
static_assert(offsetof(ObjectBucket, First) == 0x0);
static_assert(offsetof(ObjectBucket, Last) == 0x8);
static_assert(sizeof(ObjectBucket) == 0x10);
// AIFreeStoreClass signed object-key hash map.
struct ObjectMap {
    std::uint8_t Pad_0[0x8];
    ObjectNode* Head;
    std::uint8_t Pad_10[0x8];
    ObjectBucket* Buckets;
    std::uint8_t Pad_20[0x10];
    std::uint64_t Mask;
};
static_assert(offsetof(ObjectMap, Head) == 0x8);
static_assert(offsetof(ObjectMap, Buckets) == 0x18);
static_assert(offsetof(ObjectMap, Mask) == 0x30);
// AIFreeStoreClass (also Galactic/LandFreeStoreClass).
struct FreeStore {
    std::uint8_t Pad_0[0x28];
    std::uint8_t Signal[0x18];
    ObjectMap* Objects;
    std::uint8_t Pad_48[0x58];
    std::uint8_t TypeCounts[0x80];
    Vector<Object*> Pending;
};
static_assert(offsetof(FreeStore, Signal) == 0x28);
static_assert(offsetof(FreeStore, Objects) == 0x40);
static_assert(offsetof(FreeStore, TypeCounts) == 0xa0);
static_assert(offsetof(FreeStore, Pending) == 0x120);
// Integer map value decremented by free store removal.
struct CountNode {
    std::uint8_t Pad_0[0x14];
    std::int32_t Count;
};
static_assert(offsetof(CountNode, Count) == 0x14);
// Successor lookup returns planet with object collection at +b8.
struct Planet {
    std::uint8_t Pad_0[0xb8];
    void* Objects;
};
static_assert(offsetof(Planet, Objects) == 0xb8);
// Tactical planet object collection.
struct ObjectArray {
    std::uint8_t Pad_0[0x158];
    Object** Items;
    std::int32_t Count;
};
static_assert(offsetof(ObjectArray, Items) == 0x158);
static_assert(offsetof(ObjectArray, Count) == 0x160);
// Intrusive list reference points at GameObjectClass::Reference (+18).
struct IntrusiveNode {
    IntrusiveNode* Next;
    IntrusiveNode* Previous;
    std::uint8_t Pad_10[0x8];
    void* Reference;
};
static_assert(offsetof(IntrusiveNode, Next) == 0x0);
static_assert(offsetof(IntrusiveNode, Previous) == 0x8);
static_assert(offsetof(IntrusiveNode, Reference) == 0x18);
// List sentinel embedded at +8; traversal starts at its Previous field (+10).
struct PlayerList {
    std::uint8_t Pad_0[0x8];
    IntrusiveNode Head;
};
static_assert(offsetof(PlayerList, Head) == 0x8);
// Global registry *140b31900 indexes players by PlayerIndex.
struct PlayerRegistry {
    std::uint8_t Pad_0[0x88];
    PlayerList** Players;
};
static_assert(offsetof(PlayerRegistry, Players) == 0x88);
// Persistent unit lookup container at +40.
struct PersistentOwner {
    std::uint8_t Pad_0[0x40];
    std::uint8_t UnitsMap[0x40];
};
static_assert(offsetof(PersistentOwner, UnitsMap) == 0x40);
// Map node value starts +18; dynamic ID array +20/count +28.
struct PersistentNode {
    std::uint8_t Pad_0[0x20];
    std::uint32_t* Ids;
    std::int32_t Count;
};
static_assert(offsetof(PersistentNode, Ids) == 0x20);
static_assert(offsetof(PersistentNode, Count) == 0x28);

void* Find_Object(void* mode, std::uint32_t id) {
    return reimpl::original<void*(*)(void*, void*, std::uint32_t)>(0x14028aa50)(
        engine::modes::Manager_Field<void,0x0>(), mode, id);
}
bool Mode_18(void* manager) {
    return reimpl::original<bool(*)(void*)>(0x14028af80)(manager);
}
} // namespace

namespace leaf {
void* PlayerWrapper_Delete_RF(void* self, std::uint32_t flags) {
 return engine::lua::Delete_Player_Wrapper(self,flags);
}
REIMPL_REPLACE(0x1406018a0, leaf::PlayerWrapper_Delete_RF);

std::uint32_t AIFreeStoreClass_Remove_RF(void* self, void* argument) {
    auto* store = static_cast<FreeStore*>(self);
    auto* object = static_cast<Object*>(argument);
    auto* map = store->Objects;
    const std::int32_t key = object->Key;
    const auto hash = (static_cast<std::uint64_t>(static_cast<std::int64_t>(key)) ^ 0xdeadbeefull) & map->Mask;
    auto& bucket = map->Buckets[hash];
    ObjectNode* node = bucket.Last;
    if (node != map->Head) {
        while (key < node->Value->Key) {
            if (node == bucket.First) { node = map->Head; break; }
            node = node->Previous;
        }
        if (node != map->Head && node->Value->Key < key) node = map->Head;
    }
    bool removed = node != map->Head;
    if (removed) {
        auto* type = static_cast<ObjectType*>(GameObject_Get_Effective_Type_OV(argument));
        // Original key resides in the caller home area: the erase writes an 8-byte iterator here.
        std::uint64_t type_key = type->TypeId;
        void* insert_result[2]; // Original rsp+20..30, 16 bytes.
        auto** result = static_cast<CountNode**>(Insert_Integer_Value_QL(&store->TypeCounts, insert_result,
            reinterpret_cast<const std::uint32_t*>(&type_key)));
        --(*result)->Count;
        reimpl::original<void*(*)(void*, void*, void*)>(0x1404d2200)(store->Objects, &type_key, node);
    }
    Object** cursor = store->Pending.First;
    while (cursor != store->Pending.Last && *cursor != object) ++cursor;
    if (cursor != store->Pending.Last) {
        Object** next = cursor + 1;
        const auto bytes = reinterpret_cast<std::uintptr_t>(store->Pending.Last) - reinterpret_cast<std::uintptr_t>(next);
        std::memmove(cursor, next, static_cast<std::size_t>(bytes));
        --store->Pending.Last;
        removed = true;
    }
    if (removed) {
        Find_Dword_Key_Or_Return_Self_JZ(statics::Signal_Generator(), &object->Signal, &store->Signal, 0x10);
        Find_Dword_Key_Or_Return_Self_JZ(statics::Signal_Generator(), &object->Signal, &store->Signal, 0x1a);
    }
    return removed ? 1u : 0u;
}
REIMPL_REPLACE(0x1404d5000, leaf::AIFreeStoreClass_Remove_RF);

bool StoryEventHeroMoveClass_Matches_RF(void* self, void* source, void* target) {
    if (!target) return false;
    auto* names = static_cast<StoryNames*>(self);
    if (source) {
        auto* type = static_cast<ObjectType*>(GameObject_Get_Effective_Type_OV(source));
        String name;
        Copy_String_Construct(&name, &type->Name);
        const auto count = String_Count(names->SourceTypes);
        bool found = false;
        if (count != 0) {
            std::uint32_t i = 0;
            do {
                const String& candidate = names->SourceTypes.First[i];
                if (candidate.Size == name.Size && std::memcmp(candidate.c_str(), name.c_str(), static_cast<std::size_t>(candidate.Size)) == 0) {
                    found = true;
                    break;
                }
                ++i;
                if (static_cast<std::uint64_t>(i) >= count) break;
            } while (true);
        }
        // The original destroys the temporary without resetting it.
        if (name.Capacity >= 16) game_stl::Deallocate_Bytes(name.Pointer, name.Capacity + 1);
        if (!found) return false;
    }
    String* first = names->TargetTypes.First;
    const auto count = String_Count(names->TargetTypes);
    if (count == 0) return false;
    auto* type = static_cast<Object*>(target)->Type;
    const auto capacity = type->Name.Capacity;
    std::uint32_t i = 0;
    do {
        const String& candidate = first[i];
        const char* text = capacity >= 16 ? type->Name.Pointer : type->Name.Buffer;
        if (candidate.Size == type->Name.Size && std::memcmp(candidate.c_str(), text, static_cast<std::size_t>(candidate.Size)) == 0) return true;
        ++i;
    } while (static_cast<std::uint64_t>(i) < count);
    return false;
}
REIMPL_REPLACE(0x140452bb0, leaf::StoryEventHeroMoveClass_Matches_RF);

bool TacticalUnitAITargetLocationClass_Matches_RF(void* self, std::uint32_t flags, void* argument) {
    auto* location = static_cast<TargetLocation*>(self);
    auto* other = static_cast<TargetLocation*>(argument);
    if (flags & 0x10 || !location->Target) return false;
    ObjectType* type = location->Target->Type;
    void* mode = *engine::modes::Manager_Field<void*,0x38>();
    if (!type->Mode88 && !type->Mode89 && mode &&
        Check_Mode_Grid_Points_PC(mode, other->Target->Id, location->Target, 1)) return false;
    auto* record = static_cast<std::int32_t*>(Get_Cached_Owner_Value_KR(location->Target));
    bool friendly = false;
    if (record[1] != -1) {
        void* value = Get_Cached_Owner_Value_KR(location->Target);
        friendly = Flag_Clear_And_Value_Positive_Entry(value, other->Target);
    }
    Object* object = location->Target;
    std::uint32_t friendly_mask, hostile_mask;
    if (object->Kind333 != -1) { friendly_mask = 0x20; hostile_mask = 0x40; }
    else if (object->Kind35b != -1) { friendly_mask = 0x400; hostile_mask = 0x800; }
    else if (object->Kind36e != -1) { friendly_mask = 0x1000; hostile_mask = 0x2000; }
    else if (object->Type->TargetProperty > 0.0f) { friendly_mask = 0x4000; hostile_mask = 0x8000; }
    else { friendly_mask = 0x80; hostile_mask = 0x100; }
    if ((flags & friendly_mask) && friendly) return true;
    return (flags & hostile_mask) && !friendly;
}
REIMPL_REPLACE(0x140724ef0, leaf::TacticalUnitAITargetLocationClass_Matches_RF);

bool LandPlayerPerceptualEvaluatorClass_Count_RF(void* self, void*, double* result) {
    auto* evaluator = static_cast<PlayerEvaluator*>(self);
    if (!evaluator->Player || !*engine::modes::Tactical_Perception_Grid_Field<void*>()) return false;
    *result = 0.0;
    void* manager = engine::modes::Manager_Field<void,0x0>();
    if (!Is_Unblocked_Tactical_Owner_NA(manager)) {
        auto* id = static_cast<std::uint32_t*>(Next_Mode_Record_PA(manager));
        if (!id) return false;
        auto* planet = static_cast<Planet*>(Find_Object(*engine::modes::Manager_Field<void*,0x38>(), *id));
        if (!planet) return false;
        auto* objects = static_cast<ObjectArray*>(planet->Objects);
        for (std::int32_t i = 0; i < objects->Count; ++i) {
            Object* object = objects->Items[i];
            if (object && !(object->Flags & 4)) *result = *result + 1.0;
        }
    } else {
        auto* registry = *engine::modes::Tactical_Perception_Grid_Field<PlayerRegistry*>();
        auto* player = static_cast<Object*>(evaluator->Player);
        PlayerList* list = registry->Players[player->PlayerIndex];
        for (IntrusiveNode* node = list->Head.Previous; node != &list->Head; node = node->Previous) {
            // Container of the named Reference member; the intrusive pointer is a subobject.
            Object* object = node->Reference ? reinterpret_cast<Object*>(
                static_cast<std::uint8_t*>(node->Reference) - offsetof(Object, Reference)) : nullptr;
            if (object && object->State391 != -1 && !(object->Flags & 0x40)) *result = *result + 1.0;
        }
    }
    const double value = *result;
    *result = value < 0.0 ? 0.0 : (5.0 < value ? 5.0 : value); // MINSD second-operand NaN behavior.
    return true;
}
REIMPL_REPLACE(0x1406d3ff0, leaf::LandPlayerPerceptualEvaluatorClass_Count_RF);

bool TacticalPlayerPerceptualEvaluatorClass_Sum_RF(void* self, void* context, double* result) {
    auto* evaluator = static_cast<PlayerEvaluator*>(self);
    if (!evaluator->Player) return false;
    *result = 0.0;
    std::uint64_t categories = ~std::uint64_t{0};
    Lookup_Lua_Pointer_Bits_NL(context, *engine::ai::Perception_Token_Field<std::uint32_t,0x140a43c60>(), &categories);
    void* manager = engine::modes::Manager_Field<void,0x0>();
    // First mode predicate has a public typed declaration; use its class layout.
    const bool kind3 = leaf_f::Has_Kind3_Pointer_Not_Kind1(static_cast<leaf_f::KindOwner*>(manager));
    if (!kind3 && !Mode_18(manager)) {
        auto* owner = static_cast<PersistentOwner*>(Find_Successor_Field_498_Entry(manager, *engine::modes::Manager_Field<void*,0x38>()));
        if (owner) {
            const std::uint32_t id = static_cast<std::uint32_t>(static_cast<Object*>(evaluator->Player)->Id);
            void* lookup[2]; // Original rsp+20..30.
            auto** found = static_cast<PersistentNode**>(Insert_Persistent_Units_QP(&owner->UnitsMap, lookup, &id));
            auto* node = *found;
            if (reinterpret_cast<std::uintptr_t>(node) != std::uintptr_t{0} - 0x18) {
                for (std::int32_t i = 0; i < node->Count; ++i) {
                    const std::uint32_t object_id = node->Ids[i];
                    if (object_id == 0x3fffff) continue;
                    void* object = Find_Object(*engine::modes::Manager_Field<void*,0x38>(), object_id);
                    if (!object) continue;
                    auto* type = static_cast<ObjectType*>(GameObject_Get_Effective_Type_OV(object));
                    if (type->Categories & categories) {
                        const float value = Get_Type_Scaled_Value_MC(type);
                        *result = static_cast<double>(value) + *result;
                    }
                }
            }
        }
    } else {
        auto* player = static_cast<Object*>(evaluator->Player);
        for (std::int32_t i = 0; i < player->TypeCount; ++i) {
            auto* type = player->Types[i];
            if (type && (type->Categories & categories)) {
                const float value = Get_Type_Scaled_Value_MC(type);
                *result = static_cast<double>(value) + *result;
            }
        }
    }
    return true;
}
REIMPL_REPLACE(0x140736320, leaf::TacticalPlayerPerceptualEvaluatorClass_Sum_RF);
} // namespace leaf
