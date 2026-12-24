#include "game/ui/render_pointer_vectors.hpp"
#include "game/leaf/leaf_mt/leaf_api_mt.hpp"
#include "game/leaf/leaf_vd/leaf_api_vd.hpp"
#include "game/foundation/memory.hpp"
#include "game/modes/manager.hpp"
#include "game/events/scheduled_queue.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/render/texture_references.hpp"
#include "game/text/mutable_text.hpp"
#include "game/render/terrain_material.hpp"
#include "game/render/effect_instance_creation.hpp"
#include "game/net/packet_pool.hpp"
// Recovery group ou. Names describe behavior where original names are unknown.
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "leaf_api_ou.hpp"
#include "game/render/ref_count.hpp"
#include "game/render/model_hierarchy.hpp"
#include "game/lua/script/game_interfaces.hpp"
#include "game/foundation/root_class.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/collision/collision_common.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_u/leaf_api_u.hpp"
#include "game/leaf/leaf_y/leaf_api_y.hpp"
#include "game/leaf/leaf_lu/leaf_api_lu.hpp"
#include "game/leaf/leaf_oj/leaf_api_oj.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_bb/leaf_api_bb.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_mp/leaf_api_mp.hpp"
#include "game/leaf/leaf_or/leaf_api_or.hpp"
#include "game/statics/msvc_stl.hpp"
#include <Windows.h>
#include <usp10.h>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace {
#define FIELD(T,F,O) static_assert(offsetof(T,F)==O)
template<class F> F Slot(void* p, std::size_t n) { return (*static_cast<F**>(p))[n]; }
// RefCountClass slots 0/1, implementations 1401f92b0/1401f92c0,
// also used by alD3dDepthBuffer, alD3dEffectInstance and TextureClass.
std::uint32_t Add(void* p) { return Slot<std::uint32_t(*)(void*)>(p,0)(p); }
std::uint32_t Release(void* p) { return Slot<std::uint32_t(*)(void*)>(p,1)(p); }
void Heap_Free(void* p) {
    using Get=HANDLE(WINAPI*)(); using Free=BOOL(WINAPI*)(HANDLE,DWORD,LPVOID);
    auto heap=(*reimpl::at<Get>(reimpl::Import::KERNEL32_GetProcessHeap))();
    (*reimpl::at<Free>(reimpl::Import::KERNEL32_HeapFree))(heap,0,p);
}
void Raw_Free(void* p, std::uint32_t flags) {
    if(flags&0x80000000u) Heap_Free(p);
    else reimpl::call<void>(0x140769c94,p);
}
// DynamicVectorClass layout (the high capacity bit selects the process heap).
template<class T> struct Dynamic { void* Vtable; T* Data; std::int32_t Count; std::uint32_t CapacityFlags; };
FIELD(Dynamic<void*>,Vtable,0); FIELD(Dynamic<void*>,Data,8); FIELD(Dynamic<void*>,Count,0x10); FIELD(Dynamic<void*>,CapacityFlags,0x14);
// TargetingHUDReticleClass: 14002e8d0 identifies the containing vector.
// Its drawable holds a RefCountClass subobject at +40 (140046bd0).
struct Reticle_Drawable { std::uint8_t Pad[0x40]; RefCountClass Reference; };
FIELD(Reticle_Drawable,Reference,0x40);
struct Reticle { void* Target; Reticle_Drawable* Drawable; std::uint8_t Rest[0x10]; };
FIELD(Reticle,Target,0); FIELD(Reticle,Drawable,8); static_assert(sizeof(Reticle)==0x20);
// alTerrain::Mtl stride from 1401388a0; destructor 140138500 declares fields.
struct Material { std::uint8_t Storage[0xb0]; }; static_assert(sizeof(Material)==0xb0);
// Selection record stride from 14029b5c0; destructor 14029aa30.
struct Selection { std::uint8_t Storage[0x58]; }; static_assert(sizeof(Selection)==0x58);
// alModel owner and its type-descriptor chain, as read by 14013c870.
using Type_Node=game::RenderTypeDescriptor;
struct Model_Owner { std::uint8_t Pad0[0xb0]; void* Model; std::uint8_t PadB8[0x238]; std::uint32_t Id; };
FIELD(Model_Owner,Model,0xb0); FIELD(Model_Owner,Id,0x2f0);
// alD3dDepthBuffer: constructor 140198890; render state owner 140193f60.
struct Depth { std::uint8_t Pad0[0x38]; void* Surface; std::uint8_t Pad40[0xc]; std::uint32_t Height; };
FIELD(Depth,Surface,0x38); FIELD(Depth,Height,0x4c);
struct Depth_Owner { std::uint8_t Pad0[0x3f0]; std::uint32_t Size; std::uint8_t Pad3F4[0xc]; Depth* Buffer; };
FIELD(Depth_Owner,Size,0x3f0); FIELD(Depth_Owner,Buffer,0x400);
// alD3dTransitionEffectAlphaFade, RTTI 14081dc78 / 14081dcb8.
struct Fade { void* Vtable; std::uint32_t References; std::uint8_t PadC[4]; void* MemberVtable; void* Link; void* Texture; void* Effect; std::int32_t TextureIndex; float Alpha; std::uint32_t State; };
FIELD(Fade,Vtable,0); FIELD(Fade,References,8); FIELD(Fade,MemberVtable,0x10); FIELD(Fade,Link,0x18); FIELD(Fade,Texture,0x20); FIELD(Fade,Effect,0x28); FIELD(Fade,TextureIndex,0x30); FIELD(Fade,Alpha,0x34); FIELD(Fade,State,0x38);
// Listbox fields read by 1401d01e0; embedded scrollbar constructor elsewhere
// establishes GUIGadgetVScrollbarClass (vtable 140850688).
struct Listbox { std::uint8_t Pad0[0x98]; std::int32_t Visible,Top; std::uint8_t PadA0[0x20]; std::uint8_t Enabled; std::uint8_t PadC1[0x17]; void* Scrollbar; std::uint8_t Updating; std::uint8_t PadE1[0xb7]; std::int32_t Total; };
FIELD(Listbox,Visible,0x98); FIELD(Listbox,Top,0x9c); FIELD(Listbox,Enabled,0xc0); FIELD(Listbox,Scrollbar,0xd8); FIELD(Listbox,Updating,0xe0); FIELD(Listbox,Total,0x198);
// Uniscribe analysis owner (1401d2210); callbacks loaded by 1401d25b0.
struct Text_Analysis { const wchar_t* Text; std::uint32_t Unknown8; std::int32_t Length; HDC DC; std::uint8_t Dirty; std::uint8_t Pad19[7]; SCRIPT_STRING_ANALYSIS Analysis; };
FIELD(Text_Analysis,Text,0); FIELD(Text_Analysis,Length,0xc); FIELD(Text_Analysis,DC,0x10); FIELD(Text_Analysis,Dirty,0x18); FIELD(Text_Analysis,Analysis,0x20);
// KeyedMemberObject's RefCountClass is at +60 (140209540/14023be00).
struct Keyed_Object { std::uint8_t Pad[0x60]; RefCountClass Reference; }; FIELD(Keyed_Object,Reference,0x60);
struct List_Node { List_Node *Next,*Prev; Keyed_Object* Value; };
FIELD(List_Node,Next,0); FIELD(List_Node,Prev,8); FIELD(List_Node,Value,0x10);
struct Queue { std::uint8_t Pad0[0x88]; List_Node* Head; std::uint64_t Count; std::uint8_t Pad98[0x10]; CRITICAL_SECTION Lock; };
FIELD(Queue,Head,0x88); FIELD(Queue,Count,0x90); FIELD(Queue,Lock,0xa8);
struct Group_Vector { void* Vtable; std::uint32_t* Ids; std::int32_t Count; std::uint32_t Capacity; };
FIELD(Group_Vector,Ids,8); FIELD(Group_Vector,Count,0x10); static_assert(sizeof(Group_Vector)==0x18);
struct Player { std::uint8_t Pad0[0x4c]; std::int32_t Id; std::uint8_t Pad50[0x40]; Group_Vector Groups[33]; std::uint32_t Selected,Frame; };
FIELD(Player,Id,0x4c); FIELD(Player,Groups,0x90); FIELD(Player,Selected,0x3a8); FIELD(Player,Frame,0x3ac);
struct Mode { void* Vtable; std::uint8_t Pad8[0x10]; void* Registry; };
FIELD(Mode,Vtable,0); FIELD(Mode,Registry,0x18);
struct Group_Object { std::uint8_t Pad0[0x78]; float X,Y; std::uint8_t Pad80[0x327]; std::uint8_t Excluded; };
FIELD(Group_Object,X,0x78); FIELD(Group_Object,Y,0x7c); FIELD(Group_Object,Excluded,0x3a7);
// EventClass intrusive links (1402c0c70), reference slots 0/1.
struct Event { void* Vtable; std::uint8_t Pad8[8]; Event *Next,*Prev; };
FIELD(Event,Vtable,0); FIELD(Event,Next,0x10); FIELD(Event,Prev,0x18);
struct Event_Owner { std::uint8_t Pad0[0x40]; Event *First,*Last; std::int32_t Count; std::uint8_t Pad54[4]; Dynamic<std::uint32_t> Frames,Times; };
FIELD(Event_Owner,First,0x40); FIELD(Event_Owner,Last,0x48); FIELD(Event_Owner,Count,0x50); FIELD(Event_Owner,Frames,0x58); FIELD(Event_Owner,Times,0x70);
void Append(Dynamic<std::uint32_t>& v,std::uint32_t value) {
    auto cap=static_cast<std::int32_t>(v.CapacityFlags<<1)>>1;
    if(v.Count>=cap) { auto grow=cap/10; if(grow<10) grow=10; foundation::set_dword_vector_capacity(&v,static_cast<std::uint32_t>(cap+grow),0,1); }
    v.Data[v.Count]=value; ++v.Count;
}
// std::sort's 16-byte record: object pointer and two scalar keys (140311380).
struct Sort_Record { std::uint64_t Object,Keys; }; static_assert(sizeof(Sort_Record)==16);
FIELD(Sort_Record,Object,0); FIELD(Sort_Record,Keys,8);
using Compare=std::uintptr_t(*)(const void*,const void*);
void Swap(Sort_Record* a,Sort_Record* b) { auto x=*a; auto y=*b; *b=x; *a=y; }
struct Measure_Object { std::uint8_t Pad0[0x298]; void* Component; }; FIELD(Measure_Object,Component,0x298);
// 0x48-byte record with two game-owned strings; 1404464c0 destroys second first.
struct Named_Record { void* Value; game_stl::String Name,Description; };
FIELD(Named_Record,Name,8); FIELD(Named_Record,Description,0x28); static_assert(sizeof(Named_Record)==0x48);
struct Named_Owner { std::uint8_t Pad0[0x28]; Dynamic<Named_Record*> Records; }; FIELD(Named_Owner,Records,0x28);
struct Object_With_Status { std::uint8_t Pad0[0xb8]; struct Status* State; }; FIELD(Object_With_Status,State,0xb8);
struct Status { std::uint8_t Pad0[0x68]; std::uint64_t Value; }; FIELD(Status,Value,0x68);
// AIGoalSystemClass second unordered map. Nodes store pair(key, RefCount target)
// at +10/+18 and vector of 8-byte flags at +20; 140588870.
struct Flag_Record { std::uint8_t Flag; std::uint8_t Pad[7]; }; static_assert(sizeof(Flag_Record)==8);
struct Goal_Node { Goal_Node *Next,*Prev; std::uint64_t Key; void* Target; Flag_Record *First,*Last; };
FIELD(Goal_Node,Next,0); FIELD(Goal_Node,Prev,8); FIELD(Goal_Node,Key,0x10); FIELD(Goal_Node,Target,0x18); FIELD(Goal_Node,First,0x20); FIELD(Goal_Node,Last,0x28);
struct Bucket { Goal_Node *First,*Last; }; static_assert(sizeof(Bucket)==0x10);
struct Goal_Map { std::uint8_t Pad0[0x190]; Goal_Node* Head; std::uint8_t Pad198[8]; Bucket* Buckets; std::uint8_t Pad1A8[0x10]; std::uint64_t Mask; };
FIELD(Goal_Map,Head,0x190); FIELD(Goal_Map,Buckets,0x1a0); FIELD(Goal_Map,Mask,0x1b8);
#undef FIELD
}

