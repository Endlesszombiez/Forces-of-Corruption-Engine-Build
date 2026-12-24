#include "game/ai/perceptual_wrappers.hpp"
#include "game/ability/remote_bomb_runtime.hpp"
#include "game/ability/spawn_runtime.hpp"
#include "game/ability/stealth_runtime.hpp"
#include "game/ability/repair_runtime.hpp"
#include "game/ability/ability_runtime.hpp"
#include "game/modes/action_runtime.hpp"
#include "game/modes/perception_grid.hpp"
#include "game/signals/dispatcher_resources.hpp"
#include "game/simulation/frame_synchronizer.hpp"
// Virtual-method group ln. Method names describe behavior where original names are unknown.
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_ln/leaf_api_ln.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_am/leaf_api_am.hpp"
#include "game/leaf/leaf_w/leaf_api_w.hpp"
#include "game/leaf/leaf_cg/leaf_api_cg.hpp"
#include "game/leaf/leaf_cl/leaf_api_cl.hpp"
#include "game/leaf/leaf_cr/leaf_api_cr.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_jt/leaf_api_jt.hpp"
#include "game/leaf/leaf_kf/leaf_api_kf.hpp"
#include "game/leaf/leaf_km/leaf_api_km.hpp"
#include "game/leaf/leaf_im/leaf_api_im.hpp"
#include "game/leaf/leaf_in/leaf_api_in.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/chunk/chunk_writer.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/collision/collision_common.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/audio/sfx_event_reference.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/static_templates.hpp"
#include "game/statics/tiny_templates.hpp"
#include <intrin.h>
#include <cstddef>
#include <cstdint>

