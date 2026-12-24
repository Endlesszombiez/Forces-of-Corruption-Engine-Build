#include "game/ai/goal_system.hpp"
#include "game/players/ship_names.hpp"
#include "game/ability/super_laser_runtime.hpp"
#include "game/ai/plan_manager.hpp"
#include "game/ai/data_manager.hpp"
#include "game/story/name_registry.hpp"
#include "game/modes/manager.hpp"
// Ready virtual methods, group leaf_lo. Method names are descriptive; original names unknown.
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_lo/leaf_api_lo.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bb/leaf_api_bb.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_cs/leaf_api_cs.hpp"
#include "game/leaf/leaf_is/leaf_api_is.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_jz/leaf_api_jz.hpp"
#include "game/leaf/leaf_kf/leaf_api_kf.hpp"
#include "game/leaf/leaf_x/leaf_api_x.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/chunk/chunk_writer.hpp"
#include "game/behaviors/behavior.hpp"
#include "game/collision/collision_common.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/foundation/reference_fixups.hpp"
#include "game/gameobject/go_b/go_b.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/singletons.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <xmmintrin.h>

namespace {
// GameObjectTypeClass name and tactical build flags; evidence: assigned disassembly.
struct ObjectType {
    std::uint8_t Pad0[0x97];
    std::uint8_t HasBuildObject;
    std::uint8_t CanBuild;
    std::uint8_t Pad99[0x5f];
    game_stl::String Name;
};
static_assert(offsetof(ObjectType, HasBuildObject) == 0x97);
static_assert(offsetof(ObjectType, CanBuild) == 0x98);
static_assert(offsetof(ObjectType, Name) == 0xf8);

// Tactical build state, reached from GameObjectClass+0x150; evidence: assigned disassembly.
struct BuildState {
    std::uint8_t Pad0[0x8];
    void* FirstBuildObject;
    void* SecondBuildObject;
};
static_assert(offsetof(BuildState, FirstBuildObject) == 0x8);
static_assert(offsetof(BuildState, SecondBuildObject) == 0x10);

// GameObjectClass fields used by the assigned methods; evidence: assigned disassembly.
struct Object {
    std::uint8_t Pad0[0x58];
    std::int32_t OwnerIndex;
    std::uint8_t Pad5C[0x1c];
    float X;
    float Y;
    float Z;
    std::uint8_t Pad84[0x24];
    void* LocomotorData;
    std::uint8_t PadB0[0xa0];
    BuildState* Build;
    std::uint8_t Pad158[0x140];
    ObjectType* Type;
    void* TacticalData;
    std::uint8_t Pad2A8[0x8];
    Object* Link;
    std::uint8_t Pad2B8[0xe8];
    std::uint8_t Flags3A0;
    std::uint8_t Pad3A1[0x1];
    std::uint8_t Flags3A2;
};
static_assert(offsetof(Object, OwnerIndex) == 0x58);
static_assert(offsetof(Object, X) == 0x78);
static_assert(offsetof(Object, Y) == 0x7c);
static_assert(offsetof(Object, Z) == 0x80);
static_assert(offsetof(Object, LocomotorData) == 0xa8);
static_assert(offsetof(Object, Build) == 0x150);
static_assert(offsetof(Object, Type) == 0x298);
static_assert(offsetof(Object, TacticalData) == 0x2a0);
static_assert(offsetof(Object, Link) == 0x2b0);
static_assert(offsetof(Object, Flags3A0) == 0x3a0);
static_assert(offsetof(Object, Flags3A2) == 0x3a2);

// StoryEventEnterClass, vtable 0x14086d4a0; evidence: assigned disassembly.
struct EnterEvent {
    std::uint8_t Pad0[0x3c];
    std::uint32_t EventType;
    std::uint8_t Pad40[0x320];
    game_stl::Vector<game_stl::String> Names;
};
static_assert(offsetof(EnterEvent, EventType) == 0x3c);
static_assert(offsetof(EnterEvent, Names) == 0x360);

// StoryEventLoadTacticalClass, vtable 0x14086dc80; evidence: assigned disassembly.
struct LoadEvent {
    std::uint8_t Pad0[0x360];
    game_stl::Vector<game_stl::String> SourceNames;
    game_stl::Vector<game_stl::String> TargetNames;
    std::int32_t Mode;
};
static_assert(offsetof(LoadEvent, SourceNames) == 0x360);
static_assert(offsetof(LoadEvent, TargetNames) == 0x378);
static_assert(offsetof(LoadEvent, Mode) == 0x390);

// StoryEventRetreatClass, vtable 0x14086d350; evidence: assigned disassembly.
struct RetreatEvent {
    std::uint8_t Pad0[0x360];
    std::uint32_t RetreatType;
};
static_assert(offsetof(RetreatEvent, RetreatType) == 0x360);

// MSVC tree node in retreat-name registry at 0x140b30728; evidence: assigned disassembly.
struct RetreatNode {
    RetreatNode* Left;
    RetreatNode* Parent;
    RetreatNode* Right;
    std::uint8_t Pad18[0x1];
    std::uint8_t IsNil;
    std::uint8_t Pad1A[0x2];
    std::uint32_t Hash;
    std::uint32_t Value;
};
static_assert(offsetof(RetreatNode, Left) == 0x0);
static_assert(offsetof(RetreatNode, Parent) == 0x8);
static_assert(offsetof(RetreatNode, Right) == 0x10);
static_assert(offsetof(RetreatNode, IsNil) == 0x19);
static_assert(offsetof(RetreatNode, Hash) == 0x1c);
static_assert(offsetof(RetreatNode, Value) == 0x20);

// StoryPlotWrapper, vtable 0x1408ce1e0; evidence: assigned disassembly.
struct Plot {
    std::uint8_t Pad0[0x28];
    std::uint8_t Identity;
    std::uint8_t Pad29[0xf];
    std::uint64_t PlotReference;
};
static_assert(offsetof(Plot, Identity) == 0x28);
static_assert(offsetof(Plot, PlotReference) == 0x38);

// SuperLaserAbilityClass, vtables 0x1408cc2c8 / 0x1408cc3d0; evidence: assigned disassembly.
struct Laser {
    void* Vtable;
    void* SecondVtable;
    std::uint8_t Pad10[0x180];
    game_stl::String Name;
    std::uint8_t Pad1B0[0x8];
    std::uint8_t Color;
};
static_assert(offsetof(Laser, Vtable) == 0x0);
static_assert(offsetof(Laser, SecondVtable) == 0x8);
static_assert(offsetof(Laser, Name) == 0x190);
static_assert(offsetof(Laser, Color) == 0x1b8);

// SurfaceFXBehaviorClass, vtable 0x1408b3428; evidence: assigned disassembly.
struct Surface {
    std::uint8_t Pad0[0x40];
    game_stl::Vector<void*> Handles;
};
static_assert(offsetof(Surface, Handles) == 0x40);

// TacticalAIManagerClass, vtable 0x1408a8948; evidence: assigned disassembly.
struct AIManager {
    std::uint8_t Pad0[0x34];
    std::uint32_t Mode;
};
static_assert(offsetof(AIManager, Mode) == 0x34);

// BehaviorClass owner base of TacticalBuildObjects/TeamLocomotor; evidence: assigned disassembly.
struct Behavior {
    std::uint8_t Pad0[0x28];
    Object* Owner;
};
static_assert(offsetof(Behavior, Owner) == 0x28);

// GameObjectTypeClass field saved as a dword; evidence: assigned disassembly.
struct TypeId {
    std::uint8_t Pad0[0x11c];
    std::uint32_t Id;
};
static_assert(offsetof(TypeId, Id) == 0x11c);

// TacticalBuildObjectsDataPackClass, vtable 0x1408999c0; evidence: assigned disassembly.
struct BuildPack {
    std::uint8_t Pad0[0x8];
    std::uint64_t ObjectReference;
    std::uint64_t BuildReference;
    TypeId* Type;
    std::uint32_t State;
    std::uint32_t Remaining;
    std::uint32_t Count;
    std::uint8_t Flag;
};
static_assert(offsetof(BuildPack, ObjectReference) == 0x8);
static_assert(offsetof(BuildPack, BuildReference) == 0x10);
static_assert(offsetof(BuildPack, Type) == 0x18);
static_assert(offsetof(BuildPack, State) == 0x20);
static_assert(offsetof(BuildPack, Remaining) == 0x24);
static_assert(offsetof(BuildPack, Count) == 0x28);
static_assert(offsetof(BuildPack, Flag) == 0x2c);

// Intrusive membership node, next link +8 and value +0x18; evidence: assigned disassembly.
struct Membership {
    void* Previous;
    Membership* Next;
    std::uint8_t Pad10[0x8];
    void* Value;
};
static_assert(offsetof(Membership, Previous) == 0x0);
static_assert(offsetof(Membership, Next) == 0x8);
static_assert(offsetof(Membership, Value) == 0x18);

// Intrusive list with inline sentinel at +8; evidence: assigned disassembly.
struct MembershipList {
    std::uint8_t Pad0[0x8];
    Membership Sentinel;
    std::uint8_t Pad28[0x8];
    std::uint32_t Count;
};
static_assert(offsetof(MembershipList, Sentinel) == 0x8);
static_assert(offsetof(MembershipList, Count) == 0x30);

// TacticalBuildBlockStatus, vtable 0x1408c1d58; evidence: assigned disassembly.
struct BuildStatus {
    std::uint8_t Pad0[0x30];
    std::uint8_t Identity;
    std::uint8_t Pad31[0xf];
    MembershipList* Objects;
};
static_assert(offsetof(BuildStatus, Identity) == 0x30);
static_assert(offsetof(BuildStatus, Objects) == 0x40);

// TacticalBuildBlockStatus listener subobject, vtable 0x1408c1e08; evidence: assigned disassembly.
struct BuildListener {
    std::uint8_t Pad0[0x10];
    void* Objects;
};
static_assert(offsetof(BuildListener, Objects) == 0x10);

// Perception source grid dimensions and player index; evidence: assigned disassembly.
struct GridSource {
    std::uint8_t Pad0[0x24];
    std::int32_t Width;
    std::uint8_t Pad28[0x20];
    std::int32_t OwnerIndex;
};
static_assert(offsetof(GridSource, Width) == 0x24);
static_assert(offsetof(GridSource, OwnerIndex) == 0x48);

// Owner registry player: perception index +0x48; evidence: assigned disassembly.
struct Player {
    std::uint8_t Pad0[0x48];
    std::int32_t Index;
};
static_assert(offsetof(Player, Index) == 0x48);

// Game mode clock object at 0x140b15418; evidence: assigned disassembly.
struct Clock {
    std::uint8_t Pad0[0x10];
    std::uint32_t Frame;
};
static_assert(offsetof(Clock, Frame) == 0x10);

// TacticalPerceptionGridClass, vtable 0x1408b4470; evidence: assigned disassembly.
struct PerceptionGrid {
    std::uint8_t Pad0[0x10];
    MembershipList** Cells;
    std::uint8_t Pad18[0x10];
    game_stl::Vector<std::uint32_t>* SourceValues;
    std::uint8_t Pad30[0x10];
    game_stl::Vector<void*>* Memberships;
    std::uint8_t Pad48[0x10];
    game_stl::Vector<std::uint32_t>* CachedValues;
    std::uint8_t Pad60[0x10];
    game_stl::Vector<std::uint32_t>* Timestamps;
    std::uint8_t Pad78[0x38];
    std::int32_t Width;
};
static_assert(offsetof(PerceptionGrid, Cells) == 0x10);
static_assert(offsetof(PerceptionGrid, SourceValues) == 0x28);
static_assert(offsetof(PerceptionGrid, Memberships) == 0x40);
static_assert(offsetof(PerceptionGrid, CachedValues) == 0x58);
static_assert(offsetof(PerceptionGrid, Timestamps) == 0x70);
static_assert(offsetof(PerceptionGrid, Width) == 0xb0);

// TacticalUnitAITargetLocationClass, vtable 0x1408ce4a0; evidence: assigned disassembly.
struct TargetLocation {
    std::uint8_t Pad0[0x18];
    std::uint8_t Identity;
    std::uint8_t Pad19[0xf];
    std::uint64_t Target;
    std::uint32_t State;
};
static_assert(offsetof(TargetLocation, Identity) == 0x18);
static_assert(offsetof(TargetLocation, Target) == 0x28);
static_assert(offsetof(TargetLocation, State) == 0x30);

// TaskForceClass, vtable 0x1408a8d38; evidence: assigned disassembly.
struct TaskForce {
    std::uint8_t Pad0[0x78];
    game_stl::Vector<void*> Units;
};
static_assert(offsetof(TaskForce, Units) == 0x78);

// Task force entry: object pointer +0x60 (0x1405791e0); evidence: assigned disassembly.
struct Unit {
    std::uint8_t Pad0[0x60];
    Object* ObjectPointer;
};
static_assert(offsetof(Unit, ObjectPointer) == 0x60);

// TaskForceDefinitionClass::TeamDef, vtable 0x1408b4aa8; evidence: assigned disassembly.
struct TeamDef {
    void* Vtable;
    std::uint8_t Pad8[0x18];
    game_stl::Vector<void*> Entries;
};
static_assert(offsetof(TeamDef, Vtable) == 0x0);
static_assert(offsetof(TeamDef, Entries) == 0x20);

// Team locomotor position data; evidence: assigned disassembly.
struct LocomotorData {
    std::uint8_t Pad0[0x8];
    std::uint32_t X;
    std::uint32_t Y;
    std::uint32_t Z;
    std::uint8_t Pad14[0x34];
    std::uint32_t Type;
};
static_assert(offsetof(LocomotorData, X) == 0x8);
static_assert(offsetof(LocomotorData, Y) == 0xc);
static_assert(offsetof(LocomotorData, Z) == 0x10);
static_assert(offsetof(LocomotorData, Type) == 0x48);

// Text button style: blink period +0x3a4 and flags +0x3e3; evidence: assigned disassembly.
struct ButtonStyle {
    std::uint8_t Pad0[0x3a4];
    float BlinkPeriod;
    std::uint8_t Pad3A8[0x3b];
    std::uint8_t Flags;
};
static_assert(offsetof(ButtonStyle, BlinkPeriod) == 0x3a4);
static_assert(offsetof(ButtonStyle, Flags) == 0x3e3);

// TextButtonComponentClass, vtable 0x140864180; evidence: assigned disassembly.
struct TextButton {
    std::uint8_t Pad0[0x70];
    float Red;
    float Green;
    float Blue;
    std::uint8_t Pad7C[0x4];
    ButtonStyle* Style;
    std::uint8_t Pad88[0xf9];
    std::uint8_t RedByte;
    std::uint8_t GreenByte;
    std::uint8_t BlueByte;
    std::uint8_t Pad184[0xb8];
    float BlinkRemaining;
    std::uint8_t Pad240[0x30];
    std::uint8_t Flags;
    std::uint8_t Pad271[0x17];
    float SecondRed;
    float SecondGreen;
    float SecondBlue;
    std::uint8_t Pad294[0x75];
    std::uint8_t SecondRedByte;
    std::uint8_t SecondGreenByte;
    std::uint8_t SecondBlueByte;
};
static_assert(offsetof(TextButton, Red) == 0x70);
static_assert(offsetof(TextButton, Green) == 0x74);
static_assert(offsetof(TextButton, Blue) == 0x78);
static_assert(offsetof(TextButton, Style) == 0x80);
static_assert(offsetof(TextButton, RedByte) == 0x181);
static_assert(offsetof(TextButton, GreenByte) == 0x182);
static_assert(offsetof(TextButton, BlueByte) == 0x183);
static_assert(offsetof(TextButton, BlinkRemaining) == 0x23c);
static_assert(offsetof(TextButton, Flags) == 0x270);
static_assert(offsetof(TextButton, SecondRed) == 0x288);
static_assert(offsetof(TextButton, SecondGreen) == 0x28c);
static_assert(offsetof(TextButton, SecondBlue) == 0x290);
static_assert(offsetof(TextButton, SecondRedByte) == 0x309);
static_assert(offsetof(TextButton, SecondGreenByte) == 0x30a);
static_assert(offsetof(TextButton, SecondBlueByte) == 0x30b);

// TheAIDataManagerClass, vtable 0x1408736d0; evidence: assigned disassembly.
struct AIData {
    void* Vtable;
    std::uint8_t Map;
    std::uint8_t Pad9[0x4f];
    game_stl::Vector<std::uint32_t> Ids;
    game_stl::Vector<game_stl::String> Names;
};
static_assert(offsetof(AIData, Vtable) == 0x0);
static_assert(offsetof(AIData, Map) == 0x8);
static_assert(offsetof(AIData, Ids) == 0x58);
static_assert(offsetof(AIData, Names) == 0x70);

// TheShipNamesManagerClass::NameListStruct, vtable 0x140879950; evidence: assigned disassembly.
struct NameList {
    void* Vtable;
    std::uint8_t Pad8[0x8];
    game_stl::String Name;
    game_stl::Vector<game_stl::String> Names;
};
static_assert(offsetof(NameList, Vtable) == 0x0);
static_assert(offsetof(NameList, Name) == 0x10);
static_assert(offsetof(NameList, Names) == 0x30);

static_assert(sizeof(game_stl::String) == 0x20);
static_assert(sizeof(game_stl::Vector<void*>) == 0x18);

template<class T> std::uint64_t Count(const game_stl::Vector<T>& vector) {
    return static_cast<std::uint64_t>((reinterpret_cast<std::intptr_t>(vector.Last) -
                                      reinterpret_cast<std::intptr_t>(vector.First)) / sizeof(T));
}
bool Matches(game_stl::String* first, std::uint64_t count, const game_stl::String& name) {
    const auto capacity = name.Capacity;
    const auto size = name.Size;
    std::uint32_t i = 0;
    if (count == 0) return false;
    do {
        const char* text = capacity >= 16 ? name.Pointer : name.Buffer;
        if (first[i].Size == size && std::memcmp(first[i].c_str(), text, first[i].Size) == 0) return true;
        ++i;
    } while (static_cast<std::uint64_t>(i) < count);
    return false;
}
std::uint8_t Save_Field(ChunkWriterClass* writer, std::uint8_t id, const void* data, std::int32_t size) {
    std::uint8_t result = writer->Begin_Micro_Chunk(id);
    result &= static_cast<std::uint8_t>(writer->Write(data, size, nullptr));
    result &= static_cast<std::uint8_t>(writer->End_Micro_Chunk());
    return result;
}
std::int32_t Truncate(float value) { return _mm_cvtt_ss2si(_mm_set_ss(value)); }
} // namespace

