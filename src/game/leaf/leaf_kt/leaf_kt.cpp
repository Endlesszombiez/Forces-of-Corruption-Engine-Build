#include "game/modes/collision_grid.hpp"
#include "game/pathfinding/space_pathfinder.hpp"
#include "game/ai/potential_plan.hpp"
#include "game/ai/adjustment_fallback.hpp"
#include "game/ai/terrain_effectiveness.hpp"
#include "game/ai/contrast_settings.hpp"
#include "game/ability/laser_defense_runtime.hpp"
#include "game/config/game_constants.hpp"
#include "game/simulation/random_state.hpp"
#include "game/foundation/modifier_reduction.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/profile/player_profile.hpp"
// Recovered leaf_kt routines. Original names are unknown except the RTTI classes.
#include "game/players/registry_access.hpp"
#include "game/leaf/leaf_kt/leaf_api_kt.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_cs/leaf_api_cs.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_ge/leaf_api_ge.hpp"
#include "game/leaf/leaf_hd/leaf_api_hd.hpp"
#include "game/leaf/leaf_jk/leaf_api_jk.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_kn/leaf_api_kn.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/collision/collision_common.hpp"
#include "game/foundation/random_hash.hpp"
#include "game/audio/sfx_event_reference.hpp"
#include "game/render/multi_linked_list_member.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/static_templates.hpp"
#include "game/statics/tiny_templates.hpp"
#include <algorithm>
#include <cmath>
#include <cstring>
#include <intrin.h>

