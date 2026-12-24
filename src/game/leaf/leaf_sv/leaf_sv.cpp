#include "game/statics/allocation.hpp"
#include "game/ability/ability_runtime.hpp"
#include "game/lua/cleanup.hpp"
#include "game/ui/component_texture.hpp"
#include "game/render/ref_count.hpp"
#include "game/leaf/leaf_dx/leaf_api_dx.hpp"
#include <stdexcept>
#include <utility>
#include "game/render/atlas_index.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/string_container_cleanup.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "game/foundation/string_case.hpp"
#include "game/render/shader_quality.hpp"
#include "game/render/stream_drawing.hpp"
#include "game/render/render_features.hpp"
#include "game/render/primitive_effects.hpp"
#include "game/render/postprocess_resources.hpp"
#include "game/render/primitive_topology.hpp"
#include "game/render/primitive_buffers.hpp"
#include "game/gui/texture_configuration.hpp"
#include "game/gui/component_registry.hpp"
#include "game/net/primary_network.hpp"
#include "game/net/packet_sender.hpp"
#include "game/net/packet_pool.hpp"
#include "leaf_api_sv.hpp"
#include "core/hook.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/core/debug.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_jk/leaf_api_jk.hpp"
#include "game/leaf/leaf_iq/leaf_api_iq.hpp"
#include "game/leaf/leaf_kt/leaf_api_kt.hpp"
#include "game/leaf/leaf_lb/leaf_api_lb.hpp"
#include "game/leaf/leaf_mt/leaf_api_mt.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include "game/leaf/leaf_so/leaf_api_so.hpp"
#include "game/leaf/leaf_sm/leaf_api_sm.hpp"
#include "game/leaf/leaf_sh/leaf_api_sh.hpp"
#include "game/leaf/leaf_nt/leaf_api_nt.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/leaf/leaf_p/leaf_api_p.hpp"
#include "game/leaf/leaf_sn/leaf_api_sn.hpp"
#include "game/leaf/leaf_ok/leaf_api_ok.hpp"
#include "game/leaf/leaf_qo/leaf_api_qo.hpp"
#include "game/leaf/leaf_cn/leaf_api_cn.hpp"
#include "game/leaf/leaf_kh/leaf_api_kh.hpp"
#include "game/leaf/leaf_ky/leaf_api_ky.hpp"
#include "game/leaf/leaf_oq/leaf_api_oq.hpp"
#include "game/leaf/leaf_ss/leaf_api_ss.hpp"
#include "game/leaf/leaf_ms/leaf_api_ms.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_ly/leaf_api_ly.hpp"
#include "game/leaf/leaf_mf/leaf_api_mf.hpp"
#include "game/leaf/leaf_se/leaf_api_se.hpp"
#include "game/leaf/leaf_pu/leaf_api_pu.hpp"
#include "game/leaf/leaf_f/leaf_f.hpp"
#include "game/leaf/leaf_oc/leaf_api_oc.hpp"
#include "game/leaf/leaf_cx/leaf_api_cx.hpp"
#include <windows.h>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <cwchar>

