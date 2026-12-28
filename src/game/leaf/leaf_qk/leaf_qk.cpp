#include "game/leaf/leaf_o/leaf_api_o.hpp"
#include "game/leaf/leaf_gl/leaf_api_gl.hpp"
#include "game/leaf/leaf_ac/leaf_api_ac.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/collision/object_extents.hpp"
#include "game/foundation/story_flags.hpp"
#include "game/audio/weather_audio.hpp"
#include "game/signals/dispatcher_resources.hpp"
#include "game/render/trade_routes.hpp"
#include "game/modes/mode_vectors.hpp"
#include "game/gameobject/tactical_data.hpp"
#include <cmath>
#include <stdexcept>
#include "game/gameobject/lifetime_resources.hpp"
#include "game/gameobject/lifetime.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/string_case.hpp"
#include "game/foundation/math_runtime.hpp"
// Recovery group qk; original names unknown except RTTI class names.
#include "game/players/registry_access.hpp"
#include "leaf_api_qk.hpp"
#include "core/hook.hpp"
#include "game/behaviors/planet_query.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/static_templates.hpp"
#include "game/gameobject/game_object.hpp"
#include "game/ability/perceptual_evaluator.hpp"
#include "game/render/model_hierarchy.hpp"
#include "game/datapack/dp_f/locomotor_data_pack.hpp"
#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_ku/leaf_api_ku.hpp"
#include "game/leaf/leaf_kv/leaf_api_kv.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_jv/leaf_api_jv.hpp"
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
#include "game/leaf/leaf_la/leaf_api_la.hpp"
#include "game/leaf/leaf_oa/leaf_api_oa.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_pn/leaf_api_pn.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_nt/leaf_api_nt.hpp"
#include "game/leaf/leaf_nu/leaf_api_nu.hpp"
#include "game/leaf/leaf_lh/leaf_api_lh.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_ls/leaf_api_ls.hpp"
#include "game/leaf/leaf_mc/leaf_api_mc.hpp"
#include "game/leaf/leaf_pa/leaf_api_pa.hpp"
#include "game/leaf/leaf_im/leaf_api_im.hpp"
#include "game/leaf/leaf_fv/leaf_api_fv.hpp"
#include "game/leaf/leaf_qe/leaf_api_qe.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/leaf/leaf_og/leaf_api_og.hpp"
#include <bit>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <immintrin.h>

