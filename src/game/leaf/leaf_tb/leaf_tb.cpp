#include "game/leaf/leaf_ba/leaf_api_ba.hpp"
#include "game/leaf/leaf_w/leaf_api_w.hpp"
#include "game/leaf/leaf_o/model_index_flag.hpp"
#include "game/leaf/leaf_r/leaf_api_r.hpp"
#include "game/ui/named_category_count.hpp"
#include "game/statics/static_templates.hpp"
#include "game/statics/record104_storage.hpp"
#include "game/statics/record12_storage.hpp"
#include "game/foundation/name_references.hpp"
#include "game/render/game_scene.hpp"
#include "game/render/galactic_camera.hpp"
#include "game/config/game_constants.hpp"
#include "game/modes/hero_clash.hpp"
#include "game/modes/manager.hpp"
#include "game/simulation/frame_information.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/story/tutorial_state.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/render/terrain_water.hpp"
#include "game/render/effect_bindings.hpp"
#include "game/net/primary_network.hpp"
#include "game/net/connection_manager.hpp"
#include "game/timing/clock.hpp"
#include "game/players/registry_access.hpp"
#include "game/leaf/leaf_pa/leaf_api_pa.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_ih/leaf_api_ih.hpp"
#include "game/collision/collision_common.hpp"
#include "leaf_api_tb.hpp"
#include "core/hook.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/core/debug.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_ry/leaf_api_ry.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include "game/leaf/leaf_lv/leaf_api_lv.hpp"
#include "game/leaf/leaf_ly/leaf_api_ly.hpp"
#include "game/leaf/leaf_ms/leaf_api_ms.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/leaf/leaf_sp/leaf_api_sp.hpp"
#include "game/leaf/leaf_sr/leaf_api_sr.hpp"
#include "game/leaf/leaf_is/leaf_api_is.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_in/leaf_api_in.hpp"
#include "game/leaf/leaf_sk/leaf_api_sk.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_jz/leaf_api_jz.hpp"
#include "game/leaf/leaf_kk/leaf_api_kk.hpp"
#include "game/leaf/leaf_bd/leaf_api_bd.hpp"
#include "game/leaf/leaf_jr/leaf_api_jr.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_rv/leaf_api_rv.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_sm/leaf_api_sm.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_nt/leaf_api_nt.hpp"
#include "game/leaf/leaf_rj/leaf_api_rj.hpp"
#include "game/leaf/leaf_rp/leaf_api_rp.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <cmath>
#include <intrin.h>

