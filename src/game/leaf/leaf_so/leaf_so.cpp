#include "game/leaf/leaf_rc/leaf_api_rc.hpp"
#include "game/leaf/leaf_en/leaf_api_en.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/statics/allocation.hpp"
#include "game/gameobject/behavior_queries.hpp"
#include "game/ai/plan_reference_list.hpp"
#include "game/gameobject/go_c/position_query.hpp"
#include "game/foundation/trivial_tree28.hpp"
#include "game/foundation/name_references.hpp"
#include "game/leaf/leaf_ik/leaf_api_ik.hpp"
#include "game/config/game_constants.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/foundation/property_registry.hpp"
#include "game/foundation/type_directory_records.hpp"
#include "game/modes/manager.hpp"
#include "game/events/queue.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/render/terrain_spline.hpp"
#include "game/render/terrain_rendering.hpp"
#include "game/render/render_statistics.hpp"
#include "game/render/transform_state.hpp"
#include "game/threading/thread_identity.hpp"
#include "game/players/registry_access.hpp"
#include "game/collision/collision_common.hpp"
#include "leaf_api_so.hpp"
#include "core/hook.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_sl/leaf_api_sl.hpp"
#include "game/leaf/leaf_sj/leaf_api_sj.hpp"
#include "game/leaf/leaf_is/leaf_api_is.hpp"
#include "game/leaf/leaf_lo/leaf_api_lo.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_kn/leaf_api_kn.hpp"
#include "game/leaf/leaf_lu/leaf_api_lu.hpp"
#include "game/leaf/leaf_qf/leaf_api_qf.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include <cstring>
#include <algorithm>

namespace {
using U64 = std::uint64_t;
// Original names unknown. Layouts follow the member loads in the assigned routines.
struct PathOwner { unsigned char Pad[0x10]; unsigned char Path[1]; };
static_assert(offsetof(PathOwner, Path)==0x10);
struct RefObject { unsigned char Pad[0x10]; void** ReferenceVtable; };
static_assert(offsetof(RefObject, ReferenceVtable)==0x10);
struct PlanListOwner { unsigned char Pad[0x38]; void* List; unsigned char Active; };
static_assert(offsetof(PlanListOwner,List)==0x38);
static_assert(offsetof(PlanListOwner,Active)==0x40);
void Drain_Plan_List_SO(void* list) {
    // RTTI: ReferenceListClass<PlanBehaviorClass>, vtable 0x1408be560.
    engine::ai::Install_Plan_Reference_List_Table(list);
    while(leaf::List_Front_Value_Or_Null_LO_Entry(list)) {
        void* removed;
        auto* object=static_cast<RefObject*>(leaf::Take_First_Membership(list,&removed));
        if(object) {
            // signature from call site 0x1406baccd / 0x1406bb7fa: rcx=&reference;
            // rdx/r8/r9 are volatile after Take_First_Membership; slot 1 returns unused.
            reinterpret_cast<void(*)(void*)>(object->ReferenceVtable[1])(&object->ReferenceVtable);
        }
    }
    leaf::Set_Generic_Multi_Linked_List_Vtable_RW(list);
}
struct Triple { U64 A,B,C; };
static_assert(sizeof(Triple)==0x18);
static_assert(offsetof(Triple,A)==0);
static_assert(offsetof(Triple,B)==8);
static_assert(offsetof(Triple,C)==0x10);
struct NamedValue { std::uint32_t Value; unsigned char Pad[4]; game_stl::String Name; };
static_assert(sizeof(NamedValue)==0x28);
static_assert(offsetof(NamedValue,Value)==0);
static_assert(offsetof(NamedValue,Name)==8);
U64 Growth_SO(U64 capacity,U64 size,U64 maximum) {
    if(capacity>maximum-(capacity>>1)) return maximum;
    return (std::max)(size,capacity+(capacity>>1));
}
[[noreturn]] void Length_Error_SO() { leaf::Throw_Container_Length_RX(); }
}
namespace leaf {
// Integer-only direct forward; target declaration fixes all ten parameters.
std::uintptr_t Draw_Buffer_Primitives_SO(std::int32_t buffer,std::uint32_t first,std::int32_t indices,std::uint32_t start,std::uint32_t vertices,std::uint32_t primitives,std::int32_t type,std::uint32_t effect,std::int32_t alternate,std::int32_t cull) {
    return Draw_Buffer_Primitives_SL(buffer,first,indices,start,vertices,primitives,type,effect,alternate,cull);
}
REIMPL_REPLACE(0x14013d740,leaf::Draw_Buffer_Primitives_SO);
void Reconcile_Own_Path_SO(void* self,void* old_object) {
    Reconcile_Object_Path_SJ(static_cast<PathOwner*>(self)->Path,old_object,self);
}
REIMPL_REPLACE(0x140410340,leaf::Reconcile_Own_Path_SO);
void* Delete_Plan_Reference_List_SO(void* self,std::uint32_t flags) {
    Drain_Plan_List_SO(self);
    if(flags&1) game_stl::Game_Delete(self,0x48);
    return self;
}
REIMPL_REPLACE(0x1406bac90,leaf::Delete_Plan_Reference_List_SO);
void Clear_Plan_Reference_List_SO(void* self) {
    auto* owner=static_cast<PlanListOwner*>(self);
    if(owner->List) { Drain_Plan_List_SO(owner->List); game_stl::Game_Delete(owner->List,0x50); }
    owner->List=nullptr; owner->Active=0;
}
REIMPL_REPLACE(0x1406bb7b0,leaf::Clear_Plan_Reference_List_SO);
void Grow_Triple_Vector_SO(void* self,U64 count) {
    auto* v=static_cast<game_stl::Vector<Triple>*>(self);
    constexpr U64 maximum=0xaaaaaaaaaaaaaaa;
    if(count>maximum) Length_Error_SO();
    U64 old_size=v->size(), capacity=Growth_SO(v->capacity(),count,maximum);
    auto* data=static_cast<Triple*>(statics::Allocate<24>(self,capacity));
    auto* end=data+old_size;
    for(U64 n=count-old_size;n;--n,++end) { end->A=0; end->B=0; end->C=0; }
    Free_Pointer_Vector_Range_Entry(end,end);
    reimpl::original<void*(*)(Triple*,Triple*,Triple*,void*)>(0x140438750)(v->First,v->Last,data,self);
    return reimpl::original<void(*)(void*,Triple*,U64,U64)>(0x14043e920)(self,data,count,capacity);
}
REIMPL_REPLACE(0x140652e40,leaf::Grow_Triple_Vector_SO);
void* Insert_Triple_Vector_SO(void* self,void* position,void* value) {
    auto* v=static_cast<game_stl::Vector<Triple>*>(self);
    auto* at=static_cast<Triple*>(position);
    U64 index=static_cast<U64>(at-v->First),size=v->size();
    constexpr U64 maximum=0xaaaaaaaaaaaaaaa;
    if(size==maximum) Length_Error_SO();
    U64 capacity=Growth_SO(v->capacity(),size+1,maximum);
    auto* data=static_cast<Triple*>(statics::Allocate<24>(self,capacity));
    auto* inserted=data+index; auto* src=static_cast<Triple*>(value);
    U64 c=src->C; src->C=0; U64 b=src->B; src->B=0; U64 a=src->A; src->A=0;
    inserted->A=a; inserted->B=b; inserted->C=c;
    if(at==v->Last) Move_Triples_QF(v->First,v->Last,data,self);
    else { Move_Triples_QF(v->First,at,data,self); Move_Triples_QF(at,v->Last,inserted+1,self); }
    Reset_Record18_Vector_KN(self,data,size+1,capacity);
    return inserted;
}
REIMPL_REPLACE(0x140652a50,leaf::Insert_Triple_Vector_SO);
void Grow_Named_Value_Vector_SO(void* self,U64 count) {
    auto* v=static_cast<game_stl::Vector<NamedValue>*>(self);
    constexpr U64 maximum=0x666666666666666;
    if(count>maximum) Length_Error_SO();
    U64 size=v->size(),capacity=Growth_SO(v->capacity(),count,maximum);
    auto* data=static_cast<NamedValue*>(statics::Allocate<40>(self,capacity));
    for(auto* out=data+size;out!=data+count;++out) {
        out->Value=0; out->Name.Pointer=nullptr; game_stl::Construct_Empty(&out->Name);
    }
    Move_String_Records40_LU(v->First,v->Last,data);
    return reimpl::original<void(*)(void*,void*,U64,U64)>(0x14051eac0)(self,data,count,capacity);
}
REIMPL_REPLACE(0x140515120,leaf::Grow_Named_Value_Vector_SO);
}

