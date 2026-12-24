#include "game/statics/static_templates.hpp"
#include "game/statics/allocation.hpp"
#include "game/ui/named_category_count.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/config/game_constants.hpp"
#include "game/lua/cleanup.hpp"
#include <stdexcept>
#include "game/modes/manager.hpp"
#include "game/modes/action_settings.hpp"
#include "game/modes/resources.hpp"
#include "game/events/queue.hpp"
#include "game/foundation/string_case.hpp"
#include "game/render/texture_quality.hpp"
#include "game/render/hierarchy_model.hpp"
#include "game/render/renderable_mesh_type.hpp"
#include "game/render/mesh_snapshot.hpp"
#include "game/render/primitive_topology.hpp"
#include "game/render/model_access.hpp"
#include "game/net/primary_network.hpp"
#include "game/net/connection_manager.hpp"
#include "game/net/connection.hpp"
#include "game/net/packet_filter.hpp"
#include "game/net/packet_pool.hpp"
#include "game/players/registry_access.hpp"
#include "leaf_api_sy.hpp"
#include "core/hook.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_fu/leaf_api_fu.hpp"
#include "game/leaf/leaf_ll/leaf_api_ll.hpp"
#include "game/leaf/leaf_sr/leaf_api_sr.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include "game/leaf/leaf_rh/leaf_api_rh.hpp"
#include "game/leaf/leaf_sf/leaf_api_sf.hpp"
#include "game/leaf/leaf_ss/leaf_api_ss.hpp"
#include "game/leaf/leaf_sg/leaf_api_sg.hpp"
#include "game/leaf/leaf_os/leaf_api_os.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_jk/leaf_api_jk.hpp"
#include "game/leaf/leaf_bi/leaf_api_bi.hpp"
#include "game/leaf/leaf_ms/leaf_api_ms.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/leaf/leaf_ry/leaf_api_ry.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_sl/leaf_api_sl.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/render/model_hierarchy.hpp"
#include "game/collision/collision_common.hpp"
#include "game/core/debug.hpp"
#include "game/leaf/leaf_kj/leaf_api_kj.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_ct/leaf_api_ct.hpp"
#include "game/leaf/leaf_ru/leaf_api_ru.hpp"
#include "game/leaf/leaf_rv/leaf_api_rv.hpp"
#include "game/leaf/leaf_la/leaf_api_la.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/leaf/leaf_lk/leaf_api_lk.hpp"
#include "game/leaf/leaf_mc/leaf_api_mc.hpp"
#include "game/leaf/leaf_pg/leaf_api_pg.hpp"
#include "game/leaf/leaf_is/leaf_api_is.hpp"
#include "game/anim/quantized_record.hpp"
#include "game/net/bit_stream.hpp"
#include "game/leaf/leaf_gf/leaf_api_gf.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_oy/leaf_api_oy.hpp"
#include "game/leaf/leaf_ql/leaf_api_ql.hpp"
#include "game/leaf/leaf_sn/leaf_api_sn.hpp"
#include <cstddef>
#include <cstring>
#include <intrin.h>

