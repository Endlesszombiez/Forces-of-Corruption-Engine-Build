#include "game/leaf/leaf_ak/leaf_api_ak.hpp"
#include "game/statics/static_templates.hpp"
#include "game/leaf/leaf_fk/leaf_api_fk.hpp"
#include <cmath>
#include <stdexcept>
#include "game/signals/dispatcher_resources.hpp"
#include "game/modes/resources.hpp"
#include "game/events/receive.hpp"
#include "game/foundation/random_state.hpp"
#include "game/text/mode_fonts.hpp"
#include "game/foundation/string_container_cleanup.hpp"
#include "game/foundation/trigonometry.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/net/connection.hpp"
#include "game/net/packet_filter.hpp"
// Ready group qj. Original names unknown unless identified by RTTI.
#include "leaf_api_qj.hpp"
#include "core/hook.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/ability/perceptual_evaluator.hpp"
#include "game/chunk/chunk_writer.hpp"
#include "game/net/bit_stream.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_ku/leaf_api_ku.hpp"
#include "game/leaf/leaf_kv/leaf_api_kv.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_ky/leaf_api_ky.hpp"
#include "game/leaf/leaf_lq/leaf_api_lq.hpp"
#include "game/leaf/leaf_lt/leaf_api_lt.hpp"
#include "game/leaf/leaf_lu/leaf_api_lu.hpp"
#include "game/leaf/leaf_my/leaf_api_my.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_nb/leaf_api_nb.hpp"
#include "game/leaf/leaf_nu/leaf_api_nu.hpp"
#include "game/leaf/leaf_oq/leaf_api_oq.hpp"
#include "game/leaf/leaf_pg/leaf_api_pg.hpp"
#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
#include "game/leaf/leaf_pq/leaf_api_pq.hpp"
#include "game/leaf/leaf_pz/leaf_api_pz.hpp"
#include "game/leaf/leaf_qe/leaf_api_qe.hpp"
#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include <cstddef>
#include <cstdint>
#include <bit>
#include <cstring>
#include <emmintrin.h>