namespace {
#define LN_FIELD(T, F, O) static_assert(offsetof(T, F) == O)
struct OwnedReference { void* Pointer; std::uint64_t State; };
static_assert(sizeof(OwnedReference) == 0x10);
// RTTI RemoteBombAbilityClass (0x1408ccd60): owned reference +180, string +198.
struct RemoteBombLayout {
    void* Vtable; void* RefVtable; std::uint8_t Base[0x170];
    OwnedReference Reference; std::uint8_t Pad190[8]; game_stl::String Name;
};
LN_FIELD(RemoteBombLayout, Vtable, 0); LN_FIELD(RemoteBombLayout, RefVtable, 8);
LN_FIELD(RemoteBombLayout, Reference, 0x180); LN_FIELD(RemoteBombLayout, Name, 0x198);
// RTTI RepairAbilityClass (0x1408ca738), cleanup evidenced by 0x14070c3f0.
struct RepairLayout {
    void* Vtable; void* RefVtable; std::uint8_t Base[0x168];
    std::uint64_t Target; game_stl::String Names[3]; std::uint8_t Pad1e0[8]; OwnedReference Reference;
};
LN_FIELD(RepairLayout, Vtable, 0); LN_FIELD(RepairLayout, RefVtable, 8);
LN_FIELD(RepairLayout, Target, 0x178); LN_FIELD(RepairLayout, Names, 0x180);
LN_FIELD(RepairLayout, Reference, 0x1e8);
// RTTI SensorJammingAbilityClass (0x1408ccc28).
struct SensorLayout {
    void* Vtable; void* RefVtable; std::uint8_t Base[0x170]; game_stl::String Name; float Color[4];
};
LN_FIELD(SensorLayout, Vtable, 0); LN_FIELD(SensorLayout, RefVtable, 8);
LN_FIELD(SensorLayout, Name, 0x180); LN_FIELD(SensorLayout, Color, 0x1a0);
// RTTI SpawnAbilityClass (0x1408cdb30).
struct SpawnLayout {
    void* Vtable; void* RefVtable; std::uint8_t Base[0x170]; OwnedReference First;
    std::uint8_t Pad190[8]; game_stl::String Name; std::uint8_t Pad1b8[8]; OwnedReference Second;
};
LN_FIELD(SpawnLayout, Vtable, 0); LN_FIELD(SpawnLayout, RefVtable, 8);
LN_FIELD(SpawnLayout, First, 0x180); LN_FIELD(SpawnLayout, Name, 0x198); LN_FIELD(SpawnLayout, Second, 0x1c0);
// RTTI StealthAbilityClass (0x1408a32a0).
struct StealthLayout {
    void* Vtable; void* RefVtable; std::uint8_t Base[0x168]; float Color[4]; std::uint32_t State;
};
LN_FIELD(StealthLayout, Vtable, 0); LN_FIELD(StealthLayout, RefVtable, 8);
LN_FIELD(StealthLayout, Color, 0x178); LN_FIELD(StealthLayout, State, 0x188);
// RTTI SpecialAbilityActionClass (0x1408cde98).
struct ActionLayout {
    void* Vtable; std::uint8_t Base[0xc0]; game_stl::String Name;
    void* Target; std::uint8_t Finished;
};
LN_FIELD(ActionLayout, Vtable, 0); LN_FIELD(ActionLayout, Name, 0xc8);
LN_FIELD(ActionLayout, Target, 0xe8); LN_FIELD(ActionLayout, Finished, 0xf0);
// RTTI SpecialAbilityClass (0x140874e28); reset stores and members in 0x14048ca90.
struct SpecialAbilityLayout {
    void* Vtable; void* RefVtable; std::uint8_t Pad10[8]; game_stl::String Name;
    std::uint32_t Kind; std::uint32_t Mode; std::uint16_t Flags; std::uint8_t Flag42;
    std::uint8_t Pad43[0x1d]; void* Field60; std::uint8_t References68[0x20]; void* Field88;
    std::uint8_t References90[0x20]; void* FieldsB0[9]; OwnedReference ReferenceF8;
    game_stl::Vector<game_stl::String> Names108; OwnedReference Reference120;
    game_stl::Vector<game_stl::String> Names130; SFXEventReferenceClass FirstSFX, SecondSFX;
    std::uint8_t Flag168; std::uint8_t Flags169[2]; std::uint8_t Pad16b[5]; void* Field170;
};
LN_FIELD(SpecialAbilityLayout, Vtable, 0); LN_FIELD(SpecialAbilityLayout, RefVtable, 8);
LN_FIELD(SpecialAbilityLayout, Name, 0x18); LN_FIELD(SpecialAbilityLayout, Mode, 0x3c);
LN_FIELD(SpecialAbilityLayout, Flags, 0x40); LN_FIELD(SpecialAbilityLayout, Flag42, 0x42);
LN_FIELD(SpecialAbilityLayout, Field60, 0x60); LN_FIELD(SpecialAbilityLayout, References68, 0x68);
LN_FIELD(SpecialAbilityLayout, Field88, 0x88); LN_FIELD(SpecialAbilityLayout, References90, 0x90);
LN_FIELD(SpecialAbilityLayout, FieldsB0, 0xb0); LN_FIELD(SpecialAbilityLayout, ReferenceF8, 0xf8);
LN_FIELD(SpecialAbilityLayout, Names108, 0x108); LN_FIELD(SpecialAbilityLayout, Reference120, 0x120);
LN_FIELD(SpecialAbilityLayout, Names130, 0x130); LN_FIELD(SpecialAbilityLayout, FirstSFX, 0x148);
LN_FIELD(SpecialAbilityLayout, SecondSFX, 0x158); LN_FIELD(SpecialAbilityLayout, Flag168, 0x168);
LN_FIELD(SpecialAbilityLayout, Flags169, 0x169); LN_FIELD(SpecialAbilityLayout, Field170, 0x170);
// GameObjectTypeClass flags read by RemoteBomb's target test.
struct TargetTypeLayout {
    std::uint8_t Pad00[0x41]; std::uint8_t Flag41; std::uint8_t Pad42[0x29]; std::uint8_t Flag6b;
};
LN_FIELD(TargetTypeLayout, Flag41, 0x41); LN_FIELD(TargetTypeLayout, Flag6b, 0x6b);
// GameObjectClass fields selected by the assigned target/evaluation methods.
struct TargetLayout {
    std::uint8_t Pad00[0x58]; std::uint32_t OwnerIndex; std::uint8_t Pad5c[0xa4];
    void* Shield; std::uint8_t Pad108[0x190]; TargetTypeLayout* Type; void* Behavior;
    std::uint8_t Pad2a8[0x92]; std::uint8_t SpawnFlag;
    std::uint8_t Pad33b[8]; std::uint8_t BombFlag;
    std::uint8_t Pad344[0x24]; std::uint8_t Flag368;
    std::uint8_t Pad369[6]; std::uint8_t Flag36f;
    std::uint8_t Pad370[0x1e]; std::uint8_t Flag38e;
    std::uint8_t Pad38f[0x11]; std::uint8_t Flags3a0;
};
LN_FIELD(TargetLayout, OwnerIndex, 0x58); LN_FIELD(TargetLayout, Shield, 0x100);
LN_FIELD(TargetLayout, Type, 0x298); LN_FIELD(TargetLayout, Behavior, 0x2a0);
LN_FIELD(TargetLayout, SpawnFlag, 0x33a); LN_FIELD(TargetLayout, BombFlag, 0x343);
LN_FIELD(TargetLayout, Flag368, 0x368); LN_FIELD(TargetLayout, Flag36f, 0x36f);
LN_FIELD(TargetLayout, Flag38e, 0x38e); LN_FIELD(TargetLayout, Flags3a0, 0x3a0);
struct ShieldLayout { std::uint8_t Pad[0x394]; std::int32_t FlareTicks; };
LN_FIELD(ShieldLayout, FlareTicks, 0x394);
struct FlareLayout { std::uint8_t Base[0x180]; float Duration; };
LN_FIELD(FlareLayout, Duration, 0x180);
// RTTI ServicedAISystemClass (0x1408b3f40), saved tick at +30.
struct ServicedLayout { std::uint8_t Base[0x30]; std::uint32_t Tick; };
LN_FIELD(ServicedLayout, Tick, 0x30);
// RTTI SignalDispatcherClass (0x140853430): hash map, pointer vector, map vector.
struct SignalLayout {
    void* Vtable; std::uint8_t Map[0x40]; game_stl::Vector<void*> Pointers;
    game_stl::Vector<std::uint8_t> Maps;
};
LN_FIELD(SignalLayout, Vtable, 0); LN_FIELD(SignalLayout, Map, 8);
LN_FIELD(SignalLayout, Pointers, 0x48); LN_FIELD(SignalLayout, Maps, 0x60);
// RTTI SpaceShipPerceptualEvaluatorClass (0x1408c09f0), 13 vectors ending at +1f0.
struct ShipLayout { std::uint8_t Base[0xb8]; game_stl::Vector<void*> Vectors[13]; };
LN_FIELD(ShipLayout, Vectors, 0xb8); static_assert(sizeof(ShipLayout) == 0x1f0);
struct PlayerEvaluatorLayout { std::uint8_t Base[0x98]; void* Player; };
LN_FIELD(PlayerEvaluatorLayout, Player, 0x98);
struct OwnerLayout { std::uint8_t Pad[0x48]; std::int32_t Index; };
LN_FIELD(OwnerLayout, Index, 0x48);
// GenericMultiLinkedList entry/sentinel: previous at +0, next at +8, object member +18.
struct ObjectLink { ObjectLink* Previous; ObjectLink* Next; std::uint64_t State; void* Member; };
LN_FIELD(ObjectLink, Next, 8); LN_FIELD(ObjectLink, Member, 0x18);
struct ObjectList { void* Vtable; ObjectLink Head; std::uint64_t State; std::int32_t Count; };
LN_FIELD(ObjectList, Head, 8); LN_FIELD(ObjectList, Count, 0x30);
struct ObjectManager { std::uint8_t Pad[0x88]; ObjectList** Lists; };
LN_FIELD(ObjectManager, Lists, 0x88);
// RTTI SpaceAmbushBlockStatus (0x1408cef58), scalar chunks and intrusive list.
struct AmbushLayout {
    std::uint8_t Base[0x30]; std::uint8_t Listener[0x10]; std::uint32_t State;
    std::uint8_t Flag44, Flag45; std::uint8_t Pad46[2]; std::uint64_t Target;
    std::uint32_t Value50, Value54, Value58; std::uint8_t Pad5c[4]; ObjectList* Objects;
};
LN_FIELD(AmbushLayout, Listener, 0x30); LN_FIELD(AmbushLayout, State, 0x40);
LN_FIELD(AmbushLayout, Flag44, 0x44); LN_FIELD(AmbushLayout, Flag45, 0x45);
LN_FIELD(AmbushLayout, Target, 0x48); LN_FIELD(AmbushLayout, Value50, 0x50);
LN_FIELD(AmbushLayout, Value54, 0x54); LN_FIELD(AmbushLayout, Value58, 0x58);
LN_FIELD(AmbushLayout, Objects, 0x60);
// RTTI SpaceMovementBlockStatus (0x1408cee80), serialized fields at +40..+78.
struct MovementLayout {
    std::uint8_t Base[0x30]; std::uint8_t Listener[0x10];
    std::uint8_t Flag40, Flag41, Flag42; std::uint8_t Pad43[0xd];
    void* Target; std::uint64_t Value58; std::uint32_t Value60, Value64, Value68;
    std::uint8_t Pad6c[4]; void* FirstList; void* SecondList;
};
LN_FIELD(MovementLayout, Listener, 0x30); LN_FIELD(MovementLayout, Flag40, 0x40);
LN_FIELD(MovementLayout, Flag41, 0x41); LN_FIELD(MovementLayout, Flag42, 0x42);
LN_FIELD(MovementLayout, Target, 0x50); LN_FIELD(MovementLayout, Value58, 0x58);
LN_FIELD(MovementLayout, Value60, 0x60); LN_FIELD(MovementLayout, Value64, 0x64);
LN_FIELD(MovementLayout, Value68, 0x68); LN_FIELD(MovementLayout, FirstList, 0x70);
LN_FIELD(MovementLayout, SecondList, 0x78);
struct SquadronType { std::uint8_t Pad[0x11c]; std::uint32_t Id; };
LN_FIELD(SquadronType, Id, 0x11c);
struct SquadronRecord { SquadronType* Type; std::uint32_t Count, Value0c, Value10, Padding; };
LN_FIELD(SquadronRecord, Type, 0); LN_FIELD(SquadronRecord, Count, 8);
LN_FIELD(SquadronRecord, Value0c, 0xc); LN_FIELD(SquadronRecord, Value10, 0x10);
static_assert(sizeof(SquadronRecord) == 0x18);
// RTTI SpawnSquadronDataPackClass (0x140899950), three vectors and four scalar chunks.
struct SquadronLayout {
    void* Vtable; game_stl::Vector<SquadronRecord> Squadrons; game_stl::Vector<void*> Objects;
    game_stl::Vector<std::uint32_t> Values; std::uint32_t Value50; std::uint8_t Pad54[4];
    std::uint64_t Value58; std::uint32_t Value60, Value64;
};
LN_FIELD(SquadronLayout, Squadrons, 8); LN_FIELD(SquadronLayout, Objects, 0x20);
LN_FIELD(SquadronLayout, Values, 0x38); LN_FIELD(SquadronLayout, Value50, 0x50);
LN_FIELD(SquadronLayout, Value58, 0x58); LN_FIELD(SquadronLayout, Value60, 0x60);
LN_FIELD(SquadronLayout, Value64, 0x64);
// RTTI StoryEventClass (0x14086d270), string array and text vector in slot 9.
struct StoryLayout {
    std::uint8_t Base[0x3c]; std::uint32_t Value3c; std::uint8_t Pad40[0xc];
    std::uint8_t Flag4c, Flag4d, Pad4e, Flag4f; game_stl::String Parameters[14];
    std::uint8_t Pad210[0x20]; game_stl::String Name; std::uint8_t Pad250[0x70];
    game_stl::Vector<game_stl::WString> Texts; std::uint8_t Pad2d8[0x2c]; std::uint32_t Value304;
};
LN_FIELD(StoryLayout, Value3c, 0x3c); LN_FIELD(StoryLayout, Flag4c, 0x4c);
LN_FIELD(StoryLayout, Flag4d, 0x4d); LN_FIELD(StoryLayout, Flag4f, 0x4f);
LN_FIELD(StoryLayout, Parameters, 0x50); LN_FIELD(StoryLayout, Name, 0x230);
LN_FIELD(StoryLayout, Texts, 0x2c0); LN_FIELD(StoryLayout, Value304, 0x304);
struct ConstructLevelLayout { std::uint8_t Base[0x368]; game_stl::Vector<game_stl::String> Names; };
LN_FIELD(ConstructLevelLayout, Names, 0x368);
struct DestroyEventLayout {
    std::uint8_t Base[0x360]; game_stl::Vector<game_stl::String> First, Second;
};
LN_FIELD(DestroyEventLayout, First, 0x360); LN_FIELD(DestroyEventLayout, Second, 0x378);

// All chunk calls run even when an earlier call failed (bitwise success accumulation).
void Write_Field(ChunkWriterClass* writer, std::uint8_t id, const void* data, std::int32_t bytes, std::uint8_t& ok) {
    ok &= static_cast<std::uint8_t>(writer->Begin_Micro_Chunk(id));
    ok &= static_cast<std::uint8_t>(writer->Write(data, bytes, nullptr));
    ok &= static_cast<std::uint8_t>(writer->End_Micro_Chunk());
}
std::uint64_t Saved_Address(const void* p) { return reinterpret_cast<std::uint64_t>(p); }
std::int32_t Player_Count() {
    const auto bytes = *::players::Primary_Field<std::intptr_t, 0x8>() - *::players::Primary_Field<std::intptr_t>();
    return static_cast<std::int32_t>(bytes >> 3);
}
void* Link_Object(ObjectLink* link) {
    if (!link->Member) return nullptr;
    // Member adjustment, not a field access: embedded MultiLinkedListMember at object +18.
    return static_cast<std::uint8_t*>(link->Member) - 0x18;
}
void Clear_String_Vector(game_stl::Vector<game_stl::String>* vector) {
    if (vector->Last != vector->First) {
        std::uint32_t i = 0;
        do {
            auto& text = vector->First[i];
            text.Size = 0;
            (text.Capacity >= 16 ? text.Pointer : text.Buffer)[0] = 0;
            ++i;
        } while (static_cast<std::uint64_t>(i) < vector->size());
    }
    statics::Destroy_Range_Strings<0x20>(reinterpret_cast<std::uint8_t*>(vector->First), reinterpret_cast<std::uint8_t*>(vector->Last));
    vector->Last = vector->First;
}
} // namespace

