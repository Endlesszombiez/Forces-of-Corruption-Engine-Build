#include "game/application/space_restore_trace.hpp"
#include "game/foundation/save_load_state.hpp"
#include "game/pathfinding/space_pathfinder.hpp"
#include "game/net/broadcaster.hpp"
#include "game/foundation/memory.hpp"
#include "game/simulation/random_state.hpp"
#include "game/production/owner_defaults.hpp"
#include "game/foundation/string_case.hpp"
#include "game/foundation/trigonometry.hpp"
#include "game/foundation/math_runtime.hpp"
// Ready-retry group kr. Original names unknown; layouts follow the instructions.
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_bu/leaf_api_bu.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_co/leaf_api_co.hpp"
#include "game/leaf/leaf_if/leaf_api_if.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_jz/leaf_api_jz.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/singletons.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/collision/collision_common.hpp"
#include "game/render/model_hierarchy.hpp"
#include "game/foundation/random_hash.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/chunk/chunk_writer.hpp"
#include "game/datapack/dp_f/locomotor_data_pack.hpp"
#include <intrin.h>
#include <cstring>
#include <cstddef>
#include <cstdint>

namespace {
#define FIELD_CHECK(T, F, O) static_assert(offsetof(T, F) == O)
// Hash nodes use next +0, previous +8, key +0x10; bucket bounds are inclusive.
struct HashNode { HashNode* Next; HashNode* Previous; std::uint32_t Key; std::uint8_t Unknown14[12]; };
FIELD_CHECK(HashNode, Next, 0); FIELD_CHECK(HashNode, Previous, 8); FIELD_CHECK(HashNode, Key, 0x10);
static_assert(sizeof(HashNode)==0x20);
struct Bucket { HashNode* First; HashNode* Last; };
FIELD_CHECK(Bucket, First, 0); FIELD_CHECK(Bucket, Last, 8);
struct HashOwner { std::uint8_t Unknown00[0x68]; HashNode* Head; std::uint64_t Size; Bucket* Buckets; std::uint8_t Unknown80[0x10]; std::uint64_t Mask; };
FIELD_CHECK(HashOwner, Head, 0x68); FIELD_CHECK(HashOwner, Size, 0x70); FIELD_CHECK(HashOwner, Buckets, 0x78); FIELD_CHECK(HashOwner, Mask, 0x90);
std::int32_t Hash_Id(std::uint32_t key) {
    const auto value=(key ^ 0xdeadbeefu)&0x7fffffffu;
    const auto bits=(value%0x1f31d)*0x41a7u-(value/0x1f31d)*0xb14u;
    return static_cast<std::int32_t>(bits)<0 ? static_cast<std::int32_t>(bits+0x7fffffffu) : static_cast<std::int32_t>(bits);
}
HashNode* Find_Unsigned(Bucket& b, HashNode* head, std::uint32_t key) {
    auto* node=b.Last;
    if(node==head) return head;
    while(node->Key>key) { if(node==b.First) return head; node=node->Previous; }
    if(node->Key<key) return head;
    return node ? node : head;
}
struct Pair { std::uint64_t Key; void* Value; };
FIELD_CHECK(Pair, Value, 8); static_assert(sizeof(Pair)==16);
struct Conditions { std::uint8_t Unknown00[0xf20]; Pair* Records; std::int32_t Count; std::uint8_t Unknownf2c[12]; std::int32_t* FirstLink; std::int32_t* LastLink; };
FIELD_CHECK(Conditions, Records, 0xf20); FIELD_CHECK(Conditions, Count, 0xf28); FIELD_CHECK(Conditions, FirstLink, 0xf38); FIELD_CHECK(Conditions, LastLink, 0xf40);
struct ComponentOwner { std::uint8_t Unknown00[0xb8]; void* Component; };
FIELD_CHECK(ComponentOwner, Component, 0xb8);
bool Linked(Conditions* self, std::int32_t index) { for(auto* i=self->FirstLink;i!=self->LastLink;++i) if(*i==index) return true; return false; }
struct SelectionNode { SelectionNode* Next; SelectionNode* Previous; std::int32_t Key; std::uint8_t Unknown14[12]; Pair* Choices; std::int32_t Count; };
FIELD_CHECK(SelectionNode, Previous,8); FIELD_CHECK(SelectionNode, Key,0x10); FIELD_CHECK(SelectionNode, Choices,0x20); FIELD_CHECK(SelectionNode, Count,0x28);
struct SelectionBucket { SelectionNode* First; SelectionNode* Last; };
FIELD_CHECK(SelectionBucket, First,0); FIELD_CHECK(SelectionBucket, Last,8);
struct Selections { std::uint8_t Unknown00[0xd60]; SelectionNode* Head; std::uint64_t Size; SelectionBucket* Buckets; std::uint8_t Unknownd78[16]; std::uint64_t Mask; };
FIELD_CHECK(Selections, Head,0xd60); FIELD_CHECK(Selections, Buckets,0xd70); FIELD_CHECK(Selections, Mask,0xd88);
struct SavedRecord { game_stl::String Name; std::uint32_t Value; std::uint8_t Unknown24[4]; };
FIELD_CHECK(SavedRecord, Name,0); FIELD_CHECK(SavedRecord, Value,0x20); static_assert(sizeof(SavedRecord)==0x28);
struct SavedRecords { std::uint8_t Unknown00[0x28]; SavedRecord* First; SavedRecord* Last; };
FIELD_CHECK(SavedRecords, First,0x28); FIELD_CHECK(SavedRecords, Last,0x30);
struct NamedData { std::uint8_t Unknown00[0x4e]; std::uint8_t Enabled; std::uint8_t Unknown4f[0x11]; game_stl::String Name; };
FIELD_CHECK(NamedData, Enabled,0x4e); FIELD_CHECK(NamedData, Name,0x60);
struct ModelOwner { std::uint8_t Unknown00[0x2a0]; void* Model; std::uint8_t Unknown2a8[0x28]; void* Objects; };
FIELD_CHECK(ModelOwner, Model,0x2a0); FIELD_CHECK(ModelOwner, Objects,0x2d0);
struct NamedObject { std::uint8_t Unknown00[0x10]; ModelOwner* Owner; std::uint8_t Unknown18[8]; NamedData* Data; std::uint8_t Unknown28[0x68]; std::int32_t CachedIndex; };
FIELD_CHECK(NamedObject, Owner,0x10); FIELD_CHECK(NamedObject, Data,0x20); FIELD_CHECK(NamedObject, CachedIndex,0x90);
void Prepare_Name(char* out,const char* in) { do { *out++=*in; } while(*in++); }
void Upper_Strip(char* text) {
    foundation::Uppercase(text);
    if(auto* suffix=foundation::Find_Substring(text,".ALO")) *suffix=0;
}
struct NotifyTarget { std::uint8_t Unknown00[0x38]; std::uint8_t Signals[1]; };
FIELD_CHECK(NotifyTarget, Signals,0x38);
struct NotifyState { std::uint8_t Unknown00[0x40]; void* Target; void* TargetState; void* Alternate; std::uint8_t Unknown58[0x15]; std::uint8_t Dirty; std::uint8_t Unknown6e[0x3a]; void* RetainedA; std::uint8_t Unknownb0[0x10]; void* RetainedB; };
FIELD_CHECK(NotifyState, Target,0x40); FIELD_CHECK(NotifyState, TargetState,0x48); FIELD_CHECK(NotifyState, Alternate,0x50); FIELD_CHECK(NotifyState, Dirty,0x6d); FIELD_CHECK(NotifyState, RetainedA,0xa8); FIELD_CHECK(NotifyState, RetainedB,0xc0);
struct TargetState { std::uint8_t Unknown00[0x10]; void* Target; };
FIELD_CHECK(TargetState, Target,0x10);
void Detach(NotifyState* owner,void* target) {
    auto* signals=static_cast<NotifyTarget*>(target)->Signals;
    leaf::Find_Dword_Key_Or_Return_Self_JZ(statics::Signal_Generator(),signals,owner,0x28);
    leaf::Find_Dword_Key_Or_Return_Self_JZ(statics::Signal_Generator(),signals,owner,1);
}
struct Geometry { std::uint8_t Unknown00[0x78]; float X; float Y; std::uint8_t Unknown80[0xc]; float Angle; std::uint8_t Unknown90[0x208]; void* Type; };
FIELD_CHECK(Geometry, X,0x78); FIELD_CHECK(Geometry, Y,0x7c); FIELD_CHECK(Geometry, Angle,0x8c); FIELD_CHECK(Geometry, Type,0x298);
struct CachedHolder { std::uint8_t Unknown00[0x68]; std::uint8_t Value[0x30]; };
FIELD_CHECK(CachedHolder, Value,0x68);
struct CacheOwner { std::uint8_t Unknown00[0x58]; std::int32_t Id; std::uint8_t Unknown5c[0x5c]; CachedHolder* Holder; };
FIELD_CHECK(CacheOwner, Id,0x58); FIELD_CHECK(CacheOwner, Holder,0xb8);
struct PlayerFlags { std::uint8_t Unknown00[0x108]; std::uint8_t Disabled; };
FIELD_CHECK(PlayerFlags, Disabled,0x108);
struct Player { std::uint8_t Unknown00[0x68]; PlayerFlags* Flags; };
FIELD_CHECK(Player, Flags,0x68);
struct ObjectList { std::uint8_t Unknown00[8]; NamedObject** Items; std::int32_t Count; };
FIELD_CHECK(ObjectList, Items,8); FIELD_CHECK(ObjectList, Count,0x10);
struct Resource { std::uint8_t Unknown00[0x30]; std::uint8_t Flags; };
FIELD_CHECK(Resource, Flags,0x30);
struct KeyNode { KeyNode* Next; KeyNode* Previous; std::uint8_t Flag; std::uint8_t Unknown11[3]; std::int32_t Time; std::uint32_t Hash; std::uint8_t Unknown1c[4]; leaf_h::RecordKey Key; };
FIELD_CHECK(KeyNode, Next,0); FIELD_CHECK(KeyNode, Previous,8); FIELD_CHECK(KeyNode, Flag,0x10); FIELD_CHECK(KeyNode, Time,0x14); FIELD_CHECK(KeyNode, Hash,0x18); FIELD_CHECK(KeyNode, Key,0x20); static_assert(sizeof(KeyNode)==0x40);
struct KeyList { KeyNode* Head; std::uint64_t Size; };
FIELD_CHECK(KeyList, Head,0); FIELD_CHECK(KeyList, Size,8);
struct ScoreType { std::uint8_t Unknown00[0xdec]; float Score; };
FIELD_CHECK(ScoreType, Score,0xdec);
struct ScoredObject { std::uint8_t Unknown00[0x298]; ScoreType* Type; };
FIELD_CHECK(ScoredObject, Type,0x298);
struct ScoreNode { ScoreNode* Left; ScoreNode* Parent; ScoreNode* Right; std::uint8_t Color; std::uint8_t Nil; std::uint8_t Unknown1a[14]; ScoredObject* Object; };
FIELD_CHECK(ScoreNode, Left,0); FIELD_CHECK(ScoreNode, Parent,8); FIELD_CHECK(ScoreNode, Right,0x10); FIELD_CHECK(ScoreNode, Nil,0x19); FIELD_CHECK(ScoreNode, Object,0x28);
struct ScoreMap { ScoreNode* Head; };
FIELD_CHECK(ScoreMap, Head,0);
struct NamedGrid { std::uint8_t Unknown00[8]; void* Left; void* Right; void* Up; void* Down; };
FIELD_CHECK(NamedGrid, Left,8); FIELD_CHECK(NamedGrid, Right,0x10); FIELD_CHECK(NamedGrid, Up,0x18); FIELD_CHECK(NamedGrid, Down,0x20);
struct TextureOwner { std::uint8_t Unknown00[0x1820]; game_stl::String Name; };
FIELD_CHECK(TextureOwner, Name,0x1820);
std::uint32_t Large_Texture(void* unused,void* object,bool fourth) {
    auto* owner=static_cast<TextureOwner*>(leaf::Tail_To_1403973b0_If_Nonnull(unused,object));
    game_stl::String name;
    leaf::Copy_String_Construct(&name,&owner->Name);
    char buffer[128]{};
    std::memcpy(buffer,"big_\000",5);
    Prepare_Name(buffer+std::strlen(buffer),name.c_str());
    float a,b,c,d;
    leaf::Query_Texture_Region_CO(buffer,&a,&b,&c,&d);
    const bool result=(fourth?d:c)>=52.0f;
    if(name.Capacity>=16) game_stl::Deallocate_Bytes(name.Pointer,name.Capacity+1);
    return result ? 1u : 0u;
}
struct PathObject { std::uint8_t Unknown00[0x78]; float X; float Y; std::uint8_t Unknown80[0x28]; void* Path; };
FIELD_CHECK(PathObject, X,0x78); FIELD_CHECK(PathObject, Y,0x7c); FIELD_CHECK(PathObject, Path,0xa8);
struct PathTicket { std::uint8_t Unknown00[0x18]; std::uint8_t Entries[0x48]; std::uint32_t Index; };
FIELD_CHECK(PathTicket, Entries,0x18); FIELD_CHECK(PathTicket, Index,0x60);
struct DistanceOwner { std::uint8_t Unknown00[0x68]; LocomotorSubObject Distance; };
FIELD_CHECK(DistanceOwner, Distance,0x68);
struct Interpolation { std::uint8_t Unknown00[0x10]; std::uint8_t Accessor[0xa0]; float* First; float* Last; std::uint8_t Unknownc0[0x20]; std::int32_t* FirstKey; std::int32_t* LastKey; };
FIELD_CHECK(Interpolation, Accessor,0x10); FIELD_CHECK(Interpolation, First,0xb0); FIELD_CHECK(Interpolation, Last,0xb8); FIELD_CHECK(Interpolation, FirstKey,0xe0); FIELD_CHECK(Interpolation, LastKey,0xe8);
struct Tree { statics::TreeNodeLayout* Head; std::uint64_t Size; };
FIELD_CHECK(Tree, Head,0); FIELD_CHECK(Tree, Size,8);
struct MapGroup { std::uint8_t Unknown00[0x10]; Tree First; Tree Second; Tree Third; std::uint8_t Unknown40[0x90]; };
FIELD_CHECK(MapGroup, First,0x10); FIELD_CHECK(MapGroup, Second,0x20); FIELD_CHECK(MapGroup, Third,0x30); static_assert(sizeof(MapGroup)==0xd0);
void Clear_Tree(Tree* tree) {
    auto* head=tree->Head;
    auto* node=head->Parent;
    while(node->IsNil==0) {
        statics::Erase_Tree_Trivial<0x28>(tree,tree,node->Right);
        auto* left=node->Left;
        game_stl::Game_Delete(node,0x28);
        node=left;
    }
    head->Parent=head; head->Left=head; head->Right=head; tree->Size=0;
}
struct StringRecord { game_stl::String Text; std::uint64_t Other; };
FIELD_CHECK(StringRecord, Text,0); static_assert(sizeof(StringRecord)==0x28);
// DynamicVectorClass specializations confirmed by RTTI at their original vtables.
struct VectorHeaderKR { void* VTable; void* Data; std::uint64_t Counts; };
FIELD_CHECK(VectorHeaderKR, VTable,0); FIELD_CHECK(VectorHeaderKR, Data,8); FIELD_CHECK(VectorHeaderKR, Counts,16);
static_assert(sizeof(VectorHeaderKR)==0x18);
void Empty_Vector(VectorHeaderKR* vector,std::uintptr_t vtable) { reimpl::use_original_vtable(vector,vtable); vector->Data=nullptr; vector->Counts=0; }
void Empty_Wide(game_stl::WString* text) { text->Pointer=nullptr; text->Size=0; text->Capacity=7; }
void Empty_Narrow(game_stl::String* text) { text->Pointer=nullptr; text->Size=0; text->Capacity=15; }
struct NetworkStateKR {
    game_stl::WString Name;
    std::uint64_t Session;
    std::uint64_t InvalidToken;
    std::uint32_t State;
    std::uint8_t Unknown034[0x4];
    game_stl::WString Address;
    game_stl::WString Password;
    game_stl::WString Description;
    game_stl::WString Channel;
    std::uint8_t Unknown0b8[0xc];
    std::uint8_t Enabled;
    std::uint8_t Unknown0c5[0x3];
    VectorHeaderKR Players;
    VectorHeaderKR PendingPlayers;
    VectorHeaderKR RemovedPlayers;
    VectorHeaderKR AvailablePlayers;
    std::uint32_t PlayerState;
    std::uint8_t Unknown12c[0x4];
    std::uint8_t MutexA[16];
    std::uint8_t MutexB[16];
    std::uint16_t Flags;
    std::uint8_t Unknown152[0x6];
    VectorHeaderKR Packets;
    std::uint8_t PacketFlag;
    std::uint8_t Unknown171[0x3];
    std::uint8_t Selection[0x2c];
    std::uint64_t Pending0;
    std::uint64_t Pending1;
    std::uint64_t Pending2;
    std::uint64_t Pending3;
    std::uint64_t Pending4;
    std::uint64_t Pending5;
    std::uint64_t Pending6;
    std::uint64_t Pending7;
    std::uint8_t Unknown1e0[0x20];
    VectorHeaderKR Identifiers;
    std::uint32_t Sequence;
    std::uint8_t Unknown21c[0x4];
    std::uint32_t Elapsed;
    std::uint32_t Timeout;
    std::uint16_t StatusFlags;
    std::uint8_t Unknown22a[0x6];
    VectorHeaderKR Positions;
    std::uint64_t LastPosition;
};
FIELD_CHECK(NetworkStateKR, Name, 0x0);
FIELD_CHECK(NetworkStateKR, Session, 0x20);
FIELD_CHECK(NetworkStateKR, InvalidToken, 0x28);
FIELD_CHECK(NetworkStateKR, State, 0x30);
FIELD_CHECK(NetworkStateKR, Address, 0x38);
FIELD_CHECK(NetworkStateKR, Password, 0x58);
FIELD_CHECK(NetworkStateKR, Description, 0x78);
FIELD_CHECK(NetworkStateKR, Channel, 0x98);
FIELD_CHECK(NetworkStateKR, Enabled, 0xc4);
FIELD_CHECK(NetworkStateKR, Players, 0xc8);
FIELD_CHECK(NetworkStateKR, PendingPlayers, 0xe0);
FIELD_CHECK(NetworkStateKR, RemovedPlayers, 0xf8);
FIELD_CHECK(NetworkStateKR, AvailablePlayers, 0x110);
FIELD_CHECK(NetworkStateKR, PlayerState, 0x128);
FIELD_CHECK(NetworkStateKR, MutexA, 0x130);
FIELD_CHECK(NetworkStateKR, MutexB, 0x140);
FIELD_CHECK(NetworkStateKR, Flags, 0x150);
FIELD_CHECK(NetworkStateKR, Packets, 0x158);
FIELD_CHECK(NetworkStateKR, PacketFlag, 0x170);
FIELD_CHECK(NetworkStateKR, Selection, 0x174);
FIELD_CHECK(NetworkStateKR, Pending0, 0x1a0);
FIELD_CHECK(NetworkStateKR, Pending1, 0x1a8);
FIELD_CHECK(NetworkStateKR, Pending2, 0x1b0);
FIELD_CHECK(NetworkStateKR, Pending3, 0x1b8);
FIELD_CHECK(NetworkStateKR, Pending4, 0x1c0);
FIELD_CHECK(NetworkStateKR, Pending5, 0x1c8);
FIELD_CHECK(NetworkStateKR, Pending6, 0x1d0);
FIELD_CHECK(NetworkStateKR, Pending7, 0x1d8);
FIELD_CHECK(NetworkStateKR, Identifiers, 0x200);
FIELD_CHECK(NetworkStateKR, Sequence, 0x218);
FIELD_CHECK(NetworkStateKR, Elapsed, 0x220);
FIELD_CHECK(NetworkStateKR, Timeout, 0x224);
FIELD_CHECK(NetworkStateKR, StatusFlags, 0x228);
FIELD_CHECK(NetworkStateKR, Positions, 0x230);
FIELD_CHECK(NetworkStateKR, LastPosition, 0x248);
struct TutorialStateKR {
    void* Owner;
    std::uint8_t Unknown008[0x8];
    VectorHeaderKR Events;
    VectorHeaderKR PendingEvents;
    std::uint16_t EnabledFlags;
    std::uint8_t EventFlag;
    std::uint8_t Unknown043[0x2d];
    std::uint16_t StateFlags;
    std::uint8_t StateFlag;
    std::uint8_t Unknown073[0x1];
    float Weight;
    std::uint8_t Unknown078[0x8];
    void* Current;
    std::uint64_t InvalidId;
    VectorHeaderKR Ships;
    VectorHeaderKR PendingShips;
    VectorHeaderKR Factions;
    std::uint64_t NameState;
    game_stl::String Name;
    game_stl::String Description;
    std::uint8_t TriggerFlag;
    std::uint8_t Unknown121[0x7];
    game_stl::String Trigger;
    std::uint8_t Unknown148[0x8];
    game_stl::String Target;
    std::uint8_t TargetFlag;
    std::uint8_t Unknown171[0x7];
    game_stl::String Message;
    std::uint8_t Unknown198[0x8];
    game_stl::String Hint;
    std::uint8_t Unknown1c0[0x10];
    std::uint8_t MessageFlag;
    std::uint8_t Unknown1d1[0xf];
    std::uint8_t Active;
    std::uint8_t Unknown1e1[0x13];
    std::uint16_t ActionFlags;
    std::uint8_t Unknown1f6[0x2];
    game_stl::String Action;
    std::uint8_t Unknown218[0x8];
    std::uint64_t Link0;
    std::uint64_t Link1;
    std::uint64_t Link2;
    std::uint64_t Link3;
    std::uint8_t Unknown240[0x28];
    VectorHeaderKR Names;
    VectorHeaderKR Objects;
    std::uint32_t ObjectFlags;
    std::uint16_t ObjectFlags2;
    std::uint8_t ObjectFlag;
    std::uint8_t Unknown29f[0x1];
    VectorHeaderKR ObjectList0;
    VectorHeaderKR ObjectList1;
    VectorHeaderKR ObjectList2;
    VectorHeaderKR ObjectList3;
    VectorHeaderKR ObjectList4;
};
FIELD_CHECK(TutorialStateKR, Owner, 0x0);
FIELD_CHECK(TutorialStateKR, Events, 0x10);
FIELD_CHECK(TutorialStateKR, PendingEvents, 0x28);
FIELD_CHECK(TutorialStateKR, EnabledFlags, 0x40);
FIELD_CHECK(TutorialStateKR, EventFlag, 0x42);
FIELD_CHECK(TutorialStateKR, StateFlags, 0x70);
FIELD_CHECK(TutorialStateKR, StateFlag, 0x72);
FIELD_CHECK(TutorialStateKR, Weight, 0x74);
FIELD_CHECK(TutorialStateKR, Current, 0x80);
FIELD_CHECK(TutorialStateKR, InvalidId, 0x88);
FIELD_CHECK(TutorialStateKR, Ships, 0x90);
FIELD_CHECK(TutorialStateKR, PendingShips, 0xa8);
FIELD_CHECK(TutorialStateKR, Factions, 0xc0);
FIELD_CHECK(TutorialStateKR, NameState, 0xd8);
FIELD_CHECK(TutorialStateKR, Name, 0xe0);
FIELD_CHECK(TutorialStateKR, Description, 0x100);
FIELD_CHECK(TutorialStateKR, TriggerFlag, 0x120);
FIELD_CHECK(TutorialStateKR, Trigger, 0x128);
FIELD_CHECK(TutorialStateKR, Target, 0x150);
FIELD_CHECK(TutorialStateKR, TargetFlag, 0x170);
FIELD_CHECK(TutorialStateKR, Message, 0x178);
FIELD_CHECK(TutorialStateKR, Hint, 0x1a0);
FIELD_CHECK(TutorialStateKR, MessageFlag, 0x1d0);
FIELD_CHECK(TutorialStateKR, Active, 0x1e0);
FIELD_CHECK(TutorialStateKR, ActionFlags, 0x1f4);
FIELD_CHECK(TutorialStateKR, Action, 0x1f8);
FIELD_CHECK(TutorialStateKR, Link0, 0x220);
FIELD_CHECK(TutorialStateKR, Link1, 0x228);
FIELD_CHECK(TutorialStateKR, Link2, 0x230);
FIELD_CHECK(TutorialStateKR, Link3, 0x238);
FIELD_CHECK(TutorialStateKR, Names, 0x268);
FIELD_CHECK(TutorialStateKR, Objects, 0x280);
FIELD_CHECK(TutorialStateKR, ObjectFlags, 0x298);
FIELD_CHECK(TutorialStateKR, ObjectFlags2, 0x29c);
FIELD_CHECK(TutorialStateKR, ObjectFlag, 0x29e);
FIELD_CHECK(TutorialStateKR, ObjectList0, 0x2a0);
FIELD_CHECK(TutorialStateKR, ObjectList1, 0x2b8);
FIELD_CHECK(TutorialStateKR, ObjectList2, 0x2d0);
FIELD_CHECK(TutorialStateKR, ObjectList3, 0x2e8);
FIELD_CHECK(TutorialStateKR, ObjectList4, 0x300);
} // namespace

