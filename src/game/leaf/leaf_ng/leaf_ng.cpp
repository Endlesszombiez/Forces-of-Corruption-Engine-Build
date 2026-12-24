#include "game/lua/script/member_map.hpp"
#include <stdexcept>
#include "game/modes/manager.hpp"
#include "game/foundation/name_references.hpp"
// Recovery group ng. Original names unknown; field layouts follow the assigned disassembly.
#include "game/players/registry_access.hpp"
#include "leaf_api_ng.hpp"
#include "core/hook.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_nb/leaf_api_nb.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_mv/leaf_api_mv.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/chunk/chunk_writer.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/collision/collision_common.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace {
// MSVC hash list/bucket layout: sentinel +8, size +10, buckets +18, mask +30.
struct DwordValue { std::uint32_t Key; std::uint32_t Value; };
struct ByteValue { std::uint32_t Key; std::uint8_t Value; std::uint8_t Padding[3]; };
struct QwordValue { std::uint32_t Key; std::uint32_t Padding; std::uint64_t Value; };
struct BlockValue { std::uint32_t Key; std::uint32_t Padding; std::uint64_t Value[4]; };
struct StringValue { game_stl::String Key; std::uint64_t Value; };
struct PairValue { std::uint64_t First; std::uint64_t Second; std::uint64_t Value; };
template<class V> struct Node { Node* Next; Node* Prev; V Data; };
template<class V> struct Bucket { Node<V>* First; Node<V>* Last; };
template<class V> struct Table {
    std::uint32_t Policy; float MaximumLoad; Node<V>* Head; std::uint64_t Size;
    game_stl::Vector<Bucket<V>> Buckets; std::uint64_t Mask; std::uint64_t BucketCount;
};
struct Result { void* NodePointer; std::uint8_t Inserted; };
static_assert(offsetof(DwordValue,Key)==0 && offsetof(DwordValue,Value)==4);
static_assert(offsetof(ByteValue,Key)==0 && offsetof(ByteValue,Value)==4);
static_assert(offsetof(QwordValue,Key)==0 && offsetof(QwordValue,Value)==8);
static_assert(offsetof(BlockValue,Key)==0 && offsetof(BlockValue,Value)==8);
static_assert(offsetof(StringValue,Key)==0 && offsetof(StringValue,Value)==0x20);
static_assert(offsetof(PairValue,First)==0 && offsetof(PairValue,Second)==8 && offsetof(PairValue,Value)==0x10);
static_assert(offsetof(Node<DwordValue>,Next)==0 && offsetof(Node<DwordValue>,Prev)==8 && offsetof(Node<DwordValue>,Data)==0x10);
static_assert(sizeof(Node<DwordValue>)==0x18 && sizeof(Node<ByteValue>)==0x18);
static_assert(sizeof(Node<QwordValue>)==0x20 && sizeof(Node<BlockValue>)==0x38);
static_assert(sizeof(Node<StringValue>)==0x38 && sizeof(Node<PairValue>)==0x28);
static_assert(offsetof(Bucket<DwordValue>,First)==0 && offsetof(Bucket<DwordValue>,Last)==8);
static_assert(offsetof(Table<DwordValue>,MaximumLoad)==4 && offsetof(Table<DwordValue>,Head)==8);
static_assert(offsetof(Table<DwordValue>,Size)==0x10 && offsetof(Table<DwordValue>,Buckets)==0x18);
static_assert(offsetof(Table<DwordValue>,Mask)==0x30 && offsetof(Table<DwordValue>,BucketCount)==0x38);
static_assert(offsetof(Result,NodePointer)==0 && offsetof(Result,Inserted)==8);
float Unsigned_Float(std::uint64_t value) {
    if ((value>>63)==0) return static_cast<float>(static_cast<std::int64_t>(value));
    const float half=static_cast<float>(static_cast<std::int64_t>((value>>1)|(value&1)));
    return half+half;
}
std::uint64_t Integer_Hash(std::uint32_t key) {
    const auto n=(key^0xdeadbeefU)&0x7fffffffU;
    const auto reduced=static_cast<std::int32_t>((n%127773)*16807-(n/127773)*2836);
    return static_cast<std::uint64_t>(static_cast<std::int64_t>(reduced<0 ? reduced+0x7fffffff : reduced));
}
[[noreturn]] void Length_Error() {
    reimpl::call<void>(0x1407408dc,reimpl::at<const char>(0x140800768));
    __assume(0);
}
template<class V> void Link(Table<V>* map,Node<V>* node,Node<V>* before,std::uint64_t hash) {
    auto* previous=before->Prev;
    ++map->Size;
    node->Next=before; node->Prev=previous; previous->Next=node; before->Prev=node;
    auto& bucket=map->Buckets.First[hash&map->Mask];
    if (bucket.First==map->Head) { bucket.First=node; bucket.Last=node; }
    else if (bucket.First==before) bucket.First=node;
    else if (bucket.Last==previous) bucket.Last=node;
}
template<bool Signed> bool Less(std::uint32_t a,std::uint32_t b) {
    if constexpr(Signed) return static_cast<std::int32_t>(a)<static_cast<std::int32_t>(b);
    else return a<b;
}
template<bool Signed,class V> Node<V>* Position(Table<V>* map,std::uint32_t key,std::uint64_t hash,Node<V>** found) {
    const auto& bucket=map->Buckets.First[hash&map->Mask];
    auto* n=bucket.Last; *found=nullptr;
    if(n==map->Head) return map->Head;
    while(Less<Signed>(key,n->Data.Key)) {
        if(n==bucket.First) return n;
        n=n->Prev;
    }
    if(!Less<Signed>(n->Data.Key,key)) *found=n;
    return n->Next;
}
// Mode 0 default value, 1 copied value, 2 member constructor, 3 whole 16-byte payload.
template<bool Signed,int Mode,class V> void* Insert(void* self,void* result,const void* source) {
    auto* map=static_cast<Table<V>*>(self); auto* out=static_cast<Result*>(result);
    const auto* input=static_cast<const V*>(source);
    const auto hash=Integer_Hash(input->Key);
    Node<V>* found;
    auto* before=Position<Signed>(map,input->Key,hash,&found);
    if(found) { out->NodePointer=found; out->Inserted=0; return result; }
    constexpr auto limit=std::uint64_t{0xffffffffffffffff}/sizeof(Node<V>);
    if(map->Size==limit) Length_Error();
    auto* node=static_cast<Node<V>*>(game_stl::Game_New(sizeof(Node<V>)));
    // Mode 2 owns a registered nested vector before the node is linked.
    // A failed constructor or bucket growth must not strand that prefix.
    struct Pending_Node {
        Node<V>* Value;bool Constructed=false;
        ~Pending_Node(){if constexpr(Mode==2){if(Value){if(Constructed)foundation::Unregister_Name_Reference_Vector(&Value->Data.Value);game_stl::Game_Delete(Value,sizeof(Node<V>));}}}
    } pending{node};
    if constexpr(Mode==3) std::memcpy(&node->Data,source,sizeof(V));
    else {
        node->Data.Key=input->Key;
        if constexpr(Mode==2) {leaf::Construct_NameRef_Vector_Register_Flag(&node->Data.Value);pending.Constructed=true;}
        else if constexpr(Mode==0) node->Data.Value=0;
        else if constexpr(sizeof(V)==sizeof(BlockValue)) {
            // Two MOVUPS loads/stores, preserving the original read/write order.
            std::memcpy(&node->Data.Value[0],&input->Value[0],16);
            std::memcpy(&node->Data.Value[2],&input->Value[2],16);
        } else node->Data.Value=input->Value;
    }
    if(Unsigned_Float(map->Size+1)/Unsigned_Float(map->BucketCount)>map->MaximumLoad) {
        if constexpr(Signed) leaf::Grow_Integer_Table_NB(map);
        else leaf::Grow_Dword_Table_NB(map);
        before=Position<Signed>(map,node->Data.Key,hash,&found);
    }
    Link(map,node,before,hash);pending.Value=nullptr;
    out->NodePointer=node; out->Inserted=1; return result;
}
Node<PairValue>* Pair_Position(Table<PairValue>* map,const PairValue& key,std::uint64_t hash,Node<PairValue>** found) {
    auto& bucket=map->Buckets.First[hash&map->Mask]; auto* n=bucket.Last; *found=nullptr;
    if(n==map->Head) return map->Head;
    while(key.First<n->Data.First || (key.First==n->Data.First && key.Second<n->Data.Second)) {
        if(n==bucket.First) return n;
        n=n->Prev;
    }
    if(key.First==n->Data.First && key.Second==n->Data.Second) *found=n;
    return n->Next;
}
} // namespace
namespace leaf {
void* Find_Or_Insert_String_Qword_NG(void* self,const void* key) {
    auto* map=static_cast<Table<StringValue>*>(self);
    const auto hash=static_cast<std::uint64_t>(engine::lua::Member_Name_Hash(*static_cast<const game_stl::String*>(key)));
    struct Search { Node<StringValue>* Before; Node<StringValue>* Found; };
    static_assert(sizeof(Search)==16 && offsetof(Search,Before)==0 && offsetof(Search,Found)==8);
    Search position;
    Find_String_Hash_Position_KO(self,&position,key,hash);
    auto* node=position.Found;
    if(node) return &node->Data.Value;
    if(map->Size==0x492492492492492ULL) throw std::length_error("String hash map too long");
    node=static_cast<Node<StringValue>*>(game_stl::Game_New(0x38));
    node->Data.Key={};node->Data.Key.Capacity=15;
    struct Pending {Node<StringValue>* Value;~Pending(){if(Value){game_stl::Tidy(&Value->Data.Key);game_stl::Game_Delete(Value,0x38);}}} pending{node};
    Copy_String_Construct(&node->Data.Key,key);
    node->Data.Value=0;
    if(Unsigned_Float(map->Size+1)/Unsigned_Float(map->BucketCount)>map->MaximumLoad) {
        Grow_String_Table_NB(self);
        Search next;
        const auto* returned=static_cast<const Search*>(Find_String_Hash_Position_KO(self,&next,&node->Data.Key,hash));
        position=*returned;
    }
    Link(map,node,position.Before,hash);pending.Value=nullptr;
    return &node->Data.Value;
}
REIMPL_REPLACE(0x140254890,leaf::Find_Or_Insert_String_Qword_NG);
void* Insert_Pair_Qword_NG(void* self,void* result,const void* source) {
    auto* map=static_cast<Table<PairValue>*>(self); auto* out=static_cast<Result*>(result);
    const auto* input=static_cast<const PairValue*>(source);
    auto* node=static_cast<Node<PairValue>*>(game_stl::Game_New(0x28));
    node->Data.First=input->First; node->Data.Second=input->Second; node->Data.Value=input->Value;
    const auto hash=(node->Data.Second^0xdeadbeefULL)+(node->Data.First^0xdeadbeefULL);
    Node<PairValue>* found;
    auto* before=Pair_Position(map,node->Data,hash,&found);
    if(found) {
        out->NodePointer=found; out->Inserted=0;
        if(node) game_stl::Game_Delete(node,0x28);
        return result;
    }
    if(map->Size==0x666666666666666ULL) {game_stl::Game_Delete(node,0x28);Length_Error();}
    if(Unsigned_Float(map->Size+1)/Unsigned_Float(map->BucketCount)>map->MaximumLoad) {
        try{Grow_Pair_Table_NB(self);}catch(...){game_stl::Game_Delete(node,0x28);throw;}before=Pair_Position(map,node->Data,hash,&found);
    }
    Link(map,node,before,hash); out->NodePointer=node; out->Inserted=1; return result;
}
REIMPL_REPLACE(0x140257ab0,leaf::Insert_Pair_Qword_NG);
void* Insert_Signed_Default_Byte_NG(void* self,void* result,const void* key) { return Insert<true,0,ByteValue>(self,result,key); }
REIMPL_REPLACE(0x14035a100,leaf::Insert_Signed_Default_Byte_NG);
void* Insert_Signed_Byte_NG(void* self,void* result,const void* value) { return Insert<true,1,ByteValue>(self,result,value); }
REIMPL_REPLACE(0x14035a370,leaf::Insert_Signed_Byte_NG);
void* Insert_Unsigned_Default_Dword_NG(void* self,void* result,const void* key) { return Insert<false,0,DwordValue>(self,result,key); }
REIMPL_REPLACE(0x1403b4d40,leaf::Insert_Unsigned_Default_Dword_NG);
void* Insert_Unsigned_Dword_NG(void* self,void* result,const void* value) { return Insert<false,1,DwordValue>(self,result,value); }
REIMPL_REPLACE(0x1403b4fa0,leaf::Insert_Unsigned_Dword_NG);
void* Insert_Signed_Block_NG(void* self,void* result,const void* value) { return Insert<true,1,BlockValue>(self,result,value); }
REIMPL_REPLACE(0x1404d1c30,leaf::Insert_Signed_Block_NG);
void Insert_Signed_Qword_Range_NG(void* self,void* first,void* last) {
    for(auto* node=static_cast<Node<QwordValue>*>(first);node!=last;node=node->Next) {
        Result result; Insert<true,3,QwordValue>(self,&result,&node->Data);
    }
}
REIMPL_REPLACE(0x1404e1500,leaf::Insert_Signed_Qword_Range_NG);
void* Insert_Signed_NameRef_NG(void* self,void* result,const void* key) { return Insert<true,2,BlockValue>(self,result,key); }
REIMPL_REPLACE(0x140515680,leaf::Insert_Signed_NameRef_NG);
void* Insert_Signed_Qword_NG(void* self,void* result,const void* value) { return Insert<true,1,QwordValue>(self,result,value); }
REIMPL_REPLACE(0x140610750,leaf::Insert_Signed_Qword_NG);
} // namespace leaf