namespace leaf {
void* RemoteBombAbilityClass_Deleting_Destroy(void* object, std::uint32_t flags) {
    auto* self = static_cast<RemoteBombLayout*>(object);
    engine::abilities::Install_Remote_Bomb_Table(self);
    game_stl::Tidy(&self->Name);
    Release_Owned_Pointer_Base(&self->Reference.Pointer);
    game::Destroy_Special_Ability(self);
    if (flags & 1) game_stl::Game_Delete(self, 0x1b8);
    return object;
}
REIMPL_REPLACE(0x140719bd0, leaf::RemoteBombAbilityClass_Deleting_Destroy);

bool RemoteBombAbilityClass_Can_Target(void*, void* source, void* object) {
    auto* target = static_cast<TargetLayout*>(object);
    if (!source || !target) return false;
    if (target->BombFlag != 0xff) return true;
    if (target->Flag368 != 0xff || !target->Type->Flag41 || !target->Type->Flag6b || object == source) return false;
    if (target->Flags3a0 & 0xc2) return false;
    return target->Behavior != nullptr;
}
REIMPL_REPLACE(0x140719e50, leaf::RemoteBombAbilityClass_Can_Target);

void* RepairAbilityClass_Deleting_Destroy(void* object, std::uint32_t flags) {
    auto* self = static_cast<RepairLayout*>(object);
    self->Target = 0;
    engine::abilities::Install_Repair_Table(self);
    self->Names[0].Size = 0;
    (self->Names[0].Capacity >= 16 ? self->Names[0].Pointer : self->Names[0].Buffer)[0] = 0;
    Release_Owned_Pointer_Base(&self->Reference.Pointer);
    game_stl::Tidy(&self->Names[2]); game_stl::Tidy(&self->Names[1]); game_stl::Tidy(&self->Names[0]);
    game::Destroy_Special_Ability(self);
    if (flags & 1) game_stl::Game_Delete(self, 0x1f8);
    return object;
}
REIMPL_REPLACE(0x14070c3f0, leaf::RepairAbilityClass_Deleting_Destroy);

bool SabotagePoliticalControlAbilityClass_Can_Target(void* self, void* source, void* target) {
    if (!Owner_Entity_Field_Check(self, source, target)) return false;
    return Is_Object_Owned_By(reinterpret_cast<std::uint64_t>(self), source, target);
}
REIMPL_REPLACE(0x14070e0b0, leaf::SabotagePoliticalControlAbilityClass_Can_Target);

void* SensorJammingAbilityClass_Deleting_Destroy(void* object, std::uint32_t flags) {
    auto* self = static_cast<SensorLayout*>(object);
    engine::abilities::Install_Sensor_Table(object);
    tiny::Do_Nothing(); // 0x1401f9440 ignores the color member passed in rcx.
    game_stl::Tidy(&self->Name);
    game::Destroy_Special_Ability(self);
    if (flags & 1) game_stl::Game_Delete(self, 0x1b8);
    return object;
}
REIMPL_REPLACE(0x140718f40, leaf::SensorJammingAbilityClass_Deleting_Destroy);

std::uint32_t ServicedAISystemClass_Load(void* object, void* input) {
    auto* self = static_cast<ServicedLayout*>(object);
    auto* reader = static_cast<ChunkReaderClass*>(input);
    const auto chunk_id = reader->Cur_Chunk_Id();
    if (chunk_id != 0) return chunk_id & 0xffffff00u; // XOR AL preserves the other EAX bits.
    std::uint8_t ok = 1;
    while (reader->Open_Micro_Chunk()) {
        const auto id = reader->Cur_Micro_Chunk_Id();
        if (id == 0) {
            reader->Read(&self->Tick, 4, nullptr); // Original deliberately ignores this result.
        } else if (id == 1) {
            std::uint64_t saved = 0;
            ok &= static_cast<std::uint8_t>(reader->Read(&saved, 8, nullptr));
            foundation::register_saved_identity(saved, Saved_Address(self));
        }
        reader->Close_Micro_Chunk();
    }
    return ok & 1u;
}
REIMPL_REPLACE(0x14064c350, leaf::ServicedAISystemClass_Load);

std::uint8_t ServicedAISystemClass_Save(void* object, void* output) {
    auto* self = static_cast<ServicedLayout*>(object);
    auto* writer = static_cast<ChunkWriterClass*>(output);
    std::uint8_t ok = writer->Begin_Chunk(0) & 1;
    Write_Field(writer, 0, &self->Tick, 4, ok);
    void* saved = object;
    Write_Field(writer, 1, &saved, 8, ok);
    foundation::note_saved_identity(Saved_Address(saved));
    ok &= static_cast<std::uint8_t>(writer->End_Chunk());
    return ok;
}
REIMPL_REPLACE(0x14064c420, leaf::ServicedAISystemClass_Save);

bool ShieldFlareAbilityClass_Activate(void* object, void* source, void* target) {
    if (!source) return false;
    auto* shield = static_cast<ShieldLayout*>(static_cast<TargetLayout*>(source)->Shield);
    if (!shield) return false;
    const float ratio = Clamped_Ratio_Of_Child_Value_Entry(source);
    if (0.0f >= ratio) return false; // COMISS/JAE lets unordered (NaN) continue.
    Set_Interface_46_Value(static_cast<GameObjectClass*>(source), 0x48);
    Apply_Effect_To_Two_Objects_CG(object, source, target);
    const float ticks = static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>()) * static_cast<FlareLayout*>(object)->Duration;
    const auto count = _mm_cvttss_si32(_mm_set_ss(ticks));
    shield->FlareTicks = count;
    if (count <= 0) shield->FlareTicks = 1;
    return true;
}
REIMPL_REPLACE(0x14071c8c0, leaf::ShieldFlareAbilityClass_Activate);

