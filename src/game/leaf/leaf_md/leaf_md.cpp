#include "game/ai/planet_target.hpp"
#include <stdexcept>
#include "game/config/game_constants.hpp"
#include "game/leaf/leaf_pi/leaf_api_pi.hpp"
#include "game/story/dialog_runtime.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/string_case.hpp"
#include "game/foundation/math_runtime.hpp"
// Original names unknown except PlanetReachabilityClass (RTTI 0x1408b4720).
#include "core/hook.hpp"
#include "game/leaf/leaf_md/leaf_api_md.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/static_templates.hpp"
#include "game/anim/animation_bits.hpp"
#include "game/chunk/chunk_writer.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_cd/leaf_api_cd.hpp"
#include "game/leaf/leaf_cp/leaf_api_cp.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_kp/leaf_api_kp.hpp"
#include "game/leaf/leaf_ks/leaf_api_ks.hpp"
#include "game/leaf/leaf_kt/leaf_api_kt.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_ky/leaf_api_ky.hpp"
#include "game/leaf/leaf_la/leaf_api_la.hpp"
#include <intrin.h>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace {
#define FIELD(T, F, O) static_assert(offsetof(T, F) == O)
// List/hash layouts established by the rehash and constructor instructions.
struct Node { Node* Next; Node* Prev; union { std::uint64_t Key; struct { std::uint32_t Dword; std::uint8_t Flag; std::uint8_t Padding[3]; } Value; }; };
FIELD(Node, Value.Dword, 0x10); FIELD(Node, Value.Flag, 0x14); FIELD(Node, Next, 0); FIELD(Node, Prev, 8); FIELD(Node, Key, 0x10);
static_assert(sizeof(Node) == 0x18);
struct Bucket { Node* First; Node* Last; };
FIELD(Bucket, First, 0); FIELD(Bucket, Last, 8);
struct Hash { std::uint8_t Tag; std::uint8_t Pad[3]; float Load; Node* Head; std::uint64_t Size; game_stl::Vector<Bucket> Buckets; std::uint64_t Mask; std::uint64_t Count; };
FIELD(Hash, Tag, 0); FIELD(Hash, Load, 4); FIELD(Hash, Head, 8); FIELD(Hash, Size, 0x10); FIELD(Hash, Buckets, 0x18); FIELD(Hash, Mask, 0x30); FIELD(Hash, Count, 0x38);
static_assert(sizeof(Hash) == 0x40);
struct IdObject { std::uint8_t Pad[0x50]; std::int32_t Id; };
FIELD(IdObject, Id, 0x50);
void Splice(Node* node, Node* next, Node* position) {
    Node* previous = node->Prev;
    previous->Next = next;
    Node* last = next->Prev;
    last->Next = position;
    Node* before = position->Prev;
    before->Next = node;
    position->Prev = last;
    next->Prev = previous;
    node->Prev = before;
}
template<int Kind> void Rehash(Hash* map, std::uint64_t requested) {
    if (requested > (std::uint64_t{1} << 59)) throw std::length_error("Hash bucket count exceeded");
    Node* head = map->Head;
    unsigned long bit = 0;
    _BitScanReverse64(&bit, (requested - 1) | 1);
    const auto count = std::uint64_t{1} << ((bit + 1) & 63);
    leaf::Assign_Qword_Storage_KO(&map->Buckets, count * 2, reinterpret_cast<std::uint64_t>(head));
    if constexpr (Kind == 0) { map->Count = count; map->Mask = count - 1; }
    else { map->Mask = count - 1; map->Count = count; }
    for (Node* node = map->Head->Next; node != head;) {
        Node* next = node->Next;
        std::uint64_t hash;
        if constexpr (Kind == 0) {
            // Recovered anonymous helper; see the export requested in REPORT.txt.
            hash = static_cast<std::uint64_t>(leaf::Hash_String_To_Seed_MD_Entry(map, &node->Key));
        } else if constexpr (Kind == 1) {
            hash = 0xcbf29ce484222325ULL;
            const auto* bytes = reinterpret_cast<const std::uint8_t*>(&node->Key);
            for (unsigned i = 0; i != 8; ++i) hash = (hash ^ bytes[i]) * 0x100000001b3ULL;
        } else {
            hash = static_cast<std::uint64_t>(static_cast<std::int64_t>(reinterpret_cast<IdObject*>(node->Key)->Id)) ^ 0xdeadbeefULL;
        }
        Bucket& bucket = map->Buckets.First[hash & map->Mask];
        if (bucket.First == head) { bucket.First = node; bucket.Last = node; }
        else {
            Node* position = bucket.Last;
            auto before = [](Node* a, Node* b) {
                if constexpr (Kind == 0) return a->Key < b->Key;
                else if constexpr (Kind == 1) return a->Key != b->Key;
                else return reinterpret_cast<IdObject*>(a->Key)->Id < reinterpret_cast<IdObject*>(b->Key)->Id;
            };
            if (!before(node, position)) {
                position = position->Next;
                if (position != node) Splice(node, next, position);
                bucket.Last = node;
            } else {
                while (bucket.First != position) { position = position->Prev; if (!before(node, position)) break; }
                // The original tests the bucket boundary before comparing its key.
                if (bucket.First == position && before(node, position)) { Splice(node, next, position); bucket.First = node; }
                else Splice(node, next, position->Next);
            }
        }
        node = next;
    }
}
void Construct_Hash(Hash* h, std::uint64_t node_size) {
    h->Tag = 0; h->Load = 0; h->Head = nullptr; h->Size = 0;
    auto* head = static_cast<Node*>(game_stl::Game_New(node_size));
    head->Next = head; head->Prev = head; h->Head = head;
    h->Buckets.First = nullptr; h->Buckets.Last = nullptr; h->Buckets.End = nullptr;
    h->Mask = 7; h->Count = 8; h->Load = 1.0f;
    leaf::Assign_Qword_Storage_KO(&h->Buckets, 16, reinterpret_cast<std::uint64_t>(h->Head));
}
// Tree node: MSVC links +0/+8/+0x10, color/nil +0x18/+0x19.
struct TreeNode { TreeNode* Left; TreeNode* Parent; TreeNode* Right; std::uint8_t Color; std::uint8_t Nil; std::uint8_t Pad[6]; std::uint64_t Key; game_stl::String* Text; };
FIELD(TreeNode, Left, 0); FIELD(TreeNode, Parent, 8); FIELD(TreeNode, Right, 0x10); FIELD(TreeNode, Color, 0x18); FIELD(TreeNode, Nil, 0x19); FIELD(TreeNode, Text, 0x28);
struct Tree { TreeNode* Head; std::uint64_t Size; };
FIELD(Tree, Head, 0); FIELD(Tree, Size, 8);
struct NameOwner { std::uint8_t Flag; std::uint8_t Pad[7]; game_stl::String Name; Hash Map; game_stl::Vector<void*> Items; Tree Names; };
FIELD(NameOwner, Flag, 0); FIELD(NameOwner, Name, 8); FIELD(NameOwner, Map, 0x28); FIELD(NameOwner, Items, 0x68); FIELD(NameOwner, Names, 0x80);
struct Composite { game_stl::String Name; std::uint32_t Enabled; std::uint8_t Pad24[4]; Hash First; std::uint64_t Pair[2]; Hash Second; Hash Third; std::uint64_t EmptyContainers[30]; };
FIELD(Composite, Name, 0); FIELD(Composite, Enabled, 0x20); FIELD(Composite, First, 0x28); FIELD(Composite, Pair, 0x68); FIELD(Composite, Second, 0x78); FIELD(Composite, Third, 0xb8); FIELD(Composite, EmptyContainers, 0xf8);
// PlanetReachabilityClass: vectors through +0x118, eleven AnimationBits at +0x120.
struct Reachability { void* Vtable; std::uint32_t References; std::uint8_t Pad0c[4]; void* Owner; std::uint64_t EmptyVectors[33]; AnimationBits Bits[11]; void* Context; std::uint64_t InvalidPairs[5]; std::int32_t InvalidIndex; std::uint16_t Flags; std::uint8_t Flag; };
FIELD(Reachability, Vtable, 0); FIELD(Reachability, References, 8); FIELD(Reachability, Owner, 0x10); FIELD(Reachability, EmptyVectors, 0x18); FIELD(Reachability, Bits, 0x120); FIELD(Reachability, Context, 0x1d0); FIELD(Reachability, InvalidPairs, 0x1d8); FIELD(Reachability, InvalidIndex, 0x200); FIELD(Reachability, Flags, 0x204); FIELD(Reachability, Flag, 0x206);
struct World { std::uint8_t Pad[0x18]; void* Query; };
FIELD(World, Query, 0x18);
struct NamedType { std::uint8_t Pad[0xf8]; game_stl::String Name; };
FIELD(NamedType, Name, 0xf8);
struct Exclusions { std::uint8_t Pad[0xf0]; game_stl::Vector<std::int32_t> First; std::uint8_t Pad108[0x10]; game_stl::Vector<std::int32_t> Second; };
FIELD(Exclusions, First, 0xf0); FIELD(Exclusions, Second, 0x118);
// Game object fields used by the two radius queries and entry placement.
struct Object { std::uint8_t Pad[0x50]; std::int32_t Id; std::uint8_t Pad54[4]; std::int32_t OwnerId; std::uint8_t Pad5c[0x1c]; float Position[3]; float Rotation[3]; std::uint8_t Pad90[0x70]; Exclusions* Lists; std::uint8_t Pad108[0x190]; NamedType* Type; void* Active; std::uint8_t Pad2a8[0xf8]; std::uint8_t Flags; std::uint8_t Pad3a1[6]; std::uint8_t Disabled; };
FIELD(Object, Id, 0x50); FIELD(Object, OwnerId, 0x58); FIELD(Object, Position, 0x78); FIELD(Object, Rotation, 0x84); FIELD(Object, Lists, 0x100); FIELD(Object, Type, 0x298); FIELD(Object, Active, 0x2a0); FIELD(Object, Flags, 0x3a0); FIELD(Object, Disabled, 0x3a7);
struct ObjectArray { void* Vtable; Object** Data; std::int32_t Count; std::uint32_t CapacityFlags; };
FIELD(ObjectArray, Data, 8); FIELD(ObjectArray, Count, 0x10); FIELD(ObjectArray, CapacityFlags, 0x14);
struct EntryPlacement { std::uint8_t Pad[0x178]; float Near; float Far; float Position[3]; float Endpoint[3]; float Direction[3]; };
FIELD(EntryPlacement, Near, 0x178); FIELD(EntryPlacement, Far, 0x17c); FIELD(EntryPlacement, Position, 0x180); FIELD(EntryPlacement, Endpoint, 0x18c); FIELD(EntryPlacement, Direction, 0x198);
struct Path { std::uint8_t Pad[0x18]; game_stl::Vector<std::uint8_t> Entries; std::uint8_t Pad30[0x18]; std::int32_t Kind; };
FIELD(Path, Entries, 0x18); FIELD(Path, Kind, 0x48);
struct PathResource { std::uint8_t Pad[0x1f0]; void* Sampler; };
FIELD(PathResource, Sampler, 0x1f0);
struct PathObject { std::uint8_t Pad[0xa8]; PathResource* Resource; };
FIELD(PathObject, Resource, 0xa8);
struct PathOwner { std::uint8_t Pad[0x28]; PathObject* Object; };
FIELD(PathOwner, Object, 0x28);
struct Weighted { std::uint64_t Key; double Distance; std::uint64_t Unused; };
FIELD(Weighted, Key, 0); FIELD(Weighted, Distance, 8); static_assert(sizeof(Weighted) == 0x18);
struct SavedIdentity { std::uint8_t Pad[0x11c]; std::uint32_t Id; };
FIELD(SavedIdentity, Id, 0x11c);
struct SavedNode { SavedNode* Next; SavedNode* Prev; SavedIdentity* Identity; std::uint64_t Value; };
FIELD(SavedNode, Prev, 8); FIELD(SavedNode, Next, 0); FIELD(SavedNode, Identity, 0x10); FIELD(SavedNode, Value, 0x18);
struct SavedOwner { std::uint8_t Pad[0x10]; SavedNode* Head; std::uint32_t Count; };
FIELD(SavedOwner, Head, 0x10); FIELD(SavedOwner, Count, 0x18);
struct Spatial { game_stl::Vector<void*> Items; void* Tree; std::uint32_t Field20; std::uint32_t Field24; std::uint32_t Field28; };
FIELD(Spatial, Items, 0); FIELD(Spatial, Tree, 0x18); FIELD(Spatial, Field20, 0x20); FIELD(Spatial, Field24, 0x24); FIELD(Spatial, Field28, 0x28);
struct Record112 { std::uint8_t Data[0x70]; }; static_assert(sizeof(Record112) == 0x70);
#undef FIELD
} // namespace