#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_jk/leaf_api_jk.hpp"
#include "game/leaf/leaf_mt/leaf_api_mt.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/core/debug.hpp"
namespace {
struct RefValue { std::uint32_t Value; unsigned char Pad[4]; void* Reference; };
static_assert(sizeof(RefValue)==16);
static_assert(offsetof(RefValue,Value)==0);
static_assert(offsetof(RefValue,Reference)==8);
struct MemberValue { std::uint32_t Value; unsigned char Pad[4]; unsigned char Member[32]; };
static_assert(sizeof(MemberValue)==40);
static_assert(offsetof(MemberValue,Value)==0);
static_assert(offsetof(MemberValue,Member)==8);
struct Record32 { unsigned char First[16]; unsigned char Second[16]; };
static_assert(sizeof(Record32)==32);
static_assert(offsetof(Record32,First)==0);
static_assert(offsetof(Record32,Second)==16);
struct FirewallOwner { unsigned char Pad[0x50]; void* Manager; unsigned char Gap[8]; void* Profile; };
static_assert(offsetof(FirewallOwner,Manager)==0x50);
static_assert(offsetof(FirewallOwner,Profile)==0x60);
}
namespace leaf {
void* Insert_Byte_Vector_SO(void* self,void* position,const std::uint8_t* value) {
    auto* v=static_cast<game_stl::Vector<std::uint8_t>*>(self); auto* at=static_cast<std::uint8_t*>(position);
    U64 index=static_cast<U64>(at-v->First),size=v->size();
    if(size==0x7fffffffffffffff) Throw_Container_Length_RX();
    U64 capacity=Growth_SO(v->capacity(),size+1,0x7fffffffffffffff);
    auto* data=static_cast<std::uint8_t*>(game_stl::Allocate_Bytes(capacity));
    auto* inserted=data+index; *inserted=*value;
    if(at==v->Last) std::memmove(data,v->First,static_cast<size_t>(v->Last-v->First));
    else { std::memmove(data,v->First,static_cast<size_t>(at-v->First)); std::memmove(inserted+1,at,static_cast<size_t>(v->Last-at)); }
    reimpl::original<std::uint8_t*(*)(game_stl::Vector<std::uint8_t>*,std::uint8_t*,U64,U64)>(0x14015d3f0)(v,data,size+1,capacity);
    return inserted;
}
REIMPL_REPLACE(0x14015cfc0,leaf::Insert_Byte_Vector_SO);
void Grow_Reference_Value_Vector_SO(void* self,U64 count) {
    auto* v=static_cast<game_stl::Vector<RefValue>*>(self);
    constexpr U64 maximum=0xfffffffffffffff;
    if(count>maximum) Throw_Container_Length_RX();
    U64 size=v->size(),capacity=Growth_SO(v->capacity(),count,maximum);
    auto* data=static_cast<RefValue*>(Allocate_Count_Records_16_IY(self,capacity));
    for(U64 n=size;n!=count;++n) std::memset(data+n,0,sizeof(RefValue));
    auto* out=data; auto* last=v->Last;
    for(auto* src=v->First;src!=last;++src,++out) {
        out->Value=src->Value; void* ref=src->Reference; out->Reference=ref;
        // signature from call site 0x14012ece9: rcx=reference, slot 0,
        // rdx/r8/r9 are volatile following allocation or the preceding AddRef.
        if(ref) reinterpret_cast<void(*)(void*)>((*static_cast<void***>(ref))[0])(ref);
    }
    return Reset_Renderable_Children_MT(self,data,count,capacity);
}
REIMPL_REPLACE(0x14012eba0,leaf::Grow_Reference_Value_Vector_SO);
void Grow_Member_Value_Vector_SO(void* self,U64 count) {
    foundation::Resize_Name_Reference_Records(self,count,false);
}
REIMPL_REPLACE(0x1405152a0,leaf::Grow_Member_Value_Vector_SO);
void* Insert_Record32_Vector_SO(void* self,void* position,const void* value) {
    auto* v=static_cast<game_stl::Vector<Record32>*>(self); auto* at=static_cast<Record32*>(position);
    U64 index=static_cast<U64>(at-v->First),size=v->size();
    if(size==0x7ffffffffffffff) Throw_Container_Length_RX();
    U64 capacity=Growth_SO(v->capacity(),size+1,0x7ffffffffffffff);
    auto* data=static_cast<Record32*>(Allocate_Count_Records_32_IY(self,capacity));
    auto* inserted=data+index;
    auto copy=[](Record32* dst,const Record32* src) { std::memmove(dst->First,src->First,16); std::memmove(dst->Second,src->Second,16); };
    copy(inserted,static_cast<const Record32*>(value));
    auto* out=data; auto* last=v->Last;
    if(at==last) for(auto* src=v->First;src!=last;++src,++out) copy(out,src);
    else {
        for(auto* src=v->First;src!=at;++src,++out) copy(out,src);
        out=inserted+1; last=v->Last;
        for(auto* src=at;src!=last;++src,++out) copy(out,src);
    }
    Reset_Records32_JK(self,data,size+1,capacity); return inserted;
}
REIMPL_REPLACE(0x140249390,leaf::Insert_Record32_Vector_SO);
void* Replace_Wide_Substring_SO(void* self,U64 offset,U64 removed,const wchar_t* source,U64 count) {
    auto* s=static_cast<game_stl::WString*>(self); U64 size=s->Size;
    if(size<offset) { reimpl::original<void(*)()>(0x1400501e0)(); return nullptr; }
    U64 remaining=size-offset; removed=(std::min)(removed,remaining);
    if(removed==count) { std::memmove(const_cast<wchar_t*>(s->c_str())+offset,source,count*2); return self; }
    if(count<removed) {
        s->Size=size-removed+count; auto* at=const_cast<wchar_t*>(s->c_str())+offset;
        std::memmove(at,source,count*2); std::memmove(at+count,at+removed,(remaining-removed)*2+2); return self;
    }
    U64 added=count-removed;
    if(s->Capacity-size<added) return Reallocate_Wide_Replace_SJ(self,added,0,offset,removed,source,count);
    s->Size=size+added; auto* data=const_cast<wchar_t*>(s->c_str()); auto* at=data+offset; auto* tail=at+removed;
    U64 prefix=count;
    if(reinterpret_cast<std::uintptr_t>(at)<reinterpret_cast<std::uintptr_t>(source)+count*2 && reinterpret_cast<std::uintptr_t>(source)<=reinterpret_cast<std::uintptr_t>(data+size)) {
        prefix=source<tail ? static_cast<U64>(tail-source) : 0;
    }
    std::memmove(tail+added,tail,(remaining-removed)*2+2);
    std::memmove(at,source,prefix*2); std::memmove(at+prefix,source+prefix+added,(count-prefix)*2); return self;
}
REIMPL_REPLACE(0x140201740,leaf::Replace_Wide_Substring_SO);
void Assign_Qword_Vector_SO(void* self,const void* first,const void* last) {
    auto* v=static_cast<game_stl::Vector<U64>*>(self); auto* src=static_cast<const U64*>(first); auto* end=static_cast<const U64*>(last);
    U64 count=static_cast<U64>(end-src),size=v->size();
    if(count<=size) { auto* out=v->First; for(;src!=end;++src,++out) *out=*src; v->Last=v->First+count; return; }
    if(count>v->capacity()) {
        if(count>0x1fffffffffffffff) Throw_Container_Length_RX();
        U64 cap=Growth_SO(v->capacity(),count,0x1fffffffffffffff); size=0;
        if(v->First) game_stl::Free_Storage(v);
        auto* data=static_cast<U64*>(game_stl::Allocate_Bytes(cap*8)); v->First=data; v->Last=data; v->End=data+cap;
    }
    auto* out=v->First; auto* split=src+size;
    for(;src!=split;++src,++out) *out=*src;
    out=v->Last;
    for(;split!=end;++split,++out) {
        auto* dst32=reinterpret_cast<std::uint32_t*>(out); auto* src32=reinterpret_cast<const std::uint32_t*>(split);
        dst32[0]=src32[0]; dst32[1]=src32[1];
    }
    v->Last=out;
}
REIMPL_REPLACE(0x1405536d0,leaf::Assign_Qword_Vector_SO);
// Entry implemented by game/net/firewall.cpp.

}

#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_lh/leaf_api_lh.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_ip/leaf_api_ip.hpp"
#include "game/leaf/leaf_ot/leaf_api_ot.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
namespace {
struct WideNameObject { unsigned char Pad[0x20]; game_stl::WString Name; };
static_assert(offsetof(WideNameObject,Name)==0x20);
struct WideNameOwner { unsigned char Pad[0xc8]; WideNameObject* Object; };
static_assert(offsetof(WideNameOwner,Object)==0xc8);
struct GoalType { game_stl::String Name; std::int32_t Flags,Mode,Category,Reachability; };
static_assert(offsetof(GoalType,Name)==0);
static_assert(offsetof(GoalType,Flags)==0x20);
static_assert(offsetof(GoalType,Mode)==0x24);
static_assert(offsetof(GoalType,Category)==0x28);
static_assert(offsetof(GoalType,Reachability)==0x2c);
struct IntTreeNode { IntTreeNode* Left; IntTreeNode* Parent; IntTreeNode* Right; std::uint8_t Color,Nil; unsigned char Pad[2]; std::int32_t Key,Value; };
static_assert(sizeof(IntTreeNode)==0x28);
static_assert(offsetof(IntTreeNode,Left)==0);
static_assert(offsetof(IntTreeNode,Parent)==8);
static_assert(offsetof(IntTreeNode,Right)==0x10);
static_assert(offsetof(IntTreeNode,Color)==0x18);
static_assert(offsetof(IntTreeNode,Nil)==0x19);
static_assert(offsetof(IntTreeNode,Key)==0x1c);
static_assert(offsetof(IntTreeNode,Value)==0x20);
struct IntTree { IntTreeNode* Head; U64 Size; };
static_assert(offsetof(IntTree,Head)==0);
static_assert(offsetof(IntTree,Size)==8);
struct TreeLocation { IntTreeNode* Parent; std::uint32_t Left; std::uint32_t Pad; };
static_assert(sizeof(TreeLocation)==16);
static_assert(offsetof(TreeLocation,Parent)==0);
static_assert(offsetof(TreeLocation,Left)==8);
struct ObjectType { unsigned char Pad[0x41]; std::uint8_t Targetable; unsigned char Gap[0xb6]; game_stl::String Name; };
static_assert(offsetof(ObjectType,Targetable)==0x41);
static_assert(offsetof(ObjectType,Name)==0xf8);
struct TargetObject { unsigned char Pad[0x58]; std::uint32_t Owner; unsigned char Gap[0x23c]; ObjectType* Type; void* Attached; unsigned char Gap2[0xba]; std::int8_t Telekinesis; unsigned char Gap3[0x3d]; std::uint8_t Flags; unsigned char Gap4[0x13]; std::uint8_t Hero; };
static_assert(offsetof(TargetObject,Owner)==0x58);
static_assert(offsetof(TargetObject,Type)==0x298);
static_assert(offsetof(TargetObject,Attached)==0x2a0);
static_assert(offsetof(TargetObject,Telekinesis)==0x362);
static_assert(offsetof(TargetObject,Flags)==0x3a0);
static_assert(offsetof(TargetObject,Hero)==0x3b4);
struct AbilityName { unsigned char Pad[0x18]; game_stl::String Name; };
static_assert(offsetof(AbilityName,Name)==0x18);
struct PlayerId { unsigned char Pad[0x4c]; std::int32_t Id; };
static_assert(offsetof(PlayerId,Id)==0x4c);
struct PlayerEvent { unsigned char Pad[0x10]; PlayerId* Player; unsigned char Gap[8]; std::uint32_t StartA,StartB,EndA,EndB; };
static_assert(offsetof(PlayerEvent,Player)==0x10);
static_assert(offsetof(PlayerEvent,StartA)==0x20);
static_assert(offsetof(PlayerEvent,StartB)==0x24);
static_assert(offsetof(PlayerEvent,EndA)==0x28);
static_assert(offsetof(PlayerEvent,EndB)==0x2c);
struct ChildManager { unsigned char Pad[0x18]; void* Manager; };
static_assert(offsetof(ChildManager,Manager)==0x18);
struct PlayerPair { std::uint32_t Pad; std::int32_t Second,First; };
static_assert(offsetof(PlayerPair,First)==8);
static_assert(offsetof(PlayerPair,Second)==4);
}
namespace leaf {
void Assign_Owner_Wide_Name_SO(void*,void* object,void* text) {
    auto* source=static_cast<game_stl::WString*>(text); auto* owner=static_cast<WideNameOwner*>(object);
    if(owner && owner->Object) {
        auto* dest=&owner->Object->Name;
        if(dest!=source) {
            const wchar_t* data=source->c_str(); U64 size=source->Size,old=dest->Capacity;
            if(size>old) {
                constexpr U64 maximum=0x7ffffffffffffffe;
                if(size>maximum) Throw_Vector_Too_Long_RW();
                U64 cap=size|7;
                if(cap>maximum || old>maximum-(old>>1)) cap=maximum;
                else cap=(std::max)(cap,old+(old>>1));
                auto* buffer=static_cast<wchar_t*>(Allocate_Count_Wchars_IY(dest,cap+1));
                dest->Capacity=cap; dest->Size=size; std::memmove(buffer,data,size*2); buffer[size]=0;
                if(old>=8) game_stl::Deallocate_Bytes(dest->Pointer,old*2+2);
                dest->Pointer=buffer;
            } else { dest->Size=size; auto* buffer=const_cast<wchar_t*>(dest->c_str()); std::memmove(buffer,data,size*2); buffer[size]=0; }
        }
    }
    game_stl::Tidy(source);
}
REIMPL_REPLACE(0x1404f3d60,leaf::Assign_Owner_Wide_Name_SO);
std::uint32_t Parse_Goal_Type_SO(void* self,void* cursor) {
    auto* goal=static_cast<GoalType*>(self); bool valid=true;
    for(;;) {
        std::string key,value;
        Xml_Cursor_Get_Name(cursor,&key); Xml_Cursor_Get_Text(cursor,&value);
        U64 accepted=leaf::Parse_Named_Property(foundation::Property_Indexes(),&key,&value,self,foundation::Property_Descriptors(0x140a3f930),*reinterpret_cast<void**>(static_cast<unsigned char*>(foundation::Property_Indexes())+0x210),12,cursor,0);
        if(!(accepted&0xff)) { Debug_Printf("Key-Value pair (%s, %s) is not recognized by AIGoalTypeClass!",key.c_str(),value.c_str()); valid=false; }
        auto done=Xml_Cursor_Next_Sibling(cursor);
        if(done) break;
    }
    if(!valid) return 0;
    const char* warning=nullptr;
    if(goal->Flags==0) warning="Goal(%s) did not define application flags!";
    else if(goal->Mode==-1) warning="Goal(%s) did not define a mode type!";
    else if(goal->Category==-1) warning="Goal(%s) did not define a valid category type!";
    else if(goal->Mode!=2 && goal->Reachability==-1) warning="Goal(%s) did not define a valid reachability type!";
    if(warning) { Debug_Printf(warning,goal->Name.c_str()); return 0; }
    return 1;
}
REIMPL_REPLACE(0x1406b81a0,leaf::Parse_Goal_Type_SO);
void Exercise_Int_Tree_SO() {
    IntTree tree; tree.Size=0;
    auto* head=static_cast<IntTreeNode*>(game_stl::Game_New(0x28)); tree.Head=head;
    head->Left=head; head->Parent=head; head->Right=head; head->Color=1; head->Nil=1;
    for(std::int32_t key=0;key!=3;++key) {
        TreeLocation where{tree.Head->Parent,0,0}; auto* candidate=tree.Head; auto* node=where.Parent;
        if(key!=0) while(!node->Nil) { where.Parent=node; if(node->Key>=key) { candidate=node; where.Left=1; node=node->Left; } else { where.Left=0; node=node->Right; } }
        if(candidate->Nil || candidate->Key>key) {
            if(tree.Size==0x666666666666666) Throw_Vector_Too_Long_RZ();
            auto* value=static_cast<IntTreeNode*>(game_stl::Game_New(0x28)); value->Key=key; value->Value=key==2?4:key;
            value->Left=tree.Head; value->Parent=tree.Head; value->Right=tree.Head; value->Color=0; value->Nil=0;
            Insert_Tree_Node_QI(&tree,&where,value);
        }
    }
    game_stl::Game_Delete(Extract_Tree_Node_LH(&tree,tree.Head->Left),0x28);
    auto* node=tree.Head->Parent;
    while(!node->Nil) { foundation::Erase_Trivial_Tree28(&tree,&tree,node->Right); auto* next=node->Left; game_stl::Game_Delete(node,0x28); node=next; }
    game_stl::Game_Delete(tree.Head,0x28);
}
REIMPL_REPLACE(0x140065ef0,leaf::Exercise_Int_Tree_SO);
bool Is_Telekinesis_Target_SO(void* self,void* source,void* target) {
    auto* a=static_cast<TargetObject*>(source); auto* b=static_cast<TargetObject*>(target);
    if(!self || !a || !b || !b->Type || (b->Flags&0x40) || !b->Type->Targetable) return false;
    if(!Relate_Related_Owner_Pair_Entry(target,a->Owner,0) || !leaf_h::Test_Object_Against_Owner(static_cast<leaf_h::PairFieldsOwner*>(self),target)) return false;
    if(b->Telekinesis==-1) { Debug_Printf("WARNING: %s is being rejected as a target of %s because it does not have the TELEKINESIS_TARGET behavior.\012",b->Type->Name.c_str(),static_cast<AbilityName*>(self)->Name.c_str()); return false; }
    if((a->Hero==1 || b->Hero==1) && !GameObject_Shares_Hero_Clash_OT(source,target)) return false;
    return b->Attached!=nullptr;
}
REIMPL_REPLACE(0x1406fe400,leaf::Is_Telekinesis_Target_SO);
std::uintptr_t Record_Player_Event_Time_SO(void* self,std::uintptr_t pass_rdx,std::uintptr_t pass_r8,std::uintptr_t pass_r9) {
    const auto event=static_cast<std::uint32_t>(pass_r8);
    if(event!=0x11 && event!=0x13) return Clear_Perceptual_Player_RX(self,pass_rdx,pass_r8,pass_r9);
    auto* state=static_cast<PlayerEvent*>(self); if(!state->Player) return 0;
    auto pair=[&]() { auto* manager=static_cast<ChildManager*>(Find_Child_By_Id(engine::modes::Manager_Field<void,0x0>(),0)); return static_cast<PlayerPair*>(event==0x11?Get_Item_470_If_Count_Positive_Entry(manager->Manager):Get_Head_If_Count_Entry(manager->Manager)); };
    auto* players=pair(); std::uint32_t result=static_cast<std::uint32_t>(players->First);
    if(state->Player->Id==players->First) { result=*engine::simulation::Synchronizer_Field<std::uint32_t,0x0>(); if(event==0x11) state->StartA=result; else state->StartB=result; return result; }
    if(!state->Player) return result;
    players=pair(); result=static_cast<std::uint32_t>(players->Second);
    if(state->Player->Id==players->Second) { result=*engine::simulation::Synchronizer_Field<std::uint32_t,0x0>(); if(event==0x11) state->EndA=result; else state->EndB=result; }
    return result;
}
REIMPL_REPLACE(0x14066d490,leaf::Record_Player_Event_Time_SO);
}