std::int64_t Name_Hash_Schrage(std::uint64_t,const std::string*);
namespace {
// MSVC unordered containers: sentinel list, bucket endpoint pairs, mask.
struct Link { Link* Next; Link* Prev; };
struct Bucket { Link* First; Link* Last; };
struct Table { std::uint32_t Traits; float MaxLoad; Link* Head; std::uint64_t Count; game_stl::Vector<Bucket> Buckets; std::uint64_t Mask, BucketCount; };
static_assert(offsetof(Link,Next)==0 && offsetof(Link,Prev)==8);
static_assert(offsetof(Bucket,First)==0 && offsetof(Bucket,Last)==8);
static_assert(offsetof(Table,Traits)==0 && offsetof(Table,MaxLoad)==4 && offsetof(Table,Head)==8);
static_assert(offsetof(Table,Count)==0x10 && offsetof(Table,Buckets)==0x18 && offsetof(Table,Mask)==0x30 && offsetof(Table,BucketCount)==0x38 && sizeof(Table)==0x40);
struct IdentityValue { std::uint64_t Key; std::uint32_t Value; std::uint32_t Pad; };
template<class K> struct IntegerValue { K Key; std::uint32_t Pad; std::uint64_t Value; };
struct PairValue { std::uint64_t First, Second, Value; };
struct StringValue { game_stl::String Key; std::uint64_t Value; };
template<class V> struct Node { Link Links; V Value; };
struct Position { Link* Before; Link* Found; };
struct InsertResult { Link* Item; std::uint8_t Inserted; };
static_assert(offsetof(InsertResult,Item)==0 && offsetof(InsertResult,Inserted)==8 && sizeof(InsertResult)==16);
static_assert(offsetof(IdentityValue,Key)==0 && offsetof(IdentityValue,Value)==8);
static_assert(offsetof(IntegerValue<int>,Key)==0 && offsetof(IntegerValue<int>,Value)==8);
static_assert(offsetof(PairValue,First)==0 && offsetof(PairValue,Second)==8 && offsetof(PairValue,Value)==16);
static_assert(offsetof(StringValue,Key)==0 && offsetof(StringValue,Value)==0x20);
static_assert(offsetof(Node<IdentityValue>,Value)==0x10 && sizeof(Node<IdentityValue>)==0x20);
static_assert(offsetof(Node<IntegerValue<int>>,Value)==0x10 && sizeof(Node<IntegerValue<int>>)==0x20);
static_assert(offsetof(Node<PairValue>,Value)==0x10 && sizeof(Node<PairValue>)==0x28);
static_assert(offsetof(Node<StringValue>,Value)==0x10 && sizeof(Node<StringValue>)==0x38);
float To_Float(std::uint64_t n) {
    if(n<0x8000000000000000ull) return static_cast<float>(static_cast<std::int64_t>(n));
    const float half=static_cast<float>(static_cast<std::int64_t>((n>>1)|(n&1))); return half+half;
}
std::uint64_t Integer_Hash(std::uint32_t key) {
    const auto bits=(key^0xdeadbeefu)&0x7fffffffu;
    const auto mixed=(bits%127773u)*16807u-(bits/127773u)*2836u;
    const auto positive=static_cast<std::int32_t>(mixed)<0?mixed+0x7fffffffu:mixed;
    return static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int32_t>(positive)));
}
std::uint64_t Growth(Table* t) {
    float rounded=std::ceil(To_Float(t->Count+1)/t->MaxLoad);
    // 0x140800808 = 2^63; CVTTSS2SI returns INT64_MIN for invalid input.
    constexpr float bound=9223372036854775808.0f;
    std::uint64_t high=0;
    if(rounded>=bound) { rounded-=bound; if(rounded<bound) high=0x8000000000000000ull; }
    auto needed=static_cast<std::uint64_t>(_mm_cvttss_si64(_mm_set_ss(rounded)))+high;
    if(needed<8) needed=8;
    auto count=t->BucketCount;
    if(count<needed) { if(count<512) count*=8; if(t->BucketCount>=512 || count<needed) count=needed; }
    return count;
}
[[noreturn]] void Too_Long() { throw std::length_error("unordered_map/set too long"); }
void* Result(void* out,Link* node,bool inserted) { auto* r=static_cast<InsertResult*>(out); r->Item=node; r->Inserted=inserted; return out; }
void Attach(Table* t,Link* before,Link* node,std::uint64_t hash) {
    auto* previous=before->Prev;
    ++t->Count; node->Next=before; node->Prev=previous; previous->Next=node; before->Prev=node;
    auto& bucket=t->Buckets.First[hash&t->Mask];
    if(bucket.First==t->Head) { bucket.First=node; bucket.Last=node; }
    else if(bucket.First==before) bucket.First=node;
    else if(bucket.Last==previous) bucket.Last=node;
}
std::uint64_t Key(const IdentityValue& v) { return v.Key; }
template<class K> K Key(const IntegerValue<K>& v) { return v.Key; }
bool Less(const PairValue& a,const PairValue& b) { return a.First<b.First || (a.First==b.First && a.Second<b.Second); }
template<class V> bool Less(const V& a,const V& b) { return Key(a)<Key(b); }
template<class V> Position Locate(Table* t,std::uint64_t hash,const V& value) {
    const auto bucket=t->Buckets.First[hash&t->Mask];
    auto* current=bucket.Last;
    if(current==t->Head) return {t->Head,nullptr};
    while(Less(value,reinterpret_cast<Node<V>*>(current)->Value)) {
        if(current==bucket.First) return {current,nullptr};
        current=current->Prev;
    }
    return {current->Next,Less(reinterpret_cast<Node<V>*>(current)->Value,value)?nullptr:current};
}
void Copy_Value(IdentityValue& d,const IdentityValue& s) { d.Key=s.Key; d.Value=s.Value; }
template<class K> void Copy_Value(IntegerValue<K>& d,const IntegerValue<K>& s) { d.Key=s.Key; d.Value=s.Value; }
void Copy_Value(PairValue& d,const PairValue& s) { const auto a=s.First,b=s.Second; d.First=a; d.Second=b; d.Value=s.Value; }
template<class V,int Mode> void* Insert(void* self,void* output,const void* source) {
    auto* t=static_cast<Table*>(self); const auto* value=static_cast<const V*>(source);
    std::uint64_t hash;
    if constexpr(Mode>=3) hash=(value->First^0xdeadbeefull)+(value->Second^0xdeadbeefull);
    else hash=Integer_Hash(static_cast<std::uint32_t>(Key(*value)));
    auto pos=Locate(t,hash,*value);
    if(pos.Found) return Result(output,pos.Found,false);
    if(t->Count==0x7ffffffffffffffull && Mode<3) Too_Long();
    if(t->Count==0x666666666666666ull && Mode>=3) Too_Long();
    auto* node=static_cast<Node<V>*>(game_stl::Game_New(sizeof(Node<V>)));
    Copy_Value(node->Value,*value);
    if(To_Float(t->Count+1)/To_Float(t->BucketCount)>t->MaxLoad) {
        if constexpr(Mode==0) foundation::rebuild_identity_buckets(static_cast<foundation::IdentityMap*>(self),Growth(t));
        if constexpr(Mode==1) {
            try{leaf::Rehash_Integer_Table_KU(t,Growth(t));}
            catch(...){game_stl::Game_Delete(node,sizeof(Node<V>));throw;}
        }
        if constexpr(Mode==2) leaf::Rehash_Dword_Map_KY(t,Growth(t));
        if constexpr(Mode==3) {try{leaf::Grow_Pair_Table_NB(t);}catch(...){game_stl::Game_Delete(node,sizeof(Node<V>));throw;}}
        if constexpr(Mode==4) {try{leaf::Rebuild_Pair_Hash_KX(t,Growth(t));}catch(...){game_stl::Game_Delete(node,sizeof(Node<V>));throw;}}
        pos=Locate(t,hash,node->Value);
    }
    Attach(t,pos.Before,&node->Links,hash); return Result(output,&node->Links,true);
}
// Record copied by 14025d310: name, string vector, scalar metadata, dword vector.
struct NamedRecord {
    game_stl::String Name; std::uint32_t Kind; std::uint8_t Pad24[4]; game_stl::Vector<game_stl::String> Names;
    std::uint64_t A40,A48; std::uint32_t A50,A54; std::uint64_t A58,A60,A68,A70,A78; std::uint32_t A80; std::uint8_t Pad84[4]; game_stl::Vector<std::uint32_t> Values;
};
static_assert(offsetof(NamedRecord,Name)==0 && offsetof(NamedRecord,Kind)==0x20 && offsetof(NamedRecord,Names)==0x28);
static_assert(offsetof(NamedRecord,A40)==0x40 && offsetof(NamedRecord,A48)==0x48 && offsetof(NamedRecord,A50)==0x50 && offsetof(NamedRecord,A54)==0x54);
static_assert(offsetof(NamedRecord,A58)==0x58 && offsetof(NamedRecord,A60)==0x60 && offsetof(NamedRecord,A68)==0x68 && offsetof(NamedRecord,A70)==0x70 && offsetof(NamedRecord,A78)==0x78 && offsetof(NamedRecord,A80)==0x80 && offsetof(NamedRecord,Values)==0x88);
struct RasterEntry { RasterEntry* Next; RasterEntry* Prev; void* Object; game_stl::String Name; std::uint32_t A38; std::int32_t References; std::uint8_t Pad40[8]; };
struct RasterCache { std::uint8_t Enabled; std::uint8_t Pad01[7]; RasterEntry* Head; std::uint64_t Count; };
static_assert(offsetof(RasterEntry,Next)==0 && offsetof(RasterEntry,Prev)==8 && offsetof(RasterEntry,Object)==0x10 && offsetof(RasterEntry,Name)==0x18 && offsetof(RasterEntry,References)==0x3c && sizeof(RasterEntry)==0x48);
static_assert(offsetof(RasterCache,Enabled)==0 && offsetof(RasterCache,Head)==8 && offsetof(RasterCache,Count)==0x10);
struct SceneOwner { std::uint8_t Pad[0x80]; void* Scene; };
static_assert(offsetof(SceneOwner,Scene)==0x80);
struct Record48 { std::uint32_t Id,Pad04; std::uint64_t Object; std::uint32_t Values[7]; std::uint8_t Flags[3],Pad2f; };
struct Record88 { std::uint8_t Data[0x58]; };
static_assert(offsetof(Record48,Id)==0 && offsetof(Record48,Object)==8 && offsetof(Record48,Values)==0x10 && offsetof(Record48,Flags)==0x2c && sizeof(Record48)==0x30 && sizeof(Record88)==0x58);
struct SaveOwner { game_stl::Vector<void*> Objects; std::uint8_t Pad18[0x18]; std::uint32_t Value; };
static_assert(offsetof(SaveOwner,Objects)==0 && offsetof(SaveOwner,Value)==0x30);
// GameModeManagerClass, RTTI at 14085af20; destructor writes shown by 140289750.
struct UIManager {
    std::uint8_t Pad0[0xfc0]; void* Projection; std::uint8_t Padfc8[0x40]; float ScaleX,ScaleY;
    std::uint8_t Pad1010[0x110c]; std::int32_t Mode; std::uint8_t Pad2120[0xa8]; void* Components[10]; std::uint8_t Pad2218[0x81c]; std::uint8_t Alternate;
};
static_assert(offsetof(UIManager,Projection)==0xfc0 && offsetof(UIManager,ScaleX)==0x1008 && offsetof(UIManager,ScaleY)==0x100c && offsetof(UIManager,Mode)==0x211c && offsetof(UIManager,Components)==0x21c8 && offsetof(UIManager,Alternate)==0x2a34);
struct NamedElement { std::uint8_t Data[0x70]; };
static_assert(sizeof(NamedElement)==0x70);
// Environment preset (no vtable): strings and scalar/color defaults from 140271d20.
struct Environment {
    game_stl::String Name,Text20,Text40; float ColorAndAngles[24]; std::uint8_t PadC0[0x24];
    float DistanceE4,DistanceE8,ScaleEC,ScaleF0,ScaleF4; std::uint8_t EnabledF8,PadF9[3]; float ZeroFC,Zero100;
    float Response104[6]; std::uint8_t Pad11C[4]; float Response120[9]; std::uint8_t Pad144[4];
    game_stl::String Text148; float Zero168,Scale16C,Distance170,Rate174; game_stl::String Clouds;
};
static_assert(offsetof(Environment,Name)==0 && offsetof(Environment,Text20)==0x20 && offsetof(Environment,Text40)==0x40 && offsetof(Environment,ColorAndAngles)==0x60);
static_assert(offsetof(Environment,DistanceE4)==0xe4 && offsetof(Environment,DistanceE8)==0xe8 && offsetof(Environment,ScaleEC)==0xec && offsetof(Environment,ScaleF0)==0xf0 && offsetof(Environment,ScaleF4)==0xf4);
static_assert(offsetof(Environment,EnabledF8)==0xf8 && offsetof(Environment,ZeroFC)==0xfc && offsetof(Environment,Zero100)==0x100 && offsetof(Environment,Response104)==0x104 && offsetof(Environment,Response120)==0x120);
static_assert(offsetof(Environment,Text148)==0x148 && offsetof(Environment,Zero168)==0x168 && offsetof(Environment,Scale16C)==0x16c && offsetof(Environment,Distance170)==0x170 && offsetof(Environment,Rate174)==0x174 && offsetof(Environment,Clouds)==0x178);
struct Sample { float Polar,Azimuth,X,Y,Z,Coefficients[9]; };
static_assert(offsetof(Sample,Polar)==0 && offsetof(Sample,Azimuth)==4 && offsetof(Sample,X)==8 && offsetof(Sample,Y)==12 && offsetof(Sample,Z)==16 && offsetof(Sample,Coefficients)==20 && sizeof(Sample)==56);
float Tiny_Sin(float x) { return (std::bit_cast<std::uint32_t>(x)&0x7f800000u)>0x1d000000u?foundation::Sine(x):x; }
float Tiny_Cos(float x) { return (std::bit_cast<std::uint32_t>(x)&0x7f800000u)>0x1d000000u?foundation::Cosine(x):1.0f; }
// Thread and reference-count records: the final four bytes are padding, and
// the original copies those indeterminate stack bytes with MOVUPS as well.
struct CountRecord { std::uint64_t Key; std::uint32_t Count; std::uint8_t Padding[4]; };
struct CountOwner { std::uint8_t Pad[0x190]; DynamicVectorClass<CountRecord> Counts; };
struct ThreadObject { void* VTable; volatile std::uint8_t Started; std::uint8_t Finished,Pad0a[6]; std::uint64_t Handle10,Handle18; std::uint32_t Id; };
static_assert(offsetof(CountRecord,Key)==0 && offsetof(CountRecord,Count)==8 && sizeof(CountRecord)==16);
static_assert(offsetof(CountOwner,Counts)==0x190);
static_assert(offsetof(ThreadObject,Started)==8 && offsetof(ThreadObject,Finished)==9 && offsetof(ThreadObject,Handle10)==0x10 && offsetof(ThreadObject,Handle18)==0x18 && offsetof(ThreadObject,Id)==0x20);
} // namespace

