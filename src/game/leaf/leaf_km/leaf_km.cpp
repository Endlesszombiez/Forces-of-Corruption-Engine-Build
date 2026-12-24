#include "game/modes/land_pathfinder.hpp"
#include "game/foundation/random_hash.hpp"
#include "game/production/pending_records.hpp"
#include "game/gameobject/spawn_squadron_data.hpp"
#include "game/ability/slicer_runtime.hpp"
#include "game/gameobject/type_lifetime.hpp"
#include "game/factions/record_runtime.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/modes/action_runtime.hpp"
#include "game/simulation/random_state.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/foundation/string_case.hpp"
// Ready-retry leaf group km. Descriptive routine names are original-name unknown.
#include "game/players/registry_access.hpp"
#include "game/leaf/leaf_km/leaf_api_km.hpp"
#include "core/hook.hpp"
#include "game/behaviors/behavior.hpp"
#include "game/behaviors/reveal_runtime.hpp"
#include "game/chunk/chunk_writer.hpp"
#include "game/collision/collision_common.hpp"
#include "game/foundation/random_hash.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_jn/leaf_api_jn.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/static_templates.hpp"
#include "game/statics/tiny_templates.hpp"
#include <intrin.h>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace {
#define KM_OFFSET(Type, Field, Offset) static_assert(offsetof(Type, Field) == Offset)

// Cleanup callback context: vector followed by the membership-list owner.
struct Member18 { std::uint8_t Unknown00[0x18]; std::uint64_t Membership[2]; };
KM_OFFSET(Member18, Membership, 0x18);
template<class T> struct Membership_Vector { game_stl::Vector<T*> Elements; void* Owner; };
KM_OFFSET(Membership_Vector<Member18>, Elements, 0);
KM_OFFSET(Membership_Vector<Member18>, Owner, 0x18);
KM_OFFSET(Membership_Vector<void>, Owner, 0x18);

// MSVC list nodes, as evidenced by next/prev at 0/8, value at 0x18.
struct Dword_Vector_Node {
    Dword_Vector_Node* Next; Dword_Vector_Node* Prev;
    std::uint64_t Key; game_stl::Vector<std::uint32_t> Values;
};
KM_OFFSET(Dword_Vector_Node, Next, 0); KM_OFFSET(Dword_Vector_Node, Prev, 8);
KM_OFFSET(Dword_Vector_Node, Values, 0x18);
static_assert(sizeof(Dword_Vector_Node) == 0x30);

// RevealBehaviorClass, RTTI 0x140891538; vector at 0x50 in deleting dtor.
struct Reveal_Layout {
    void* PrimaryVTable; void* RefVTable; std::uint64_t Unknown10;
    void* ListenerVTable; std::uint8_t Unknown20[0x30];
    game_stl::Vector<std::uint32_t> Values;
};
KM_OFFSET(Reveal_Layout, PrimaryVTable, 0); KM_OFFSET(Reveal_Layout, RefVTable, 8);
KM_OFFSET(Reveal_Layout, ListenerVTable, 0x18); KM_OFFSET(Reveal_Layout, Values, 0x50);

// MultiLinkedListClass<AIPlanetBuildTaskClass>, RTTI 0x1408916c0.
// Sentinel links use prev/next order; member link's object is at +0x18.
struct Task_Link {
    Task_Link* Prev; Task_Link* Next; void* ObjectNext; void* Object; void* List;
};
KM_OFFSET(Task_Link, Prev, 0); KM_OFFSET(Task_Link, Next, 8);
KM_OFFSET(Task_Link, ObjectNext, 0x10); KM_OFFSET(Task_Link, Object, 0x18);
KM_OFFSET(Task_Link, List, 0x20); static_assert(sizeof(Task_Link) == 0x28);
struct Task_List {
    void* VTable; Task_Link Sentinel;
    std::int32_t Count; std::int32_t Step; std::int32_t CachedIndex;
    std::uint8_t Unknown3c[4]; void* CachedNode;
};
KM_OFFSET(Task_List, VTable, 0); KM_OFFSET(Task_List, Sentinel, 8);
KM_OFFSET(Task_List, Count, 0x30); KM_OFFSET(Task_List, Step, 0x34);
KM_OFFSET(Task_List, CachedIndex, 0x38); KM_OFFSET(Task_List, CachedNode, 0x40);
static_assert(sizeof(Task_List) == 0x48);
// AIPlanetBuildQueueClass, RTTI 0x1408916a0. Constructor stores only these fields.
struct Build_Queue {
    void* VTable; void* Field08; Task_List* Tasks; void* Field18;
    std::int32_t Index; std::uint8_t Unknown24[4]; void* Field28;
    std::int32_t RandomToken; std::uint8_t Unknown34[4]; void* Field38;
    void* Field40; void* Field48; std::int32_t Field50; std::int32_t Owner;
};
KM_OFFSET(Build_Queue, VTable, 0); KM_OFFSET(Build_Queue, Field08, 8);
KM_OFFSET(Build_Queue, Tasks, 0x10); KM_OFFSET(Build_Queue, Field18, 0x18);
KM_OFFSET(Build_Queue, Index, 0x20); KM_OFFSET(Build_Queue, Field28, 0x28);
KM_OFFSET(Build_Queue, RandomToken, 0x30); KM_OFFSET(Build_Queue, Field38, 0x38);
KM_OFFSET(Build_Queue, Field40, 0x40); KM_OFFSET(Build_Queue, Field48, 0x48);
KM_OFFSET(Build_Queue, Field50, 0x50); KM_OFFSET(Build_Queue, Owner, 0x54);

