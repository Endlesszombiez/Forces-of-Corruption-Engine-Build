#include "game/foundation/dynamic_vector_destructors.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/ui/notifications.hpp"
#include "game/camera/motion_runtime.hpp"
#include "game/render/radar_database.hpp"
#include "game/lua/script/signal_wrapper_cache.hpp"
#include "game/foundation/converter_registry.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/render/fill_rect.hpp"
#include "game/text/font_manager.hpp"
#include "game/foundation/math_runtime.hpp"
// Ready recovery group qp. Names are descriptive where the original is unknown.
#include "leaf_api_qp.hpp"
#include "core/hook.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/leaf/leaf_jv/leaf_api_jv.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_ku/leaf_api_ku.hpp"
#include "game/leaf/leaf_kw/leaf_api_kw.hpp"
#include "game/leaf/leaf_kj/leaf_api_kj.hpp"
#include "game/leaf/leaf_lt/leaf_api_lt.hpp"
#include "game/leaf/leaf_lu/leaf_api_lu.hpp"
#include "game/leaf/leaf_mf/leaf_api_mf.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/leaf/leaf_nh/leaf_api_nh.hpp"
#include "game/leaf/leaf_of/leaf_api_of.hpp"
#include "game/leaf/leaf_or/leaf_api_or.hpp"
#include "game/leaf/leaf_bg/leaf_api_bg.hpp"
#include "game/leaf/leaf_pu/leaf_api_pu.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_qj/leaf_api_qj.hpp"
#include "game/leaf/leaf_qk/leaf_api_qk.hpp"
#include "game/leaf/leaf_ql/leaf_api_ql.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <cmath>
#include <emmintrin.h>