std::int64_t Name_Hash_Schrage(std::uint64_t,const std::string*);
namespace {
using game_stl::String;
using game_stl::Vector;
// MSVC hash list and bucket vector, established by the insertion/rehash instructions.
struct DwordPair { std::int32_t Key; std::uint32_t Value; };
struct IntString { std::int32_t Key; std::uint32_t Padding; String Value; };
struct StringWord { String Key; std::uint64_t Value; };
template<class T> struct Node { Node* Next; Node* Prev; T Value; };
template<class T> struct Bucket { Node<T>* First; Node<T>* Last; };
template<class T> struct Hash {
    std::uint32_t Policy; float MaxLoad; Node<T>* Head; std::uint64_t Size;
    Vector<Bucket<T>> Buckets; std::uint64_t Mask; std::uint64_t Count;
};
struct InsertResult { void* Node; std::uint8_t Inserted; std::uint8_t Padding[7]; };
struct FindResult { void* Before; void* Found; };
static_assert(offsetof(DwordPair,Key)==0 && offsetof(DwordPair,Value)==4);
static_assert(offsetof(IntString,Key)==0 && offsetof(IntString,Value)==8);
static_assert(offsetof(StringWord,Key)==0 && offsetof(StringWord,Value)==0x20);
static_assert(sizeof(Node<DwordPair>)==0x18 && sizeof(Node<IntString>)==0x38 && sizeof(Node<StringWord>)==0x38);
static_assert(offsetof(Node<DwordPair>,Next)==0 && offsetof(Node<DwordPair>,Prev)==8 && offsetof(Node<DwordPair>,Value)==0x10);
static_assert(offsetof(Node<IntString>,Value)==0x10 && offsetof(Node<StringWord>,Value)==0x10);
static_assert(offsetof(Bucket<DwordPair>,First)==0 && offsetof(Bucket<DwordPair>,Last)==8);
static_assert(offsetof(Hash<DwordPair>,Policy)==0 && offsetof(Hash<DwordPair>,MaxLoad)==4);
static_assert(offsetof(Hash<DwordPair>,Head)==8 && offsetof(Hash<DwordPair>,Size)==0x10);
static_assert(offsetof(Hash<DwordPair>,Buckets)==0x18 && offsetof(Hash<DwordPair>,Mask)==0x30 && offsetof(Hash<DwordPair>,Count)==0x38);
static_assert(offsetof(InsertResult,Node)==0 && offsetof(InsertResult,Inserted)==8 && sizeof(InsertResult)==16);
static_assert(offsetof(FindResult,Before)==0 && offsetof(FindResult,Found)==8 && sizeof(FindResult)==16);
std::uint64_t Integer_Hash(std::uint32_t key) {
    const std::uint32_t n=(key^0xdeadbeefU)&0x7fffffffU;
    const auto reduced=static_cast<std::int32_t>((n%127773)*16807-(n/127773)*2836);
    return static_cast<std::uint64_t>(static_cast<std::int64_t>(reduced<0?reduced+0x7fffffff:reduced));
}
float Unsigned_Float(std::uint64_t n) {
    if(n<0x8000000000000000ULL) return static_cast<float>(static_cast<std::int64_t>(n));
    const float half=static_cast<float>(static_cast<std::int64_t>((n>>1)|(n&1))); return half+half;
}
[[noreturn]] void Hash_Length_Error() {
    throw std::length_error("unordered_map/set too long");
}
template<class T> std::uint64_t Growth_Count(Hash<T>* map) {
    float desired=std::ceil(Unsigned_Float(map->Size+1)/map->MaxLoad);
    std::uint64_t high=0;
    if(desired>=9223372036854775808.0f) {
        desired-=9223372036854775808.0f;
        if(!(desired>=9223372036854775808.0f)) high=0x8000000000000000ULL;
    }
    auto count=static_cast<std::uint64_t>(_mm_cvttss_si64(_mm_set_ss(desired)))+high;
    if(count<8) count=8;
    auto old=map->Count;
    if(old<count) { if(old>=512) old=count; else { old*=8; if(old<count) old=count; } }
    return old;
}
template<class T> Node<T>* Integer_Position(Hash<T>* map,std::int32_t key,std::uint64_t hash,Node<T>** found) {
    auto& bucket=map->Buckets.First[hash&map->Mask]; auto* node=bucket.Last; *found=nullptr;
    if(node==map->Head) return map->Head;
    while(key<node->Value.Key) { if(node==bucket.First) return node; node=node->Prev; }
    if(node->Value.Key>=key) *found=node;
    return node->Next;
}
template<class T> void Link(Hash<T>* map,Node<T>* node,Node<T>* before,std::uint64_t hash) {
    auto* prev=before->Prev; ++map->Size;
    node->Next=before; node->Prev=prev; prev->Next=node; before->Prev=node;
    auto& bucket=map->Buckets.First[hash&map->Mask];
    if(bucket.First==map->Head) { bucket.First=node; bucket.Last=node; }
    else if(bucket.First==before) bucket.First=node;
    else if(bucket.Last==prev) bucket.Last=node;
}
template<class T> void* Insert_Integer(void* self,void* output,const void* source) {
    auto* map=static_cast<Hash<T>*>(self); auto* out=static_cast<InsertResult*>(output);
    const auto* value=static_cast<const T*>(source); const auto hash=Integer_Hash(static_cast<std::uint32_t>(value->Key));
    Node<T>* found; auto* before=Integer_Position(map,value->Key,hash,&found);
    if(found) { out->Node=found; out->Inserted=0; return output; }
    constexpr auto limit=sizeof(Node<T>)==0x38?0x492492492492492ULL:0xaaaaaaaaaaaaaaaULL;
    if(map->Size==limit) Hash_Length_Error();
    auto* node=static_cast<Node<T>*>(game_stl::Game_New(sizeof(Node<T>))); node->Value.Key=value->Key;
    if constexpr(sizeof(T)==sizeof(IntString))game_stl::Construct_Empty(&node->Value.Value);
    try {
    if constexpr(sizeof(T)==sizeof(IntString)) leaf::Copy_String_Construct(&node->Value.Value,&value->Value);
    else node->Value.Value=value->Value;
    if(Unsigned_Float(map->Size+1)/Unsigned_Float(map->Count)>map->MaxLoad) {
        leaf::Rehash_Integer_Table_KU(map,Growth_Count(map)); before=Integer_Position(map,node->Value.Key,hash,&found);
    }
    }catch(...){if constexpr(sizeof(T)==sizeof(IntString))game_stl::Tidy(&node->Value.Value);game_stl::Game_Delete(node,sizeof(Node<T>));throw;}
    Link(map,node,before,hash); out->Node=node; out->Inserted=1; return output;
}
template<bool Move> void* Insert_String(void* self,void* output,void* source) {
    auto* map=static_cast<Hash<StringWord>*>(self); auto* out=static_cast<InsertResult*>(output); auto* value=static_cast<StringWord*>(source);
    const auto hash=static_cast<std::uint64_t>(Name_Hash_Schrage(reinterpret_cast<std::uint64_t>(self),reinterpret_cast<const std::string*>(&value->Key)));
    FindResult position; leaf::Find_String_Hash_Position_KO(self,&position,&value->Key,hash);
    if(position.Found) { out->Node=position.Found; out->Inserted=0; return output; }
    if(map->Size==0x492492492492492ULL) Hash_Length_Error();
    auto* node=static_cast<Node<StringWord>*>(game_stl::Game_New(0x38));
    game_stl::Construct_Empty(&node->Value.Key);
    try {
    if constexpr(Move) {
        node->Value.Key.Pointer=nullptr; node->Value.Key.Size=0; node->Value.Key.Capacity=0;
        std::memcpy(&node->Value.Key,&value->Key,16); std::memcpy(&node->Value.Key.Size,&value->Key.Size,16);
        value->Key.Size=0; value->Key.Capacity=15; value->Key.Buffer[0]=0; node->Value.Value=value->Value;
    } else {
        leaf::Copy_String_Construct(&node->Value.Key,&value->Key);
        // Copy insertion writes only the mapped dword, leaving its padding untouched.
        std::memcpy(&node->Value.Value,&value->Value,4);
    }
    if(Unsigned_Float(map->Size+1)/Unsigned_Float(map->Count)>map->MaxLoad) {
        leaf::Rehash_String_Nodes_KV(map,Growth_Count(map));
        position=*static_cast<FindResult*>(leaf::Find_String_Hash_Position_KO(self,&position,&node->Value.Key,hash));
    }
    }catch(...){game_stl::Tidy(&node->Value.Key);game_stl::Game_Delete(node,0x38);throw;}
    Link(map,node,static_cast<Node<StringWord>*>(position.Before),hash); out->Node=node; out->Inserted=1; return output;
}
void Splice(Node<DwordPair>* node,Node<DwordPair>* next,Node<DwordPair>* before) {
    auto* previous=node->Prev; previous->Next=next;
    auto* last=next->Prev; last->Next=before;
    auto* insertion_previous=before->Prev; insertion_previous->Next=node;
    before->Prev=last; next->Prev=previous; node->Prev=insertion_previous;
}
// Script flag node: unaligned inline string +14, counter +34.
struct FlagNode { FlagNode* Next; FlagNode* Prev; std::uint32_t Key; char Name[0x20]; std::uint32_t Value; };
struct FlagBucket { FlagNode* First; FlagNode* Last; };
struct FlagGlobals { FlagNode* Head; std::uint64_t Size; FlagBucket* Buckets; void* Last; void* End; std::uint64_t Mask; };
static_assert(offsetof(FlagNode,Next)==0 && offsetof(FlagNode,Prev)==8 && offsetof(FlagNode,Key)==0x10 && offsetof(FlagNode,Name)==0x14 && offsetof(FlagNode,Value)==0x34);
static_assert(offsetof(FlagBucket,First)==0 && offsetof(FlagBucket,Last)==8);
static_assert(offsetof(FlagGlobals,Head)==0 && offsetof(FlagGlobals,Buckets)==0x10 && offsetof(FlagGlobals,Mask)==0x28);
// Radar mode-specific point caches, as read and written by 140358cd0.
struct Radar { void* Object; std::int32_t Mode; std::uint8_t Pad0c[0x68]; float Tactical[4]; std::uint8_t Pad84[0x60]; float Galactic[4]; };
static_assert(offsetof(Radar,Object)==0 && offsetof(Radar,Mode)==8 && offsetof(Radar,Tactical)==0x74 && offsetof(Radar,Galactic)==0xe4);
struct Weighted { std::uint8_t Value[16]; float Cumulative; std::uint32_t Pad; };
static_assert(sizeof(Weighted)==24 && offsetof(Weighted,Cumulative)==16);
// Hardpoint and its definition, established by 384740 and 3a5700.
struct HardpointType { std::uint8_t Pad00[0x48]; std::uint32_t Category; std::uint8_t Pad4c[0x14]; String ModelName; std::uint8_t Pad80[0x190]; void* CombatType; };
struct Hardpoint { std::uint8_t Pad00[0x10]; GameObjectClass* Object; std::uint8_t Pad18[8]; HardpointType* Type; std::uint8_t Pad28[0x60]; float Weight; std::uint8_t Pad8c[4]; std::int32_t ModelIndex; };
struct Hardpoints { void* Vtable; Hardpoint** Data; std::int32_t Count; std::uint32_t Capacity; };
static_assert(offsetof(HardpointType,Category)==0x48 && offsetof(HardpointType,ModelName)==0x60 && offsetof(HardpointType,CombatType)==0x210);
static_assert(offsetof(Hardpoint,Object)==0x10 && offsetof(Hardpoint,Type)==0x20 && offsetof(Hardpoint,Weight)==0x88 && offsetof(Hardpoint,ModelIndex)==0x90);
static_assert(offsetof(Hardpoints,Data)==8 && offsetof(Hardpoints,Count)==0x10);
bool Combat_Category(std::uint32_t kind) { return kind-5<=5 && kind!=10; }
struct OwnerRecord { std::int32_t Pad; std::int32_t Owner; std::int32_t Pad08; std::int32_t OtherOwner; };
struct Player { std::uint8_t Pad00[0x4c]; std::int32_t Id; std::uint8_t Pad50[0x18]; void* Faction; };
struct Mode { std::uint8_t Pad00[0x18]; void* Objects; };
struct InterfaceState { std::uint8_t Pad00[0x394]; std::uint8_t BuildInterface; };
static_assert(offsetof(InterfaceState,BuildInterface)==0x394);
struct ObjectHolder { std::uint8_t Pad00[0x28]; GameObjectClass* Object; };
static_assert(offsetof(OwnerRecord,Owner)==4 && offsetof(OwnerRecord,OtherOwner)==0xc);
static_assert(offsetof(Player,Id)==0x4c && offsetof(Player,Faction)==0x68);
static_assert(offsetof(Mode,Objects)==0x18 && offsetof(ObjectHolder,Object)==0x28);
void* Object_Manager() { return (*engine::modes::Manager_Field<Mode*,0x38>())->Objects; }
// Point occupies the original stack's 16-byte local slot.
struct QueryPoint { float Position[3]; std::uint32_t Padding; };
static_assert(sizeof(QueryPoint)==16);
struct QueryResult { void* Vtable; GameObjectClass** Data; std::int32_t Count; };
static_assert(offsetof(QueryResult,Data)==8 && offsetof(QueryResult,Count)==0x10);
struct Triple { std::uint32_t X,Y,Z; };
struct TripleVector { void* Vtable; Triple* Data; std::int32_t Count; std::uint32_t Capacity; };
static_assert(sizeof(Triple)==12 && offsetof(Triple,X)==0 && offsetof(Triple,Y)==4 && offsetof(Triple,Z)==8);
static_assert(offsetof(TripleVector,Data)==8 && offsetof(TripleVector,Capacity)==0x14);
// Formation's members are sized through the next member, including opaque containers.
struct Formation {
    Vector<void*> Objects; std::uint8_t Map18[0x40]; LocomotorSubObject Path;
    Vector<Triple> PositionsA; Vector<Triple> PositionsB; Vector<std::uint32_t> Indices;
    std::uint8_t RecordsE8[0x18]; std::uint8_t Map100[0x40]; std::uint8_t Map140[0x40];
    std::uint8_t Map180[0x50]; Vector<void*> Primary; Vector<void*> Secondary;
    std::uint8_t Pad200[0x20]; LocomotorElement* Element; std::uint8_t Pad228[0x50];
};
static_assert(sizeof(Formation)==0x278 && offsetof(Formation,Objects)==0 && offsetof(Formation,Map18)==0x18 && offsetof(Formation,Path)==0x58);
static_assert(offsetof(Formation,PositionsA)==0xa0 && offsetof(Formation,PositionsB)==0xb8 && offsetof(Formation,Indices)==0xd0);
static_assert(offsetof(Formation,RecordsE8)==0xe8 && offsetof(Formation,Map100)==0x100 && offsetof(Formation,Map140)==0x140);
static_assert(offsetof(Formation,Map180)==0x180 && offsetof(Formation,Primary)==0x1d0 && offsetof(Formation,Secondary)==0x1e8 && offsetof(Formation,Element)==0x220);
struct TreeNode { TreeNode* Left; TreeNode* Parent; TreeNode* Right; std::uint8_t Color,Nil; std::uint8_t Pad1a[2]; std::int32_t Key; float Value; std::uint32_t Pad24; void* Object; };
struct Tree { TreeNode* Head; std::uint64_t Size; };
struct Routes { std::uint8_t Active; std::uint8_t Pad01[7]; String Name; std::uint8_t Pad28[8]; Tree Entries; };
static_assert(offsetof(TreeNode,Left)==0 && offsetof(TreeNode,Parent)==8 && offsetof(TreeNode,Right)==0x10 && offsetof(TreeNode,Nil)==0x19);
static_assert(offsetof(TreeNode,Key)==0x1c && offsetof(TreeNode,Value)==0x20 && offsetof(TreeNode,Object)==0x28 && sizeof(TreeNode)==0x30);
static_assert(offsetof(Tree,Head)==0 && offsetof(Tree,Size)==8);
static_assert(offsetof(Routes,Active)==0 && offsetof(Routes,Name)==8 && offsetof(Routes,Entries)==0x30);
struct SettingsRow { std::uint8_t Pad00[0x10]; Tree Category; std::uint8_t Pad20[0x10]; Tree Type; std::uint8_t Pad40[0x90]; };
struct Settings { SettingsRow Rows[5]; std::uint8_t Pad410[0x2c]; std::int32_t Index; std::uint8_t Pad440[8]; float Enabled; };
static_assert(sizeof(SettingsRow)==0xd0 && offsetof(SettingsRow,Category)==0x10 && offsetof(SettingsRow,Type)==0x30);
static_assert(offsetof(Settings,Rows)==0 && offsetof(Settings,Index)==0x43c && offsetof(Settings,Enabled)==0x448);
float Lookup_Setting(TreeNode* head,std::int32_t key) {
    auto* node=head->Parent; auto* candidate=head;
    while(!node->Nil) { if(node->Key<key) node=node->Right; else { candidate=node; node=node->Left; } }
    if(!candidate->Nil && candidate->Key<=key && candidate!=head) return candidate->Value;
    if(key!=0) {
        node=head->Parent; candidate=head;
        while(!node->Nil) { if(node->Key<0) node=node->Right; else { candidate=node; node=node->Left; } }
        if(!candidate->Nil && candidate->Key<=0 && candidate!=head) return candidate->Value;
    }
    return 1.0f;
}
bool Setting_Applies(Settings* settings,void* object) {
    if(object) {
        auto* owner=collision::Find_Owner_By_Index(::players::Primary_Field<void>(),static_cast<GameObjectClass*>(object)->OwnerIndex);
        if(owner && (leaf::Evaluate_Bool_Modifiers_NT(owner)&0xff)==0) return false;
    }
    return !(0.5f>=settings->Enabled); // comiss/jae lets unordered through.
}
} // namespace