struct Record24 { std::uint8_t Unknown[0x18]; };
// SpawnSquadronDataPackClass, RTTI 0x140899950.
struct Spawn_Data {
    void* VTable; game_stl::Vector<Record24> Records;
    game_stl::Vector<void*> Objects; game_stl::Vector<std::uint32_t> Indices;
    std::uint8_t Unknown50[0x14]; std::uint32_t Count;
};
KM_OFFSET(Spawn_Data, Records, 8); KM_OFFSET(Spawn_Data, Objects, 0x20);
KM_OFFSET(Spawn_Data, Indices, 0x38); KM_OFFSET(Spawn_Data, Count, 0x64);
struct Key_Node {
    Key_Node* Next; Key_Node* Prev; std::uint8_t Unknown10[0x10];
    std::uint8_t KeyRecord[0x20];
};
KM_OFFSET(Key_Node, Next, 0); KM_OFFSET(Key_Node, Prev, 8);
KM_OFFSET(Key_Node, KeyRecord, 0x20); static_assert(sizeof(Key_Node) == 0x40);
struct Key_List { Key_Node* Head; std::uint64_t Size; };
KM_OFFSET(Key_List, Head, 0); KM_OFFSET(Key_List, Size, 8);
struct Key_List_Node {
    Key_List_Node* Next; Key_List_Node* Prev; std::uint64_t Key;
    Key_List Values; std::uint8_t Unknown28[8];
};
KM_OFFSET(Key_List_Node, Next, 0); KM_OFFSET(Key_List_Node, Prev, 8);
KM_OFFSET(Key_List_Node, Values, 0x18); static_assert(sizeof(Key_List_Node) == 0x30);
struct Small_Node { Small_Node* Next; Small_Node* Prev; std::uint64_t Value; };
KM_OFFSET(Small_Node, Next, 0); KM_OFFSET(Small_Node, Prev, 8);
static_assert(sizeof(Small_Node) == 0x18);
struct Small_List_Node {
    Small_List_Node* Next; Small_List_Node* Prev; std::uint64_t Key;
    Small_Node* Head; std::uint64_t Size;
};
KM_OFFSET(Small_List_Node, Next, 0); KM_OFFSET(Small_List_Node, Prev, 8);
KM_OFFSET(Small_List_Node, Head, 0x18); static_assert(sizeof(Small_List_Node) == 0x28);

// The shield effect's pointer hops and source position, shown by 0x14056ba20.
struct Damage_Object { std::uint8_t Unknown00[0x58]; std::int32_t OwnerIndex; };
KM_OFFSET(Damage_Object, OwnerIndex, 0x58);
struct Damage_Position { std::uint8_t Unknown00[0x78]; float Position[3]; };
KM_OFFSET(Damage_Position, Position, 0x78);
struct Shield_Owner { std::uint8_t Unknown00[0x690]; void* Effect; };
KM_OFFSET(Shield_Owner, Effect, 0x690);
struct Player_Record { std::uint8_t Unknown00[0x68]; Shield_Owner* Owner; };
KM_OFFSET(Player_Record, Owner, 0x68);

struct String_Value { game_stl::String Text; std::uint32_t Value; std::uint8_t Unknown24[4]; };
KM_OFFSET(String_Value, Text, 0); KM_OFFSET(String_Value, Value, 0x20);
static_assert(sizeof(String_Value) == 0x28);

template<class Node> struct Bucket { Node* First; Node* Last; };
struct Mask_Node { Mask_Node* Next; Mask_Node* Prev; std::uint64_t Key; std::uint32_t Mask; };
KM_OFFSET(Mask_Node, Prev, 8); KM_OFFSET(Mask_Node, Key, 0x10); KM_OFFSET(Mask_Node, Mask, 0x18);
struct Mask_Table {
    std::uint8_t Unknown00[0x118]; Mask_Node* Head; std::uint64_t Size;
    Bucket<Mask_Node>* Buckets; std::uint8_t Unknown130[0x10]; std::uint64_t Mask;
};
KM_OFFSET(Mask_Table, Head, 0x118); KM_OFFSET(Mask_Table, Buckets, 0x128);
KM_OFFSET(Mask_Table, Mask, 0x140);