namespace leaf {
void* Insert_Identity_Dword_QJ(void* self,void* output,const void* value) { return foundation::Insert_Identity_Dword(self,output,value); }
REIMPL_REPLACE(0x1402220f0,leaf::Insert_Identity_Dword_QJ);
void* Insert_Integer_Pointer_QJ(void* self,void* output,const void* value) { return Insert<IntegerValue<std::int32_t>,1>(self,output,value); }
REIMPL_REPLACE(0x140241df0,leaf::Insert_Integer_Pointer_QJ);
void* Insert_Dword_Pointer_QJ(void* self,void* output,const void* value) { return Insert<IntegerValue<std::uint32_t>,2>(self,output,value); }
REIMPL_REPLACE(0x1402d1860,leaf::Insert_Dword_Pointer_QJ);
void* Insert_Pair_Auto_Growth_QJ(void* self,void* output,const void* value) { return Insert<PairValue,3>(self,output,value); }
REIMPL_REPLACE(0x140257870,leaf::Insert_Pair_Auto_Growth_QJ);
void* Insert_Pair_QJ(void* self,void* output,const void* value) { return Insert<PairValue,4>(self,output,value); }
REIMPL_REPLACE(0x140258fe0,leaf::Insert_Pair_QJ);
void* Insert_String_Pointer_QJ(void* self,void* output,const void* value) {
    auto* t=static_cast<Table*>(self); const auto* v=static_cast<const StringValue*>(value);
    const auto hash=static_cast<std::uint64_t>(Name_Hash_Schrage(reinterpret_cast<std::uint64_t>(self),reinterpret_cast<const std::string*>(&v->Key)));
    Position pos; Find_String_Hash_Position_KO(t,&pos,&v->Key,hash);
    if(pos.Found) return Result(output,pos.Found,false);
    if(t->Count==0x492492492492492ull) Too_Long();
    auto* n=static_cast<Node<StringValue>*>(game_stl::Game_New(0x38));
    game_stl::Construct_Empty(&n->Value.Key);
    try {
    Copy_String_Construct(&n->Value.Key,&v->Key); n->Value.Value=v->Value;
    if(To_Float(t->Count+1)/To_Float(t->BucketCount)>t->MaxLoad) { Rehash_String_Nodes_KV(t,Growth(t)); auto* p=static_cast<Position*>(Find_String_Hash_Position_KO(t,&pos,&n->Value.Key,hash)); pos.Before=p->Before; }
    }catch(...){game_stl::Tidy(&n->Value.Key);game_stl::Game_Delete(n,0x38);throw;}
    Attach(t,pos.Before,&n->Links,hash); return Result(output,&n->Links,true);
}
REIMPL_REPLACE(0x14023b240,leaf::Insert_String_Pointer_QJ);
void Copy_Table_Range_QJ(void*,const void* first,const void* last,void* destination) {
    engine::signals::Copy_Deferred_Range(nullptr,first,last,destination);
}
REIMPL_REPLACE(0x140222690,leaf::Copy_Table_Range_QJ);


void Rotate_Vector_Quaternion_QJ(const float* q,const float* v,float* out) {
    const float x=(q[1]*v[2]-v[1]*q[2])+q[3]*v[0];
    const float y=v[1]*q[3]-(q[0]*v[2]-v[0]*q[2]);
    const float z=(v[1]*q[0]-v[0]*q[1])+q[3]*v[2];
    const float w=-((v[0]*q[0]+v[1]*q[1])+v[2]*q[2]);
    // Reload q after each store: output may overlap the quaternion.
    out[0]=((-q[2])*y-(-q[1])*z)+(x*q[3]-w*q[0]);
    out[1]=(y*q[3]-w*q[1])-((-q[2])*x-(-q[0])*z);
    out[2]=((-q[1])*x-(-q[0])*y)+(z*q[3]-w*q[2]);
}
REIMPL_REPLACE(0x140234d90,leaf::Rotate_Vector_Quaternion_QJ);
std::uint64_t Copy_Named_Record_QJ(void*,void* destination,const void* source) {
    auto* d=static_cast<NamedRecord*>(destination); const auto* s=static_cast<const NamedRecord*>(source);
    Copy_String_Construct(&d->Name,&s->Name); d->Kind=s->Kind; d->Names={nullptr,nullptr,nullptr};
    auto* first=s->Names.First; auto* last=s->Names.Last;
    if(first!=last) { Allocate_Vector32_LT(&d->Names,static_cast<std::uint64_t>(last-first)); auto* target=d->Names.First; do { Copy_String_Construct(target,first); ++target; ++first; } while(first!=last); d->Names.Last=target; }
    d->A40=s->A40; d->A48=s->A48; d->A50=s->A50; d->A54=s->A54; d->A58=s->A58; d->A60=s->A60; d->A68=s->A68; d->A70=s->A70; d->A78=s->A78; d->A80=s->A80;
    d->Values={nullptr,nullptr,nullptr}; auto* begin=s->Values.First; auto* end=s->Values.Last;
    if(begin==end) return s->A80;
    const auto count=end-begin;
    auto* data=static_cast<std::uint32_t*>(Allocate_Count_Dwords_IY(&d->Values,static_cast<std::uint64_t>(count)));
    d->Values.First=data; d->Values.Last=data; d->Values.End=data+count;
    auto* target=d->Values.First; std::memmove(target,begin,static_cast<std::size_t>(count)*4); d->Values.Last=target+count;
    return reinterpret_cast<std::uint64_t>(target+count);
}
REIMPL_REPLACE(0x14025d310,leaf::Copy_Named_Record_QJ);
// Native font ownership: game/text/font_manager.cpp and font_policy.cpp.
void Expand_Scene_Bounds_QJ(void* self,float horizontal,float value) {
    auto* owner=static_cast<SceneOwner*>(self);
    // Stack spans are 0x30 for bounds output, then 0x10 for each vector.
    float bounds[12]; Scene_Bounds_MY(owner->Scene,bounds);
    const float x=bounds[3]*1.100000023841858f,y=bounds[4]*1.100000023841858f,z=bounds[5]*1.100000023841858f; // 140819b38
    float low[4],high[4],size[4]; low[0]=bounds[0]-x; low[1]=bounds[1]-y; low[2]=bounds[2]-z;
    high[0]=x+bounds[0]; high[1]=y+bounds[1]; high[2]=z+bounds[2]; size[0]=horizontal; size[1]=horizontal; size[2]=high[2]-low[2];
    Forward_Scene_Cell_Size_FK(owner->Scene,reinterpret_cast<std::uintptr_t>(low),reinterpret_cast<std::uintptr_t>(high),reinterpret_cast<std::uintptr_t>(size),value);
}
REIMPL_REPLACE(0x1402753e0,leaf::Expand_Scene_Bounds_QJ);

std::uint32_t Save_Object_List_QJ(void* self,ChunkWriterClass* writer,std::uint8_t flag) {
    auto* owner=static_cast<SaveOwner*>(self);
    std::uint8_t ok=static_cast<std::uint8_t>(writer->Begin_Chunk(0))&1;
    ok &= static_cast<std::uint8_t>(writer->Begin_Micro_Chunk(0)); ok &= static_cast<std::uint8_t>(writer->Write(&owner->Value,4,nullptr));
    ok &= static_cast<std::uint8_t>(writer->End_Micro_Chunk()); ok &= static_cast<std::uint8_t>(writer->End_Chunk());
    for(std::int32_t i=0;i<static_cast<std::int32_t>((reinterpret_cast<std::intptr_t>(owner->Objects.Last)-reinterpret_cast<std::intptr_t>(owner->Objects.First))>>3);++i) {
        ok &= static_cast<std::uint8_t>(writer->Begin_Chunk(1));
        ok &= static_cast<std::uint8_t>(Save_Manager_State_PZ(owner->Objects.First[i],writer,flag));
        ok &= static_cast<std::uint8_t>(writer->End_Chunk());
    }
    return ok;
}
REIMPL_REPLACE(0x140297d50,leaf::Save_Object_List_QJ);
bool Append_Record48_QJ(void* self,const void* value) {
    auto* v=static_cast<DynamicVectorClass<Record48>*>(self); const auto* src=static_cast<const Record48*>(value);
    if(v->ActiveCount>=v->VectorMax) { const auto cap=v->VectorMax; Resize_Record48_Vector_NU(v,static_cast<std::uint32_t>(cap+(cap/10<10?10:cap/10)),0,1); }
    auto* d=v->Vector+v->ActiveCount; ++v->ActiveCount; d->Id=src->Id; d->Object=src->Object; for(int i=0;i<7;++i) d->Values[i]=src->Values[i]; for(int i=0;i<3;++i) d->Flags[i]=src->Flags[i]; return true;
}
REIMPL_REPLACE(0x14029ba80,leaf::Append_Record48_QJ);
bool Prepend_Record88_QJ(void* self,void* value) {
    auto* v=static_cast<DynamicVectorClass<Record88>*>(self);
    if(v->ActiveCount>=v->VectorMax) { const auto cap=v->VectorMax; Resize_Selection_Records_PQ(v,cap+(cap/10<10?10:cap/10),0,1); }
    const auto count=v->ActiveCount;
    if(count>0) {
        if(v->IsAllocated) std::memmove(v->Vector+1,v->Vector,static_cast<std::size_t>(count)*0x58);
        else for(auto i=count;i>0;--i) reimpl::original<void*(*)(void*,void*)>(0x14029b350)(v->Vector+i,v->Vector+i-1);
    }
    reimpl::original<void*(*)(void*,void*)>(0x14029b350)(v->Vector,value); ++v->ActiveCount; return true;
}
REIMPL_REPLACE(0x14029bb40,leaf::Prepend_Record88_QJ);
void* Pop_Command_Packet_QJ(void*,void* source,std::uint32_t* command) {
    return events::Pop_Command_Packet(static_cast<net::Connection*>(source),command);
}
REIMPL_REPLACE(0x1402c1000,leaf::Pop_Command_Packet_QJ);
void* Delete_Named_Elements_QJ(void* self,std::uint32_t flags) {
    auto* first=static_cast<NamedElement*>(self);
    if(flags&2) {
        auto* count=reinterpret_cast<std::uint64_t*>(self)-1; auto n=*count;
        for(auto* current=first+n;n!=0;--n) { --current; Destroy_Named_Record_LU(current); }
        if(flags&1) game_stl::Game_Delete(count,*count*0x70+8);
        return count;
    }
    Destroy_Named_Record_LU(self); if(flags&1) game_stl::Game_Delete(self,0x70); return self;
}
REIMPL_REPLACE(0x1402dc850,leaf::Delete_Named_Elements_QJ);
void Position_Ten_Components_QJ(void* self) {
    auto* ui=static_cast<UIManager*>(self); if(ui->Mode!=1) return;
    const char* name=ui->Alternate?"day_clock":"fight_bar_g";
    auto* object=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(ui->Alternate?0x2b2:0));
    float position[4]; leaf::Get_Triple_Via_Object_C8_AK(object,reinterpret_cast<std::uint64_t>(name),position);
    position[0]=std::floor(position[0])+0.5f; position[1]=std::floor(position[1])+0.5f; // 1408007c0
    float projected[2]={0,0};
    for(int i=0;i<10;++i) {
        auto* component=ui->Components[i]; const auto* spacing=static_cast<const float*>(statics::Field_Subobject_Or_Null<0x80, 0x2f8>(component));
        Project_World_Point_BW(ui->Projection,position,&projected[0],&projected[1],nullptr);
        projected[0]*=ui->ScaleX; projected[1]*=ui->ScaleY; Set_Component_Position_OQ(component,projected,nullptr,1); position[0]+=spacing[0];
    }
}
REIMPL_REPLACE(0x1402fca50,leaf::Position_Ten_Components_QJ);
} // namespace leaf