namespace leaf {
void Erase_Id_KR(void* self,std::uint32_t key) {
    auto* owner=static_cast<HashOwner*>(self);
    auto& bucket=owner->Buckets[static_cast<std::uint64_t>(static_cast<std::int64_t>(Hash_Id(key))) & owner->Mask];
    if(Find_Unsigned(bucket,owner->Head,key)==owner->Head) return;
    auto* node=Find_Unsigned(bucket,owner->Head,key);
    if(node==owner->Head) return;
    if(bucket.Last==node) { if(bucket.First==node) bucket.First=bucket.Last=owner->Head; else bucket.Last=node->Previous; }
    else if(bucket.First==node) bucket.First=node->Next;
    auto* next=node->Next;
    --owner->Size;
    node->Previous->Next=next;
    next->Previous=node->Previous;
    game_stl::Game_Delete(node,0x20);
}
REIMPL_REPLACE(0x14032ab70,leaf::Erase_Id_KR);

bool Evaluate_Conditions_KR(void* self,void* object,std::int32_t* failed) {
    auto* owner=static_cast<Conditions*>(self);
    void* component=static_cast<ComponentOwner*>(object)->Component;
    if(!component) return false;
    bool result=true;
    for(std::int32_t i=0;i<owner->Count;++i) {
        void* value=owner->Records[i].Value;
        if(!value) continue;
        if(failed) *failed=i;
        result=Has_Two_Lists_Containing_Key_Entry(component,reinterpret_cast<std::uintptr_t>(value));
        if(Linked(owner,i)) {
            do {
                if(i+1>=owner->Count) break;
                ++i;
                const bool linked=Linked(owner,i);
                value=owner->Records[i].Value;
                if(!result) result=value ? Has_Two_Lists_Containing_Key_Entry(component,reinterpret_cast<std::uintptr_t>(value)) : true;
                else if(!value) result=true;
                if(!linked) break;
            } while(true);
        }
        if(!result) return false;
    }
    return result;
}
REIMPL_REPLACE(0x1403706f0,leaf::Evaluate_Conditions_KR);

void* Select_Id_Choice_KR(void* self,std::int32_t key,std::int32_t variant,std::int32_t index) {
    if(key==1 && variant!=-1) key=static_cast<std::int32_t>(static_cast<std::uint32_t>(variant)+0x18);
    auto* owner=static_cast<Selections*>(self);
    auto& bucket=owner->Buckets[static_cast<std::uint64_t>(static_cast<std::int64_t>(Hash_Id(static_cast<std::uint32_t>(key))))&owner->Mask];
    auto* node=bucket.Last;
    if(node==owner->Head) return nullptr;
    while(node->Key>key) { if(node==bucket.First) return nullptr; node=node->Previous; }
    if(node->Key<key) return nullptr;
    if(!node) node=owner->Head;
    if(node==owner->Head || node->Count<=0 || index>=node->Count) return nullptr;
    if(index<0) index=node->Count==1 ? 0 : foundation::random_integer(engine::simulation::Random_State_Field<std::uint32_t>(),0,node->Count-1);
    return node->Choices[index].Value;
}
REIMPL_REPLACE(0x1403718f0,leaf::Select_Id_Choice_KR);

bool Save_Named_Records_KR(void* self,void* writer,std::uint8_t mode) {
    if(!writer) return false;
    if(mode==1) return true;
    auto* out=static_cast<ChunkWriterClass*>(writer);
    out->Begin_Chunk(4);
    void* identity=self;
    out->Begin_Micro_Chunk(4); out->Write(&identity,8,nullptr); out->End_Micro_Chunk();
    foundation::note_saved_identity(reinterpret_cast<std::uint64_t>(identity));
    identity=self;
    out->Begin_Micro_Chunk(5); out->Write(&identity,8,nullptr); out->End_Micro_Chunk();
    foundation::note_saved_identity(reinterpret_cast<std::uint64_t>(identity));
    out->End_Chunk(); out->Begin_Chunk(2);
    auto* owner=static_cast<SavedRecords*>(self);
    for(auto* record=owner->First;record!=owner->Last;++record) {
        out->Begin_Chunk(3); out->Begin_Micro_Chunk(2); out->Write_String(record->Name.c_str(),nullptr); out->End_Micro_Chunk();
        out->Begin_Micro_Chunk(3); out->Write(&record->Value,4,nullptr); out->End_Micro_Chunk(); out->End_Chunk();
    }
    out->End_Chunk(); return true;
}
REIMPL_REPLACE(0x14037d920,leaf::Save_Named_Records_KR);

void* Resolve_Named_Model_KR(void* self) {
    auto* owner=static_cast<NamedObject*>(self);
    if(!owner->Data || !owner->Data->Enabled || !owner->Owner || !owner->Owner->Model) return nullptr;
    void* model=game::Get_Hierarchy_Model(owner->Owner->Model);
    if(!model) return nullptr;
    game_stl::String name;
    Copy_String_Construct(&name,&owner->Data->Name);
    if(name.Size) {
        if(owner->CachedIndex<0) {
            char text[272]; Prepare_Name(text,name.c_str()); Upper_Strip(text);
            owner->CachedIndex=static_cast<std::int32_t>(Find_Resource_Name_Index_BS(model,text));
            if(owner->CachedIndex<0) { if(name.Capacity>=16) game_stl::Deallocate_Bytes(name.Pointer,name.Capacity+1); return nullptr; }
        }
        model=Pair16_Value_At(model,owner->CachedIndex);
    }
    if(name.Capacity>=16) game_stl::Deallocate_Bytes(name.Pointer,name.Capacity+1);
    return model;
}
REIMPL_REPLACE(0x140385cf0,leaf::Resolve_Named_Model_KR);

void Set_Target_State_KR(void* self,void* target,void* state) {
    if(target && state && static_cast<TargetState*>(state)->Target!=target) state=nullptr;
    auto* owner=static_cast<NotifyState*>(self);
    void* old=owner->Target;
    const auto before=owner->Dirty;
    const bool same_target=old==target;
    if(old) {
        owner->Target=nullptr;
        if(old!=owner->RetainedB && old!=owner->RetainedA && old!=owner->Alternate) Detach(owner,old);
        owner->TargetState=nullptr;
    }
    if(target) { Set_Slot_Notify_On_Change_Entry(self,target,&owner->Target); owner->TargetState=state; }
    else {
        old=owner->Alternate;
        if(old) {
            owner->Alternate=nullptr;
            if(old!=owner->RetainedB && old!=owner->RetainedA && old!=owner->Target) Detach(owner,old);
        }
    }
    owner->Dirty=0;
    if(before && (foundation::load_flag() || engine::application::space_trace::active))
        engine::application::space_trace::Observe_Firing_Reset(self,same_target,before,foundation::load_flag()!=0);
}
REIMPL_REPLACE(0x140387b70,leaf::Set_Target_State_KR);



void* Get_Cached_Owner_Value_KR(void* self) {
    auto& fallback=engine::production::Cached_Owner_Default(false);
    auto& enabled=engine::production::Cached_Owner_Default(true);
    auto* owner=static_cast<CacheOwner*>(self);
    if(owner->Holder) return owner->Holder->Value;
    if(owner->Id!=-1) {
        auto* player=static_cast<Player*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),owner->Id));
        if(!player->Flags->Disabled) {
            enabled.Weight=1.0f;enabled.Id=owner->Id;return &enabled;
        }
    }
    fallback.Weight=0.0f;fallback.Id=-1;return &fallback;
}
REIMPL_REPLACE(0x1403956c0,leaf::Get_Cached_Owner_Value_KR);