// LinearInterpolator (RTTI 0x14085c0f8), ActionClass (0x1408a8268).
struct Interpolator { void* VTable; std::uint8_t Enabled; std::uint8_t Unknown09[7]; game_stl::Vector<std::uint64_t> Samples; };
KM_OFFSET(Interpolator, VTable, 0); KM_OFFSET(Interpolator, Enabled, 8);
KM_OFFSET(Interpolator, Samples, 0x10); static_assert(sizeof(Interpolator) == 0x28);
struct Action_Layout {
    void* VTable; game_stl::String Name; void* Owned28; std::uint64_t Unknown30;
    void* Owned38; std::uint8_t Unknown40[0x10]; Interpolator First;
    Interpolator Second; std::uint8_t Unknowna0[0x10]; game_stl::Vector<void*> Pointers;
};
KM_OFFSET(Action_Layout, Name, 8); KM_OFFSET(Action_Layout, Owned28, 0x28);
KM_OFFSET(Action_Layout, Owned38, 0x38); KM_OFFSET(Action_Layout, First, 0x50);
KM_OFFSET(Action_Layout, Second, 0x78); KM_OFFSET(Action_Layout, Pointers, 0xb0);

struct Vector_Members { std::uint8_t Unknown00[0x40]; Record24 A[2]; Record24 B[2]; Record24 C; };
KM_OFFSET(Vector_Members, A, 0x40); KM_OFFSET(Vector_Members, B, 0x70); KM_OFFSET(Vector_Members, C, 0xa0);
struct Thread_Data { std::uint8_t Unknown00[0xd4]; std::int32_t Epoch; };
KM_OFFSET(Thread_Data, Epoch, 0xd4);

// Fraction-consumption list and its two owner hops, 0x140612b00.
struct Fraction_Item {
    std::uint8_t Unknown00[0x44]; float Available; std::uint8_t Unknown48[4];
    float Remaining; std::uint8_t Unknown50[0xc]; float Fraction;
};
KM_OFFSET(Fraction_Item, Available, 0x44); KM_OFFSET(Fraction_Item, Remaining, 0x4c);
KM_OFFSET(Fraction_Item, Fraction, 0x5c);
struct Fraction_Node { Fraction_Node* Next; std::uint8_t Unknown08[0x10]; Fraction_Item* Item; };
KM_OFFSET(Fraction_Node, Next, 0); KM_OFFSET(Fraction_Node, Item, 0x18);
struct Fraction_Total { std::uint8_t Unknown00[0x62]; std::uint8_t Disabled; std::uint8_t Unknown63[0xd]; float Total; };
KM_OFFSET(Fraction_Total, Disabled, 0x62); KM_OFFSET(Fraction_Total, Total, 0x70);
struct Total_Holder { std::uint8_t Unknown00[0x28]; Fraction_Total* Total; };
KM_OFFSET(Total_Holder, Total, 0x28);
struct Total_Owner { std::uint8_t Unknown00[0x28]; Total_Holder* Holder; };
KM_OFFSET(Total_Owner, Holder, 0x28);
struct Fraction_List {
    std::uint8_t Unknown00[0x30]; Fraction_Node* Head; std::uint8_t Unknown38[0x40];
    Total_Owner* Owner; std::uint8_t Unknown80[4]; std::uint8_t Updated;
    std::uint8_t Unknown85[3]; float Difference; std::uint32_t Reset;
};
KM_OFFSET(Fraction_List, Head, 0x30); KM_OFFSET(Fraction_List, Owner, 0x78);
KM_OFFSET(Fraction_List, Updated, 0x84); KM_OFFSET(Fraction_List, Difference, 0x88);
KM_OFFSET(Fraction_List, Reset, 0x8c);

struct Object_Id { std::uint8_t Unknown00[0x28]; std::int32_t Id; };
KM_OFFSET(Object_Id, Id, 0x28);
struct Match_Object { std::uint8_t Unknown00[0x48]; Object_Id** Identity; };
KM_OFFSET(Match_Object, Identity, 0x48);
struct Match_Entry { std::uint8_t Unknown00[0x48]; Match_Object* Object; };
KM_OFFSET(Match_Entry, Object, 0x48);
struct Match_Group { std::uint8_t Unknown00[0x68]; Match_Entry** First; Match_Entry** Last; };
KM_OFFSET(Match_Group, First, 0x68); KM_OFFSET(Match_Group, Last, 0x70);
struct Match_Node { Match_Node* Next; Match_Node* Prev; std::int32_t Key; std::uint8_t Unknown14[4]; Match_Group* Group; };
KM_OFFSET(Match_Node, Prev, 8); KM_OFFSET(Match_Node, Key, 0x10); KM_OFFSET(Match_Node, Group, 0x18);
struct Match_Table { std::uint8_t Unknown00[0x30]; Match_Node* Head; std::uint64_t Size; Bucket<Match_Node>* Buckets; std::uint8_t Unknown48[0x10]; std::uint64_t Mask; };
KM_OFFSET(Match_Table, Head, 0x30); KM_OFFSET(Match_Table, Buckets, 0x40); KM_OFFSET(Match_Table, Mask, 0x58);

struct Record16 { std::uint64_t Key; std::uint32_t Value; std::uint8_t Flag; std::uint8_t Unknown0d[3]; };
KM_OFFSET(Record16, Key, 0); KM_OFFSET(Record16, Value, 8); KM_OFFSET(Record16, Flag, 0xc);
static_assert(sizeof(Record16) == 0x10);