namespace leaf {
std::uintptr_t Tidy_Texture_References_OU(void* self) {
    return engine::graphics::Tidy_Texture_References(self);
}
REIMPL_REPLACE(0x1400471e0,leaf::Tidy_Texture_References_OU);
void Tidy_Targeting_Reticles_OU(void* self) {
    auto* v=static_cast<Dynamic<Reticle>*>(self); if(!v->Data) return;
    if(v->CapacityFlags&0x80000000u) Heap_Free(v->Data);
    else { auto* cookie=reinterpret_cast<std::uint64_t*>(v->Data)-1; auto n=*cookie; auto* end=v->Data+n;
        while(n) { --end; --n; end->Target=nullptr; if(end->Drawable) { Release(&end->Drawable->Reference); end->Drawable=nullptr; } }
        foundation::Deallocate_Sized(cookie,*cookie*0x20+8);
    }
    v->CapacityFlags&=0x80000000u; v->Data=nullptr; v->Count=0;
}
REIMPL_REPLACE(0x1400472a0,leaf::Tidy_Targeting_Reticles_OU);
void Clear_Global_Draw_Text_OU() {
    auto* v=reinterpret_cast<Dynamic<void*>*>(&engine::ui::Point_Label_Vector()); auto* data=v->Data; auto count=v->Count;
    for(std::int32_t i=0;i<count;++i) if(data[i]) {
        // DrawTextClass slot 0, scalar deleting destructor (vtable 140858050).
        auto* item=data[i];Slot<void*(*)(void*,std::uint32_t)>(item,0)(item,1); data=v->Data; count=v->Count;if(i<count && data[i]==item)data[i]=nullptr;
    }
    if(data) { if(v->CapacityFlags&0x80000000u) Heap_Free(v->Data); else reimpl::call<void>(0x140769c94,data);
        v->CapacityFlags&=0x80000000u; v->Data=nullptr; v->Count=0; }
}
REIMPL_REPLACE(0x1400fc9a0,leaf::Clear_Global_Draw_Text_OU);
void* Delete_Terrain_Materials_OU(void* self,std::uint32_t flags) {
 return engine::graphics::Delete_Terrain_Materials(self,flags);
}
REIMPL_REPLACE(0x1401388a0,leaf::Delete_Terrain_Materials_OU);

void Refresh_Listbox_Scrollbar_OU(void* self) {
    auto* s=static_cast<Listbox*>(self); if(!s->Scrollbar || !s->Enabled) return;
    // GUIGadgetVScrollbarClass slots 10/11/12, implementations
    // 1401ed700(bool), 1401eca40(), 1401ec8e0().
    Slot<void(*)(void*,bool)>(s->Scrollbar,10)(s->Scrollbar,true);
    auto* bar=s->Scrollbar;
    Slot<void(*)(void*)>(bar,s->Total>s->Top?11:12)(bar);
    float position=0;
    if(s->Visible && s->Total) { auto span=static_cast<std::int32_t>(static_cast<std::uint32_t>(s->Total)-static_cast<std::uint32_t>(s->Top));
        if(s->Visible>=span) position=1.0f;
        else { position=static_cast<float>(s->Visible)/static_cast<float>(span); if(!(position>0.0f)) position=0.0f; else if(!(position<1.0f)) position=1.0f; }
    }
    const auto previous=s->Updating;s->Updating=1;
    try { leaf::GUIGadgetVScrollbarClass_Set_Position_MT(s->Scrollbar,position); }
    catch(...) {s->Updating=previous;throw;}
    s->Updating=previous;
}
REIMPL_REPLACE(0x1401d01e0,leaf::Refresh_Listbox_Scrollbar_OU);
std::int32_t Analyse_Text_OU(void* self) {
    return engine::text::Analyse(self);
}
std::uint32_t Select_Control_Group_OU(void* self,std::int32_t index) {
    auto* s=static_cast<Player*>(self); auto* mode=*engine::modes::Manager_Field<Mode*,0x38>(); if(!mode) return 0;
    Drain_Player_Object_List_MP(mode->Registry,s->Id); float x=0,y=0; std::int32_t matched=0;
    for(std::int32_t i=0;i<s->Groups[index].Count;++i) {
        auto* m=*engine::modes::Manager_Field<Mode*,0x38>();
        auto* o=static_cast<Group_Object*>(collision::Find_Object_By_Id(m->Registry,s->Groups[index].Ids[i]));
        if(o && !o->Excluded) { m=*engine::modes::Manager_Field<Mode*,0x38>(); Register_Object_And_Children_OR(m->Registry,o,s->Id); x+=o->X; y+=o->Y; ++matched; }
    }
    if(Current_Pointer(::players::Primary_Field<void>())==self && s->Selected==static_cast<std::uint32_t>(index) && matched>0 &&
       static_cast<std::int32_t>(*engine::simulation::Synchronizer_Field<std::uint32_t,0x0>()-s->Frame)<*engine::simulation::Synchronizer_Field<std::int32_t,0x20>()) {
        // GameModeClass slot 61: Land/Space 1403b8190 -> +330, Galactic 14017d070 -> null.
        float point[2]={x/static_cast<float>(matched),y/static_cast<float>(matched)};
        auto* camera=Slot<void*(*)(void*)>(mode,61)(mode);
        if(camera) reimpl::original<void(*)(void*,const float*)>(0x1402d03d0)(camera,point);
    }
    s->Selected=static_cast<std::uint32_t>(index); s->Frame=*engine::simulation::Synchronizer_Field<std::uint32_t,0x0>(); return s->Frame;
}
REIMPL_REPLACE(0x140287ce0,leaf::Select_Control_Group_OU);
void* Delete_Selection_Records_OU(void* self,std::uint32_t flags) {
    if(!(flags&2)) { Destroy_Selection_Record_LU(self); if(flags&1) game_stl::Game_Delete(self,0x58); return self; }
    auto* cookie=static_cast<std::uint64_t*>(self)-1; auto n=*cookie; auto* end=static_cast<Selection*>(self)+n;
    while(n) { --end; --n; Destroy_Selection_Record_LU(end); }
    if(flags&1) foundation::Deallocate_Sized(cookie,*cookie*0x58+8); return cookie;
}
REIMPL_REPLACE(0x14029b5c0,leaf::Delete_Selection_Records_OU);
void Append_Replay_Event_OU(void* self,void* event) {
    events::Record_Event(self,event);
}
// Registration lives in events/scheduled_queue.cpp.
std::uintptr_t Sort_Three_Records_OU(void* first,void* middle,void* last,Compare compare) {
    auto* a=static_cast<Sort_Record*>(first); auto* b=static_cast<Sort_Record*>(middle); auto* c=static_cast<Sort_Record*>(last);
    auto result=compare(b,a); if(static_cast<std::uint8_t>(result)) Swap(a,b);
    result=compare(c,b); if(static_cast<std::uint8_t>(result)) { Swap(b,c); result=compare(b,a); if(static_cast<std::uint8_t>(result)) Swap(a,b); }
    // Predicate 1403202e0 returns AL; preserve residual RAX (indirect brief rule 5).
    return result;
}
REIMPL_REPLACE(0x1402d8d90,leaf::Sort_Three_Records_OU);
std::uintptr_t Sift_Record_Heap_OU(void* data,std::int64_t top,std::uint64_t count,const void* value,Compare compare) {
    auto* a=static_cast<Sort_Record*>(data); auto* v=static_cast<const Sort_Record*>(value);
    auto parent=static_cast<std::int64_t>(count-1)>>1; auto hole=top;
    while(hole<parent) { auto child=hole*2+2; if(static_cast<std::uint8_t>(compare(a+child,a+child-1))) --child; a[hole]=a[child]; hole=child; }
    std::uintptr_t result=count-1;
    if(hole==parent && !(count&1)) { a[hole]=a[count-1]; hole=static_cast<std::int64_t>(count-1); }
    while(top<hole) { parent=(hole-1)>>1; result=compare(a+parent,v); if(!static_cast<std::uint8_t>(result)) break; a[hole]=a[parent]; hole=parent; }
    a[hole]=*v; return result;
}
REIMPL_REPLACE(0x1402d9060,leaf::Sift_Record_Heap_OU);
float Object_Extent_In_Tiles_OU(void* self) {
    auto* root=static_cast<IRootClass*>(self); auto* team=root->Get_Interface(0x16); auto* locomotor=root->Get_Interface(1);
    // LocomotorInterface slot 70 (14017dc70 / 14013b7d0) returns AL.
    if(team && locomotor && static_cast<game::LocomotorInterface*>(locomotor)->VTable->Unknown_Slot_70(static_cast<game::LocomotorInterface*>(locomotor))) {
        float width[2],height[2]; collision::Collision_Object_Dimensions(self,width,height);
        // MAXSS chooses the second operand on equality and unordered.
        auto extent=width[0]>height[0]?width[0]:height[0]; return extent/20.0f;
    }
    auto* component=static_cast<Measure_Object*>(self)->Component; return (component?Scale_Callee_Float_By_20(component):0.0f)/20.0f;
}
REIMPL_REPLACE(0x140397830,leaf::Object_Extent_In_Tiles_OU);
// Native tutorial record cleanup: game/story/tutorial_state.cpp.
std::int32_t Count_Active_Player_Status_OU(void* unused,std::int32_t player_index) {
    (void)unused;
    // EDX is passed through to 140294bc0 at 1404b2090.
    auto* player=static_cast<Player*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),player_index)); if(!player) return 0;
    float point[4]{}; auto* mode=static_cast<Mode*>(Find_Child_By_Id(engine::modes::Manager_Field<void,0x0>(),0));
    auto* result=static_cast<Dynamic<void*>*>(Filter_Objects_KX(mode->Registry,3,-1,-1,point,0.0f,0x7fffffff,-1));
    if(!result || result->Count<1) return 0;
    // Stack vector occupies 0x50..0x70 in the original frame.
    Dynamic<Object_With_Status*> copy; Copy_Pointer_Vector_BS(&copy,result); std::int32_t count=0;
    auto* data=copy.Data; auto size=copy.Count;
    for(std::int32_t i=0;i<size;++i) if(data[i] && data[i]->State && leaf::Global_Lookup_Flag_And_Positive_Entry(&data[i]->State->Value,static_cast<std::uint32_t>(player->Id))) ++count;
    if(data) Raw_Free(data,copy.CapacityFlags); return count;
}
REIMPL_REPLACE(0x1404b2080,leaf::Count_Active_Player_Status_OU);
std::uint32_t Count_Unset_Goal_Flags_OU(void* self,std::uint64_t key,void* target) {
    auto* s=static_cast<Goal_Map*>(self); if(target) Add(target);
    auto bucket=((key^0xdeadbeefull)+(reinterpret_cast<std::uintptr_t>(target)^0xdeadbeefull))&s->Mask;
    auto* node=s->Buckets[bucket].Last; auto* head=s->Head;
    if(node!=head) { auto* first=s->Buckets[bucket].First;
        for(;;) { auto nt=reinterpret_cast<std::uintptr_t>(node->Target); auto t=reinterpret_cast<std::uintptr_t>(target);
            if(key>=node->Key) { if(key!=node->Key || t>nt) { node=head; break; } if(t==nt) break; }
            if(node==first) { node=head; break; } node=node->Prev;
        }
    }
    if(!node) node=head; if(target) Release(target);
    if(node==s->Head) return 0; auto count=node->Last-node->First; std::uint32_t unset=0;
    for(std::uint32_t i=0;static_cast<std::uint64_t>(i)<static_cast<std::uint64_t>(count);++i) if(!node->First[i].Flag) ++unset;
    return unset;
}
REIMPL_REPLACE(0x140588870,leaf::Count_Unset_Goal_Flags_OU);
void* Erase_Reference_Vector_OU(void* self,void* out,void* position) {
    auto* v=static_cast<game_stl::Vector<void*>*>(self); auto* at=static_cast<void**>(position); auto* end=v->Last;
    for(auto* src=at+1;src!=end;++src) if(src[-1]!=*src) { if(src[-1]) Release(src[-1]); src[-1]=*src; if(*src) Add(*src); }
    end=v->Last; if(end[-1]) { Release(end[-1]); end=v->Last; }
    *static_cast<void***>(out)=at; v->Last=end-1; return out;
}
REIMPL_REPLACE(0x140600c00,leaf::Erase_Reference_Vector_OU);
} // namespace leaf

namespace leaf {void Refresh_Listbox_Frame_OU(void* self){Update_List_Row_Rendering_VD(self);Refresh_Listbox_Scrollbar_OU(self);}}
