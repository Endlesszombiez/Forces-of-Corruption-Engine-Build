#include "game/ai/diagnostics.hpp"
#include "game/ai/player_lifetime.hpp"
#include "game/leaf/leaf_rq/leaf_api_rq.hpp"
#include "game/leaf/leaf_wo/leaf_api_wo.hpp"
#include "game/leaf/leaf_uz/leaf_api_uz.hpp"
#include "game/leaf/leaf_wi/leaf_api_wi.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/ai/contrast_settings.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/trigonometry.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/leaf/leaf_la/leaf_api_la.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_jk/leaf_api_jk.hpp"
#include "game/leaf/leaf_js/leaf_api_js.hpp"
#include "game/leaf/leaf_ks/leaf_api_ks.hpp"
#include "game/leaf/leaf_kt/leaf_api_kt.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_ge/leaf_api_ge.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_bt/leaf_api_bt.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/chunk/chunk_writer.hpp"
#include "game/net/bit_stream.hpp"
#include "game/collision/collision_common.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/static_templates.hpp"
#include "game/statics/tiny_templates.hpp"
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>

float* Float4_Set_One(float* out);
float Wrap_Degrees_180(float angle);
namespace collision { void* Find_Object_By_Id(void* registry, std::uint32_t id); }
namespace leaf_ge { bool Write_String_Forward(BitStreamClass* self, const std::string& value); }