namespace {
// Original names unknown. Plain records are identified by their copy widths.
struct Pair32 { std::uint32_t First, Second; };
static_assert(sizeof(Pair32)==8);
struct Record28 { std::uint16_t First, Second; std::uint32_t Values[6]; };
static_assert(sizeof(Record28)==28);
static_assert(offsetof(Record28,Values)==4);
struct Record24 { std::uint64_t Words[3]; };
static_assert(sizeof(Record24)==24);
struct RefValue { void* Reference; std::uint32_t Value; std::uint32_t Padding; };
static_assert(sizeof(RefValue)==16);
static_assert(offsetof(RefValue,Value)==8);
template<class F> F Slot_SY(void* object,std::size_t slot) { return (*static_cast<F**>(object))[slot]; }
// Signature from call sites listed at each use: only rcx is defined after prior calls.
void Ref_Call_SY(void* object,std::size_t slot) { if(object) Slot_SY<void(*)(void*)>(object,slot)(object); }
std::uint64_t Grow_SY(std::uint64_t cap,std::uint64_t count,std::uint64_t maximum) {
    if(cap>maximum-(cap>>1)) return maximum;
    const auto grown=cap+(cap>>1); return grown<count?count:grown;
}
void Copy_Pair_SY(Pair32* to,const Pair32* from) { to->First=from->First; to->Second=from->Second; }
struct TreeNode {
    TreeNode* Left; TreeNode* Parent; TreeNode* Right;
    std::uint8_t Color, IsNil; std::uint8_t Pad1a[2];
};
static_assert(offsetof(TreeNode,Left)==0); static_assert(offsetof(TreeNode,Parent)==8);
static_assert(offsetof(TreeNode,Right)==16); static_assert(offsetof(TreeNode,Color)==24);
static_assert(offsetof(TreeNode,IsNil)==25); static_assert(sizeof(TreeNode)==0x20);
struct Tree { TreeNode* Head; std::uint64_t Size; };
static_assert(offsetof(Tree,Head)==0); static_assert(offsetof(Tree,Size)==8);
struct Location { TreeNode* Parent; std::uint32_t Left; std::uint32_t Pad; };
static_assert(sizeof(Location)==16);
struct Key64Node { TreeNode Links; std::uint64_t Key; std::uint64_t Value28, Value30; std::uint8_t Pad38[0x20]; std::uint64_t Value58; };
static_assert(sizeof(Key64Node)==0x60); static_assert(offsetof(Key64Node,Key)==0x20);
static_assert(offsetof(Key64Node,Value28)==0x28); static_assert(offsetof(Key64Node,Value30)==0x30); static_assert(offsetof(Key64Node,Value58)==0x58);
// The 32-byte set node puts its signed key in the tail padding of the tree header.
struct Key32Node { TreeNode* Left; TreeNode* Parent; TreeNode* Right; std::uint16_t Flags; std::uint16_t Pad; std::int32_t Key; };
static_assert(sizeof(Key32Node)==32); static_assert(offsetof(Key32Node,Key)==0x1c);
struct SetOwner { std::uint8_t Pad[0x90]; Tree Set; };
static_assert(offsetof(SetOwner,Set)==0x90);
struct TeardownMember { void* Reference; std::uint8_t Pad[0x48]; };
static_assert(sizeof(TeardownMember)==0x50);
struct ComponentOwner {
    std::uint8_t Pad00[0xc8]; std::uint8_t ContainerC8[0x18]; std::uint8_t ContainerE0[0x18];
    std::uint8_t PadF8[0x40]; TeardownMember Members[5]; void* LastReference;
};
static_assert(offsetof(ComponentOwner,ContainerC8)==0xc8); static_assert(offsetof(ComponentOwner,ContainerE0)==0xe0);
static_assert(offsetof(ComponentOwner,Members)==0x138); static_assert(offsetof(ComponentOwner,LastReference)==0x2c8);
struct BehaviorOwner { void** Vtable; std::uint8_t Pad08[0x340]; std::uint8_t BehaviorIndex; };
static_assert(offsetof(BehaviorOwner,BehaviorIndex)==0x348);
struct Request {
    void* Reference; std::uint32_t Values[4]; float A,B; std::uint8_t Flag; std::uint8_t Pad21[3]; float C,D,E;
};
static_assert(sizeof(Request)==0x30); static_assert(offsetof(Request,Values)==8);
static_assert(offsetof(Request,A)==0x18); static_assert(offsetof(Request,B)==0x1c);
static_assert(offsetof(Request,Flag)==0x20); static_assert(offsetof(Request,C)==0x24); static_assert(offsetof(Request,D)==0x28); static_assert(offsetof(Request,E)==0x2c);
struct RequestOwner { std::uint8_t Pad[0x2a0]; void* RequestSource; };
static_assert(offsetof(RequestOwner,RequestSource)==0x2a0);
struct SocketOwner { std::uint8_t Pad[0x10]; std::uintptr_t Socket; };
static_assert(offsetof(SocketOwner,Socket)==0x10);
struct MutexListOwner { std::uint8_t Pad[0x10]; game_stl::List List; std::uint32_t Count; std::uint32_t Pad24; void* Mutex; const char* MutexOwner; };
static_assert(offsetof(MutexListOwner,List)==0x10); static_assert(offsetof(MutexListOwner,Count)==0x20); static_assert(offsetof(MutexListOwner,Mutex)==0x28); static_assert(offsetof(MutexListOwner,MutexOwner)==0x30);
struct NamedType { std::uint8_t Pad[0xf8]; game_stl::String Name; };
static_assert(offsetof(NamedType,Name)==0xf8);
struct RefundSource { std::uint8_t Pad[8]; NamedType* Type; };
static_assert(offsetof(RefundSource,Type)==8);
struct Planet { std::uint8_t Pad[0x298]; NamedType* Type; };
static_assert(offsetof(Planet,Type)==0x298);
struct RefundOwner { std::uint8_t Pad[0x28]; Planet* Object; };
static_assert(offsetof(RefundOwner,Object)==0x28);
struct PlayerName { std::uint8_t Pad[0x4c]; std::uint32_t Id; std::uint8_t Pad50[0x18]; game_stl::String* Name; };
static_assert(offsetof(PlayerName,Id)==0x4c); static_assert(offsetof(PlayerName,Name)==0x68);
struct VertexStream { void* Buffer; std::uint32_t Pad08; std::int32_t First, Count; std::uint32_t Pad14, Format; };
static_assert(offsetof(VertexStream,Buffer)==0); static_assert(offsetof(VertexStream,First)==0xc); static_assert(offsetof(VertexStream,Count)==0x10); static_assert(offsetof(VertexStream,Format)==0x18);
}
namespace leaf {
void* Insert_Pair32_SY(void* self,void* position,const void* value) {
    auto* v=static_cast<game_stl::Vector<Pair32>*>(self); auto* pos=static_cast<Pair32*>(position);
    const auto index=pos-v->First; const auto size=v->size();
    if(size==0x1fffffffffffffff) Throw_Container_Length_RX();
    const auto cap=Grow_SY(v->capacity(),size+1,0x1fffffffffffffff);
    auto* data=static_cast<Pair32*>(Allocate_Count_Qwords_IY(self,cap)); auto* inserted=data+index;
    Copy_Pair_SY(inserted,static_cast<const Pair32*>(value));
    auto* out=data; auto* last=pos==v->Last?v->Last:pos;
    for(auto* in=v->First;in!=last;++in,++out) Copy_Pair_SY(out,in);
    if(pos!=v->Last) { out=inserted+1; for(auto* in=pos;in!=v->Last;++in,++out) Copy_Pair_SY(out,in); }
    Reset_Vector_Qwords_IY(self,data,size+1,cap); return inserted;
}
REIMPL_REPLACE(0x1401529a0,leaf::Insert_Pair32_SY);
void* Insert_Double_SY(void* self,void* position,const void* value) {
    auto* v=static_cast<game_stl::Vector<double>*>(self); auto* pos=static_cast<double*>(position);
    const auto index=pos-v->First; const auto size=v->size();
    if(size==0x1fffffffffffffff) Throw_Container_Length_RX();
    const auto cap=Grow_SY(v->capacity(),size+1,0x1fffffffffffffff);
    auto* data=static_cast<double*>(Allocate_Count_Qwords_IY(self,cap)); auto* inserted=data+index;
    *inserted=*static_cast<const double*>(value);
    auto* out=data; auto* last=pos==v->Last?v->Last:pos;
    for(auto* in=v->First;in!=last;++in,++out) *out=*in;
    if(pos!=v->Last) { out=inserted+1; for(auto* in=pos;in!=v->Last;++in,++out) *out=*in; }
    Reset_Vector_Qwords_IY(self,data,size+1,cap); return inserted;
}
REIMPL_REPLACE(0x14040b770,leaf::Insert_Double_SY);
void* Insert_Pair32_Allocated_SY(void* self,void* position,const void* value) {
    auto* v=static_cast<game_stl::Vector<Pair32>*>(self); auto* pos=static_cast<Pair32*>(position);
    const auto index=pos-v->First; const auto size=v->size(); const auto oldcap=v->capacity();
    if(size==0x1fffffffffffffff) Throw_Container_Length_RX();
    if(oldcap>0x1fffffffffffffff-(oldcap>>1)) Throw_Bad_Array_New_Length_Entry();
    const auto cap=Grow_SY(oldcap,size+1,0x1fffffffffffffff);
    if(cap>0x1fffffffffffffff) Throw_Bad_Array_New_Length_Entry();
    auto* data=static_cast<Pair32*>(game_stl::Allocate_Bytes(cap*8)); auto* inserted=data+index;
    Copy_Pair_SY(inserted,static_cast<const Pair32*>(value));
    auto* out=data; auto* last=pos==v->Last?v->Last:pos;
    for(auto* in=v->First;in!=last;++in,++out) Copy_Pair_SY(out,in);
    if(pos!=v->Last) { out=inserted+1; for(auto* in=pos;in!=v->Last;++in,++out) Copy_Pair_SY(out,in); }
    if(v->First) game_stl::Deallocate_Bytes(v->First,v->capacity()*8);
    v->First=data; v->Last=data+size+1; v->End=data+cap; return inserted;
}
REIMPL_REPLACE(0x140514000,leaf::Insert_Pair32_Allocated_SY);
void* Insert_Qword_Memmove_SY(void* self,void* position,const void* value) {
    auto* v=static_cast<game_stl::Vector<std::uint64_t>*>(self); auto* pos=static_cast<std::uint64_t*>(position);
    const auto index=pos-v->First; const auto size=v->size();
    if(size==0x1fffffffffffffff) Throw_Container_Length_RX();
    const auto cap=Grow_SY(v->capacity(),size+1,0x1fffffffffffffff);
    auto* data=static_cast<std::uint64_t*>(Allocate_Count_Qwords_IY(self,cap)); auto* inserted=data+index;
    *inserted=*static_cast<const std::uint64_t*>(value);
    if(pos==v->Last) std::memmove(data,v->First,static_cast<std::size_t>(v->Last-v->First)*8);
    else { std::memmove(data,v->First,static_cast<std::size_t>(index)*8); std::memmove(inserted+1,pos,static_cast<std::size_t>(v->Last-pos)*8); }
    if(v->First) game_stl::Deallocate_Bytes(v->First,v->capacity()*8);
    v->First=data; v->Last=data+size+1; v->End=data+cap; return inserted;
}
REIMPL_REPLACE(0x140366c60,leaf::Insert_Qword_Memmove_SY);
void* Insert_Record28_SY(void* self,void* position,const void* value) {
    auto* v=static_cast<game_stl::Vector<Record28>*>(self); auto* pos=static_cast<Record28*>(position);
    const auto index=pos-v->First; const auto size=v->size();
    if(size==0x924924924924924) throw std::length_error("vector too long");
    const auto cap=Grow_SY(v->capacity(),size+1,0x924924924924924);
    if(cap>UINT64_MAX/28)throw std::bad_array_new_length();
    auto* data=static_cast<Record28*>(game_stl::Allocate_Bytes(cap*28)); auto* inserted=data+index;
    inserted->First=static_cast<const Record28*>(value)->First; inserted->Second=static_cast<const Record28*>(value)->Second;
    for(int i=0;i<6;++i) inserted->Values[i]=static_cast<const Record28*>(value)->Values[i];
    if(pos==v->Last) Copy_Records28_LL(v->First,v->Last,data);
    else { Copy_Record28_Range(self,v->First,pos,data); Copy_Record28_Range(self,pos,v->Last,inserted+1); }
    if(v->First)game_stl::Deallocate_Bytes(v->First,v->capacity()*28);
    v->First=data;v->Last=data+size+1;v->End=data+cap;return inserted;
}
REIMPL_REPLACE(0x14016bc40,leaf::Insert_Record28_SY);
void* Reset_Record24_Capacity_SY(void* self,std::uint64_t count) {
    auto* v=static_cast<game_stl::Vector<Record24>*>(self);
    if(count>0xaaaaaaaaaaaaaaa) Throw_Container_Length_RX();
    const auto cap=Grow_SY(v->capacity(),count,0xaaaaaaaaaaaaaaa);
    if(v->First) { game_stl::Deallocate_Bytes(v->First,v->capacity()*24); v->First=v->Last=v->End=nullptr; }
    auto* data=static_cast<Record24*>(statics::Allocate<24>(self,cap));
    v->First=data; v->Last=data; v->End=data+cap; return v->End;
}
REIMPL_REPLACE(0x14060de60,leaf::Reset_Record24_Capacity_SY);
void Resize_RefValue_SY(void* self,std::uint64_t count) {
    auto* v=static_cast<game_stl::Vector<RefValue>*>(self); const auto size=v->size();
    if(count<size) { v->Last=v->First+count; return; }
    if(count>size) {
        // 140693fd7's uninitialized tag address is not read by 140693a50.
        if(count>v->capacity()) { Grow_Reference_Value_Vector_SR(self,count); return; }
        auto* out=v->Last; for(auto remaining=count-size;remaining;--remaining,++out) { out->Reference=nullptr; out->Value=0; }
        v->Last=out;
    }
}
REIMPL_REPLACE(0x140693f90,leaf::Resize_RefValue_SY);
void* Find_Or_Insert_Key64_SY(void* self,const std::uint64_t* key) {
    auto* tree=static_cast<Tree*>(self); auto* head=tree->Head; auto* node=head->Parent; auto* found=head;
    Location location{node,0,0};
    while(!node->IsNil) { location.Parent=node; if(static_cast<Key64Node*>(static_cast<void*>(node))->Key<*key) { node=node->Right; location.Left=0; } else { found=node; node=node->Left; location.Left=1; } }
    if(found->IsNil || *key<static_cast<Key64Node*>(static_cast<void*>(found))->Key) {
        if(tree->Size==0x2aaaaaaaaaaaaaa) { Throw_Vector_Too_Long_RZ(); __assume(0); }
        auto* fresh=static_cast<Key64Node*>(game_stl::Game_New(0x60)); fresh->Key=*key; fresh->Value28=0; fresh->Value30=0; fresh->Value58=0;
        fresh->Links.Left=fresh->Links.Parent=fresh->Links.Right=head; fresh->Links.Color=0; fresh->Links.IsNil=0;
        found=static_cast<TreeNode*>(Insert_Tree_Node_QI(self,&location,fresh));
    }
    return &static_cast<Key64Node*>(static_cast<void*>(found))->Value28;
}
REIMPL_REPLACE(0x14017add0,leaf::Find_Or_Insert_Key64_SY);
bool Insert_Valid_Player_Id_SY(void* self,std::int32_t id) {
    if(id==-1 || !collision::Find_Owner_By_Index(::players::Primary_Field<void>(),id)) return false;
    auto* tree=&static_cast<SetOwner*>(self)->Set; auto* head=tree->Head; auto* node=head->Parent; auto* found=head; Location location{node,0,0};
    while(!node->IsNil) { location.Parent=node; if(static_cast<Key32Node*>(static_cast<void*>(node))->Key<id) { node=node->Right; location.Left=0; } else { found=node; node=node->Left; location.Left=1; } }
    if(found->IsNil || id<static_cast<Key32Node*>(static_cast<void*>(found))->Key) {
        if(tree->Size==0x7ffffffffffffff) { Throw_Vector_Too_Long_RZ(); __assume(0); }
        auto* fresh=static_cast<Key32Node*>(game_stl::Game_New(0x20)); fresh->Key=id; fresh->Left=fresh->Parent=fresh->Right=head; fresh->Flags=0;
        Insert_Tree_Node_QI(tree,&location,fresh);
    }
    return true;
}
REIMPL_REPLACE(0x140694a30,leaf::Insert_Valid_Player_Id_SY);
void* Destroy_Component_References_SY(void* self,std::uint32_t flags) {
    auto* p=static_cast<ComponentOwner*>(self);
    // Signature from call sites 1402dcc58, 1402dcc6a, 1402dcc93: slot 1, only rcx defined.
    Ref_Call_SY(p->LastReference,1); Ref_Call_SY(p->Members[4].Reference,1);
    for(int i=3;i>=0;--i) Ref_Call_SY(p->Members[i].Reference,1);
    Tidy_Reference_Records_RH(p->ContainerE0); Tidy_Reference_Records_RH(p->ContainerC8); BaseComponent_Destroy_SF(self);
    if(flags&1) game_stl::Game_Delete(self,0x300); return self;
}
REIMPL_REPLACE(0x1402dcc30,leaf::Destroy_Component_References_SY);
// Caller 1402b6f10 ignores the return of the void tail callee 140406e30.
void Notify_Behavior22_SY(void* self) {
    auto* p=static_cast<BehaviorOwner*>(self); if(p->BehaviorIndex==0xff) return;
    // Signature from call site 1403a59d5: rcx=self, edx=0x16; full rax tested.
    void* behavior=Slot_SY<void*(*)(void*,std::uint32_t)>(self,2)(self,0x16);
    if(behavior) Advance_Pack_Position_SS(behavior);
}
REIMPL_REPLACE(0x1403a59c0,leaf::Notify_Behavior22_SY);
void* Copy_Animation_Request_SY(void* self,void* destination) {
    auto* p=static_cast<RequestOwner*>(self);
    if(p->RequestSource) return Copy_Owner_Referenced_Record_SG(p->RequestSource,destination);
    Request local; Init_Record30_Default(&local); auto* out=static_cast<Request*>(destination);
    if(out->Reference!=local.Reference) {
        // Signature from call sites 140395b71 / 140395b84: slot 1 release / slot 0 retain, rcx only.
        Ref_Call_SY(out->Reference,1); out->Reference=local.Reference; Ref_Call_SY(local.Reference,0);
    }
    out->Values[0]=local.Values[0]; out->Values[1]=local.Values[1]; out->Values[2]=local.Values[2]; out->A=local.A;
    out->Values[3]=local.Values[3]; out->B=local.B; out->C=local.C; out->Flag=local.Flag; out->D=local.D; out->E=local.E;
    return reinterpret_cast<void*>(Reset_Animation_Request_OS(&local));
}
REIMPL_REPLACE(0x140395b30,leaf::Copy_Animation_Request_SY);


// Native implementation in game/io/archive_manager.cpp.
float Refund_Remaining_Credits_SY(void* self,void* source,void* player) {
    const float refund=reimpl::original<float(*)(void*)>(0x140499000)(source); Player_Add_Credits_NF(player,refund,1);
    const auto* s=static_cast<RefundSource*>(source); const auto* p=static_cast<PlayerName*>(player);
    const auto* owner=static_cast<RefundOwner*>(self);
    Debug_Printf("Planet %s: Refunding %.2f credits to %s player (ID %d) for %s\012",owner->Object->Type->Name.c_str(),static_cast<double>(refund),p->Name->c_str(),p->Id,s->Type->Name.c_str()); return refund;
}
REIMPL_REPLACE(0x1404023d0,leaf::Refund_Remaining_Credits_SY);

bool Append_Weighted_Reference_SY(void* self,void** reference,float weight) {
    struct Holds {void** Caller;void* Local=nullptr;};Holds holds{reference};
    return engine::lua::With_Cleanup(&holds,+[](void* p) noexcept{auto* h=static_cast<Holds*>(p);Ref_Call_SY(h->Local,1);Ref_Call_SY(*h->Caller,1);},[&]{
    if(weight<=0.0f)return false; // Unordered weights take the append path.
    auto* v=static_cast<game_stl::Vector<RefValue>*>(self);auto* last=v->Last;
    const auto count=static_cast<std::int32_t>(v->Last-v->First);
    float accumulated=0.0f;if(count)std::memcpy(&accumulated,&v->First[static_cast<std::uint32_t>(count-1)].Value,4);
    accumulated=accumulated+weight;void* object=*reference;
    if(object){Ref_Call_SY(object,0);holds.Local=object;last=v->Last;}
    RefValue local;local.Reference=object;std::memcpy(&local.Value,&accumulated,4);
    if(last==v->End)Insert_Reference_Value_SR(self,last,&local);
    else{last->Reference=object;Ref_Call_SY(object,0);++v->Last;std::memcpy(&last->Value,&accumulated,4);}
    return true;
    });
}
REIMPL_REPLACE(0x1406a38c0,leaf::Append_Weighted_Reference_SY);
} // namespace leaf