namespace {
using U8=std::uint8_t; using U32=std::uint32_t; using U64=std::uint64_t; using I32=std::int32_t;
using game_stl::Vector;
// Original names unknown unless identified below. Layouts follow the assigned disassembly.
#define FIELD(T,F,O) static_assert(offsetof(T,F)==O)
struct Triple { U32 X,Y,Z; }; static_assert(sizeof(Triple)==12);
struct Quad { U64 A,B; }; static_assert(sizeof(Quad)==16);
struct Record48 { U8 Data[0x18]; Vector<game_stl::String> Names; }; static_assert(sizeof(Record48)==0x30); FIELD(Record48,Names,0x18);
struct Record104 { U8 Data[0x68]; }; static_assert(sizeof(Record104)==0x68);
struct NamedReference { U64 Key; U8 References[0x20]; }; static_assert(sizeof(NamedReference)==0x28); FIELD(NamedReference,References,8);
U64 Growth_TB(U64 capacity,U64 requested,U64 maximum) { if(capacity>maximum-(capacity>>1)) return maximum; const auto grown=capacity+(capacity>>1); return grown<requested?requested:grown; }
// Reference-counted receivers: signature from call sites 140144a27/a83/b03/b93,
// 140144abf/b3f/bcc/bf2 and 140607e77/ed3/f59/ff8/f12/f98/8031.
// Only RCX is defined after preceding calls; return values are ignored (slots 0 and 1).
void Ref_TB(void* object) { if(object) (*reinterpret_cast<void(***)(void*)>(object))[0](object); }
void Release_TB(void* object) { if(object) (*reinterpret_cast<void(***)(void*)>(object))[1](object); }
void** Copy_Refs_TB(void** first,void** last,void** out,bool clear) {
    auto* begin=out;
    try { for(;first!=last;++first,++out) { *out=*first; Ref_TB(*out); } }
    catch(...) { for(auto* p=begin;p!=out;++p) { Release_TB(*p); if(clear) *p=nullptr; } throw; }
    return out;
}
struct TreeNode { TreeNode* Left; TreeNode* Parent; TreeNode* Right; U8 Color,Nil; U8 Pad[6]; U32 Key; U8 Pad24[4]; U64 Value[3]; };
FIELD(TreeNode,Left,0); FIELD(TreeNode,Parent,8); FIELD(TreeNode,Right,0x10); FIELD(TreeNode,Color,0x18); FIELD(TreeNode,Nil,0x19); FIELD(TreeNode,Key,0x20); FIELD(TreeNode,Value,0x28);
struct Tree { TreeNode* Head; U64 Size; }; FIELD(Tree,Head,0); FIELD(Tree,Size,8);
void* Tree_Value_TB(void* self,const U32* key,bool vector) {
    auto* tree=static_cast<Tree*>(self); auto* head=tree->Head; auto* node=head->Parent; auto* found=head;
    struct Location { TreeNode* Parent; U32 Left; U32 Pad; } location{node,0,0};
    const auto value=*key;
    while(!node->Nil) { location.Parent=node; if(node->Key<value) {node=node->Right;location.Left=0;} else {found=node;node=node->Left;location.Left=1;} }
    if(found->Nil || *key<found->Key) {
        if(tree->Size==(vector?0x3ffffffffffffffULL:0x555555555555555ULL)) leaf::Throw_Vector_Too_Long_RZ();
        auto* fresh=static_cast<TreeNode*>(game_stl::Game_New(vector?0x40:0x30));
        fresh->Key=*key; fresh->Value[0]=0; if(vector) { fresh->Value[1]=0;fresh->Value[2]=0; }
        fresh->Left=head;fresh->Parent=head;fresh->Right=head;fresh->Color=0;fresh->Nil=0;
        found=static_cast<TreeNode*>(leaf::Insert_Tree_Node_QI(self,&location,fresh));
    }
    return &found->Value;
}
struct DrawPacket { U8 Pad[0x14]; U32 Vertices,Primitives; I32 Format; U32 Stride; U8 Pad24[4]; void* Buffer; void* Indices; };
FIELD(DrawPacket,Vertices,0x14); FIELD(DrawPacket,Primitives,0x18); FIELD(DrawPacket,Format,0x1c); FIELD(DrawPacket,Stride,0x20); FIELD(DrawPacket,Buffer,0x28); FIELD(DrawPacket,Indices,0x30);
struct PingMessage { U8 Pad[0x24]; I32 Player; U32 Average,Other; }; FIELD(PingMessage,Player,0x24); FIELD(PingMessage,Average,0x28); FIELD(PingMessage,Other,0x2c);
struct PlayerName { U8 Pad[0x28]; game_stl::WString Name; }; FIELD(PlayerName,Name,0x28);
struct Ping { U32 Average,Other; }; static_assert(sizeof(Ping)==8); FIELD(Ping,Average,0); FIELD(Ping,Other,4);
struct QueueRecord { U32 Kind; U8 Pad[4]; game_stl::String Name; U64 A,B; }; static_assert(sizeof(QueueRecord)==0x38); FIELD(QueueRecord,Kind,0);FIELD(QueueRecord,Name,8);FIELD(QueueRecord,A,0x28);FIELD(QueueRecord,B,0x30);
struct Deque { U64 Proxy; QueueRecord** Map; U64 MapSize,Offset,Size; }; FIELD(Deque,Map,8);FIELD(Deque,MapSize,0x10);FIELD(Deque,Offset,0x18);FIELD(Deque,Size,0x20);
struct QueueOwner { U8 Pad[0x2e8]; Deque Queue; }; FIELD(QueueOwner,Queue,0x2e8);
struct Scene { void* Vtable; U64 Unknown; void* RefObject; U8 Models[0x20]; }; FIELD(Scene,RefObject,0x10);FIELD(Scene,Models,0x18);
struct EffectOwner { U8 Pad[0x30]; void* Effect; Vector<void*> Passes; }; FIELD(EffectOwner,Effect,0x30);FIELD(EffectOwner,Passes,0x38);
struct Route { U8 Pad[0x30]; void* First; U8 Pad38[8]; void* Second; }; FIELD(Route,First,0x30);FIELD(Route,Second,0x40);
struct RouteOwner { U8 Pad[0x298]; void* Key; U8 Pad2a0[0x18]; void* Objects; }; FIELD(RouteOwner,Key,0x298);FIELD(RouteOwner,Objects,0x2b8);
struct RouteList { U8 Pad[0x178]; Route** Routes; I32 Count; }; FIELD(RouteList,Routes,0x178);FIELD(RouteList,Count,0x180);
struct ObjectList { U8 Pad[8]; void** Objects; I32 Count; }; FIELD(ObjectList,Objects,8);FIELD(ObjectList,Count,0x10);
}