namespace leaf {

bool StoryEventEnterClass_Matches(void* object, void*, void* target) {
    auto* self = static_cast<EnterEvent*>(object);
    if (self->EventType != 0x3e) return false;
    const auto count = Count(self->Names);
    if (!count) return false;
    return Matches(self->Names.First, count, static_cast<Object*>(target)->Type->Name);
}
REIMPL_REPLACE(0x140452650, leaf::StoryEventEnterClass_Matches);

bool StoryEventLoadTacticalClass_Matches(void* object, void* source, void* target) {
    auto* self = static_cast<LoadEvent*>(object);
    if (!target || !source) return false;
    auto* type = static_cast<Object*>(target)->Type;
    if (self->Mode != 0) return false;
    if (!Matches(self->TargetNames.First, Count(self->TargetNames), type->Name)) return false;
    return Matches(self->SourceNames.First, Count(self->SourceNames), static_cast<Object*>(source)->Type->Name);
}
REIMPL_REPLACE(0x140452880, leaf::StoryEventLoadTacticalClass_Matches);

void StoryEventRetreatClass_Set_Parameter(void* object, std::int32_t parameter, game_stl::String** values) {
    if (parameter != 0) return;
    auto* self = static_cast<RetreatEvent*>(object);
    const char* text = (*values)->c_str();
    if (text) {
        const std::uint32_t hash = crc32_bytes_Entry(text, static_cast<std::uint32_t>(std::strlen(text)), 0);
        auto* head = *engine::story::Name_Registry_As<RetreatNode*>();
        auto* candidate = head;
        auto* node = head->Parent;
        while (!node->IsNil) {
            if (node->Hash < hash) node = node->Right;
            else { candidate = node; node = node->Left; }
        }
        if (!candidate->IsNil && hash >= candidate->Hash && candidate != head) {
            self->RetreatType = candidate->Value;
            return;
        }
    }
    self->RetreatType = 0;
}
REIMPL_REPLACE(0x140466740, leaf::StoryEventRetreatClass_Set_Parameter);

std::uint32_t StoryPlotWrapper_Load(void* object, void*, void* input) {
    auto* self = static_cast<Plot*>(object);
    auto* reader = static_cast<ChunkReaderClass*>(input);
    std::uint8_t result = 1;
    while (reader->Open_Micro_Chunk()) {
        const auto id = reader->Cur_Micro_Chunk_Id();
        if (id == 0) {
            std::uint64_t saved = 0;
            result &= static_cast<std::uint8_t>(reader->Read(&saved, 8, nullptr));
            foundation::register_saved_identity(saved, self ? reinterpret_cast<std::uintptr_t>(&self->Identity) : 0);
        } else if (id == 1) {
            result &= static_cast<std::uint8_t>(reader->Read(&self->PlotReference, 8, nullptr));
            if (self->PlotReference) foundation::enqueue_reference_fixup(reinterpret_cast<std::uintptr_t>(&self->PlotReference), self->PlotReference, 0, 0);
        } else result = 0;
        reader->Close_Micro_Chunk();
    }
    return result;
}
REIMPL_REPLACE(0x1407245f0, leaf::StoryPlotWrapper_Load);

std::uint8_t StoryPlotWrapper_Save(void* object, void*, void* output) {
    auto* self = static_cast<Plot*>(object);
    auto* writer = static_cast<ChunkWriterClass*>(output);
    std::uint64_t identity = self ? reinterpret_cast<std::uintptr_t>(&self->Identity) : 0;
    std::uint8_t result = Save_Field(writer, 0, &identity, 8);
    foundation::note_saved_identity(identity);
    result &= Save_Field(writer, 1, &self->PlotReference, 8);
    return result;
}
REIMPL_REPLACE(0x140724700, leaf::StoryPlotWrapper_Save);

void* SuperLaserAbilityClass_Delete(void* object, std::uint32_t flags) {
    auto* self = static_cast<Laser*>(object);
    engine::abilities::Install_Super_Laser_Table(object);
    tiny::Do_Nothing(); // 0x1401f9440, color destructor at +0x1b8.
    game_stl::Tidy(&self->Name);
    game::Destroy_Special_Ability(self);
    if (flags & 1) game_stl::Game_Delete(self, 0x1e0);
    return self;
}
REIMPL_REPLACE(0x140714ee0, leaf::SuperLaserAbilityClass_Delete);

std::uint64_t SurfaceFXBehaviorClass_Release_Handles(void* object) {
    auto* self = static_cast<Surface*>(object);
    auto count = Count(self->Handles);
    if (count) {
        std::uint32_t i = 0;
        do {
            if (self->Handles.First[i]) Release_Handle_29(self->Handles.First[i]);
            ++i;
            count = Count(self->Handles);
        } while (static_cast<std::uint64_t>(i) < count);
    }
    return count;
}
REIMPL_REPLACE(0x140644fa0, leaf::SurfaceFXBehaviorClass_Release_Handles);

void* TacticalAIManagerClass_Create_Evaluator(void* object) {
    const auto mode = static_cast<AIManager*>(object)->Mode;
    if (mode > 2) return nullptr;
    void* allocation = game_stl::Game_New(0x2b8);
    if (!allocation) return nullptr;
    try { return engine::ai::Construct_Derived_Goal_System(allocation,object,mode); }
    catch (...) { game_stl::Game_Delete(allocation,0x2b8); throw; }
}
REIMPL_REPLACE(0x1405f5230, leaf::TacticalAIManagerClass_Create_Evaluator);

bool TacticalBribeAbilityClass_Can_Target(void*, void* source, void* target) {
    auto* owner = static_cast<Object*>(source);
    auto* victim = static_cast<Object*>(target);
    if (!owner || !victim || !victim->TacticalData) return false;
    if (!Relate_Related_Owner_Pair_Entry(victim, static_cast<std::uint32_t>(owner->OwnerIndex), 0)) return false;
    if (victim->Flags3A2 & 4) return false;
    Object* effective = victim;
    if (gameobject::Has_Link_Object_With_Byte_348(reinterpret_cast<GameObjectClass*>(victim)) && victim->Link) effective = victim->Link;
    const float cost = Object_Team_Cost_CS(owner, effective);
    // COMISS zero,cost / JAE rejects <=0 but lets unordered values through.
    if (0.0f >= cost) return false;
    if (!Test_Mask_And_Flags(effective, ~std::uint64_t{0})) return false;
    return (victim->Flags3A0 & 0xc2) == 0;
}
REIMPL_REPLACE(0x1405b0f70, leaf::TacticalBribeAbilityClass_Can_Target);

std::uint8_t TacticalBuildBlockStatus_Save(void* object, void* context, void* output) {
    auto* self = static_cast<BuildStatus*>(object);
    auto* writer = static_cast<ChunkWriterClass*>(output);
    std::uint8_t result = writer->Begin_Chunk(0);
    result &= Write_Chunk_With_Callback(object, context, output);
    result &= static_cast<std::uint8_t>(writer->End_Chunk());
    result &= static_cast<std::uint8_t>(writer->Begin_Chunk(1));
    std::uint64_t identity = self ? reinterpret_cast<std::uintptr_t>(&self->Identity) : 0;
    result &= Save_Field(writer, 2, &identity, 8);
    foundation::note_saved_identity(identity);
    result &= static_cast<std::uint8_t>(writer->End_Chunk());
    result &= static_cast<std::uint8_t>(writer->Begin_Chunk(3));
    auto* list = self->Objects;
    std::uint8_t objects_result = 1;
    if (list) {
        auto* node = list->Sentinel.Next;
        std::uint32_t count = list->Count;
        objects_result = Save_Field(writer, 6, &count, 4);
        while (node != &list->Sentinel) {
            const auto value = reinterpret_cast<std::uintptr_t>(node->Value);
            std::uint64_t saved = value ? value - 0x18 : 0;
            tiny::Do_Nothing(); // 0x1401fed10(0, 0, saved), ignores all arguments.
            objects_result &= Save_Field(writer, 5, &saved, 8);
            node = node->Next;
        }
    }
    const std::uint8_t ended = writer->End_Chunk();
    return ended & objects_result & result;
}
REIMPL_REPLACE(0x14073b4b0, leaf::TacticalBuildBlockStatus_Save);

void TacticalBuildBlockStatus_Object_Removed(void* object, void* removed) {
    auto* self = static_cast<BuildListener*>(object);
    if (!self->Objects) return;
    const auto address = reinterpret_cast<std::uintptr_t>(removed);
    const auto complete = address ? address - 0x38 : 0;
    Detach_Intrusive_Membership_BP(self->Objects, complete ? reinterpret_cast<void*>(complete + 0x18) : nullptr);
    void* listener = reinterpret_cast<std::uintptr_t>(object) == 0x30 ? nullptr : object;
    Find_Dword_Key_Or_Return_Self_JZ(statics::Signal_Generator(), removed, listener, 0x22);
}
REIMPL_REPLACE(0x14073b990, leaf::TacticalBuildBlockStatus_Object_Removed);

bool TacticalBuildObjectsBehaviorClass_Can_Build(void* object, void* owner) {
    auto* self = static_cast<Behavior*>(object);
    if (owner != Current_Pointer(::players::Primary_Field<void>()) || *engine::modes::Manager_Field<std::uint8_t,0xb0>()) return true;
    auto* target = self->Owner;
    auto* build = target->Build;
    if (!build) return false;
    if (build->SecondBuildObject || build->FirstBuildObject) return target->Type->HasBuildObject == 0;
    if (target->Type->CanBuild) return true;
    const auto index = Current_Pointer_Field_4C(::players::Primary_Field<void>());
    return Relate_Related_Owner_Pair_Entry(self->Owner, static_cast<std::uint32_t>(index), 0) == 0;
}
REIMPL_REPLACE(0x14042e610, leaf::TacticalBuildObjectsBehaviorClass_Can_Build);

std::uint8_t TacticalBuildObjectsDataPackClass_Save(void* object, void* output) {
    auto* self = static_cast<BuildPack*>(object);
    auto* writer = static_cast<ChunkWriterClass*>(output);
    std::uint8_t result = writer->Begin_Chunk(1);
    result &= Save_Field(writer, 0, &self->ObjectReference, 8);
    result &= Save_Field(writer, 1, &self->BuildReference, 8);
    const std::uint32_t type = self->Type ? self->Type->Id : 0;
    result &= Save_Field(writer, 2, &type, 4);
    result &= Save_Field(writer, 3, &self->State, 4);
    result &= Save_Field(writer, 4, &self->Flag, 1);
    result &= Save_Field(writer, 5, &self->Remaining, 4);
    result &= Save_Field(writer, 6, &self->Count, 4);
    result &= static_cast<std::uint8_t>(writer->End_Chunk());
    return result;
}
REIMPL_REPLACE(0x1405614b0, leaf::TacticalBuildObjectsDataPackClass_Save);




std::uint8_t TacticalUnitAITargetLocationClass_Save(void* object, void* output) {
    auto* self = static_cast<TargetLocation*>(object);
    auto* writer = static_cast<ChunkWriterClass*>(output);
    std::uint8_t result = writer->Begin_Chunk(0);
    std::uint64_t identity = reinterpret_cast<std::uintptr_t>(object);
    result &= Save_Field(writer, 1, &identity, 8);
    foundation::note_saved_identity(identity);
    identity = self ? reinterpret_cast<std::uintptr_t>(&self->Identity) : 0;
    result &= Save_Field(writer, 3, &identity, 8);
    foundation::note_saved_identity(identity);
    if (self->Target) result &= Save_Field(writer, 2, &self->Target, 8);
    result &= Save_Field(writer, 4, &self->State, 4);
    result &= static_cast<std::uint8_t>(writer->End_Chunk());
    return result;
}
REIMPL_REPLACE(0x1407250a0, leaf::TacticalUnitAITargetLocationClass_Save);

float* TaskForceClass_Average_Position(void* object, float* out) {
    auto* self = static_cast<TaskForce*>(object);
    out[0] = 0; out[1] = 0; out[2] = 0;
    std::uint32_t count = 0;
    if (Count(self->Units)) {
        std::uint32_t i = 0;
        do {
            auto* unit = static_cast<Unit*>(self->Units.First[i]);
            if (unit && tiny::Get_Qword_Field<0x60>(unit)) {
                auto* position = reinterpret_cast<Object*>(tiny::Get_Qword_Field<0x60>(self->Units.First[i]));
                ++count;
                const float x = position->X + out[0];
                const float y = position->Y + out[1];
                out[0] = x;
                const float z = position->Z + out[2];
                out[1] = y; out[2] = z;
            }
            ++i;
        } while (static_cast<std::uint64_t>(i) < Count(self->Units));
        if (static_cast<std::int32_t>(count) > 0) {
            const float scale = 1.0f / static_cast<float>(static_cast<std::int32_t>(count)); // 0x1407ffaf8
            out[0] = scale * out[0]; out[1] = scale * out[1]; out[2] = scale * out[2];
        }
    }
    return out;
}
REIMPL_REPLACE(0x1405fcc60, leaf::TaskForceClass_Average_Position);

void* TaskForceDefinitionClass_TeamDef_Delete(void* object, std::uint32_t flags) {
    auto* self = static_cast<TeamDef*>(object);
    if (self->Entries.First) game_stl::Free_Storage(&self->Entries);
    engine::ai::Install_Plan_Reference_Base(self);
    if (flags & 1) game_stl::Game_Delete(self, 0x40);
    return self;
}
REIMPL_REPLACE(0x14066faa0, leaf::TaskForceDefinitionClass_TeamDef_Delete);

void TeamLocomotorBehaviorClass_Attach(void* object, void* owner) {
    static_cast<BehaviorClass*>(object)->BehaviorClass::Attach_To_Object(static_cast<GameObjectClass*>(owner));
    auto* data = static_cast<LocomotorData*>(static_cast<Object*>(owner)->LocomotorData);
    if (data) {
        tiny::Set_Dword_Field<0x48>(data, 0x1c);
        auto* target = static_cast<Behavior*>(object)->Owner;
        if (target->Link) target = target->Link;
        std::memcpy(&data->X, &target->X, 4);
        std::memcpy(&data->Y, &target->Y, 4);
        std::memcpy(&data->Z, &target->Z, 4);
    }
}
REIMPL_REPLACE(0x14062f7a0, leaf::TeamLocomotorBehaviorClass_Attach);

std::uint64_t TextButtonComponentClass_Set_Blink(void* object, std::uint8_t enabled, std::uint8_t alternate, std::uint8_t restart) {
    auto* self = static_cast<TextButton*>(object);
    auto flags = self->Flags;
    if (!enabled) {
        self->BlinkRemaining = 0;
        self->Flags = static_cast<std::uint8_t>(flags & 0xfb);
        auto* style = self->Style;
        if (style && (style->Flags & 0x10)) {
            const float blue = self->Blue * 255.0f; // 0x1408054e8
            self->RedByte = static_cast<std::uint8_t>(Truncate(self->Red * 255.0f));
            self->GreenByte = static_cast<std::uint8_t>(Truncate(self->Green * 255.0f));
            self->BlueByte = static_cast<std::uint8_t>(Truncate(blue));
            self->SecondRedByte = static_cast<std::uint8_t>(Truncate(self->SecondRed * 255.0f));
            self->SecondGreenByte = static_cast<std::uint8_t>(Truncate(self->SecondGreen * 255.0f));
            const auto last = Truncate(self->SecondBlue * 255.0f);
            self->SecondBlueByte = static_cast<std::uint8_t>(last);
            return static_cast<std::uint32_t>(last);
        }
        return reinterpret_cast<std::uintptr_t>(style);
    }
    if ((flags & 4) && !restart) return flags;
    flags |= 4;
    self->Flags = flags;
    const float period = self->Style ? self->Style->BlinkPeriod : 0;
    flags = static_cast<std::uint8_t>((flags & 0xf7) | static_cast<std::uint8_t>(alternate << 3));
    self->BlinkRemaining = period;
    self->Flags = flags;
    return flags;
}
REIMPL_REPLACE(0x1403514c0, leaf::TextButtonComponentClass_Set_Blink);


void* TheAIDataManagerClass_Delete(void* self,std::uint32_t flags) {return engine::ai::Delete_Data_Manager(self,flags);}
REIMPL_REPLACE(0x140474830, leaf::TheAIDataManagerClass_Delete);

void* TheShipNamesManagerClass_NameListStruct_Delete(void* object, std::uint32_t flags) {
    return ::players::ship_names::Delete_Name_List(object,flags);
}
REIMPL_REPLACE(0x1404e5a40, leaf::TheShipNamesManagerClass_NameListStruct_Delete);

} // namespace leaf