namespace leaf {
std::uint32_t Increment_Story_Flag_QK(const char* name,std::int32_t delta) {
    story::Operation operation(&story::Get());
    char upper[256]; std::strcpy(upper,name); foundation::Uppercase(upper);
    const auto crc=crc32_bytes_Entry(upper,static_cast<std::uint32_t>(std::strlen(upper)),0);
    auto* globals=story::Field<FlagGlobals,8>();
    const auto bucket=globals->Buckets[Integer_Hash(crc)&globals->Mask]; auto* node=bucket.Last;
    if(node!=globals->Head) {
        while(crc<node->Key) { if(node==bucket.First) goto undefined_flag; node=node->Prev; }
        if(crc<=node->Key && node!=globals->Head) {
            node->Value+=static_cast<std::uint32_t>(delta);
            Story_Log_Printf_NL("Flag %s incremented by %d to new value %d\015\012",node->Name,delta,static_cast<std::int32_t>(node->Value)); return node->Value;
        }
    }
undefined_flag:
    Story_Log_Printf_NL("Flag %s undefined.  CRC %u\015\012",upper,crc); return 0xfa0a1f01U;
}
REIMPL_REPLACE(0x1403285a0,leaf::Increment_Story_Flag_QK);
void Rehash_Unsigned_Dword_Nodes_QK(void* self,std::uint64_t requested) {
    auto* map=static_cast<Hash<DwordPair>*>(self);
    if(requested>(std::uint64_t{1}<<59)) { reimpl::call<void>(0x1407408dc,reimpl::at<const char>(0x140800788)); __assume(0); }
    const auto bits=std::bit_width((requested-1)|std::uint64_t{1});
    const auto count=std::uint64_t{1}<<(bits&63); auto* head=map->Head;
    const auto old_qwords=(reinterpret_cast<std::intptr_t>(map->Buckets.Last)-reinterpret_cast<std::intptr_t>(map->Buckets.First))>>3;
    if(static_cast<std::uint64_t>(old_qwords)<count*2) {
        if(count*2>0x1fffffffffffffffULL) { Throw_Bad_Array_New_Length_Entry(); __assume(0); }
        auto* buckets=static_cast<Bucket<DwordPair>*>(game_stl::Allocate_Bytes(count*16));
        if(old_qwords) game_stl::Deallocate_Bytes(map->Buckets.First,static_cast<std::uint64_t>(old_qwords)*8);
        map->Buckets.First=buckets; map->Buckets.Last=buckets+count; map->Buckets.End=buckets+count;
        for(auto* b=buckets;b!=buckets+count;++b) { b->First=head; b->Last=head; }
    } else {
        const auto value=reinterpret_cast<std::uint64_t>(head);
        Fill_Qwords_Alias_Checked_Entry(reinterpret_cast<std::uint64_t*>(map->Buckets.First),reinterpret_cast<std::uint64_t*>(map->Buckets.Last),&value);
    }
    map->Mask=count-1; map->Count=count;
    for(auto* node=head->Next;node!=head;) {
        auto* next=node->Next; auto& bucket=map->Buckets.First[Integer_Hash(static_cast<std::uint32_t>(node->Value.Key))&map->Mask];
        if(bucket.First==head) { bucket.First=node; bucket.Last=node; }
        else {
            auto* position=bucket.Last;
            if(static_cast<std::uint32_t>(node->Value.Key)>=static_cast<std::uint32_t>(position->Value.Key)) {
                auto* before=position->Next; if(before!=node) Splice(node,next,before); bucket.Last=node;
            } else {
                while(position!=bucket.First) { position=position->Prev; if(static_cast<std::uint32_t>(node->Value.Key)>=static_cast<std::uint32_t>(position->Value.Key)) goto insert_after; }
                Splice(node,next,position); bucket.First=node; node=next; continue;
insert_after:
                Splice(node,next,position->Next);
            }
        }
        node=next;
    }
}
REIMPL_REPLACE(0x14032f610,leaf::Rehash_Unsigned_Dword_Nodes_QK);
void* Insert_Moved_String_Word_QK(void* self,void* result,void* value) { return Insert_String<true>(self,result,value); }
REIMPL_REPLACE(0x14032fd50,leaf::Insert_Moved_String_Word_QK);
void* Insert_Copied_String_Dword_QK(void* self,void* result,const void* value) { return Insert_String<false>(self,result,const_cast<void*>(value)); }
REIMPL_REPLACE(0x140341320,leaf::Insert_Copied_String_Dword_QK);
void* Insert_Integer_String_QK(void* self,void* result,const void* value) { return Insert_Integer<IntString>(self,result,value); }
REIMPL_REPLACE(0x140341550,leaf::Insert_Integer_String_QK);
void* Insert_Integer_Dword_QK(void* self,void* result,const void* value) { return Insert_Integer<DwordPair>(self,result,value); }
REIMPL_REPLACE(0x14040bd20,leaf::Insert_Integer_Dword_QK);
void Update_Radar_Bounds_QK(void* self,const float* lower,const float* upper) {
    auto* radar=static_cast<Radar*>(self); float* cached=radar->Mode==1?radar->Galactic:radar->Tactical;
    if((radar->Mode==1 || radar->Mode==2) && !(cached[0]==lower[0] && cached[1]==lower[1] && cached[2]==upper[0] && cached[3]==upper[1])) Clear_Radar_Entries_PA(self);
    const auto width=Read_First_Of_Zeroed_Pair();
    const auto abs_x=static_cast<float>(foundation::Absolute(static_cast<double>(lower[0]-upper[0])));
    const auto x=_mm_cvttss_si32(_mm_set_ss(std::ceil((static_cast<float>(width)*abs_x)*0.5f)));
    const auto height=Read_Second_Of_Zeroed_Pair();
    const auto abs_y=static_cast<float>(foundation::Absolute(static_cast<double>(lower[1]-upper[1])));
    const auto y=_mm_cvttss_si32(_mm_set_ss(std::ceil((static_cast<float>(height)*abs_y)*0.5f)));
    if(x && y) {
        Expand_Extent_Box(radar->Object,lower,upper,x,y);
        if(radar->Mode==1 || radar->Mode==2) {
            cached=radar->Mode==1?radar->Galactic:radar->Tactical;
            cached[0]=lower[0]; cached[1]=lower[1]; cached[2]=upper[0]; cached[3]=upper[1];
        }
    }
}
REIMPL_REPLACE(0x140358cd0,leaf::Update_Radar_Bounds_QK);
void* Select_Weighted_Record_QK(void* self,void* output) {
    auto* vector=static_cast<Vector<Weighted>*>(self); const auto count=vector->Last-vector->First; const auto narrow=static_cast<std::uint32_t>(count);
    if(narrow==0 || 0.0f>=vector->First[narrow-1].Cumulative || count==0) { Clear_Pair16_Base(output); return output; }
    const double sample=static_cast<double>(leaf_h::Random_Float_Between(0.0f,vector->First[narrow-1].Cumulative));
    auto* data=vector->First; const auto last=static_cast<std::uint32_t>(vector->Last-data)-1;
    std::uint32_t low=0,high=last,selected=0;
    for(;;) {
        const auto mid=(low+high)>>1; const double previous=mid?static_cast<double>(data[mid-1].Cumulative):0.0;
        if(previous>=sample) { if(mid==0) break; high=mid-1; }
        else if(!(sample>static_cast<double>(data[mid].Cumulative))) { selected=mid; break; }
        else if(mid>=last) { selected=last; break; }
        else low=mid+1;
    }
    Copy_Registered_String_QE(output,&data[selected]); return output;
}
REIMPL_REPLACE(0x140378b70,leaf::Select_Weighted_Record_QK);
void Recompute_Hardpoint_Weight_QK(void* self) {
    auto* hardpoint=static_cast<Hardpoint*>(self);
    if(!Combat_Category(hardpoint->Type->Category)) { hardpoint->Weight=0.0f; return; }
    float sum=0.0f;
    for(std::int32_t i=0;;++i) {
        auto* points=static_cast<Hardpoints*>(hardpoint->Object->HardPoints); if(i>=(points?points->Count:0)) break;
        auto* item=static_cast<Hardpoint*>(Vector_Element_Or_Null(hardpoint->Object,i));
        if(item && Combat_Category(item->Type->Category) && item->Type->CombatType) sum+=Get_Type_Scaled_Value_MC(item->Type->CombatType);
    }
    if(!hardpoint->Type->CombatType) { hardpoint->Weight=0.0f; return; }
    const float value=Get_Type_Scaled_Value_MC(hardpoint->Type->CombatType);
    const float total=Get_Type_Scaled_Value_MC(hardpoint->Object->Type); hardpoint->Weight=total*(value/sum);
}
REIMPL_REPLACE(0x140384740,leaf::Recompute_Hardpoint_Weight_QK);
void* Ensure_Planetary_Data_QK(void* self) {
    auto* object=static_cast<GameObjectClass*>(self); if(object->PlanetaryData) return object->PlanetaryData;
    std::int32_t output[2]; output[0]=0;
    leaf::Read_Political_Control_AC(object->Type,output,nullptr);
    void* data=nullptr; void* memory=game_stl::Game_New(0x358);
    if(memory) {
        const auto e=statics::Field_Of_Object_Or_Own<0x238,0x668>(static_cast<const std::uint8_t*>(object->Type),nullptr);
        const auto d=statics::Field_Of_Object_Or_Own<0x234,0x928>(static_cast<const std::uint8_t*>(object->Type),nullptr);
        const auto c=statics::Field_Of_Object_Or_Own<0x230,0x92c>(static_cast<const std::uint8_t*>(object->Type),nullptr);
        const auto a=Int_From_Owner_Or_Object_Sub(object->Type,nullptr);
        data=PlanetaryDataPack_Construct_OA(memory,static_cast<std::uint32_t>(a),static_cast<std::uint32_t>(output[0]),c,d,e);
    }
    object->PlanetaryData=static_cast<PlanetaryDataPackClass*>(data); return data;
}
REIMPL_REPLACE(0x140390bc0,leaf::Ensure_Planetary_Data_QK);
void Remove_Hardpoint_Model_QK(void* self,std::int32_t index) {
    auto* object=static_cast<GameObjectClass*>(self); auto* points=static_cast<Hardpoints*>(object->HardPoints);
    if(!points || index<0 || index>points->Count) return; // The original admits index == Count.
    auto* definition=points->Data[index]->Type; if(!definition->ModelName.Size) return;
    void* model=game::Get_Hierarchy_Model(object->Unknown2A0); char name[0x110];
    std::strcpy(name,definition->ModelName.c_str()); foundation::Uppercase(name);
    if(auto* suffix=foundation::Find_Substring(name,".ALO")) *suffix=0;
    const auto id=Find_Resource_Name_Index_BS(model,name); if(id==0xffffffffU) return;
    void* child=Pair16_Value_At(model,static_cast<std::int32_t>(id)); if(!child) return;
    alHModel_Remove_Child_PN(model,child); points=static_cast<Hardpoints*>(object->HardPoints);
    for(std::int32_t i=0;i<points->Count;++i) if(auto* point=points->Data[i]) { point->ModelIndex=-1; points=static_cast<Hardpoints*>(object->HardPoints); }
}
REIMPL_REPLACE(0x1403a5700,leaf::Remove_Hardpoint_Model_QK);
void* Find_Object_For_Owner_QK(void* self,void* source,std::int32_t owner) {
    if(!source) return nullptr;
    auto* record=static_cast<OwnerRecord*>(Get_Cached_Owner_Value_KR(source));
    if(record->Owner==owner) {
        record=static_cast<OwnerRecord*>(Get_Cached_Owner_Value_KR(source));
        if(record->OtherOwner==owner) {
            auto* player=static_cast<Player*>(Planetary_Find_Owner_NF(self)); if(!player || player->Id==owner) return source;
        }
    }
    engine::planets::Scoped_Filter filter(owner);
    auto predicate = reimpl::original<bool(*)(void*)>(0x1403ffe50);
    return Find_Closest_Filtered_Object_NT(Object_Manager(),&static_cast<GameObjectClass*>(source)->PositionX,
        nullptr,3,-1,-1,-1,reinterpret_cast<void*>(predicate),nullptr);
}
REIMPL_REPLACE(0x1403f7f20,leaf::Find_Object_For_Owner_QK);
void* Relocate_Triples_QK(void* self,std::int32_t destination,std::int32_t source,std::int32_t count) {
    auto* vector=static_cast<TripleVector*>(self); if(count==0) return nullptr;
    if(vector->Capacity&0x80000000U) return reimpl::call<void*>(0x14076bd80,vector->Data+destination,vector->Data+source,static_cast<std::uint64_t>(static_cast<std::int64_t>(count)*12));
    if(destination>source) {
        const auto dest=static_cast<std::int32_t>(static_cast<std::uint32_t>(destination)+static_cast<std::uint32_t>(count)-1);
        const auto src=static_cast<std::int32_t>(static_cast<std::uint32_t>(source)+static_cast<std::uint32_t>(count)-1);
        for(std::int32_t i=0;i<count;++i) { auto* data=vector->Data; data[static_cast<std::int64_t>(dest)-i].X=data[static_cast<std::int64_t>(src)-i].X; data[static_cast<std::int64_t>(dest)-i].Y=data[static_cast<std::int64_t>(src)-i].Y; data[static_cast<std::int64_t>(dest)-i].Z=data[static_cast<std::int64_t>(src)-i].Z; }
    } else {
        for(std::int32_t i=0;i<count;++i) { auto* data=vector->Data; data[static_cast<std::int64_t>(destination)+i].X=data[static_cast<std::int64_t>(source)+i].X; data[static_cast<std::int64_t>(destination)+i].Y=data[static_cast<std::int64_t>(source)+i].Y; data[static_cast<std::int64_t>(destination)+i].Z=data[static_cast<std::int64_t>(source)+i].Z; }
    }
    return nullptr; // Scalar paths have no source-level result; callers discard it.
}
REIMPL_REPLACE(0x140405550,leaf::Relocate_Triples_QK);
void Destroy_Formation_QK(void* self) {
    auto* formation=static_cast<Formation*>(self);
    if(formation->Element) { auto* element=formation->Element; element->~LocomotorElement(); game_stl::Game_Delete(element,0x70); formation->Element=nullptr; }
    Clear_Formation_Primary_PN(self); Clear_Formation_Secondary_PN(self);
    if(formation->Secondary.First) game_stl::Free_Storage(&formation->Secondary);
    if(formation->Primary.First) game_stl::Free_Storage(&formation->Primary);
    statics::Destroy_Hash_Map_Trivial<0x18>(formation->Map180);
    statics::Destroy_Hash_Map_Trivial<0x20>(formation->Map140); statics::Destroy_Hash_Map_Trivial<0x20>(formation->Map100);
    statics::Tidy_Vector<0x68>(reinterpret_cast<std::uint8_t**>(formation->RecordsE8));
    if(formation->Indices.First) game_stl::Free_Storage(&formation->Indices);
    statics::Tidy_Vector<0xc>(reinterpret_cast<std::uint8_t**>(&formation->PositionsB)); statics::Tidy_Vector<0xc>(reinterpret_cast<std::uint8_t**>(&formation->PositionsA));
    formation->Path.~LocomotorSubObject(); engine::signals::Destroy_Deferred_Map(formation->Map18);
    if(formation->Objects.First) game_stl::Free_Storage(&formation->Objects);
}
REIMPL_REPLACE(0x14040d940,leaf::Destroy_Formation_QK);
float Formation_Radius_QK(void* self) {
    auto* vector=static_cast<Vector<GameObjectClass*>*>(self); float largest=0.0f;
    auto* first=vector->First; auto* end=vector->Last; std::uint32_t i=0;
    if(static_cast<std::uint32_t>(end-first)!=0) do {
        if(static_cast<std::uint64_t>(i)<static_cast<std::uint64_t>(end-first)) if(auto* object=first[i]) {
            float extent=0.0f;
            if(object->Type) {
                const auto height=collision::Collision_Object_Height(object);
                const auto extra=::tiny::Get_Float_Field<0x16d4>(object->Type);
                first=vector->First; end=vector->Last; extent=extra+(height*2.0f)/20.0f;
            }
            largest=extent>largest?extent:largest; // maxss selects second on NaN/equality.
        }
        ++i;
    } while(i<static_cast<std::uint32_t>(end-first));
    const auto count=static_cast<std::uint32_t>(end-first); if(count==1) return largest;
    const float root=foundation::Square_Root(static_cast<float>(static_cast<std::uint64_t>(count)));
    const auto n=static_cast<std::uint32_t>(_mm_cvttss_si64(_mm_set_ss(root))); const auto side=n*n==count?n:n+1;
    const float area=Sum_Object_Footprints_PA(self)*1.8f;
    const float minimum=foundation::Square_Root(1.0f>area?1.0f:area);
    const float radius=static_cast<float>(static_cast<std::uint64_t>(side))*largest+0.25f; return radius>minimum?radius:minimum;
}
REIMPL_REPLACE(0x14041a740,leaf::Formation_Radius_QK);
void Set_Formation_Position_QK(void* self,void* object,const float* position,bool secondary) {
    if(!object) return; auto* formation=static_cast<Formation*>(self);
    auto* map=reinterpret_cast<Hash<DwordPair>*>(secondary?formation->Map140:formation->Map100);
    const auto key=static_cast<GameObjectClass*>(object)->Unknown50; const auto hash=Integer_Hash(static_cast<std::uint32_t>(key));
    Node<DwordPair>* found; Integer_Position(map,key,hash,&found);
    if(found && found!=map->Head) {
        void* result;
        Erase_Integer_Pointer_GL(map,&result,found);
    }
    struct Entry { std::int32_t Key; float Position[3]; };
    static_assert(sizeof(Entry)==16 && offsetof(Entry,Key)==0 && offsetof(Entry,Position)==4);
    Entry entry; entry.Position[0]=position[0]; entry.Position[1]=position[1]; entry.Position[2]=position[2];
    entry.Key=static_cast<GameObjectClass*>(object)->Unknown50; InsertResult result; Insert_Four_Dwords_LS(map,&result,&entry);
}
void Set_Formation_Primary_Position_QK(void* self,void* object,const float* position) { Set_Formation_Position_QK(self,object,position,false); }
REIMPL_REPLACE(0x140423ae0,leaf::Set_Formation_Primary_Position_QK);
void Set_Formation_Secondary_Position_QK(void* self,void* object,const float* position) { Set_Formation_Position_QK(self,object,position,true); }
REIMPL_REPLACE(0x140423ec0,leaf::Set_Formation_Secondary_Position_QK);
void* Nearest_Other_Faction_Object_QK(void* self) {
    QueryPoint point{}; auto* result=static_cast<QueryResult*>(Filter_Objects_KX(Object_Manager(),100,-1,-1,point.Position,0.0f,0x7fffffff,-1));
    const auto count=result->Count; if(count==0) return nullptr;
    GameObjectClass* nearest=nullptr; float distance=0.0f; auto* holder=static_cast<ObjectHolder*>(self);
    for(std::int32_t i=0;i<count;++i) {
        auto* object=result->Data[i]; auto* owner=static_cast<Player*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),object->OwnerIndex));
        void* faction=owner?owner->Faction:nullptr;
        auto* own=static_cast<Player*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),holder->Object->OwnerIndex));
        if(faction!=(own?own->Faction:nullptr)) {
            auto* origin=holder->Object; const float x=object->PositionX-origin->PositionX,y=object->PositionY-origin->PositionY,z=object->PositionZ-origin->PositionZ;
            const float squared=(x*x+y*y)+z*z; if(!nearest || distance>squared) { nearest=object; distance=squared; }
        }
    }
    return nearest;
}
REIMPL_REPLACE(0x14042a330,leaf::Nearest_Other_Faction_Object_QK);
bool All_Planetary_Objects_Unavailable_QK(void*,void* player,std::uint8_t include_built) {
    QueryPoint point{}; auto* result=static_cast<QueryResult*>(Filter_Objects_KX(Object_Manager(),2,static_cast<Player*>(player)->Id,-1,point.Position,0.0f,0x7fffffff,-1));
    for(std::int32_t i=0;i<result->Count;++i) {
        auto* object=result->Data[i];
        if(leaf::Type_Mode_Flag_O(object->Type,-1) && !(object->Flags3A0&0x42)) {
            if(reinterpret_cast<const InterfaceState*>(object)->BuildInterface==0xff || include_built) return false;
        }
    }
    return true;
}
REIMPL_REPLACE(0x140451bd0,leaf::All_Planetary_Objects_Unavailable_QK);
void Clear_Trade_Routes_QK(void* self) {
    engine::graphics::Clear_Trade_Line_Manager(*static_cast<engine::graphics::Trade_Line_Manager*>(self));
}
REIMPL_REPLACE(0x140467f40,leaf::Clear_Trade_Routes_QK);
float Type_Setting_Float_QK(void* self,std::int32_t key,void* object) {
    auto* settings=static_cast<Settings*>(self); if(!Setting_Applies(settings,object)) return 1.0f;
    return Lookup_Setting(settings->Rows[settings->Index].Type.Head,key==-1?0:key);
}
REIMPL_REPLACE(0x140468510,leaf::Type_Setting_Float_QK);
float Category_Setting_Float_QK(void* self,std::uint32_t key,void* object) {
    auto* settings=static_cast<Settings*>(self); if(!Setting_Applies(settings,object)) return 1.0f;
    return Lookup_Setting(settings->Rows[settings->Index].Category.Head,static_cast<std::int32_t>(key>9?0:key));
}
REIMPL_REPLACE(0x140468750,leaf::Category_Setting_Float_QK);
} // namespace leaf