#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_pj/leaf_api_pj.hpp"
#include "game/leaf/leaf_sf/leaf_api_sf.hpp"
#include "game/leaf/leaf_km/leaf_api_km.hpp"
#include "game/leaf/leaf_ky/leaf_api_ky.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/gameobject/go_c/go_c.hpp"
#include "game/gameobject/go_d/go_d.hpp"
#include <cmath>
namespace {
struct Plain48 { std::uint32_t Words[12]; };
static_assert(sizeof(Plain48)==48);
static_assert(offsetof(Plain48,Words)==0);
struct String48 { game_stl::String Name; U64 A,B; };
static_assert(sizeof(String48)==48);
static_assert(offsetof(String48,Name)==0);
static_assert(offsetof(String48,A)==32);
static_assert(offsetof(String48,B)==40);
struct Named56 { std::uint32_t A,B,C; unsigned char Pad[4]; game_stl::String Name; U64 Tail; };
static_assert(sizeof(Named56)==56);
static_assert(offsetof(Named56,A)==0);
static_assert(offsetof(Named56,B)==4);
static_assert(offsetof(Named56,C)==8);
static_assert(offsetof(Named56,Name)==16);
static_assert(offsetof(Named56,Tail)==48);
U64 Growth_Checked_SO(U64 capacity,U64 size,U64 maximum) {
    if(capacity>maximum-(capacity>>1)) leaf::Throw_Bad_Array_New_Length_Entry();
    U64 result=(std::max)(size,capacity+(capacity>>1));
    if(result>maximum) leaf::Throw_Bad_Array_New_Length_Entry();
    return result;
}
// Smart-pointer slots: signatures from call sites 140607c1b, 140607cb1/c2,
// 140607cee, 140607d20/d31, 140607d5b: rcx=reference; return unused.
void Reference_Slot_SO(void* ref,unsigned slot) { if(ref) reinterpret_cast<void(*)(void*)>((*static_cast<void***>(ref))[slot])(ref); }
struct ModeOwner { unsigned char Pad[0x28]; void* Manager; unsigned char Gap[8]; void* Interface; };
static_assert(offsetof(ModeOwner,Manager)==0x28);
static_assert(offsetof(ModeOwner,Interface)==0x38);
struct ModeTable { unsigned char Pad[0x30]; void* Table; };
static_assert(offsetof(ModeTable,Table)==0x30);
struct MapNode { MapNode* Next; MapNode* Prev; U64 Key; std::int32_t Value; };
static_assert(offsetof(MapNode,Next)==0);
static_assert(offsetof(MapNode,Prev)==8);
static_assert(offsetof(MapNode,Key)==16);
static_assert(offsetof(MapNode,Value)==24);
struct Bucket { MapNode* First; MapNode* Last; };
static_assert(sizeof(Bucket)==16);
static_assert(offsetof(Bucket,First)==0);
static_assert(offsetof(Bucket,Last)==8);
struct GoalSchedule { unsigned char Pad[0x28]; ModeOwner* Owner; unsigned char Gap[0x148]; std::int32_t Interval; std::uint32_t Position,SubPosition; std::uint8_t Active; unsigned char Gap2[3]; std::int32_t Total,Processed; unsigned char Gap3[0x90]; U64 MapTag; MapNode* Head; U64 MapSize; Bucket* Buckets; U64 BucketEnd,Unused,Mask; };
static_assert(offsetof(GoalSchedule,Owner)==0x28);
static_assert(offsetof(GoalSchedule,Interval)==0x178);
static_assert(offsetof(GoalSchedule,Position)==0x17c);
static_assert(offsetof(GoalSchedule,SubPosition)==0x180);
static_assert(offsetof(GoalSchedule,Active)==0x184);
static_assert(offsetof(GoalSchedule,Total)==0x188);
static_assert(offsetof(GoalSchedule,Processed)==0x18c);
static_assert(offsetof(GoalSchedule,MapTag)==0x220);
static_assert(offsetof(GoalSchedule,Head)==0x228);
static_assert(offsetof(GoalSchedule,Buckets)==0x238);
static_assert(offsetof(GoalSchedule,Mask)==0x250);
struct MapValue { U64 Key; std::int32_t Value; };
static_assert(sizeof(MapValue)==16);
static_assert(offsetof(MapValue,Key)==0);
static_assert(offsetof(MapValue,Value)==8);
struct RetreatType { unsigned char Pad[0x24]; std::uint8_t Retreatable; unsigned char Gap[0xd3]; game_stl::String Name; };
static_assert(offsetof(RetreatType,Retreatable)==0x24);
static_assert(offsetof(RetreatType,Name)==0xf8);
struct RetreatObject { void** Vtable; unsigned char Pad[0x290]; RetreatType* Type; unsigned char Gap[0xa8]; std::int8_t Transport; unsigned char Gap2[0x57]; std::uint8_t Flags; };
static_assert(offsetof(RetreatObject,Vtable)==0);
static_assert(offsetof(RetreatObject,Type)==0x298);
static_assert(offsetof(RetreatObject,Transport)==0x348);
static_assert(offsetof(RetreatObject,Flags)==0x3a0);
struct RetreatList { unsigned char Pad[0x30]; void* VectorVtable; RetreatObject** Data; std::int32_t Count; std::uint32_t Capacity; };
static_assert(offsetof(RetreatList,VectorVtable)==0x30);
static_assert(offsetof(RetreatList,Data)==0x38);
static_assert(offsetof(RetreatList,Count)==0x40);
static_assert(offsetof(RetreatList,Capacity)==0x44);
struct ObjectResults { unsigned char Pad[8]; RetreatObject** Data; std::int32_t Count; };
static_assert(offsetof(ObjectResults,Data)==8);
static_assert(offsetof(ObjectResults,Count)==16);
struct RetreatFlag { unsigned char Pad[0x24]; std::uint8_t Flag; };
static_assert(offsetof(RetreatFlag,Flag)==0x24);
}
namespace leaf {
void* Insert_Plain48_Vector_SO(void* self,void* position,const void* value) {
    auto* v=static_cast<game_stl::Vector<Plain48>*>(self); auto* at=static_cast<Plain48*>(position);
    U64 index=static_cast<U64>(at-v->First),size=v->size();
    if(size==0x555555555555555) Throw_Container_Length_RX();
    U64 cap=Growth_Checked_SO(v->capacity(),size+1,0x555555555555555);
    auto* data=static_cast<Plain48*>(game_stl::Allocate_Bytes(cap*48)); auto* inserted=data+index;
    for(unsigned n=0;n<12;++n) inserted->Words[n]=static_cast<const Plain48*>(value)->Words[n];
    if(at==v->Last) Copy_Records48_PJ(self,v->First,v->Last,data);
    else { reimpl::original<void*(*)(void*,void*,void*,void*)>(0x14014e3f0)(self,v->First,at,data); reimpl::original<void*(*)(void*,void*,void*,void*)>(0x14014e3f0)(self,at,v->Last,inserted+1); }
    if(v->First) game_stl::Deallocate_Bytes(v->First,v->capacity()*48);
    v->First=data; v->Last=data+size+1; v->End=data+cap; return inserted;
}
REIMPL_REPLACE(0x14014db70,leaf::Insert_Plain48_Vector_SO);
void* Insert_String48_Vector_SO(void* self,void* position,void* value) {
    auto* v=static_cast<game_stl::Vector<String48>*>(self); auto* at=static_cast<String48*>(position); auto* src=static_cast<String48*>(value);
    U64 index=static_cast<U64>(at-v->First),size=v->size(); if(size==0x555555555555555) Throw_Container_Length_RX();
    U64 cap=Growth_Checked_SO(v->capacity(),size+1,0x555555555555555);
    auto* data=static_cast<String48*>(game_stl::Allocate_Bytes(cap*48)); auto* inserted=data+index;
    inserted->Name.Pointer=nullptr; inserted->Name.Size=0; inserted->Name.Capacity=0;
    std::memmove(&inserted->Name,&src->Name,32); game_stl::Construct_Empty(&src->Name); inserted->A=src->A; inserted->B=src->B;
    if(at==v->Last) foundation::Move_Type_Directory_Records(v->First,v->Last,data,self);
    else { foundation::Move_Type_Directory_Records(v->First,at,data,self); foundation::Move_Type_Directory_Records(at,v->Last,inserted+1,self); }
    if(v->First) { foundation::Destroy_Type_Directory_Record_Range(v->First,v->Last,self); game_stl::Deallocate_Bytes(v->First,v->capacity()*48); }
    v->First=data; v->Last=data+size+1; v->End=data+cap; return inserted;
}
REIMPL_REPLACE(0x140407250,leaf::Insert_String48_Vector_SO);
void* Insert_Named56_Vector_SO(void* self,void* position,const void* value) {
    auto* v=static_cast<game_stl::Vector<Named56>*>(self); auto* at=static_cast<Named56*>(position); auto* src=static_cast<const Named56*>(value);
    U64 index=static_cast<U64>(at-v->First),size=v->size(); if(size==0x492492492492492) Throw_Container_Length_RX();
    U64 cap=Growth_Checked_SO(v->capacity(),size+1,0x492492492492492);
    auto* data=static_cast<Named56*>(game_stl::Allocate_Bytes(cap*56)); auto* inserted=data+index;
    inserted->A=src->A; inserted->B=src->B; inserted->C=src->C; try {Copy_String_Construct(&inserted->Name,&src->Name);}catch(...){game_stl::Tidy(&inserted->Name);game_stl::Deallocate_Bytes(data,cap*56);throw;} inserted->Tail=src->Tail;
    // The original repeats the low dword after copying the qword.
    reinterpret_cast<std::uint32_t*>(&inserted->Tail)[0]=reinterpret_cast<const std::uint32_t*>(&src->Tail)[0];
    using Move=void*(*)(Named56*,Named56*,Named56*);
    if(at==v->Last) leaf::Move_Name16_Records_IK(v->First,v->Last,data);
    else { leaf::Move_Name16_Records_IK(v->First,at,data); leaf::Move_Name16_Records_IK(at,v->Last,inserted+1); }
    if(v->First) { auto* end=v->Last; for(auto* n=v->First;n!=end;++n) game_stl::Tidy(&n->Name); game_stl::Deallocate_Bytes(v->First,v->capacity()*56); }
    v->First=data; v->Last=data+size+1; v->End=data+cap; return inserted;
}
REIMPL_REPLACE(0x140476860,leaf::Insert_Named56_Vector_SO);
void Assign_Reference_Vector_SO(void* self,void* first,void* last) {
    auto* v=static_cast<game_stl::Vector<void*>*>(self); auto** src=static_cast<void**>(first); auto** end=static_cast<void**>(last); U64 count=static_cast<U64>(end-src),size=v->size();
    auto assign=[](void** out,void** in) { if(out!=in) { Reference_Slot_SO(*out,1); *out=*in; Reference_Slot_SO(*out,0); } };
    if(count<=size) {
        auto** new_end=v->First+count; auto** out=v->First;
        if(src!=end) { for(;src!=end;++src,++out) assign(out,src); }
        auto** old_end=v->Last; for(out=new_end;out!=old_end;++out) { Reference_Slot_SO(*out,1); *out=nullptr; } v->Last=new_end; return;
    }
    if(count>v->capacity()) {
        if(count>0x1fffffffffffffff) Throw_Container_Length_RX(); U64 cap=Growth_SO(v->capacity(),count,0x1fffffffffffffff); size=0;
        if(v->First) { auto** old_end=v->Last; for(auto** out=v->First;out!=old_end;++out) { Reference_Slot_SO(*out,1); *out=nullptr; } game_stl::Free_Storage(v); }
        auto** data=static_cast<void**>(Allocate_Count_Qwords_IY(self,cap)); v->First=data; v->Last=data; v->End=data+cap;
    }
    auto** split=src+size; auto** out=v->First; for(;src!=split;++src,++out) assign(out,src);
    out=v->Last; for(;split!=end;++split,++out) { *out=*split; Reference_Slot_SO(*out,0); } v->Last=out;
}
REIMPL_REPLACE(0x140607b70,leaf::Assign_Reference_Vector_SO);
void Reset_Goal_Schedule_SO(void* self,std::uintptr_t pass_rdx,std::uintptr_t pass_r8,std::uintptr_t pass_r9) {
    auto* state=static_cast<GoalSchedule*>(self); auto* owner=state->Owner; void* table=static_cast<ModeTable*>(owner->Manager)->Table;
    // signature from call site 0x1406ca21a: rcx=interface; incoming rdx/r8/r9 untouched.
    auto* factors=reinterpret_cast<game_stl::Vector<void*>*(*)(void*,std::uintptr_t,std::uintptr_t,std::uintptr_t)>((*static_cast<void***>(owner->Interface))[8])(owner->Interface,pass_rdx,pass_r8,pass_r9);
    void* child=Find_Global_Child_SF(state->Owner); void** vtable=*static_cast<void***>(child);
    // signature from call site 0x1406ca22f: rcx=child, rdx=vtable; eax=mode.
    auto mode=reinterpret_cast<std::uint32_t(*)(void*,void**)>(vtable[28])(child,vtable);
    auto* values=static_cast<game_stl::Vector<U64*>*>(Gated_Vector_Member_KM(table,mode));
    auto factor=static_cast<std::int32_t>(factors->size()); auto count=static_cast<std::uint32_t>(values->size())*static_cast<std::uint32_t>((std::max)(factor,1)); state->Total=static_cast<std::int32_t>(count);
    state->Interval=static_cast<std::int32_t>(std::ceil(static_cast<float>(state->Total)/(static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>())*5.0f)));
    auto* global=::players::Primary_Field<game_stl::Vector<void*>>(); auto unflagged=static_cast<std::int32_t>(global->size())-Count_Flagged62_And_180(global);
    auto limit=static_cast<std::int32_t>(20.0f/static_cast<float>((std::max)(unflagged,1))+0.5f);
    state->Interval=(std::max)(1,(std::min)(state->Interval,limit)); state->Position=0; state->SubPosition=0; state->Active=0; state->Processed=0;
    for(std::uint32_t i=0;static_cast<U64>(i)<values->size();++i) {
        U64 key=*values->First[i]; std::uint32_t seed=(static_cast<std::uint32_t>(key)^0xdeadbeef)&0x7fffffff;
        std::int32_t hash=static_cast<std::int32_t>((seed%0x1f31d)*0x41a7-(seed/0x1f31d)*0xb14); if(hash<0) hash=static_cast<std::int32_t>(static_cast<std::uint32_t>(hash)+0x7fffffff);
        auto& bucket=state->Buckets[static_cast<U64>(hash)&state->Mask]; auto* node=bucket.Last; bool missing=node==state->Head;
        if(!missing) { while(key<node->Key) { if(node==bucket.First) { missing=true; break; } node=node->Prev; } if(!missing && node->Key<key) missing=true; if(!node || node==state->Head) missing=true; }
        if(missing) { MapValue value{key,-1}; unsigned char result[16]; Insert_Qword_Dword_Map_KY(&state->MapTag,result,&value); }
        else if(node->Value==1 || (node->Value<0 && static_cast<std::int32_t>(0u-static_cast<std::uint32_t>(node->Value))<=1)) node->Value=-1;
    }
}
REIMPL_REPLACE(0x1406ca1f0,leaf::Reset_Goal_Schedule_SO);
std::int32_t Collect_Retreatable_Objects_SO(void* self,std::int32_t player) {
    auto* state=static_cast<RetreatList*>(self);
    if(state->Data) {
        if(state->Capacity&0x80000000) {
            auto heap=(*reimpl::at<void*(*)()>(reimpl::Import::KERNEL32_GetProcessHeap))(); (*reimpl::at<int(*)(void*,std::uint32_t,void*)>(reimpl::Import::KERNEL32_HeapFree))(heap,0,state->Data);
        } else game_stl::Game_Delete(state->Data,0);
        state->Capacity&=0x80000000; state->Data=nullptr; state->Count=0;
    }
    float point[3]{}; auto* manager=*engine::modes::Manager_Field<ChildManager*,0x38>();
    auto* objects=static_cast<ObjectResults*>(Filter_Objects_KX(manager->Manager,1,player,-1,point,0.0f,0x7fffffff,-1));
    for(std::int32_t i=0;i<objects->Count;++i) {
        auto* object=objects->Data[i]; if(!object) continue;
        // GameObjectClass slot 2 Get_Behavior: 0x140532d6f/89, rcx=object, edx=kind.
        auto get=reinterpret_cast<void*(*)(void*,std::uint32_t)>(object->Vtable[2]); void* behavior=get(object,1); bool eligible=false;
        bool candidate=false;
        if(object->Transport!=-1) { void* transport=get(object,0x16); auto* flag=transport?static_cast<RetreatFlag*>(Owner_Ext110_Ptr_50_Or_Null(transport)):nullptr; candidate=flag && flag->Flag==1; }
        else candidate=object->Type->Retreatable==1 && !(gameobject::Get_Locomotor_Value_D0_High_Byte(reinterpret_cast<GameObjectClass*>(object))&0xff) && !(object->Flags&0x40);
        if(candidate) {
            auto* go=reinterpret_cast<GameObjectClass*>(object);
            if(gameobject::Count_Hard_Points_Of_Kind(go,0)<=0 || gameobject::Count_Eligible_Hard_Points_Of_Kind(go,0)>=1) {
                eligible=true;
                // signature from call site 0x140532df6: rcx=behavior, al tested, slot 66.
                if(behavior && reinterpret_cast<std::uint8_t(*)(void*)>((*static_cast<void***>(behavior))[66])(behavior)==1) { eligible=false; }
            }
        }
        if(eligible) {
            Debug_Printf("Database_Entry() - Unprocessed sub-object list '%s' in object '%s'.\012",object->Type->Name.c_str());
            auto cap=static_cast<std::int32_t>(state->Capacity<<1)>>1;
            if(state->Count>=cap) Resize_Pointer_Vector_BV(&state->VectorVtable,static_cast<std::uint32_t>(cap+(std::max)(cap/10,10)),0,1);
            state->Data[state->Count]=object; ++state->Count;
        } else Debug_Printf("s'.\012",object->Type->Name.c_str());
    }
    return state->Count;
}
REIMPL_REPLACE(0x140532c80,leaf::Collect_Retreatable_Objects_SO);
}

