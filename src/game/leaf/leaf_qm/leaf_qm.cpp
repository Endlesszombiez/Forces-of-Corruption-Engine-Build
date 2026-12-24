#include "game/modes/movement_coordinator.hpp"
#include "game/collision/object_extents.hpp"
#include "game/foundation/angle_wrap.hpp"
#include "game/behaviors/locomotor_runtime.hpp"
#include "game/ability/ability_runtime.hpp"
#include "game/modes/action_runtime.hpp"
#include "game/modes/ability_factories.hpp"
#include "game/foundation/name_references.hpp"
#include "game/foundation/trigonometry.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/ai/region_target.hpp"
// leaf_qm: recovery from the original x64 instructions; original names unknown
// except for classes identified by RTTI. All storage uses the game allocator.
#include "core/hook.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_qm/leaf_api_qm.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_at/leaf_api_at.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_ge/leaf_api_ge.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/leaf/leaf_in/leaf_api_in.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_jg/leaf_api_jg.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_ky/leaf_api_ky.hpp"
#include "game/leaf/leaf_lb/leaf_api_lb.hpp"
#include "game/leaf/leaf_ms/leaf_api_ms.hpp"
#include "game/leaf/leaf_mu/leaf_api_mu.hpp"
#include "game/leaf/leaf_mv/leaf_api_mv.hpp"
#include "game/leaf/leaf_nb/leaf_api_nb.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_ng/leaf_api_ng.hpp"
#include "game/leaf/leaf_nn/leaf_api_nn.hpp"
#include "game/leaf/leaf_nu/leaf_api_nu.hpp"
#include "game/leaf/leaf_nz/leaf_api_nz.hpp"
#include "game/leaf/leaf_ok/leaf_api_ok.hpp"
#include "game/leaf/leaf_ou/leaf_api_ou.hpp"
#include "game/leaf/leaf_pg/leaf_api_pg.hpp"
#include "game/leaf/leaf_ph/leaf_api_ph.hpp"
#include "game/leaf/leaf_pt/leaf_api_pt.hpp"
#include "game/leaf/leaf_qc/leaf_api_qc.hpp"
#include "game/leaf/leaf_qe/leaf_api_qe.hpp"
#include "game/leaf/leaf_qf/leaf_api_qf.hpp"
#include "game/audio/sfx_event_reference.hpp"
#include "game/behaviors/behavior.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/chunk/chunk_writer.hpp"
#include "game/collision/collision_common.hpp"
#include "game/foundation/identity_map.hpp"
#include <bit>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <xmmintrin.h>

namespace {
struct Pair16 { void* Pointer; std::uint64_t Tag; };
static_assert(sizeof(Pair16) == 0x10);
static_assert(offsetof(Pair16, Pointer) == 0);
static_assert(offsetof(Pair16, Tag) == 8);
struct Point { float X, Y, Z; };
static_assert(sizeof(Point) == 12);
struct EulerStorage { float Angles[3]; std::uint32_t Padding; };
static_assert(sizeof(EulerStorage) == 16);
// Hash tables: next/previous list links, ordered inclusive bucket bounds.
template<class N> struct Bucket { N* First; N* Last; };
template<class N> struct HashMap {
    std::uint32_t State; float MaxLoad; N* Head; std::uint64_t Size;
    Bucket<N>* Buckets; Bucket<N>* BucketEnd; Bucket<N>* BucketCapacity;
    std::uint64_t Mask; std::uint64_t BucketCount;
};
static_assert(sizeof(HashMap<void>) == 0x40);
static_assert(offsetof(HashMap<void>, MaxLoad) == 4);
static_assert(offsetof(HashMap<void>, Head) == 8);
static_assert(offsetof(HashMap<void>, Size) == 0x10);
static_assert(offsetof(HashMap<void>, Buckets) == 0x18);
static_assert(offsetof(HashMap<void>, Mask) == 0x30);
static_assert(offsetof(HashMap<void>, BucketCount) == 0x38);
struct InsertResult { void* Node; std::uint8_t Inserted; std::uint8_t Padding[7]; };
static_assert(sizeof(InsertResult) == 16);
static_assert(offsetof(InsertResult, Node) == 0);
static_assert(offsetof(InsertResult, Inserted) == 8);
struct ListValueNode {
    ListValueNode* Next; ListValueNode* Prev; std::uint32_t Key;
    std::uint32_t Padding; game_stl::List Value;
};
static_assert(sizeof(ListValueNode) == 0x28);
static_assert(offsetof(ListValueNode, Next) == 0);
static_assert(offsetof(ListValueNode, Prev) == 8);
static_assert(offsetof(ListValueNode, Key) == 0x10);
static_assert(offsetof(ListValueNode, Value) == 0x18);
struct PackedValueNode {
    PackedValueNode* Next; PackedValueNode* Prev; std::int32_t Key;
    std::uint8_t Value[8]; std::uint8_t Padding[4];
};
static_assert(sizeof(PackedValueNode) == 0x20);
static_assert(offsetof(PackedValueNode, Next) == 0);
static_assert(offsetof(PackedValueNode, Prev) == 8);
static_assert(offsetof(PackedValueNode, Key) == 0x10);
static_assert(offsetof(PackedValueNode, Value) == 0x14);
std::uint64_t Hash(std::uint32_t key) {
    const auto seed = (key ^ 0xdeadbeefU) & 0x7fffffffU;
    const auto value = static_cast<std::int32_t>((seed % 0x1f31dU) * 0x41a7U - (seed / 0x1f31dU) * 0xb14U);
    return static_cast<std::uint64_t>(static_cast<std::int64_t>(value < 0 ? static_cast<std::int32_t>(static_cast<std::uint32_t>(value) + 0x7fffffffU) : value));
}
float UnsignedFloat(std::uint64_t value) {
    if (static_cast<std::int64_t>(value) >= 0) return static_cast<float>(static_cast<std::int64_t>(value));
    const float half = static_cast<float>(static_cast<std::int64_t>((value >> 1) | (value & 1)));
    return half + half;
}
template<class N> struct Position { N* Before; N* Found; };
template<class N, class K> Position<N> Locate(HashMap<N>* map, std::uint64_t hash, K key) {
    auto& bucket = map->Buckets[hash & map->Mask];
    N* node = bucket.Last;
    if (node == map->Head) return {map->Head, nullptr};
    while (key < static_cast<K>(node->Key)) {
        if (node == bucket.First) return {node, nullptr};
        node = node->Prev;
    }
    return {node->Next, static_cast<K>(node->Key) >= key ? node : nullptr};
}
template<class N> void Link(HashMap<N>* map, std::uint64_t hash, N* before, N* node) {
    N* previous = before->Prev;
    ++map->Size;
    node->Next = before; node->Prev = previous;
    previous->Next = node; before->Prev = node;
    auto& bucket = map->Buckets[hash & map->Mask];
    if (bucket.First == map->Head) { bucket.First = node; bucket.Last = node; }
    else if (bucket.First == before) bucket.First = node;
    else if (bucket.Last == previous) bucket.Last = node;
}
float Negate(float x) { return std::bit_cast<float>(std::bit_cast<std::uint32_t>(x) ^ 0x80000000U); }
float Wrap(float x) { return ::Wrap_Degrees_180(x); }
float Root(float x) { return foundation::Square_Root(x); }
float AbsoluteDouble(float x) { return static_cast<float>(foundation::Absolute(static_cast<double>(x))); }
} // namespace