namespace {
using U64=std::uint64_t;
using Triple=game_stl::Vector<void*>;
struct Pair { std::uint32_t First,Second; };
struct NamedValue { std::uint32_t Value; std::uint32_t Padding; game_stl::String Name; };
struct TripleFloat {float X,Y,Z;};
struct RefMember {std::uint8_t Pad[0x40]; void** Vtable;};
struct RefPair {void* Key;RefMember* Object;};
static_assert(sizeof(Pair)==8);
static_assert(sizeof(NamedValue)==0x28 && offsetof(NamedValue,Name)==8 && offsetof(NamedValue,Value)==0);
static_assert(sizeof(TripleFloat)==12);
static_assert(sizeof(RefPair)==16 && offsetof(RefPair,Object)==8 && offsetof(RefMember,Vtable)==0x40);
U64 Growth(U64 capacity,U64 count,U64 limit) {if(capacity>limit-(capacity>>1))return limit;const U64 grown=capacity+(capacity>>1);return grown<count?count:grown;}
[[noreturn]] void Vector_Too_Long() {leaf::Throw_Container_Length_RX();__assume(0);}
[[noreturn]] void Bad_Length() {leaf::Throw_Bad_Array_New_Length_Entry();__assume(0);}
// Intrusive reference calls, signature from call sites 0x140045750/0x1400457e5:
// only RCX is defined; no result is consumed (slots 0 and 1).
void Retain(void* p) {if(p)(*static_cast<void(***)(void*)>(p))[0](p);}
void Release(void* p) {if(p)(*static_cast<void(***)(void*)>(p))[1](p);}
void Copy_Refs(void** first,void** last,void** output) {
    void** cursor=output;
    try {for(;first!=last;++first,++cursor){*cursor=*first;Retain(*cursor);}}
    catch(...) {for(auto** p=output;p!=cursor;++p)Release(*p);throw;}
}
// Tree layouts evidenced by the three insertion bodies: node header +0..0x19,
// key +0x20, mapped value +0x28. Original template names unknown.
template<class Key,class Value> struct Node {Node* Left;Node* Parent;Node* Right;std::uint8_t Color,Nil;std::uint8_t Pad[6];Key KeyValue;Value Mapped;};
using Node32=Node<std::int32_t,void*>;
using NodeU32=Node<std::uint32_t,void*>;
using Node64=Node<U64,Pair>;
static_assert(sizeof(Node32)==0x30 && sizeof(Node64)==0x30);
static_assert(offsetof(Node32,Left)==0 && offsetof(Node32,Parent)==8 && offsetof(Node32,Right)==16 && offsetof(Node32,Color)==24 && offsetof(Node32,Nil)==25 && offsetof(Node32,KeyValue)==32 && offsetof(Node32,Mapped)==40);
struct Value16 {U64 First,Second;};
using Node64Pair=Node<U64,Value16>;
static_assert(sizeof(Node64Pair)==0x38 && offsetof(Node64Pair,Mapped)==0x28 && offsetof(Node64Pair,KeyValue)==0x20);
template<class N> struct Tree {N* Head;U64 Size;};
struct TreeLocation {void* Parent;std::uint32_t Left;std::uint32_t Pad;};
static_assert(sizeof(TreeLocation)==16 && offsetof(TreeLocation,Left)==8);
template<class N,class K> N* Find_Insert(Tree<N>* tree,const K* key,U64 limit) {
    auto* head=tree->Head;auto* cursor=head->Parent;auto* candidate=head;TreeLocation location{cursor,0,0};
    while(!cursor->Nil){location.Parent=cursor;if(*key<=cursor->KeyValue){candidate=cursor;location.Left=1;cursor=cursor->Left;}else{location.Left=0;cursor=cursor->Right;}}
    if(candidate->Nil || *key<candidate->KeyValue){
        if(tree->Size==limit)leaf::Throw_Vector_Too_Long_RZ();
        auto* node=static_cast<N*>(game_stl::Game_New(sizeof(N)));node->KeyValue=*key;node->Mapped={};node->Left=head;node->Parent=head;node->Right=head;node->Color=0;node->Nil=0;
        candidate=static_cast<N*>(leaf::Insert_Tree_Node_QI(tree,&location,node));
    }return candidate;
}
struct XmlCursor {std::uint8_t Pad0[0x10];game_stl::String Filename;std::uint8_t Pad30[8];char* Current;char* End;std::uint32_t Line,Column;};
static_assert(offsetof(XmlCursor,Filename)==0x10 && offsetof(XmlCursor,Current)==0x38 && offsetof(XmlCursor,End)==0x40 && offsetof(XmlCursor,Line)==0x48 && offsetof(XmlCursor,Column)==0x4c);
struct Ability {std::uint8_t Pad0[0x18];game_stl::String Name;std::uint8_t Pad38[4];std::uint32_t Style;std::uint8_t Flag40,Flag41;std::uint8_t Pad42[0x136];union{float Minimum;std::int32_t Change;};float Maximum,Duration;};
static_assert(offsetof(Ability,Name)==0x18 && offsetof(Ability,Style)==0x3c && offsetof(Ability,Flag41)==0x41 && offsetof(Ability,Minimum)==0x178 && offsetof(Ability,Maximum)==0x17c && offsetof(Ability,Duration)==0x180);
void Warn(Ability* self,char* buffer,std::uintptr_t format,bool popup=true){leaf::Format_Narrow_Unbounded_Flagged_IY(buffer,reimpl::at<char>(format),self->Name.c_str());if(popup)leaf::Log_Warn_Message_Popup(buffer,0,0);}
struct DialogNode {DialogNode* Next;DialogNode* Prev;void* Dialog;};
struct DialogList {DialogNode* Head;U64 Size;};
struct RasterOwner {std::uint8_t Active;std::uint8_t Pad1[0x7f];DialogList Dialogs;DialogList Children;std::uint8_t Pada0[0x10];void* Reference;std::uint8_t Cache[0x40];game_stl::String Names[88];};
static_assert(offsetof(DialogNode,Next)==0 && offsetof(DialogNode,Dialog)==0x10);
static_assert(offsetof(RasterOwner,Active)==0 && offsetof(RasterOwner,Dialogs)==0x80 && offsetof(RasterOwner,Children)==0x90 && offsetof(RasterOwner,Reference)==0xb0 && offsetof(RasterOwner,Cache)==0xb8 && offsetof(RasterOwner,Names)==0xf8);
struct SpawnOwner {std::uint8_t Pad[0xd8];Tree<NodeU32> Templates;};
struct SpawnResult {std::uint8_t Pad[0x165];std::uint8_t Flag;};
static_assert(offsetof(SpawnOwner,Templates)==0xd8 && offsetof(SpawnResult,Flag)==0x165);
struct Mutex {HANDLE Handle;const char* Owner;};
static_assert(offsetof(Mutex,Handle)==0 && offsetof(Mutex,Owner)==8);
void Lock(Mutex* mutex,const char* name){if(WaitForSingleObject(mutex->Handle,10000)==0)mutex->Owner=name;else Debug_Printf("ThreadLockMutexClass -- %s failed to obtain mutex within 10 seconds (current owner is %s)\012",name,mutex->Owner?mutex->Owner:"Unknown");}
void Unlock(Mutex* mutex){const char* owner=mutex->Owner;mutex->Owner=nullptr;if(!ReleaseMutex(mutex->Handle))Debug_Printf("ReleaseMutex failed with error code %d - %s (mutex owner is %s)\012",GetLastError(),"RunDebugBuild",owner);}
struct Player {std::uint8_t Pad[0x20];game_stl::WString Name;std::uint8_t Pad40[0x78];std::uint32_t State;std::uint8_t Padbc[0x11c];};
static_assert(sizeof(Player)==0x1d8 && offsetof(Player,Name)==0x20 && offsetof(Player,State)==0xb8);
struct Broadcaster {std::uint8_t Pad[0xd0];Player* Players;std::int32_t Count;std::uint8_t Paddc[0x54];Mutex PlayerMutex;Mutex QueueMutex;std::uint8_t Active;std::uint8_t Pad151[0xf];void** Queue;std::int32_t QueueCount;std::uint32_t QueueCapacity;std::uint8_t Pad170[0xa0];std::uint32_t State;};
static_assert(offsetof(Broadcaster,Players)==0xd0 && offsetof(Broadcaster,Count)==0xd8 && offsetof(Broadcaster,PlayerMutex)==0x130 && offsetof(Broadcaster,QueueMutex)==0x140 && offsetof(Broadcaster,Active)==0x150 && offsetof(Broadcaster,Queue)==0x160 && offsetof(Broadcaster,QueueCount)==0x168 && offsetof(Broadcaster,QueueCapacity)==0x16c && offsetof(Broadcaster,State)==0x210);
struct HeapBuffer {void* Data;std::uint32_t Size,Capacity;};
static_assert(offsetof(HeapBuffer,Data)==0 && offsetof(HeapBuffer,Size)==8 && offsetof(HeapBuffer,Capacity)==12);
struct PairListRecord {void* Key;std::uint8_t List[0x20];};
struct PairListOwner {std::uint8_t Pad[0x9b8];game_stl::Vector<PairListRecord> Normal,Alternate;};
static_assert(sizeof(PairListRecord)==0x28 && offsetof(PairListRecord,Key)==0 && offsetof(PairListRecord,List)==8 && offsetof(PairListOwner,Normal)==0x9b8 && offsetof(PairListOwner,Alternate)==0x9d0);
struct SelectionOwner {std::uint8_t Pad[0x20d0];void* First;void* Second;std::uint8_t Pad20e0[0x3c];std::int32_t Mode;};
static_assert(offsetof(SelectionOwner,First)==0x20d0 && offsetof(SelectionOwner,Second)==0x20d8 && offsetof(SelectionOwner,Mode)==0x211c);
struct VertexTable {std::uint32_t Format;std::uint32_t Padding;void*** Buffers;};
static_assert(offsetof(VertexTable,Format)==0 && offsetof(VertexTable,Buffers)==8);
}
namespace leaf {
// Original template names unknown: vector reallocation/insertion helpers.

void* Insert_Reference_SV(void* self,void* position,const void* value){
    auto* v=static_cast<game_stl::Vector<void*>*>(self);auto** pos=static_cast<void**>(position);const auto offset=pos-v->First;const U64 size=v->size();if(size==0x1fffffffffffffff)Vector_Too_Long();const U64 cap=Growth(v->capacity(),size+1,0x1fffffffffffffff);
    auto** data=static_cast<void**>(Allocate_Count_Qwords_IY(v,cap));auto** inserted=data+offset;void** cleanupFirst=inserted+1;void** cleanupLast=inserted+1;
    try{*inserted=*static_cast<void* const*>(value);Retain(*inserted);cleanupFirst=inserted;
        if(pos==v->Last){Copy_Refs(v->First,v->Last,data);}else{Copy_Refs(v->First,pos,data);cleanupFirst=data;Copy_Refs(pos,v->Last,inserted+1);}}
    catch(...){ // Funclet 0x1407e26c0 destroys the constructed interval, then releases storage.
        reimpl::original<void(*)(void*,void*,void*)>(0x140048560)(v,cleanupFirst,cleanupLast);reimpl::original<void(*)(void*,void*,U64)>(0x1400229d0)(v,data,cap);throw;}
    Reset_RefCount_Vector_MT(v,data,size+1,cap);return inserted;
}
REIMPL_REPLACE(0x140045680,leaf::Insert_Reference_SV);
void* Concatenate_Moved_Strings_SV(void* output,std::uintptr_t,void* left,void* right){
    auto* out=static_cast<game_stl::String*>(output);auto* a=static_cast<game_stl::String*>(left);auto* b=static_cast<game_stl::String*>(right);out->Pointer=nullptr;out->Size=0;out->Capacity=0;
    const U64 na=a->Size,nb=b->Size,total=na+nb;
    if(a->Capacity-na>=nb && a->Capacity>=b->Capacity){std::memcpy(out,a,32);game_stl::Construct_Empty(a);auto* dest=out->Capacity>=16?out->Pointer:out->Buffer;std::memmove(dest+na,b->c_str(),nb+1);out->Size=total;}
    else if(b->Capacity-nb>=na){std::memcpy(out,b,32);b->Size=0;b->Buffer[0]=0;b->Capacity=15;auto* dest=out->Pointer;std::memmove(dest+na,dest,nb+1);std::memmove(dest,a->c_str(),na);out->Size=total;}
    else{if(0x7fffffffffffffff-na<nb)leaf::Throw_Vector_Too_Long_RW();U64 cap=total|15;if(cap>0x7fffffffffffffff)cap=0x7fffffffffffffff;else if(cap<22)cap=22;auto* dest=static_cast<char*>(Allocate_Bytes_IY(out,cap+1));out->Pointer=dest;out->Size=total;out->Capacity=cap;std::memmove(dest,a->c_str(),na);std::memmove(dest+na,b->c_str(),nb+1);}return out;
}
REIMPL_REPLACE(0x140058010,leaf::Concatenate_Moved_Strings_SV);
void* Grow_Wide_Insert_Fill_SV(void* self,U64 extra,std::uintptr_t,U64 position,U64 count,std::uint16_t value){
    auto* s=static_cast<game_stl::WString*>(self);const U64 size=s->Size,oldcap=s->Capacity,limit=0x7ffffffffffffffe;if(limit-size<extra)leaf::Throw_Vector_Too_Long_RW();U64 cap=(size+extra)|7;if(cap>limit || oldcap>limit-(oldcap>>1))cap=limit;else if(cap<oldcap+(oldcap>>1))cap=oldcap+(oldcap>>1);
    auto* data=static_cast<wchar_t*>(Allocate_Count_Wchars_IY(s,cap+1));s->Capacity=cap;s->Size=size+extra;const wchar_t* source=oldcap<8?s->Buffer:s->Pointer;std::memmove(data,source,position*2);for(U64 i=0;i<count;++i)data[position+i]=static_cast<wchar_t>(value);std::memmove(data+position+count,source+position,(size-position)*2+2);if(oldcap>=8)game_stl::Deallocate_Bytes(s->Pointer,(oldcap+1)*2);s->Pointer=data;return s;
}
REIMPL_REPLACE(0x14007f480,leaf::Grow_Wide_Insert_Fill_SV);
void* Grow_Zero_Qwords_SV(void* self,U64 count){auto* v=static_cast<game_stl::Vector<U64>*>(self);if(count>0x1fffffffffffffff)Vector_Too_Long();const U64 size=v->size(),cap=Growth(v->capacity(),count,0x1fffffffffffffff);auto* data=static_cast<U64*>(Allocate_Count_Qwords_IY(v,cap));for(U64 i=size;i!=count;++i)data[i]=0;std::memmove(data,v->First,v->size()*8);return Reset_Vector_Qwords_IY(v,data,count,cap);}
REIMPL_REPLACE(0x14016e0d0,leaf::Grow_Zero_Qwords_SV);
void* Grow_Zero_Pairs_SV(void* self,U64 count){auto* v=static_cast<game_stl::Vector<Pair>*>(self);if(count>0x1fffffffffffffff)Vector_Too_Long();const U64 size=v->size(),cap=Growth(v->capacity(),count,0x1fffffffffffffff);auto* data=static_cast<Pair*>(Allocate_Count_Qwords_IY(v,cap));for(U64 i=size;i!=count;++i){data[i].First=0;data[i].Second=0;}auto* out=data;for(auto* p=v->First;p!=v->Last;++p,++out){out->First=p->First;out->Second=p->Second;}return Reset_Vector_Qwords_IY(v,data,count,cap);}
REIMPL_REPLACE(0x1406a8d80,leaf::Grow_Zero_Pairs_SV);
void Resize_Named_Values_SV(void* self,U64 count){auto* v=static_cast<game_stl::Vector<NamedValue>*>(self);const U64 size=v->size();auto* last=v->Last;if(count<size){auto* end=v->First+count;for(auto* p=end;p!=last;++p)foundation::Destroy_Value_String8(p);v->Last=end;}else if(count>size){if(count>v->capacity()){Grow_Named_Value_Vector_SO(v,count);return;}for(U64 i=count-size;i;--i,++last){last->Value=0;last->Name.Pointer=nullptr;last->Name.Size=0;last->Name.Capacity=15;}v->Last=last;}}
REIMPL_REPLACE(0x14051fa70,leaf::Resize_Named_Values_SV);
void Resize_Triple_Vectors_SV(void* self,U64 count){auto* v=static_cast<game_stl::Vector<Triple>*>(self);const U64 size=v->size();auto* last=v->Last;if(count<size){auto* end=v->First+count;Free_Pointer_Vector_Range_Entry(end,last);v->Last=end;}else if(count>size){if(count>v->capacity()){Grow_Triple_Vector_SO(v,count);return;}for(U64 i=count-size;i;--i,++last)*last={};Free_Pointer_Vector_Range_Entry(last,last);v->Last=last;}}
REIMPL_REPLACE(0x1406599b0,leaf::Resize_Triple_Vectors_SV);
void Resize_Reference_Pairs_SV(void* self,U64 count){auto* v=static_cast<game_stl::Vector<RefPair>*>(self);const U64 size=v->size();auto* last=v->Last;if(count<size){auto* end=v->First+count;for(auto* p=end;p!=last;++p)if(p->Object){auto* member=&p->Object->Vtable; // signature from call site 0x140104a71: RCX is the embedded +0x40 receiver, slot 1, no result.
        (*reinterpret_cast<void(***)(void*)>(member))[1](member);}v->Last=end;}else if(count>size){if(count>v->capacity()){Reallocate_Ref_Records16_SM(v,count);return;}for(U64 i=count-size;i;--i,++last)*last={};v->Last=last;}}
REIMPL_REPLACE(0x140104a20,leaf::Resize_Reference_Pairs_SV);
void Resize_Uninitialized_Triples_SV(void* self,U64 count){auto* v=static_cast<game_stl::Vector<TripleFloat>*>(self);const U64 size=v->size();if(count<size)v->Last=v->First+count;else if(count>size){if(count>v->capacity()){Grow_Uninitialized_Triples_SH(v,count);return;}v->Last+=count-size;}}
REIMPL_REPLACE(0x140141700,leaf::Resize_Uninitialized_Triples_SV);
void* Append_Named_Value_SV(void* self,const void* value){auto* v=static_cast<game_stl::Vector<NamedValue>*>(self);auto* last=v->Last;auto* source=static_cast<const NamedValue*>(value);if(last!=v->End){std::memmove(last,source,8);void* result=Construct_NameRef_Vector_Compare_Then_Register(&last->Name,const_cast<game_stl::String*>(&source->Name));v->Last=reinterpret_cast<NamedValue*>(reinterpret_cast<std::uintptr_t>(v->Last)+0x28);return result;}return Insert_Key_Vector40_SH(v,last,value);}
REIMPL_REPLACE(0x14051f920,leaf::Append_Named_Value_SV);
void* Find_Or_Insert_Int_SV(void* self,const std::int32_t* key){return &Find_Insert(static_cast<Tree<Node32>*>(self),key,0x555555555555555)->Mapped;}
REIMPL_REPLACE(0x1405d8f20,leaf::Find_Or_Insert_Int_SV);
void* Find_Or_Insert_Qword_SV(void* self,const U64* key){return &Find_Insert(static_cast<Tree<Node64Pair>*>(self),key,0x492492492492492)->Mapped;}
REIMPL_REPLACE(0x1403c5e10,leaf::Find_Or_Insert_Qword_SV);
void Clear_Raster_Dialogs_SV(void* self){auto* s=static_cast<RasterOwner*>(self);if(!s->Active)return;
    gui::Shutdown_Registries();
    for(auto* p=s->Dialogs.Head->Next;p!=s->Dialogs.Head;p=p->Next)if(p->Dialog){Destroy_Dialog_OK(p->Dialog);game_stl::Game_Delete(p->Dialog,0x140);}Clear_Node18_List_JK(&s->Dialogs);
    gui::Clear_Texture_Storage(self);
    for(auto* p=s->Children.Head->Next;p!=s->Children.Head;p=p->Next)Destroy_Dialog_And_Notify_SN(s,p->Dialog);Clear_Node18_List_JK(&s->Children);Clear_Raster_Caches_QO(s);
    if(s->Reference){ // signature from call site 0x1401c8405: only RCX defined, slot 1; return ignored.
        Release(s->Reference);s->Reference=nullptr;}s->Active=0;
}
REIMPL_REPLACE(0x1401c8070,leaf::Clear_Raster_Dialogs_SV);
void* Spawn_Template_SV(void* self,const float* position,const float* corners,void* name,std::uint8_t flag){char upper[256];const auto* text=static_cast<game_stl::String*>(name)->c_str();char* out=upper;do{*out++=*text;}while(*text++);foundation::Uppercase(upper);const auto crc=crc32_bytes_Entry(upper,static_cast<std::uint32_t>(std::strlen(upper)),0);auto* node=Find_Insert(&static_cast<SpawnOwner*>(self)->Templates,&crc,0x555555555555555);void* object=node->Mapped;if(!object)return nullptr;
    // signature from call site 0x140481e1a: RCX is the template, slot 5, RAX is a pointer.
    auto* result=(*static_cast<void*(***)(void*)>(object))[5](object);return engine::lua::With_Cleanup(&result,+[](void* p) noexcept {if(auto* value=*static_cast<void**>(p))(*static_cast<void*(***)(void*,std::uint32_t)>(value))[2](value,1);},[&]()->void* {float pos[3]={position[0],position[1],position[2]},end[3]={corners[0],corners[1],corners[2]};Set_Corners_And_Notify_Children(result,pos,end);static_cast<SpawnResult*>(result)->Flag=flag;auto* output=result;result=nullptr;return output;});}
REIMPL_REPLACE(0x140481ce0,leaf::Spawn_Template_SV);
std::uint32_t Skip_Xml_Comment_SV(void* self){auto* s=static_cast<XmlCursor*>(self);auto* p=s->Current;auto* end=s->End;for(int i=0;i<4;++i){if(p>=end)return 0x80640008;if(*p=='\n'){++s->Line;s->Column=0;}else ++s->Column;s->Current=++p;}
    for(;;){if(*p=='-'){if(p>=end)return 0x80640008;++s->Column;s->Current=++p;if(*p=='-'){if(p>=end)return 0x80640008;++s->Column;s->Current=++p;if(*p!='>'){Debug_Printf("xml parse error: file %s, line %d, col %d - incomplete comment end marker or illegal characters \"--\" found in comment.\012",s->Filename.c_str(),s->Line,s->Column);return 0x80640003;}if(p<end){++s->Column;s->Current=p+1;}return 0;}}
        if(p>=end){Debug_Printf("xml parse error: file %s, line %d, col %d - End of file found while scanning comment.\012",s->Filename.c_str(),s->Line);return 0x80640008;}if(*p=='\n'){++s->Line;s->Column=0;}else ++s->Column;s->Current=++p;}
}
REIMPL_REPLACE(0x140239fa0,leaf::Skip_Xml_Comment_SV);
std::int32_t Count_Players_In_Game_SV(void* self,void* name){auto* s=static_cast<Broadcaster*>(self);auto* match=static_cast<game_stl::WString*>(name);Lock(&s->PlayerMutex,reimpl::at<char>(0x14085ebc8));std::int32_t count=0;const auto total=s->Count;for(std::int32_t i=0;i<total;++i){const auto& p=s->Players[i];if(p.Name.Size==match->Size && (p.Name.Size==0 || std::wmemcmp(p.Name.c_str(),match->c_str(),p.Name.Size)==0) && p.State-1U<2)++count;}Unlock(&s->PlayerMutex);return count;}
REIMPL_REPLACE(0x1403356e0,leaf::Count_Players_In_Game_SV);
void Shutdown_Broadcaster_SV(void* self){auto* s=static_cast<Broadcaster*>(self);if(!s->Active)return;if(void* callbacks=net::Primary_Handler_As<void>())Remove_Callback_Context_CN(callbacks,reimpl::at<void>(0x14033a490),s);s->Active=0;auto* buffer=reimpl::at<HeapBuffer>(0x140a17338);if(buffer->Data){if(buffer->Capacity&0x80000000)HeapFree(GetProcessHeap(),0,buffer->Data);else game_stl::Game_Delete(buffer->Data,0);buffer->Capacity&=0x80000000;buffer->Data=nullptr;buffer->Size=0;}net::Packet_Trace_Flag()=0;s->State=0;Lock(&s->QueueMutex,reimpl::at<char>(0x14085e8c8));while(s->QueueCount){net::Return_Packet(net::Primary_Packet_Pool(),s->Queue[0]);const auto size=s->QueueCount;if(size>0){const auto count=static_cast<std::uint32_t>(size-1);if(count){if(s->QueueCapacity&0x80000000)std::memmove(s->Queue,s->Queue+1,static_cast<std::int64_t>(static_cast<std::int32_t>(count))*8);else for(std::int32_t i=0;i<static_cast<std::int32_t>(count);++i)s->Queue[i]=s->Queue[i+1];}--s->QueueCount;}}Unlock(&s->QueueMutex);}
REIMPL_REPLACE(0x14033a200,leaf::Shutdown_Broadcaster_SV);
bool Has_Mode_Pair_Key_SV(void* self,void* key,void* value){auto* s=static_cast<PairListOwner*>(self);const bool alternate=static_cast<std::uint8_t>(Is_Unblocked_Tactical_Owner_NA(engine::modes::Manager_Field<void,0x0>()))==1 || *engine::modes::Manager_Field<std::uint8_t,0xb0>()==1;auto& v=alternate?s->Alternate:s->Normal;const U64 size=v.size();for(std::uint32_t i=0;i<size;++i){if(v.First[i].Key==key)return Pair_List_Contains_Key(v.First[i].List,value);}return false;}
REIMPL_REPLACE(0x140374330,leaf::Has_Mode_Pair_Key_SV);
void Validate_Activation_Ranges_SV(void* self){auto* s=static_cast<Ability*>(self);Validate_Special_Ability_NT(s);if(s->Minimum<0){engine::abilities::Warn("Error: (%s) Activation_Min_Range cannot be less than zero.",s->Name.c_str());s->Minimum=0;}if(s->Maximum<0){engine::abilities::Warn("Error: (%s) Activation_Max_Range cannot be less than zero.",s->Name.c_str());s->Minimum=0;}if(s->Duration<=0){engine::abilities::Warn("Error: (%s) Catch_Dist cannot be less than or equal to zero.",s->Name.c_str());s->Duration=10;}}
REIMPL_REPLACE(0x1407146f0,leaf::Validate_Activation_Ranges_SV);
void Validate_Political_Change_SV(void* self){auto* s=static_cast<Ability*>(self);Validate_Special_Ability_NT(s);char buffer[256];if(s->Change<1){Warn(s,buffer,0x1408c9c40);s->Change=1;}if(s->Maximum<=0){Warn(s,buffer,0x1408cac50);s->Maximum=1;}if(s->Duration<=0){Warn(s,buffer,0x1408c9cd0,false);s->Duration=10;}}
REIMPL_REPLACE(0x14070e2b0,leaf::Validate_Political_Change_SV);
void Validate_Retreat_Mitigation_SV(void* self){auto* s=static_cast<Ability*>(self);Validate_Special_Ability_NT(s);char buffer[256];if(s->Style!=2){Warn(s,buffer,0x1408c7e30);s->Style=2;s->Flag41=0;}if(s->Minimum<0 || s->Minimum>=1){Warn(s,buffer,0x1408caae0);s->Minimum=0;}}
REIMPL_REPLACE(0x14070db00,leaf::Validate_Retreat_Mitigation_SV);
std::uintptr_t Refresh_Selection_Components_SV(void* self,std::uintptr_t pass_rdx,std::uintptr_t pass_r8,std::uintptr_t pass_r9){auto* s=static_cast<SelectionOwner*>(self);auto mode=s->Mode;if(mode==1){if(!s->First)return 0; // signature from call site 0x140301143: RCX receiver, untouched entry RDX/R8/R9; slot 13, result ignored.
    (*static_cast<void(***)(void*,std::uintptr_t,std::uintptr_t,std::uintptr_t)>(s->First))[13](s->First,pass_rdx,pass_r8,pass_r9);mode=s->Mode;}
    if(mode==3 && s->Second){Update_Selection_Component_Position_SS(s,nullptr);if(s->Second){ // signature from tail call 0x140301179: RCX receiver; volatile registers after the direct call are not arguments. Forward all integer positions per rule 9, using don't-care zeroes.
        return (*static_cast<std::uintptr_t(***)(void*,std::uintptr_t,std::uintptr_t,std::uintptr_t)>(s->Second))[13](s->Second,0,0,0);}}return 0;}
REIMPL_REPLACE(0x140301120,leaf::Refresh_Selection_Components_SV);
} // namespace leaf