#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_mt/leaf_api_mt.hpp"
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
#include "game/leaf/leaf_rg/leaf_api_rg.hpp"
#include "game/leaf/leaf_ry/leaf_api_ry.hpp"
#include "game/leaf/leaf_sc/leaf_api_sc.hpp"
namespace {
struct Shared80_SO { unsigned char Data[0x40]; void* Reference; U64 Tail; };
static_assert(sizeof(Shared80_SO)==0x50);
static_assert(offsetof(Shared80_SO,Reference)==0x40);
struct PlayerRef_SO { unsigned char Pad[0x18]; void** Vtable; };
static_assert(offsetof(PlayerRef_SO,Vtable)==0x18);
void Retain_Player_SO(void* p) {
    // signature from call sites 1402916c4/1727/17af/1847: rcx=object+18 only; return ignored, slot 0.
    if(p) { auto* ref=&static_cast<PlayerRef_SO*>(p)->Vtable; reinterpret_cast<void(*)(void*)>((*ref)[0])(ref); }
}
}
namespace leaf {
void* Insert_Shared80_Vector_SO(void* self,void* position,const void* value) {
    auto* v=static_cast<game_stl::Vector<Shared80_SO>*>(self); auto* at=static_cast<Shared80_SO*>(position);
    U64 index=static_cast<U64>(at-v->First),size=v->size(); if(size==0x333333333333333) Throw_Container_Length_RX();
    U64 cap=Growth_Checked_SO(v->capacity(),size+1,0x333333333333333);
    auto* data=static_cast<Shared80_SO*>(game_stl::Allocate_Bytes(cap*80)); auto* inserted=data+index;
    Copy_Shared_Record_RG(inserted,value);
    if(at==v->Last) { auto* end=v->Last; auto* out=data; for(auto* src=v->First;src!=end;++src,++out) Copy_Shared_Record_RG(out,src); }
    else { Copy_Reference_Records_NL(self,v->First,at,data); Copy_Reference_Records_NL(self,at,v->Last,inserted+1); }
    if(v->First) {
        auto* end=v->Last; for(auto* src=v->First;src!=end;++src) {
            // signature from call site 14034801d: rcx=reference, rdx=vtable; return unused; slot 1.
            if(src->Reference) { auto** vt=*static_cast<void***>(src->Reference); reinterpret_cast<void(*)(void*,void**)>(vt[1])(src->Reference,vt); }
        }
        game_stl::Deallocate_Bytes(v->First,v->capacity()*80);
    }
    v->First=data; v->Last=data+size+1; v->End=data+cap; return inserted;
}
REIMPL_REPLACE(0x140347e00,leaf::Insert_Shared80_Vector_SO);
}