// LandPathFinderClass (RTTI 0x1408a3580). Store widths from 0x14059f960;
// unnamed state fields retain descriptive field names until their uses are recovered.
struct Land_Path_Finder {
    void* VTable;
    void* Field08;
    void* Field10;
    void* Field18;
    std::uint32_t Count20;
    std::uint8_t Unknown24[0x4];
    void* Field28;
    void* Field30;
    void* Field38;
    std::uint32_t Count40;
    std::uint8_t Unknown44[0x4];
    void* Field48;
    void* Field50;
    void* Field58;
    std::uint32_t Count60;
    std::uint8_t Unknown64[0x4];
    void* Field68;
    void* Field70;
    void* Field78;
    void* Field80;
    void* Field88;
    void* Field90;
    void* Field98;
    void* Fielda0;
    void* Fielda8;
    void* Fieldb0;
    void* Fieldb8;
    void* Fieldc0;
    void* Fieldc8;
    void* HashFunction;
    void* Fieldd8;
    void* Fielde0;
    std::uint32_t Counte8;
    std::uint8_t Unknownec[0x4];
    void* Fieldf0;
    void* Fieldf8;
    void* Field100;
    void* Field108;
    void* Field110;
    void* Field118;
    void* Field120;
    void* Field128;
    void* Field130;
    float Scale;
    float Step;
    std::uint32_t State140;
    std::uint32_t Flags;
    std::uint16_t Flags148;
    std::uint8_t Unknown14a[0x6];
    void* Field150;
    void* Field158;
    std::uint32_t Count160;
    std::uint8_t Flag164;
    std::uint8_t Unknown165[0x3];
    void* Field168;
    void* Field170;
    void* Field178;
    std::uint16_t Flags180;
};
KM_OFFSET(Land_Path_Finder, VTable, 0x0);
KM_OFFSET(Land_Path_Finder, Field08, 0x8);
KM_OFFSET(Land_Path_Finder, Field10, 0x10);
KM_OFFSET(Land_Path_Finder, Field18, 0x18);
KM_OFFSET(Land_Path_Finder, Count20, 0x20);
KM_OFFSET(Land_Path_Finder, Field28, 0x28);
KM_OFFSET(Land_Path_Finder, Field30, 0x30);
KM_OFFSET(Land_Path_Finder, Field38, 0x38);
KM_OFFSET(Land_Path_Finder, Count40, 0x40);
KM_OFFSET(Land_Path_Finder, Field48, 0x48);
KM_OFFSET(Land_Path_Finder, Field50, 0x50);
KM_OFFSET(Land_Path_Finder, Field58, 0x58);
KM_OFFSET(Land_Path_Finder, Count60, 0x60);
KM_OFFSET(Land_Path_Finder, Field68, 0x68);
KM_OFFSET(Land_Path_Finder, Field70, 0x70);
KM_OFFSET(Land_Path_Finder, Field78, 0x78);
KM_OFFSET(Land_Path_Finder, Field80, 0x80);
KM_OFFSET(Land_Path_Finder, Field88, 0x88);
KM_OFFSET(Land_Path_Finder, Field90, 0x90);
KM_OFFSET(Land_Path_Finder, Field98, 0x98);
KM_OFFSET(Land_Path_Finder, Fielda0, 0xa0);
KM_OFFSET(Land_Path_Finder, Fielda8, 0xa8);
KM_OFFSET(Land_Path_Finder, Fieldb0, 0xb0);
KM_OFFSET(Land_Path_Finder, Fieldb8, 0xb8);
KM_OFFSET(Land_Path_Finder, Fieldc0, 0xc0);
KM_OFFSET(Land_Path_Finder, Fieldc8, 0xc8);
KM_OFFSET(Land_Path_Finder, HashFunction, 0xd0);
KM_OFFSET(Land_Path_Finder, Fieldd8, 0xd8);
KM_OFFSET(Land_Path_Finder, Fielde0, 0xe0);
KM_OFFSET(Land_Path_Finder, Counte8, 0xe8);
KM_OFFSET(Land_Path_Finder, Fieldf0, 0xf0);
KM_OFFSET(Land_Path_Finder, Fieldf8, 0xf8);
KM_OFFSET(Land_Path_Finder, Field100, 0x100);
KM_OFFSET(Land_Path_Finder, Field108, 0x108);
KM_OFFSET(Land_Path_Finder, Field110, 0x110);
KM_OFFSET(Land_Path_Finder, Field118, 0x118);
KM_OFFSET(Land_Path_Finder, Field120, 0x120);
KM_OFFSET(Land_Path_Finder, Field128, 0x128);
KM_OFFSET(Land_Path_Finder, Field130, 0x130);
KM_OFFSET(Land_Path_Finder, Scale, 0x138);
KM_OFFSET(Land_Path_Finder, Step, 0x13c);
KM_OFFSET(Land_Path_Finder, State140, 0x140);
KM_OFFSET(Land_Path_Finder, Flags, 0x144);
KM_OFFSET(Land_Path_Finder, Flags148, 0x148);
KM_OFFSET(Land_Path_Finder, Field150, 0x150);
KM_OFFSET(Land_Path_Finder, Field158, 0x158);
KM_OFFSET(Land_Path_Finder, Count160, 0x160);
KM_OFFSET(Land_Path_Finder, Flag164, 0x164);
KM_OFFSET(Land_Path_Finder, Field168, 0x168);
KM_OFFSET(Land_Path_Finder, Field170, 0x170);
KM_OFFSET(Land_Path_Finder, Field178, 0x178);
KM_OFFSET(Land_Path_Finder, Flags180, 0x180);

