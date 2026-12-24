#include "game/lua/script/markup_status.hpp"
#include "game/lua/script/desire_status.hpp"
#include "game/ai/plan_behavior.hpp"
#include "game/ai/parameter_bindings.hpp"
#include "game/ability/black_market_runtime.hpp"
#include "game/gameobject/type_lifetime.hpp"
#include "game/lua/script/blocking_status.hpp"
#include "game/ability/neutralize_runtime.hpp"
#include "game/factions/record_runtime.hpp"
#include "game/modes/action_runtime.hpp"
#include "game/lua/script/target_wrapper.hpp"
#include "game/lua/script/player_wrapper.hpp"
#include "game/lua/script/type_wrapper.hpp"
#include "game/lua/script/production_command.hpp"
// Recovery group qf. Layout evidence is the corresponding original instruction stream.
#include "core/hook.hpp"
#include "game/story/event_runtime.hpp"
#include "game/leaf/leaf_qf/leaf_api_qf.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_js/leaf_api_js.hpp"
#include "game/leaf/leaf_pn/leaf_api_pn.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_kz/leaf_api_kz.hpp"
#include "game/leaf/leaf_kf/leaf_api_kf.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_nj/leaf_api_nj.hpp"
#include "game/leaf/leaf_nn/leaf_api_nn.hpp"
#include "game/leaf/leaf_ph/leaf_api_ph.hpp"
#include "game/leaf/leaf_ku/leaf_api_ku.hpp"
#include "game/leaf/leaf_ls/leaf_api_ls.hpp"
#include "game/leaf/leaf_km/leaf_api_km.hpp"
#include "game/ability/perceptual_evaluator.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/static_templates.hpp"
#include <intrin.h>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <string>