namespace {
#define FIELD(T, F, O) static_assert(offsetof(T, F) == O)
// Original names unknown throughout, except the two RTTI classes below.
// MSVC hash layout from the sentinel, bucket-vector and mask accesses.
struct HashMap {
    std::uint8_t Flag; std::uint8_t Pad01[3]; float Load;
    game_stl::ListNode* Head; std::uint64_t Size;
    game_stl::Vector<std::uint64_t> Buckets;
    std::uint64_t Mask; std::uint64_t BucketCount;
};
FIELD(HashMap, Flag, 0); FIELD(HashMap, Load, 4); FIELD(HashMap, Head, 8);
FIELD(HashMap, Size, 0x10); FIELD(HashMap, Buckets, 0x18);
FIELD(HashMap, Mask, 0x30); FIELD(HashMap, BucketCount, 0x38);
static_assert(sizeof(HashMap) == 0x40);
void Construct_Map(HashMap* map, std::uint64_t node_size) {
    map->Flag = 0; map->Load = 0; map->Head = nullptr; map->Size = 0;
    auto* head = static_cast<game_stl::ListNode*>(game_stl::Game_New(node_size));
    head->Next = head; head->Prev = head; map->Head = head;
    map->Buckets.First = nullptr; map->Buckets.Last = nullptr; map->Buckets.End = nullptr;
    map->Mask = 7; map->BucketCount = 8; map->Load = 1;
    leaf::Assign_Qword_Storage_KO(&map->Buckets, 16, reinterpret_cast<std::uint64_t>(map->Head));
}
std::uint64_t Hash_Index(std::uint32_t key) {
    const std::uint32_t seed = (key ^ 0xdeadbeefU) & 0x7fffffffU;
    const auto value = static_cast<std::int32_t>((seed % 0x1f31dU) * 0x41a7U - (seed / 0x1f31dU) * 0xb14U);
    return static_cast<std::uint64_t>(static_cast<std::int64_t>(value < 0 ? value + 0x7fffffff : value));
}
struct BufferNode { BufferNode* Next; BufferNode* Prev; std::uint32_t Key; std::uint8_t Pad14[0x1c]; };
FIELD(BufferNode, Next, 0); FIELD(BufferNode, Prev, 8); FIELD(BufferNode, Key, 0x10);
static_assert(sizeof(BufferNode) == 0x30);
struct Bucket { BufferNode* First; BufferNode* Last; };
FIELD(Bucket, First, 0); FIELD(Bucket, Last, 8);

struct GridLink { void* Next; GridLink* Previous; std::uint64_t Unknown10; void* Member; };
FIELD(GridLink, Previous, 8); FIELD(GridLink, Member, 0x18);
struct GridCell { std::uint64_t Unknown00; GridLink Sentinel; std::uint64_t Unknown28; std::int32_t Count; std::uint8_t Pad34[0x14]; };
FIELD(GridCell, Sentinel, 8); FIELD(GridCell, Count, 0x30); static_assert(sizeof(GridCell) == 0x48);
struct Grid { GridCell* Cells; std::int32_t Width; std::int32_t Height; std::uint8_t Pad10[0x1c]; std::int32_t Limit; std::int32_t Extra; std::uint8_t Alternate; };
FIELD(Grid, Cells, 0); FIELD(Grid, Width, 8); FIELD(Grid, Height, 0xc);
FIELD(Grid, Limit, 0x2c); FIELD(Grid, Extra, 0x30); FIELD(Grid, Alternate, 0x34);
struct GridCoordinates { std::uint8_t Pad00[0x1c4]; std::int32_t Alternate[2]; std::int32_t Normal[2]; };
FIELD(GridCoordinates, Alternate, 0x1c4); FIELD(GridCoordinates, Normal, 0x1cc);
struct GridObject {
    std::uint8_t Pad00[0x18]; std::uint8_t Membership[0x40]; std::uint32_t Owner;
    std::uint8_t Pad5c[0x4c]; GridCoordinates* Coordinates;
    std::uint8_t Padb0[0x200]; GridObject* Parent;
};
FIELD(GridObject, Membership, 0x18); FIELD(GridObject, Owner, 0x58);
FIELD(GridObject, Coordinates, 0xa8); FIELD(GridObject, Parent, 0x2b0);

// CollisionSystemClass, RTTI 0x14087b868 / secondary 0x14087b888.
struct CollisionSystem {
    void* Vtable; void* ListenerLink; std::uint8_t Diagnostics[0x28];
    HashMap Map38; HashMap Map78; std::uint32_t Mode; std::uint8_t Padbc[4];
    game_stl::Vector<void*> Items; std::uint64_t StateD8; std::uint8_t FlagE0;
};
FIELD(CollisionSystem, Vtable, 0); FIELD(CollisionSystem, ListenerLink, 8);
FIELD(CollisionSystem, Diagnostics, 0x10); FIELD(CollisionSystem, Map38, 0x38);
FIELD(CollisionSystem, Map78, 0x78); FIELD(CollisionSystem, Mode, 0xb8);
FIELD(CollisionSystem, Items, 0xc0); FIELD(CollisionSystem, StateD8, 0xd8); FIELD(CollisionSystem, FlagE0, 0xe0);

// The listener is the primary base. The diagnostics subobject is at +0x10.
using Collision_Delete=void*(*)(void*,std::uint32_t);
struct Collision_Listener_Table {
    Collision_Delete Delete;
    decltype(&leaf::Path_Object_Signal_RQ) Signal;
    bool (*Enabled)(void*);
};
struct Collision_Diagnostic_Table { Collision_Delete Delete; void* (*Create)(void*); };
struct Collision_Node_Table {
    void* (*Descriptor)(void*);
    Collision_Delete Delete;
    void (*Text)(void*);
    void (*Children)(void*);
    void* (*Name)(void*,void*);
};
struct Collision_Node {const Collision_Node_Table* Table;void* Owner;};
static_assert(sizeof(Collision_Node)==0x10 && sizeof(CollisionSystem)==0xe8);
void* Collision_Name(void*,void* out){
    game_stl::Construct_Empty(static_cast<game_stl::String*>(out));
    return leaf::Assign_String_TA(out,"Collision System",16);
}
const Collision_Node_Table collision_node{
    [](void*){return engine::ai::Diagnostics_Node_Descriptor();},engine::ai::Delete_AIPlayer_Diagnostic,
    [](void*){leaf::Print_Collision_System_UZ();},leaf::Print_Diagnostic_Children_WI,Collision_Name};
void* Collision_Owner(void* diagnostics){
    return static_cast<std::uint8_t*>(diagnostics)-offsetof(CollisionSystem,Diagnostics);
}
void* Make_Collision_Node(void* diagnostics){
    auto* node=static_cast<Collision_Node*>(game_stl::Game_New(sizeof(Collision_Node)));
    if(node)*node={&collision_node,Collision_Owner(diagnostics)};
    return node;
}
Collision_Listener_Table collision_listener{leaf::Delete_Collision_System_WO,leaf::Path_Object_Signal_RQ,[](void*){return true;}};
const Collision_Diagnostic_Table collision_diagnostics{
    [](void* p,std::uint32_t flags){return leaf::Delete_Collision_System_WO(Collision_Owner(p),flags);},
    Make_Collision_Node};

struct Record18 { std::uint8_t Unknown[0x18]; };
struct CollisionArrays {
    game_stl::Vector<void*> Pointers[4]; game_stl::Vector<Record18>* Arrays;
    std::uint8_t Pad68[0x50]; std::uint8_t Cleared;
};
FIELD(CollisionArrays, Pointers, 0); FIELD(CollisionArrays, Arrays, 0x60); FIELD(CollisionArrays, Cleared, 0xb8);

struct ObjectId { std::uint8_t Pad[0x11c]; std::uint32_t Id; };
FIELD(ObjectId, Id, 0x11c);
struct ObjectOrder {
    std::uint32_t Kind; float Amount; std::uint8_t Pad08[8]; ObjectId** Objects;
    std::int32_t Count; std::uint8_t Pad1c[4]; std::uint32_t Owner; std::uint32_t Mode; std::uint32_t Flags;
    std::uint8_t Pad2c[0xc]; ObjectId** OtherObjects; std::int32_t OtherCount;
    std::uint8_t Pad44[4]; game_stl::String Name;
};
FIELD(ObjectOrder, Kind, 0); FIELD(ObjectOrder, Amount, 4); FIELD(ObjectOrder, Objects, 0x10);
FIELD(ObjectOrder, Count, 0x18); FIELD(ObjectOrder, Owner, 0x20); FIELD(ObjectOrder, Mode, 0x24);
FIELD(ObjectOrder, Flags, 0x28); FIELD(ObjectOrder, OtherObjects, 0x38); FIELD(ObjectOrder, OtherCount, 0x40); FIELD(ObjectOrder, Name, 0x48);
struct KeyList { std::uint8_t Data[0x18]; };
struct KeyMap { std::uint8_t Data[0x20]; };
struct TimedNode { TimedNode* Next; TimedNode* Prev; std::uint32_t Unknown10; std::uint32_t Level; std::uint8_t Pad18[8]; std::uint8_t Key[0x20]; };
FIELD(TimedNode, Next, 0); FIELD(TimedNode, Prev, 8); FIELD(TimedNode, Level, 0x14); FIELD(TimedNode, Key, 0x20); static_assert(sizeof(TimedNode) == 0x40);
struct Coordinator {
    std::uint8_t Base[0x160]; KeyMap Map160; KeyList Lists180[5]; KeyMap Map1f8;
    KeyList List218; game_stl::List Timed; std::uint8_t Pad240[0x10]; KeyList List250;
    KeyMap Maps268[3]; KeyList List2c8;
};
FIELD(Coordinator, Base, 0); FIELD(Coordinator, Map160, 0x160); FIELD(Coordinator, Lists180, 0x180);
FIELD(Coordinator, Map1f8, 0x1f8); FIELD(Coordinator, List218, 0x218); FIELD(Coordinator, Timed, 0x230);
FIELD(Coordinator, List250, 0x250); FIELD(Coordinator, Maps268, 0x268); FIELD(Coordinator, List2c8, 0x2c8);

struct TreeNode { TreeNode* Left; TreeNode* Parent; TreeNode* Right; std::uint16_t Flags; std::uint8_t Pad1a[0x26]; };
FIELD(TreeNode, Left, 0); FIELD(TreeNode, Parent, 8); FIELD(TreeNode, Right, 0x10); FIELD(TreeNode, Flags, 0x18); static_assert(sizeof(TreeNode) == 0x40);
struct TreeSetting { TreeNode* Head; std::uint64_t Count; float Value; float Extra; std::uint8_t Flags[2]; std::uint8_t Pad1a[6]; };
FIELD(TreeSetting, Head, 0); FIELD(TreeSetting, Count, 8); FIELD(TreeSetting, Value, 0x10); FIELD(TreeSetting, Extra, 0x14); FIELD(TreeSetting, Flags, 0x18); static_assert(sizeof(TreeSetting) == 0x20);
struct TreeSettings { TreeSetting Trees[11]; };
FIELD(TreeSettings, Trees, 0);

struct Vec3 { float X, Y, Z; };
FIELD(Vec3, X, 0); FIELD(Vec3, Y, 4); FIELD(Vec3, Z, 8); static_assert(sizeof(Vec3) == 12);
struct Path { std::int32_t FirstStep; std::uint8_t Pad04[4]; game_stl::Vector<Vec3> Points; };
FIELD(Path, FirstStep, 0); FIELD(Path, Points, 8);
struct PathNode { PathNode* Next; PathNode* Prev; std::int32_t Key; std::uint8_t Pad14[4]; Path* Value; };
FIELD(PathNode, Prev, 8); FIELD(PathNode, Key, 0x10); FIELD(PathNode, Value, 0x18);
struct PathBucket { PathNode* First; PathNode* Last; };
FIELD(PathBucket, First, 0); FIELD(PathBucket, Last, 8);
struct PathOwner { std::uint8_t Pad[0x18]; PathNode* Head; std::uint64_t Size; game_stl::Vector<PathBucket> Buckets; std::uint64_t Mask; };
FIELD(PathOwner, Head, 0x18); FIELD(PathOwner, Buckets, 0x28); FIELD(PathOwner, Mask, 0x40);

struct ObjectType {
    std::uint8_t Pad00[0x39c]; float PitchLimit; std::uint8_t Pad3a0[0x12fc]; std::int32_t Kind;
};
FIELD(ObjectType, PitchLimit, 0x39c); FIELD(ObjectType, Kind, 0x169c);
struct MotionState { std::uint8_t Pad00[0x14]; Vec3 Velocity; std::uint8_t Pad20[0x13c]; float Sideways; };
FIELD(MotionState, Velocity, 0x14); FIELD(MotionState, Sideways, 0x15c);
struct MotionObject {
    std::uint8_t Pad00[0x78]; Vec3 Position; Vec3 Angles; std::uint8_t Pad90[0x18]; MotionState* Motion;
    std::uint8_t Padb0[0x1e8]; ObjectType* Type; std::uint8_t Pad2a0[0x10]; MotionObject* Parent;
};
FIELD(MotionObject, Position, 0x78); FIELD(MotionObject, Angles, 0x84); FIELD(MotionObject, Motion, 0xa8);
FIELD(MotionObject, Type, 0x298); FIELD(MotionObject, Parent, 0x2b0);
struct MotionOwner { std::uint8_t Pad00[0x28]; MotionObject* Object; };
FIELD(MotionOwner, Object, 0x28);
struct RegistryOwner { std::uint8_t Pad00[0x18]; void* Registry; };
FIELD(RegistryOwner, Registry, 0x18);
struct Filter { std::uint8_t Pad00[0x1648]; std::uint64_t MaskA; std::uint64_t MaskB; };
FIELD(Filter, MaskA, 0x1648); FIELD(Filter, MaskB, 0x1650);
struct ExcludedRecord { std::uint64_t Value; void* Key; };
FIELD(ExcludedRecord, Key, 8); static_assert(sizeof(ExcludedRecord) == 0x10);
struct ValueOwner { std::uint8_t Pad00[0x20]; void* Values; std::uint8_t Pad28[8]; ExcludedRecord* Excluded; std::int32_t Count; std::uint8_t Pad3c[0xc]; std::uint64_t MaskA; std::uint64_t MaskB; };
FIELD(ValueOwner, Values, 0x20); FIELD(ValueOwner, Excluded, 0x30); FIELD(ValueOwner, Count, 0x38);
FIELD(ValueOwner, MaskA, 0x48); FIELD(ValueOwner, MaskB, 0x50);
std::int32_t Value_Count(void* values) { return static_cast<std::int32_t>(statics::Vector_Size_Divided<0x28, 0x28>(static_cast<const std::uint8_t*>(values))); }
std::uint64_t Value_Mask(void* values, std::int32_t index, bool second = false) {
    const auto* p = static_cast<const std::uint8_t*>(values);
    return reinterpret_cast<std::uint64_t>(second ? statics::Record28_Field<0x20>(p, index) : statics::Record28_Field<8>(p, index));
}
void* Value_Key(void* values, std::int32_t index) { return statics::Record28_Field<0x18>(static_cast<const std::uint8_t*>(values), index); }
std::uint32_t Bits(float value) { std::uint32_t bits; std::memcpy(&bits, &value, 4); return bits; }
float From_Bits(std::uint32_t bits) { float value; std::memcpy(&value, &bits, 4); return value; }
bool Needs_Trig(float value) { return (Bits(value) & 0x7f800000U) > 0x1d000000U; }
// Constants at 0x1408007dc (pi), 0x1408007d4 (2), 0x1408007f4 (360).
float Radians_Factor() { return (3.1415927410125732421875f * 2.0f) / 360.0f; }
float Sine(float value) { return Needs_Trig(value) ? foundation::Sine(value) : value; }
float Cosine(float value) { return Needs_Trig(value) ? foundation::Cosine(value) : 1.0f; }

struct CountedVector { game_stl::Vector<void*> Items; std::int32_t Count; std::uint8_t Pad1c[4]; };
FIELD(CountedVector, Items, 0); FIELD(CountedVector, Count, 0x18); static_assert(sizeof(CountedVector) == 0x20);
struct HintState {
    HashMap Map; game_stl::Vector<void*> Vec40; CountedVector Counted58; CountedVector Counted78; CountedVector Counted98;
    std::uint64_t EmptyB8[19]; std::uint32_t State150; float Tolerance; std::int32_t Index; std::uint8_t Pad15c[4]; std::uint32_t State160; std::uint8_t Flag164;
};
FIELD(HintState, Map, 0); FIELD(HintState, Vec40, 0x40); FIELD(HintState, Counted58, 0x58);
FIELD(HintState, Counted78, 0x78); FIELD(HintState, Counted98, 0x98); FIELD(HintState, EmptyB8, 0xb8);
FIELD(HintState, State150, 0x150); FIELD(HintState, Tolerance, 0x154); FIELD(HintState, Index, 0x158);
FIELD(HintState, State160, 0x160); FIELD(HintState, Flag164, 0x164);
struct HintNode { HintNode* Next; HintNode* Prev; std::uint32_t Id; std::uint8_t Flag; std::uint8_t Pad15[3]; std::uint32_t Unknown18; };
FIELD(HintNode, Next, 0); FIELD(HintNode, Id, 0x10); FIELD(HintNode, Flag, 0x14);
struct HintList { std::uint64_t Unknown00; HintNode* Head; };
FIELD(HintList, Head, 8);
// AIHintZoneClass, RTTI 0x1408a3600; two 0x40 hash subobjects then two more.
struct HintZone {
    void* Vtable; std::uint32_t Id; std::uint8_t Pad0c[4]; game_stl::String Name;
    std::uint64_t State30; std::uint32_t State38; float Color[4]; std::uint8_t Pad4c[4];
    HashMap Map50; HashMap Map90; HashMap MapD0; HashMap Map110; std::int32_t Index; std::uint8_t Enabled;
};
FIELD(HintZone, Vtable, 0); FIELD(HintZone, Id, 8); FIELD(HintZone, Name, 0x10);
FIELD(HintZone, State30, 0x30); FIELD(HintZone, State38, 0x38); FIELD(HintZone, Color, 0x3c);
FIELD(HintZone, Map50, 0x50); FIELD(HintZone, Map90, 0x90); FIELD(HintZone, MapD0, 0xd0);
FIELD(HintZone, Map110, 0x110); FIELD(HintZone, Index, 0x150); FIELD(HintZone, Enabled, 0x154);
struct PathRecord34 { std::uint8_t Data[0x34]; };
struct Ticket { std::uint8_t Pad00[0x18]; game_stl::Vector<PathRecord34> Path; std::uint8_t Pad30[0x30]; std::int32_t Index; };
FIELD(Ticket, Path, 0x18); FIELD(Ticket, Index, 0x60);
struct SevenStrings { game_stl::String Names[6]; std::uint8_t Padc0[0x10]; game_stl::String Last; };
FIELD(SevenStrings, Names, 0); FIELD(SevenStrings, Last, 0xd0);
struct EffectNode { EffectNode* Next; EffectNode* Prev; std::uint64_t Key; void* Values; };
FIELD(EffectNode, Prev, 8); FIELD(EffectNode, Key, 0x10); FIELD(EffectNode, Values, 0x18);
struct EffectBucket { EffectNode* First; EffectNode* Last; };
FIELD(EffectBucket, First, 0); FIELD(EffectBucket, Last, 8);
struct EffectMap { EffectNode* Head; std::uint64_t Count; game_stl::Vector<EffectBucket> Buckets; std::uint64_t Mask; };
FIELD(EffectMap, Head, 0); FIELD(EffectMap, Buckets, 0x10); FIELD(EffectMap, Mask, 0x28);
struct EffectOwner { std::uint8_t Pad00[0x68]; EffectMap Map; };
FIELD(EffectOwner, Map, 0x68);
#undef FIELD
} // namespace