namespace {
struct RemoveNode_SO { RemoveNode_SO* Next; RemoveNode_SO* Prev; void* Key; unsigned char Pad[0x18]; void* Owner; };
static_assert(offsetof(RemoveNode_SO,Prev)==8);
static_assert(offsetof(RemoveNode_SO,Key)==0x10);
static_assert(offsetof(RemoveNode_SO,Owner)==0x30);
struct RemoveBucket_SO { RemoveNode_SO* First; RemoveNode_SO* Last; };
static_assert(sizeof(RemoveBucket_SO)==16);
struct RemoveMap_SO { U64 Tag; RemoveNode_SO* Head; U64 Size; RemoveBucket_SO* Buckets; unsigned char Pad[0x10]; U64 Mask; };
static_assert(offsetof(RemoveMap_SO,Head)==8);
static_assert(offsetof(RemoveMap_SO,Buckets)==0x18);
static_assert(offsetof(RemoveMap_SO,Mask)==0x30);
struct RemoveRegistry_SO { void** Vtable; unsigned char Pad[0x38]; RemoveMap_SO* Map; };
static_assert(offsetof(RemoveRegistry_SO,Vtable)==0);
static_assert(offsetof(RemoveRegistry_SO,Map)==0x40);
struct RemoveLink38_SO { unsigned char Pad[0x38]; RemoveRegistry_SO* Registry; };
static_assert(offsetof(RemoveLink38_SO,Registry)==0x38);
struct RemoveLink50_SO { unsigned char Pad[0x50]; RemoveLink38_SO* Link; };
static_assert(offsetof(RemoveLink50_SO,Link)==0x50);
struct RemoveLink28_SO { unsigned char Pad[0x28]; RemoveLink50_SO* Link; };
static_assert(offsetof(RemoveLink28_SO,Link)==0x28);
struct RemoveLink90_SO { unsigned char Pad[0x90]; RemoveLink28_SO* Link; };
static_assert(offsetof(RemoveLink90_SO,Link)==0x90);
struct IndexedGroup_SO { unsigned char Pad[0x10]; game_stl::Vector<std::int32_t> Indices; unsigned char Tail[0x28]; };
static_assert(sizeof(IndexedGroup_SO)==0x50);
static_assert(offsetof(IndexedGroup_SO,Indices)==0x10);
struct IndexedOwner_SO { unsigned char Pad[0x20]; RemoveLink90_SO* Link; unsigned char Gap[0x30]; game_stl::Vector<void*> Values; game_stl::Vector<std::int32_t> Kinds; unsigned char Gap2[0x30]; game_stl::Vector<std::int32_t> Flags; unsigned char Gap3[0x18]; game_stl::Vector<IndexedGroup_SO> Groups; unsigned char Gap4[8]; game_stl::Vector<void*> Objects; game_stl::Vector<std::int32_t> Optional; unsigned char Gap5[0x30]; game_stl::Vector<std::int32_t> Optional2; game_stl::Vector<void*> Optional3; };
static_assert(offsetof(IndexedOwner_SO,Link)==0x20);
static_assert(offsetof(IndexedOwner_SO,Values)==0x58);
static_assert(offsetof(IndexedOwner_SO,Kinds)==0x70);
static_assert(offsetof(IndexedOwner_SO,Flags)==0xb8);
static_assert(offsetof(IndexedOwner_SO,Groups)==0xe8);
static_assert(offsetof(IndexedOwner_SO,Objects)==0x108);
static_assert(offsetof(IndexedOwner_SO,Optional)==0x120);
static_assert(offsetof(IndexedOwner_SO,Optional2)==0x168);
static_assert(offsetof(IndexedOwner_SO,Optional3)==0x180);
template<class T> void Erase_Indexed_SO(game_stl::Vector<T>& v,std::int32_t i) { auto* at=v.First+i; std::memmove(at,at+1,static_cast<std::size_t>(reinterpret_cast<char*>(v.Last)-reinterpret_cast<char*>(at+1))); --v.Last; }
}
namespace leaf {
void Remove_Indexed_Object_SO(void* self,void* object) {
    if(!object) return; auto* state=static_cast<IndexedOwner_SO*>(self); auto* registry=state->Link->Link->Link->Link->Registry; auto* map=registry->Map;
    U64 hash=Get_Obfuscated_Id_SC(map,object); auto& bucket=map->Buckets[map->Mask&hash]; auto* node=bucket.Last;
    if(node!=map->Head) { auto* first=bucket.First; while(Compare_Record_Order_RY(map,object,node->Key)) { if(node==first) { node=map->Head; break; } node=node->Prev; } if(node!=map->Head && Compare_Record_Order_RY(map,node->Key,object)) node=map->Head; }
    if(node==registry->Map->Head) {
        // signature from call site 1406c2896: rcx=registry, rdx=object; slot 19, result ignored.
        reinterpret_cast<void(*)(void*,void*)>(registry->Vtable[19])(registry,object);
    } else if(node->Owner==self) node->Owner=nullptr;
    auto count=state->Objects.size(); std::int32_t index=0;
    for(;static_cast<U64>(static_cast<std::uint32_t>(index))<count;++index) if(state->Objects.First[static_cast<std::uint32_t>(index)]==object) break;
    if(static_cast<U64>(static_cast<std::uint32_t>(index))>=count) return;
    Erase_Indexed_SO(state->Objects,index); if(index==-1) return;
    Erase_Indexed_SO(state->Values,index); Erase_Indexed_SO(state->Kinds,index); Erase_Indexed_SO(state->Flags,index);
    if(state->Optional.size()) Erase_Indexed_SO(state->Optional,index);
    if(state->Optional2.size()) Erase_Indexed_SO(state->Optional2,index);
    if(state->Optional3.size()) Erase_Indexed_SO(state->Optional3,index);
    for(std::uint32_t g=0;static_cast<U64>(g)<state->Groups.size();++g) {
        for(std::uint32_t i=0;static_cast<U64>(i)<state->Groups.First[g].Indices.size();++i) {
            auto& v=state->Groups.First[g].Indices; auto n=v.First[i]; if(n>index) --v.First[i]; else if(n==index) { Erase_Indexed_SO(v,static_cast<std::int32_t>(i)); --i; }
        }
    }
}
REIMPL_REPLACE(0x1406c27d0,leaf::Remove_Indexed_Object_SO);
}

#include "game/leaf/leaf_lq/leaf_api_lq.hpp"
#include "game/leaf/leaf_ly/leaf_api_ly.hpp"
#include "game/leaf/leaf_ms/leaf_api_ms.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/leaf/leaf_oy/leaf_api_oy.hpp"
namespace {
struct TerrainMesh_SO { std::uint32_t Primitives; std::int32_t Vertices; unsigned char Pad[0x10]; void* Indices; };
static_assert(offsetof(TerrainMesh_SO,Primitives)==0);
static_assert(offsetof(TerrainMesh_SO,Vertices)==4);
static_assert(offsetof(TerrainMesh_SO,Indices)==0x18);
struct TerrainRenderer_SO { unsigned char Pad[0x38]; void* Indices; unsigned char Gap[0x3c8]; void* Effect; };
static_assert(offsetof(TerrainRenderer_SO,Indices)==0x38);
static_assert(offsetof(TerrainRenderer_SO,Effect)==0x408);
struct TerrainTile_SO { unsigned char Pad[8]; TerrainRenderer_SO* Renderer; unsigned char Gap[4]; std::uint32_t Stride,FVF; unsigned char Gap2[4]; void* Buffer; unsigned char Gap3[8]; std::int32_t X,Y; unsigned char Gap4[8]; TerrainMesh_SO* Mesh; unsigned char Gap5[0x50]; void* Texture; };
static_assert(offsetof(TerrainTile_SO,Renderer)==8);
static_assert(offsetof(TerrainTile_SO,Stride)==0x14);
static_assert(offsetof(TerrainTile_SO,FVF)==0x18);
static_assert(offsetof(TerrainTile_SO,Buffer)==0x20);
static_assert(offsetof(TerrainTile_SO,X)==0x30);
static_assert(offsetof(TerrainTile_SO,Y)==0x34);
static_assert(offsetof(TerrainTile_SO,Mesh)==0x40);
static_assert(offsetof(TerrainTile_SO,Texture)==0x98);
struct RenderStats_SO { float Vertices,Draws; unsigned char Pad[0x28]; };
static_assert(sizeof(RenderStats_SO)==48);
static_assert(offsetof(RenderStats_SO,Vertices)==0);
static_assert(offsetof(RenderStats_SO,Draws)==4);
}
namespace leaf {
void Draw_Terrain_Tile_SO(void* self) {
    engine::graphics::Draw_Baked_Terrain_Patch(self);
}

}