void Set_Model_Resource_Flags_KR(void* self,std::uint8_t flag) {
    auto* owner=static_cast<ModelOwner*>(self);
    if(!owner->Objects || !owner->Model) return;
    void* model=game::Get_Hierarchy_Model(owner->Model);
    if(!model) return;
    for(std::int32_t i=0;i<static_cast<ObjectList*>(owner->Objects)->Count;++i) {
        auto* data=static_cast<ObjectList*>(owner->Objects)->Items[i]->Data;
        if(data && data->Name.Size) {
            char text[272]; Prepare_Name(text,data->Name.c_str()); Upper_Strip(text);
            const auto index=Find_Resource_Name_Index_BS(model,text);
            if(index!=0xffffffffu) {
                auto* resource=static_cast<Resource*>(Pair16_Value_At(model,static_cast<std::int32_t>(index)));
                if(resource) { resource->Flags&=0xfe; resource->Flags|=flag; }
            }
        }
    }
}
REIMPL_REPLACE(0x1403a8140,leaf::Set_Model_Resource_Flags_KR);

bool Insert_Or_Update_Key_KR(void* self,const std::uint8_t* flag,const void* key,const char* text,float delay) {
    const auto time=Scale_Round_Plus_Base_Entry(self,delay);
    auto* list=static_cast<KeyList*>(self);
    for(auto* node=list->Head->Next;node!=list->Head;node=node->Next) {
        if(!leaf_h::Record_Key_Not_Equal(&node->Key,static_cast<const leaf_h::RecordKey*>(key))) {
            node->Flag=*flag; node->Time=time;
            node->Hash=text ? crc32_bytes_Entry(text,static_cast<std::uint32_t>(std::strlen(text)),0) : 0;
            return true;
        }
    }
    const auto value=*flag;
    leaf_h::RecordKey copy;
    Copy_Object_Key_Record_Entry(&copy,key);
    const auto hash=text ? crc32_bytes_Entry(text,static_cast<std::uint32_t>(std::strlen(text)),0) : 0;
    auto* head=list->Head;
    if(list->Size==0x3ffffffffffffff) { reimpl::call<void>(0x1407408dc,reimpl::at<const char>(0x1408182b0)); __assume(0); }
    auto* node=static_cast<KeyNode*>(game_stl::Game_New(0x40));
    node->Flag=value; node->Time=time; node->Hash=hash;
    Copy_Object_Key_Record_Entry(&node->Key,&copy);
    ++list->Size;
    auto* previous=head->Previous;
    node->Previous=previous; node->Next=head; head->Previous=node; previous->Next=node;
    Clear_Object_Key_Record(&copy);
    return true;
}
REIMPL_REPLACE(0x1403a8cb0,leaf::Insert_Or_Update_Key_KR);