namespace leaf {
bool Add_Object_To_Grid_LA(void* self, void* object, std::int32_t x, std::int32_t y) {
    auto* grid = static_cast<Grid*>(self); auto* obj = static_cast<GridObject*>(object);
    if (!obj || x < 0 || y < 0) return false;
    auto index = static_cast<std::int32_t>(static_cast<std::uint32_t>(grid->Width) * static_cast<std::uint32_t>(y) + static_cast<std::uint32_t>(x));
    if (index >= static_cast<std::int32_t>(static_cast<std::uint32_t>(grid->Width) * static_cast<std::uint32_t>(grid->Height))) return false;
    if (!grid->Alternate) {
        GridCell* cell = grid->Cells + index;
        if (cell->Count >= static_cast<std::int32_t>(static_cast<std::uint32_t>(grid->Limit) + static_cast<std::uint32_t>(grid->Extra))) return false;
        std::int32_t count = 0;
        for (GridLink* node = cell->Sentinel.Previous; node != &cell->Sentinel; node = node->Previous) {
            // Membership points 0x18 bytes into its owning object.
            void* owner = node->Member ? static_cast<std::uint8_t*>(node->Member) - offsetof(GridObject, Membership) : nullptr;
            if (Relate_Flag_Owner_Pair_Entry(owner, obj->Owner, 0)) ++count;
        }
        if (count >= grid->Limit) return false;
    }
    if (obj->Parent) obj = obj->Parent;
    GridCoordinates* coordinates = obj->Coordinates;
    index = static_cast<std::int32_t>(static_cast<std::uint32_t>(grid->Width) * static_cast<std::uint32_t>(y) + static_cast<std::uint32_t>(x));
    if (index >= static_cast<std::int32_t>(static_cast<std::uint32_t>(grid->Width) * static_cast<std::uint32_t>(grid->Height))) return false;
    Prepend_Intrusive_Membership_BS(grid->Cells + index, obj->Membership, 1);
    auto* pair = grid->Alternate ? coordinates->Alternate : coordinates->Normal;
    pair[0] = x; pair[1] = y;
    return true;
}
REIMPL_REPLACE(0x1404fa540, leaf::Add_Object_To_Grid_LA);

void* Construct_Collision_System_LA(void* self) {
    auto* obj = static_cast<CollisionSystem*>(self);
    obj->ListenerLink = nullptr;
    Construct_AIDiagnostics_Object21(obj->Diagnostics);
    obj->Vtable=&collision_listener;
    *reinterpret_cast<const Collision_Diagnostic_Table**>(obj->Diagnostics)=&collision_diagnostics;
    Construct_Map(&obj->Map38, 0x20); Construct_Map(&obj->Map78, 0x30);
    obj->Items = {}; obj->StateD8 = 0; obj->FlagE0 = 0; obj->Mode = 1;
    return self;
}
REIMPL_REPLACE(0x1405045e0, leaf::Construct_Collision_System_LA);

void* Erase_Buffer_Map_Range_LA(void* self, void* first_ptr, void* last_ptr) {
    auto* map = static_cast<HashMap*>(self);
    auto* first = static_cast<BufferNode*>(first_ptr); auto* last = static_cast<BufferNode*>(last_ptr);
    if (first == last) return last;
    auto* buckets = reinterpret_cast<Bucket*>(map->Buckets.First);
    auto* sentinel = reinterpret_cast<BufferNode*>(map->Head);
    BufferNode* predecessor = first->Prev;
    auto erase = [map](BufferNode* node) { Release_Byte_Buffer_Node_LA_Entry(&map->Head, node); --map->Size; };
    Bucket& initial = buckets[Hash_Index(first->Key) & map->Mask];
    BufferNode* initial_first = initial.First; BufferNode* initial_last = initial.Last;
    BufferNode* next = first->Next; BufferNode* removed = first;
    erase(first);
    while (removed != initial_last) {
        if (next == last) {
            if (initial_first == first) initial.First = next;
            predecessor->Next = next; next->Prev = predecessor; return last;
        }
        removed = next; next = next->Next; erase(removed);
    }
    BufferNode* tail = predecessor;
    if (initial_first == first) { initial.First = sentinel; tail = sentinel; }
    initial.Last = tail;
    while (next != last) {
        Bucket& bucket = buckets[Hash_Index(next->Key) & map->Mask];
        BufferNode* bucket_last = bucket.Last;
        removed = next; next = next->Next; erase(removed);
        while (removed != bucket_last) {
            if (next == last) {
                bucket.First = next; predecessor->Next = next; next->Prev = predecessor; return last;
            }
            removed = next; next = next->Next; erase(removed);
        }
        bucket.First = sentinel; bucket.Last = sentinel;
    }
    predecessor->Next = next; next->Prev = predecessor;
    return last;
}
REIMPL_REPLACE(0x14050afe0, leaf::Erase_Buffer_Map_Range_LA);

void Clear_Collision_Arrays_LA(void* self) {
    auto* obj = static_cast<CollisionArrays*>(self);
    // The first two loops pass a changing, unused size to sized delete.
    for (std::uint32_t group = 0; group != 4; ++group) {
        auto& vec = obj->Pointers[group];
        for (std::uint32_t i = 0; static_cast<std::uint64_t>(i) < vec.size(); ++i) {
            if (vec.First[i]) game_stl::Game_Delete(vec.First[i], group < 2 ? (group == 0 ? reinterpret_cast<std::uint64_t>(vec.First) : i) : 0x28);
        }
        vec.Last = vec.First;
    }
    if (obj->Arrays) {
        auto* count = reinterpret_cast<std::uint64_t*>(obj->Arrays) - 1;
        std::uint64_t remaining = *count;
        auto* current = obj->Arrays + remaining;
        while (remaining) {
            --current; --remaining;
            if (current->First) {
                Destroy_Span18_Range_Entry(current->First, current->Last);
                game_stl::Free_Storage(current);
            }
        }
        game_stl::Game_Delete(count, *count * 0x18 + 8);
    }
    obj->Arrays = nullptr; obj->Cleared = 1;
}
REIMPL_REPLACE(0x14050e3b0, leaf::Clear_Collision_Arrays_LA);

std::uint8_t Save_Object_Order_LA(void* self, void* stream) {
    if (!stream) return 0;
    auto* obj = static_cast<ObjectOrder*>(self); auto* writer = static_cast<BitStreamClass*>(stream);
    if(static_cast<std::uint32_t>(obj->Count)>7 || static_cast<std::uint32_t>(obj->OtherCount)>7 ||
       obj->Name.Size>255 || obj->Kind>=8 || (obj->Mode!=0xffffffffu && obj->Mode>=8) ||
       obj->Flags>63 || obj->Owner>255)return 0;
    std::uint8_t ok = writer->Write_Bits(obj->Kind, 4) & 1;
    ok = static_cast<std::uint8_t>(ok & static_cast<std::uint8_t>(leaf_ge::Write_String_Forward(writer, *reinterpret_cast<const std::string*>(&obj->Name))));
    ok = static_cast<std::uint8_t>(ok & static_cast<std::uint8_t>(Write_Quantized_Field(writer, obj->Amount, 8)));
    ok = static_cast<std::uint8_t>(ok & static_cast<std::uint8_t>(writer->Write_Bits(obj->Mode, 4))); ok = static_cast<std::uint8_t>(ok & static_cast<std::uint8_t>(writer->Write_Bits(obj->Flags, 6)));
    ok = static_cast<std::uint8_t>(ok & static_cast<std::uint8_t>(writer->Write_Bits(obj->Owner, 8))); ok = static_cast<std::uint8_t>(ok & static_cast<std::uint8_t>(writer->Write_Bits(obj->Count, 3)));
    ok = static_cast<std::uint8_t>(ok & static_cast<std::uint8_t>(writer->Write_Bits(obj->OtherCount, 3)));
    for (std::int32_t i = 0; i < obj->Count; ++i) ok = static_cast<std::uint8_t>(ok & static_cast<std::uint8_t>(writer->Write_Bits(obj->Objects[i] ? obj->Objects[i]->Id : 0, 32)));
    for (std::int32_t i = 0; i < obj->OtherCount; ++i) ok = static_cast<std::uint8_t>(ok & static_cast<std::uint8_t>(writer->Write_Bits(obj->OtherObjects[i] ? obj->OtherObjects[i]->Id : 0, 32)));
    return ok;
}
REIMPL_REPLACE(0x140523440, leaf::Save_Object_Order_LA);

bool Prune_Coordinator_Lists_LA(void* self) {
    auto* obj = static_cast<Coordinator*>(self);
    Prune_Eleven_Lists_LA_Entry(obj->Base);
    Remove_Expired_Key_Records_KS(&obj->Map160);
    for (auto& list : obj->Lists180) Prune_Key_Record_List_JK(&list);
    Remove_Expired_Key_Records_KS(&obj->Map1f8); Prune_Key_Record_List_JK(&obj->List218);
    const auto level = static_cast<std::uint32_t>(Get_Registry_Value10());
    auto* node = reinterpret_cast<TimedNode*>(obj->Timed.Head->Next);
    while (node != reinterpret_cast<TimedNode*>(obj->Timed.Head)) {
        TimedNode* next = node->Next;
        if (node->Level < level) {
            node->Prev->Next = next; node->Next->Prev = node->Prev; --obj->Timed.Size;
            Clear_Object_Key_Record(node->Key); game_stl::Game_Delete(node, 0x40);
        }
        node = next;
    }
    Prune_Key_Record_List_JK(&obj->List250);
    for (auto& map : obj->Maps268) Remove_Expired_Key_Records_KS(&map);
    return Prune_Key_Record_List_JK(&obj->List2c8);
}
REIMPL_REPLACE(0x140527dd0, leaf::Prune_Coordinator_Lists_LA);


bool Get_Path_Direction_LA(void* self, std::uint32_t id, std::int32_t step, float* out) {
    auto* owner = static_cast<PathOwner*>(self);
    PathBucket& bucket = owner->Buckets.First[Hash_Index(id) & owner->Mask];
    PathNode* node = bucket.Last;
    bool found = node != owner->Head;
    while (found && static_cast<std::int32_t>(id) < node->Key) {
        if (node == bucket.First) { found = false; break; }
        node = node->Prev;
    }
    if (found && node->Key >= static_cast<std::int32_t>(id) && node && node != owner->Head) {
        Path* path = node->Value;
        const auto count = static_cast<std::uint32_t>(path->Points.size());
        auto index = static_cast<std::uint32_t>(step) - static_cast<std::uint32_t>(path->FirstStep);
        if (!index) index = 1;
        if (count > 1 && index < count) {
            const float y = path->Points.First[index].Y - path->Points.First[index - 1].Y;
            const float x = path->Points.First[index].X - path->Points.First[index - 1].X;
            out[1] = y; out[0] = x;
            float square = x * x + y * y;
            if (!(square > 0.0f)) return true;
            float inverse = From_Bits(0x5f375a86U - static_cast<std::uint32_t>(static_cast<std::int32_t>(Bits(square)) >> 1));
            square *= 0.5f;
            inverse *= 1.5f - (square * inverse) * inverse;
            inverse *= 1.5f - (square * inverse) * inverse;
            out[0] = x * inverse; out[1] = inverse * y; return true;
        }
    }
    auto* registry = *engine::modes::Manager_Field<RegistryOwner*,0x38>();
    auto* object = static_cast<MotionObject*>(collision::Find_Object_By_Id(registry->Registry, id));
    if (!object) return false;
    const float angle = Radians_Factor() * object->Angles.Z;
    const float sine = Sine(angle); const float cosine = Cosine(angle);
    out[1] = sine; out[0] = cosine; return true;
}
REIMPL_REPLACE(0x140538510, leaf::Get_Path_Direction_LA);

float Minimum_Matching_Value_LA(void* self, void* key) {
    auto* owner = static_cast<ValueOwner*>(self);
    if (!owner->Values || !key) return 1.0e18f; // 0x140800804, not an integer sentinel.
    auto* filter = static_cast<Filter*>(key);
    const std::uint64_t a = filter->MaskA, b = filter->MaskB;
    bool matched_b = false; float value = 1.0e18f;
    for (std::int32_t i = 0; i < Value_Count(owner->Values); ++i) {
        if (Value_Key(owner->Values, i) == key) return static_cast<float>(Entry_Value_0_At_KT_Entry(owner->Values, i));
        if (Value_Mask(owner->Values, i) & a) {
            const float candidate = static_cast<float>(Entry_Value_0_At_KT_Entry(owner->Values, i));
            if (!(candidate > value)) value = candidate;
        } else if (Value_Mask(owner->Values, i, true) & b) {
            const float candidate = static_cast<float>(Entry_Value_0_At_KT_Entry(owner->Values, i));
            if (!matched_b || !(candidate > value)) value = candidate;
            matched_b = true;
        }
    }
    for (std::int32_t i = 0; i < owner->Count; ++i) if (owner->Excluded[i].Key == key) return -1.0f;
    if ((!matched_b && (owner->MaskA & a)) || (owner->MaskB & b)) return -1.0f;
    return value;
}
REIMPL_REPLACE(0x14054dc00, leaf::Minimum_Matching_Value_LA);

void* Construct_Hint_State_LA(void* self) {
    auto* obj = static_cast<HintState*>(self); Construct_Map(&obj->Map, 0x20);
    obj->Vec40 = {}; obj->Counted58.Items = {}; obj->Counted58.Count = 0;
    obj->Counted78.Items = {}; obj->Counted78.Count = 0; obj->Counted98.Items = {}; obj->Counted98.Count = 0;
    for (auto& value : obj->EmptyB8) value = 0;
    obj->State150 = 0; obj->Tolerance = 0.1f; obj->Index = -1; obj->State160 = 0; obj->Flag164 = 0;
    return self;
}
REIMPL_REPLACE(0x1405a6740, leaf::Construct_Hint_State_LA);



float* Get_Collision_Facing_LA(void* self, float* out, void* object_ptr) {
    auto* object = static_cast<MotionObject*>(object_ptr);
    if (Find_Attached_Target_BQ(object, nullptr)) {
        auto* target = static_cast<MotionObject*>(Find_Attached_Target_BQ(object, nullptr));
        Direction_To_Euler_BV(out, &object->Position, &target->Position); return out;
    }
    auto* peer = static_cast<MotionObject*>(collision::Collision_Select_Peer(self, object));
    const std::int32_t kind = object->Type->Kind;
    if ((kind == 7 || kind == 8 || kind == 9) && kind < peer->Type->Kind) {
        float x = object->Position.X - peer->Position.X, y = object->Position.Y - peer->Position.Y;
        const float length = foundation::Square_Root(x * x + y * y);
        if (length > 0.0f) { const float inverse = 1.0f / length; x *= inverse; y = inverse * y; }
        const float angle = Radians_Factor() * object->Angles.Z;
        float sine = Sine(angle), cosine = Cosine(angle);
        const float facing_length = foundation::Square_Root(cosine * cosine + sine * sine);
        if (facing_length > 0.0f) { const float inverse = 1.0f / facing_length; sine = inverse * sine; cosine = inverse * cosine; }
        if (x * cosine + y * sine > 0.0f) {
            out[0] = object->Angles.X; out[1] = object->Angles.Y; out[2] = object->Angles.Z; return out;
        }
    }
    Direction_To_Euler_BV(out, peer ? &peer->Position : &object->Position, &object->Position);
    return out;
}
REIMPL_REPLACE(0x1405c74b0, leaf::Get_Collision_Facing_LA);

void Advance_Velocity_LA(void* self, float target, float* residual) {
    auto* owner = static_cast<MotionOwner*>(self); MotionState* state = owner->Object->Motion;
    float speed = foundation::Square_Root((state->Velocity.X * state->Velocity.X + state->Velocity.Y * state->Velocity.Y) + state->Velocity.Z * state->Velocity.Z);
    const float delta = target - speed, available = *residual;
    if (available > std::fabs(delta)) {
        speed += delta;
        *residual = *residual - static_cast<float>(foundation::Absolute(static_cast<double>(delta)));
    } else {
        *residual = 0;
        if (0.0f > delta) speed -= available; else speed += available;
    }
    const float pitch = -owner->Object->Angles.Y * Radians_Factor();
    const float pitch_cosine = Cosine(pitch);
    const float yaw = Radians_Factor() * owner->Object->Angles.Z;
    const float yaw_sine = Sine(yaw); const float yaw_cosine = Cosine(yaw);
    const float y = yaw_sine * pitch_cosine, x = yaw_cosine * pitch_cosine;
    const float pitch_sine = Sine(pitch);
    state->Velocity.Y = y * speed; state->Velocity.X = x * speed; state->Velocity.Z = pitch_sine * speed;
}
REIMPL_REPLACE(0x1405c9360, leaf::Advance_Velocity_LA);

void Advance_Pitch_Yaw_LA(void* self, float delta, float* residual) {
    auto* owner = static_cast<MotionOwner*>(self);
    delta = Wrap_Degrees_180(delta);
    MotionObject* object = owner->Object;
    float pitch = -object->Type->PitchLimit;
    // minss returns the second operand for unordered inputs.
    if (!(pitch > delta)) pitch = object->Type->PitchLimit < delta ? object->Type->PitchLimit : delta;
    pitch = -pitch;
    float angles[] = {object->Angles.X, object->Angles.Y, object->Angles.Z};
    const float turn_time = Scaled_Field_38C_By_Mode(object->Type);
    float current = Wrap_Degrees_180(angles[0]);
    const float difference = Wrap_Degrees_180(pitch - current);
    const float turn_rate = Scale_By_Mode_Table_KT_Entry(owner->Object->Type);
    const float step = turn_rate * (*residual / turn_time);
    const float limited = 0.0f > step ? 0.0f : (180.0f < step ? 180.0f : step);
    if (limited >= std::fabs(difference)) current += difference;
    else if (difference > 0.0f) current += limited;
    else if (0.0f > difference) current -= limited;
    if (current != 0.0f && ((0.0f > pitch ? -1.0f : 1.0f) != (0.0f > current ? -1.0f : 1.0f))) {
        *residual = 0;
    } else {
        const float available = *residual;
        if (!(available >= std::fabs(delta))) {
            *residual = 0;
            if (delta > 0.0f) angles[2] += available; else angles[2] -= available;
        } else {
            angles[2] += delta;
            *residual = *residual - static_cast<float>(foundation::Absolute(static_cast<double>(delta)));
        }
    }
    angles[0] = Wrap_Degrees_To_0_360(current); angles[2] = Wrap_Degrees_To_0_360(angles[2]);
    Set_Object_Position_Pair(owner->Object, angles);
}
REIMPL_REPLACE(0x1405c95a0, leaf::Advance_Pitch_Yaw_LA);

bool Get_Steering_Point_LA(void* self, void* target_ptr, const float* position, const float* direction, bool use_path, float distance, float* out) {
    if (!target_ptr) return false;
    auto* owner = static_cast<MotionOwner*>(self); auto* target = static_cast<MotionObject*>(target_ptr);
    float delta[] = {direction[0], direction[1], direction[2]};
    MotionState* state = target->Motion;
    auto* ticket = use_path ? static_cast<Ticket*>(collision::Collision_Last_Ticket(state)) : nullptr;
    if (ticket) {
        Get_Path_Segment_Delta(ticket, ticket->Index, delta); Normalize_Vector3_Fast_BP(delta);
        if (!owner->Object->Parent && ticket->Index == static_cast<std::int32_t>(ticket->Path.size()) - 2) {
            if (Copy_Next_Path_Point_LA_Entry(ticket, out)) return true;
        } else {
            const float scale = ((360.0f / Scaled_Field_38C_By_Mode(owner->Object->Type)) * distance) / (2.0f * 3.1415927410125732421875f);
            const float x = delta[0], negative_y = -delta[1];
            delta[0] *= scale; delta[1] *= scale; delta[2] *= scale;
            const float sideways = state->Sideways;
            delta[1] += x * sideways; delta[2] += sideways * 0.0f; delta[0] += negative_y * sideways;
        }
    } else {
        Normalize_Vector3_Fast_BP(delta);
        float scale;
        if (owner->Object->Parent) scale = ((360.0f / Scaled_Field_38C_By_Mode(owner->Object->Type)) * distance) / (2.0f * 3.1415927410125732421875f);
        else { scale = distance * 1.1f; scale = scale > 5.0f ? scale : 5.0f; }
        delta[0] *= scale; delta[1] *= scale; delta[2] *= scale;
    }
    const float z = delta[2] + position[2], y = delta[1] + position[1], x = delta[0] + position[0];
    out[2] = z; out[1] = y; out[0] = x; return true;
}
REIMPL_REPLACE(0x1405ca860, leaf::Get_Steering_Point_LA);

bool Is_Point_Within_Facing_LA(void* /*self*/, const float* point, const float* origin, const float* angles, float yaw_limit, float pitch_limit, float range_squared, float* yaw, float* pitch) {
    const float z = point[2] - origin[2], y = point[1] - origin[1], x = point[0] - origin[0];
    if ((x * x + y * y) + z * z > range_squared) return false;
    float matrix[12] = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0};
    Rotate_Matrix_Y_BT(matrix, -(Radians_Factor() * angles[1]));
    Rotate_Matrix_Z_BP(matrix, -(Radians_Factor() * angles[2]));
    float zero[3] = {};
    float local[3] = {
        ((matrix[0] * x + matrix[1] * y) + matrix[2] * z) + matrix[3],
        ((matrix[4] * x + matrix[5] * y) + matrix[6] * z) + matrix[7],
        ((matrix[8] * x + matrix[9] * y) + matrix[10] * z) + matrix[11]};
    float facing[3]; Direction_To_Euler_BV(facing, zero, local);
    *yaw = Wrap_Degrees_180(facing[2]);
    if (std::fabs(*yaw) > yaw_limit) return false;
    *pitch = Wrap_Degrees_180(facing[1]);
    return !(std::fabs(*pitch) > pitch_limit);
}
REIMPL_REPLACE(0x1405cb1f0, leaf::Is_Point_Within_Facing_LA);