namespace {
// Weather state constructor: the thirteen DynamicVectorClass specializations have RTTI.
struct WeatherVector { void* Vtable; void* Data; std::uint64_t CountCapacity; };
struct WeatherState { std::uint8_t Pad00[8]; std::uint64_t State; String Name; std::uint8_t Pad30[0x30]; WeatherVector Vectors[13]; std::uint64_t Tail[16]; };
static_assert(sizeof(WeatherVector)==0x18 && offsetof(WeatherVector,Vtable)==0 && offsetof(WeatherVector,Data)==8 && offsetof(WeatherVector,CountCapacity)==0x10);
static_assert(offsetof(WeatherState,State)==8 && offsetof(WeatherState,Name)==0x10 && offsetof(WeatherState,Vectors)==0x60 && offsetof(WeatherState,Tail)==0x198);
// TacticalCombatantDataPackClass, RTTI 140865db0; embedded lists and int vector.
struct InlineList { void* Head; std::uint64_t Inline; std::uint16_t Flags; std::uint8_t Pad12[6]; };
static_assert(sizeof(InlineList)==0x18 && offsetof(InlineList,Head)==0 && offsetof(InlineList,Inline)==8 && offsetof(InlineList,Flags)==0x10);
struct TacticalData {
    void* Vtable; std::uint64_t Links[6]; std::uint32_t Count; std::uint16_t Flags3c; std::uint8_t Pad3e[2];
    std::int64_t Id; std::uint64_t Slots[5]; std::uint8_t Active; std::uint8_t Pad71[7]; std::uint64_t Values[3];
    InlineList First; InlineList Second; WeatherVector Integers; InlineList Third;
    std::int32_t Index; std::uint16_t FlagsF4; std::uint8_t FlagF6; std::uint8_t PadF7;
    std::uint64_t ValueF8; std::int64_t Ids[3]; std::uint64_t Value118; std::uint64_t Value120;
    float Delay; float Rate; std::uint16_t Flags130; std::uint8_t Flag132; std::uint8_t Pad133[5];
    void* Settings; std::uint8_t Enabled; std::uint8_t Pad141[3]; std::uint32_t Counter;
    std::uint64_t Value148; std::uint32_t Value150; std::int32_t Index154; std::uint32_t Value158; std::uint8_t Pad15c[4];
    std::uint64_t Value160; String Name; std::uint64_t Value188; std::uint32_t Value190; std::int32_t Index194; std::uint32_t Value198; std::uint32_t ObjectId;
};
static_assert(sizeof(TacticalData)==0x1a0);
static_assert(offsetof(TacticalData,Vtable)==0x0);
static_assert(offsetof(TacticalData,Links)==0x8);
static_assert(offsetof(TacticalData,Count)==0x38);
static_assert(offsetof(TacticalData,Flags3c)==0x3c);
static_assert(offsetof(TacticalData,Id)==0x40);
static_assert(offsetof(TacticalData,Slots)==0x48);
static_assert(offsetof(TacticalData,Active)==0x70);
static_assert(offsetof(TacticalData,Values)==0x78);
static_assert(offsetof(TacticalData,First)==0x90);
static_assert(offsetof(TacticalData,Second)==0xa8);
static_assert(offsetof(TacticalData,Integers)==0xc0);
static_assert(offsetof(TacticalData,Third)==0xd8);
static_assert(offsetof(TacticalData,Index)==0xf0);
static_assert(offsetof(TacticalData,FlagsF4)==0xf4);
static_assert(offsetof(TacticalData,FlagF6)==0xf6);
static_assert(offsetof(TacticalData,ValueF8)==0xf8);
static_assert(offsetof(TacticalData,Ids)==0x100);
static_assert(offsetof(TacticalData,Value118)==0x118);
static_assert(offsetof(TacticalData,Value120)==0x120);
static_assert(offsetof(TacticalData,Delay)==0x128);
static_assert(offsetof(TacticalData,Rate)==0x12c);
static_assert(offsetof(TacticalData,Flags130)==0x130);
static_assert(offsetof(TacticalData,Flag132)==0x132);
static_assert(offsetof(TacticalData,Settings)==0x138);
static_assert(offsetof(TacticalData,Enabled)==0x140);
static_assert(offsetof(TacticalData,Counter)==0x144);
static_assert(offsetof(TacticalData,Value148)==0x148);
static_assert(offsetof(TacticalData,Value150)==0x150);
static_assert(offsetof(TacticalData,Index154)==0x154);
static_assert(offsetof(TacticalData,Value158)==0x158);
static_assert(offsetof(TacticalData,Value160)==0x160);
static_assert(offsetof(TacticalData,Name)==0x168);
static_assert(offsetof(TacticalData,Value188)==0x188);
static_assert(offsetof(TacticalData,Value190)==0x190);
static_assert(offsetof(TacticalData,Index194)==0x194);
static_assert(offsetof(TacticalData,Value198)==0x198);
static_assert(offsetof(TacticalData,ObjectId)==0x19c);
} // namespace