void* Highest_Eligible_Score_KR(void*,void* map,void* object) {
    if(!static_cast<ComponentOwner*>(object)->Component || Object_Is_Visible_To_Owner_BU(object,-1) || !Flag_Bit16_With_Entry_Check_Entry(object,-1)) return nullptr;
    auto* head=static_cast<ScoreMap*>(map)->Head;
    ScoredObject* result=nullptr; float best=-1.0f;
    for(auto* node=head->Left;node!=head;) {
        auto* value=node->Object;
        if(value && value->Type && value->Type->Score>best) { result=value; best=value->Type->Score; }
        if(!node->Right->Nil) { node=node->Right; while(!node->Left->Nil) node=node->Left; }
        else { auto* parent=node->Parent; while(!parent->Nil && node==parent->Right) { node=parent; parent=parent->Parent; } node=parent; }
    }
    return result;
}
REIMPL_REPLACE(0x1403cff80,leaf::Highest_Eligible_Score_KR);

void Connect_Grid_Actions_KR(void* self) {
    for(std::int32_t id=0x79;id<=0xe0;++id) {
        auto* record=reinterpret_cast<NamedGrid*>(leaf_c::Global_Table72_Value(id));
        if(!record) continue;
        const char* name=Text_CStr_Or_Null_Entry(record);
        const int group=static_cast<signed char>(name[1])-0x30;
        const int x=static_cast<signed char>(name[4])+static_cast<signed char>(name[3])*10;
        const int y=static_cast<signed char>(name[6])+static_cast<signed char>(name[5])*10-0x210;
        char buffer[16]; const char* format="q%d_%.2d%.2d";
        Format_Narrow_Unbounded_Flagged_IY(buffer,format,group,x-0x211,y); record->Left=Find_Named_Action_CO(self,buffer);
        Format_Narrow_Unbounded_Flagged_IY(buffer,format,group,x-0x20f,y); record->Right=Find_Named_Action_CO(self,buffer);
        Format_Narrow_Unbounded_Flagged_IY(buffer,format,group,x-0x210,y-1); record->Up=Find_Named_Action_CO(self,buffer);
        Format_Narrow_Unbounded_Flagged_IY(buffer,format,group,x-0x210,y+1); record->Down=Find_Named_Action_CO(self,buffer);
    }
}
REIMPL_REPLACE(0x1403d0080,leaf::Connect_Grid_Actions_KR);
std::uint32_t Large_Texture_Height_KR(void* unused,void* object) { return Large_Texture(unused,object,true); }
REIMPL_REPLACE(0x1403d4190,leaf::Large_Texture_Height_KR);
std::uint32_t Large_Texture_Width_KR(void* unused,void* object) { return Large_Texture(unused,object,false); }
REIMPL_REPLACE(0x1403d4300,leaf::Large_Texture_Width_KR);