namespace {
#define FIELD(T, F, O) static_assert(offsetof(T, F) == O)
FIELD(Point, X, 0); FIELD(Point, Y, 4); FIELD(Point, Z, 8);
FIELD(EulerStorage, Angles, 0);
// SpecialAbilityDataClass, RTTI 140899bd8. Destruction establishes member offsets.
struct AbilityData {
    void* VTable; void* RefVTable; std::uint8_t Pad10[0x28];
    Pair16 Registered38; std::uint8_t Pad48[0x10]; Pair16 Owned58;
    game_stl::String Name68; std::uint8_t Pad88[8]; Pair16 Owned90;
    std::uint8_t PadA0[0x48]; Pair16 RegisteredE8; std::uint8_t PadF8[0x18];
    game_stl::Vector<game_stl::String> Texts110; game_stl::String Text128;
    game_stl::String Text148; std::uint8_t Pad168[8];
    Pair16 Sfx170, Sfx180, Sfx190, Sfx1a0; std::uint8_t Pad1b0[0x10];
    game_stl::String Text1c0, Text1e0, Text200; std::uint8_t Pad220[8]; game_stl::String Text228;
};
FIELD(AbilityData,VTable,0); FIELD(AbilityData,RefVTable,8);
FIELD(AbilityData,Registered38,0x38); FIELD(AbilityData,Owned58,0x58);
FIELD(AbilityData,Name68,0x68); FIELD(AbilityData,Owned90,0x90);
FIELD(AbilityData,RegisteredE8,0xe8); FIELD(AbilityData,Texts110,0x110);
FIELD(AbilityData,Text128,0x128); FIELD(AbilityData,Text148,0x148);
FIELD(AbilityData,Sfx170,0x170); FIELD(AbilityData,Sfx180,0x180);
FIELD(AbilityData,Sfx190,0x190); FIELD(AbilityData,Sfx1a0,0x1a0);
FIELD(AbilityData,Text1c0,0x1c0); FIELD(AbilityData,Text1e0,0x1e0);
FIELD(AbilityData,Text200,0x200); FIELD(AbilityData,Text228,0x228);
struct TradeRouteData {
    game_stl::String Name; std::uint8_t Pad20[8]; Pair16 Owned28, Owned38;
    std::uint8_t Pad48[0x10]; game_stl::String Text58; void* Line;
};
FIELD(TradeRouteData,Name,0); FIELD(TradeRouteData,Owned28,0x28);
FIELD(TradeRouteData,Owned38,0x38); FIELD(TradeRouteData,Text58,0x58); FIELD(TradeRouteData,Line,0x78);
// FighterLocomotorBehaviorClass: three vtables and a pointer vector.
struct FighterLocomotor {
    void* VTable; void* VTable8; std::uint8_t Pad10[8]; void* VTable18;
    std::uint8_t Pad20[0x20]; game_stl::Vector<void*> Values; void* Line;
};
FIELD(FighterLocomotor,VTable,0); FIELD(FighterLocomotor,VTable8,8); FIELD(FighterLocomotor,VTable18,0x18);
FIELD(FighterLocomotor,Values,0x40); FIELD(FighterLocomotor,Line,0x58); static_assert(sizeof(FighterLocomotor)==0x60);
// Game object fields read by the movement comparisons.
struct MovingObject { std::uint8_t Pad0[0x78]; Point Position; Point Rotation; std::uint8_t Pad90[0x208]; void* Type; };
FIELD(MovingObject,Position,0x78); FIELD(MovingObject,Rotation,0x84); FIELD(MovingObject,Type,0x298);
struct PositionSource { std::uint8_t Pad0[0x24]; std::int32_t Count; };
FIELD(PositionSource,Count,0x24);
// ActionClass, RTTI 1408a8268; LinearInterpolator subobjects occupy 0x28 bytes.
struct Interpolator { std::uint8_t Bytes[0x28]; };
struct Action {
    void* VTable; game_stl::String Name; Pair16 Pair28, Pair38;
    std::uint32_t State, Index; Interpolator First, Second;
    std::uint64_t ValueA0, ValueA8; game_stl::Vector<void*> Values;
};
FIELD(Action,VTable,0); FIELD(Action,Name,8); FIELD(Action,Pair28,0x28); FIELD(Action,Pair38,0x38);
FIELD(Action,State,0x48); FIELD(Action,Index,0x4c); FIELD(Action,First,0x50); FIELD(Action,Second,0x78);
FIELD(Action,ValueA0,0xa0); FIELD(Action,ValueA8,0xa8); FIELD(Action,Values,0xb0); static_assert(sizeof(Action)==0xc8);
// MoveActionClass, RTTI 1408a8460. Qword stores at cc/ec are unaligned.
struct MoveAction {
    Action Base; std::uint32_t ZeroC8; float NegativeOne; std::int32_t InvalidD0, InvalidD4;
    float One; std::uint32_t ZeroDC; std::uint64_t ZeroE0; std::uint16_t FlagsE8;
    std::uint8_t PadEA[2]; std::uint32_t ZeroEC, ZeroF0;
};
FIELD(MoveAction,ZeroC8,0xc8); FIELD(MoveAction,NegativeOne,0xcc); FIELD(MoveAction,InvalidD0,0xd0); FIELD(MoveAction,InvalidD4,0xd4);
FIELD(MoveAction,One,0xd8); FIELD(MoveAction,ZeroDC,0xdc); FIELD(MoveAction,ZeroE0,0xe0); FIELD(MoveAction,FlagsE8,0xe8);
FIELD(MoveAction,ZeroEC,0xec); FIELD(MoveAction,ZeroF0,0xf0);
struct AttackAction {
    Action Base; Pair16 PairC8; std::int32_t Index; std::uint32_t Mask;
    float Scale; std::int32_t State; float ScaleE8; std::uint8_t PadEC[4];
    game_stl::String Bone; Pair16 Sound; std::uint8_t Flag; std::uint8_t Pad121[3];
    std::uint32_t Zero124; std::uint64_t Invalid128;
};
FIELD(AttackAction,PairC8,0xc8); FIELD(AttackAction,Index,0xd8); FIELD(AttackAction,Mask,0xdc);
FIELD(AttackAction,Scale,0xe0); FIELD(AttackAction,State,0xe4); FIELD(AttackAction,ScaleE8,0xe8);
FIELD(AttackAction,Bone,0xf0); FIELD(AttackAction,Sound,0x110); FIELD(AttackAction,Flag,0x120);
FIELD(AttackAction,Zero124,0x124); FIELD(AttackAction,Invalid128,0x128); static_assert(sizeof(AttackAction)==0x130);
struct SpecialAction {
    Action Base; game_stl::String Name; std::uint64_t ZeroE8; std::uint8_t Flag;
};
FIELD(SpecialAction,Name,0xc8); FIELD(SpecialAction,ZeroE8,0xe8); FIELD(SpecialAction,Flag,0xf0);
struct Record40 { std::uint64_t First, Second; Pair16 Text; std::uint64_t Last; };
FIELD(Record40,First,0); FIELD(Record40,Second,8); FIELD(Record40,Text,0x10); FIELD(Record40,Last,0x20); static_assert(sizeof(Record40)==0x28);
// BudgetedCategoryClass (constructor 140610a70) and its per-goal records.
struct BudgetItem;
struct BudgetCategory {
    std::uint8_t Pad0[0x28]; std::int32_t Key; std::uint8_t Pad2c[4]; std::uint64_t Object;
    std::uint8_t Pad38[8]; std::int32_t ObjectPriority; std::uint8_t Pad44[8]; float Budget;
    std::uint8_t Pad50[0xc]; float Value; std::int32_t ValuePriority; std::uint8_t Pad64[4];
    game_stl::Vector<BudgetItem*> Items;
};
FIELD(BudgetCategory,Key,0x28); FIELD(BudgetCategory,Object,0x30); FIELD(BudgetCategory,ObjectPriority,0x40);
FIELD(BudgetCategory,Budget,0x4c); FIELD(BudgetCategory,Value,0x5c); FIELD(BudgetCategory,ValuePriority,0x60);
FIELD(BudgetCategory,Items,0x68); static_assert(sizeof(BudgetCategory)==0x80);
struct GoalType { std::uint8_t Pad0[0x28]; std::int32_t Key; };
struct Goal { std::uint8_t Pad0[0x48]; GoalType** Type; };
FIELD(GoalType,Key,0x28); FIELD(Goal,Type,0x48);
struct BudgetItem { std::uint8_t Pad0[0x28]; float Total, Limit; std::uint8_t Pad30[8]; float Available, Debt; std::uint8_t Pad40[8]; Goal* Owner; };
FIELD(BudgetItem,Total,0x28); FIELD(BudgetItem,Limit,0x2c); FIELD(BudgetItem,Available,0x38); FIELD(BudgetItem,Debt,0x3c); FIELD(BudgetItem,Owner,0x48);
struct CategoryNode { CategoryNode* Next; CategoryNode* Prev; std::int32_t Key; std::uint32_t Pad14; BudgetCategory* Value; };
FIELD(CategoryNode,Next,0); FIELD(CategoryNode,Prev,8); FIELD(CategoryNode,Key,0x10); FIELD(CategoryNode,Value,0x18);
struct BudgetOwner { std::uint8_t Pad0[0x28]; HashMap<CategoryNode> Categories; std::uint8_t Pad68[0xc]; std::uint8_t Dirty; };
FIELD(BudgetOwner,Categories,0x28); FIELD(BudgetOwner,Dirty,0x74);
struct KeyPointerPair { std::int32_t Key; std::uint32_t Padding; BudgetCategory* Value; };
FIELD(KeyPointerPair,Key,0); FIELD(KeyPointerPair,Value,8); static_assert(sizeof(KeyPointerPair)==16);
struct Plan { std::uint8_t Pad0[0x88]; void* Budget; };
struct TaskForce { std::uint8_t Pad0[0xf0]; Plan* CurrentPlan; };
struct ScriptOwner { std::uint8_t Pad0[0xa0]; TaskForce* Force; };
FIELD(Plan,Budget,0x88); FIELD(TaskForce,CurrentPlan,0xf0); FIELD(ScriptOwner,Force,0xa0);
struct ObjectId { std::uint8_t Pad0[0xd8]; std::uint32_t Id; };
FIELD(ObjectId,Id,0xd8);
struct ObjectPriorityNode { ObjectPriorityNode* Next; ObjectPriorityNode* Prev; ObjectId* Key; std::int32_t Priority; };
struct QwordPriorityNode { QwordPriorityNode* Next; QwordPriorityNode* Prev; std::uint64_t Key; std::int32_t Priority; };
FIELD(ObjectPriorityNode,Next,0); FIELD(ObjectPriorityNode,Prev,8); FIELD(ObjectPriorityNode,Key,0x10); FIELD(ObjectPriorityNode,Priority,0x18);
FIELD(QwordPriorityNode,Next,0); FIELD(QwordPriorityNode,Prev,8); FIELD(QwordPriorityNode,Key,0x10); FIELD(QwordPriorityNode,Priority,0x18);
struct ObjectPriorityOwner { std::uint8_t Pad0[0x48]; HashMap<ObjectPriorityNode> Priorities; };
struct QwordPriorityOwner { std::uint8_t Pad0[0x220]; HashMap<QwordPriorityNode> Priorities; };
FIELD(ObjectPriorityOwner,Priorities,0x48); FIELD(QwordPriorityOwner,Priorities,0x220);
struct ObjectPriorityPair { ObjectId* Object; std::int32_t Priority; std::uint32_t Padding; };
struct QwordPriorityPair { std::uint64_t Key; std::int32_t Priority; std::uint32_t Padding; };
FIELD(ObjectPriorityPair,Object,0); FIELD(ObjectPriorityPair,Priority,8); FIELD(QwordPriorityPair,Key,0); FIELD(QwordPriorityPair,Priority,8);
struct GoalNode { GoalNode* Next; GoalNode* Prev; std::int32_t Key; std::uint32_t Padding; game_stl::Vector<Goal*>* Goals; };
FIELD(GoalNode,Next,0); FIELD(GoalNode,Prev,8); FIELD(GoalNode,Key,0x10); FIELD(GoalNode,Goals,0x18);
struct GoalOwner { std::uint8_t Pad0[0x40]; HashMap<GoalNode> Categories; };
FIELD(GoalOwner,Categories,0x40);
struct LocationSource { std::uint8_t Pad0[0x30]; Point Position; };
struct RegionLocation { void* VTable; std::uint32_t References; std::uint8_t PadC[4]; void* Owner; std::int32_t Index; Point Position; void* Source; void* Reachability; };
FIELD(LocationSource,Position,0x30); FIELD(RegionLocation,VTable,0); FIELD(RegionLocation,References,8); FIELD(RegionLocation,Owner,0x10);
FIELD(RegionLocation,Index,0x18); FIELD(RegionLocation,Position,0x1c); FIELD(RegionLocation,Source,0x28); FIELD(RegionLocation,Reachability,0x30); static_assert(sizeof(RegionLocation)==0x38);
struct ByteNode { std::uint8_t Padding[0x14]; std::uint8_t Value; };
struct QwordNode { std::uint8_t Padding[0x18]; std::uint64_t Value; };
FIELD(ByteNode,Value,0x14); FIELD(QwordNode,Value,0x18);
#undef FIELD
std::int32_t NegateInt(std::int32_t v) { return static_cast<std::int32_t>(0U-static_cast<std::uint32_t>(v)); }
void UpdatePriority(std::int32_t& stored, std::uint8_t positive, std::int32_t priority) {
    if ((stored < 0 && priority >= NegateInt(stored)) || (stored > 0 && priority >= stored)) stored = positive ? priority : NegateInt(priority);
    else if (priority == -1) stored = -1;
}
} // namespace