namespace leaf {
void* Construct_Weather_State_QK(void* self) {
    audio::Construct_Weather_Audio(*static_cast<audio::Weather_Audio_Manager*>(self));return self;
}
REIMPL_REPLACE(0x1403227b0,leaf::Construct_Weather_State_QK);
void* Construct_Tactical_Combatant_Data_QK(void* self) {
    auto* data=static_cast<TacticalData*>(self);
    const float rate=(1.0f)/ (0x1.333334p-3f);
    data->First.Flags=0x200; data->Second.Flags=0x200;
    data->Integers.Data=nullptr; data->Integers.CountCapacity=0;
    data->Links[5]=0; data->Count=0; for(auto& slot:data->Slots) slot=0;
    gameobject::Install_Tactical_Data_Table(data);
    data->First.Head=&data->First.Inline; data->Second.Head=&data->Second.Inline;
    engine::modes::Install_Vector_Table(&data->Integers,engine::modes::Vector_Kind::Indices);
    for(std::size_t i=0;i<5;++i) data->Links[i]=0;
    data->Flags3c=0; data->Id=-1; data->Active=0; for(auto& value:data->Values) value=0;
    data->Third.Head=&data->Third.Inline; data->Third.Flags=0x200;
    data->Value120=0; data->Delay=0.15f; data->Index=-1; data->FlagsF4=0; data->FlagF6=0; data->Rate=rate;
    data->Settings=nullptr; data->Name.Pointer=nullptr; data->Name.Size=0; data->Name.Capacity=15;
    data->ValueF8=0; for(auto& id:data->Ids) id=-1; data->Value118=0;
    data->Flags130=0; data->Flag132=0; data->Enabled=1; data->Counter=0; data->Value148=0;
    data->Value150=0; data->Index154=-1; data->Value158=0; data->Value160=0;
    data->Value188=0; data->Value190=0; data->Index194=-1; data->Value198=0; data->ObjectId=0x3fffff;
    void* memory=game_stl::Game_New(0x160);
    try { data->Settings=memory?Construct_Eleven_Tree_Settings_LA(memory):nullptr; }
    catch (...) { game_stl::Game_Delete(memory,0x160); throw; }
    return self;
}
REIMPL_REPLACE(0x140380540,leaf::Construct_Tactical_Combatant_Data_QK);
void* Construct_Game_Object_QK(void* self,void* mode) {
    auto* object=static_cast<GameObjectClass*>(self);gameobject::Initialize_Base_Tables(object);
    object->RefCount=0;
    object->Chain=nullptr;
     object->CullObjectClass::Unknown08=0;
    game::Construct_Signal_Generator(static_cast<SignalGeneratorClass*>(object));gameobject::Install_Tables(object); object->Unknown50=0x3fffff;
    object->PositionX=0; object->PositionY=0; object->PositionZ=0; object->Unknown84=0;
    object->Unknown88=0; object->Unknown90=0; object->Unknown98=0; object->UnknownA0=0;
    object->Unknown60=0; object->Unknown68=0; object->Unknown70=0;
    object->Unknown54=0x3fffff; object->OwnerIndex=-1; object->Unknown5C=0;
    object->LandObstacleData=nullptr;
    object->GarrisonData=nullptr;
    object->InfectionData=nullptr;
    object->ProximityMineData=nullptr;
    object->BuzzDroidsData=nullptr;
    object->CorruptSystemsData=nullptr;
    object->BoardableData=nullptr;
    object->DynamicTransformData=nullptr;

    object->Unknown248=1.0f; object->Unknown24C=0; object->Unknown250=0; object->Unknown258=0;
    object->Unknown25C=1.0f; object->Unknown260=0; object->Unknown264[0]=0; object->Unknown264[1]=0; object->Unknown26C=0;
    object->Unknown270=1.0f; object->Unknown274=0; object->Unknown278=&object->Unknown280; object->Unknown288=0x100;
    object->Unknown290=0; object->Type=nullptr; object->Unknown2A0=nullptr; object->Unknown2A8=nullptr; object->Unknown2B0=nullptr; object->Mode=mode;
    object->Unknown2C0=0; object->Unknown2C8=0; object->HardPoints=nullptr; object->Unknown2D8=0; object->Unknown2E0=0;
    object->Unknown2E8=0; object->Unknown2F0=0; object->Unknown2F8=0; object->Unknown300=0;
    object->Unknown318=0; object->Unknown320=0; object->Unknown328=0;
    object->Unknown330[0]=-1; object->Unknown39C=0x1000000; object->Unknown3A5=1; object->Unknown3A6=0; object->Unknown3A7=0;
    object->Unknown3A8=0; object->Unknown3AC=0xff; object->Unknown3B0=-1; object->Unknown3B4=0; object->Unknown3B8=0;
    object->Unknown3C0=0; object->Unknown3C8=1; object->Unknown3CC=0;
    for(auto& slot:object->Slots) { slot.Value=0; slot.Flags=0; }
    object->LocomotorData=nullptr;
    object->SelectionData=nullptr;
    object->PlanetaryData=nullptr;
    object->FleetData=nullptr;
    object->TransportData=nullptr;
    object->ProductionData=nullptr;
    object->IdleData=nullptr;
    object->SquadLeaderData=nullptr;
    object->ProjectileData=nullptr;
    object->TacticalCombatantData=nullptr;
    object->FlagshipData=nullptr;
    object->SpecialAbilityData=nullptr;
    object->AIData=nullptr;
    object->TeamData=nullptr;
    object->SpawnSquadronData=nullptr;
    object->SpawnIndigenousUnitsData=nullptr;
    object->AmbientSFXData=nullptr;
    object->DebrisData=nullptr;
    object->TacticalBuildObjectsData=nullptr;
    object->TacticalUnderConstructionData=nullptr;
    object->TacticalSellData=nullptr;
    object->TacticalSuperWeaponData=nullptr;
    object->SpecialWeaponData=nullptr;
    object->TelekinesisData=nullptr;
    object->EarthquakeData=nullptr;
    object->VehicleThiefData=nullptr;
    object->DemolitionData=nullptr;
    object->BombData=nullptr;
    object->CashPointData=nullptr;
    object->CapturePointData=nullptr;
    object->DamageTrackingData=nullptr;
    object->LightEffectData=nullptr;
    object->GUIData=nullptr;
    object->MarkerData=nullptr;
    object->HintData=nullptr;
    object->BaseShieldData=nullptr;
    object->DeathData=nullptr;
    object->LureData=nullptr;
    object->AbilityCountdownData=nullptr;
    object->AffectedByShieldData=nullptr;
    object->BarrageAreaData=nullptr;
    object->DeployTroopersData=nullptr;
    object->InvulnerableData=nullptr;
    object->RadarMapData=nullptr;

    for(std::size_t i=1;i<54;++i) object->Unknown330[i]=-1;
    object->Flags3A0=gameobject::Default_Flags[0];
    object->Flags3A1=gameobject::Default_Flags[1];
    object->Flags3A2=gameobject::Default_Flags[2];
    object->Flags3A3=gameobject::Default_Flags[3];
    object->Flags3A4=gameobject::Default_Flags[4]; return self;
}
REIMPL_REPLACE(0x140388720,leaf::Construct_Game_Object_QK);
} // namespace leaf