// SlicerAbilityClass (RTTI 0x1408acbe8 / 0x1408accf0). The base constructor
// owns bytes before 0x178 except the explicit ability kind and flag stores.
struct Slicer_Ability {
    void* VTable; void* SecondaryVTable;
    std::uint8_t Unknown10[0x2c]; std::uint32_t Kind; std::uint16_t Flags;
    std::uint8_t Unknown42[0x136]; DynamicVectorClass<void*> First;
    DynamicVectorClass<void*> Second; Interpolator A; Interpolator B;
    Interpolator C; void* Field220;
};
KM_OFFSET(Slicer_Ability, VTable, 0); KM_OFFSET(Slicer_Ability, SecondaryVTable, 8);
KM_OFFSET(Slicer_Ability, Kind, 0x3c); KM_OFFSET(Slicer_Ability, Flags, 0x40);
KM_OFFSET(Slicer_Ability, First, 0x178); KM_OFFSET(Slicer_Ability, Second, 0x190);
KM_OFFSET(Slicer_Ability, A, 0x1a8); KM_OFFSET(Slicer_Ability, B, 0x1d0);
KM_OFFSET(Slicer_Ability, C, 0x1f8); KM_OFFSET(Slicer_Ability, Field220, 0x220);
static_assert(sizeof(Slicer_Ability) == 0x228);

// The hash arithmetic is 32-bit wrapping arithmetic, followed by sign extension.
std::uint64_t Bucket_Index(std::uint32_t key, std::uint64_t mask) {
    const std::uint32_t seed = (key ^ 0xdeadbeef) & 0x7fffffff;
    const std::uint32_t hash = (seed % 0x1f31d) * 0x41a7 - (seed / 0x1f31d) * 0xb14;
    const std::uint32_t positive = static_cast<std::int32_t>(hash) < 0 ? hash + 0x7fffffff : hash;
    return static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int32_t>(positive))) & mask;
}
template<class T> void Free_Vector_If_Present(game_stl::Vector<T>* vector) {
    if (vector->First != nullptr) game_stl::Free_Storage(vector);
}
} // namespace