namespace {
// Original names unknown; animation action key has 32-byte storage, with the fields copied by 1404ad4a0.
struct ActionKey { std::uint32_t Id; std::uint32_t Pad04; void* Type; std::uint64_t Key; std::uint32_t Extra; std::uint32_t Pad1c; };
static_assert(sizeof(ActionKey)==32); static_assert(offsetof(ActionKey,Type)==8); static_assert(offsetof(ActionKey,Key)==16); static_assert(offsetof(ActionKey,Extra)==24);
struct ActionNode { ActionNode* Next; ActionNode* Prev; std::uint32_t Kind, Expiry, Crc; std::uint32_t Pad1c; ActionKey Key; };
static_assert(sizeof(ActionNode)==0x40); static_assert(offsetof(ActionNode,Kind)==0x10); static_assert(offsetof(ActionNode,Expiry)==0x14); static_assert(offsetof(ActionNode,Crc)==0x18); static_assert(offsetof(ActionNode,Key)==0x20);
struct SettingsTree { Tree TreeHeader; std::uint64_t Value; std::uint16_t Flags; std::uint8_t Pad1a[6]; };
static_assert(sizeof(SettingsTree)==32); static_assert(offsetof(SettingsTree,Value)==16); static_assert(offsetof(SettingsTree,Flags)==24);
struct SettingsList { game_stl::List List; std::uint32_t Value; std::uint32_t Pad; };
static_assert(sizeof(SettingsList)==24); static_assert(offsetof(SettingsList,Value)==16);
struct Settings {
    std::uint8_t Base[0x160]; SettingsTree Tree160; SettingsList Lists180[5]; SettingsTree Tree1f8;
    SettingsList List218; SettingsTree List230; SettingsList List250; SettingsTree Trees268[3];
    SettingsList List2c8; Tree Tree2e0; std::uint8_t Flag2f0;
};
static_assert(offsetof(Settings,Tree160)==0x160); static_assert(offsetof(Settings,Lists180)==0x180); static_assert(offsetof(Settings,Tree1f8)==0x1f8);
static_assert(offsetof(Settings,List218)==0x218); static_assert(offsetof(Settings,List230)==0x230); static_assert(offsetof(Settings,List250)==0x250);
static_assert(offsetof(Settings,Trees268)==0x268); static_assert(offsetof(Settings,List2c8)==0x2c8); static_assert(offsetof(Settings,Tree2e0)==0x2e0); static_assert(offsetof(Settings,Flag2f0)==0x2f0);
void Init_Tree_SY(Tree* tree,std::uint64_t bytes) {
    tree->Head=nullptr; tree->Size=0; auto* node=static_cast<TreeNode*>(game_stl::Game_New(bytes));
    node->Left=node->Parent=node->Right=node; node->Color=1; node->IsNil=1; tree->Head=node;
}
void Init_Settings_Tree_SY(SettingsTree* tree) { Init_Tree_SY(&tree->TreeHeader,0x40); tree->Value=0; tree->Flags=0; }
void Init_List_SY(game_stl::List* list) {
    list->Head=nullptr; list->Size=0; auto* node=static_cast<game_stl::ListNode*>(game_stl::Game_New(0x40)); node->Next=node->Prev=node; list->Head=node;
}
void Init_Settings_List_SY(SettingsList* list) { Init_List_SY(&list->List); list->Value=0; }
struct DragTarget { std::uint8_t Pad[0x3e2]; std::int8_t Flag; };
static_assert(offsetof(DragTarget,Flag)==0x3e2);
struct DragHierarchy { std::uint8_t Pad[0xc8]; void* Model; };
static_assert(offsetof(DragHierarchy,Model)==0xc8);
struct DragOwner {
    std::uint8_t Pad00[0x30]; float Position[2], Offset[2]; std::uint8_t Pad40[0x40]; DragTarget* Target;
    DragHierarchy* Hierarchy; std::uint8_t Pad90[0x10]; std::int32_t Index; std::uint8_t Pada4[0x1c]; std::uint8_t Flags;
};
static_assert(offsetof(DragOwner,Position)==0x30); static_assert(offsetof(DragOwner,Offset)==0x38);
static_assert(offsetof(DragOwner,Target)==0x80); static_assert(offsetof(DragOwner,Hierarchy)==0x88); static_assert(offsetof(DragOwner,Index)==0xa0); static_assert(offsetof(DragOwner,Flags)==0xc0);
struct Vote { std::int32_t Player,Type; std::uint32_t Parameter; };
static_assert(sizeof(Vote)==12);
struct Dialog {
    void* Vtable; void** Packets; std::int32_t PacketCount; std::uint32_t CapacityFlags; Vote* Votes;
    game_stl::String Name; std::int32_t Id; std::uint8_t RegisterVotes; std::uint8_t Pad45[3]; std::int32_t VoteCount;
};
static_assert(offsetof(Dialog,Packets)==8); static_assert(offsetof(Dialog,PacketCount)==0x10); static_assert(offsetof(Dialog,CapacityFlags)==0x14); static_assert(offsetof(Dialog,Votes)==0x18); static_assert(offsetof(Dialog,Name)==0x20); static_assert(offsetof(Dialog,Id)==0x40); static_assert(offsetof(Dialog,RegisterVotes)==0x44); static_assert(offsetof(Dialog,VoteCount)==0x48);
struct VotingPlayer { std::uint8_t Pad[0x4c]; std::int32_t Id; std::uint8_t Pad50[0x12]; std::uint8_t Remote; };
static_assert(offsetof(VotingPlayer,Id)==0x4c); static_assert(offsetof(VotingPlayer,Remote)==0x62);
std::int32_t Player_Count_SY() { return static_cast<std::int32_t>((static_cast<std::int64_t>(*::players::Primary_Field<std::uintptr_t, 0x8>()-*::players::Primary_Field<std::uintptr_t>()))>>3); }
// alHModel RTTI: primary 140818d90, secondary bases 140818e28 / 140818e38.
struct ModelChild { std::uint8_t Pad[0xb0]; void* Parent; };
static_assert(offsetof(ModelChild,Parent)==0xb0);
struct ModelMember { void* Key; ModelChild* Child; };
static_assert(sizeof(ModelMember)==16); static_assert(offsetof(ModelMember,Child)==8);
struct Model {
    void* Vtable; std::uint8_t Pad08[8]; void* Vtable10; std::uint8_t Pad18[8]; void* Vtable20;
    std::uint8_t Pad28[0xa0]; game_stl::String Name; void* Skeleton; game_stl::Vector<ModelMember> Children;
    std::uint8_t Pad108[0x70]; void* Ref178; std::uint8_t Pad180[8]; void* Ref188; std::uint8_t Pad190[0x20]; std::uint8_t RenderPasses[0x18];
};
static_assert(offsetof(Model,Vtable10)==0x10); static_assert(offsetof(Model,Vtable20)==0x20); static_assert(offsetof(Model,Name)==0xc8); static_assert(offsetof(Model,Skeleton)==0xe8); static_assert(offsetof(Model,Children)==0xf0); static_assert(offsetof(Model,Ref178)==0x178); static_assert(offsetof(Model,Ref188)==0x188); static_assert(offsetof(Model,RenderPasses)==0x1b0);
}
namespace leaf {
bool Initialize_Render_Application_SY(void* window,void* focus,void* configuration,std::uint8_t reference,std::uint8_t fullscreen,std::uint32_t width,std::uint32_t height,std::uint32_t format,void* monitor) {
    if(!Initialize_D3D_Application_RU(window,focus,configuration,reference,fullscreen,width,height,format,monitor)) return false;
    // 14017b110 and 140195820 read no incoming integer arguments.
    Reset_Render_Statistics_CT(); Reset_Render_Globals_KO();
    *engine::graphics::Indexed_Snapshot_Mode()=1; engine::graphics::Render_Readiness().Application_Initialized=1; return true;
}
REIMPL_REPLACE(0x14013ed50,leaf::Initialize_Render_Application_SY);
void* Grow_Quantized_Animation_SY(void* self,std::uint64_t count,const std::uint8_t* tag) {
    auto* v=static_cast<game_stl::Vector<QuantizedAnimationRecord>*>(self);
    if(count>0x1e1e1e1e1e1e1e1) Throw_Container_Length_RX();
    const auto size=v->size(), cap=Grow_SY(v->capacity(),count,0x1e1e1e1e1e1e1e1);
    auto* data=static_cast<QuantizedAnimationRecord*>(game_stl::Allocate_Bytes(cap*0x88));
    auto* constructed=data+size; auto* end=constructed;
    try {
        // 1401a1d00 ignores the source tag and the two cleanup cursor parameters.
        static_cast<void>(*tag); end=static_cast<QuantizedAnimationRecord*>(Construct_Quantized_Records_KJ(self,constructed,count-size));
        copy_quantized_record_range(self,v->First,v->Last,data);
    } catch(...) {
        // Unwind funclet 1407e32d0: destroy the newly constructed suffix, then free storage, then rethrow.
        destroy_quantized_animation_range(constructed,end); game_stl::Deallocate_Bytes(data,cap*0x88); throw;
    }
    if(v->First) { destroy_quantized_animation_range(v->First,v->Last); game_stl::Deallocate_Bytes(v->First,v->capacity()*0x88); }
    v->First=data; v->Last=data+count; v->End=data+cap; return v->End;
}
REIMPL_REPLACE(0x1401a1620,leaf::Grow_Quantized_Animation_SY);
void Assign_Tooltip_Vector_SY(void* self,const void* first,const void* last) {
    auto* v=static_cast<game_stl::Vector<leaf_h::ToolTipInfo>*>(self); auto* begin=static_cast<const leaf_h::ToolTipInfo*>(first); auto* finish=static_cast<const leaf_h::ToolTipInfo*>(last);
    const auto count=static_cast<std::uint64_t>(finish-begin); auto size=v->size(); auto* data=v->First;
    using Copy=void*(*)(const void*,const void*,void*);
    if(count>size) {
        if(count>v->capacity()) {
            if(count>0x4ec4ec4ec4ec4ec) Throw_Container_Length_RX();
            const auto cap=Grow_SY(v->capacity(),count,0x4ec4ec4ec4ec4ec); size=0;
            if(data) { game_stl::Deallocate_Bytes(data,v->capacity()*0x34); v->First=v->Last=v->End=nullptr; }
            data=static_cast<leaf_h::ToolTipInfo*>(statics::Allocate<52>(self,cap));
            v->First=v->Last=data; v->End=data+cap;
        }
        auto* split=begin+size; reimpl::original<Copy>(0x14040aef0)(begin,split,data);
        auto* out=v->Last; for(auto* in=split;in!=finish;++in,++out) leaf_h::ToolTipInfo_Assign(out,in); v->Last=out;
    } else { reimpl::original<Copy>(0x14040aef0)(begin,finish,data); v->Last=data+count; }
}
REIMPL_REPLACE(0x14040aa20,leaf::Assign_Tooltip_Vector_SY);
bool Append_Timed_Action_SY(void* self,const std::uint8_t* kind,const void* key,const char* name,float delay) {
    std::uint32_t expiry=0;
    if(delay>0.0f) {
        const auto base=Get_Registry_Value10(); const float ticks=Get_Global_Count_As_Float_RV()*delay+(0x1p-1f);
        expiry=static_cast<std::uint32_t>(base)+static_cast<std::uint32_t>(_mm_cvttss_si64(_mm_set_ss(ticks)));
    } else if(delay==-1.0f) expiry=0xffffffff;
    const auto action_kind=*kind; ActionKey local; Copy_Object_Key_Record_Entry(&local,key);
    const auto crc=name?crc32_bytes_Entry(name,static_cast<std::uint32_t>(std::strlen(name)),0):0u;
    engine::modes::Append_Action(self,action_kind,expiry,crc,&local); Clear_Object_Key_Record(&local); return true;
}
REIMPL_REPLACE(0x14035b380,leaf::Append_Timed_Action_SY);
void Set_Drag_Position_SY(void* self,const float* position) {
    auto* p=static_cast<DragOwner*>(self); void* camera=*engine::ui::Command_Bar_At<void*,0x140b28f20>();
    // Signature from call sites 14035337a / 140353382: slots 0 and 1, rcx only.
    Ref_Call_SY(camera,0); Ref_Call_SY(camera,1);
    float origin[4],direction[4];
    Camera_Pixel_Ray_RY(camera,_mm_cvttss_si32(_mm_set_ss(position[0])),_mm_cvttss_si32(_mm_set_ss(position[1])),origin,direction);
    float x,y;
    if(p->Target && p->Target->Flag<0) {
        Camera_Pixel_Ray_RY(camera,_mm_cvttss_si32(_mm_set_ss(position[0])),_mm_cvttss_si32(_mm_set_ss(position[1])),origin,direction);
        float previous[4]; Camera_Pixel_Ray_RY(camera,_mm_cvttss_si32(_mm_set_ss(p->Position[0])),_mm_cvttss_si32(_mm_set_ss(p->Position[1])),previous,direction); x=previous[0]; y=previous[1];
    } else {
        float matrix[12]; alHModel_Copy_Matrix_NF(game::Get_Hierarchy_Model(p->Hierarchy->Model),p->Index,matrix); x=matrix[3]; y=matrix[7];
    }
    p->Offset[1]=y-origin[1]; p->Offset[0]=x-origin[0]; p->Position[0]=position[0]; const float second=position[1]; p->Flags&=0xfe; p->Position[1]=second;
}
REIMPL_REPLACE(0x140353350,leaf::Set_Drag_Position_SY);
void Poll_Dialog_Votes_SY(void* self) {
    auto* p=static_cast<Dialog*>(self);
    using Match=bool(*)(const void*,BitStreamClass*); using Find=void*(*)(void*,void*);
    if(leaf_c::Kind_Is_1_2_Or_4(engine::modes::Manager_Field<leaf_c::Kind18Object,0x0>())) {
        for(std::int32_t i=0;i<Player_Count_SY();++i) {
            auto* player=static_cast<VotingPlayer*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),i));
            if(!player || !player->Remote) continue;
            const auto id=player->Id; if(id==Current_Pointer_Field_4C(::players::Primary_Field<void>())) continue;
            void* queue=net::Manager_By_Id<void>(net::Primary_Connections(),id); if(!queue) continue;
            for(;;) {
                auto* packet=static_cast<BitStreamClass*>(leaf::Peek_Connection_Reliable(queue,net::Packet_Filter(net::PacketFilterId::Kind5))); if(!packet) break;
                packet->Save_Read_Position(); std::uint32_t dialog=0;
                if(net::Consume_Packet_Filter(net::Packet_Filter(net::PacketFilterId::Kind5),packet)) dialog=packet->Read_Bits(32);
                packet->Restore_Read_Position(); if(dialog!=static_cast<std::uint32_t>(p->Id)) break;
                Debug_Printf("Received vote for dialog %s\012",p->Name.c_str());
                void* popped=leaf::Pop_Connection_Reliable(queue,net::Packet_Filter(net::PacketFilterId::Kind5)); if(!popped) break;
                engine::modes::Enqueue_Vote_Packet(self,static_cast<PacketClass*>(popped));
            }
        }
    }
    engine::modes::Process_Vote_Packets(self);
}
REIMPL_REPLACE(0x1404908c0,leaf::Poll_Dialog_Votes_SY);
void* Destroy_Hierarchical_Model_SY(void* self) {return engine::graphics::Destroy_Hierarchy(self);}

} // namespace leaf