namespace collision { void* Find_Object_By_Id(void* registry, std::uint32_t id); }
float normalize_constraint_vector(float* vector);
float Wrap_Degrees_180(float angle);
namespace leaf {
std::uint32_t Or_Of_Child_Results(void* self);
void* Reset_Inline_Buffer30(void* self, std::uint32_t flags);
bool Flag_Table_Is_Clear_For_Entry(void* owner, void* object);
}
namespace {
#define FIELD(T, F, O) static_assert(offsetof(T, F) == O)
// MSVC hash tables: buckets delimit an ordered portion of a doubly linked ring.
template<class K, class V> struct HashNode {
    HashNode* Next; HashNode* Prev; K Key; V Value;
};
template<class N> struct Bucket { N* First; N* Last; };
template<class N> struct HashMap {
    std::uint64_t Policy; N* Head; std::uint64_t Size; Bucket<N>* Buckets;
    std::uint64_t BucketLast, BucketEnd, Mask;
};
using PointerNode = HashNode<std::uint64_t, void*>;
using IntNode = HashNode<std::int32_t, void*>;
using DoubleNode = HashNode<std::int32_t, double>;
using FlagNode = HashNode<std::uint64_t, std::uint32_t>;
using PointerMap = HashMap<PointerNode>;
FIELD(PointerMap, Head, 8); FIELD(PointerMap, Size, 0x10);
FIELD(PointerMap, Buckets, 0x18); FIELD(PointerMap, Mask, 0x30);
FIELD(PointerNode, Next, 0); FIELD(PointerNode, Prev, 8);
FIELD(PointerNode, Key, 0x10); FIELD(PointerNode, Value, 0x18);
FIELD(IntNode, Key, 0x10); FIELD(IntNode, Value, 0x18);
FIELD(DoubleNode, Value, 0x18); FIELD(FlagNode, Value, 0x18);
static_assert(sizeof(FlagNode) == 0x20);
std::uint64_t Hash(std::uint32_t key) {
    const auto masked = (key ^ 0xdeadbeefu) & 0x7fffffffu;
    const auto bits = (masked % 0x1f31du) * 0x41a7u - (masked / 0x1f31du) * 0xb14u;
    const auto signedHash = static_cast<std::int32_t>(bits);
    return static_cast<std::uint64_t>(signedHash < 0 ? static_cast<std::int64_t>(signedHash) + 0x7fffffff : signedHash);
}
template<class N, class K> N* Find(HashMap<N>* map, K key) {
    auto& bucket = map->Buckets[Hash(static_cast<std::uint32_t>(key)) & map->Mask];
    N* node = bucket.Last;
    if (node == map->Head) return nullptr;
    while (key < node->Key) {
        if (node == bucket.First) return nullptr;
        node = node->Prev;
    }
    return node->Key < key ? nullptr : node;
}
template<class N> void Unlink(HashMap<N>* map, N* node) {
    auto& bucket = map->Buckets[Hash(static_cast<std::uint32_t>(node->Key)) & map->Mask];
    if (bucket.Last == node) {
        if (bucket.First == node) bucket.First = bucket.Last = map->Head;
        else bucket.Last = node->Prev;
    } else if (bucket.First == node) bucket.First = node->Next;
    --map->Size;
    node->Prev->Next = node->Next;
    node->Next->Prev = node->Prev;
}
// The value beginning at +0x10 is the 0x28-byte tree-map owner of 14027ec50.
struct TreeMapValue { std::uint64_t Key; void* Head; std::uint64_t Count, State; std::uint16_t Flags; std::uint8_t Pad22[6]; };
struct TreeMapNode { TreeMapNode* Next; TreeMapNode* Prev; TreeMapValue Value; };
FIELD(TreeMapNode, Value, 0x10); static_assert(sizeof(TreeMapNode) == 0x38);
struct FlagOwner { std::uint8_t Pad[0x110]; HashMap<FlagNode> Flags; };
FIELD(FlagOwner, Flags, 0x110);
struct EraseOwner { std::uint8_t Pad[0x40]; HashMap<IntNode> Map; };
FIELD(EraseOwner, Map, 0x40);
// Compact pointer arrays have a signed-byte count. Target flags come from object type.
struct Compact { void** Entries; std::uint8_t Pad08[0x20]; std::int8_t Count; };
FIELD(Compact, Entries, 0); FIELD(Compact, Count, 0x28);
struct TypeFlags { std::uint8_t Pad[0x1694]; std::uint32_t Flags; };
FIELD(TypeFlags, Flags, 0x1694);
struct TypedObject { std::uint8_t Pad[0x298]; TypeFlags* Type; };
FIELD(TypedObject, Type, 0x298);
struct FlagAggregate { Compact* Children; Compact* Targets; std::uint32_t Seed, Result; };
FIELD(FlagAggregate, Children, 0); FIELD(FlagAggregate, Targets, 8);
FIELD(FlagAggregate, Seed, 0x10); FIELD(FlagAggregate, Result, 0x14);
struct PlayerComponent { std::uint8_t Pad[0x108]; std::uint8_t Flagged; };
FIELD(PlayerComponent, Flagged, 0x108);
struct Player { std::uint8_t Pad[0x68]; PlayerComponent* Component; };
FIELD(Player, Component, 0x68);
struct Position { float X, Y, Z; };
struct ProximityNode { ProximityNode* Next; ProximityNode* Prev; std::uint32_t Id; Position Point; };
FIELD(ProximityNode, Next, 0); FIELD(ProximityNode, Id, 0x10); FIELD(ProximityNode, Point, 0x14);
struct ProximityList { std::uint64_t Policy; ProximityNode* Head; };
FIELD(ProximityList, Head, 8);
struct RegistryOwner { std::uint8_t Pad[0x18]; void* Registry; };
FIELD(RegistryOwner, Registry, 0x18);
struct NamedNode { std::uint8_t Pad[0x18]; game_stl::String Name; };
FIELD(NamedNode, Name, 0x18); static_assert(sizeof(NamedNode) == 0x38);
struct NamedOwner { game_stl::String FirstName, SecondName; std::uint8_t Pad40[8]; game_stl::Vector<NamedNode*> Nodes; };
FIELD(NamedOwner, FirstName, 0); FIELD(NamedOwner, SecondName, 0x20); FIELD(NamedOwner, Nodes, 0x48);
struct PositionedObject { std::uint8_t Pad[0x78]; Position Point; };
FIELD(PositionedObject, Point, 0x78);
struct CandidateOwner {
    std::uint8_t Pad[0xa0]; PositionedObject* Start; PositionedObject* Target;
    std::uint8_t Padb0[0x2c]; float Min, Max; std::uint8_t Pade4[3]; std::uint8_t Failed;
    std::uint8_t Pade8[4]; float DistanceSquared;
};
FIELD(CandidateOwner, Start, 0xa0); FIELD(CandidateOwner, Target, 0xa8);
FIELD(CandidateOwner, Min, 0xdc); FIELD(CandidateOwner, Max, 0xe0);
FIELD(CandidateOwner, Failed, 0xe7); FIELD(CandidateOwner, DistanceSquared, 0xec);
struct WeightOwner { std::uint8_t Pad[0x60]; PointerMap Map; };
FIELD(WeightOwner, Map, 0x60);
struct Filter { std::uint8_t Pad[0x1648]; std::uint64_t Mask; };
FIELD(Filter, Mask, 0x1648);
struct TypeId { std::uint8_t Pad[0x958]; TypeId** Children; std::int32_t Count; std::uint8_t Pad964[0x1688-0x964]; std::int32_t Id; };
FIELD(TypeId, Children, 0x958); FIELD(TypeId, Count, 0x960); FIELD(TypeId, Id, 0x1688);
using NestedNode = HashNode<std::int32_t, HashMap<DoubleNode>>;
FIELD(NestedNode, Value, 0x18);
struct Adjustment { game_stl::String Name; float Factors[14]; };
FIELD(Adjustment, Name, 0); FIELD(Adjustment, Factors, 0x20); static_assert(sizeof(Adjustment)==0x58);
struct AdjustmentOwner { std::uint8_t Pad[0xd0]; Adjustment* Slots[3]; };
FIELD(AdjustmentOwner, Slots, 0xd0);
struct Identity { std::uint8_t Pad[0x28]; std::int32_t Id; };
FIELD(Identity, Id, 0x28);
struct TimerObject { std::uint8_t Pad[0x48]; Identity** IdentityLink; };
FIELD(TimerObject, IdentityLink, 0x48);
struct TimerEntry {
    std::uint8_t Pad[0x2c]; float Remaining; std::uint8_t Pad30[8]; float Primary, Overflow, Secondary;
    std::uint8_t Pad44[4]; void* Object;
};
FIELD(TimerEntry, Remaining, 0x2c); FIELD(TimerEntry, Primary, 0x38);
FIELD(TimerEntry, Overflow, 0x3c); FIELD(TimerEntry, Secondary, 0x40); FIELD(TimerEntry, Object, 0x48);
struct TimerGroup { std::uint8_t Pad[0x4c]; float Remaining; std::uint8_t Pad50[0x18]; TimerEntry** First; TimerEntry** Last; };
FIELD(TimerGroup, Remaining, 0x4c); FIELD(TimerGroup, First, 0x68); FIELD(TimerGroup, Last, 0x70);
// HashMap ends at mask; the actual table has another qword after it.
struct TimerOwnerFull { std::uint8_t Pad[0x28]; HashMap<IntNode> Map; std::uint8_t Pad60[0x20]; float Remaining; };
FIELD(TimerOwnerFull, Map, 0x28); FIELD(TimerOwnerFull, Remaining, 0x80);
struct SteeringType { std::uint8_t Pad[0x39c]; float Limit; };
FIELD(SteeringType, Limit, 0x39c);
struct SteeringObject { std::uint8_t Pad[0x298]; SteeringType* Type; };
FIELD(SteeringObject, Type, 0x298);
struct SteeringOwner { std::uint8_t Pad[0x28]; SteeringObject* Object; };
FIELD(SteeringOwner, Object, 0x28);
struct Record52 { std::uint8_t Data[0x34]; };
static_assert(sizeof(Record52)==0x34);
struct Ticket { std::uint8_t Pad[0x18]; game_stl::Vector<Record52> Records; std::uint8_t Pad30[0x30]; std::uint32_t LastUsed; };
FIELD(Ticket, Records, 0x18); FIELD(Ticket, LastUsed, 0x60);
struct TicketOwner { std::uint8_t Pad[0xa8]; void* Component; };
FIELD(TicketOwner, Component, 0xa8);
struct Peer { std::uint8_t Pad[0x50]; std::int32_t Id; };
FIELD(Peer, Id, 0x50);
struct VectorOwner {
    std::uint8_t Pad[0x20]; game_stl::Vector<std::uint32_t> First;
    std::uint8_t Pad38[0x28]; game_stl::Vector<void*> Second;
    game_stl::Vector<std::uint32_t> Third; std::uint8_t Pad90[8]; game_stl::Vector<void*> Fourth;
};
FIELD(VectorOwner, First, 0x20); FIELD(VectorOwner, Second, 0x60);
FIELD(VectorOwner, Third, 0x78); FIELD(VectorOwner, Fourth, 0x98);
struct Record12 { std::uint32_t Values[3]; };
struct LinkedVectorOwner { std::uint8_t Base[0x40]; game_stl::Vector<std::uint32_t> First; game_stl::Vector<void*> Second; game_stl::Vector<Record12> Third; game_stl::Vector<std::uint32_t> Fourth, Fifth; };
FIELD(LinkedVectorOwner, First, 0x40); FIELD(LinkedVectorOwner, Second, 0x58);
FIELD(LinkedVectorOwner, Third, 0x70); FIELD(LinkedVectorOwner, Fourth, 0x88); FIELD(LinkedVectorOwner, Fifth, 0xa0);
struct LaserDefense {
    void* Vtable; void* SecondaryVtable; std::uint8_t Pad10[0x180]; std::uint8_t StringVector[0x18];
    game_stl::Vector<std::uint32_t> First, Second; std::uint8_t Pad1d8[0x10];
    game_stl::String FirstName, SecondName; std::uint8_t Pad228[8]; SFXEventReferenceClass Sound;
};
FIELD(LaserDefense, Vtable, 0); FIELD(LaserDefense, SecondaryVtable, 8);
FIELD(LaserDefense, StringVector, 0x190); FIELD(LaserDefense, First, 0x1a8); FIELD(LaserDefense, Second, 0x1c0);
FIELD(LaserDefense, FirstName, 0x1e8); FIELD(LaserDefense, SecondName, 0x208); FIELD(LaserDefense, Sound, 0x230);
struct LuaTarget { std::uint8_t Pad[0x48]; std::uint64_t* Identity; std::uint8_t Pad50[8]; std::uint64_t Key; };
FIELD(LuaTarget, Identity, 0x48); FIELD(LuaTarget, Key, 0x58);
struct PredicateNode { PredicateNode* Next; PredicateNode* Prev; void* Predicate; };
FIELD(PredicateNode, Next, 0); FIELD(PredicateNode, Predicate, 0x10);
struct PredicateList { std::uint64_t Policy; PredicateNode* Head; };
FIELD(PredicateList, Head, 8);
template<class T> void Free(game_stl::Vector<T>* vector) { if (vector->First) game_stl::Free_Storage(vector); }
} // namespace