namespace leaf {
void Destroy_Membership_Vector18_KM(void* object) {
    auto* self = static_cast<Membership_Vector<Member18>*>(object);
    auto** first = self->Elements.First;
    std::int32_t index = 0;
    while (index < static_cast<std::int32_t>(self->Elements.Last - first)) {
        if (auto* member = first[index]) {
            Prepend_Intrusive_Membership_BS(self->Owner, member->Membership, 1);
            first = self->Elements.First;
        }
        ++index;
    }
    Free_Vector_If_Present(&self->Elements);
    game_stl::Game_Delete(self, 0x20);
}
REIMPL_REPLACE(0x1404f97d0, leaf::Destroy_Membership_Vector18_KM);

void Clear_Dword_Vector_Nodes_KM(void*, void* object) {
    auto* head = static_cast<Dword_Vector_Node*>(object);
    head->Prev->Next = nullptr;
    for (auto* node = head->Next; node != nullptr;) {
        auto* next = node->Next;
        Free_Vector_If_Present(&node->Values);
        game_stl::Game_Delete(node, 0x30);
        node = next;
    }
}
REIMPL_REPLACE(0x140503920, leaf::Clear_Dword_Vector_Nodes_KM);

void* Delete_Reveal_Behavior_KM(void* object, std::uint32_t flags) {
    auto* self = static_cast<Reveal_Layout*>(object);
    behaviors::Install_Reveal_Dispatch(self);
    Free_Vector_If_Present(&self->Values);
    static_cast<BehaviorClass*>(object)->BehaviorClass::~BehaviorClass();
    if (flags & 1) game_stl::Game_Delete(self, 0x70);
    return self;
}
REIMPL_REPLACE(0x140536ef0, leaf::Delete_Reveal_Behavior_KM);

void Destroy_Membership_Vector_KM(void* object) {
    auto* self = static_cast<Membership_Vector<void>*>(object);
    auto** first = self->Elements.First;
    std::int32_t index = 0;
    while (index < static_cast<std::int32_t>(self->Elements.Last - first)) {
        if (auto* member = first[index]) {
            Prepend_Intrusive_Membership_BS(self->Owner, member, 1);
            first = self->Elements.First;
        }
        ++index;
    }
    Free_Vector_If_Present(&self->Elements);
    game_stl::Game_Delete(self, 0x20);
}
REIMPL_REPLACE(0x14053b380, leaf::Destroy_Membership_Vector_KM);


std::uintptr_t Remove_Planet_Build_Task_KM(void* object, void* task) {
    auto* list = static_cast<Build_Queue*>(object)->Tasks;
    auto* node = list->Sentinel.Next;
    while (node != &list->Sentinel) {
        if (node->Object == task) {
            if (task) return reinterpret_cast<std::uintptr_t>(Detach_Intrusive_Membership_BP(list, task));
            return reinterpret_cast<std::uintptr_t>(node);
        }
        node = node->Next;
    }
    auto* vector = static_cast<game_stl::Vector<void*>*>(engine::production::Pending_Records());
    auto** first = vector->First;
    auto** last = vector->Last;
    const auto count = static_cast<std::int64_t>(last - first);
    if (count == 0) return 0;
    std::uint32_t index = 0;
    do {
        if (first[index] == task) {
            auto** slot = first + index;
            void* result = std::memmove(slot, slot + 1, static_cast<std::size_t>(last - slot - 1) * 8);
            --vector->Last;
            return reinterpret_cast<std::uintptr_t>(result);
        }
        ++index;
    } while (static_cast<std::uint64_t>(index) < static_cast<std::uint64_t>(count));
    return static_cast<std::uintptr_t>(count);
}
REIMPL_REPLACE(0x14053b9b0, leaf::Remove_Planet_Build_Task_KM);

std::uint8_t Write_Global_Build_Tasks_KM(void* object) {
    auto* writer = static_cast<ChunkWriterClass*>(object);
    auto* vector = static_cast<game_stl::Vector<void*>*>(engine::production::Pending_Records());
    const auto count = static_cast<std::uint32_t>(vector->Last - vector->First);
    std::uint8_t result = writer->Begin_Chunk(0x11) ? 1 : 0;
    for (std::uint32_t i = 0; i != count; ++i) {
        if (vector->First[i]) tiny::Do_Nothing(); // 0x1401fed10 ignores (0, 0, element).
        result &= writer->Begin_Micro_Chunk(3) ? 1 : 0;
        result &= writer->Write(vector->First + i, 8, nullptr) ? 1 : 0;
        result &= writer->End_Micro_Chunk() ? 1 : 0;
    }
    result &= writer->End_Chunk() ? 1 : 0;
    return result;
}
REIMPL_REPLACE(0x14053cc90, leaf::Write_Global_Build_Tasks_KM);

void Destroy_Spawn_Squadron_Data_KM(void* object) {
    auto* self = static_cast<Spawn_Data*>(object);
    gameobject::Install_Spawn_Squadron_Data_Table(self);
    self->Count = 0;
    Free_Vector_If_Present(&self->Indices);
    Free_Vector_If_Present(&self->Objects);
    statics::Tidy_Vector<0x18>(reinterpret_cast<std::uint8_t**>(&self->Records));
}
REIMPL_REPLACE(0x14055c590, leaf::Destroy_Spawn_Squadron_Data_KM);

void Clear_Key_List_Nodes_KM(void*, void* object) {
    auto* head = static_cast<Key_List_Node*>(object);
    head->Prev->Next = nullptr;
    for (auto* outer = head->Next; outer != nullptr;) {
        auto* next = outer->Next;
        auto* inner = outer->Values.Head;
        inner->Prev->Next = nullptr;
        for (auto* node = inner->Next; node != nullptr;) {
            auto* following = node->Next;
            Clear_Object_Key_Record(node->KeyRecord);
            game_stl::Game_Delete(node, 0x40);
            node = following;
        }
        outer->Values.Head->Next = outer->Values.Head;
        outer->Values.Head->Prev = outer->Values.Head;
        outer->Values.Size = 0;
        // Recovered 0x14027eb70: reset list is empty, so only its head is freed.
        statics::Destroy_List<0x1404ad530, 0x40, 0x20>(reinterpret_cast<void**>(&outer->Values));
        game_stl::Game_Delete(outer, 0x30);
        outer = next;
    }
}
REIMPL_REPLACE(0x14055ce50, leaf::Clear_Key_List_Nodes_KM);

void Clear_Nested_List_Nodes_KM(void*, void* object) {
    auto* head = static_cast<Small_List_Node*>(object);
    head->Prev->Next = nullptr;
    for (auto* outer = head->Next; outer != nullptr;) {
        auto* next = outer->Next;
        auto* inner = outer->Head;
        inner->Prev->Next = nullptr;
        for (auto* node = inner->Next; node != nullptr;) {
            auto* following = node->Next;
            game_stl::Game_Delete(node, 0x18);
            node = following;
        }
        game_stl::Game_Delete(outer->Head, 0x18);
        game_stl::Game_Delete(outer, 0x28);
        outer = next;
    }
}
REIMPL_REPLACE(0x14055cf10, leaf::Clear_Nested_List_Nodes_KM);

float Apply_Shield_Damage_Effect_KM(void*, void* object, std::uintptr_t, float value, void* source, const char* kind) {
    if (!object || !kind || foundation::Compare_Case_Insensitive(kind, "SHIELD") != 0) return 0.0f;
    if (source) {
        auto* player = static_cast<Player_Record*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(), static_cast<Damage_Object*>(object)->OwnerIndex));
        void* effect = player->Owner->Effect;
        if (effect) {
            float position[3];
            std::memcpy(position, static_cast<Damage_Position*>(source)->Position, sizeof(position));
            Forward_To_1402d5440(audio::Primary_Sound_Manager_Field<void,0x0>(), effect, position, nullptr, 0, 0);
        }
    }
    return value;
}
REIMPL_REPLACE(0x14056ba20, leaf::Apply_Shield_Damage_Effect_KM);