namespace {
struct GoalRecord {std::uint8_t Bytes[0xb8];};
static_assert(sizeof(GoalRecord)==0xb8);
// Component quad record, evidenced by 0x140353c55..0x140353cc4; only the
// reference and pixel-snap flag follow the float/color draw data.
struct SharedQuad {void* Owner;float Coordinates[8];float Value;std::int32_t Percent;float Scale;std::uint32_t Alpha;std::uint8_t Color[4];std::uint8_t Pad3c[4];void* Reference;std::uint8_t PixelSnap;std::uint8_t Pad49[7];};
static_assert(sizeof(SharedQuad)==0x50);
static_assert(offsetof(SharedQuad,Owner)==0 && offsetof(SharedQuad,Coordinates)==8 && offsetof(SharedQuad,Value)==0x28 && offsetof(SharedQuad,Percent)==0x2c && offsetof(SharedQuad,Scale)==0x30 && offsetof(SharedQuad,Alpha)==0x34 && offsetof(SharedQuad,Color)==0x38 && offsetof(SharedQuad,Reference)==0x40 && offsetof(SharedQuad,PixelSnap)==0x48);
struct QuadConfiguration {std::uint8_t Pad[0x120];game_stl::Vector<game_stl::String> FirstNames,SecondNames;std::uint8_t Pad150[0x248];float Scale;std::uint8_t Pad39c[0x20];std::int32_t Selected;};
static_assert(offsetof(QuadConfiguration,FirstNames)==0x120 && offsetof(QuadConfiguration,SecondNames)==0x138 && offsetof(QuadConfiguration,Scale)==0x398 && offsetof(QuadConfiguration,Selected)==0x3bc);
struct QuadOwner {std::uint8_t Pad[0x70];float Color[4];QuadConfiguration* Configuration;void* Context;std::uint8_t Pad90[0x38];game_stl::Vector<SharedQuad> First,Second;std::uint8_t Padf8[0x140];SharedQuad SelectedQuad;std::uint8_t Pad288[0x5c];std::int32_t Count,Selected;std::uint8_t Pad2ec[0xc];float LastHeight;};
static_assert(offsetof(QuadOwner,Color)==0x70 && offsetof(QuadOwner,Configuration)==0x80 && offsetof(QuadOwner,Context)==0x88 && offsetof(QuadOwner,First)==0xc8 && offsetof(QuadOwner,Second)==0xe0 && offsetof(QuadOwner,SelectedQuad)==0x238 && offsetof(QuadOwner,Count)==0x2e4 && offsetof(QuadOwner,Selected)==0x2e8 && offsetof(QuadOwner,LastHeight)==0x2f8);
void Append_Quad(game_stl::Vector<SharedQuad>* v,const SharedQuad& source){auto* dest=v->Last;if(dest==v->End){leaf::Insert_Shared80_Vector_SO(v,dest,&source);return;}dest->Owner=source.Owner;dest->Percent=source.Percent;dest->Alpha=source.Alpha;for(int i=0;i<4;++i)dest->Color[i]=source.Color[i];std::memcpy(dest->Coordinates,source.Coordinates,sizeof(source.Coordinates));dest->Value=source.Value;dest->Scale=source.Scale;dest->Reference=source.Reference;
    // signature from call sites 0x140353cbb/0x140353d9e: RCX reference, slot 0, no result.
    Retain(dest->Reference);dest->PixelSnap=source.PixelSnap;v->Last=reinterpret_cast<SharedQuad*>(reinterpret_cast<std::uintptr_t>(v->Last)+0x50);}
}
namespace leaf {

void* Insert_Goal_Record_SV(void* self,void* position,void* value){auto* v=static_cast<game_stl::Vector<GoalRecord>*>(self);auto* pos=static_cast<GoalRecord*>(position);const auto offset=pos-v->First;const U64 size=v->size();constexpr U64 limit=0x1642c8590b21642;if(size==limit)Vector_Too_Long();const U64 cap=Growth(v->capacity(),size+1,limit);auto* data=static_cast<GoalRecord*>(statics::Allocate<184>(v,cap));auto* inserted=data+offset;auto* cleanupFirst=inserted+1;auto* cleanupLast=inserted+1;
    try{Move_Record_B8(v,inserted,value);cleanupFirst=inserted;
        if(pos==v->Last){auto* cursor=data;try{for(auto* source=v->First;source!=v->Last;++source,++cursor)Move_Record_B8(v,cursor,source);}catch(...){for(auto* p=data;p!=cursor;++p)Destroy_Four_Vectors_KT(p);throw;}}
        else{Copy_Goal_Record_Range_CX(v,v->First,pos,data);cleanupFirst=data;Copy_Goal_Record_Range_CX(v,pos,v->Last,inserted+1);}}
    catch(...){ // Funclet 0x1407e50c0: constructed range, storage, then rethrow.
        reimpl::original<void(*)(void*,void*,void*)>(0x1406c6080)(v,cleanupFirst,cleanupLast);reimpl::original<void(*)(void*,void*,U64)>(0x1406c63a0)(v,data,cap);throw;}
    Reset_Plan_Record_Storage_LB(v,data,size+1,cap);return inserted;
}
REIMPL_REPLACE(0x1406bdc90,leaf::Insert_Goal_Record_SV);
void Initialize_Component_Quads_SV(void* self,void* context){
    auto* s=static_cast<QuadOwner*>(self);auto* config=s->Configuration;
    auto* a=config?&config->FirstNames:nullptr;auto* b=config?&config->SecondNames:nullptr;
    leaf_f::Get_Cached_Value_18(atlas::Command_Bar_Texture_As<leaf_f::CachedPairOwner>());leaf_f::Get_Cached_Value_1C(atlas::Command_Bar_Texture_As<leaf_f::CachedPairOwner>());
    const auto firstCount=static_cast<std::int32_t>(a->size()),secondCount=static_cast<std::int32_t>(b->size());
    const auto count=firstCount?firstCount:secondCount;
    if(firstCount && secondCount && firstCount!=secondCount)throw std::length_error("Bar quad lists have incompatible lengths");
    struct Vector_Guard {
        game_stl::Vector<SharedQuad> Value{};
        ~Vector_Guard(){leaf::Release_Records_Clear(&Value);if(Value.First)game_stl::Deallocate_Bytes(Value.First,Value.capacity()*sizeof(SharedQuad));}
    } first,second;
    struct Record_Guard {SharedQuad Value{};~Record_Guard(){Release(Value.Reference);}} selected;
    selected.Value=s->SelectedQuad;Retain(selected.Value.Reference);
    SharedQuad quad{};quad.Percent=100;quad.Scale=1;quad.PixelSnap=1;
    float white[4];engine::graphics::Color_Constructor<float*(*)(float*,std::int32_t,std::int32_t,std::int32_t,std::int32_t)>(white,255,255,255,255);
    for(std::int32_t i=0;i<count;++i){
        if(firstCount){Set_Quad_Texture_KY(&quad,a->First[i].c_str(),s->Color,config?config->Scale:1.0f);Append_Quad(&first.Value,quad);}
        if(secondCount){Set_Quad_Texture_KY(&quad,b->First[i].c_str(),white,config?config->Scale:1.0f);Append_Quad(&second.Value,quad);}
        // Native writes these after appending, so the first row keeps its defaults.
        quad.Owner=s;quad.Percent=100;quad.PixelSnap=static_cast<std::uint8_t>(engine::ui::Component_Pixel_Snap(s));
    }
    const float height=second.Value.size()?second.Value.First[count-1].Coordinates[3]:0.0f;
    auto selection=config?config->Selected:0;
    if(s->Selected!=selection && selection){
        if(selection>secondCount)selection=secondCount;
        if(selection && first.Value.size()){
            if(selection<0 || static_cast<std::uint64_t>(selection)>=first.Value.size())throw std::out_of_range("Bar selected quad exceeds native list");
            Copy_Component_Style_OQ(&selected.Value,first.Value.First+selection);selected.Value.Color[0]=255;
        }
    }
    // Allocation and name resolution have completed. Successful releases are
    // cleared by the shared helper; a failed release remains owned for retry.
    leaf::Release_Records_Clear(&s->First);leaf::Release_Records_Clear(&s->Second);
    if(s->SelectedQuad.Reference){engine::graphics::Release_Owned_Render_Reference(static_cast<RefCountClass*>(s->SelectedQuad.Reference));s->SelectedQuad.Reference=nullptr;}
    std::swap(s->First,first.Value);std::swap(s->Second,second.Value);
    s->SelectedQuad=selected.Value;selected.Value.Reference=nullptr;
    s->Context=context;s->Count=count;s->Selected=selection;s->LastHeight=height;
}
REIMPL_REPLACE(0x140353ae0,leaf::Initialize_Component_Quads_SV);
std::uintptr_t Draw_Buffer_Primitive_SV(std::int32_t vertex,std::uint32_t first,std::int32_t indices,std::uint32_t start,std::uint32_t vertices,std::uint32_t primitives,std::int32_t kind,std::uint32_t effect,std::int32_t alternate,std::int32_t cull){
    const auto quality=effect==8&&engine::graphics::Render_Features().Stencil?engine::graphics::Shader_Quality():1;
    return engine::graphics::Draw_Pooled_Lit_Primitive_Range(vertex,first,indices,start,vertices,primitives,kind,effect,alternate,cull,quality,false);
}
REIMPL_REPLACE(0x140180a40,leaf::Draw_Buffer_Primitive_SV);
} // namespace leaf