namespace leaf {
void Rehash_String_Seed_MD(void* self, std::uint64_t count) { Rehash<0>(static_cast<Hash*>(self), count); }
REIMPL_REPLACE(0x140483470, leaf::Rehash_String_Seed_MD);
void Rehash_Qword_MD(void* self, std::uint64_t count) { Rehash<1>(static_cast<Hash*>(self), count); }
REIMPL_REPLACE(0x1404989b0, leaf::Rehash_Qword_MD);
void Rehash_Object_Id_MD(void* self, std::uint64_t count) { Rehash<2>(static_cast<Hash*>(self), count); }
REIMPL_REPLACE(0x1404d6680, leaf::Rehash_Object_Id_MD);

void* Construct_Composite_MD(void* self, const void* source) {
 auto* object=static_cast<Composite*>(self);
 game_stl::Construct_Empty(&object->Name);object->Enabled=1;
 object->First={};object->Second={};object->Third={};object->Pair[0]=object->Pair[1]=0;
 for(auto& value:object->EmptyContainers)value=0;
 try{
  Copy_String_Construct(&object->Name,source);
  Construct_Hash(&object->First,0x20);
  Construct_Hash(&object->Second,0x20);
  Construct_Hash(&object->Third,0x18);
 }catch(...){Destroy_Container_Owner_PI(self);throw;}
 return self;
}
REIMPL_REPLACE(0x1406709a0, leaf::Construct_Composite_MD);

void* Construct_Name_Owner_MD(void* self) {
    auto* object = static_cast<NameOwner*>(self);
    object->Name.Capacity = 15;
    object->Name.Pointer = nullptr; object->Name.Size = 0;
    Construct_Hash(&object->Map, 0x20);
    object->Items.First = nullptr; object->Items.Last = nullptr; object->Items.End = nullptr;
    object->Names.Head = nullptr; object->Names.Size = 0;
    auto* head = static_cast<TreeNode*>(game_stl::Game_New(0x50));
    head->Left = head; head->Parent = head; head->Right = head;
    head->Color = 1; head->Nil = 1; object->Names.Head = head;
    object->Flag = 0; object->Name.Size = 0;
    if (object->Name.Capacity >= 16) object->Name.Pointer[0] = 0;
    else object->Name.Buffer[0] = 0;
    statics::Erase_Tree<0x14001ec10, 0x20, 0x50>(&object->Names, &object->Names, reinterpret_cast<statics::TreeNodeLayout*>(head->Parent));
    head->Parent = head; head->Left = head; head->Right = head; object->Names.Size = 0;
    // Newly allocated map is empty; its Size remains zero after tree erasure.
    object->Items.Last = object->Items.First;
    return self;
}
REIMPL_REPLACE(0x14048b300, leaf::Construct_Name_Owner_MD);

void* Construct_Planet_Reachability_MD(void* self, void* owner, void* context) {
    auto* object = static_cast<Reachability*>(self);
    object->References = 0;
    engine::ai::Install_Planet_Reachability_Table(self);
    object->Owner = owner;
    for (auto& value : object->EmptyVectors) value = 0;
    for (auto& bits : object->Bits) construct_animation_bits(&bits, 0);
    object->Context = context; object->Flags = 0; object->Flag = 0;
    for (auto& value : object->InvalidPairs) value = ~std::uint64_t{0};
    object->InvalidIndex = -1;
    float origin[3] = {0, 0, 0};
    auto* world = static_cast<World*>(Find_Child_By_Id(engine::modes::Manager_Field<void,0x0>(), 0));
    auto* results = static_cast<ObjectArray*>(Filter_Objects_KX(world->Query, 3, -1, -1, origin, 0, 0x7fffffff, -1));
    const std::int32_t count = results->Count;
    for (auto& bits : object->Bits) resize_animation_bits(&bits, count);
    return self;
}
REIMPL_REPLACE(0x140663530, leaf::Construct_Planet_Reachability_MD);

float* Path_Lateral_Correction_MD(void* self, float* out, void* path_pointer, std::uint32_t index, const float* point) {
    auto* path = static_cast<Path*>(path_pointer);
    if (!path) { out[0] = 0; out[1] = 0; out[2] = 0; return out; }
    auto* entry = static_cast<float*>(Get_Entry_Clamped(&path->Entries, index));
    const float y = entry[1], x = entry[0];
    float delta[3]; /* XYZ output; this routine uses only XY. */
    if (Get_Path_Segment_Delta(path, index, delta)) {
        float dx = delta[0], dy = delta[1];
        const float length = foundation::Square_Root(dy * dy + dx * dx);
        if (static_cast<double>(length) > 0) { const float inverse = 1.0f / length; dx *= inverse; dy *= inverse; }
        const float lateral = (-dy) * (point[0] - x) + dx * (point[1] - y);
        float target = 0;
        if (path->Kind == 1) {
            auto* object = static_cast<PathOwner*>(self)->Object;
            if (!object->Resource) goto zero;
            if (object->Resource->Sampler) {
                float distance = Path_Length_Before_CD(&path->Entries, index);
                float start[2];
                Copy_Record52_Head_MD_Entry(&path->Entries, start, index);
                distance = distance + (dx * (point[0] - start[0]) + dy * (point[1] - start[1]));
                float sample[28];
                target = Sample_Combined_Path_KY(object->Resource->Sampler, sample, object, distance)[1];
            }
        }
        const float error = target - lateral;
        const float magnitude = static_cast<float>(foundation::Absolute(static_cast<double>(error)));
        float threshold = *engine::config::Game_Constants_Field<float,0x14cc>();
        if (magnitude > threshold) {
            if (!(0 > error)) threshold = -threshold;
            const float scale = (threshold + error) / *engine::config::Game_Constants_Field<float,0x14d0>();
            out[1] = dx * scale; out[0] = -dy * scale; out[2] = 0; return out;
        }
    }
zero:
    out[0] = 0; out[1] = 0; out[2] = 0; return out;
}
REIMPL_REPLACE(0x14042d440, leaf::Path_Lateral_Correction_MD);

void Select_Weighted_Record_MD(void* self, float scale, void* key, void* vector_pointer, std::uint32_t* selected) {
    auto* owner = static_cast<IdObject*>(self);
    auto* records = static_cast<game_stl::Vector<Weighted>*>(vector_pointer);
    double best = 0;
    if ((records->Last - records->First) != 0) {
        std::uint32_t i = 0;
        do {
            const auto& record = records->First[i];
            if (record.Key && !(0.0 >= record.Distance)) {
                const double distance = record.Distance;
                double weight = Average_Effect_Values_LA(key, nullptr, record.Key);
                if (owner->Id != -1) weight *= Nested_Type_Weight_KT(key, owner->Id);
                if (!(0.0 >= weight)) {
                    const double scaled = static_cast<double>(scale) * weight;
                    const double denominator = distance > scaled ? distance : scaled;
                    const double ratio = (distance - scaled) / denominator;
                    double score = ratio * (-ratio) + 1.0;
                    if (!(score > 0.0)) score = 0.0;
                    score *= weight;
                    if (score > best) { best = score; *selected = i; }
                }
            }
            ++i;
        } while (static_cast<std::uint64_t>(i) < static_cast<std::uint64_t>(records->Last - records->First));
    }
}
REIMPL_REPLACE(0x14060c200, leaf::Select_Weighted_Record_MD);

void Set_Attacker_Entry_MD(void* self, void* entry_pointer) {
    auto* object = static_cast<EntryPlacement*>(self);
    auto* entry = static_cast<Object*>(entry_pointer);
    if (!entry) {
        float origin[3] = {0, 0, 0};
        auto* world = *engine::modes::Manager_Field<World*,0x38>();
        auto* results = static_cast<ObjectArray*>(Filter_Objects_KX(world->Query, 0x11, -1, -1, origin, 0, 0x7fffffff, -1));
        const std::int32_t count = results->Count;
        for (std::int32_t i = 0; i < count; ++i) {
            entry = results->Data[i];
            if (foundation::Compare_Case_Insensitive(entry->Type->Name.c_str(), "ATTACKER ENTRY POSITION") == 0) goto found;
        }
        return;
    }
found:
    object->Position[0] = entry->Position[0]; object->Position[1] = entry->Position[1]; object->Position[2] = entry->Position[2];
    const float pitch = entry->Rotation[1], yaw = entry->Rotation[2];
    object->Direction[0] = -1; object->Direction[1] = 0; object->Direction[2] = 0;
    Rotate_Float_Pair_By_Angle_Approx_MD_Entry(object->Direction, ((3.1415927410125732f * 2.0f) / 360.0f) * pitch);
    // .rdata pi=0x1408007dc, 2=0x1408007d4, 360=0x1408007f4.
    Rotate_Vec2_By_Angle_KS_Entry(object->Direction, ((3.1415927410125732f * 2.0f) / 360.0f) * yaw);
    object->Endpoint[0] = object->Direction[0]; object->Endpoint[1] = object->Direction[1]; object->Endpoint[2] = object->Direction[2];
    const float distance = object->Far + object->Near;
    const float x = distance * object->Endpoint[0], y = distance * object->Endpoint[1];
    object->Endpoint[0] = x; object->Endpoint[2] = distance * object->Endpoint[2]; object->Endpoint[1] = y;
    object->Endpoint[2] = object->Endpoint[2] + object->Position[2];
    object->Endpoint[1] = y + object->Position[1]; object->Endpoint[0] = x + object->Position[0];
}
REIMPL_REPLACE(0x1404ab550, leaf::Set_Attacker_Entry_MD);

namespace {
bool Collect_Nearby(void* self, Object* source, float radius, ObjectArray* output, bool second) {
    if (!source || 0.0f > radius) return false;
    if (radius == 0.0f) return true;
    Exclusions* lists = source->Lists;
    if (!lists) return false;
    float point[3] = {source->Position[0], source->Position[1], source->Position[2]};
    auto* results = static_cast<ObjectArray*>(Filter_Objects_KX((*engine::modes::Manager_Field<World*,0x38>())->Query, 2, -1, source->OwnerId, point, radius, 0x7fffffff, -1));
    if (!results) return false;
    for (std::int32_t i = 0; i < results->Count; ++i) {
        Object* candidate = results->Data[i];
        if (!candidate || !Relate_Related_Owner_Pair_Entry(candidate, static_cast<std::uint32_t>(source->OwnerId), 0)) continue;
        if (!leaf_h::Test_Object_Against_Owner(static_cast<leaf_h::PairFieldsOwner*>(self), candidate)) continue;
        if (!candidate->Active || (candidate->Flags & 0xc2) || candidate->Disabled) continue;
        auto& excluded = second ? lists->Second : lists->First;
        auto* p = excluded.First;
        for (; p != excluded.Last; ++p) if (*p == candidate->Id) break;
        if (p != excluded.Last) continue;
        std::int32_t capacity = static_cast<std::int32_t>(output->CapacityFlags << 1) >> 1;
        std::int32_t count = output->Count;
        if (capacity <= count) {
            std::int32_t extra = capacity / 10;
            if (extra < 10) extra = 10;
            Resize_Pointer_Vector_BV(output, static_cast<std::uint32_t>(capacity + extra), 0, 1);
            count = output->Count;
        }
        output->Data[count] = candidate; ++output->Count;
    }
    return true;
}
}
bool Collect_Unlisted_First_MD(void* self, void* source, float radius, void* output) { return Collect_Nearby(self, static_cast<Object*>(source), radius, static_cast<ObjectArray*>(output), false); }
REIMPL_REPLACE(0x1406fed40, leaf::Collect_Unlisted_First_MD);
bool Collect_Unlisted_Second_MD(void* self, void* source, float radius, void* output) { return Collect_Nearby(self, static_cast<Object*>(source), radius, static_cast<ObjectArray*>(output), true); }
REIMPL_REPLACE(0x140711eb0, leaf::Collect_Unlisted_Second_MD);

std::uint32_t Save_Global_Records_MD(void* writer_pointer) {
    auto* w = static_cast<ChunkWriterClass*>(writer_pointer);
    std::int32_t count = engine::story::Dialog_Records_State().Count;
    std::uint32_t ok = static_cast<std::uint8_t>(w->Begin_Chunk(1)) & 1;
    ok &= static_cast<std::uint32_t>(w->Begin_Micro_Chunk(3)); ok &= static_cast<std::uint32_t>(w->Write(&count, 4, nullptr)); ok &= static_cast<std::uint32_t>(w->End_Micro_Chunk());
    TreeNode* node = (*engine::story::Dialog_Cache_As<TreeNode*>())->Left;
    while (node != *engine::story::Dialog_Cache_As<TreeNode*>()) {
        ok &= static_cast<std::uint32_t>(w->Begin_Micro_Chunk(0)); ok &= static_cast<std::uint32_t>(w->Write_String(node->Text->c_str(), nullptr)); ok &= static_cast<std::uint32_t>(w->End_Micro_Chunk());
        if (!node->Right->Nil) { node = node->Right; while (!node->Left->Nil) node = node->Left; }
        else { auto* parent = node->Parent; while (!parent->Nil && node == parent->Right) { node = parent; parent = parent->Parent; } node = parent; }
    }
    ok &= static_cast<std::uint32_t>(w->Begin_Micro_Chunk(11)); ok &= static_cast<std::uint32_t>(w->Write(&engine::story::Story_Summary_Frame(), 4, nullptr)); ok &= static_cast<std::uint32_t>(w->End_Micro_Chunk()); ok &= static_cast<std::uint32_t>(w->End_Chunk());
    for (std::int32_t i = 0; i < engine::story::Dialog_Records_State().Count; ++i) {
        ok &= static_cast<std::uint32_t>(w->Begin_Chunk(2));
        ok &= static_cast<std::uint32_t>(Write_Micro_Record_Text_MD_Entry(reinterpret_cast<Record112*>(engine::story::Dialog_Records_State().Data) + i, w));
        ok &= static_cast<std::uint32_t>(w->End_Chunk());
    }
    return ok;
}
REIMPL_REPLACE(0x14047f3f0, leaf::Save_Global_Records_MD);

std::uint32_t Save_Identity_List_MD(void* self, void* writer_pointer) {
    auto* object = static_cast<SavedOwner*>(self); auto* w = static_cast<ChunkWriterClass*>(writer_pointer);
    std::uint32_t count = object->Count; SavedNode* node = object->Head->Next;
    std::uint32_t ok = static_cast<std::uint8_t>(w->Begin_Chunk(6)) & 1;
    ok &= static_cast<std::uint32_t>(w->Begin_Micro_Chunk(10)); ok &= static_cast<std::uint32_t>(w->Write(&count, 4, nullptr)); ok &= static_cast<std::uint32_t>(w->End_Micro_Chunk());
    while (node != object->Head) {
        std::uint32_t id = node->Identity ? node->Identity->Id : 0;
        ok &= static_cast<std::uint32_t>(w->Begin_Micro_Chunk(7)); ok &= static_cast<std::uint32_t>(w->Write(&id, 4, nullptr)); ok &= static_cast<std::uint32_t>(w->End_Micro_Chunk());
        if (node->Value) {
            ok &= static_cast<std::uint32_t>(w->Begin_Micro_Chunk(9));
            const std::uint8_t written = static_cast<std::uint8_t>(w->Write(&node->Value, 8, nullptr)) & 1;
            ok &= static_cast<std::uint32_t>(static_cast<std::uint8_t>(w->End_Micro_Chunk()) & written);
        }
        node = node->Next;
    }
    ok &= static_cast<std::uint32_t>(w->End_Chunk());
    for (node = object->Head->Next; node != object->Head; node = node->Next) {
        if (!Is_Registered_Key_KP(node->Value)) {
            ok &= static_cast<std::uint32_t>(w->Begin_Chunk(8)); ok &= static_cast<std::uint32_t>(Write_Saved_Record_Chunk_MD_Entry(node->Value, w)); ok &= static_cast<std::uint32_t>(w->End_Chunk());
        }
    }
    return ok;
}
REIMPL_REPLACE(0x1404e69a0, leaf::Save_Identity_List_MD);

bool Save_Spatial_Owner_MD(void* self, void* writer_pointer) {
    auto* object = static_cast<Spatial*>(self); auto* w = static_cast<ChunkWriterClass*>(writer_pointer);
    std::uint32_t ok = static_cast<std::uint8_t>(w->Begin_Chunk(0)) & 1;
    ok &= static_cast<std::uint32_t>(w->Begin_Micro_Chunk(0)); ok &= static_cast<std::uint32_t>(w->Write(&object->Field24, 4, nullptr)); ok &= static_cast<std::uint32_t>(w->End_Micro_Chunk());
    ok &= static_cast<std::uint32_t>(w->Begin_Micro_Chunk(1)); ok &= static_cast<std::uint32_t>(w->Write(&object->Field28, 4, nullptr)); ok &= static_cast<std::uint32_t>(w->End_Micro_Chunk());
    ok &= static_cast<std::uint32_t>(w->Begin_Micro_Chunk(2)); ok &= static_cast<std::uint32_t>(w->Write(&object->Field20, 4, nullptr)); ok &= static_cast<std::uint32_t>(w->End_Micro_Chunk()); ok &= static_cast<std::uint32_t>(w->End_Chunk());
    if (object->Tree) { ok &= static_cast<std::uint32_t>(w->Begin_Chunk(1)); Save_Spatial_Tree_CP(object->Tree, w); ok &= static_cast<std::uint32_t>(w->End_Chunk()); }
    ok &= static_cast<std::uint32_t>(w->Begin_Chunk(2));
    if (object->Items.Last - object->Items.First != 0) {
        std::uint32_t i = 0;
        do { ok &= static_cast<std::uint32_t>(w->Begin_Chunk(3)); ok &= static_cast<std::uint32_t>(Write_Four_Group_Record_MD_Entry(object->Items.First[i], w)); ok &= static_cast<std::uint32_t>(w->End_Chunk()); ++i; }
        while (static_cast<std::uint64_t>(i) < static_cast<std::uint64_t>(object->Items.Last - object->Items.First));
    }
    const bool ended = w->End_Chunk(); return (static_cast<std::uint8_t>(ended) & ok) != 0;
}
REIMPL_REPLACE(0x1406b5250, leaf::Save_Spatial_Owner_MD);

void Assign_Dword_Flag_Hash_MD(void* self, const void* source_pointer) {
    auto* dest = static_cast<Hash*>(self); const auto* source = static_cast<const Hash*>(source_pointer);
    // Copies the policy qword, including its padding and max_load_factor.
    std::memcpy(dest, source, 8);
    Node* source_head = source->Head; Node* dest_head = dest->Head;
    Node* from = source_head->Next; Node* to = dest_head->Next;
    while (to != dest_head && from != source_head) {
        // Existing nodes copy only the dword and flag; newly allocated nodes copy all eight bytes.
        to->Value.Dword = from->Value.Dword;
        to->Value.Flag = from->Value.Flag;
        to = to->Next; from = from->Next;
    }
    if (to == dest_head) {
        Node* first = nullptr; Node* last = nullptr; std::uint64_t added = 0;
        for (; from != source_head; from = from->Next) {
            auto* node = static_cast<Node*>(game_stl::Game_New(0x18)); node->Key = from->Key; ++added;
            if (!first) first = node;
            else { last->Next = node; node->Prev = last; }
            last = node;
        }
        if (added) {
            dest_head = dest->Head;
            Node* previous = dest_head->Prev; first->Prev = previous; previous->Next = first;
            last->Next = dest_head; dest_head->Prev = last; dest->Size += added;
        }
    } else if (from == source_head) {
        Node* previous = to->Prev; previous->Next = dest_head; dest_head->Prev = previous;
        std::uint64_t removed = 0;
        do { Node* next = to->Next; game_stl::Game_Delete(to, 0x18); ++removed; to = next; } while (to != dest_head);
        dest->Size -= removed;
    }
    const std::uint64_t old = dest->Count;
    float elements;
    if (static_cast<std::int64_t>(dest->Size) >= 0) elements = static_cast<float>(static_cast<std::int64_t>(dest->Size));
    else { elements = static_cast<float>(static_cast<std::int64_t>((dest->Size >> 1) | (dest->Size & 1))); elements += elements; }
    float needed = std::ceil(elements / dest->Load);
    std::uint64_t high = 0;
    if (needed >= 0x1p63f) { needed -= 0x1p63f; if (needed < 0x1p63f) high = std::uint64_t{1} << 63; }
    const auto converted = static_cast<std::uint64_t>(_mm_cvttss_si64(_mm_set_ss(needed))) + high;
    const std::uint64_t minimum = converted > 8 ? converted : 8;
    std::uint64_t count = old;
    if (old < minimum) { if (old < 512) count = old * 8; if (old >= 512 || count < minimum) count = minimum; }
    Rehash_Dword_Map_KY(dest, count);
}
REIMPL_REPLACE(0x1406d66a0, leaf::Assign_Dword_Flag_Hash_MD);
} // namespace leaf