namespace {
// Original name unknown: pointer-vector owner, 14059f1e0.
struct OwnerFlags {
    void* Values;
};
static_assert(offsetof(OwnerFlags, Values) == 0x0);

// String hash node value, 1405a8fae.
struct SearchNode {
    std::uint8_t Pad[0x30];
    std::uint32_t Value;
};
static_assert(offsetof(SearchNode, Value) == 0x30);

// Two-pointer lookup result, stack +20..+30.
struct SearchResult {
    void* Next;
    SearchNode* Found;
};
static_assert(offsetof(SearchResult, Next) == 0x0);
static_assert(offsetof(SearchResult, Found) == 0x8);

// Original name unknown: hash map at +d0, 1405a8f50.
struct SearchOwner {
    std::uint8_t Pad[0xd0];
    std::uint64_t MapFlags;
    SearchNode* Head;
};
static_assert(offsetof(SearchOwner, MapFlags) == 0xd0);
static_assert(offsetof(SearchOwner, Head) == 0xd8);

// RTTI StoryEventSelectPlanetClass; vector and dword at 1405dc4ca..1405dc4df.
struct StorySelect {
    std::uint8_t Base[0x360];
    game_stl::Vector<game_stl::String> Planets;
    std::uint32_t Selected;
};
static_assert(offsetof(StorySelect, Planets) == 0x360);
static_assert(offsetof(StorySelect, Selected) == 0x378);

// RTTI LinearInterpolator: vtable, active flag and three zeroed qwords.
struct Interpolator {
    void* VTable;
    std::uint8_t Active;
    std::uint8_t Pad[7];
    std::uint64_t Start;
    std::uint64_t End;
    std::uint64_t Time;
};
static_assert(offsetof(Interpolator, VTable) == 0x0);
static_assert(offsetof(Interpolator, Active) == 0x8);
static_assert(offsetof(Interpolator, Start) == 0x10);
static_assert(offsetof(Interpolator, End) == 0x18);
static_assert(offsetof(Interpolator, Time) == 0x20);

// RTTI ActionClass: two cleared pairs, two LinearInterpolators; 1405e8e20.
struct Action {
    void* VTable;
    std::uint64_t NameFirst;
    std::uint64_t NameUnwritten;
    std::uint64_t NameSize;
    std::uint64_t NameCapacity;
    std::uint64_t PairA[2];
    std::uint64_t PairB[2];
    std::int32_t Index;
    std::uint32_t State;
    Interpolator First;
    Interpolator Second;
    game_stl::Vector<void*> Values;
    std::uint64_t TailA;
    std::uint64_t TailB;
};
static_assert(offsetof(Action, VTable) == 0x0);
static_assert(offsetof(Action, NameFirst) == 0x8);
static_assert(offsetof(Action, NameUnwritten) == 0x10);
static_assert(offsetof(Action, NameSize) == 0x18);
static_assert(offsetof(Action, NameCapacity) == 0x20);
static_assert(offsetof(Action, PairA) == 0x28);
static_assert(offsetof(Action, PairB) == 0x38);
static_assert(offsetof(Action, Index) == 0x48);
static_assert(offsetof(Action, State) == 0x4c);
static_assert(offsetof(Action, First) == 0x50);
static_assert(offsetof(Action, Second) == 0x78);
static_assert(offsetof(Action, Values) == 0xa0);
static_assert(offsetof(Action, TailA) == 0xb8);
static_assert(offsetof(Action, TailB) == 0xc0);

// RTTI PlanBehaviorClass, including SignalListener and RefCount bases, 1405f6870.
struct PlanBehavior {
    void* ListenerVTable;
    std::uint64_t Signals;
    void* RefVTable;
    std::uint32_t RefCount;
    std::uint8_t Pad1c[4];
    std::uint8_t Diagnostics[0x28];
    game_stl::Vector<void*> First;
    std::uint64_t Value60;
    game_stl::Vector<void*> Second;
    std::uint8_t Flag80;
    std::uint8_t Pad81[7];
    void* Value88;
    void* Value90;
    std::uint8_t Enabled;
    std::uint8_t Pad99[7];
    void* ValueA0;
    std::uint8_t FlagA8;
};
static_assert(offsetof(PlanBehavior, ListenerVTable) == 0x0);
static_assert(offsetof(PlanBehavior, Signals) == 0x8);
static_assert(offsetof(PlanBehavior, RefVTable) == 0x10);
static_assert(offsetof(PlanBehavior, RefCount) == 0x18);
static_assert(offsetof(PlanBehavior, Diagnostics) == 0x20);
static_assert(offsetof(PlanBehavior, First) == 0x48);
static_assert(offsetof(PlanBehavior, Value60) == 0x60);
static_assert(offsetof(PlanBehavior, Second) == 0x68);
static_assert(offsetof(PlanBehavior, Flag80) == 0x80);
static_assert(offsetof(PlanBehavior, Value88) == 0x88);
static_assert(offsetof(PlanBehavior, Value90) == 0x90);
static_assert(offsetof(PlanBehavior, Enabled) == 0x98);
static_assert(offsetof(PlanBehavior, ValueA0) == 0xa0);
static_assert(offsetof(PlanBehavior, FlagA8) == 0xa8);

// Original name unknown: MSVC hash table; three singleton initializers.
struct HashTable {
    std::uint16_t Flags;
    std::uint8_t Pad02[2];
    float MaxLoad;
    game_stl::ListNode* Head;
    std::uint64_t Size;
    game_stl::Vector<std::uint64_t> Buckets;
    std::uint64_t Mask;
    std::uint64_t BucketCount;
};
static_assert(offsetof(HashTable, Flags) == 0x0);
static_assert(offsetof(HashTable, MaxLoad) == 0x4);
static_assert(offsetof(HashTable, Head) == 0x8);
static_assert(offsetof(HashTable, Size) == 0x10);
static_assert(offsetof(HashTable, Buckets) == 0x18);
static_assert(offsetof(HashTable, Mask) == 0x30);
static_assert(offsetof(HashTable, BucketCount) == 0x38);

// Special ability base, derived constructor writes at +3c/+40; size 178.
struct AbilityBase {
    void* Primary;
    void* Secondary;
    std::uint8_t Pad10[0x2c];
    std::uint32_t Kind;
    std::uint16_t Flags;
    std::uint8_t Rest[0x136];
};
static_assert(offsetof(AbilityBase, Primary) == 0x0);
static_assert(offsetof(AbilityBase, Secondary) == 0x8);
static_assert(offsetof(AbilityBase, Kind) == 0x3c);
static_assert(offsetof(AbilityBase, Flags) == 0x40);

// RTTI NeutralizeHeroAbilityClass; qwords at unaligned +1f4/+1fc, 140615b70.
#pragma pack(push, 4)
struct NeutralizeHero {
    AbilityBase Base;
    Interpolator First;
    Interpolator Second;
    Interpolator Third;
    float ScaleA;
    float ScaleB;
    std::uint32_t Zero1f8;
    std::uint64_t Zero1fc;
    std::uint32_t Zero204;
    std::uint16_t Flags208;
};
#pragma pack(pop)
static_assert(offsetof(NeutralizeHero, Base) == 0x0);
static_assert(offsetof(NeutralizeHero, First) == 0x178);
static_assert(offsetof(NeutralizeHero, Second) == 0x1a0);
static_assert(offsetof(NeutralizeHero, Third) == 0x1c8);
static_assert(offsetof(NeutralizeHero, ScaleA) == 0x1f0);
static_assert(offsetof(NeutralizeHero, ScaleB) == 0x1f4);
static_assert(offsetof(NeutralizeHero, Zero1f8) == 0x1f8);
static_assert(offsetof(NeutralizeHero, Zero1fc) == 0x1fc);
static_assert(offsetof(NeutralizeHero, Zero204) == 0x204);
static_assert(offsetof(NeutralizeHero, Flags208) == 0x208);

// RTTI BlackMarketAbilityClass; two dynamic vectors, 14061a250.
struct BlackMarket {
    AbilityBase Base;
    DynamicVectorClass<float> First;
    DynamicVectorClass<float> Second;
    float Scale;
    std::uint32_t Zero;
};
static_assert(offsetof(BlackMarket, Base) == 0x0);
static_assert(offsetof(BlackMarket, First) == 0x178);
static_assert(offsetof(BlackMarket, Second) == 0x190);
static_assert(offsetof(BlackMarket, Scale) == 0x1a8);
static_assert(offsetof(BlackMarket, Zero) == 0x1ac);

// Position and Euler triples read by 140623450.
struct PositionObject {
    std::uint8_t Pad[0x78];
    float Position[3];
    float Euler[3];
};
static_assert(offsetof(PositionObject, Position) == 0x78);
static_assert(offsetof(PositionObject, Euler) == 0x84);

// Original name unknown: 18-byte movable record, 140652f90.
struct Triple {
    std::uint64_t First;
    std::uint64_t Second;
    std::uint64_t Third;
};
static_assert(offsetof(Triple, First) == 0x0);
static_assert(offsetof(Triple, Second) == 0x8);
static_assert(offsetof(Triple, Third) == 0x10);

// Grid category mask tested by 140656750.
struct Grid {
    std::uint8_t Pad[0xc8];
    std::uint64_t Categories;
};
static_assert(offsetof(Grid, Categories) == 0xc8);

// List node holding packed 16-bit x/y cell indices, 140656750.
struct CellNode {
    CellNode* Next;
    CellNode* Previous;
    std::uint32_t PackedCell;
};
static_assert(offsetof(CellNode, Next) == 0x0);
static_assert(offsetof(CellNode, Previous) == 0x8);
static_assert(offsetof(CellNode, PackedCell) == 0x10);

// List wrapper with sentinel at +8, 140656750.
struct CellList {
    std::uint64_t Unwritten;
    CellNode* Head;
};
static_assert(offsetof(CellList, Unwritten) == 0x0);
static_assert(offsetof(CellList, Head) == 0x8);

// RTTI PerceptionParameterBindingsClass, 140659c60/140659df0.
struct Bindings {
    void* VTable;
    HashTable Map;
    void* Context;
    std::uint32_t State;
};
static_assert(offsetof(Bindings, VTable) == 0x0);
static_assert(offsetof(Bindings, Map) == 0x8);
static_assert(offsetof(Bindings, Context) == 0x48);
static_assert(offsetof(Bindings, State) == 0x50);

// Tree sentinel parent at +8; 140659d80.
struct TreeNode {
    void* Left;
    void* Parent;
};
static_assert(offsetof(TreeNode, Left) == 0x0);
static_assert(offsetof(TreeNode, Parent) == 0x8);

// RTTI VisiblePerceptualEvaluatorClass<PlanetPerceptualEvaluatorClass>, 140659d80.
struct VisibleEvaluator {
    void* Primary;
    std::uint8_t Pad08[0x10];
    void* Secondary;
    std::uint8_t Pad20[0x80];
    TreeNode* Head;
};
static_assert(offsetof(VisibleEvaluator, Primary) == 0x0);
static_assert(offsetof(VisibleEvaluator, Secondary) == 0x18);
static_assert(offsetof(VisibleEvaluator, Head) == 0xa0);

// Planet queue owner read by 140695560.
struct Planet {
    std::uint8_t Pad[0xd0];
    void* Queues;
};
static_assert(offsetof(Planet, Queues) == 0xd0);

// AI planet build task, 140695560.
struct BuildTask {
    std::uint8_t Pad[0x28];
    Planet* Owner;
    std::uint8_t Pad30[0x24];
    std::int32_t QueueIndex;
};
static_assert(offsetof(BuildTask, Owner) == 0x28);
static_assert(offsetof(BuildTask, QueueIndex) == 0x54);

// BlockingStatus base type field at +20, 140696830 and sibling factories.
struct StatusBase {
    void* VTable;
    std::uint8_t BaseData[0x18];
    std::uint32_t Type;
    std::uint8_t Rest[0xc];
};
static_assert(offsetof(StatusBase, VTable) == 0x0);
static_assert(offsetof(StatusBase, Type) == 0x20);

// RTTI MarkupBlockStatus; 14069d0a0.
struct MarkupStatus {
    StatusBase Base;
    void* Secondary;
    std::uint64_t Value38;
    std::uint32_t Value40;
    std::uint8_t Pad44[4];
    game_stl::Vector<void*> Values;
};
static_assert(offsetof(MarkupStatus, Base) == 0x0);
static_assert(offsetof(MarkupStatus, Secondary) == 0x30);
static_assert(offsetof(MarkupStatus, Value38) == 0x38);
static_assert(offsetof(MarkupStatus, Value40) == 0x40);
static_assert(offsetof(MarkupStatus, Values) == 0x48);

// RTTI LightningEffectBlockStatus; 1406a5f50.
struct LightningStatus {
    StatusBase Base;
    void* Effect;
};
static_assert(offsetof(LightningStatus, Base) == 0x0);
static_assert(offsetof(LightningStatus, Effect) == 0x30);

// RTTI AbilityBlockStatus; 1406ae620.
struct AbilityStatus {
    StatusBase Base;
    void* Secondary;
    std::uint64_t Value38;
    std::uint32_t Value40;
};
static_assert(offsetof(AbilityStatus, Base) == 0x0);
static_assert(offsetof(AbilityStatus, Secondary) == 0x30);
static_assert(offsetof(AbilityStatus, Value38) == 0x38);
static_assert(offsetof(AbilityStatus, Value40) == 0x40);

// Identity-byte hash node mapped byte at +18, 1406bc790.
struct IdentityNode {
    std::uint8_t Pad[0x18];
    std::uint8_t Active;
};
static_assert(offsetof(IdentityNode, Active) == 0x18);

// Insertion result: frame +20..+30, 1406bc790.
struct InsertResult {
    IdentityNode* Node;
    std::uint64_t Inserted;
};
static_assert(offsetof(InsertResult, Node) == 0x0);
static_assert(offsetof(InsertResult, Inserted) == 0x8);

// Target identity map at +28 passed to 1406706a0.
struct Target {
    std::uint8_t Pad[0x28];
    std::uint8_t Bindings[0x40];
};
static_assert(offsetof(Target, Bindings) == 0x28);

// 18-byte list node, 1406bc790/1406bc840.
struct TargetNode {
    TargetNode* Next;
    TargetNode* Previous;
    Target* Value;
};
static_assert(offsetof(TargetNode, Next) == 0x0);
static_assert(offsetof(TargetNode, Previous) == 0x8);
static_assert(offsetof(TargetNode, Value) == 0x10);

// MSVC list of target pointers.
struct TargetList {
    TargetNode* Head;
    std::uint64_t Size;
};
static_assert(offsetof(TargetList, Head) == 0x0);
static_assert(offsetof(TargetList, Size) == 0x8);

// Original name unknown: target list owner cleared by 1406bc790.
struct TargetOwner {
    std::uint8_t Pad[0x28];
    void* Key;
    std::uint8_t Pad30[8];
    TargetList Targets;
    std::uint32_t Index;
    std::uint8_t Pad4c[4];
    void* Current;
};
static_assert(offsetof(TargetOwner, Key) == 0x28);
static_assert(offsetof(TargetOwner, Targets) == 0x38);
static_assert(offsetof(TargetOwner, Index) == 0x48);
static_assert(offsetof(TargetOwner, Current) == 0x50);

static_assert(sizeof(HashTable) == 0x40);
static_assert(sizeof(AbilityBase) == 0x178);
static_assert(sizeof(Triple) == 0x18);
static_assert(sizeof(StatusBase) == 0x30);
static_assert(sizeof(LightningStatus) == 0x38);
static_assert(sizeof(TargetNode) == 0x18);

void Construct_Interpolator(Interpolator* p) {
    engine::factions::Install_Interpolator_Table(p);
    p->Active = 0; p->Start = 0; p->End = 0; p->Time = 0;
}
void Ensure_Hash_Table(std::uintptr_t address) {
    auto** slot = reimpl::at<HashTable*>(address);
    if (*slot) return;
    auto* table = static_cast<HashTable*>(game_stl::Game_New(0x40));
    if (table) {
        table->MaxLoad = 0; table->Flags = 0; table->Head = nullptr; table->Size = 0;
        auto* head = static_cast<game_stl::ListNode*>(game_stl::Game_New(0x28));
        head->Next = head; head->Prev = head; table->Head = head;
        table->Buckets.First = nullptr; table->Buckets.Last = nullptr; table->Buckets.End = nullptr;
        table->Mask = 7; table->BucketCount = 8; table->MaxLoad = 1.0f;
        leaf::Assign_Qword_Storage_KO(&table->Buckets, 16, reinterpret_cast<std::uint64_t>(table->Head));
    }
    *slot = table;
}
// Preserve the original null-allocation path: it writes Type to absolute 0x20.
// A volatile access keeps the faulting write explicit rather than optimizing null UB.
void Store_Null_Status_Type(std::uint32_t type) {
    *reinterpret_cast<volatile std::uint32_t*>(std::uintptr_t{0x20}) = type;
}
} // namespace