void* SignalDispatcherClass_Deleting_Destroy(void* object, std::uint32_t flags) {
    return engine::signals::Delete_Dispatcher(object,flags);
}
REIMPL_REPLACE(0x140222500, leaf::SignalDispatcherClass_Deleting_Destroy);

std::uint8_t SpaceAmbushBlockStatus_Save(void* object, void* context, void* output) {
    auto* self = static_cast<AmbushLayout*>(object);
    auto* writer = static_cast<ChunkWriterClass*>(output);
    std::uint8_t ok = writer->Begin_Chunk(0);
    ok &= Write_Chunk_With_Callback(object, context, writer);
    ok &= static_cast<std::uint8_t>(writer->End_Chunk());
    ok &= static_cast<std::uint8_t>(writer->Begin_Chunk(1));
    Write_Field(writer, 3, &self->State, 4, ok);
    Write_Field(writer, 4, &self->Flag44, 1, ok);
    Write_Field(writer, 5, &self->Flag45, 1, ok);
    Write_Field(writer, 6, &self->Target, 8, ok);
    Write_Field(writer, 7, &self->Value50, 4, ok);
    Write_Field(writer, 8, &self->Value54, 4, ok);
    Write_Field(writer, 9, &self->Value58, 4, ok);
    void* saved = self ? &self->Listener : nullptr;
    Write_Field(writer, 10, &saved, 8, ok);
    foundation::note_saved_identity(Saved_Address(saved));
    ok &= static_cast<std::uint8_t>(writer->End_Chunk());
    ok &= static_cast<std::uint8_t>(writer->Begin_Chunk(2));
    ObjectList* list = self->Objects;
    std::uint8_t list_ok = 1;
    if (list) {
        ObjectLink* node = list->Head.Next;
        std::int32_t count = list->Count;
        list_ok = writer->Begin_Micro_Chunk(6) & 1;
        list_ok &= static_cast<std::uint8_t>(writer->Write(&count, 4, nullptr));
        list_ok &= static_cast<std::uint8_t>(writer->End_Micro_Chunk());
        while (node != &list->Head) {
            void* value = Link_Object(node);
            tiny::Do_Nothing(); // 0x1401fed10(0, 0, value).
            Write_Field(writer, 5, &value, 8, list_ok);
            node = node->Next;
        }
    }
    const auto ended = static_cast<std::uint8_t>(writer->End_Chunk());
    return ended & list_ok & ok;
}
REIMPL_REPLACE(0x14073ae90, leaf::SpaceAmbushBlockStatus_Save);