#include "game/leaf/leaf_sk/leaf_api_sk.hpp"
#include "game/leaf/leaf_n/leaf_api_n.hpp"
#include "game/leaf/leaf_im/leaf_api_im.hpp"
#include "game/leaf/leaf_jg/leaf_api_jg.hpp"
namespace {
struct SplineEntry_SO { float X,Y,Z,NX,NY,A,B; };
static_assert(sizeof(SplineEntry_SO)==28);
static_assert(offsetof(SplineEntry_SO,X)==0);
static_assert(offsetof(SplineEntry_SO,Y)==4);
static_assert(offsetof(SplineEntry_SO,Z)==8);
static_assert(offsetof(SplineEntry_SO,NX)==12);
static_assert(offsetof(SplineEntry_SO,NY)==16);
struct SplineVertex_SO { float X,Y,Z; std::uint32_t Color; U64 Zero; };
static_assert(sizeof(SplineVertex_SO)==24);
static_assert(offsetof(SplineVertex_SO,X)==0);
static_assert(offsetof(SplineVertex_SO,Y)==4);
static_assert(offsetof(SplineVertex_SO,Z)==8);
static_assert(offsetof(SplineVertex_SO,Color)==12);
static_assert(offsetof(SplineVertex_SO,Zero)==16);
struct SplineDraw_SO { unsigned char Pad[0x20]; unsigned char Spline[0x90]; SplineEntry_SO* First; SplineEntry_SO* Last; unsigned char Gap[0x2c]; std::int32_t Selected; void* Terrain; unsigned char Gap2[4]; std::uint8_t Flags; unsigned char Gap3[3]; float HeightOffset; unsigned char Gap4[0x64]; void* FilledSource; void* IndexSource; std::int32_t FilledCount,IndexCount,LineStart,FilledStart,IndexStart,LineAllocation,FilledAllocation,IndexAllocation; std::uint32_t Triple[3]; unsigned char Gap5[4]; std::int32_t HeightMode; unsigned char Gap6[0x1c]; float* Widths; };
static_assert(offsetof(SplineDraw_SO,Spline)==0x20);
static_assert(offsetof(SplineDraw_SO,First)==0xb0);
static_assert(offsetof(SplineDraw_SO,Last)==0xb8);
static_assert(offsetof(SplineDraw_SO,Selected)==0xec);
static_assert(offsetof(SplineDraw_SO,Terrain)==0xf0);
static_assert(offsetof(SplineDraw_SO,Flags)==0xfc);
static_assert(offsetof(SplineDraw_SO,HeightOffset)==0x100);
static_assert(offsetof(SplineDraw_SO,FilledSource)==0x168);
static_assert(offsetof(SplineDraw_SO,IndexSource)==0x170);
static_assert(offsetof(SplineDraw_SO,FilledCount)==0x178);
static_assert(offsetof(SplineDraw_SO,IndexCount)==0x17c);
static_assert(offsetof(SplineDraw_SO,LineStart)==0x180);
static_assert(offsetof(SplineDraw_SO,FilledStart)==0x184);
static_assert(offsetof(SplineDraw_SO,IndexStart)==0x188);
static_assert(offsetof(SplineDraw_SO,LineAllocation)==0x18c);
static_assert(offsetof(SplineDraw_SO,FilledAllocation)==0x190);
static_assert(offsetof(SplineDraw_SO,IndexAllocation)==0x194);
static_assert(offsetof(SplineDraw_SO,Triple)==0x198);
static_assert(offsetof(SplineDraw_SO,HeightMode)==0x1a8);
static_assert(offsetof(SplineDraw_SO,Widths)==0x1c8);
float Spline_Height_SO(SplineDraw_SO* s,float x,float y) {
    if(s->HeightMode==0) return ::tiny::Get_Float_Field<0x200>(s->Terrain)+1.0f;
    if(s->HeightMode==1 || s->HeightMode==2) { const bool offset=s->HeightMode==2; float position[4]; leaf::Sample_Terrain_SK(s->Terrain,x,y,position,nullptr); return offset?position[2]+s->HeightOffset:position[2]; }
    return 0;
}
void Read_Spline_Entry_SO(SplineDraw_SO* s,SplineEntry_SO* global,std::int32_t i) { SplineEntry_SO out; auto* source=reimpl::original<SplineEntry_SO*(*)(void*,SplineEntry_SO*,std::int32_t)>(0x1402308d0)(s->Spline,&out,i); *global=*source; }
void Write_Spline_Vertex_SO(SplineVertex_SO* v,float x,float y,float z,std::uint32_t color) { v->X=x; v->Y=y; v->Z=z; v->Color=color; v->Zero=0; }
void Fill_Spline_Lines_SO(SplineDraw_SO* s,SplineVertex_SO* vertices,std::int32_t offset,std::int32_t count,std::uintptr_t global_address) {
    auto* a=reimpl::at<SplineEntry_SO>(global_address); auto* b=reimpl::at<SplineEntry_SO>(global_address+0x20);
    for(std::int32_t i=0;i<count;++i) {
        Read_Spline_Entry_SO(s,a,i); float slope=-(a->NX/a->NY), length=std::sqrt(slope*slope+1.0f), direction=1.0f;
        if(length>0) { direction=1.0f/length; slope=direction*slope; }
        float half=s->Widths[i]*0.5f,dy=half*slope,dx=half*direction; if(!(a->NY>=0)) { dx=-dx; dy=-dy; } a->Z=0;
        float z=Spline_Height_SO(s,a->X+dx,a->Y+dy); Write_Spline_Vertex_SO(vertices+offset++,a->X+dx,a->Y+dy,z+a->Z,0xffff0000);
        z=Spline_Height_SO(s,a->X,a->Y); Write_Spline_Vertex_SO(vertices+offset++,a->X,a->Y,z+a->Z,0xffff0000);
        z=Spline_Height_SO(s,a->X,a->Y); Write_Spline_Vertex_SO(vertices+offset++,a->X,a->Y,z+a->Z,0xff0000ff);
        z=Spline_Height_SO(s,a->X-dx,a->Y-dy); Write_Spline_Vertex_SO(vertices+offset++,a->X-dx,a->Y-dy,z+a->Z,0xff0000ff);
    }
    for(std::int32_t i=0;i<count-1;++i) {
        Read_Spline_Entry_SO(s,a,i); Read_Spline_Entry_SO(s,b,i+1); a->Z=Spline_Height_SO(s,a->X,a->Y); b->Z=Spline_Height_SO(s,b->X,b->Y);
        Write_Spline_Vertex_SO(vertices+offset++,a->X,a->Y,a->Z,0xff00ff00); Write_Spline_Vertex_SO(vertices+offset++,b->X,b->Y,b->Z,0xff00ff00);
    }
}
}
namespace leaf {
void Fill_Spline_Draw_Buffers_SO(void* self,std::uintptr_t,const std::uint32_t* triple) {
    engine::graphics::Fill_Terrain_Spline(self,static_cast<int>(triple[0]),static_cast<int>(triple[1]),static_cast<int>(triple[2]),engine::graphics::Terrain_Spline_Surface_Only()!=0);
}
REIMPL_REPLACE(0x140155220,leaf::Fill_Spline_Draw_Buffers_SO);
std::uint8_t Draw_Spline_Lines_SO(void* self) {
    if((*reimpl::at<std::uint32_t(*)()>(reimpl::Import::KERNEL32_GetCurrentThreadId))()==*engine::threading::Main_Id_Field<std::uint32_t>() && *engine::graphics::Render_Pass_Active_Field<std::uint8_t>()) return 0;
    auto* s=static_cast<SplineDraw_SO*>(self); auto count=static_cast<std::int32_t>(s->Last-s->First); U64 output;
    Add_Int_To_Indexed_Entry_And_Lock(static_cast<std::int32_t>(static_cast<std::uint32_t>(count)*6-2),&output);
    Fill_Spline_Lines_SO(s,reinterpret_cast<SplineVertex_SO*>(output),0,count,0x140a62788);
    reimpl::original<void(*)(std::int32_t,void*,std::uint8_t,std::uint8_t)>(0x14013d400)(0,nullptr,0,0);
    return Bump_Slot_B_Then_Tail_14017fc70(3,0,0,0);
}
REIMPL_REPLACE(0x1401578e0,leaf::Draw_Spline_Lines_SO);
}

#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include "game/leaf/leaf_oq/leaf_api_oq.hpp"
#include <xmmintrin.h>
namespace {
struct Placement_SO { unsigned char Pad[0xa4]; float X,Y,Z,TargetX,TargetY,TargetZ; unsigned char Gap; std::uint8_t Active; };
static_assert(offsetof(Placement_SO,X)==0xa4);
static_assert(offsetof(Placement_SO,Y)==0xa8);
static_assert(offsetof(Placement_SO,Z)==0xac);
static_assert(offsetof(Placement_SO,TargetX)==0xb0);
static_assert(offsetof(Placement_SO,TargetY)==0xb4);
static_assert(offsetof(Placement_SO,TargetZ)==0xb8);
static_assert(offsetof(Placement_SO,Active)==0xbd);
struct DragObject_SO { void** Vtable; unsigned char Pad[0x78]; float Z; unsigned char Gap[0x8c]; Placement_SO* Placement; };
static_assert(offsetof(DragObject_SO,Vtable)==0);
static_assert(offsetof(DragObject_SO,Z)==0x80);
static_assert(offsetof(DragObject_SO,Placement)==0x110);
struct DragNode_SO { U64 Prev; DragNode_SO* Next; U64 Tag; void* Member; };
static_assert(offsetof(DragNode_SO,Next)==8);
static_assert(offsetof(DragNode_SO,Member)==0x18);
struct DragSelection_SO { U64 Tag; DragNode_SO Sentinel; unsigned char Pad[8]; std::int32_t Count; };
static_assert(offsetof(DragSelection_SO,Sentinel)==8);
static_assert(offsetof(DragSelection_SO,Count)==0x30);
struct DragPair_SO { void* First; void* Second; };
static_assert(offsetof(DragPair_SO,First)==0);
static_assert(offsetof(DragPair_SO,Second)==8);
struct DragTree_SO { DragTree_SO* Left; DragTree_SO* Parent; DragTree_SO* Right; std::uint8_t Color,Nil; unsigned char Pad[6]; DragObject_SO* Key; DragPair_SO* Value; };
static_assert(offsetof(DragTree_SO,Left)==0);
static_assert(offsetof(DragTree_SO,Parent)==8);
static_assert(offsetof(DragTree_SO,Right)==0x10);
static_assert(offsetof(DragTree_SO,Nil)==0x19);
static_assert(offsetof(DragTree_SO,Key)==0x20);
static_assert(offsetof(DragTree_SO,Value)==0x28);
struct DragState_SO { unsigned char Pad[0xfc0]; void* Camera; unsigned char Gap[0x40]; float Width,Height; unsigned char Gap2[0xfe8]; DragTree_SO* Head; unsigned char Gap3[0x699]; std::uint8_t Disabled; };
static_assert(offsetof(DragState_SO,Camera)==0xfc0);
static_assert(offsetof(DragState_SO,Width)==0x1008);
static_assert(offsetof(DragState_SO,Height)==0x100c);
static_assert(offsetof(DragState_SO,Head)==0x1ff8);
static_assert(offsetof(DragState_SO,Disabled)==0x2699);
struct CameraManager_SO { unsigned char Pad[0x90]; void* Camera; };
static_assert(offsetof(CameraManager_SO,Camera)==0x90);
std::int32_t Truncate_Float_SO(float f) { return _mm_cvtt_ss2si(_mm_set_ss(f)); }
}
namespace leaf {
void Place_Dragged_Selection_SO(void* self,void* selection,const void* point) {
    auto* s=static_cast<DragState_SO*>(self); if(s->Disabled) return; auto* list=static_cast<DragSelection_SO*>(selection); auto* node=list->Sentinel.Next;
    auto* mainCamera=(*engine::modes::Manager_Field<CameraManager_SO*,0x38>())->Camera;
    float count=static_cast<float>(list->Count),grid=std::ceil(std::sqrt(count)),screen[2]{}; Project_World_Point_BW(mainCamera,point,&screen[0],&screen[1],nullptr);
    screen[0]*=s->Width; screen[1]*=s->Height; float origin[4],direction[4]; Camera_Pixel_Ray_RY(s->Camera,Truncate_Float_SO(screen[0]),Truncate_Float_SO(screen[1]),origin,direction);
    origin[0]-=(grid<count?grid:count)*30.0f/2.0f; float left=origin[0]; std::int32_t column=0;
    for(;node!=&list->Sentinel;node=node->Next) {
        auto* object=node->Member?reinterpret_cast<DragObject_SO*>(static_cast<char*>(node->Member)-0x18):nullptr;
        auto* head=s->Head; auto* found=head; auto* cursor=head->Parent;
        while(!cursor->Nil) { if(reinterpret_cast<std::uintptr_t>(cursor->Key)>=reinterpret_cast<std::uintptr_t>(object)) { found=cursor; cursor=cursor->Left; } else cursor=cursor->Right; }
        if(found->Nil || reinterpret_cast<std::uintptr_t>(object)<reinterpret_cast<std::uintptr_t>(found->Key) || found==head || !found->Value) continue;
        auto* pair=found->Value; Project_World_Point_BW(s->Camera,origin,&screen[0],&screen[1],nullptr); screen[0]*=s->Width; screen[1]*=s->Height;
        // GameObjectClass slot 2 Get_Behavior, kind 22; signature from call site 140306f31.
        void* behavior=reinterpret_cast<void*(*)(void*,std::uint32_t)>(object->Vtable[2])(object,22); if(!behavior) continue;
        float z=object->Z,rayOrigin[4],rayDirection[4]; Camera_Pixel_Ray_RY(mainCamera,Truncate_Float_SO(screen[0]),Truncate_Float_SO(screen[1]-s->Height*0.048f),rayOrigin,rayDirection);
        float endX=rayOrigin[0]+rayDirection[0]*10000.0f,endY=rayOrigin[1]+rayDirection[1]*10000.0f,endZ=rayOrigin[2]+rayDirection[2]*10000.0f;
        float y=((endY-rayOrigin[1])/(endZ-rayOrigin[2]))*(z-rayOrigin[2])+rayOrigin[1]; float x=((endX-rayOrigin[0])/(endZ-rayOrigin[2]))*(z-rayOrigin[2])+rayOrigin[0];
        auto* placement=object->Placement; placement->Z=z; placement->Y=y; placement->X=x;
        if(!leaf_en::Selection_Pair_Distance_Above_Limit(behavior) || object->Placement->Active) {
            if(pair->First) { Set_Component_Position_OQ(pair->First,screen,nullptr,1);
                // signature from call site 140307080: rcx=GUI, dl=1, r8d=r9d=0; slot 34.
                reinterpret_cast<void(*)(void*,std::uint8_t,std::uint32_t,std::uint32_t)>((*static_cast<void***>(pair->First))[34])(pair->First,1,0,0);
            }
            if(pair->Second) Set_Component_Position_OQ(pair->Second,screen,nullptr,1);
            object->Placement->Active=1; placement=object->Placement; placement->TargetX=x; placement->TargetY=y; placement->TargetZ=z;
        }
        origin[0]+=30; ++column; if(column>=Truncate_Float_SO(grid)) { column=0; origin[1]-=30; origin[0]=left; }
    }
}
REIMPL_REPLACE(0x140306d00,leaf::Place_Dragged_Selection_SO);
}