namespace leaf {
std::uint32_t Append_Owner_Value_QF(void* self, std::uint64_t value) {
    auto* owner = static_cast<OwnerFlags*>(self);
    if (owner->Values) {
        Append_Small_Vector_PN(owner->Values, value);
    } else {
        void* memory = game_stl::Game_New(0x30);
        owner->Values = memory ? reimpl::original<void* (*)(void*, std::uint64_t)>(0x1406b0c70)(memory, value) : nullptr;
    }
    return Recompute_Owner_Flags_Plain_Entry(self);
}
REIMPL_REPLACE(0x14059f1e0, leaf::Append_Owner_Value_QF);

bool Find_Owner_Name_Value_QF(void* self, const void* key, std::uint32_t* value) {
    auto* owner = static_cast<SearchOwner*>(self);
    void* map = &owner->MapFlags;
    const auto hash = reimpl::original<std::int64_t (*)(std::uint64_t, const std::string*)>(0x14011f9c0)(reinterpret_cast<std::uint64_t>(map), static_cast<const std::string*>(key));
    SearchResult result;
    auto* found = static_cast<SearchResult*>(Find_String_Hash_Position_KO(map, &result, key, static_cast<std::uint64_t>(hash)))->Found;
    if (!found) found = owner->Head;
    if (found == owner->Head) return false;
    *value = found->Value;
    return true;
}
REIMPL_REPLACE(0x1405a8f50, leaf::Find_Owner_Name_Value_QF);

void* Gated_Pointer_Element_QF(void* self, std::uint32_t index) {
    // Original a44100: shared writable float pair (1,1). Exit callback7f5870 is RET0.
    alignas(16) static constinit float fallback_pair[2]={1.0f,1.0f};
    auto* vector = static_cast<game_stl::Vector<void*>*>(self);
    const auto count = static_cast<std::int64_t>(reinterpret_cast<std::uintptr_t>(vector->Last) - reinterpret_cast<std::uintptr_t>(vector->First)) >> 3;
    if (static_cast<std::uint64_t>(index) < static_cast<std::uint64_t>(count)) return vector->First + index;
    return fallback_pair;
}
REIMPL_REPLACE(0x1405c4af0, leaf::Gated_Pointer_Element_QF);

void* Construct_Story_Select_Planet_QF(void* self) {
    Construct_StoryEvent_KZ(self);
    engine::story::Install_Select_Planet_Table(self);
    auto* p = static_cast<StorySelect*>(self);
    p->Planets.First = nullptr; p->Planets.Last = nullptr; p->Planets.End = nullptr; p->Selected = 0;
    return self;
}
REIMPL_REPLACE(0x1405dc4b0, leaf::Construct_Story_Select_Planet_QF);

void* Construct_Action_QF(void* self) {
 return engine::modes::Construct_Action(self,engine::modes::Action_Kind::Base);
}
REIMPL_REPLACE(0x1405e8e20, leaf::Construct_Action_QF);

void* Construct_Plan_Behavior_QF(void* self) {
    auto* p = static_cast<PlanBehavior*>(self);
    p->Signals=0;p->RefCount=0;
    Construct_AIDiagnostics_Object21(&p->Diagnostics);
    engine::ai::Install_Plan_Behavior_Tables(p);
    p->First.First = nullptr; p->First.Last = nullptr; p->First.End = nullptr;
    p->Second.First = nullptr; p->Second.Last = nullptr; p->Second.End = nullptr;
    p->Value60 = 0; p->Flag80 = 0; p->Value88 = nullptr; p->Value90 = nullptr;
    p->Enabled = 1; p->ValueA0 = nullptr; p->FlagA8 = 0;
    return self;
}
REIMPL_REPLACE(0x1405f6870, leaf::Construct_Plan_Behavior_QF);

void Ensure_Hash_397c8_QF() { (void)engine::lua::Player_Wrapper_Cache(); }
REIMPL_REPLACE(0x140602360, leaf::Ensure_Hash_397c8_QF);
void Ensure_Hash_397d8_QF() { (void)engine::lua::Type_Wrapper_Cache(); }
REIMPL_REPLACE(0x140605b20, leaf::Ensure_Hash_397d8_QF);
void Ensure_Hash_39830_QF() { (void)engine::lua::Target_Wrapper_Cache(); }
REIMPL_REPLACE(0x14060e640, leaf::Ensure_Hash_39830_QF);

void* Construct_Neutralize_Hero_QF(void* self) {
    game::Construct_Special_Ability(self);
    auto* p = static_cast<NeutralizeHero*>(self);
    p->ScaleA = 1.0f; p->ScaleB = 1.0f; p->Zero1f8 = 0;
    engine::abilities::Install_Neutralize_Table(self);
    Construct_Interpolator(&p->First); Construct_Interpolator(&p->Second); Construct_Interpolator(&p->Third);
    p->Zero1fc = 0; p->Zero204 = 0; p->Flags208 = 0x101;
    p->Base.Flags = 0x101; p->Base.Kind = 6;
    return self;
}
REIMPL_REPLACE(0x140615b70, leaf::Construct_Neutralize_Hero_QF);

void* Construct_Black_Market_QF(void* self) {
    game::Construct_Special_Ability(self);
    auto* p = static_cast<BlackMarket*>(self);
    engine::abilities::Install_Black_Market_Table(self);
    bool first=false;
    try {
        gameobject::Construct_Type_Floats(&p->First,true,5);first=true;
        gameobject::Construct_Type_Floats(&p->Second,true,5);
    }catch(...) {
        if(first)gameobject::Destroy_Type_Vector(&p->First,gameobject::Type_Vector_Kind::Floats);
        game::Destroy_Special_Ability(self);throw;
    }
    p->Scale = 1.0f; p->Zero = 0; p->Base.Flags = 0x101; p->Base.Kind = 6;
    return self;
}
REIMPL_REPLACE(0x14061a250, leaf::Construct_Black_Market_QF);

bool Facing_Side_Angle_QF(void* self, void* object) {
    void* render = Get_Render_Value_NF(self);
    auto* p = static_cast<PositionObject*>(object);
    // Original stack +30..+40 and +20..+30: keep each full 16-byte slot.
    float direction[4], difference[4];
    Direction_To_Euler_BV(direction, p->Position, render);
    Subtract_Euler_Once_CE(direction, difference, p->Euler);
    // COMISS/JBE rejects unordered values at either comparison.
    return (difference[1] > 70.0f && 290.0f > difference[1]) ||
           (difference[2] > 70.0f && 290.0f > difference[2]);
}
REIMPL_REPLACE(0x140623450, leaf::Facing_Side_Angle_QF);

void* Move_Triples_QF(void* first, void* last, void* destination, void* /*owner*/) {
    auto* source = static_cast<Triple*>(first); auto* end = static_cast<Triple*>(last);
    auto* out = static_cast<Triple*>(destination);
    while (source != end) {
        const auto second = source->Second; const auto third = source->Third; const auto initial = source->First;
        source->Third = 0; source->Second = 0; source->First = 0;
        out->Second = second; out->Third = third; out->First = initial;
        ++source; ++out;
    }
    Destroy_Span18_Range_Entry(out, out);
    return out;
}
REIMPL_REPLACE(0x140652f90, leaf::Move_Triples_QF);

float Sum_List_Cell_Values_QF(void* self, void* cells, std::uint64_t categories, void* player, std::uint8_t clear) {
    if (!(static_cast<Grid*>(self)->Categories & categories)) return 0.0f;
    auto* list = static_cast<CellList*>(cells);
    float sum = 0.0f;
    for (auto* node = list->Head->Next; node != list->Head;) {
        const auto packed = node->PackedCell;
        const float value = Sum_Cell_Type_Values_NJ(self, packed & 0xffff, packed >> 16, categories, player, clear);
        node = node->Next;
        sum = sum + value;
    }
    return sum;
}
REIMPL_REPLACE(0x140656750, leaf::Sum_List_Cell_Values_QF);

void* Construct_Perception_Bindings_QF(void* self) {
    auto* p = static_cast<Bindings*>(self);
    engine::ai::Install_Parameter_Bindings_Table(p);
    p->Map.MaxLoad = 0;
    // Unlike the singleton, this constructor clears only the low flag byte.
    reinterpret_cast<std::uint8_t&>(p->Map.Flags) = 0;
    p->Map.Head = nullptr; p->Map.Size = 0;
    auto* head = static_cast<game_stl::ListNode*>(game_stl::Game_New(0x20));
    head->Next = head; head->Prev = head; p->Map.Head = head;
    p->Map.Buckets.First = nullptr; p->Map.Buckets.Last = nullptr; p->Map.Buckets.End = nullptr;
    p->Map.Mask = 7; p->Map.BucketCount = 8; p->Map.MaxLoad = 1.0f;
    Assign_Qword_Storage_KO(&p->Map.Buckets, 16, reinterpret_cast<std::uint64_t>(p->Map.Head));
    p->Context = nullptr; p->State = 0;
    return self;
}
REIMPL_REPLACE(0x140659c60, leaf::Construct_Perception_Bindings_QF);

void Destroy_Visible_Planet_Evaluator_QF(void* self) {
    auto* p = static_cast<VisibleEvaluator*>(self);
    reimpl::use_original_vtable(&p->Primary, 0x1408b4550);
    reimpl::use_original_vtable(&p->Secondary, 0x1408b45a0);
    // Registered static template Erase_Tree<1403ef220,28,80> has no header entry.
    reimpl::original<void (*)(void*, void*, statics::TreeNodeLayout*)>(0x14064c540)(&p->Head, &p->Head, static_cast<statics::TreeNodeLayout*>(p->Head->Parent));
    game_stl::Game_Delete(p->Head, 0x80);
    game::Destroy_Perceptual_Evaluator(self);
}
REIMPL_REPLACE(0x140659d80, leaf::Destroy_Visible_Planet_Evaluator_QF);

void* Assign_Perception_Bindings_QF(void* self, const void* source) {
    auto* p = static_cast<Bindings*>(self); auto* q = static_cast<const Bindings*>(source);
    if (&p->Map != &q->Map) {
        // The original copies the entire flag/padding/load-factor qword.
        std::memcpy(&p->Map.Flags, &q->Map.Flags, 8);
        Assign_Binding_List_PH(&p->Map.Head, q->Map.Head->Next, q->Map.Head);
        const auto buckets = Bucket_Count_For_Size_JL(&p->Map, p->Map.Size);
        Rehash_Integer_Table_KU(&p->Map, buckets);
    }
    p->Context = q->Context; p->State = q->State;
    return self;
}
REIMPL_REPLACE(0x140659df0, leaf::Assign_Perception_Bindings_QF);

// 140695560 was attempted, but its two tail paths cannot share an exact
// recovered return signature: see REPORT.txt (140695599).

void* Create_Production_Status_QF(std::uint32_t type) {return engine::lua::New_Production_Status(type);}
REIMPL_REPLACE(0x140696830, leaf::Create_Production_Status_QF);

void* Create_Give_Desire_Status_QF(std::uint32_t type) {return engine::lua::New_Desire_Status(type);}
REIMPL_REPLACE(0x140699a40, leaf::Create_Give_Desire_Status_QF);

void* Create_Markup_Status_QF(std::uint32_t type){return engine::lua::New_Markup_Status(type);}

REIMPL_REPLACE(0x14069d0a0, leaf::Create_Markup_Status_QF);

void* Create_Lightning_Status_QF(std::uint32_t type) {return engine::lua::New_Lightning_Status(type);}
REIMPL_REPLACE(0x1406a5f50, leaf::Create_Lightning_Status_QF);

// Callback address taken in 14001c450 at 14001c4fb.
void* Create_Ability_Status_QF(std::uint32_t type) {
    auto* p = static_cast<AbilityStatus*>(game_stl::Game_New(0x48));
    if (!p) { Store_Null_Status_Type(type); return nullptr; }
    Construct_Blocking_Status(p); reimpl::use_original_vtable(p, 0x14089a558);
    p->Value38 = 0; p->Value40 = 0;
    reimpl::use_original_vtable(&p->Secondary, 0x14089a608); p->Base.Type = type;
    return p;
}
REIMPL_REPLACE(0x1406ae620, leaf::Create_Ability_Status_QF);

void* Clear_Target_List_QF(void* self) {
    auto* p = static_cast<TargetOwner*>(self);
    auto* head = p->Targets.Head;
    for (auto* node = head->Next; node != head;) {
        void* key = p->Key;
        InsertResult result;
        auto* found = static_cast<InsertResult*>(Insert_Identity_Byte_NN(&node->Value->Bindings, &result, &key));
        found->Node->Active = 0;
        node = node->Next;
        head = p->Targets.Head;
    }
    head->Previous->Next = nullptr;
    auto* node = head->Next;
    while (node) {
        auto* next = node->Next;
        game_stl::Game_Delete(node, 0x18);
        node = next;
    }
    // Re-read the sentinel between the two stores, as in the original.
    p->Targets.Head->Next = p->Targets.Head;
    head = p->Targets.Head;
    head->Previous = head;
    p->Targets.Size = 0; p->Index = 0; p->Current = nullptr;
    return head;
}
REIMPL_REPLACE(0x1406bc790, leaf::Clear_Target_List_QF);

void* Append_Target_Node_QF(void* self, const void* value) {
    auto* list = static_cast<TargetList*>(self); auto* head = list->Head;
    if (list->Size == 0xaaaaaaaaaaaaaaaULL) {
        reimpl::call<void>(0x1407408dc, reimpl::at<const char>(0x1408182b0));
        __assume(0);
    }
    auto* node = static_cast<TargetNode*>(game_stl::Game_New(0x18));
    node->Value = *static_cast<Target* const*>(value);
    ++list->Size;
    auto* previous = head->Previous;
    node->Next = head; node->Previous = previous; head->Previous = node; previous->Next = node;
    return node;
}
REIMPL_REPLACE(0x1406bc840, leaf::Append_Target_Node_QF);
} // namespace leaf