std::uint8_t SpaceMovementBlockStatus_Save(void* object, void* context, void* output) {
    auto* self = static_cast<MovementLayout*>(object);
    auto* writer = static_cast<ChunkWriterClass*>(output);
    std::uint8_t ok = writer->Begin_Chunk(0) & 1;
    ok &= Write_Chunk_With_Callback(object, context, writer);
    ok &= static_cast<std::uint8_t>(writer->End_Chunk());
    ok &= static_cast<std::uint8_t>(writer->Begin_Chunk(1));
    Write_Field(writer, 2, &self->Flag40, 1, ok);
    Write_Field(writer, 5, &self->Flag41, 1, ok);
    void* saved = self ? &self->Listener : nullptr;
    Write_Field(writer, 4, &saved, 8, ok);
    foundation::note_saved_identity(Saved_Address(saved));
    if (self->Target) Write_Field(writer, 3, &self->Target, 8, ok);
    Write_Field(writer, 6, &self->Flag42, 1, ok);
    Write_Field(writer, 7, &self->Value60, 4, ok);
    Write_Field(writer, 8, &self->Value58, 8, ok);
    Write_Field(writer, 9, &self->Value64, 4, ok);
    Write_Field(writer, 12, &self->Value68, 4, ok);
    ok &= static_cast<std::uint8_t>(writer->End_Chunk());
    ok &= static_cast<std::uint8_t>(writer->Begin_Chunk(10));
    ok &= Save_Intrusive_Object_List_CR(writer, self->FirstList, nullptr, 0);
    ok &= static_cast<std::uint8_t>(writer->End_Chunk());
    ok &= static_cast<std::uint8_t>(writer->Begin_Chunk(11));
    ok &= Save_Intrusive_Object_List_CR(writer, self->SecondList, nullptr, 0);
    ok &= static_cast<std::uint8_t>(writer->End_Chunk());
    return ok;
}
REIMPL_REPLACE(0x140739cd0, leaf::SpaceMovementBlockStatus_Save);