#include "game/leaf/leaf_gf/leaf_api_gf.hpp"
#include "game/leaf/leaf_cg/leaf_api_cg.hpp"
namespace {
struct PowerType_SO { unsigned char Pad[0xf8]; game_stl::String Name; unsigned char Gap[8]; game_stl::String PowerName; };
static_assert(offsetof(PowerType_SO,Name)==0xf8);
static_assert(offsetof(PowerType_SO,PowerName)==0x120);
struct PowerObject_SO { unsigned char Pad[0x298]; PowerType_SO* Type; };
static_assert(offsetof(PowerObject_SO,Type)==0x298);
struct PowerPlayer_SO { unsigned char Pad[0x28]; game_stl::WString Name; unsigned char Gap[4]; std::uint32_t Id; };
static_assert(offsetof(PowerPlayer_SO,Name)==0x28);
static_assert(offsetof(PowerPlayer_SO,Id)==0x4c);
struct PowerContext_SO { unsigned char Bytes[32]; };
static_assert(sizeof(PowerContext_SO)==32);
struct PowerNode_SO { PowerNode_SO* Next; PowerNode_SO* Prev; std::uint8_t Enabled; unsigned char Pad[3]; std::int32_t Ticks; std::uint32_t Crc; unsigned char Gap[4]; PowerContext_SO Context; };
static_assert(sizeof(PowerNode_SO)==64);
static_assert(offsetof(PowerNode_SO,Next)==0);
static_assert(offsetof(PowerNode_SO,Prev)==8);
static_assert(offsetof(PowerNode_SO,Enabled)==0x10);
static_assert(offsetof(PowerNode_SO,Ticks)==0x14);
static_assert(offsetof(PowerNode_SO,Crc)==0x18);
static_assert(offsetof(PowerNode_SO,Context)==0x20);
struct PowerTable_SO { unsigned char Pad[0x198]; PowerNode_SO* Head; U64 Count; };
static_assert(offsetof(PowerTable_SO,Head)==0x198);
static_assert(offsetof(PowerTable_SO,Count)==0x1a0);
}
namespace leaf {
bool Activate_Base_Power_SO(void* self,void* object,std::uintptr_t pass_r8,std::uintptr_t pass_r9) {
    // signature from call site 1406efb11: rcx=self, incoming rdx/r8/r9 untouched; AL tested; slot 5.
    if(!reinterpret_cast<bool(*)(void*,void*,std::uintptr_t,std::uintptr_t)>((*static_cast<void***>(self))[5])(self,object,pass_r8,pass_r9)) return false;
    void* manager=*engine::modes::Manager_Field<void*,0x38>(); if(!manager) return false;
    // signature from call site 1406efb37: only rcx=manager defined since last call; slot 30, AL tested.
    if(!reinterpret_cast<bool(*)(void*)>((*static_cast<void***>(manager))[30])(manager)) return false;
    auto* players=::players::Primary_Field<game_stl::Vector<void*>>(); bool changed=false;
    for(std::int32_t i=0;i<static_cast<std::int32_t>(players->size());++i) {
        auto* player=static_cast<PowerPlayer_SO*>(collision::Find_Owner_By_Index(players,i));
        if(!player || !Child_Id_Lookup_Then_Flag_Clear(object,player,0)) continue;
        auto** vt=*static_cast<void***>(manager);
        // signature from call site 1406efbeb: rcx=manager, edx=player ID, r8=vtable; slot 68, RAX pointer used.
        auto* table=reinterpret_cast<PowerTable_SO*(*)(void*,std::uint32_t,void**)>(vt[68])(manager,player->Id,vt); if(!table) continue;
        auto* source=&static_cast<PowerObject_SO*>(object)->Type->PowerName; game_stl::String name;
        if(source->Size<16) { std::memmove(&name,source->c_str(),16); name.Size=source->Size; name.Capacity=15; }
        else { U64 capacity=(std::min)(source->Size|15,0x7fffffffffffffffull); name.Pointer=static_cast<char*>(game_stl::Allocate_Bytes(capacity+1)); std::memmove(name.Pointer,source->c_str(),static_cast<std::size_t>(source->Size+1)); name.Size=source->Size; name.Capacity=capacity; }
        PowerContext_SO temporary; void* context=Init_Object_Key_From_Name(self,&temporary,object,0); PowerContext_SO local;
        // Both duration loads are .rdata 0x140891814 = -1.0f; no clock/RNG branch is taken.
        Copy_Object_Key_Record_Entry(&local,context);
        const char* text=name.c_str(); std::uint32_t crc=text?crc32_bytes_Entry(text,static_cast<std::uint32_t>(std::strlen(text)),0):0;
        auto* head=table->Head; if(table->Count==0x3ffffffffffffff) reimpl::original<void(*)(const char*)>(0x1407408dc)(reimpl::at<const char>(0x1408182b0));
        auto* node=static_cast<PowerNode_SO*>(game_stl::Game_New(64)); node->Enabled=1; node->Ticks=-1; node->Crc=crc; Copy_Object_Key_Record_Entry(&node->Context,&local);
        ++table->Count; auto* previous=head->Prev; node->Prev=previous; node->Next=head; head->Prev=node; previous->Next=node;
        Clear_Object_Key_Record(&local); changed=true; Clear_Object_Key_Record(&temporary); game_stl::Tidy(&name);
        Debug_Printf("Base Power ENABLED for player %S by object %s\012",player->Name.c_str(),static_cast<PowerObject_SO*>(object)->Type->Name.c_str());
    }
    if(changed) Apply_Effect_To_Two_Objects_CG(self,object,reinterpret_cast<void*>(pass_r8)); return true;
}
REIMPL_REPLACE(0x1406efaf0,leaf::Activate_Base_Power_SO);
}

#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_gg/leaf_api_gg.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_rv/leaf_api_rv.hpp"
namespace {
struct SwapObject_SO { void** Vtable; unsigned char Pad[0x48]; std::uint32_t Id; unsigned char Gap[0x25c]; SwapObject_SO* Parent; unsigned char Gap2[0x7e]; std::int8_t ContainerFlag,MemberFlag; };
static_assert(offsetof(SwapObject_SO,Vtable)==0);
static_assert(offsetof(SwapObject_SO,Id)==0x50);
static_assert(offsetof(SwapObject_SO,Parent)==0x2b0);
static_assert(offsetof(SwapObject_SO,ContainerFlag)==0x336);
static_assert(offsetof(SwapObject_SO,MemberFlag)==0x337);
struct SwapWidget_SO { void** Vtable; unsigned char Pad[0xa0]; std::uint32_t Id; };
static_assert(offsetof(SwapWidget_SO,Vtable)==0);
static_assert(offsetof(SwapWidget_SO,Id)==0xa8);
struct SwapState_SO { unsigned char Pad[0x2150]; SwapObject_SO* Object; unsigned char Gap[0x980]; std::uint32_t Pending; };
static_assert(offsetof(SwapState_SO,Object)==0x2150);
static_assert(offsetof(SwapState_SO,Pending)==0x2ad8);
struct SwapRecord_SO { unsigned char Pad[0x1820]; game_stl::String Name; };
static_assert(offsetof(SwapRecord_SO,Name)==0x1820);
void* Widget_Value_SO(void* widget,std::int32_t slot) { return reinterpret_cast<void*>(reimpl::original<U64(*)(void*,std::int32_t)>(0x14034c770)(widget,slot)); }
void Post_Fleet_Event_SO(SwapState_SO* state,SwapObject_SO* target,std::uint32_t destination,std::int32_t kind) {
    void* memory=game_stl::Game_New(0x68); void* message=memory?leaf::Construct_FleetManagementEvent_Entry(memory):nullptr;
    leaf::Set_Object_Reference_Ids(message,state->Object->Id,destination,target->Id,kind,0,0x3fffff,0x3fffff); leaf::Add_Outgoing_Event_SL(events::Outgoing_Field<void>(),message);
}
void Post_Marker_Event_SO(SwapObject_SO* object,std::int32_t category) {
    void* memory=game_stl::Game_New(0x50); void* message=memory?leaf::Construct_SetMarkerID_Event(memory):nullptr;
    leaf::Set_Dword_Pair_RV(message,object->Id,static_cast<std::uint32_t>(category)); leaf::Add_Outgoing_Event_SL(events::Outgoing_Field<void>(),message);
}
void Set_Widget_Name_SO(SwapState_SO* state,SwapWidget_SO* widget,SwapObject_SO* object) {
    auto* record=static_cast<SwapRecord_SO*>(leaf::Tail_To_1403973b0_If_Nonnull(state,object)); game_stl::String name; leaf::Copy_String_Construct(&name,&record->Name);
    // signature from call sites 1403dcdbf/1403dce9e: rcx=widget, rdx=text, r8d=0; slot 20, result ignored.
    reinterpret_cast<void(*)(void*,const char*,std::uint32_t)>(widget->Vtable[20])(widget,name.c_str(),0); game_stl::Tidy(&name);
}
}
namespace leaf {
void Swap_Fleet_Widgets_SO(void* self,void* first,void* second) {
    if(first==second) return; auto* a=static_cast<SwapWidget_SO*>(first); auto* b=static_cast<SwapWidget_SO*>(second); auto* state=static_cast<SwapState_SO*>(self);
    if(b->Id-0x2dfu<=0x20u) return; auto* oldObject=static_cast<SwapObject_SO*>(Widget_Value_SO(a,0)); auto* newObject=static_cast<SwapObject_SO*>(Widget_Value_SO(b,0)); if(!newObject) return;
    if(b->Id-0x2cbu<=0x13u) {
        auto category=*static_cast<std::int32_t*>(Widget_Value_SO(a,1)); reimpl::original<void(*)(void*,const void*,std::int32_t)>(0x1403df840)(state,newObject,category);
        // GameObjectClass slot 2 Get_Behavior, kind 3; signature from call site 1403dcad3.
        auto* object=state->Object; void* behavior=reinterpret_cast<void*(*)(void*,std::uint32_t)>(object->Vtable[2])(object,3);
        auto score=Count_Entries_Without_Flag2_Entry(behavior,state->Object);
        if(score<*engine::config::Game_Constants_Field<std::int32_t,0x10c8>()) {
            auto* target=static_cast<SwapObject_SO*>(Widget_Value_SO(b,0));
            if(target && target->MemberFlag!=-1) { auto* parent=target->Parent; if(parent && parent->ContainerFlag!=-1) { Post_Fleet_Event_SO(state,target,parent->Id,2); Post_Fleet_Event_SO(state,target,0x3fffff,5); } }
        }
        if(oldObject) { auto* target=static_cast<SwapObject_SO*>(Widget_Value_SO(a,0)); if(target && target->MemberFlag!=-1) { Post_Fleet_Event_SO(state,target,state->Object->Id,4); Post_Fleet_Event_SO(state,target,0x3fffff,0); Post_Marker_Event_SO(target,-1); } }
        state->Pending=0;
    } else {
        Set_Pointer_Slot_RX(a,newObject,0); Set_Pointer_Slot_RX(b,oldObject,0);
        if(!oldObject) {
            // signature from call site 1403dcd6d: rcx=widget, dl=1; slot 16; result ignored.
            reinterpret_cast<void(*)(void*,std::uint8_t)>(b->Vtable[16])(b,1);
            // signature from call site 1403dcd7e: rcx=widget, edx=r8d=0; slot 20.
            reinterpret_cast<void(*)(void*,const char*,std::uint32_t)>(b->Vtable[20])(b,nullptr,0);
        } else { Set_Widget_Name_SO(state,b,oldObject); auto category=*static_cast<std::int32_t*>(Widget_Value_SO(b,1)); reimpl::original<void(*)(void*,const void*,std::int32_t)>(0x1403df840)(state,oldObject,category); }
        auto category=*static_cast<std::int32_t*>(Widget_Value_SO(a,1)); Post_Marker_Event_SO(newObject,category); Set_Widget_Name_SO(state,a,newObject);
        // signature from call site 1403dcee5: rcx=widget, edx=0; slot 16, result ignored.
        reinterpret_cast<void(*)(void*,std::uint32_t)>(a->Vtable[16])(a,0);
    }
}
REIMPL_REPLACE(0x1403dca30,leaf::Swap_Fleet_Widgets_SO);
}