namespace leaf {
void* Insert_Combatant_Vector_TB(void* self,void* position,const void* value) {
    auto* v=static_cast<Vector<void*>*>(self);auto* pos=static_cast<void**>(position);const auto index=pos-v->First;const U64 size=v->size();
    if(size==0x1fffffffffffffffULL) Throw_Container_Length_RX();
    const auto cap=Growth_TB(v->capacity(),size+1,0x1fffffffffffffffULL);auto* data=static_cast<void**>(Allocate_Count_Qwords_IY(self,cap));auto* inserted=data+index;auto* cleanup=inserted+1;
    // Catch funclet 1407e4b50 also clears each released pointer.
    try { *inserted=*static_cast<void* const*>(value);Ref_TB(*inserted);cleanup=inserted;
        auto* first=v->First;auto* last=v->Last;
        if(pos==last) Copy_Refs_TB(first,last,data,true);
        else { Copy_Refs_TB(first,pos,data,true);cleanup=data;Copy_Refs_TB(pos,v->Last,inserted+1,true); }
    } catch(...) {for(auto* p=cleanup;p!=inserted+1;++p) {Release_TB(*p);*p=nullptr;}game_stl::Deallocate_Bytes(data,cap*8);throw;}
    Combatant_Reset_Storage_NF(self,data,size+1,cap);return inserted;
}
REIMPL_REPLACE(0x140607da0,leaf::Insert_Combatant_Vector_TB);
void* Insert_Triple_Vector_TB(void* self,void* position,const void* value) {
    auto* v=static_cast<Vector<Triple>*>(self);auto* pos=static_cast<Triple*>(position);const auto index=pos-v->First;const U64 size=v->size();if(size==0x1555555555555555ULL) Throw_Container_Length_RX();
    const auto cap=Growth_TB(v->capacity(),size+1,0x1555555555555555ULL);auto* data=static_cast<Triple*>(statics::Allocate_Record12_Storage(self,cap));auto* inserted=data+index;*inserted=*static_cast<const Triple*>(value);
    auto* out=data;auto* stop=pos==v->Last?v->Last:pos;for(auto* p=v->First;p!=stop;++p,++out) *out=*p;
    if(pos!=v->Last) for(auto* p=pos,*last=v->Last;p!=last;++p) *++inserted=*p;
    statics::Adopt_Record12_Storage(self,data,size+1,cap);return data+index;
}
REIMPL_REPLACE(0x140152790,leaf::Insert_Triple_Vector_TB);
void* Insert_Quad_Vector_TB(void* self,void* position,const void* value) {
    auto* v=static_cast<Vector<Quad>*>(self);auto* pos=static_cast<Quad*>(position);const auto index=pos-v->First;const U64 size=v->size();if(size==0xfffffffffffffffULL) Throw_Container_Length_RX();
    const auto cap=Growth_TB(v->capacity(),size+1,0xfffffffffffffffULL);auto* data=static_cast<Quad*>(Allocate_Count_Records_16_IY(self,cap));auto* inserted=data+index;*inserted=*static_cast<const Quad*>(value);
    auto* out=data;auto* stop=pos==v->Last?v->Last:pos;for(auto* p=v->First;p!=stop;++p,++out) *out=*p;
    if(pos!=v->Last) {out=inserted+1;for(auto* p=pos,*last=v->Last;p!=last;++p,++out) *out=*p;}
    reimpl::original<void(*)(void*,void*,U64,U64)>(0x14013cd80)(self,data,size+1,cap);return inserted;
}
REIMPL_REPLACE(0x140231760,leaf::Insert_Quad_Vector_TB);


void* Grow_Zero_Dword_Vector_TB(void* self,U64 requested) { const I32 zero=0; return Grow_Dword_Vector_TB(self,requested,&zero); }
REIMPL_REPLACE(0x140147c20,leaf::Grow_Zero_Dword_Vector_TB);
void* Construct_Filled_Dword_Vector_TB(void* self,U64 count,const I32* value) {
    auto* v=static_cast<Vector<I32>*>(self);v->First=nullptr;v->Last=nullptr;v->End=nullptr;
    if(count) {if(count>0x3fffffffffffffffULL) Throw_Container_Length_RX();auto* data=static_cast<I32*>(Allocate_Count_Dwords_IY(self,count));v->First=data;v->Last=data;v->End=data+count;
        if(*value==0) std::memset(data,0,static_cast<std::size_t>(count)*4);else for(U64 i=0;i<count;++i) data[i]=*value;v->Last=data+count;}
    return self;
}
REIMPL_REPLACE(0x140653010,leaf::Construct_Filled_Dword_Vector_TB);
void* Tree_Qword_Value_TB(void* self,const U32* key) {return Tree_Value_TB(self,key,false);}
REIMPL_REPLACE(0x1402dc560,leaf::Tree_Qword_Value_TB);
void* Tree_Vector_Value_TB(void* self,const U32* key) {return Tree_Value_TB(self,key,true);}
REIMPL_REPLACE(0x140476d10,leaf::Tree_Vector_Value_TB);
void Resize_Named_References_TB(void* self,U64 requested) {
    foundation::Resize_Name_Reference_Records(self,requested,true);
}
REIMPL_REPLACE(0x14051fc60,leaf::Resize_Named_References_TB);


I32 Draw_Indexed_Packet_TB(void* self) {return engine::graphics::Draw_Terrain_Water_Pass(self);}
void Update_Player_Ping_TB(void* self) {
 engine::simulation::Apply_Performance_Metrics(self);
}
REIMPL_REPLACE(0x14027d0e0,leaf::Update_Player_Ping_TB);


void* Destroy_Scene_TB(void* self) {
    return engine::graphics::Destroy_Game_Scene(self);
}
REIMPL_REPLACE(0x140266a90,leaf::Destroy_Scene_TB);
void Create_Adjacent_Route_Links_TB(void* self,void* owner,void* routes) {
    auto* o=static_cast<RouteOwner*>(owner);auto* r=static_cast<RouteList*>(routes);const auto count=r->Count;auto* key=o->Key;
    for(I32 i=0;i<count;++i) {auto* route=r->Routes[i];void* other=route->Second;if(route->First!=key) {if(other!=key) continue;other=route->First;}
        auto* objects=static_cast<ObjectList*>(Collect_Objects_Of_Type_BQ(o->Objects,other,nullptr));if(objects->Count>0 && objects->Objects[0]) Create_Trade_Route_Link_SR(self,owner,objects->Objects[0],route,0);}
}
REIMPL_REPLACE(0x1403f7490,leaf::Create_Adjacent_Route_Links_TB);
}