namespace leaf {
void* Insert_Dword_List_QM(void* self, void* result, const void* key) {
    auto* map=static_cast<HashMap<ListValueNode>*>(self); auto* out=static_cast<InsertResult*>(result);
    const auto hash=Hash(*static_cast<const std::uint32_t*>(key));
    auto pos=Locate(map,hash,*static_cast<const std::uint32_t*>(key));
    if(pos.Found) { out->Node=pos.Found; out->Inserted=0; return result; }
    if(map->Size==0x666666666666666ULL) { reimpl::call<void>(0x1407408dc,reimpl::at<const char>(0x140800768)); __assume(0); }
    auto* node=static_cast<ListValueNode*>(game_stl::Game_New(0x28)); node->Key=*static_cast<const std::uint32_t*>(key);
    node->Value.Head=nullptr; node->Value.Size=0;
    auto* head=static_cast<game_stl::ListNode*>(game_stl::Game_New(0x18)); head->Next=head; head->Prev=head; node->Value.Head=head;
    if(UnsignedFloat(map->Size+1)/UnsignedFloat(map->BucketCount)>map->MaxLoad) { Grow_Dword_Table_NB(map); pos=Locate(map,hash,node->Key); }
    Link(map,hash,pos.Before,node); out->Node=node; out->Inserted=1; return result;
}
REIMPL_REPLACE(0x14055d020,leaf::Insert_Dword_List_QM);
void Destroy_Special_Ability_Data_QM(void* self) {
    auto* s=static_cast<AbilityData*>(self);
    engine::abilities::Install_Unit_Table(self);
    for(auto* p=s->Texts110.First;p!=s->Texts110.Last;++p)game_stl::Tidy(p);
    s->Texts110.Last=s->Texts110.First;
    game_stl::Tidy(&s->Text228); game_stl::Tidy(&s->Text200); game_stl::Tidy(&s->Text1e0); game_stl::Tidy(&s->Text1c0);
    reinterpret_cast<SFXEventReferenceClass*>(&s->Sfx1a0)->~SFXEventReferenceClass();
    reinterpret_cast<SFXEventReferenceClass*>(&s->Sfx190)->~SFXEventReferenceClass();
    reinterpret_cast<SFXEventReferenceClass*>(&s->Sfx180)->~SFXEventReferenceClass();
    reinterpret_cast<SFXEventReferenceClass*>(&s->Sfx170)->~SFXEventReferenceClass();
    game_stl::Tidy(&s->Text148); game_stl::Tidy(&s->Text128); Tidy_Vector_Of_Strings_IY(&s->Texts110);
    Remove_From_Global_Vector_Then_Destroy(&s->RegisteredE8); Release_Owned_Pointer_Base(&s->Owned90.Pointer);
    game_stl::Tidy(&s->Name68); Release_Owned_Pointer_Base(&s->Owned58.Pointer); Remove_From_Global_Vector_Then_Destroy(&s->Registered38);
    engine::abilities::Install_Destroyed_Table(self);
}
REIMPL_REPLACE(0x1405655e0,leaf::Destroy_Special_Ability_Data_QM);
void* Insert_Signed_Packed_QM(void* self,void* result,const void* key) {
    auto* map=static_cast<HashMap<PackedValueNode>*>(self); auto* out=static_cast<InsertResult*>(result);
    const auto hash=Hash(*static_cast<const std::uint32_t*>(key)); auto pos=Locate(map,hash,*static_cast<const std::int32_t*>(key));
    if(pos.Found) { out->Node=pos.Found; out->Inserted=0; return result; }
    if(map->Size==0x7ffffffffffffffULL) { reimpl::call<void>(0x1407408dc,reimpl::at<const char>(0x140800768)); __assume(0); }
    auto* node=static_cast<PackedValueNode*>(game_stl::Game_New(0x20)); node->Key=*static_cast<const std::int32_t*>(key); std::memset(node->Value,0,8);
    if(UnsignedFloat(map->Size+1)/UnsignedFloat(map->BucketCount)>map->MaxLoad) { Grow_Integer_Table_NB(map); pos=Locate(map,hash,node->Key); }
    Link(map,hash,pos.Before,node); out->Node=node; out->Inserted=1; return result;
}
REIMPL_REPLACE(0x140584de0,leaf::Insert_Signed_Packed_QM);
void Destroy_Trade_Route_Data_QM(void* self) {
    auto* s=static_cast<TradeRouteData*>(self);
    if(void* line=s->Line) { Destroy_Trade_Route_Line_NU(line); game_stl::Game_Delete(line,0x3c8); }
    s->Line=nullptr; game_stl::Tidy(&s->Text58); Release_Owned_Pointer_Base(&s->Owned38.Pointer); Release_Owned_Pointer_Base(&s->Owned28.Pointer); game_stl::Tidy(&s->Name);
}
REIMPL_REPLACE(0x1405c36f0,leaf::Destroy_Trade_Route_Data_QM);
void* Delete_Fighter_Locomotor_QM(void* self,std::uint32_t flags) {
    auto* s=static_cast<FighterLocomotor*>(self);
    behaviors::Install_Locomotor_Dispatch(s,behaviors::LocomotorKind::Fighter);
    if(s->Line) { Delete_Line_Holder_PG(s->Line,1); s->Line=nullptr; }
    if(s->Values.First) game_stl::Free_Storage(&s->Values);
    behaviors::Install_Locomotor_Dispatch(s,behaviors::LocomotorKind::Common);
    static_cast<BehaviorClass*>(self)->BehaviorClass::~BehaviorClass();
    if(flags&1) game_stl::Game_Delete(self,0x60);
    return self;
}
REIMPL_REPLACE(0x1405c8a80,leaf::Delete_Fighter_Locomotor_QM);
} // namespace leaf