#include "game/leaf/leaf_cn/leaf_api_cn.hpp"
#include "game/leaf/leaf_cu/leaf_api_cu.hpp"
#include "game/leaf/leaf_qx/leaf_api_qx.hpp"
#include "game/leaf/leaf_ri/leaf_api_ri.hpp"
namespace {
struct PickVec_SO { float X,Y,Z; };
static_assert(sizeof(PickVec_SO)==12);
struct PickRay_SO { PickVec_SO Origin,End,Delta,Normal; float SquaredLength,Length; };
static_assert(sizeof(PickRay_SO)==56);
static_assert(offsetof(PickRay_SO,Origin)==0);
static_assert(offsetof(PickRay_SO,End)==12);
static_assert(offsetof(PickRay_SO,Delta)==24);
static_assert(offsetof(PickRay_SO,Normal)==36);
static_assert(offsetof(PickRay_SO,SquaredLength)==48);
static_assert(offsetof(PickRay_SO,Length)==52);
struct PickHit_SO { std::uint8_t PositionFlag,Flag; unsigned char Pad[2]; float Fraction; std::uint32_t Value; PickVec_SO Normal,Position; std::uint32_t Tail; };
static_assert(sizeof(PickHit_SO)==40);
static_assert(offsetof(PickHit_SO,PositionFlag)==0);
static_assert(offsetof(PickHit_SO,Flag)==1);
static_assert(offsetof(PickHit_SO,Fraction)==4);
static_assert(offsetof(PickHit_SO,Value)==8);
static_assert(offsetof(PickHit_SO,Normal)==12);
static_assert(offsetof(PickHit_SO,Position)==24);
static_assert(offsetof(PickHit_SO,Tail)==36);
struct PickQuery_SO { PickHit_SO* Hit; void* Model; std::uint8_t Flag; unsigned char Pad[3]; std::int32_t Kind; PickRay_SO Ray; };
static_assert(sizeof(PickQuery_SO)==80);
static_assert(offsetof(PickQuery_SO,Hit)==0);
static_assert(offsetof(PickQuery_SO,Model)==8);
static_assert(offsetof(PickQuery_SO,Flag)==16);
static_assert(offsetof(PickQuery_SO,Kind)==20);
static_assert(offsetof(PickQuery_SO,Ray)==24);
struct PickSphere_SO { PickVec_SO Position; float Radius; };
static_assert(sizeof(PickSphere_SO)==16);
struct PickCameraData_SO { unsigned char Pad[0x34]; float Extent; unsigned char Gap[0xbc]; unsigned char Planes[1]; };
static_assert(offsetof(PickCameraData_SO,Extent)==0x34);
static_assert(offsetof(PickCameraData_SO,Planes)==0xf4);
struct PickCamera_SO { unsigned char Pad[0x40]; PickCameraData_SO* Data; };
static_assert(offsetof(PickCamera_SO,Data)==0x40);
struct PickType_SO { unsigned char Pad[0x4e0]; float Radius; };
static_assert(offsetof(PickType_SO,Radius)==0x4e0);
struct PickAttached_SO { unsigned char Pad[0x2c9]; std::uint8_t Enabled; };
static_assert(offsetof(PickAttached_SO,Enabled)==0x2c9);
struct PickObject_SO { void** Vtable; unsigned char Pad[0xb0]; PickAttached_SO* Attached; unsigned char Gap[0x1d8]; PickType_SO* Type; unsigned char Gap2[0x95]; std::int8_t Attachment; unsigned char Gap3[0x25]; std::int8_t Transport; unsigned char Gap4[0x4b]; std::uint8_t Hidden; };
static_assert(offsetof(PickObject_SO,Vtable)==0);
static_assert(offsetof(PickObject_SO,Attached)==0xb8);
static_assert(offsetof(PickObject_SO,Type)==0x298);
static_assert(offsetof(PickObject_SO,Attachment)==0x335);
static_assert(offsetof(PickObject_SO,Transport)==0x35b);
static_assert(offsetof(PickObject_SO,Hidden)==0x3a7);
struct PickChainNode_SO { U64 Tag; void* Member; U64 Unknown; PickChainNode_SO* Next; };
static_assert(offsetof(PickChainNode_SO,Member)==8);
static_assert(offsetof(PickChainNode_SO,Next)==0x18);
struct PickChain_SO { U64 Tag; PickChainNode_SO* First; };
static_assert(offsetof(PickChain_SO,First)==8);
struct PickObjectManager_SO { unsigned char Pad[0xe0]; PickChain_SO* Chain; };
static_assert(offsetof(PickObjectManager_SO,Chain)==0xe0);
struct PickManager_SO { void** Vtable; unsigned char Pad[0x10]; PickObjectManager_SO* Objects; unsigned char Gap[0x70]; PickCamera_SO* Camera; };
static_assert(offsetof(PickManager_SO,Vtable)==0);
static_assert(offsetof(PickManager_SO,Objects)==0x18);
static_assert(offsetof(PickManager_SO,Camera)==0x90);
struct PickList_SO { U64 Tag; PickObject_SO** Data; std::int32_t Count; };
static_assert(offsetof(PickList_SO,Data)==8);
static_assert(offsetof(PickList_SO,Count)==16);
PickRay_SO Make_Pick_Ray_SO(PickVec_SO origin,PickVec_SO end) {
    PickRay_SO ray; ray.Origin=origin; ray.End=end; ray.Delta={end.X-origin.X,end.Y-origin.Y,end.Z-origin.Z};
    ray.SquaredLength=(ray.Delta.Y*ray.Delta.Y+ray.Delta.X*ray.Delta.X)+ray.Delta.Z*ray.Delta.Z; ray.Length=std::sqrt(ray.SquaredLength); float inverse=1.0f/ray.Length; ray.Normal={ray.Delta.X*inverse,ray.Delta.Y*inverse,ray.Delta.Z*inverse}; return ray;
}
bool Pick_Sphere_SO(PickObject_SO* object,PickRay_SO* ray,PickHit_SO* hit) {
    float radius=object->Type->Radius; if(!(radius>0)) return false; PickVec_SO position; auto* out= ::gameobject::Position_With_Type_Offset<PickVec_SO*, void*>(object,&position); PickSphere_SO sphere{*out,radius}; return leaf::Ray_Sphere_Intersection_CN(ray,&sphere,hit);
}
}
namespace leaf {
void* Pick_Object_At_Point_SO(void*,const float* point,void** output) {
    if(output) *output=nullptr; auto** global=engine::modes::Manager_Field<PickManager_SO*,0x38>(); auto* camera=(*global)->Camera; PickVec_SO origin,direction;
    Camera_Pixel_Ray_RY(camera,Truncate_Float_SO(point[0]),Truncate_Float_SO(point[1]),&origin.X,&direction.X);
    float extent; if(camera->Data) extent=camera->Data->Extent; else { auto bits=static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(output)); std::memcpy(&extent,&bits,4); }
    PickVec_SO end{origin.X+direction.X*extent,origin.Y+direction.Y*extent,origin.Z+direction.Z*extent}; PickRay_SO ray=Make_Pick_Ray_SO(origin,end);
    PickHit_SO hit; hit.PositionFlag=1; hit.Flag=0; hit.Fraction=1; hit.Value=0; hit.Normal={0,0,1}; hit.Position={0,0,0}; hit.Tail=0;
    PickQuery_SO query; query.Hit=&hit; query.Model=nullptr; query.Flag=0; query.Kind=1; query.Ray=Make_Pick_Ray_SO(origin,end);
    PickObject_SO* best=nullptr; void* bestModel=nullptr; float bestZ=-1.0e18f; auto* manager=*global; if(!manager) return nullptr;
    // signature from call site 1400368a1: only rcx=manager defined since sqrt; EAX mode tested; slot 28.
    auto mode=reinterpret_cast<std::uint32_t(*)(void*)>(manager->Vtable[28])(manager); manager=*global;
    if(mode) {
        auto* chain=manager->Objects->Chain; if(!chain) return nullptr; Build_Frustum_Query_Chain_CU(chain,manager->Camera->Data->Planes);
        for(auto* node=chain->First;node;node=node->Next) {
            auto* object=node->Member?reinterpret_cast<PickObject_SO*>(static_cast<char*>(node->Member)-0x28):nullptr; if(object->Hidden) continue;
            bool intersects=static_cast<std::uint8_t>(Intersect_Model_RI(object,&query))!=0; if(!intersects) intersects=Pick_Sphere_SO(object,&ray,&hit);
            if(object->Transport!=-1) {
                // GameObjectClass slot 2 Get_Behavior; signature from call site 1400369b3: edx=41.
                void* behavior=reinterpret_cast<void*(*)(void*,std::uint32_t)>(object->Vtable[2])(object,41); if(!behavior) continue;
                auto* other=static_cast<PickObject_SO*>(gameobject::Tactical_Build_Reference(behavior,object)); if(other) object=other; else { other=static_cast<PickObject_SO*>(gameobject::Tactical_Object_Reference(behavior,object)); if(other) object=other; }
            }
            if(intersects && hit.Position.Z>bestZ) { bestZ=hit.Position.Z; bestModel=query.Model; best=object; }
        }
        if(bestModel && output) { auto** vt=*static_cast<void***>(bestModel);
            // signature from call site 140036a3a: rcx=model, rdx=vtable; slot 6, RAX pointer stored.
            *output=reinterpret_cast<void*(*)(void*,void**)>(vt[6])(bestModel,vt);
        }
        return best;
    }
    // signature from call site 140036a4c: rcx=manager; slot 32, RAX picker pointer tested.
    void* picker=reinterpret_cast<void*(*)(void*)>(manager->Vtable[32])(manager); if(!picker) return nullptr;
    auto width=Read_First_Of_Zeroed_Pair(); float x=point[0]/static_cast<float>(width); auto height=Read_Second_Of_Zeroed_Pair();
    // signature from call site 140036aaf: rcx=picker, xmm1=x, xmm2=y, r9=camera; stack callback/output; slot 11.
    void* token=reinterpret_cast<void*(*)(void*,float,float,void*,void*,void**) >((*static_cast<void***>(picker))[11])(picker,x,point[1]/static_cast<float>(height),(*global)->Camera,reinterpret_cast<void*>(&leaf::Is_Lookup_Object_Enabled_RC),output);
    if(token) { // Pick_Result_Object forwards to slot 10; r8/r9 are volatile after the picker call and are not defined arguments (rule 6).
        void* object=Pick_Result_Object_QX((*global)->Objects,token,0,0); if(object) return object;
    }
    float zero[3]{}; auto* results=static_cast<PickList_SO*>(Filter_Objects_KX((*global)->Objects,3,-1,-1,zero,0.0f,0x7fffffff,-1)); if(!results) return nullptr;
    for(std::int32_t i=0;i<results->Count;++i) { auto* object=results->Data[i]; if(object && object->Attachment!=-1 && object->Attached && !object->Attached->Enabled) continue; if(Pick_Sphere_SO(object,&ray,&hit)) best=object; }
    return best;
}
REIMPL_REPLACE(0x140036600,leaf::Pick_Object_At_Point_SO);
}