namespace {
// LandModeClass, RTTI 1408673a0. The constructor initializes two hash tables.
struct HashBlock { Vector<void*> Items; U8 Flag; U8 Pad[3]; float Load; game_stl::List Nodes; Vector<void*> Buckets; U64 Mask,Maximum; };
static_assert(sizeof(HashBlock)==0x58);FIELD(HashBlock,Items,0);FIELD(HashBlock,Flag,0x18);FIELD(HashBlock,Load,0x1c);FIELD(HashBlock,Nodes,0x20);FIELD(HashBlock,Buckets,0x30);FIELD(HashBlock,Mask,0x48);FIELD(HashBlock,Maximum,0x50);
struct LandMode { U8 Base[0x328]; Vector<void*> Objects; U32 Count; U8 Pad344[4]; U8 Flag;U8 Pad349[3];float Load;game_stl::List Nodes;Vector<void*> Buckets;U64 Mask,Maximum;U64 A,B;U8 Pad398[8];HashBlock Second;U8 HeroClash[0x18];U64 Tail; };
FIELD(LandMode,Objects,0x328);FIELD(LandMode,Count,0x340);FIELD(LandMode,Flag,0x348);FIELD(LandMode,Load,0x34c);FIELD(LandMode,Nodes,0x350);FIELD(LandMode,Buckets,0x360);FIELD(LandMode,Mask,0x378);FIELD(LandMode,Maximum,0x380);FIELD(LandMode,A,0x388);FIELD(LandMode,B,0x390);FIELD(LandMode,Second,0x3a0);FIELD(LandMode,HeroClash,0x3f8);FIELD(LandMode,Tail,0x410);
struct Event { U8 Pad[0x38]; I32 Kind; };FIELD(Event,Kind,0x38);
struct EventNode { EventNode* Next;U8 Pad[0x10];Event* Value; };FIELD(EventNode,Next,0);FIELD(EventNode,Value,0x18);
struct EventBucket { U8 Base[8];Event** Data;I32 Count;U32 Capacity; };static_assert(sizeof(EventBucket)==0x18);FIELD(EventBucket,Data,8);FIELD(EventBucket,Count,0x10);FIELD(EventBucket,Capacity,0x14);
struct EventOwner { U8 Pad[0x20];EventNode* Head;U8 Pad28[0x30];EventBucket Buckets[61]; };FIELD(EventOwner,Head,0x20);FIELD(EventOwner,Buckets,0x58);
struct FrameInfo { U32 Frame,Checksum,Commands; };static_assert(sizeof(FrameInfo)==12);FIELD(FrameInfo,Frame,0);FIELD(FrameInfo,Checksum,4);FIELD(FrameInfo,Commands,8);
struct FrameHistory { FrameInfo Frames[256];U32 Latest,Estimated; };FIELD(FrameHistory,Frames,0);FIELD(FrameHistory,Latest,0xc00);FIELD(FrameHistory,Estimated,0xc04);
struct FrameSync { U32 Frame;U8 Pad4[0x18];I32 Rate;U8 Pad20[8];U32 MismatchFrame;U8 Pad2c[9];U8 Mismatch;U8 Pad36[0x1e];FrameInfo Frames[256];U8 Padc54[0x14];FrameHistory** Players; };FIELD(FrameSync,Frame,0);FIELD(FrameSync,Rate,0x1c);FIELD(FrameSync,MismatchFrame,0x28);FIELD(FrameSync,Mismatch,0x35);FIELD(FrameSync,Frames,0x54);FIELD(FrameSync,Players,0xc68);
struct Widget { void* Vtable;U8 Pad[0x80];void* Model;U8 Pad90[0x10];I32 Index; };FIELD(Widget,Vtable,0);FIELD(Widget,Model,0x88);FIELD(Widget,Index,0xa0);
struct Panel { U8 Pad[0x2041];U8 Extra; };FIELD(Panel,Extra,0x2041);
void* Widget_At_TB(I32 index) { return reinterpret_cast<void*>(leaf_c::Global_Table72_Value(index)); }
// Signature from call sites 1402e7829/7841/785a/7894/78e7/7934: RCX, DL=1;
// R8 is vtable scratch, ignored result. Slot 15.
void Hide_Widget_TB(void* widget) {using Fn=void(*)(void*,U8);(*reinterpret_cast<Fn**>(widget))[15](widget,1);}
// Signature from call sites 1402e781a/7885: RCX, EDX=0, R8D=0; R9 is vtable scratch. Slot 20.
void Clear_Widget_TB(void* widget) {using Fn=void(*)(void*,U32,U32);(*reinterpret_cast<Fn**>(widget))[20](widget,0,0);}
struct TimedRecord { U8 Data[0x20]; };static_assert(sizeof(TimedRecord)==0x20);
struct TimedNode {TimedNode* Next;TimedNode* Prev;U32 Key;U32 Expiry;U32 Tag;U8 Pad[4];TimedRecord Value;};static_assert(sizeof(TimedNode)==0x40);FIELD(TimedNode,Next,0);FIELD(TimedNode,Prev,8);FIELD(TimedNode,Key,0x10);FIELD(TimedNode,Expiry,0x14);FIELD(TimedNode,Tag,0x18);FIELD(TimedNode,Value,0x20);
struct TimedList {TimedNode* Head;U64 Size;};FIELD(TimedList,Head,0);FIELD(TimedList,Size,8);
}
namespace leaf {
void* Insert_String_Vector_Record_TB(void* self,void* position,const void* value) {
    auto* v=static_cast<Vector<Record48>*>(self);auto* pos=static_cast<Record48*>(position);const auto index=pos-v->First;const U64 size=v->size(),maximum=0x555555555555555ULL;
    if(size==maximum) Throw_Container_Length_RX();const auto oldcap=v->capacity();if(oldcap>maximum-(oldcap>>1)) Throw_Bad_Array_New_Length_Entry();const auto cap=Growth_TB(oldcap,size+1,maximum);if(cap>maximum) Throw_Bad_Array_New_Length_Entry();
    auto* data=static_cast<Record48*>(game_stl::Allocate_Bytes(cap*0x30));auto* inserted=data+index;auto* cleanup=inserted+1;
    // Funclet 1407e3c20 destroys [cleanup,inserted+1), then deallocates the block.
    try {Copy_String_Vector_Record_JZ(self,inserted,value);cleanup=inserted;
        if(pos==v->Last) Move_Vector_Records48_KK(v->First,v->Last,data);
        else {Move_Vector_Records48_KK(v->First,pos,data);cleanup=data;Move_Vector_Records48_KK(pos,v->Last,inserted+1);}
    } catch(...) {for(auto* p=cleanup;p!=inserted+1;++p) Tidy_Vector_Of_Strings_IY(&p->Names);game_stl::Deallocate_Bytes(data,cap*0x30);throw;}
    if(v->First) {auto* last=v->Last;for(auto* p=v->First;p!=last;++p) Tidy_Vector_Of_Strings_IY(&p->Names);game_stl::Deallocate_Bytes(v->First,v->capacity()*0x30);}
    v->First=data;v->Last=data+size+1;v->End=data+cap;return inserted;
}
REIMPL_REPLACE(0x140340f30,leaf::Insert_String_Vector_Record_TB);
void Grow_Record104_Vector_TB(void* self,U64 requested,const U8* value) {
    auto* v=static_cast<Vector<Record104>*>(self);if(requested>0x276276276276276ULL) Throw_Container_Length_RX();const auto size=v->size(),cap=Growth_TB(v->capacity(),requested,0x276276276276276ULL);
    auto* data=static_cast<Record104*>(statics::Allocate_Record104_Storage(self,cap));
    // 1407e4050: the record is trivially destructible; cleanup only frees capacity.
    try { const auto unused=*value;(void)unused;Init_Record68_Array(self,data+size,requested-size);auto* last=v->Last;auto* out=data;for(auto* p=v->First;p!=last;++p,++out) Copy_Record_64_JR(out,p); }
    catch(...) {game_stl::Deallocate_Bytes(data,cap*0x68);throw;}
    statics::Adopt_Record104_Storage(self,data,requested,cap);
}
REIMPL_REPLACE(0x14040bbe0,leaf::Grow_Record104_Vector_TB);
void* Grow_String_One_Character_TB(void* self,U64 added,std::uintptr_t,U8 character) {
    auto* s=static_cast<game_stl::String*>(self);const auto oldsize=s->Size,oldcap=s->Capacity;constexpr U64 maximum=0x7fffffffffffffffULL;
    if(added>maximum-oldsize) Throw_Vector_Too_Long_RW();const auto size=oldsize+added,rounded=size|15;U64 capacity=maximum;
    if(rounded<=maximum && oldcap<=maximum-(oldcap>>1)) {capacity=oldcap+(oldcap>>1);if(capacity<rounded) capacity=rounded;}
    auto* data=static_cast<char*>(game_stl::Allocate_Bytes(capacity+1));s->Size=size;s->Capacity=capacity;
    if(oldcap>=16) {auto* old=s->Pointer;std::memmove(data,old,static_cast<std::size_t>(oldsize));data[oldsize]=static_cast<char>(character);data[oldsize+1]=0;game_stl::Deallocate_Bytes(old,oldcap+1);}
    else {std::memmove(data,s,static_cast<std::size_t>(oldsize));data[oldsize]=static_cast<char>(character);data[oldsize+1]=0;}
    s->Pointer=data;return self;
}
REIMPL_REPLACE(0x14004f6f0,leaf::Grow_String_One_Character_TB);

void Rebuild_Event_Buckets_TB(void* self) {
    auto* p=static_cast<EventOwner*>(self);for(auto& bucket:p->Buckets) bucket.Count=0;
    for(auto* node=p->Head->Next;node!=p->Head;node=node->Next) {auto* event=node->Value;if(!event) continue;auto& bucket=p->Buckets[event->Kind];auto count=bucket.Count;const auto capacity=static_cast<I32>(bucket.Capacity<<1)>>1;
        if(count>=capacity) {const auto increment=capacity/10;Resize_Pointer_Vector_BV(&bucket,static_cast<U32>(capacity+(increment<10?10:increment)),0,1);count=bucket.Count;}
        bucket.Data[count]=event;++bucket.Count;Compute_Event_Dependencies_SM(event);}
}
REIMPL_REPLACE(0x140530180,leaf::Rebuild_Event_Buckets_TB);
void Register_Frame_Information_TB(void* self,I32 player,U32 frame,U32 commands,U32 checksum) {
    engine::simulation::Register_Frame_Information(self,player,frame,commands,checksum);
}
REIMPL_REPLACE(0x14027d400,leaf::Register_Frame_Information_TB);
void Hide_Panel_Widgets_TB(void* self) {
    const auto count=Owned_Named_Category_Count(0x109);
    if(count>=0) for(I32 i=0;i<=count;++i) {auto* g=Widget_At_TB(0x109+i);if(g) {Set_Pointer_Slot_RX(g,nullptr,0);Clear_Widget_TB(g);Hide_Widget_TB(g);}g=Widget_At_TB(0x139+i);if(g) Hide_Widget_TB(g);g=Widget_At_TB(0x169+i);if(g) Hide_Widget_TB(g);}
    // EaW has special_border_00 through _10. FoC adds _11.
    for(I32 i=0x199;i<=0x1a4;++i) if(auto* g=Widget_At_TB(i)){
        Clear_Widget_TB(g);Hide_Widget_TB(g);
    }
    for(I32 i=0x1a5+(static_cast<Panel*>(self)->Extra!=0);i<=*engine::config::Game_Constants_Field<I32,0x121f0>()+0x1a4;++i) {auto* g=static_cast<Widget*>(Widget_At_TB(i));if(g) {Hide_Widget_TB(g);const auto index=g->Index;if(index>=0) leaf::Forward_Index_Flag_To_Sub_C8_Entry(g->Model,index,0);}}
    for(I32 i=0x1d5;i<=0x1de;++i) if(auto* g=Widget_At_TB(i)) Hide_Widget_TB(g);
}
REIMPL_REPLACE(0x1402e77c0,leaf::Hide_Panel_Widgets_TB);
bool Append_Timed_Record_TB(void* self,const U32* key,const void* value,const char* tag,float seconds) {
    auto* list=static_cast<TimedList*>(self);U32 expiry=0;
    if(seconds>0) {const auto tick=static_cast<U32>(Get_Registry_Value10());const float time=Get_Global_Count_As_Float_RV()*seconds+0.5f;expiry=static_cast<U32>(_mm_cvttss_si64(_mm_set_ss(time)))+tick;}else if(seconds==-1.0f) expiry=0xffffffffU;
    const auto keyValue=*key;TimedRecord copy;Copy_Object_Key_Record_Entry(&copy,value);U32 hash=0;
    if(tag) hash=crc32_bytes_Entry(tag,static_cast<U32>(std::strlen(tag)),0);
    auto* head=list->Head;if(list->Size==0x3ffffffffffffffULL) {reimpl::original<void(*)(const char*)>(0x1407408dc)(reimpl::at<const char>(0x1408182b0));__assume(0);}
    auto* node=static_cast<TimedNode*>(game_stl::Game_New(0x40));node->Key=keyValue;node->Expiry=expiry;node->Tag=hash;Copy_Object_Key_Record_Entry(&node->Value,&copy);++list->Size;auto* prev=head->Prev;node->Prev=prev;node->Next=head;head->Prev=node;prev->Next=node;Clear_Object_Key_Record(&copy);return true;
}
REIMPL_REPLACE(0x1404b4310,leaf::Append_Timed_Record_TB);
}
namespace {
struct Vec3 {float X,Y,Z;};static_assert(sizeof(Vec3)==12);FIELD(Vec3,X,0);FIELD(Vec3,Y,4);FIELD(Vec3,Z,8);
struct CameraMode {void* Vtable;U8 Pad8[0x88];void* Camera;};FIELD(CameraMode,Vtable,0);FIELD(CameraMode,Camera,0x90);
struct CameraGlobal {U8 Pad[0x18];void* Camera;};FIELD(CameraGlobal,Camera,0x18);
struct Viewport {U8 Pad[0x18];float Width,Height;};FIELD(Viewport,Width,0x18);FIELD(Viewport,Height,0x1c);
struct RayOwner {U8 Pad[0x44];Vec3 Target,Origin,Direction;float Distance,Length;U8 Valid;U8 Pad71[0x173];float Limit;U32 Time;U8 Flag;};FIELD(RayOwner,Target,0x44);FIELD(RayOwner,Origin,0x50);FIELD(RayOwner,Direction,0x5c);FIELD(RayOwner,Distance,0x68);FIELD(RayOwner,Length,0x6c);FIELD(RayOwner,Valid,0x70);FIELD(RayOwner,Limit,0x1e4);FIELD(RayOwner,Time,0x1e8);FIELD(RayOwner,Flag,0x1ec);
// Command_TB-bar field evidence: 140312570. Original class name unknown.
struct CommandState {U8 Pad[0x20];U8 Locked;};FIELD(CommandState,Locked,0x20);
struct CommandMode {U8 Pad[0x18];void* Objects;U8 Pad20[8];CommandState* State;void* Action;void* Progress_TB;U8 Pad40[0x128];I32 Count;U8 Pad16c[0x1cc];void* References;};FIELD(CommandMode,Objects,0x18);FIELD(CommandMode,State,0x28);FIELD(CommandMode,Action,0x30);FIELD(CommandMode,Progress_TB,0x38);FIELD(CommandMode,Count,0x168);FIELD(CommandMode,References,0x338);
struct CommandPlayer {U8 Pad[0x68];void* Type;U8 Pad70[0x260];I32 Active;U8 Pad2d4[0xc8];U8 CanAct;U8 Pad39d[0x23];U8 Suppress;};FIELD(CommandPlayer,Type,0x68);FIELD(CommandPlayer,Active,0x2d0);FIELD(CommandPlayer,CanAct,0x39c);FIELD(CommandPlayer,Suppress,0x3c0);
struct CommandBar {U8 Pad[0x2060];U8 Selection[4];U8 Pad2064;U8 Pending;U8 Pad2066[2];I32 Count;U8 Pad206c[0x44];U8 Allowed;U8 Pad20b1;U8 HasReference;U8 Pad20b3[0xd];void* Reference;};FIELD(CommandBar,Selection,0x2060);FIELD(CommandBar,Pending,0x2065);FIELD(CommandBar,Count,0x2068);FIELD(CommandBar,Allowed,0x20b0);FIELD(CommandBar,HasReference,0x20b2);FIELD(CommandBar,Reference,0x20c0);
struct CommandWidget {void* Vtable;U8 Pad8[0xa4];U32 StateA;U8 Padb0[4];U32 StateB;U8 Padb8[8];U8 Flags;};FIELD(CommandWidget,Vtable,0);FIELD(CommandWidget,StateA,0xac);FIELD(CommandWidget,StateB,0xb4);FIELD(CommandWidget,Flags,0xc0);
struct CommandObject {U8 Pad[0x333];std::int8_t Secondary;U8 Pad334[7];std::int8_t Primary;};FIELD(CommandObject,Secondary,0x333);FIELD(CommandObject,Primary,0x33b);
struct Membership {U8 Pad[8];Membership* Next;U8 Pad10[8];void* Object;};FIELD(Membership,Next,8);FIELD(Membership,Object,0x18);
struct MembershipList {U8 Pad[8];Membership Sentinel;};FIELD(MembershipList,Sentinel,8);
CommandMode* Mode_TB() {return *engine::modes::Manager_Field<CommandMode*,0x38>();}
CommandWidget* Command_TB(I32 id) {return reinterpret_cast<CommandWidget*>(leaf_c::Global_Table72_Value(id));}
// Signature from call sites 1403125f7/2741/2751/2769/2809/2934/2a07/2a2e/
// 2a48/2a63/2a7e/2aab/2ab8/2b18/2b47/2b65: slot 16; RCX and DL/EDX,
// with vtable/target scratch excluded by rule 6. The result is ignored.
void Disable_TB(CommandWidget* p,U8 disabled) {using Fn=void(*)(void*,U8);(*reinterpret_cast<Fn**>(p))[16](p,disabled);}
// Signature from call sites 1403126c7 and 140312954: slot 30, RCX, XMM1,
// R8D=0. RDX at 140312948 is solely the vtable addressing scratch.
void Progress_TB(CommandWidget* p,float value) {using Fn=void(*)(void*,float,U32);(*reinterpret_cast<Fn**>(p))[30](p,value,0);}
void Reset_Command_TB(CommandWidget* p) {p->Flags&=0xef;p->StateB=0;p->StateA=0;}
// Signature from call sites 140312617/2721/2784: slot 20, RCX, RDX texture,
// R8D=0; table is captured before the texture getter call.
void Texture_TB(CommandWidget* p,const void* table,const char* value) {using Fn=void(*)(void*,const char*,U32);static_cast<const Fn*>(table)[20](p,value,0);}
}
namespace leaf {
void Set_Camera_Ray_Target_TB(void* self,const float* target) {
    auto* p=static_cast<RayOwner*>(self);auto* mode=*engine::modes::Manager_Field<CameraMode*,0x38>();Vec3 origin,direction;
    // Signature from call site 14044a1c5: slot 28, RCX global mode,
    // incoming RDX target untouched; EAX is tested as the mode kind.
    using Kind=I32(*)(void*,const float*);if((*reinterpret_cast<Kind**>(mode))[28](mode,target)==0) {
        float matrix[12];reimpl::original<void(*)(void*,void*)>(0x1402619f0)((engine::graphics::Galactic_Camera<CameraGlobal>())->Camera,matrix);
        origin={matrix[3],matrix[7],matrix[11]};direction={-matrix[2],-matrix[6],-matrix[10]}; // sign-bit XOR at 140800860
    } else {
        mode=*engine::modes::Manager_Field<CameraMode*,0x38>();
        // Signature from call site 14044a249: slot 61, only RCX defined; RAX viewport.
        using Get=Viewport*(*)(void*);auto* viewport=(*reinterpret_cast<Get**>(mode))[61](mode);
        mode=*engine::modes::Manager_Field<CameraMode*,0x38>();const auto height=_mm_cvttss_si32(_mm_set_ss(viewport->Height));const auto width=_mm_cvttss_si32(_mm_set_ss(viewport->Width));Camera_Pixel_Ray_RY(mode->Camera,width,height,&origin.X,&direction.X);
    }
    using Clock=U32(*)();const auto time=engine::timing::Clock_Ticks()-engine::timing::Clock_Origin();
    float z=direction.Z+origin.Z;float x=direction.X+origin.X;float y=direction.Y+origin.Y;p->Time=time;
    float delta=target[2]-origin.Z;float denominator=z-origin.Z;y=y-origin.Y;x=x-origin.X;z=z-origin.Z;x=x/denominator;y=y/z;x=x*delta;x=x+origin.X;p->Origin.X=x;
    delta=target[2]-origin.Z;y=y*delta;y=y+origin.Y;p->Origin.Y=y;p->Origin.Z=target[2];p->Target={target[0],target[1],target[2]};
    p->Direction.Y=p->Target.Y-y;p->Direction.X=p->Target.X-x;p->Direction.Z=p->Target.Z-p->Origin.Z;
    const float xx=p->Direction.X*p->Direction.X,yy=p->Direction.Y*p->Direction.Y,zz=p->Direction.Z*p->Direction.Z;const float length=foundation::Square_Root((xx+yy)+zz);p->Length=length;
    const float inverse=1.0f/length;p->Flag=0;p->Direction.X=inverse*p->Direction.X;p->Direction.Y=inverse*p->Direction.Y;p->Direction.Z=inverse*p->Direction.Z;p->Limit=p->Length;p->Distance=170.0f;p->Valid=1;if(p->Length>0.0f) p->Distance=p->Length*0.8f; // 14080090c
}
REIMPL_REPLACE(0x14044a1a0,leaf::Set_Camera_Ray_Target_TB);
void Update_Tactical_Command_Bar_TB(void* self) {
    auto* s=static_cast<CommandBar*>(self);auto* manager=engine::modes::Manager_Field<void,0x0>();auto* table=::players::Primary_Field<void>();
    const auto disabled=static_cast<U8>(Byte_30_Of_Ptr_1F0_Or_Zero(Mode_TB()));auto* g=Command_TB(0xe5);U8 active=0;
    if(!disabled && Mode_TB()->Progress_TB) {const auto id=Current_Pointer_Field_4C(table);active=Entry_Slot_Active_Entry(Mode_TB()->Progress_TB,id);}
    Disable_TB(g,active^1);auto* vtable=g->Vtable;auto* text=statics::String_Element_Or_Null<0x90>(reinterpret_cast<const std::uint8_t*>(g), 3);Texture_TB(g,vtable,text);
    float progress=1.0f;
    if(!active) {if(s->HasReference) {if(s->Reference) {auto* mode=Mode_TB();if(mode && mode->References) Remove_Reference_NT(mode->References,s->Reference);if(s->Reference) {Release_TB(s->Reference);s->Reference=nullptr;}}s->HasReference=0;}
        const auto id=Current_Pointer_Field_4C(table);progress=Child_Progress_RP(Mode_TB()->Progress_TB,id);if(progress==0.0f) progress=1.0f;}
    Progress_TB(g,progress);
    auto* mode=Mode_TB();auto* owner=static_cast<CommandPlayer*>(Current_Pointer(table));
    if(Is_Unblocked_Tactical_Owner_NA(manager)) {g=Command_TB(0xe6);Set_Pointer_Slot_RX(g,nullptr,0);vtable=g->Vtable;text=::statics::String_Field_Or_Null<0x70>(reinterpret_cast<const std::uint8_t*>(g));Texture_TB(g,vtable,text);Disable_TB(g,s->Count>0 && !s->Pending);}
    else {g=Command_TB(0xe6);Disable_TB(g,1);vtable=g->Vtable;text=::statics::String_Field_Or_Null<0x70>(reinterpret_cast<const std::uint8_t*>(g));Texture_TB(g,vtable,text);Set_Pointer_Slot_RX(g,nullptr,0);}
    bool canAct=Is_Unblocked_Tactical_Owner_NA(manager) && owner->Active!=0;if(!canAct) canAct=Has_Persistent_Entry_RJ(self,owner,mode);
    g=Command_TB(0xe7);auto* now=Mode_TB();Disable_TB(g,!((!now || !now->State || !now->State->Locked) && owner->CanAct && canAct));Set_Pointer_Slot_RX(g,nullptr,0);
    auto* extra=Command_TB(0x218);if((extra && !leaf_c::Has_Flag2_In_Chain(reinterpret_cast<leaf_c::FlagNode*>(extra))) || (g->Flags&4)) Reset_Command_TB(g);
    U8 allowed=leaf::Pointer_List_Does_Not_Contain_W(engine::tutorial::Field<void>(0x0),owner->Type);if(Is_Unblocked_Tactical_Owner_NA(manager)) allowed=0;
    now=Mode_TB();progress=1.0f;
    if(now->State && leaf::Counts_Clear_And_Flag20_Set_R(now->State)) {allowed=0;Reset_Command_TB(g);}
    else {bool reset=!allowed;if(allowed) {void* action=now->Action;if(action) {const auto id=Current_Pointer_Field_4C(table);
        // Signature from call site 1403128c1: slot 9, RCX action, EDX id;
        // R8 vtable is scratch. EAX compared to 2.
        using Query=I32(*)(void*,I32);if((*reinterpret_cast<Query**>(action))[9](action,id)==2) {allowed=0;progress=1.0f-leaf::Scaled_Count_Ratio_BA(action);}
        if(!::collision::Session_Has_Owner(action)) Reset_Command_TB(g);if(!allowed) reset=true;}}
        if(reset) Reset_Command_TB(g);}
    s->Allowed=allowed;g=Command_TB(0xe8);Disable_TB(g,allowed==0);Set_Pointer_Slot_RX(g,nullptr,0);Progress_TB(g,progress);
    auto id=Current_Pointer_Field_4C(table);auto* list=reinterpret_cast<MembershipList*>(leaf_c::Entry72_At(static_cast<leaf_c::Entry72Owner*>(Mode_TB()->Objects),id));auto* node=list->Sentinel.Next;bool primary=true,secondary=true;
    if(!disabled) while(node!=&list->Sentinel && (primary || secondary)) {auto* object=node->Object?reinterpret_cast<CommandObject*>(static_cast<U8*>(node->Object)-0x18):nullptr;
        if(object) {id=Current_Pointer_Field_4C(table);if(Relate_Flag_Owner_Pair_Entry(object,static_cast<U32>(id),0)) {if(object->Primary!=-1) primary=false;if(object->Secondary!=-1) secondary=false;}}node=node->Next;}
    Disable_TB(Command_TB(0xeb),primary);Disable_TB(Command_TB(0xec),primary || secondary);Disable_TB(Command_TB(0xed),secondary);Disable_TB(Command_TB(0xee),secondary);Disable_TB(Command_TB(0xef),secondary);
    g=Command_TB(0xf0);if(!primary && !secondary) Disable_TB(g,0);else {Disable_TB(g,1);if(primary) {s->Selection[0]=0;s->Selection[1]=0;s->Selection[3]=0;}if(secondary) {s->Selection[2]=0;s->Selection[3]=0;s->Selection[0]=0;}}
    g=Command_TB(0xe9);if(g) Disable_TB(g,Mode_TB()->Count==0);owner=static_cast<CommandPlayer*>(Current_Pointer(table));if(owner->Suppress) {g=Command_TB(0x26d);if(g) Disable_TB(g,1);g=Command_TB(0x26c);if(g) Disable_TB(g,1);}
}
REIMPL_REPLACE(0x140312570,leaf::Update_Tactical_Command_Bar_TB);
}