namespace leaf {
// Predicate supplied to the sort at 1405d3457 in FUN_1405d31e0.
bool Compare_Projected_Movement_QM(void* first,void* second) {
    auto* a=static_cast<MovingObject*>(leaf_h::Pointer_Span_At_Or_Null(static_cast<leaf_h::PointerSpanOwner*>(first),0));
    auto* b=static_cast<MovingObject*>(leaf_h::Pointer_Span_At_Or_Null(static_cast<leaf_h::PointerSpanOwner*>(second),0));
    const float ay=(a->Position.Y-engine::modes::Formation_Sort_State().Origin[1])* engine::modes::Formation_Sort_State().Direction[1];
    float aprojection=(a->Position.X-engine::modes::Formation_Sort_State().Origin[0])* engine::modes::Formation_Sort_State().Direction[0];
    float bprojection=(b->Position.Y-engine::modes::Formation_Sort_State().Origin[1])* engine::modes::Formation_Sort_State().Direction[1];
    void* atype=a->Type; void* btype=b->Type;
    aprojection=aprojection+ay;
    const float bx=(b->Position.X-engine::modes::Formation_Sort_State().Origin[0])* engine::modes::Formation_Sort_State().Direction[0];
    bprojection=bprojection+bx;
    const float arate=Scaled_Field_38C_By_Mode(atype), brate=Scaled_Field_38C_By_Mode(btype);
    const float aspeed=collision::Collision_Type_Speed(atype,a), bspeed=collision::Collision_Type_Speed(btype,b);
    // Immutable rdata: pi 1408007dc, 2 1408007d4, 360 1408007f4.
    const float afactor=(aspeed/(3.1415927410125732f*2.0f))*(360.0f/arate);
    const float bfactor=(bspeed/(3.1415927410125732f*2.0f))*(360.0f/brate);
    EulerStorage frame, adifference, bdifference;
    const EulerStorage zero{{0.0f,0.0f,0.0f},0};
    const EulerStorage direction{{engine::modes::Formation_Sort_State().Direction[1],Negate(engine::modes::Formation_Sort_State().Direction[0]),0.0f},0};
    Direction_To_Euler_BV(&frame,&zero,&direction);
    Subtract_Euler_Once_CE(frame.Angles,adifference.Angles,&a->Rotation.X);
    Subtract_Euler_Once_CE(frame.Angles,bdifference.Angles,&b->Rotation.X);
    float aa=Wrap(adifference.Angles[2]);
    if(-90.0f>aa) aa=-180.0f-aa; else if(aa>90.0f) aa=180.0f-aa;
    float ba=Wrap(bdifference.Angles[2]);
    if(-90.0f>ba) ba=-180.0f-ba; else if(ba>90.0f) ba=180.0f-ba;
    const float radians=((3.1415927410125732f*2.0f)/360.0f)*aa;
    const float acosine=(std::bit_cast<std::uint32_t>(radians)&0x7f800000U)>0x1d000000U ? foundation::Cosine(radians) : 1.0f;
    float aoffset=(1.0f-acosine)*afactor;
    if(aa>0.0f) aoffset=Negate(aoffset);
    const float bradians=((3.1415927410125732f*2.0f)/360.0f)*ba;
    const float bcosine=(std::bit_cast<std::uint32_t>(bradians)&0x7f800000U)>0x1d000000U ? foundation::Cosine(bradians) : 1.0f;
    float boffset=(1.0f-bcosine)*bfactor;
    if(ba>0.0f) boffset=Negate(boffset);
    aprojection=aprojection+aoffset; bprojection=bprojection+boffset;
    return aprojection>bprojection;
}
REIMPL_REPLACE(0x1405cf4a0,leaf::Compare_Projected_Movement_QM);
float Estimate_Travel_Time_QM(void* /*unused*/,void* object,void* destination) {
    if(!object || static_cast<PositionSource*>(destination)->Count==0) return 0.0f;
    auto* s=static_cast<MovingObject*>(object); void* type=s->Type;
    if(!type) return 0.0f;
    EulerStorage target;
    Clamp_Position_To_Mode_PT(destination,target.Angles,nullptr);
    EulerStorage origin{{s->Position.X,s->Position.Y,s->Position.Z},0};
    const float dz=target.Angles[2]-origin.Angles[2], dy=target.Angles[1]-origin.Angles[1], dx=target.Angles[0]-origin.Angles[0];
    const float distance=Root((dx*dx+dy*dy)+dz*dz);
    const float speed=collision::Collision_Type_Speed(type,object);
    const float travel=distance/speed;
    EulerStorage direction, rotation{{s->Rotation.X,s->Rotation.Y,s->Rotation.Z},0}, difference;
    Direction_To_Euler_BV(&direction,&origin,&target);
    Subtract_Euler_Once_CE(direction.Angles,difference.Angles,rotation.Angles);
    const float angle=Wrap(difference.Angles[2]);
    const float absolute=AbsoluteDouble(angle);
    const float half=absolute*0.5f; // 1408007c0
    const float rate=Scaled_Field_38C_By_Mode(type);
    return half/rate+travel;
}
REIMPL_REPLACE(0x1405d05c0,leaf::Estimate_Travel_Time_QM);
void* Copy_Action_QM(void* self,const void* source) {
 return engine::modes::Copy_Construct_Base_Action(self,source);
}
REIMPL_REPLACE(0x1405e8d00,leaf::Copy_Action_QM);
void* Construct_Move_Action_QM(void* self) {
 return engine::modes::Construct_Action(self,engine::modes::Action_Kind::Move);
}
REIMPL_REPLACE(0x1405e9b50,leaf::Construct_Move_Action_QM);
void Set_Category_Object_QM(void* self,std::int32_t key,std::uint64_t value,std::int32_t priority) {
    auto* s=static_cast<BudgetOwner*>(self); auto pos=Locate(&s->Categories,Hash(static_cast<std::uint32_t>(key)),key);
    if(pos.Found) {
        auto* category=pos.Found->Value;
        if(priority>=category->ObjectPriority) { category->Object=value; pos.Found->Value->ObjectPriority=priority; }
    } else {
        auto* block=game_stl::Game_New(0x80); auto* category=block ? static_cast<BudgetCategory*>(Construct_Budgeted_Category(block,value)) : nullptr;
        category->ObjectPriority=priority; category->Key=key;
        KeyPointerPair pair{key,0,category}; InsertResult out; Insert_Signed_Qword_NG(&s->Categories,&out,&pair);
    }
    s->Dirty=1;
}
REIMPL_REPLACE(0x140615420,leaf::Set_Category_Object_QM);
void Set_Category_Value_QM(void* self,std::int32_t key,float value,std::int32_t priority) {
    auto* s=static_cast<BudgetOwner*>(self); auto pos=Locate(&s->Categories,Hash(static_cast<std::uint32_t>(key)),key);
    if(pos.Found) {
        auto* category=pos.Found->Value;
        if(priority>=category->ValuePriority) { category->Value=value; pos.Found->Value->ValuePriority=priority; }
    } else {
        auto* block=game_stl::Game_New(0x80); auto* category=block ? static_cast<BudgetCategory*>(Construct_Budgeted_Category(block,0)) : nullptr;
        category->Key=key; category->Value=value; category->ValuePriority=priority;
        KeyPointerPair pair{key,0,category}; InsertResult out; Insert_Signed_Qword_NG(&s->Categories,&out,&pair);
    }
    s->Dirty=1;
}
REIMPL_REPLACE(0x140615550,leaf::Set_Category_Value_QM);
bool Transfer_Category_Budget_QM(void* self,float amount,void* source,void* target) {
    auto* s=static_cast<BudgetOwner*>(self); auto* from=static_cast<Goal*>(source); auto* to=static_cast<Goal*>(target);
    auto a=Locate(&s->Categories,Hash(static_cast<std::uint32_t>((*from->Type)->Key)),(*from->Type)->Key);
    if(!a.Found) return false;
    auto b=Locate(&s->Categories,Hash(static_cast<std::uint32_t>((*to->Type)->Key)),(*to->Type)->Key);
    if(!b.Found) return false;
    BudgetCategory* category=a.Found->Value; BudgetItem* sourceItem=nullptr;
    for(auto** i=category->Items.First;i!=category->Items.Last;++i) if((*i)->Owner==source) { sourceItem=*i; break; }
    if(!sourceItem) return false;
    BudgetItem* targetItem=nullptr; auto* other=b.Found->Value;
    for(auto** i=other->Items.First;i!=other->Items.Last;++i) if((*i)->Owner==target) { targetItem=*i; break; }
    if(!targetItem) return false;
    category->Budget=category->Budget-amount;
    // Reload after the first store: categories may alias.
    other=b.Found->Value; other->Budget=amount+other->Budget;
    if(amount>0.0f) {
        if(!(sourceItem->Limit>amount)) amount=sourceItem->Limit;
        float balance=sourceItem->Available-amount; sourceItem->Available=balance;
        if(0.0f>balance) { balance=balance+sourceItem->Debt; sourceItem->Available=0.0f; sourceItem->Debt=balance; }
        targetItem->Total=amount+targetItem->Total; targetItem->Available=amount+targetItem->Available;
    } else {
        float balance=amount+targetItem->Available; targetItem->Available=balance;
        if(0.0f>balance) { balance=balance+targetItem->Debt; targetItem->Available=0.0f; targetItem->Debt=balance; }
        float correction=0.0f;
        if(0.0f>targetItem->Debt) { const float debt=targetItem->Debt; correction=Negate(debt); targetItem->Debt=0.0f; targetItem->Total=debt+targetItem->Total; }
        sourceItem->Total=sourceItem->Total-amount;
        correction=correction+amount;
        sourceItem->Available=_mm_cvtss_f32(_mm_max_ss(_mm_set_ss(sourceItem->Available-correction),_mm_setzero_ps()));
    }
    return true;
}
REIMPL_REPLACE(0x140615880,leaf::Transfer_Category_Budget_QM);
bool Spend_Plan_Budget_QM(void* self,float amount) {
    auto* s=static_cast<ScriptOwner*>(self);
    const float available=Get_Mode_Gated_Float_MS(s->Force->CurrentPlan->Budget);
    const float balance=reimpl::original<float(*)(void*)>(0x140692ca0)(s->Force->CurrentPlan->Budget);
    if(_mm_cvttss_si32(_mm_set_ss(balance-amount))>=0) {
        const float current=reimpl::original<float(*)(void*)>(0x140692ca0)(s->Force->CurrentPlan->Budget);
        if(!(current>amount)) amount=current;
        void* player=reimpl::original<void*(*)(void*)>(0x1405f7020)(s->Force->CurrentPlan);
        Player_Add_Credits_NF(player,Negate(amount),0);
        reimpl::original<void(*)(void*,float)>(0x1406939c0)(s->Force->CurrentPlan->Budget,amount);
        return true;
    }
    if(amount>available) reimpl::original<void(*)(void*,float)>(0x140693170)(s->Force->CurrentPlan->Budget,amount-available);
    return false;
}
REIMPL_REPLACE(0x14064adb0,leaf::Spend_Plan_Budget_QM);
float Movement_Alignment_Speed_QM(void* self,void* source,void* target) {
    if(!source) return 0.0f;
    auto* a=static_cast<MovingObject*>(source); auto* b=static_cast<MovingObject*>(target);
    const float speed=collision::Collision_Type_Speed(a->Type,source);
    if(!target) return collision::Collision_Type_Speed(a->Type,source);
    float direction[2]; Degrees_To_Cos_Sin_LB_Entry(&a->Rotation,direction);
    float ax=direction[0], ay=direction[1]; float length=Root(ay*ay+ax*ax);
    if(static_cast<double>(length)>0.0) { const float scale=1.0f/length; ax=ax*scale; ay=ay*scale; }
    Degrees_To_Cos_Sin_LB_Entry(&b->Rotation,direction);
    float bx=direction[0], by=direction[1]; length=Root(by*by+bx*bx);
    if(static_cast<double>(length)>0.0) { const float scale=1.0f/length; bx=bx*scale; by=by*scale; }
    const float aligned=AbsoluteDouble(by*ay+bx*ax);
    // Immutable threshold at 1408b52d4: 0.9847999811172485f.
    if(!((0x1.f837b4p-1f)>aligned)) {
        const float first=collision::Collision_Object_Height(source);
        const float second=collision::Collision_Object_Height(target);
        const float widths=first+second;
        const float dy=b->Position.Y-a->Position.Y, dx=b->Position.X-a->Position.X;
        const float offset=AbsoluteDouble(Negate(ay)*dx+dy*ax);
        if(!(widths>offset)) return speed;
    }
    return Movement_Collision_Speed_PH(self,source,target);
}
REIMPL_REPLACE(0x14067f590,leaf::Movement_Alignment_Speed_QM);
void Register_Uppercase_Name_QM(const void* name,std::uint64_t value) {
 engine::modes::Register_Ability_Factory(*static_cast<const game_stl::String*>(name),value);
}
REIMPL_REPLACE(0x14068b1f0,leaf::Register_Uppercase_Name_QM);
void* Copy_Record40_Range_QM(void* /*unused*/,void* first,void* last,void* destination) {
    auto* in=static_cast<Record40*>(first);auto* end=static_cast<Record40*>(last);auto* begin=static_cast<Record40*>(destination);auto* out=begin;
    try{while(in!=end){out->First=in->First;out->Second=in->Second;Copy_Registered_String_QE(&out->Text,&in->Text);out->Last=in->Last;++in;++out;}}
    catch(...){while(out!=begin){--out;foundation::Destroy_Name_Reference(&out->Text);}throw;}
    return out;
}
REIMPL_REPLACE(0x14068e900,leaf::Copy_Record40_Range_QM);
void Copy_Record40_Range_In_Place_QM(void* /*unused*/,void* first,void* last,void* destination) {
    Copy_Record40_Range_QM(nullptr,first,last,destination);
}
REIMPL_REPLACE(0x14068e980,leaf::Copy_Record40_Range_In_Place_QM);
} // namespace leaf