bool SpacePlayerPerceptualEvaluatorClass_Evaluate(void* object, void*, double* value) {
    auto* self = static_cast<PlayerEvaluatorLayout*>(object);
    if (!self->Player || !*engine::modes::Tactical_Perception_Grid_Field<ObjectManager*>()) return false;
    *value = 0.0;
    for (std::int32_t i = 0; i < Player_Count(); ++i) {
        auto* owner = static_cast<OwnerLayout*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(), i));
        if (!owner || !Flag_Table_Is_Clear_For_Entry(owner, self->Player)) continue;
        ObjectList* list = (*engine::modes::Tactical_Perception_Grid_Field<ObjectManager*>())->Lists[owner->Index];
        for (ObjectLink* node = list->Head.Next; node != &list->Head; node = node->Next) {
            auto* target = static_cast<TargetLayout*>(Link_Object(node));
            if (!target || target->Flag38e == 0xff || target->Flag36f != 0xff) continue;
            std::int32_t level = 0;
            Station_Type_For_Remaining_Level_CL(target, &level);
            *value = static_cast<double>(level);
            return true;
        }
    }
    return true;
}
REIMPL_REPLACE(0x1406d3550, leaf::SpacePlayerPerceptualEvaluatorClass_Evaluate);

void* SpaceShipPerceptualEvaluatorClass_Deleting_Destroy(void* object, std::uint32_t flags) {
    return engine::ai::Delete_Space_Ship_Evaluator(object,flags);
}
REIMPL_REPLACE(0x1406d1f80, leaf::SpaceShipPerceptualEvaluatorClass_Deleting_Destroy);