namespace leaf {
std::uint32_t Erase_Tree_Value_KT(void* self, const std::uint64_t* key) {
    auto* map=static_cast<PointerMap*>(self);
    auto* found=Find(map,*key);
    if (!found) return 0;
    Unlink(map,found);
    auto* node=reinterpret_cast<TreeMapNode*>(found);
    engine::modifiers::Destroy_Modifier_Tree(reinterpret_cast<std::uint8_t*>(&node->Value)+8);
    game_stl::Game_Delete(node,0x38);
    return 1;
}
REIMPL_REPLACE(0x14055b3a0, leaf::Erase_Tree_Value_KT);
void Recompute_Flags_KT(void* self, void* removed) {
    auto* owner=static_cast<FlagAggregate*>(self);
    if (owner->Children && Remove_Compact_Pointer_CS(owner->Children,removed) && owner->Children->Count==0) {
        if (owner->Children) Reset_Inline_Buffer30(owner->Children,1);
        owner->Children=nullptr;
    }
    auto flags=owner->Seed;
    if (owner->Children) {
        const auto count=owner->Children->Count;
        for (std::int32_t i=0;i<count;++i) flags |= Or_Of_Child_Results(owner->Children->Entries[static_cast<std::int8_t>(i)]);
    }
    if (auto* targets=owner->Targets; targets && targets->Count>0) {
        const auto count=targets->Count;
        auto** entries=targets->Entries;
        for (std::int32_t i=0;i<count;++i) flags |= static_cast<TypedObject*>(entries[static_cast<std::int8_t>(i)])->Type->Flags;
    }
    const auto withoutBit0=flags & 0xfffffffeu;
    if (withoutBit0) flags=withoutBit0;
    if (flags!=owner->Result) { owner->Result=flags; engine::modes::Collision_Grid().Dirty=1; }
}
REIMPL_REPLACE(0x14059f020, leaf::Recompute_Flags_KT);
void Clear_Hash_Flags_KT(void* self, std::uint64_t key, std::uint32_t flags) {
    auto* map=&static_cast<FlagOwner*>(self)->Flags;
    auto* node=Find(map,key);
    if (!node || node==map->Head) return;
    node->Value &= ~flags;
    if (node->Value) return;
    Unlink(map,node); game_stl::Game_Delete(node,0x20);
}
REIMPL_REPLACE(0x1405a94e0, leaf::Clear_Hash_Flags_KT);
std::uint32_t Classify_Players_KT(void* first, void* second) {
    auto* a=static_cast<Player*>(first); auto* b=static_cast<Player*>(second);
    if (!a || !b || (b->Component && b->Component->Flagged) || (a->Component && a->Component->Flagged)) return 2;
    if (collision::Owners_Related(b,a) || a->Component!=b->Component) return 2;
    auto* component=a->Component;
    if (*player_profile::Field<std::uint8_t>(&PlayerProfileClass::RedGreenFactionColors))
        return Flag_Table_Is_Clear_For_Entry(b,leaf_c::Current_Pointer(::players::Primary_Field<leaf_c::PointerList>())) ? 1u:0u;
    if (Game_Strings_Equal_KT_Entry(component,engine::config::Game_Constants_Field<void,0x12e0>())) return 3;
    return Game_Strings_Equal_KT_Entry(component,engine::config::Game_Constants_Field<void,0x1320>()) ? 4u:5u;
}
REIMPL_REPLACE(0x1405c28e0, leaf::Classify_Players_KT);
bool Is_Clear_Of_Proximity_List_KT(void*, void* object, const float* point, void* list) {
    const float radius=Radius_Plus_Angle_Term_KT_Entry(object);
    auto* records=static_cast<ProximityList*>(list);
    for (auto* node=records->Head->Next;node!=records->Head;node=node->Next) {
        const Position position=node->Point;
        auto* manager=*engine::modes::Manager_Field<RegistryOwner*,0x38>();
        void* other=collision::Find_Object_By_Id(manager->Registry,node->Id);
        if (!other) continue;
        const float combined=Radius_Plus_Angle_Term_KT_Entry(other)+radius;
        const float x=point[0]-position.X, y=point[1]-position.Y, z=point[2]-position.Z;
        const float distance=foundation::Square_Root((x*x+y*y)+z*z);
        if (combined>distance) return false;
    }
    return true;
}
REIMPL_REPLACE(0x1405d4630, leaf::Is_Clear_Of_Proximity_List_KT);
void Destroy_Named_Node_Owner_KT(void* self) {
    auto* owner=static_cast<NamedOwner*>(self);
    std::uint32_t index=0;
    if (owner->Nodes.First!=owner->Nodes.Last) {
        do {
            auto* node=owner->Nodes.First[index];
            if (node) { statics::Destroy_String_Member<0x18>(reinterpret_cast<std::uint8_t*>(node)); game_stl::Game_Delete(node,0x38); }
            owner->Nodes.First[index]=nullptr;
            ++index;
        } while (index<static_cast<std::uint64_t>(owner->Nodes.Last-owner->Nodes.First));
    }
    owner->Nodes.Last=owner->Nodes.First;
    Free(&owner->Nodes);
    game_stl::Tidy(&owner->SecondName); game_stl::Tidy(&owner->FirstName);
}
REIMPL_REPLACE(0x1405dcee0, leaf::Destroy_Named_Node_Owner_KT);
bool Find_Candidate_Point_KT(void* self, float* result) {
    auto* owner=static_cast<CandidateOwner*>(self);
    for (int i=0;i<5;++i) {
        float direction[3]={owner->Target->Point.X-owner->Start->Point.X,owner->Target->Point.Y-owner->Start->Point.Y,owner->Target->Point.Z-owner->Start->Point.Z};
        const float distance=normalize_constraint_vector(direction);
        const float remaining=distance-foundation::random_range(engine::simulation::Random_State_Field<std::uint32_t>(),owner->Min,owner->Max);
        if (remaining<=0.0f) { owner->Failed=1; return false; }
        float candidate[3]={direction[0]*remaining+owner->Start->Point.X,direction[1]*remaining+owner->Start->Point.Y,direction[2]*remaining+owner->Start->Point.Z};
        Set_Terrain_Position_Height_CS(self,candidate);
        owner->DistanceSquared=distance*distance;
        if (Convert_Point_And_Object_To_Cells_And_Test_KT_Entry(&engine::modes::Collision_Grid(),owner->Start,candidate)) {
            result[0]=candidate[0]; result[2]=candidate[2]; result[1]=candidate[1]; return true;
        }
    }
    return false;
}
REIMPL_REPLACE(0x1405ea190, leaf::Find_Candidate_Point_KT);
double Maximum_Matching_Weight_KT(void* filter, void* owner, std::uint64_t key) {
    auto* map=owner ? &static_cast<WeightOwner*>(owner)->Map : engine::ai::Contrast_Field<PointerMap,0x140b396b0>();
    auto* node=Find(map,key);
    if (!node || node==map->Head) return 0.0;
    auto* values=static_cast<std::uint8_t*>(node->Value);
    double maximum=0.0;
    for (std::int32_t i=0; i<static_cast<std::int32_t>(statics::Vector_Size_Divided<0x28,0x28>(values));++i) {
        if (statics::Record28_Field<0x18>(values,i)==filter) return Entry_Value_0_At_KT_Entry(values,i);
        const auto mask=reinterpret_cast<std::uintptr_t>(statics::Record28_Field<8>(values,i));
        if ((static_cast<Filter*>(filter)->Mask & mask)!=0) {
            const double value=Entry_Value_0_At_KT_Entry(values,i);
            if (!(maximum>value)) maximum=value;
        }
    }
    return maximum;
}
REIMPL_REPLACE(0x1405f2150, leaf::Maximum_Matching_Weight_KT);
double Nested_Type_Weight_KT(void* self, std::int32_t key) {
    auto* outer=reinterpret_cast<HashMap<NestedNode>*>(&engine::ai::Terrain_Effectiveness());
    auto* node=Find(outer,key);
    if (!node || node==outer->Head) return 1.0;
    auto* type=static_cast<TypeId*>(self);
    const auto id=type->Count>0 ? type->Children[1]->Id : type->Id;
    auto* inner=&node->Value;
    auto* found=Find(inner,id);
    return found && found!=inner->Head ? found->Value : 1.0;
}
REIMPL_REPLACE(0x1405f22c0, leaf::Nested_Type_Weight_KT);
void* Get_Adjustment_Or_Dummy_KT(void* self, std::uint32_t index) {
    auto* dummy=engine::ai::Personality_Adjustment_Dummy();
    if(index<=2){if(auto* value=static_cast<AdjustmentOwner*>(self)->Slots[index])return value;}
    return dummy;
}
REIMPL_REPLACE(0x14060f560, leaf::Get_Adjustment_Or_Dummy_KT);
void Decrement_Timers_KT(void* self, void* object, float delta) {
    auto* owner=static_cast<TimerOwnerFull*>(self);
    if (!object) { owner->Remaining-=delta; if (owner->Remaining<0.0f) owner->Remaining=0.0f; return; }
    const auto id=(*static_cast<TimerObject*>(object)->IdentityLink)->Id;
    auto* node=Find(&owner->Map,id);
    if (!node || node==owner->Map.Head) return;
    auto* group=static_cast<TimerGroup*>(node->Value);
    group->Remaining-=delta;
    group=static_cast<TimerGroup*>(node->Value);
    for (auto** it=group->First;it!=group->Last;++it) {
        auto* entry=*it;
        if (entry->Object!=object) continue;
        const float secondary=entry->Secondary-delta;
        const float primary=entry->Primary-delta;
        entry->Secondary=secondary>0.0f ? secondary:0.0f;
        const float remaining=entry->Remaining-delta;
        entry->Primary=primary;
        entry->Remaining=remaining>0.0f ? remaining:0.0f;
        if (primary<0.0f) {
            const float overflow=primary+entry->Overflow;
            entry->Primary=0.0f; entry->Overflow=overflow>0.0f ? overflow:0.0f;
        }
        return;
    }
}
REIMPL_REPLACE(0x140615700, leaf::Decrement_Timers_KT);
void Update_Steering_KT(void* self, const float* current, float* output) {
    auto* owner=static_cast<SteeringOwner*>(self);
    float difference[3];
    Subtract_Euler_Once_CE(output,difference,current);
    const float angle=Wrap_Degrees_180(difference[2]);
    const float scale=Scaled_Field_38C_By_Mode(owner->Object->Type);
    const float ratio=static_cast<float>(foundation::Absolute(static_cast<double>(angle/scale)));
    const float factor=0.0f>ratio ? 0.0f : (1.0f<ratio ? 1.0f:ratio);
    float value=Wrap_Degrees_180(current[0]);
    const float step=Scale_By_Mode_Table_KT_Entry(owner->Object->Type);
    const float limit=owner->Object->Type->Limit;
    float target=angle<0.0f ? limit:-limit;
    if (0.5f>factor) target *= 1.0f-(0.5f-factor)*2.0f;
    const float distance=static_cast<float>(foundation::Absolute(static_cast<double>(target-value)))/limit;
    const float fraction=0.1f>distance ? 0.1f : (1.0f<distance ? 1.0f:distance); // 1408007b4 = 0.1f.
    const float amount=fraction*step;
    if (target>value) { const float advanced=amount+value; *output=target<advanced ? target:advanced; }
    else if (value>target) { const float advanced=value-amount; *output=target>advanced ? target:advanced; }
    else *output=value;
}
REIMPL_REPLACE(0x140624c10, leaf::Update_Steering_KT);
void Erase_Int_Key_KT(void* self, std::int32_t key) {
    auto* map=&static_cast<EraseOwner*>(self)->Map;
    auto* node=Find(map,key);
    // Original erases the sentinel when lookup fails; retain that behavior.
    if (!node) node=map->Head;
    Unlink(map,node); game_stl::Game_Delete(node,0x20);
}
REIMPL_REPLACE(0x14064ed10, leaf::Erase_Int_Key_KT);

bool Copy_Unused_Ticket_Record_KT(void* context, void* object, std::uint32_t* output) {
    auto* owner=static_cast<TicketOwner*>(object);
    if (!owner || !owner->Component) return true;
    auto* ticket=static_cast<Ticket*>(collision::Collision_Last_Ticket(owner->Component));
    if (!ticket) return true;
    auto* peer=static_cast<Peer*>(collision::Collision_Select_Peer(context,object));
    if (!peer) return true;
    std::uint32_t index=0,match=0; bool found=false;
    if (static_cast<std::int32_t>(ticket->Records.Last-ticket->Records.First)==0) return true;
    do {
        if (Get_Vector34_Int_KT_Entry(&ticket->Records,index)==peer->Id) { found=true;match=index; }
        ++index;
    } while (index<static_cast<std::uint32_t>(ticket->Records.Last-ticket->Records.First));
    if (!found || ticket->LastUsed>=match) return true;
    std::uint32_t temporary[4];
    auto* result=static_cast<std::uint32_t*>(Copy_Record52_Quad_KT_Entry(&ticket->Records,temporary,match));
    output[0]=result[0];output[1]=result[1];output[2]=result[2];output[3]=result[3];
    return false;
}
REIMPL_REPLACE(0x140680510, leaf::Copy_Unused_Ticket_Record_KT);
void Destroy_Four_Vectors_KT(void* self) {
    auto* owner=static_cast<VectorOwner*>(self);
    Free(&owner->Fourth);Free(&owner->Third);Free(&owner->Second);Free(&owner->First);
}
REIMPL_REPLACE(0x1406bf0d0, leaf::Destroy_Four_Vectors_KT);
void Destroy_Laser_Defense_KT(void* self) {
    auto* owner=static_cast<LaserDefense*>(self);
    engine::abilities::Install_Laser_Defense_Table(self);
    owner->Sound.~SFXEventReferenceClass();
    game_stl::Tidy(&owner->SecondName);game_stl::Tidy(&owner->FirstName);
    Free(&owner->Second);Free(&owner->First);
    String_DynamicVector_Destroy_Body(owner->StringVector);
    tiny::Do_Nothing();
    game::Destroy_Special_Ability(self);
}
REIMPL_REPLACE(0x140715fa0, leaf::Destroy_Laser_Defense_KT);
bool Contains_Target_Predicate_KT(void* self, void* const* reference) {
    auto* target=static_cast<LuaTarget*>(*reference);
    auto* map=static_cast<PointerMap*>(self);
    auto* node=Find(map,target->Key);
    if (!node || node==map->Head) return false;
    auto* list=static_cast<PredicateList*>(node->Value);
    for (auto* item=list->Head->Next;item!=list->Head;item=item->Next) {
        target=static_cast<LuaTarget*>(*reference);
        if (Contains_Qword_KN(item->Predicate,*target->Identity)) return true;
        list=static_cast<PredicateList*>(node->Value);
    }
    return false;
}
REIMPL_REPLACE(0x140721a50, leaf::Contains_Target_Predicate_KT);
} // namespace leaf