namespace leaf {
void Set_Object_Priority_QM(void* self,void* object,std::uint8_t positive,std::int32_t priority) {
    auto* s=static_cast<ObjectPriorityOwner*>(self); auto* key=static_cast<ObjectId*>(object); auto& map=s->Priorities;
    const auto id=key->Id;
    auto& bucket=map.Buckets[(static_cast<std::uint64_t>(id)^0xdeadbeefULL)&map.Mask];
    auto* node=bucket.Last; bool found=node!=map.Head;
    if(found) {
        while(id<node->Key->Id) {
            if(node==bucket.First) { found=false; break; }
            node=node->Prev;
        }
        if(found) found=id<=node->Key->Id && node && node!=map.Head;
    }
    if(found) { UpdatePriority(node->Priority,positive,priority); return; }
    ObjectPriorityPair pair{key,positive ? priority : NegateInt(priority),0}; InsertResult out;
    Insert_Object_Id_Dword_NN(&map,&out,&pair);
}
REIMPL_REPLACE(0x1406bb570,leaf::Set_Object_Priority_QM);
void Set_Qword_Priority_QM(void* self,std::uint64_t key,std::uint8_t positive,std::int32_t priority) {
    auto* s=static_cast<QwordPriorityOwner*>(self);
    auto pos=Locate(&s->Priorities,Hash(static_cast<std::uint32_t>(key)),key);
    if(pos.Found) { UpdatePriority(pos.Found->Priority,positive,priority); return; }
    QwordPriorityPair pair{key,positive ? priority : NegateInt(priority),0}; InsertResult out;
    Insert_Qword_Dword_Map_KY(&s->Priorities,&out,&pair);
}
REIMPL_REPLACE(0x1406cadf0,leaf::Set_Qword_Priority_QM);
void* Construct_Attack_Action_QM(void* self) {
 return engine::modes::Construct_Action(self,engine::modes::Action_Kind::Attack);
}
REIMPL_REPLACE(0x14071e840,leaf::Construct_Attack_Action_QM);
void* Construct_Special_Ability_Action_QM(void* self) {
 return engine::modes::Construct_Action(self,engine::modes::Action_Kind::Special);
}
REIMPL_REPLACE(0x14071f1d0,leaf::Construct_Special_Ability_Action_QM);
void Remove_Goal_From_Category_QM(void* self,void* const* goal_ref) {
    auto* goal=static_cast<Goal*>(*goal_ref); if(!goal) return;
    auto* s=static_cast<GoalOwner*>(self); const auto key=(*goal->Type)->Key;
    auto pos=Locate(&s->Categories,Hash(static_cast<std::uint32_t>(key)),key);
    if(!pos.Found || !pos.Found->Goals) return;
    auto* values=pos.Found->Goals; auto* end=values->Last; auto* i=values->First;
    const auto bytes=reinterpret_cast<std::uintptr_t>(end)-reinterpret_cast<std::uintptr_t>(i);
    if((bytes&~std::uintptr_t{7})==0 || i==end) return;
    for(;i!=end;++i) {
        if(*i==goal) {
            // Caller frame's home space: 24 bytes, beginning at rsp+38.
            std::uint8_t out[24]; Erase_Reference_Vector_OU(values,out,i);
            Remove_Instantiated_Goal_OK(self,goal_ref); return;
        }
    }
}
REIMPL_REPLACE(0x1407227a0,leaf::Remove_Goal_From_Category_QM);
std::uint32_t Save_Categorized_Goals_QM(void* self,void* writer,std::uint8_t /*mode*/) {
    auto* out=static_cast<ChunkWriterClass*>(writer); auto* s=static_cast<GoalOwner*>(self);
    std::uint8_t ok=static_cast<std::uint8_t>(out->Begin_Chunk(0));
    void* identity=self;
    ok &= static_cast<std::uint8_t>(out->Begin_Micro_Chunk(1));
    ok &= static_cast<std::uint8_t>(out->Write(&identity,8,nullptr));
    ok &= static_cast<std::uint8_t>(out->End_Micro_Chunk());
    foundation::note_saved_identity(reinterpret_cast<std::uint64_t>(identity));
    ok &= static_cast<std::uint8_t>(out->End_Chunk());
    for(auto* node=s->Categories.Head->Next;node!=s->Categories.Head;node=node->Next) {
        auto* values=node->Goals;
        if(values) {
            for(auto* i=values->First;i!=values->Last;++i) {
                void* goal=*i;
                if(goal) {
                    ok &= static_cast<std::uint8_t>(out->Begin_Chunk(2));
                    // 140693200 does not read R8 (the original also supplies mode).
                    ok &= static_cast<std::uint8_t>(Save_Object_Record_QC(goal,out));
                    ok &= static_cast<std::uint8_t>(out->End_Chunk());
                }
            }
        }
    }
    return ok;
}
REIMPL_REPLACE(0x1407228c0,leaf::Save_Categorized_Goals_QM);
void* Create_Region_Target_Location_QM(void* self,void* source,std::int32_t index) {
    if(index==-1) return nullptr;
    auto* memory=game_stl::Game_New(0x38); auto* location=static_cast<RegionLocation*>(memory);
    if(location) {
        location->References=0; location->Owner=self;
        engine::ai::Install_Region_Target_Table(location); location->Index=-1; location->Reachability=nullptr;
    }
    // The original also dereferences null on a failed first allocation.
    location->Source=source; auto* from=static_cast<LocationSource*>(source);
    location->Position.X=from->Position.X; location->Position.Y=from->Position.Y; location->Position.Z=from->Position.Z; location->Index=index;
    auto* reach=game_stl::Game_New(0x308);
    void* object=reach ? ZoneReachabilityClass_Construct_MU(reach,location) : nullptr;
    location->Reachability=object; return location;
}
REIMPL_REPLACE(0x1407253d0,leaf::Create_Region_Target_Location_QM);
} // namespace leaf

namespace engine::modes {bool Compare_Formation_Turn_Projection(const void* a,const void* b) {return leaf::Compare_Projected_Movement_QM(const_cast<void*>(a),const_cast<void*>(b));}}