void* SpawnAbilityClass_Deleting_Destroy(void* object, std::uint32_t flags) {
    auto* self = static_cast<SpawnLayout*>(object);
    engine::abilities::Install_Spawn_Table(self);
    Release_Owned_Pointer_Base(&self->Second.Pointer);
    game_stl::Tidy(&self->Name);
    Release_Owned_Pointer_Base(&self->First.Pointer);
    game::Destroy_Special_Ability(self);
    if (flags & 1) game_stl::Game_Delete(self, 0x1d0);
    return object;
}
REIMPL_REPLACE(0x14071da80, leaf::SpawnAbilityClass_Deleting_Destroy);

bool SpawnAbilityClass_Can_Target(void*, void* source, void* object) {
    auto* target = static_cast<TargetLayout*>(object);
    if (!source || !target) return false;
    if (!Relate_Related_Owner_Pair_Entry(target, static_cast<TargetLayout*>(source)->OwnerIndex, 0)) return false;
    return target->SpawnFlag == 0xff && !(target->Flags3a0 & 0x42) && target->Behavior != nullptr;
}
REIMPL_REPLACE(0x14071e1d0, leaf::SpawnAbilityClass_Can_Target);

std::uint8_t SpawnSquadronDataPackClass_Save(void* object, void* output) {
    auto* self = static_cast<SquadronLayout*>(object);
    auto* writer = static_cast<ChunkWriterClass*>(output);
    std::uint8_t ok = writer->Begin_Chunk(0) & 1;
    Write_Field(writer, 1, &self->Value64, 4, ok);
    Write_Field(writer, 8, &self->Value50, 4, ok);
    Write_Field(writer, 9, &self->Value58, 8, ok);
    Write_Field(writer, 10, &self->Value60, 4, ok);
    ok &= static_cast<std::uint8_t>(writer->End_Chunk());
    ok &= static_cast<std::uint8_t>(writer->Begin_Chunk(2));
    const auto objects = static_cast<std::uint32_t>(self->Objects.size());
    std::uint8_t part = writer->Begin_Chunk(11) & 1;
    for (std::uint64_t i = 0; i < objects; ++i) {
        if (self->Objects.First[i]) tiny::Do_Nothing(); // 0x1401fed10 ignores (0, 0, object).
        part &= static_cast<std::uint8_t>(writer->Begin_Micro_Chunk(3));
        part &= static_cast<std::uint8_t>(writer->Write(&self->Objects.First[i], 8, nullptr));
        part &= static_cast<std::uint8_t>(writer->End_Micro_Chunk());
    }
    part &= static_cast<std::uint8_t>(writer->End_Chunk());
    ok &= part;
    const auto values = static_cast<std::uint32_t>(self->Values.size());
    part = writer->Begin_Chunk(12) & 1;
    for (std::uint64_t i = 0; i < values; ++i) {
        part &= static_cast<std::uint8_t>(writer->Begin_Micro_Chunk(3));
        part &= static_cast<std::uint8_t>(writer->Write(&self->Values.First[i], 4, nullptr));
        part &= static_cast<std::uint8_t>(writer->End_Micro_Chunk());
    }
    part &= static_cast<std::uint8_t>(writer->End_Chunk());
    ok &= part;
    std::uint32_t i = 0;
    if (self->Squadrons.size() != 0) {
        do {
            ok &= static_cast<std::uint8_t>(writer->Begin_Chunk(3));
            SquadronType* type = self->Squadrons.First[i].Type;
            std::uint32_t id = type ? type->Id : 0;
            Write_Field(writer, 4, &id, 4, ok);
            ok &= static_cast<std::uint8_t>(writer->Begin_Micro_Chunk(5));
            ok &= static_cast<std::uint8_t>(writer->Write(&self->Squadrons.First[i].Count, 4, nullptr));
            ok &= static_cast<std::uint8_t>(writer->End_Micro_Chunk());
            ok &= static_cast<std::uint8_t>(writer->Begin_Micro_Chunk(6));
            ok &= static_cast<std::uint8_t>(writer->Write(&self->Squadrons.First[i].Value0c, 4, nullptr));
            ok &= static_cast<std::uint8_t>(writer->End_Micro_Chunk());
            ok &= static_cast<std::uint8_t>(writer->Begin_Micro_Chunk(7));
            ok &= static_cast<std::uint8_t>(writer->Write(&self->Squadrons.First[i].Value10, 4, nullptr));
            ok &= static_cast<std::uint8_t>(writer->End_Micro_Chunk());
            ok &= static_cast<std::uint8_t>(writer->End_Chunk());
            ++i;
        } while (static_cast<std::uint64_t>(i) < self->Squadrons.size());
    }
    ok &= static_cast<std::uint8_t>(writer->End_Chunk());
    return ok;
}
REIMPL_REPLACE(0x14055ca90, leaf::SpawnSquadronDataPackClass_Save);