namespace {
// Owner's per-object byte map at +180; entity ID is +50 (140423fe0).
struct ByteMapOwner { std::uint8_t Padding[0x180]; Table<ByteValue> States; };
struct IdObject { std::uint8_t Padding[0x50]; std::uint32_t Id; };
static_assert(offsetof(ByteMapOwner,States)==0x180 && offsetof(IdObject,Id)==0x50);
// The list at +18 stores dword -> owner pairs; the vector at +50 stores collections.
struct SaveNode { SaveNode* Next; SaveNode* Prev; std::uint32_t Key; std::uint32_t Padding; void* Value; };
struct SaveOwner {
    std::uint8_t Padding[0x18]; SaveNode* Head; std::uint8_t Padding20[0x30];
    game_stl::Vector<void*> Collections;
};
static_assert(offsetof(SaveNode,Next)==0 && offsetof(SaveNode,Key)==0x10 && offsetof(SaveNode,Value)==0x18);
static_assert(offsetof(SaveOwner,Head)==0x18 && offsetof(SaveOwner,Collections)==0x50);
// 140374590: owner tables have 40-byte records, each with a 16-byte entry array.
struct CostOwner;
struct CostEntry { std::uint64_t Unknown; CostOwner* Object; };
struct CostRecord { std::uint64_t Key; std::uint64_t Unknown; CostEntry* Entries; std::int32_t Count; std::uint8_t Padding[12]; };
struct CostOwner {
    std::uint8_t Padding[0x9b8]; game_stl::Vector<CostRecord> Normal;
    game_stl::Vector<CostRecord> Alternate; std::uint8_t Padding9e8[8];
    CostOwner* Owner; std::int32_t NormalCost; std::int32_t AlternateCost;
    std::uint8_t PaddingA00[8]; float Multiplier;
};
struct CostEntity {
    std::uint8_t Padding[0x58]; std::int32_t PlayerId; std::uint8_t Padding5c[0x23c];
    CostOwner* Owner; std::uint8_t Padding2a0[0x10]; CostEntity* Related;
};
struct PlayerKey { std::uint8_t Padding[0x68]; std::uint64_t Key; };
static_assert(sizeof(CostEntry)==0x10 && offsetof(CostEntry,Object)==8);
static_assert(sizeof(CostRecord)==0x28 && offsetof(CostRecord,Key)==0 && offsetof(CostRecord,Entries)==0x10 && offsetof(CostRecord,Count)==0x18);
static_assert(offsetof(CostOwner,Normal)==0x9b8 && offsetof(CostOwner,Alternate)==0x9d0);
static_assert(offsetof(CostOwner,Owner)==0x9f0 && offsetof(CostOwner,NormalCost)==0x9f8 && offsetof(CostOwner,AlternateCost)==0x9fc);
static_assert(offsetof(CostOwner,Multiplier)==0xa08);
static_assert(offsetof(CostEntity,PlayerId)==0x58 && offsetof(CostEntity,Owner)==0x298 && offsetof(CostEntity,Related)==0x2b0);
static_assert(offsetof(PlayerKey,Key)==0x68);
game_stl::Vector<CostRecord>& Cost_Table(CostOwner* owner) {
    const bool alternate=leaf::Is_Unblocked_Tactical_Owner_NA(engine::modes::Manager_Field<void,0x0>());
    if(alternate || *engine::modes::Manager_Field<std::uint8_t,0xb0>()==1) return owner->Alternate;
    return owner->Normal;
}
} // namespace
namespace leaf {
void Set_Object_Byte_State_NG(void* self,void* object,std::uint8_t state) {
    if(!object) return;
    auto* owner=static_cast<ByteMapOwner*>(self); auto* entity=static_cast<IdObject*>(object);
    auto* map=&owner->States;
    Node<ByteValue>* found;
    Position<true>(map,entity->Id,Integer_Hash(entity->Id),&found);
    if(found && found!=map->Head) {
        auto& bucket=map->Buckets.First[Integer_Hash(found->Data.Key)&map->Mask];
        if(bucket.Last==found) {
            if(bucket.First==found) { bucket.First=map->Head; bucket.Last=map->Head; }
            else bucket.Last=found->Prev;
        } else if(bucket.First==found) bucket.First=found->Next;
        auto* next=found->Next;
        --map->Size;
        found->Prev->Next=next;
        next->Prev=found->Prev;
        game_stl::Game_Delete(found,0x18);
    }
    ByteValue value; value.Key=entity->Id; value.Value=state;
    Result result;
    Insert_Signed_Byte_MV(map,&result,&value);
}
REIMPL_REPLACE(0x140423fe0,leaf::Set_Object_Byte_State_NG);
std::uint8_t Save_Owner_Collections_NG(void* self,void* output) {
    auto* owner=static_cast<SaveOwner*>(self); auto* writer=static_cast<ChunkWriterClass*>(output);
    std::uint8_t success=static_cast<std::uint8_t>(writer->Begin_Chunk(6))&1;
    std::uint64_t saved=reinterpret_cast<std::uint64_t>(self);
    success &= static_cast<std::uint8_t>(writer->Begin_Micro_Chunk(7));
    success &= static_cast<std::uint8_t>(writer->Write(&saved,8,nullptr));
    success &= static_cast<std::uint8_t>(writer->End_Micro_Chunk());
    foundation::note_saved_identity(saved);
    success &= static_cast<std::uint8_t>(writer->End_Chunk());
    success &= static_cast<std::uint8_t>(writer->Begin_Chunk(0));
    std::uint32_t i=0;
    if(owner->Collections.Last-owner->Collections.First!=0) {
        do {
            auto* collection=owner->Collections.First[i];
            if(collection) {
                success &= static_cast<std::uint8_t>(writer->Begin_Chunk(1));
                success &= static_cast<std::uint8_t>(Save_Spatial_Collection_MV(collection,writer));
                success &= static_cast<std::uint8_t>(writer->End_Chunk());
            }
            ++i;
        } while(static_cast<std::uint64_t>(i)<static_cast<std::uint64_t>(owner->Collections.Last-owner->Collections.First));
    }
    success &= static_cast<std::uint8_t>(writer->End_Chunk());
    success &= static_cast<std::uint8_t>(writer->Begin_Chunk(2));
    for(auto* n=owner->Head->Next;n!=owner->Head;n=n->Next) {
        auto* value=n->Value;
        // The original reuses the identity local, overwriting only its low dword.
        saved=(saved&0xffffffff00000000ULL)|n->Key;
        success &= static_cast<std::uint8_t>(writer->Begin_Chunk(3));
        success &= static_cast<std::uint8_t>(writer->Begin_Chunk(4));
        success &= static_cast<std::uint8_t>(writer->Begin_Micro_Chunk(0));
        success &= static_cast<std::uint8_t>(writer->Write(&saved,4,nullptr));
        success &= static_cast<std::uint8_t>(writer->End_Micro_Chunk());
        success &= static_cast<std::uint8_t>(writer->End_Chunk());
        success &= static_cast<std::uint8_t>(writer->Begin_Chunk(5));
        // 140539750 has a private local object type and no public declaration.
        success &= static_cast<std::uint8_t>(reimpl::original<bool(*)(void*,ChunkWriterClass*)>(0x140539750)(value,writer));
        success &= static_cast<std::uint8_t>(writer->End_Chunk());
        success &= static_cast<std::uint8_t>(writer->End_Chunk());
    }
    return static_cast<std::uint8_t>(writer->End_Chunk())&success;
}
REIMPL_REPLACE(0x140539930,leaf::Save_Owner_Collections_NG);
std::int32_t Related_Owner_Cost_NG(void* self,void* object) {
    auto* owner=static_cast<CostOwner*>(self); auto* entity=static_cast<CostEntity*>(object);
    if(!entity || entity->Owner!=owner || !entity->Related) return 0;
    auto* related=entity->Related;
    auto* player=static_cast<PlayerKey*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),entity->PlayerId));
    const std::uint64_t key=player ? player->Key : 0;
    auto& initial=Cost_Table(related->Owner);
    std::int32_t count=0;
    if(!key) count=static_cast<std::int32_t>(initial.Last-initial.First);
    else {
        const auto records=static_cast<std::int32_t>(initial.Last-initial.First);
        for(std::int32_t i=0;i<records;++i) {
            if(initial.First[i].Key==key) { count=initial.First[i].Count; break; }
        }
    }
    for(std::int64_t i=0;i<count;++i) {
        auto& table=Cost_Table(related->Owner);
        const auto records=static_cast<std::int32_t>(table.Last-table.First);
        for(std::int32_t j=0;j<records;++j) {
            if(table.First[j].Key!=key) continue;
            auto* candidate=table.First[j].Entries[i].Object;
            if(candidate && candidate->Owner==entity->Owner) {
                const bool alternate=Is_Unblocked_Tactical_Owner_NA(engine::modes::Manager_Field<void,0x0>());
                std::int32_t cost;
                if(alternate) cost=candidate->AlternateCost;
                else { cost=candidate->NormalCost; if(cost<1) cost=candidate->AlternateCost; }
                const auto rounded=Round_Float_To_Int(static_cast<float>(cost)*owner->Multiplier);
                return rounded<0 ? 0 : rounded;
            }
            break;
        }
    }
    return 0;
}
REIMPL_REPLACE(0x140374590,leaf::Related_Owner_Cost_NG);
} // namespace leaf