void Destroy_Seven_Strings_LA(void* self) {
    auto* obj = static_cast<SevenStrings*>(self);
    game_stl::Tidy(&obj->Last);
    for (std::size_t i = 6; i != 0; --i) game_stl::Tidy(&obj->Names[i - 1]);
}
REIMPL_REPLACE(0x1405ec090, leaf::Destroy_Seven_Strings_LA);

double Average_Effect_Values_LA(void* key, void* owner_ptr, std::uint64_t id) {
    auto* map = owner_ptr ? &static_cast<EffectOwner*>(owner_ptr)->Map : engine::ai::Contrast_Field<EffectMap,0x140b396b8>();
    EffectBucket& bucket = map->Buckets.First[Hash_Index(static_cast<std::uint32_t>(id)) & map->Mask];
    EffectNode* node = bucket.Last;
    if (node == map->Head) return 0;
    while (id < node->Key) {
        if (node == bucket.First) return 0;
        node = node->Prev;
    }
    if (node->Key < id || !node || node == map->Head) return 0;
    void* values = node->Values; double total = 0;
    bool matched = false; std::int32_t count = 0;
    for (std::int32_t i = 0; i < Value_Count(values); ++i) {
        if (Value_Key(values, i) == key) return Entry_Value_0_At_KT_Entry(values, i);
        if (static_cast<Filter*>(key)->MaskA & Value_Mask(values, i)) {
            matched = true;
            const double value = Entry_Value_0_At_KT_Entry(values, i);
            if (value != 1.0) { total += Entry_Value_0_At_KT_Entry(values, i); ++count; }
        }
    }
    if (count) return total / static_cast<double>(count);
    return matched ? 1.0 : 0.0;
}
REIMPL_REPLACE(0x1405f1f90, leaf::Average_Effect_Values_LA);
} // namespace leaf