namespace {
// SpacePathFinderClass: RTTI verified; field widths and untouched gaps from constructor disassembly.
struct SpacePathFinder {
    void* Vtable;
    std::uint64_t InitialStorage[3];
    std::uint32_t InitialCount;
    std::uint8_t Unwritten_24[4];
    std::uint64_t OpenStorage[3];
    std::uint32_t OpenCount;
    std::uint8_t Unwritten_44[4];
    std::uint64_t ClosedStorage[3];
    std::uint32_t ClosedCount;
    std::uint8_t Unwritten_64[4];
    std::uint64_t SearchState[6];
    foundation::Words3_Hash HashCallback;
    std::uint64_t HashStorage[2];
    std::uint32_t HashCount;
    std::uint8_t Unwritten_b4[4];
    std::uint64_t PathState[8];
    std::uint32_t PathCount;
    std::int32_t CurrentIndex;
    std::uint32_t StartId;
    std::uint32_t TargetId;
    std::uint32_t RouteIndex;
    float CostScale;
    float DistanceScale;
    std::uint32_t CostState;
    float TurnScale;
    float SpeedScale;
    std::uint32_t SearchFlags;
    std::uint8_t Enabled;
    std::uint8_t Unwritten_125[3];
    std::uint32_t SearchMask;
    std::uint32_t OptionFlags;
    std::uint64_t ResultState[9];
    std::uint32_t ResultCount;
    std::uint8_t ResultReady;
    std::uint8_t Unwritten_17d[3];
    std::uint64_t WorkState[8];
    std::uint32_t WorkCount;
    std::uint8_t Unwritten_1c4[4];
    std::uint64_t TailState[7];
};
FIELD(SpacePathFinder, Vtable, 0x0);
FIELD(SpacePathFinder, InitialStorage, 0x8);
FIELD(SpacePathFinder, InitialCount, 0x20);
FIELD(SpacePathFinder, OpenStorage, 0x28);
FIELD(SpacePathFinder, OpenCount, 0x40);
FIELD(SpacePathFinder, ClosedStorage, 0x48);
FIELD(SpacePathFinder, ClosedCount, 0x60);
FIELD(SpacePathFinder, SearchState, 0x68);
FIELD(SpacePathFinder, HashCallback, 0x98);
FIELD(SpacePathFinder, HashStorage, 0xa0);
FIELD(SpacePathFinder, HashCount, 0xb0);
FIELD(SpacePathFinder, PathState, 0xb8);
FIELD(SpacePathFinder, PathCount, 0xf8);
FIELD(SpacePathFinder, CurrentIndex, 0xfc);
FIELD(SpacePathFinder, StartId, 0x100);
FIELD(SpacePathFinder, TargetId, 0x104);
FIELD(SpacePathFinder, RouteIndex, 0x108);
FIELD(SpacePathFinder, CostScale, 0x10c);
FIELD(SpacePathFinder, DistanceScale, 0x110);
FIELD(SpacePathFinder, CostState, 0x114);
FIELD(SpacePathFinder, TurnScale, 0x118);
FIELD(SpacePathFinder, SpeedScale, 0x11c);
FIELD(SpacePathFinder, SearchFlags, 0x120);
FIELD(SpacePathFinder, Enabled, 0x124);
FIELD(SpacePathFinder, SearchMask, 0x128);
FIELD(SpacePathFinder, OptionFlags, 0x12c);
FIELD(SpacePathFinder, ResultState, 0x130);
FIELD(SpacePathFinder, ResultCount, 0x178);
FIELD(SpacePathFinder, ResultReady, 0x17c);
FIELD(SpacePathFinder, WorkState, 0x180);
FIELD(SpacePathFinder, WorkCount, 0x1c0);
FIELD(SpacePathFinder, TailState, 0x1c8);
static_assert(sizeof(SpacePathFinder) == 0x200);
// PotentialPlanClass: RTTI verified; field widths and untouched gaps from constructor disassembly.
struct PotentialPlan {
    void* Vtable;
    std::uint64_t Link;
    void* SecondaryVtable;
    std::uint32_t ReferenceCount;
    std::uint8_t Unwritten_1c[4];
    std::uint64_t InitialState[5];
    std::uint32_t InitialCount;
    std::uint16_t EnabledFlags;
    std::uint8_t Unwritten_4e[2];
    std::uint64_t PlanState[22];
    std::uint8_t Active;
    std::uint8_t Unwritten_101[3];
    std::int32_t PlanIndex;
    std::uint64_t ResultState[18];
    std::int64_t ResultIndex;
    std::uint16_t ResultFlags;
    std::uint8_t Unwritten_1a2[2];
    std::uint32_t EmptyResult[2];
    std::uint8_t Unwritten_1ac[4];
    std::uint64_t TailState[12];
};
FIELD(PotentialPlan, Vtable, 0x0);
FIELD(PotentialPlan, Link, 0x8);
FIELD(PotentialPlan, SecondaryVtable, 0x10);
FIELD(PotentialPlan, ReferenceCount, 0x18);
FIELD(PotentialPlan, InitialState, 0x20);
FIELD(PotentialPlan, InitialCount, 0x48);
FIELD(PotentialPlan, EnabledFlags, 0x4c);
FIELD(PotentialPlan, PlanState, 0x50);
FIELD(PotentialPlan, Active, 0x100);
FIELD(PotentialPlan, PlanIndex, 0x104);
FIELD(PotentialPlan, ResultState, 0x108);
FIELD(PotentialPlan, ResultIndex, 0x198);
FIELD(PotentialPlan, ResultFlags, 0x1a0);
FIELD(PotentialPlan, EmptyResult, 0x1a4);
FIELD(PotentialPlan, TailState, 0x1b0);
static_assert(sizeof(PotentialPlan) == 0x210);
} // namespace
namespace leaf {
void* Construct_SpacePathFinder_KT(void* self) {
    auto* object=static_cast<SpacePathFinder*>(self);
    object->Vtable=engine::pathfinding::Space_Pathfinder_Table();
    std::fill_n(object->InitialStorage,3,0);
    object->InitialCount=0;
    std::fill_n(object->OpenStorage,3,0);
    object->OpenCount=0;
    std::fill_n(object->ClosedStorage,3,0);
    object->ClosedCount=0;
    std::fill_n(object->SearchState,6,0);
    object->HashCallback=foundation::hash_words3_callback;
    std::fill_n(object->HashStorage,2,0);
    object->HashCount=0;
    std::fill_n(object->PathState,8,0);
    object->PathCount=0;
    object->CurrentIndex=-1;
    object->StartId=4194303;
    object->TargetId=4194303;
    object->RouteIndex=0;
    object->CostScale=1.0f;
    object->DistanceScale=1.0f;
    object->CostState=0;
    object->TurnScale=1.0f;
    object->SpeedScale=1.0f;
    object->SearchFlags=16777216;
    object->Enabled=1;
    object->SearchMask=63;
    object->OptionFlags=16843008;
    std::fill_n(object->ResultState,9,0);
    object->ResultCount=0;
    object->ResultReady=0;
    std::fill_n(object->WorkState,8,0);
    object->WorkCount=0;
    std::fill_n(object->TailState,7,0);
    return self;
}
REIMPL_REPLACE(0x140596850, leaf::Construct_SpacePathFinder_KT);
void* Construct_PotentialPlan_KT(void* self) {
    auto* object=static_cast<PotentialPlan*>(self);
    object->Vtable=const_cast<void*>(engine::ai::Potential_Plan_Primary_Table());
    object->Link=0;
    object->SecondaryVtable=const_cast<void*>(engine::ai::Potential_Plan_Reference_Table());
    object->ReferenceCount=0;
    std::fill_n(object->InitialState,5,0);
    object->InitialCount=0;
    object->EnabledFlags=257;
    std::fill_n(object->PlanState,22,0);
    object->Active=0;
    object->PlanIndex=-1;
    std::fill_n(object->ResultState,18,0);
    object->ResultIndex=-1;
    object->ResultFlags=0;
    std::fill_n(object->EmptyResult,2,0);
    std::fill_n(object->TailState,12,0);
    return self;
}
REIMPL_REPLACE(0x1406be9c0, leaf::Construct_PotentialPlan_KT);
} // namespace leaf