std::int64_t Name_Hash_Schrage(std::uint64_t,const std::string*);
namespace {
// MSVC unordered-map header and doubly-linked bucket ranges, from the five insertions.
struct Link { Link* Next; Link* Prev; };
struct Bucket { Link* First; Link* Last; };
struct Table { std::uint32_t Traits; float MaxLoad; Link* Head; std::uint64_t Count; game_stl::Vector<Bucket> Buckets; std::uint64_t Mask; std::uint64_t BucketCount; };
static_assert(offsetof(Link,Next)==0 && offsetof(Link,Prev)==8);
static_assert(offsetof(Bucket,First)==0 && offsetof(Bucket,Last)==8);
static_assert(offsetof(Table,MaxLoad)==4 && offsetof(Table,Head)==8 && offsetof(Table,Count)==0x10);
static_assert(offsetof(Table,Buckets)==0x18 && offsetof(Table,Mask)==0x30 && offsetof(Table,BucketCount)==0x38);
struct InsertResult { Link* Item; std::uint8_t Inserted; };
static_assert(offsetof(InsertResult,Item)==0 && offsetof(InsertResult,Inserted)==8 && sizeof(InsertResult)==0x10);
template<class K> struct PlainNode { Link Links; K Key; std::uint8_t Padding[8-sizeof(K)]; std::uint64_t Value; };
// Qword keys need no padding array (a zero-size array is not standard C++).
template<> struct PlainNode<std::uint64_t> { Link Links; std::uint64_t Key; std::uint64_t Value; };
struct PersistentNode { Link Links; std::int32_t Key; std::uint32_t Padding; DynamicVectorClass<void*> Units; };
struct TreeHead { TreeHead* Left; TreeHead* Parent; TreeHead* Right; std::uint16_t Flags; std::uint8_t Padding[0x26]; };
struct TreeNode { Link Links; std::uint64_t Key; TreeHead* Head; std::uint64_t Count; std::uint64_t Value; std::uint16_t Flags; std::uint8_t Padding[6]; };
static_assert(offsetof(PlainNode<std::int32_t>,Key)==0x10 && offsetof(PlainNode<std::int32_t>,Value)==0x18 && sizeof(PlainNode<std::int32_t>)==0x20);
static_assert(offsetof(PlainNode<std::uint32_t>,Key)==0x10 && offsetof(PlainNode<std::uint32_t>,Value)==0x18 && sizeof(PlainNode<std::uint32_t>)==0x20);
static_assert(offsetof(PlainNode<std::uint64_t>,Key)==0x10 && offsetof(PlainNode<std::uint64_t>,Value)==0x18 && sizeof(PlainNode<std::uint64_t>)==0x20);
static_assert(offsetof(PersistentNode,Key)==0x10 && offsetof(PersistentNode,Units)==0x18 && sizeof(PersistentNode)==0x30);
static_assert(offsetof(TreeNode,Key)==0x10 && offsetof(TreeNode,Head)==0x18 && offsetof(TreeNode,Count)==0x20 && offsetof(TreeNode,Value)==0x28 && offsetof(TreeNode,Flags)==0x30 && sizeof(TreeNode)==0x38);
static_assert(offsetof(TreeHead,Left)==0 && offsetof(TreeHead,Parent)==8 && offsetof(TreeHead,Right)==0x10 && offsetof(TreeHead,Flags)==0x18 && sizeof(TreeHead)==0x40);
float Unsigned_Float(std::uint64_t n) {
    if(n<0x8000000000000000ull) return static_cast<float>(static_cast<std::int64_t>(n));
    const float half=static_cast<float>(static_cast<std::int64_t>((n>>1)|(n&1))); return half+half;
}
std::uint64_t Hash_Integer(std::uint32_t n) {
    const auto x=(n^0xdeadbeefu)&0x7fffffffu;
    const auto reduced=static_cast<std::int32_t>((x%127773u)*16807u-(x/127773u)*2836u);
    return static_cast<std::uint64_t>(static_cast<std::int64_t>(reduced<0?reduced+0x7fffffff:reduced));
}
template<class N,class K> Link* Find_Before(Table* t,K key,std::uint64_t hash,Link** found) {
    const auto bucket=t->Buckets.First[hash&t->Mask];
    Link* node=bucket.Last; *found=nullptr;
    if(node==t->Head) return t->Head;
    while(key<reinterpret_cast<N*>(node)->Key) {
        if(node==bucket.First) return node;
        node=node->Prev;
    }
    if(reinterpret_cast<N*>(node)->Key>=key) *found=node;
    return node->Next;
}
template<class N,class K,class Init,class Rehash>
void* Insert_Integer(void* self,void* output,const void* input,std::uint64_t limit,Init init,Rehash rehash) {
    auto* t=static_cast<Table*>(self); auto* out=static_cast<InsertResult*>(output);
    const auto* key=static_cast<const K*>(input);
    const auto hash=Hash_Integer(static_cast<std::uint32_t>(*key)); Link* found;
    Link* before=Find_Before<N>(t,*key,hash,&found);
    if(found) { out->Item=found; out->Inserted=0; return output; }
    if(t->Count==limit) reimpl::call<void>(0x1407408dc,reimpl::at<const char>(0x140800768));
    auto* n=static_cast<N*>(game_stl::Game_New(sizeof(N))); n->Key=*key; init(n);
    auto count=t->Count; auto buckets=t->BucketCount;
    if(Unsigned_Float(count+1)/Unsigned_Float(buckets)>t->MaxLoad) {
        float requested=std::ceil(Unsigned_Float(count+1)/t->MaxLoad);
        std::uint64_t high=0;
        if(requested>=9223372036854775808.0f) {
            requested-=9223372036854775808.0f; // 0x140800808
            if(requested<9223372036854775808.0f) high=0x8000000000000000ull;
        }
        const auto converted=static_cast<std::uint64_t>(_mm_cvttss_si64(_mm_set_ss(requested)))+high;
        const auto wanted=converted>8?converted:8;
        if(buckets<wanted) { if(buckets<0x200) { buckets*=8; if(buckets<wanted) buckets=wanted; } else buckets=wanted; }
        rehash(self,buckets);
        before=Find_Before<N>(t,n->Key,hash,&found); count=t->Count;
    }
    Link* previous=before->Prev; t->Count=count+1;
    n->Links.Next=before; n->Links.Prev=previous; previous->Next=&n->Links; before->Prev=&n->Links;
    auto& bucket=t->Buckets.First[hash&t->Mask];
    if(bucket.First==t->Head) { bucket.First=&n->Links; bucket.Last=&n->Links; }
    else if(bucket.First==before) bucket.First=&n->Links;
    else if(bucket.Last==previous) bucket.Last=&n->Links;
    out->Item=&n->Links; out->Inserted=1; return output;
}
// Original-name-unknown message owner: string, cached raster, message vector.
struct MessageOwner { game_stl::String Name; std::uint8_t Padding20[8]; void* Raster; DynamicVectorClass<void*> Messages; };
static_assert(offsetof(MessageOwner,Name)==0 && offsetof(MessageOwner,Raster)==0x28 && offsetof(MessageOwner,Messages)==0x30);
struct QuadOwner { std::uint8_t Padding[0x130]; void** Quads; std::int32_t Count; };
static_assert(offsetof(QuadOwner,Quads)==0x130 && offsetof(QuadOwner,Count)==0x138);
struct RenderTarget { std::uint8_t Padding[0x4c]; std::uint32_t Mode,Width,Height; float ScaleX,ScaleY; std::uint32_t Format; };
static_assert(offsetof(RenderTarget,Mode)==0x4c && offsetof(RenderTarget,Width)==0x50 && offsetof(RenderTarget,Height)==0x54 && offsetof(RenderTarget,ScaleX)==0x58 && offsetof(RenderTarget,ScaleY)==0x5c && offsetof(RenderTarget,Format)==0x60);
// GUIGadgetTextClass, RTTI 0x140850760; member offsets from destructor.
struct GadgetText { void* VTable; std::uint8_t Padding08[0x90]; DynamicVectorClass<void*> DrawTexts; std::uint8_t PaddingB0[8]; game_stl::WString Text; };
static_assert(offsetof(GadgetText,VTable)==0 && offsetof(GadgetText,DrawTexts)==0x98 && offsetof(GadgetText,Text)==0xb8);
struct MapOwner { std::uint8_t Padding[0xa20]; std::uint8_t Maps[0x40]; };
static_assert(offsetof(MapOwner,Maps)==0xa20);
// FillRectClass / RefCountClass original vtables, 0x140859990 / 0x1407ff8b8.
struct DeferredPairOwner { std::uint8_t Padding[0x40]; void* First; void* Second; };
struct DeferredPair { void* First; void* Second; void* Owner; };
static_assert(offsetof(DeferredPairOwner,First)==0x40 && offsetof(DeferredPairOwner,Second)==0x48);
static_assert(offsetof(DeferredPair,First)==0 && offsetof(DeferredPair,Second)==8 && offsetof(DeferredPair,Owner)==0x10 && sizeof(DeferredPair)==0x18);
struct Record48 { std::int32_t Id; std::uint32_t Padding; void* Object; std::uint32_t Values[7]; std::uint8_t Flags[3]; std::uint8_t Tail; };
static_assert(offsetof(Record48,Id)==0 && offsetof(Record48,Object)==8 && offsetof(Record48,Values)==0x10 && offsetof(Record48,Flags)==0x2c && sizeof(Record48)==0x30);
struct RecordOwner { std::uint8_t Padding[0x5f0]; DynamicVectorClass<Record48> Records; };
static_assert(offsetof(RecordOwner,Records)==0x5f0);
struct PreviewOwner { std::uint8_t Padding[0x211c]; std::uint32_t State; std::uint8_t Padding2120[0x579]; std::uint8_t Flag; };
static_assert(offsetof(PreviewOwner,State)==0x211c && offsetof(PreviewOwner,Flag)==0x2699);
struct PositionType { std::uint8_t Padding[0x8e]; std::uint8_t Planar; std::uint8_t Padding8f[0x20ad]; float Distance; std::uint8_t Padding2140[0x70]; float Height; };
static_assert(offsetof(PositionType,Planar)==0x8e && offsetof(PositionType,Distance)==0x213c && offsetof(PositionType,Height)==0x21b0);
struct PositionedObject { std::uint8_t Padding[0x78]; float Position[3]; std::uint8_t Padding84[0x214]; PositionType* Type; };
static_assert(offsetof(PositionedObject,Position)==0x78 && offsetof(PositionedObject,Type)==0x298);
struct PositionOwner { std::uint8_t Padding[0x28]; PositionedObject* Object; };
static_assert(offsetof(PositionOwner,Object)==0x28);
struct Matrix { float Rows[4][4]; };
static_assert(sizeof(Matrix)==0x40 && offsetof(Matrix,Rows)==0);
// Camera projection fields and two 0x108-byte frusta, as read by 1401417c0.
struct Camera { std::uint8_t Transform[0x30]; float Near,Far; std::uint8_t Padding38[4]; float FarOverride; std::uint8_t Padding40[4]; std::int32_t Orthographic; float Fov,Aspect,Left,Right,Bottom,Top; std::uint8_t HasClip; std::uint8_t Padding61[3]; std::int32_t Clip[4]; std::uint8_t Padding74[0x80]; std::uint8_t Frustum[0x108]; std::uint8_t FullFrustum[0x108]; };
static_assert(offsetof(Camera,Transform)==0 && offsetof(Camera,Near)==0x30 && offsetof(Camera,Far)==0x34 && offsetof(Camera,FarOverride)==0x3c);
static_assert(offsetof(Camera,Orthographic)==0x44 && offsetof(Camera,Fov)==0x48 && offsetof(Camera,Aspect)==0x4c);
static_assert(offsetof(Camera,Left)==0x50 && offsetof(Camera,Right)==0x54 && offsetof(Camera,Bottom)==0x58 && offsetof(Camera,Top)==0x5c);
static_assert(offsetof(Camera,HasClip)==0x60 && offsetof(Camera,Clip)==0x64 && offsetof(Camera,Frustum)==0xf4 && offsetof(Camera,FullFrustum)==0x1fc);
struct StringPointer { game_stl::String Key; void* Value; };
struct SearchResult { void* Before; void* Found; };
static_assert(offsetof(StringPointer,Key)==0 && offsetof(StringPointer,Value)==0x20 && sizeof(StringPointer)==0x28);
static_assert(offsetof(SearchResult,Before)==0 && offsetof(SearchResult,Found)==8 && sizeof(SearchResult)==0x10);
}
namespace leaf {
void* Insert_Persistent_Units_QP(void* self,void* result,const void* key) {
    return Insert_Integer<PersistentNode,std::int32_t>(self,result,key,0x555555555555555ull,[](PersistentNode* n) { leaf::Install_Persistent_Units_Vector_QP(&n->Units); n->Units.Vector=nullptr; n->Units.ActiveCount=0; n->Units.VectorMax=0; n->Units.IsAllocated=0; },Rehash_Bucketed_Node_Map_Entry);
}
REIMPL_REPLACE(0x140045af0,leaf::Insert_Persistent_Units_QP);
void Destroy_Message_Owner_QP(void* self) {
    engine::ui::Destroy_Notification_Owner(*static_cast<engine::ui::Notification_Owner*>(self));
}
REIMPL_REPLACE(0x140049080,leaf::Destroy_Message_Owner_QP);
void* Find_Containing_Quad_QP(void* self,const float* point) {
    auto* o=static_cast<QuadOwner*>(self); std::int32_t index=static_cast<std::int32_t>(static_cast<std::uint32_t>(o->Count)-1);
    for(std::int64_t i=index;i>=0;--i,--index) {
        float copy[4]; std::memcpy(copy,point,12);
        if(Point_In_Quad_QI(o->Quads[i],copy)) return o->Quads[index];
    }
    return nullptr;
}
REIMPL_REPLACE(0x140137130,leaf::Find_Containing_Quad_QP);




std::uintptr_t Attach_Signal_If_Present_QP(void*,void* generator,void* listener,std::int32_t key) {
    if(generator && listener) return SignalGenerator_Attach_OR(generator,key,listener);
    return reinterpret_cast<std::uintptr_t>(generator);
}
REIMPL_REPLACE(0x140220e90,leaf::Attach_Signal_If_Present_QP);

void* Insert_Identity_Zero_QP(void* self,void* output,const void* key) {
    return Insert_Integer<PlainNode<std::uint64_t>,std::uint64_t>(self,output,key,0x7ffffffffffffffull,[](auto* n) { n->Value=0; },[](void* t,std::uint64_t count) { foundation::rebuild_identity_buckets(static_cast<foundation::IdentityMap*>(t),count); });
}
REIMPL_REPLACE(0x14022b3f0,leaf::Insert_Identity_Zero_QP);


void* Construct_UInt_Conversion_QP(void* self,const void* name) {
    foundation::Install_Conversion_Base_Table(self); auto* map=reinterpret_cast<Table*>(foundation::Conversion_Names());
    const auto hash=Name_Hash_Schrage(reinterpret_cast<std::uint64_t>(map),reinterpret_cast<const std::string*>(name));
    SearchResult result;
    auto* position=static_cast<SearchResult*>(Find_String_Hash_Position_KO(map,&result,name,static_cast<std::uint64_t>(hash)));
    void* found=position->Found; if(!found) found=map->Head;
    if(found==map->Head) {
        StringPointer value; Copy_String_Construct(&value.Key,name);
        struct Cleanup{game_stl::String* Text;~Cleanup(){game_stl::Tidy(Text);}} cleanup{&value.Key};value.Value=self;
        Insert_String_Pointer_QJ(map,&result,&value);
    }
    return self;
}
REIMPL_REPLACE(0x14023ae90,leaf::Construct_UInt_Conversion_QP);
// Registered as a void post-load callback by 1402597c6 -> 1401ff040.
void Register_Deferred_Pair_QP(void* self) {
    auto* o=static_cast<DeferredPairOwner*>(self);
    if(o->First && o->Second) { DeferredPair value{o->First,o->Second,self}; InsertResult result; Insert_Pair_QJ(&engine::lua::Signal_Wrapper_Cache(),&result,&value); }
}
REIMPL_REPLACE(0x140258fa0,leaf::Register_Deferred_Pair_QP);
bool Destroy_Fill_Rect_QP(void* self) {
    return engine::graphics::Destroy_Fill_Rect(self);
}
REIMPL_REPLACE(0x140268290,leaf::Destroy_Fill_Rect_QP);
void* Insert_Identity_Tree_QP(void* self,void* result,const void* key) {
    return Insert_Integer<TreeNode,std::uint64_t>(self,result,key,0x492492492492492ull,[](TreeNode* n) {
        n->Head=nullptr; n->Count=0; auto* h=static_cast<TreeHead*>(game_stl::Game_New(0x40)); h->Left=h; h->Parent=h; h->Right=h; h->Flags=0x101;
        n->Head=h; n->Value=0; n->Flags=0;
    },[](void* t,std::uint64_t count) { foundation::rebuild_identity_buckets(static_cast<foundation::IdentityMap*>(t),count); });
}
REIMPL_REPLACE(0x14027dc60,leaf::Insert_Identity_Tree_QP);
bool Append_Position_Record_QP(void* self,std::int32_t id,void* object,std::uint32_t value,const std::uint32_t* first,const std::uint32_t* second,std::uint8_t a,std::uint8_t b,std::uint8_t c) {
    if(id<*engine::simulation::Synchronizer_Field<std::int32_t,0x0>() || !object) return false;
    Record48 record; record.Id=id; record.Object=object; record.Values[0]=value;
    for(int i=0;i<3;++i) record.Values[1+i]=first[i];
    for(int i=0;i<3;++i) record.Values[4+i]=second[i];
    record.Flags[0]=a; record.Flags[1]=b; record.Flags[2]=c;
    return Append_Record48_QJ(&static_cast<RecordOwner*>(self)->Records,&record);
}
REIMPL_REPLACE(0x1402bd230,leaf::Append_Position_Record_QP);
void Forward_Movement_QP(void* self,float* position,float duration,float x,float y,float z,std::uint8_t polar,void* identity,std::uint8_t flag,std::uint8_t identityFlag) {
    Queue_Movement_OF(self,position,duration,x,y,z,polar,identity,flag,identityFlag);
}
REIMPL_REPLACE(0x1402cdb60,leaf::Forward_Movement_QP);
void Forward_Rotation_QP(void* self,float* position,float duration,float x,float y,float z,std::uint8_t polar,void* identity,std::uint8_t flag,std::uint8_t identityFlag) {
    Update_Rotation_Track_QL(self,position,duration,x,y,z,polar,identity,flag,identityFlag);
}
REIMPL_REPLACE(0x1402cdb80,leaf::Forward_Rotation_QP);
std::uintptr_t Render_Preview_If_Active_QP(void* self) {
    auto* o=static_cast<PreviewOwner*>(self); const auto state=o->State;
    if(state==2 || (state==3 && o->Flag==0)) return Render_Preview_MF(engine::graphics::Radar_Field<void,0x0>());
    return state;
}
REIMPL_REPLACE(0x1403010d0,leaf::Render_Preview_If_Active_QP);
void* Insert_Unsigned_Zero_QP(void* self,void* result,const void* key) {
    return Insert_Integer<PlainNode<std::uint32_t>,std::uint32_t>(self,result,key,0x7ffffffffffffffull,[](auto* n) { n->Value=0; },Rehash_Unsigned_Dword_Nodes_QK);
}
REIMPL_REPLACE(0x140325750,leaf::Insert_Unsigned_Zero_QP);
std::uintptr_t Command_Map_Button_One_QP() {
    auto* bar=engine::ui::Command_Bar_At<void,0x140b27f60>(); Capture_Command_Position(bar,1); return CommandBar_Map_Click_OR(bar,0,1,0);
}
REIMPL_REPLACE(0x140346850,leaf::Command_Map_Button_One_QP);
extern "C" void* Owned_Named_Method_140346850() noexcept {return reinterpret_cast<void*>(&leaf::Command_Map_Button_One_QP);}
std::uintptr_t Command_Map_Button_Zero_QP() {
    auto* bar=engine::ui::Command_Bar_At<void,0x140b27f60>(); Capture_Command_Position(bar,0); return CommandBar_Map_Click_OR(bar,0,0,0);
}
REIMPL_REPLACE(0x1403468a0,leaf::Command_Map_Button_Zero_QP);
extern "C" void* Owned_Named_Method_1403468a0() noexcept {return reinterpret_cast<void*>(&leaf::Command_Map_Button_Zero_QP);}
bool Position_Beside_Other_Faction_QP(void* self,float* output) {
    auto* other=static_cast<PositionedObject*>(Nearest_Other_Faction_Object_QK(self)); if(!other) return false;
    auto* owner=static_cast<PositionOwner*>(self); auto* object=owner->Object;
    const float distance=object->Type->Distance; if(!(distance>0.0f)) return false;
    const float ox=other->Position[0],oy=other->Position[1],oz=other->Position[2];
    float dx=object->Position[0]-ox,dy=object->Position[1]-oy,dz=object->Position[2]-oz;
    const float length=foundation::Square_Root((dx*dx+dy*dy)+dz*dz);
    if(length>0.0f) { const float reciprocal=1.0f/length; dx*=reciprocal; dy*=reciprocal; dz*=reciprocal; }
    object=owner->Object; auto* type=object->Type;
    float z=oz+dz*distance; if(type->Planar==1) z=oz;
    output[0]=ox+dx*distance; output[1]=oy+dy*distance; output[2]=z+type->Height; return true;
}
REIMPL_REPLACE(0x14042a4f0,leaf::Position_Beside_Other_Faction_QP);
std::uintptr_t Forward_Global_Position_Key_QP(void*,float* position,float x,float y,float z,std::uint8_t polar,void* object,std::uint8_t flag,std::uint8_t attached) {
    return Forward_Position_Key_LU(engine::camera::Motion_Field<void,0x0>(),position,x,y,z,polar,object,flag,attached);
}
REIMPL_REPLACE(0x14044c9f0,leaf::Forward_Global_Position_Key_QP);
} // namespace leaf

namespace {
void Destroy_Persistent_Units_Vector(void*);
void* Delete_Persistent_Units_Vector(void* p,std::uint32_t flags){Destroy_Persistent_Units_Vector(p);if(flags&1)foundation::Deallocate_Sized(p,0x18);return p;}
void* (*const persistent_vector_table[])(void*,std::uint32_t)={Delete_Persistent_Units_Vector};
void Destroy_Persistent_Units_Vector(void* p){leaf::Install_Persistent_Units_Vector_QP(p);foundation::Free_Dynamic_Vector_Storage(static_cast<foundation::AnyDynamicVector*>(p),nullptr);}
}
namespace leaf {void Install_Persistent_Units_Vector_QP(void* p) noexcept {*static_cast<const void**>(p)=persistent_vector_table;}}
REIMPL_REPLACE(0x140046570,Destroy_Persistent_Units_Vector);
REIMPL_REPLACE(0x140046e50,Delete_Persistent_Units_Vector);