float Distance_Along_Path_KR(void* self,void* object) {
    if(!object) return 0;
    auto* owner=static_cast<PathObject*>(object);
    const float x=owner->X,y=owner->Y;
    auto* ticket=static_cast<PathTicket*>(collision::Collision_Last_Ticket(owner->Path));
    if(!ticket) return 0;
    const auto index=ticket->Index;
    auto* start=static_cast<float*>(Get_Entry_Clamped(ticket->Entries,index));
    const float sx=start[0],sy=start[1];
    // Get_Path_Segment_Delta writes XYZ, including the unused Z component.
    float delta[3];
    auto* distance=&static_cast<DistanceOwner*>(self)->Distance;
    if(!Get_Path_Segment_Delta(ticket,ticket->Index,delta)) return distance->Distance_At_Key(index,0);
    float normalized[2]={delta[0],delta[1]};
    const float length=foundation::Square_Root(delta[0]*delta[0]+delta[1]*delta[1]);
    float fraction=0;
    if(length!=0.0f) {
        Normalize_Vec2_Fast_Entry(normalized);
        const float dot=(normalized[0]*(x-sx)+normalized[1]*(y-sy))/length;
        // MINSS returns its second operand for NaN, so NaN remains NaN here.
        if(!(0.0f>dot)) fraction=dot<1.0f ? dot : (dot==dot ? 1.0f : dot);
    }
    return distance->Distance_At_Key(index,fraction);
}
REIMPL_REPLACE(0x14041afe0,leaf::Distance_Along_Path_KR);