void* SpecialAbilityActionClass_Deleting_Destroy(void* object, std::uint32_t flags) {
    auto* self = static_cast<ActionLayout*>(object);
    self->Target = nullptr;
    engine::modes::Install_Action_Table(self,engine::modes::Action_Kind::Special);
    self->Finished = 1;
    game_stl::Tidy(&self->Name);
    Destroy_Action_KM(self);
    if (flags & 1) game_stl::Game_Delete(self, 0xf8);
    return object;
}
REIMPL_REPLACE(0x14071f220, leaf::SpecialAbilityActionClass_Deleting_Destroy);

void* SpecialAbilityClass_Deleting_Destroy(void* object, std::uint32_t flags) {
    game::Destroy_Special_Ability(object);
    if (flags & 1) game_stl::Game_Delete(object, 0x178);
    return object;
}
REIMPL_REPLACE(0x14048ca90, leaf::SpecialAbilityClass_Deleting_Destroy);

void* StealthAbilityClass_Deleting_Destroy(void* object, std::uint32_t flags) {
    auto* self = static_cast<StealthLayout*>(object);
    engine::abilities::Install_Stealth_Table(self);
    leaf_f::Float4_From_Byte_Args(self->Color, 0, 0, 0, 0xff);
    self->State = 0;
    tiny::Do_Nothing(); // 0x1401f9440 ignores the color.
    game::Destroy_Special_Ability(self);
    if (flags & 1) game_stl::Game_Delete(self, 0x190);
    return object;
}
REIMPL_REPLACE(0x140592650, leaf::StealthAbilityClass_Deleting_Destroy);

std::uint8_t StoryEventClass_Save(void* object, void* output) {
    auto* self = static_cast<StoryLayout*>(object);
    auto* writer = static_cast<ChunkWriterClass*>(output);
    void* saved = object;
    void* texts = &self->Texts;
    std::uint8_t ok = writer->Begin_Micro_Chunk(0x1b) & 1;
    ok &= static_cast<std::uint8_t>(writer->Write(&saved, 8, nullptr));
    ok &= static_cast<std::uint8_t>(writer->End_Micro_Chunk());
    foundation::note_saved_identity(Saved_Address(saved));
    Write_Field(writer, 0x13, &self->Flag4c, 1, ok);
    Write_Field(writer, 0x14, &self->Flag4d, 1, ok);
    Write_Field(writer, 0x21, &texts, 8, ok);
    Write_Field(writer, 0x38, &self->Flag4f, 1, ok);
    for (std::int32_t i = 0; i < static_cast<std::int32_t>(self->Texts.size()); ++i) {
        ok &= static_cast<std::uint8_t>(writer->Begin_Micro_Chunk(0x20));
        ok &= static_cast<std::uint8_t>(writer->Write_WString(self->Texts.First[i].c_str(), nullptr));
        ok &= static_cast<std::uint8_t>(writer->End_Micro_Chunk());
    }
    foundation::note_saved_identity(Saved_Address(&self->Texts));
    for (auto& text : self->Parameters) {
        ok &= static_cast<std::uint8_t>(writer->Begin_Micro_Chunk(0x22));
        ok &= static_cast<std::uint8_t>(writer->Write_String(text.c_str(), nullptr));
        ok &= static_cast<std::uint8_t>(writer->End_Micro_Chunk());
    }
    ok &= static_cast<std::uint8_t>(writer->Begin_Micro_Chunk(0x24));
    ok &= static_cast<std::uint8_t>(writer->Write_String(self->Name.c_str(), nullptr));
    ok &= static_cast<std::uint8_t>(writer->End_Micro_Chunk());
    Write_Field(writer, 0x23, &self->Value3c, 4, ok);
    Write_Field(writer, 0x2d, &self->Value304, 4, ok);
    return ok;
}
REIMPL_REPLACE(0x140462fd0, leaf::StoryEventClass_Save);

void* StoryEventConstructLevelClass_Clear(void* object) {
    auto* self = static_cast<ConstructLevelLayout*>(object);
    Clear_String_Vector(&self->Names);
    return self->Names.First; // MOV RAX,[vector] survives the final store.
}
REIMPL_REPLACE(0x140467330, leaf::StoryEventConstructLevelClass_Clear);

void* StoryEventDestroyClass_Clear(void* object) {
    auto* self = static_cast<DestroyEventLayout*>(object);
    Clear_String_Vector(&self->First);
    Clear_String_Vector(&self->Second);
    return self->Second.First;
}
REIMPL_REPLACE(0x1404673b0, leaf::StoryEventDestroyClass_Clear);
} // namespace leaf