void* Copy_String_Value_Range_KM(void*, void* source, void* end, void* destination) {
    auto* first = static_cast<String_Value*>(source);
    auto* last = static_cast<String_Value*>(end);
    auto* out = static_cast<String_Value*>(destination);
    for (; first != last; ++first, ++out) {
        Copy_String_Construct(&out->Text, &first->Text);
        out->Value = first->Value;
    }
    statics::Destroy_Range_Strings<0x28>(reinterpret_cast<std::uint8_t*>(out), reinterpret_cast<std::uint8_t*>(out));
    return out;
}
REIMPL_REPLACE(0x1405a6000, leaf::Copy_String_Value_Range_KM);

std::uintptr_t Lookup_Key_Mask_KM(void* object, std::uint64_t key, std::uint32_t mask) {
    auto* self = static_cast<Mask_Table*>(object);
    auto* bucket = self->Buckets + Bucket_Index(static_cast<std::uint32_t>(key), self->Mask);
    auto* node = bucket->Last;
    if (node != self->Head) {
        while (key < node->Key) {
            if (node == bucket->First) return reinterpret_cast<std::uintptr_t>(node) & ~std::uintptr_t{0xff};
            node = node->Prev;
        }
        if (node->Key >= key) {
            if (!node) node = self->Head;
            if (node != self->Head) return (reinterpret_cast<std::uintptr_t>(node) & ~std::uintptr_t{0xff}) | ((node->Mask & mask) != 0 ? 1u : 0u);
        }
    }
    return reinterpret_cast<std::uintptr_t>(node) & ~std::uintptr_t{0xff};
}
REIMPL_REPLACE(0x1405a9af0, leaf::Lookup_Key_Mask_KM);

void* Destroy_Action_KM(void* object) {
    auto* self = static_cast<Action_Layout*>(object);
    engine::modes::Install_Action_Table(self,engine::modes::Action_Kind::Base);
    Free_Vector_If_Present(&self->Pointers);
    Linear_Interpolator_Destroy_JL(&self->Second);
    Linear_Interpolator_Destroy_JL(&self->First);
    Release_Owned_Pointer_Base(&self->Owned38);
    Release_Owned_Pointer_Base(&self->Owned28);
    game_stl::Tidy(&self->Name);
    engine::modes::Install_XML_Loadable_Table(self);
    return *static_cast<void**>(object); // Native destructor returns its installed table.
}
REIMPL_REPLACE(0x1405e8f80, leaf::Destroy_Action_KM);

void* Gated_Vector_Member_KM(void* object, std::uint32_t index) {
    // The original local-static gate only registers cleanup of a shared empty
    // vector. Own its storage and lifetime through this executable's CRT.
    struct Fallback_Vector {
        game_stl::Vector<void*> Storage{};
        ~Fallback_Vector() { if(Storage.First) game_stl::Free_Storage(&Storage); }
    };
    static Fallback_Vector fallback;
    auto* self = static_cast<Vector_Members*>(object);
    switch (index) {
    case 0: return &self->C;
    case 1: return &self->A;
    case 2: return &self->B;
    default: return &fallback.Storage;
    }
}
REIMPL_REPLACE(0x14060f6c0, leaf::Gated_Vector_Member_KM);

void* Consume_List_Fractions_KM(void* object) {
    auto* self = static_cast<Fraction_List*>(object);
    auto* owner = self->Owner;
    auto* holder = owner->Holder;
    if (holder->Total->Disabled) return holder;
    float sum = 0.0f;
    auto* node = self->Head->Next;
    if (node != self->Head) {
        do {
            auto* item = node->Item;
            // COMISS 0,fraction; JAE skips ordered nonpositive values, but not NaN.
            if (!(0.0f >= item->Fraction) && item->Available > 0.0f) {
                const float product = item->Fraction * item->Available;
                const float amount = 0.0f > product ? 0.0f : (item->Available < product ? item->Available : product);
                sum = sum + amount;
                const float available = item->Available - amount;
                const float remaining = item->Remaining - amount;
                item->Available = available;
                item->Remaining = remaining;
            }
            node = node->Next;
        } while (node != self->Head);
        owner = self->Owner;
    }
    holder = owner->Holder;
    self->Difference = holder->Total->Total - sum;
    holder = owner->Holder;
    holder->Total->Total = sum;
    self->Reset = 0;
    self->Updated = 1;
    return holder;
}
REIMPL_REPLACE(0x140612b00, leaf::Consume_List_Fractions_KM);