float* Interpolate_Path_KR(void* self,float* out,void* enabled,float time) {
    if(!enabled) { out[0]=0;out[1]=0;out[2]=0;return out; }
    auto* owner=static_cast<Interpolation*>(self);
    const auto count=static_cast<std::int32_t>((reinterpret_cast<std::intptr_t>(owner->Last)-reinterpret_cast<std::intptr_t>(owner->First))/12);
    if(count==0) { out[0]=0;out[1]=0;out[2]=0;return out; }
    const float frame=time / engine::pathfinding::Path_Sample_Interval();
    const auto converted=_mm_cvttss_si64(_mm_set_ss(frame));
    auto index=static_cast<std::uint32_t>(count)-1;
    if(static_cast<std::uint32_t>(converted)<=index) index=static_cast<std::uint32_t>(converted);
    const auto keyCount=static_cast<std::uint32_t>((reinterpret_cast<std::intptr_t>(owner->LastKey)-reinterpret_cast<std::intptr_t>(owner->FirstKey))>>2);
    auto* first=static_cast<float*>(Get_Triple12_Or_Dummy_Entry(owner->Accessor,index));
    if(index<keyCount-1) {
        const float x=first[0],y=first[1],z=first[2];
        auto* second=static_cast<float*>(Get_Triple12_Or_Dummy_Entry(owner->Accessor,index+1));
        const float sx=second[0],sy=second[1],sz=second[2];
        const float t=time / engine::pathfinding::Path_Sample_Interval()-static_cast<float>(static_cast<std::uint64_t>(index));
        out[0]=x+(sx-x)*t; out[2]=(sz-z)*t+z; out[1]=(sy-y)*t+y;
    } else { out[0]=first[0]; const float y=first[1],z=first[2]; out[2]=z;out[1]=y; }
    return out;
}
REIMPL_REPLACE(0x14041b770,leaf::Interpolate_Path_KR);