namespace {
// Shared object prefix and the fields read by the fleet GUI refresh routines.
struct FleetType { std::uint8_t Pad[0x10b]; std::uint8_t Flag; };
static_assert(offsetof(FleetType,Flag)==0x10b);
struct FleetData { std::uint8_t Pad[0x2f4]; std::int32_t Index; };
static_assert(offsetof(FleetData,Index)==0x2f4);
struct GuiIndex { std::uint8_t Pad[8]; std::int32_t Index; };
static_assert(offsetof(GuiIndex,Index)==8);
struct FleetObject {
    void** Vtable; std::uint8_t Pad08[0x44]; std::int32_t Id4c; std::uint32_t Id50;
    std::uint8_t Pad54[4]; std::int32_t PlayerIndex; std::uint8_t Pad5c[0xc]; FleetType* Type;
    std::uint8_t Pad70[0x48]; FleetData* Fleet;
    void* Hierarchy; std::uint8_t Padc8[0xe8]; GuiIndex* Gui;
    std::uint8_t Pad1b8[0xe0]; void* Parent; std::uint8_t Pad2a0[0x10]; FleetObject* Linked;
    std::uint8_t Pad2b8[0x7e]; std::uint8_t Index336,Index337; std::uint8_t Pad338[0x30]; std::int32_t Mode;
    std::uint8_t Pad36c[0x34]; std::uint8_t Flags;
};
static_assert(offsetof(FleetObject,Id4c)==0x4c); static_assert(offsetof(FleetObject,Id50)==0x50); static_assert(offsetof(FleetObject,PlayerIndex)==0x58);
static_assert(offsetof(FleetObject,Type)==0x68); static_assert(offsetof(FleetObject,Fleet)==0xb8); static_assert(offsetof(FleetObject,Hierarchy)==0xc0);
static_assert(offsetof(FleetObject,Gui)==0x1b0); static_assert(offsetof(FleetObject,Parent)==0x298); static_assert(offsetof(FleetObject,Linked)==0x2b0);
static_assert(offsetof(FleetObject,Index336)==0x336); static_assert(offsetof(FleetObject,Index337)==0x337); static_assert(offsetof(FleetObject,Mode)==0x368); static_assert(offsetof(FleetObject,Flags)==0x3a0);
struct FleetGui { std::uint8_t Pad[0xdfc]; std::uint32_t Count; std::uint8_t Pade00[0x1350]; FleetObject* Object; };
static_assert(offsetof(FleetGui,Count)==0xdfc); static_assert(offsetof(FleetGui,Object)==0x2150);
struct DynamicPointers { void* Vtable; FleetObject** Data; std::int32_t Count; };
static_assert(offsetof(DynamicPointers,Data)==8); static_assert(offsetof(DynamicPointers,Count)==0x10);
struct GuiWidget { void** Vtable; std::uint8_t Pad08[0xc0]; void* Hierarchy; };
static_assert(offsetof(GuiWidget,Hierarchy)==0xc8);
struct ShaderHolder { std::uint8_t Pad[8]; void* Shader; };
static_assert(offsetof(ShaderHolder,Shader)==8);
struct Material { void** Vtable; std::uint8_t Pad08[0xe8]; ShaderHolder* Shader; };
static_assert(offsetof(Material,Shader)==0xf0);
struct TypeLink { void* Vtable; TypeLink* Parent; };
static_assert(offsetof(TypeLink,Parent)==8);
void* Widget_SY(std::int32_t id) { return reinterpret_cast<void*>(leaf_c::Global_Table72_Value(id)); }
}
namespace leaf {
void Post_Fleet_Management_Events_SY(void* self,void* widget) {
    auto* p=static_cast<FleetGui*>(self); void* object=p->Object;
    // Signature from call site 1403cf67f: rcx=object, edx=3, full rax passed as receiver.
    auto* behavior=Slot_SY<void*(*)(void*,std::uint32_t)>(object,2)(object,3);
    if(Count_Entries_Without_Flag2_Entry(behavior,p->Object)>=*engine::config::Game_Constants_Field<std::int32_t,0x10c8>()) return;
    auto* fleet=reinterpret_cast<FleetObject*>(leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(widget),0));
    if(!fleet || fleet->Index337==0xff || !fleet->Linked || fleet->Linked->Index336==0xff) return;
    auto* linked=fleet->Linked; void* event=game_stl::Game_New(0x68); if(event) event=Construct_FleetManagementEvent_Entry(event);
    Set_Object_Reference_Ids(event,p->Object->Id50,linked->Id50,fleet->Id50,2,0,0x3fffff,0x3fffff); Add_Outgoing_Event_SL(events::Outgoing_Field<void>(),event);
    event=game_stl::Game_New(0x68); if(event) event=Construct_FleetManagementEvent_Entry(event);
    Set_Object_Reference_Ids(event,p->Object->Id50,0x3fffff,fleet->Id50,5,0,0x3fffff,0x3fffff); Add_Outgoing_Event_SL(events::Outgoing_Field<void>(),event);
}
REIMPL_REPLACE(0x1403cf660,leaf::Post_Fleet_Management_Events_SY);
std::uint32_t Refresh_Fleet_Widgets_SY(void* self) {
    auto* p=static_cast<FleetGui*>(self); auto* current=static_cast<FleetObject*>(Current_Pointer(::players::Primary_Field<void>()));
    const auto mode=current->Mode; p->Count=0;
    const auto widget_count=Owned_Named_Category_Count(0x60);
    bool owned=false, allied=false;
    void* player=collision::Find_Owner_By_Index(::players::Primary_Field<void>(),p->Object->PlayerIndex);
    const bool linked=(Flag_B9_Or_Linked_2C8_Entry(p->Object->Parent,p->Object)&0xff)!=0;
    if(Has_Ground_Visibility_QL(p->Object,-1) || mode==1) owned=true;
    else if(Has_Ground_Visibility_Or_Bit7_QL(p->Object,-1)) allied=true;
    void* widget=Widget_SY(0x2b1); bool enabled=linked; bool hide;
    if(linked && collision::Find_Owner_By_Index(::players::Primary_Field<void>(),p->Object->PlayerIndex)!=Current_Pointer(::players::Primary_Field<void>())) {
        enabled=false;
        if(owned) hide=false;
        else if(p->Object->Fleet->Index!=-1 && static_cast<FleetObject*>(Current_Pointer(::players::Primary_Field<void>()))->Type->Flag) hide=false;
        else hide=!enabled;
    } else hide=!enabled;
    // Signature from call site 1403e3b9b: rcx=widget, edx=0/1, slot 15, result ignored.
    Slot_SY<void(*)(void*,std::uint32_t)>(widget,15)(widget,hide?1u:0u);
    for(std::int32_t i=0;i<widget_count;++i) {
        widget=Widget_SY(i+0x60);
        // Signature from call sites 1403e3bc4 / 1403e3c53: rcx=widget, edx=0, r8=vtable used for dispatch.
        void* table=*static_cast<void**>(widget);
        Slot_SY<void(*)(void*,std::uint32_t,void*)>(widget,16)(widget,0,table);
        if(!linked) {
            // Signature from call site 1403e3bd5: rcx, edx=1, r8=vtable.
            table=*static_cast<void**>(widget); Slot_SY<void(*)(void*,std::uint32_t,void*)>(widget,16)(widget,1,table);
            auto fn=Slot_SY<void(*)(void*,const char*,std::uint32_t)>(widget,20);
            auto* text=::statics::String_Field_Or_Null<0x70>(reinterpret_cast<const std::uint8_t*>(widget));
            // Signature from call site 1403e3bf0: rcx=widget, rdx=text, r8d=0.
            fn(widget,text,0); Set_Pointer_Slot_RX(widget,nullptr,0); Set_Pointer_Slot_RX(widget,nullptr,1);
        } else {
            // Signature from call site 1403e3c65: rcx=widget, edx=0, r8d=0, r9=vtable.
            table=*static_cast<void**>(widget); Slot_SY<void(*)(void*,std::uint32_t,std::uint32_t,void*)>(widget,20)(widget,0,0,table);
            Set_Pointer_Slot_RX(widget,nullptr,0); Set_Pointer_Slot_RX(widget,nullptr,0); Set_Pointer_Slot_RX(widget,nullptr,1);
        }
        // Signature from call sites 1403e3c18 / 1403e3c9b: rcx=widget, edx=0, slot 27.
        Slot_SY<void(*)(void*,std::uint32_t)>(widget,27)(widget,0);
    }
    auto* entries=static_cast<DynamicPointers*>(::statics::Field_Subobject_Or_Null<0xb8, 0xd8>(p->Object));
    if(linked && (owned||allied)) {
        Reorder_Gui_Indices_SN(self,0,widget_count,nullptr);
        for(std::int32_t i=0;i<entries->Count;++i) {
            auto* entry=entries->Data[i]; if(!Child_Id_Lookup_Then_Flag_Clear(entry,player,0) || (entry->Flags&2)) continue;
            void* key=Tail_To_1403973b0_If_Nonnull(self,entry); const auto id=static_cast<std::int32_t>(static_cast<std::uint32_t>(entry->Gui?entry->Gui->Index:-1)+0x60u);
            Widget_SY(id);
            reimpl::original<void(*)(void*,std::int32_t,std::uintptr_t,std::uintptr_t,std::int32_t,std::uint8_t,std::uint8_t,std::uint8_t)>(0x140309a80)(self,id,reinterpret_cast<std::uintptr_t>(entry),reinterpret_cast<std::uintptr_t>(key),0,owned?1:0,1,0);
            if(entry->PlayerIndex!=current->Id4c) {
                // 1403e3d90 defines DL=1; r8/r9 are volatile from the preceding call and are not arguments of this invocation.
                reimpl::original<std::uint64_t(*)(std::int32_t,std::uint64_t,std::uint64_t,std::uint64_t)>(0x140347b20)(id,1,0,0);
            }
        }
    }
    alignas(16) float color[4]{0.0f,0.0f,0.0f,owned||allied?1.0f:0.25f};
    auto* main=static_cast<GuiWidget*>(Widget_SY(0x5a));
    if(main && main->Hierarchy) {
        void* model=game::Get_Hierarchy_Model(main->Hierarchy);
        if(model) for(std::int32_t i=0;i<engine::graphics::Hierarchy_Count_As<std::int64_t>(model);++i) {
            auto* material=static_cast<Material*>(Pair16_Value_At(model,i)); if(!material) continue;
            // Signature from call site 1403e3e32: rcx=material, rdx=vtable, full rax type-chain pointer.
            void* table=*static_cast<void**>(static_cast<void*>(material));
            auto* type=Slot_SY<TypeLink*(*)(void*,void*)>(material,4)(material,table);
            for(;type;type=type->Parent) {
                if(type!=engine::graphics::Mesh_Type<TypeLink>()) continue;
                // Signature from call site 1403e3e59: rcx=material only; rax name pointer.
                const char* name=Slot_SY<const char*(*)(void*)>(material,6)(material);
                if(std::strncmp(name,"land_art_ALT",12)==0) {
                    Clone_Material_Shader_OY(material,0); void* shader=material->Shader->Shader;
                    // Signature from call sites 1403e3e92 / 1403e3edc: rcx=shader only, eax count.
                    for(std::int32_t j=0;j<Slot_SY<std::int32_t(*)(void*)>(shader,14)(shader);++j) {
                        // Signature from call site 1403e3ea8: rcx=shader, edx=index, rax name pointer.
                        const char* parameter=Slot_SY<const char*(*)(void*,std::int32_t)>(shader,16)(shader,j);
                        if(foundation::Compare_Case_Insensitive(parameter,"Diffuse")==0) {
                            // Signature from call site 1403e3ece: rcx=shader, edx=index, r8=color pointer.
                            Slot_SY<void(*)(void*,std::int32_t,const float*)>(shader,20)(shader,j,color);
                        }
                    }
                }
                break;
            }
        }
    }
    p->Count=static_cast<std::uint32_t>(entries->Count); return p->Count;
}
REIMPL_REPLACE(0x1403e3a20,leaf::Refresh_Fleet_Widgets_SY);
} // namespace leaf

namespace {
static_assert(offsetof(Pair32,First)==0); static_assert(offsetof(Pair32,Second)==4);
static_assert(offsetof(Record28,First)==0); static_assert(offsetof(Record28,Second)==2);
static_assert(offsetof(RefValue,Reference)==0); static_assert(offsetof(TeardownMember,Reference)==0);
static_assert(offsetof(ActionKey,Id)==0); static_assert(offsetof(ActionNode,Next)==0); static_assert(offsetof(ActionNode,Prev)==8);
static_assert(offsetof(SettingsTree,TreeHeader)==0); static_assert(offsetof(SettingsList,List)==0);
static_assert(offsetof(Location,Parent)==0); static_assert(offsetof(Location,Left)==8);
static_assert(offsetof(Key32Node,Left)==0); static_assert(offsetof(Key32Node,Parent)==8); static_assert(offsetof(Key32Node,Right)==16); static_assert(offsetof(Key32Node,Flags)==24);
static_assert(offsetof(Request,Reference)==0); static_assert(offsetof(Vote,Player)==0); static_assert(offsetof(Vote,Type)==4); static_assert(offsetof(Vote,Parameter)==8);
}