void* Find_Entry_For_Object_KM(void* object, void* target) {
    auto* self = static_cast<Match_Table*>(object);
    const auto key = (*static_cast<Match_Object*>(target)->Identity)->Id;
    auto* bucket = self->Buckets + Bucket_Index(static_cast<std::uint32_t>(key), self->Mask);
    auto* node = bucket->Last;
    if (node != self->Head) {
        while (key < node->Key) {
            if (node == bucket->First) return nullptr;
            node = node->Prev;
        }
        if (node->Key >= key) {
            if (!node) node = self->Head;
            if (node != self->Head) {
                auto** last = node->Group->Last;
                for (auto** item = node->Group->First; item != last; ++item) {
                    if ((*item)->Object == target) return *item;
                }
            }
        }
    }
    return nullptr;
}
REIMPL_REPLACE(0x140612bd0, leaf::Find_Entry_For_Object_KM);

void Reserve_Records16_KM(void* object, std::uint64_t capacity) {
    auto* self = static_cast<game_stl::Vector<Record16>*>(object);
    const auto count = static_cast<std::uint64_t>(self->Last - self->First);
    auto* buffer = static_cast<Record16*>(Allocate_Count_Records_16_IY(self, capacity));
    auto* end = buffer;
    auto* last = self->Last;
    for (auto* source = self->First; source != last; ++source, ++end) {
        end->Key = 0; end->Value = 0; end->Flag = 0;
        end->Key = source->Key; end->Value = source->Value; end->Flag = source->Flag;
    }
    Reset_Vector_Records16_JN(self, buffer, count, capacity);
}
REIMPL_REPLACE(0x14061b3b0, leaf::Reserve_Records16_KM);

// Original constructor name recovered from RTTI; untouched padding is intentional.
void* Construct_Land_Path_Finder_KM(void* object) {
    auto* self = static_cast<Land_Path_Finder*>(object);
    self->Scale = 1.0f;
    self->Field08 = nullptr;
    engine::modes::Install_Land_Pathfinder_Table(self);
    self->HashFunction = reinterpret_cast<void*>(foundation::hash_words2);
    self->Field10 = nullptr;
    self->Field18 = nullptr;
    self->Count20 = 0;
    self->Field28 = nullptr;
    self->Field30 = nullptr;
    self->Field38 = nullptr;
    self->Count40 = 0;
    self->Field48 = nullptr;
    self->Field50 = nullptr;
    self->Field58 = nullptr;
    self->Count60 = 0;
    self->Field68 = nullptr;
    self->Field70 = nullptr;
    self->Field78 = nullptr;
    self->Field80 = nullptr;
    self->Field88 = nullptr;
    self->Field90 = nullptr;
    self->Field98 = nullptr;
    self->Fielda0 = nullptr;
    self->Fielda8 = nullptr;
    self->Fieldb0 = nullptr;
    self->Fieldb8 = nullptr;
    self->Fieldc0 = nullptr;
    self->Fieldc8 = nullptr;
    self->Fieldd8 = nullptr;
    self->Fielde0 = nullptr;
    self->Counte8 = 0;
    self->Fieldf0 = nullptr;
    self->Fieldf8 = nullptr;
    self->Field100 = nullptr;
    self->Field108 = nullptr;
    self->Field110 = nullptr;
    self->Field118 = nullptr;
    self->Field120 = nullptr;
    self->Field128 = nullptr;
    self->Field130 = nullptr;
    self->Step = 1.5f;
    self->State140 = 0;
    self->Flags = 0x01000100;
    self->Flags148 = 0;
    self->Field150 = nullptr;
    self->Field158 = nullptr;
    self->Count160 = 0;
    self->Flag164 = 0;
    self->Field168 = nullptr;
    self->Field170 = nullptr;
    self->Field178 = nullptr;
    self->Flags180 = 0;
    return self;
}
REIMPL_REPLACE(0x14059f960, leaf::Construct_Land_Path_Finder_KM);

void* Construct_Slicer_Ability_KM(void* object) {
    game::Construct_Special_Ability(object);
    auto* self = static_cast<Slicer_Ability*>(object);
    engine::abilities::Install_Slicer_Table(self);
    gameobject::Construct_Type_Floats(&self->First,true,0);
    gameobject::Construct_Type_Floats(&self->Second,true,0);
    try {
        engine::abilities::Allocate_Slicer_Vector(&self->First);
        engine::abilities::Allocate_Slicer_Vector(&self->Second);
    }catch(...){
        foundation::free_dynamic_vector_storage(&self->Second);
        foundation::free_dynamic_vector_storage(&self->First);
        game::Destroy_Special_Ability(self);throw;
    }
    self->A.Enabled = 0;
    self->A.Samples.First = nullptr;
    engine::factions::Install_Interpolator_Table(&self->A);
    engine::factions::Install_Interpolator_Table(&self->B);
    engine::factions::Install_Interpolator_Table(&self->C);
    self->A.Samples.Last = nullptr; self->A.Samples.End = nullptr;
    self->B.Enabled = 0; self->B.Samples.First = nullptr;
    self->B.Samples.Last = nullptr; self->B.Samples.End = nullptr;
    self->C.Enabled = 0; self->C.Samples.First = nullptr;
    self->C.Samples.Last = nullptr; self->C.Samples.End = nullptr;
    self->Field220 = nullptr;
    self->Flags = 0x101; self->Kind = 6;
    return self;
}
REIMPL_REPLACE(0x140618470, leaf::Construct_Slicer_Ability_KM);
} // namespace leaf