namespace leaf {
void* Construct_Environment_QJ(void* self) {
    auto* e=static_cast<Environment*>(self);
    // Only the first qword of each SSO buffer is cleared by the constructor.
    auto empty=[](game_stl::String& text) { text.Capacity=15; text.Size=0; text.Pointer=nullptr; };
    empty(e->Name); empty(e->Text20); empty(e->Text40);
    e->ColorAndAngles[0]=1; e->ColorAndAngles[1]=1; e->ColorAndAngles[2]=1; e->ColorAndAngles[3]=0; e->ColorAndAngles[4]=0; e->ColorAndAngles[5]=0;
    e->DistanceE4=1000; e->DistanceE8=10000; e->ScaleEC=1; e->ScaleF0=1; e->ScaleF4=1; e->EnabledF8=0; e->ZeroFC=0; e->Zero100=0;
    e->Response104[0]=0.3f; e->Response104[1]=0.3f; e->Response104[2]=0.7f; e->Response104[3]=0.5f; e->Response104[4]=0.5f; e->Response104[5]=0.5f;
    e->Response120[0]=1; e->Response120[1]=0; e->Response120[2]=0; e->Response120[3]=1; e->Response120[4]=0; e->Response120[5]=0; e->Response120[6]=0; e->Response120[7]=0.9f; e->Response120[8]=0;
    e->Zero168=0; e->Scale16C=2; e->Distance170=500; e->Rate174=30;
    empty(e->Text148); empty(e->Clouds); e->Clouds.Size=10;
    std::memmove(e->Clouds.Buffer,"W_Clouds00",10); e->Clouds.Buffer[10]=0;
    e->ColorAndAngles[9]=1; e->ColorAndAngles[10]=1; e->ColorAndAngles[11]=1;
    for(int i=12;i<=17;++i) e->ColorAndAngles[i]=0.75f;
    e->ColorAndAngles[18]=0; e->ColorAndAngles[6]=0.75f; e->ColorAndAngles[7]=0.5f; e->ColorAndAngles[8]=0.5f;
    e->ColorAndAngles[19]=std::bit_cast<float>(0x40060a92u); e->ColorAndAngles[20]=std::bit_cast<float>(0x406a9280u); e->ColorAndAngles[21]=std::bit_cast<float>(0x3f490fdbu); e->ColorAndAngles[22]=std::bit_cast<float>(0xbe32b8c3u); e->ColorAndAngles[23]=std::bit_cast<float>(0xbe32b8c3u);
    // Capacity was just set to 15: the inlined grow branch cannot be entered.
    e->Name.Size=13; std::memmove(e->Name.Buffer,"Environment 1",13); e->Name.Buffer[13]=0;
    e->Text148.Size=0; e->Text148.Buffer[0]=0; e->Text20.Size=0; e->Text20.Buffer[0]=0; e->Text40.Size=0; e->Text40.Buffer[0]=0;
    return self;
}
REIMPL_REPLACE(0x140271d20,leaf::Construct_Environment_QJ);
void Initialize_Spherical_Samples_QJ() {
    auto* samples=reimpl::at<Sample>(0x140a807c0);
    auto* seed=foundation::Free_Random_State_Field<std::uint32_t>();
    const float scale=1.0f/100.0f; // 1407ffaf8 / 1408007f0
    const float tau=3.1415927410125732f*2.0f; // 1408007dc, 1408007d4
    for(int i=0;i<100;++i) for(int j=0;j<100;++j) {
        const auto a=*seed*0x41c64e6du+0xbdfu; const auto b=a*0x41c64e6du+0xbdfu; *seed=b;
        const float u=((static_cast<float>((a>>10)&0x7fff)/32767.0f)*1.0f+0.0f+static_cast<float>(i))*scale;
        const float v=((static_cast<float>((b>>10)&0x7fff)/32767.0f)*1.0f+0.0f+static_cast<float>(j))*scale;
        const float root=foundation::Square_Root(1.0f-u);
        const float polar=reimpl::call<float>(0x1407823c8,root)*2.0f;
        float azimuth=tau*v; auto& sample=samples[j*100+i]; sample.Azimuth=azimuth; sample.Polar=polar;
        float sine=Tiny_Sin(polar); const float cosine=Tiny_Cos(azimuth); sample.X=cosine*sine;
        sine=Tiny_Sin(polar); azimuth=Tiny_Sin(azimuth); sample.Y=azimuth*sine;
        const float z=Tiny_Cos(polar); sample.Z=z;
        // Coefficients at 140854f64, 140854f74, 140854f60, 140854f68.
        sample.Coefficients[0]=std::bit_cast<float>(0x3e906ec1u);
        sample.Coefficients[2]=z*0.48860299587249756f; sample.Coefficients[1]=sample.Y*0.48860299587249756f; sample.Coefficients[3]=sample.X*0.48860299587249756f;
        sample.Coefficients[4]=(sample.Y*1.0925480127334595f)*sample.X;
        sample.Coefficients[5]=(z*1.0925480127334595f)*sample.Y;
        sample.Coefficients[6]=((z*3.0f)*z-1.0f)*0.31539198756217957f;
        sample.Coefficients[7]=(sample.X*1.0925480127334595f)*z;
        sample.Coefficients[8]=(sample.X*sample.X-sample.Y*sample.Y)*0.5462740063667297f;
    }
    *reimpl::at<std::uint8_t>(0x140b09340)=1;
}
REIMPL_REPLACE(0x1402378a0,leaf::Initialize_Spherical_Samples_QJ);
} // namespace leaf

namespace leaf {

std::int32_t Add_Reference_Count_QJ(void* self,std::uint64_t key,std::uint32_t increment) {
    auto* owner=static_cast<CountOwner*>(self); auto* table=&owner->Counts;
    const auto count=table->ActiveCount; auto* data=table->Vector;
    for(std::int32_t i=0;i<count;++i) if(data[i].Key==key) {
        table->Vector[i].Count+=increment;
        return static_cast<std::int32_t>(table->Vector[i].Count);
    }
    CountRecord record; record.Key=key; record.Count=increment;
    if(table->ActiveCount>=table->VectorMax) { const auto cap=table->VectorMax; Resize_Record16_PC(table,cap+(cap/10<10?10:cap/10),0,1); }
    std::memcpy(table->Vector+table->ActiveCount,&record,sizeof(record)); ++table->ActiveCount;
    return static_cast<std::int32_t>(increment);
}
REIMPL_REPLACE(0x1402821b0,leaf::Add_Reference_Count_QJ);
} // namespace leaf