void Clear_Five_Map_Groups_KR(void* self) {
    auto* groups=static_cast<MapGroup*>(self);
    for(int i=0;i<5;++i) { Clear_Tree(&groups[i].Third); Clear_Tree(&groups[i].Second); Clear_Tree(&groups[i].First); }
}
REIMPL_REPLACE(0x1404683c0,leaf::Clear_Five_Map_Groups_KR);

void* Destroy_String_Record_KR(void* self,std::uint32_t flags) {
    if(!(flags&2)) { Tidy_String_Member_Entry(self); if(flags&1) game_stl::Game_Delete(self,0x28); return self; }
    auto* count=static_cast<std::uint64_t*>(self)-1;
    auto* end=static_cast<StringRecord*>(self)+*count;
    for(auto n=*count;n;--n) { --end; game_stl::Tidy(&end->Text); }
    if(flags&1) foundation::Deallocate_Sized(count,*count*0x28+8);
    return count;
}
REIMPL_REPLACE(0x140478b80,leaf::Destroy_String_Record_KR);
} // namespace leaf

namespace leaf {
void* Construct_Network_State_KR(void* self) {return engine::net::Construct_Broadcaster(self);}

REIMPL_REPLACE(0x140332cd0,leaf::Construct_Network_State_KR);

// Native tutorial lifetime/dispatch: game/story/tutorial_state.cpp.
} // namespace leaf
