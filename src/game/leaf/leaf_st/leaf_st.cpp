#include "game/modes/terrain_grid.hpp"
#include "game/ability/ability_runtime.hpp"
#include "game/ui/targeting_hud.hpp"
#include "game/modes/manager.hpp"
#include "game/visibility/grid.hpp"
#include "game/render/terrain_spline.hpp"
#include "game/render/transform_state.hpp"
#include "game/threading/thread_identity.hpp"
#include "leaf_api_st.hpp"
#include "core/hook.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/static_templates.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include "game/leaf/leaf_cr/leaf_api_cr.hpp"
#include "game/leaf/leaf_cu/leaf_api_cu.hpp"
#include "game/leaf/leaf_fv/leaf_api_fv.hpp"
#include "game/leaf/leaf_in/leaf_api_in.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_is/leaf_api_is.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_lx/leaf_api_lx.hpp"
#include "game/leaf/leaf_no/leaf_api_no.hpp"
#include "game/leaf/leaf_nq/leaf_api_nq.hpp"
#include "game/leaf/leaf_nt/leaf_api_nt.hpp"
#include "game/leaf/leaf_nv/leaf_api_nv.hpp"
#include "game/leaf/leaf_os/leaf_api_os.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_qj/leaf_api_qj.hpp"
#include "game/leaf/leaf_rv/leaf_api_rv.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_ry/leaf_api_ry.hpp"
#include "game/leaf/leaf_sf/leaf_api_sf.hpp"
#include "game/leaf/leaf_se/leaf_api_se.hpp"
#include "game/leaf/leaf_so/leaf_api_so.hpp"
#include "game/leaf/leaf_sp/leaf_api_sp.hpp"
#include "game/leaf/leaf_sq/leaf_api_sq.hpp"
#include "game/leaf/leaf_sr/leaf_api_sr.hpp"
#include "game/render/model_hierarchy.hpp"
#include "game/net/bit_stream.hpp"
#include "game/core/debug.hpp"
#include "game/application/tactical_controls.hpp"
#include "game/gameobject/game_object.hpp"
#include <windows.h>
#include <algorithm>
#include <cmath>
#include <cstring>
#include <intrin.h>

namespace {
using game_stl::String;
using game_stl::WString;
template<class T> using Vector = game_stl::Vector<T>;
// Original names unknown. Layouts are the field widths/strides in the assigned routines.
struct KeyedText { String Text; std::uint32_t Key; std::uint32_t Padding; };
static_assert(sizeof(KeyedText)==0x28);
static_assert(offsetof(KeyedText,Key)==0x20);
struct TwoNames { std::uint32_t FirstId; std::uint32_t Pad04; String First; std::uint32_t SecondId; std::uint32_t Pad2c; String Second; };
static_assert(sizeof(TwoNames)==0x50);
static_assert(offsetof(TwoNames,FirstId)==0);
static_assert(offsetof(TwoNames,First)==8);
static_assert(offsetof(TwoNames,SecondId)==0x28);
static_assert(offsetof(TwoNames,Second)==0x30);
struct Record40 { std::uint32_t Values[7]; std::uint32_t Padding; std::uint64_t Tail; };
static_assert(sizeof(Record40)==0x28);
static_assert(offsetof(Record40,Values)==0);
static_assert(offsetof(Record40,Tail)==0x20);
struct Owned40 { std::uint64_t Key; std::uint8_t Member[0x20]; };
static_assert(sizeof(Owned40)==0x28);
static_assert(offsetof(Owned40,Member)==8);
struct Pair { std::int32_t Low,High; };
static_assert(sizeof(Pair)==8);
static_assert(offsetof(Pair,Low)==0);
static_assert(offsetof(Pair,High)==4);
struct Pair64 { std::uint64_t First,Second; };
static_assert(sizeof(Pair64)==16);
static_assert(offsetof(Pair64,First)==0);
static_assert(offsetof(Pair64,Second)==8);
struct ObjectType { std::uint8_t Pad00[0xf8]; String Name; std::uint8_t Pad118[4]; std::uint32_t Id; std::uint8_t Pad120[0x21f4-0x120]; float Radius; };
static_assert(offsetof(ObjectType,Name)==0xf8);
static_assert(offsetof(ObjectType,Id)==0x11c);
static_assert(offsetof(ObjectType,Radius)==0x21f4);
struct GameObject { std::uint8_t Pad00[0x58]; std::int32_t Id; std::uint8_t Pad5c[0x78-0x5c]; float Position[3]; std::uint8_t Pad84[0x298-0x84]; ObjectType* Type; void* Model; std::uint8_t Pad2a8[8]; void* Alternate; std::uint8_t Pad2b8[0x394-0x2b8]; std::int8_t Retreat; std::uint8_t Pad395[2]; std::int8_t Persistent; };
static_assert(offsetof(GameObject,Id)==0x58);
static_assert(offsetof(GameObject,Position)==0x78);
static_assert(offsetof(GameObject,Type)==0x298);
static_assert(offsetof(GameObject,Model)==0x2a0);
static_assert(offsetof(GameObject,Alternate)==0x2b0);
static_assert(offsetof(GameObject,Retreat)==0x394);
static_assert(offsetof(GameObject,Persistent)==0x397);
struct PointerOwner { std::uint8_t Pad00[0x38]; void** First; void** Last; void** End; void* Extra; };
static_assert(offsetof(PointerOwner,First)==0x38);
static_assert(offsetof(PointerOwner,Last)==0x40);
static_assert(offsetof(PointerOwner,Extra)==0x50);
template<class F> F Slot_ST(void* object,std::size_t index) { return reinterpret_cast<F>((*static_cast<void***>(object))[index]); }
std::uint64_t Growth_ST(std::uint64_t capacity,std::uint64_t count,std::uint64_t maximum,bool clamp) {
    if(count>maximum) leaf::Throw_Container_Length_RX();
    if(capacity>maximum-(capacity>>1)) {
        if(clamp) return maximum;
        leaf::Throw_Bad_Array_New_Length_Entry();
    }
    auto result=(std::max)(count,capacity+(capacity>>1));
    if(result>maximum) leaf::Throw_Bad_Array_New_Length_Entry();
    return result;
}
std::uint64_t Text_Growth_ST(std::uint64_t capacity,std::uint64_t count,std::uint64_t mask,std::uint64_t maximum) {
    if(count>maximum) leaf::Throw_Vector_Too_Long_RW();
    const auto rounded=count|mask;
    if(rounded>maximum || capacity>maximum-(capacity>>1)) return maximum;
    return (std::max)(rounded,capacity+(capacity>>1));
}
void Tidy_Names_ST(TwoNames* p) { game_stl::Tidy(&p->Second); game_stl::Tidy(&p->First); }
}

namespace leaf {
void* Pick_Global_Object_ST(const float* point) {
    const float copy[2]={point[0],point[1]};
    return Pick_Object_At_Point_SO(engine::ui::HUD_Field<void,0x0>(),copy,nullptr);
}
REIMPL_REPLACE(0x140037720,leaf::Pick_Global_Object_ST);

std::uintptr_t Move_Append_Keyed_Text_ST(void* self,void* value) {
    auto* vector=static_cast<Vector<KeyedText>*>(self); auto* source=static_cast<KeyedText*>(value);
    if(vector->Last==vector->End) return reinterpret_cast<std::uintptr_t>(Insert_Keyed_Text_Reallocate_SQ(self,vector->Last,value));
    auto* out=vector->Last;
    out->Text.Pointer=nullptr; out->Text.Size=0; out->Text.Capacity=0;
    out->Text=source->Text; game_stl::Construct_Empty(&source->Text);
    const auto key=source->Key; out->Key=key; ++vector->Last; return key;
}
REIMPL_REPLACE(0x14051f7e0,leaf::Move_Append_Keyed_Text_ST);

void Reset_Pair64_Storage_ST(void* self,void* storage,std::uint64_t count,std::uint64_t capacity) {
    auto* v=static_cast<Vector<Pair64>*>(self);
    if(v->First) { const auto last=v->Last; for(auto* p=v->First;p!=last;++p) Clear_Qword_Pair_RV(p); game_stl::Deallocate_Bytes(v->First,v->capacity()*16); }
    v->First=static_cast<Pair64*>(storage); v->Last=v->First+count; v->End=v->First+capacity;
}
REIMPL_REPLACE(0x140619de0,leaf::Reset_Pair64_Storage_ST);

void Discard_And_Grow_Dwords_ST(void* self,std::uint64_t count) {
    auto* v=static_cast<Vector<std::uint32_t>*>(self); const auto capacity=Growth_ST(v->capacity(),count,0x3fffffffffffffff,true);
    if(v->First) game_stl::Free_Storage(v);
    v->First=static_cast<std::uint32_t*>(Allocate_Count_Dwords_IY(self,capacity)); v->Last=v->First; v->End=v->First+capacity;
}
REIMPL_REPLACE(0x1401a4af0,leaf::Discard_And_Grow_Dwords_ST);

void Grow_Filled_Dwords_ST(void* self,std::uint64_t count,const std::uint32_t* value) {
    auto* v=static_cast<Vector<std::uint32_t>*>(self); const auto size=v->size(); const auto capacity=Growth_ST(v->capacity(),count,0x3fffffffffffffff,false);
    auto* first=static_cast<std::uint32_t*>(game_stl::Allocate_Bytes(capacity*4));
    if(*value==0) std::memset(first+size,0,(count-size)*4); else for(auto* p=first+size;p!=first+count;++p) *p=*value;
    std::memmove(first,v->First,size*4); if(v->First) game_stl::Deallocate_Bytes(v->First,v->capacity()*4);
    v->First=first; v->Last=first+count; v->End=first+capacity;
}
REIMPL_REPLACE(0x1403ee880,leaf::Grow_Filled_Dwords_ST);

void Grow_String_Vector_ST(void* self,std::uint64_t count) {
    auto* v=static_cast<Vector<String>*>(self); const auto size=v->size(); const auto capacity=Growth_ST(v->capacity(),count,0x7ffffffffffffff,false);
    auto* first=static_cast<String*>(game_stl::Allocate_Bytes(capacity*32));
    for(auto* p=first+size;p!=first+count;++p) { p->Pointer=nullptr; p->Size=0; p->Capacity=15; }
    statics::Destroy_Range_Strings<0x20>(reinterpret_cast<std::uint8_t*>(first+count),reinterpret_cast<std::uint8_t*>(first+count));
    Uninitialized_Move_Strings_Entry(self,v->First,v->Last,first);
    if(v->First) { statics::Destroy_Range_Strings<0x20>(reinterpret_cast<std::uint8_t*>(v->First),reinterpret_cast<std::uint8_t*>(v->Last)); game_stl::Deallocate_Bytes(v->First,v->capacity()*32); }
    v->First=first; v->Last=first+count; v->End=first+capacity;
}
REIMPL_REPLACE(0x140147cf0,leaf::Grow_String_Vector_ST);

void Discard_And_Grow_Owned40_ST(void* self,std::uint64_t count) {
    auto* v=static_cast<Vector<Owned40>*>(self); const auto capacity=Growth_ST(v->capacity(),count,0x666666666666666,true);
    if(v->First) { auto* last=v->Last; for(auto* p=v->First;p!=last;++p) Remove_From_Global_Vector_Then_Destroy(p->Member); game_stl::Free_Storage(v); }
    v->First=static_cast<Owned40*>(game_stl::Allocate_Bytes(capacity*40)); v->Last=v->First; v->End=v->First+capacity;
}
REIMPL_REPLACE(0x140378f70,leaf::Discard_And_Grow_Owned40_ST);

void Grow_Record40_Vector_ST(void* self,std::uint64_t count) {
    auto* v=static_cast<Vector<Record40>*>(self); const auto size=v->size(); const auto capacity=Growth_ST(v->capacity(),count,0x666666666666666,false);
    auto* first=static_cast<Record40*>(game_stl::Allocate_Bytes(capacity*40));
    // Funclet 0x1407e4980 destroys the constructed POD ranges and frees storage.
    // The element constructors/copies cannot throw; only allocation precedes that state.
    try {
        for(auto* p=first+size;p!=first+count;++p) { for(auto& d:p->Values) d=0; p->Values[4]=0xffffffff; p->Tail=0; }
        auto* out=first;
        for(auto* p=v->First;p!=v->Last;++p,++out) { for(std::size_t i=0;i<7;++i) out->Values[i]=p->Values[i]; out->Tail=p->Tail; }
    } catch(...) {
        reimpl::original<void(*)(void*,Record40*,Record40*)>(0x14001fa90)(self,first+size,first+count);
        auto* allocator=Identity_SE(self);
        statics::Deallocate<0x28>(allocator,first,capacity);
        throw;
    }
    if(v->First) game_stl::Deallocate_Bytes(v->First,v->capacity()*40);
    v->First=first; v->Last=first+count; v->End=first+capacity;
}
REIMPL_REPLACE(0x140596540,leaf::Grow_Record40_Vector_ST);

void* Grow_Insert_String_ST(void* self,std::uint64_t extra,std::uintptr_t,std::uint64_t position,const char* text,std::uint64_t length) {
    auto* s=static_cast<String*>(self); const auto size=s->Size,oldCapacity=s->Capacity;
    if(extra>0x7fffffffffffffff-size) Throw_Vector_Too_Long_RW();
    const auto capacity=Text_Growth_ST(oldCapacity,size+extra,15,0x7fffffffffffffff);
    auto* buffer=static_cast<char*>(game_stl::Allocate_Bytes(capacity+1)); s->Size=size+extra; s->Capacity=capacity;
    const char* old=oldCapacity<16?s->Buffer:s->Pointer;
    std::memmove(buffer,old,position); std::memmove(buffer+position,text,length); std::memmove(buffer+position+length,old+position,size-position+1);
    if(oldCapacity>=16) game_stl::Deallocate_Bytes(s->Pointer,oldCapacity+1);
    s->Pointer=buffer; return self;
}
REIMPL_REPLACE(0x140057d10,leaf::Grow_Insert_String_ST);

void* Append_WString_ST(void* self,const wchar_t* text,std::uint64_t length) {
    auto* s=static_cast<WString*>(self); const auto size=s->Size,oldCapacity=s->Capacity;
    if(oldCapacity-size<length) {
        if(length>0x7ffffffffffffffe-size) Throw_Vector_Too_Long_RW();
        const auto capacity=Text_Growth_ST(oldCapacity,size+length,7,0x7ffffffffffffffe);
        auto* buffer=static_cast<wchar_t*>(Allocate_Count_Wchars_IY(self,capacity+1)); s->Size=size+length; s->Capacity=capacity;
        const auto* old=oldCapacity<8?s->Buffer:s->Pointer;
        std::memmove(buffer,old,size*2); std::memmove(buffer+size,text,length*2); buffer[size+length]=0;
        if(oldCapacity>=8) game_stl::Deallocate_Bytes(s->Pointer,(oldCapacity+1)*2);
        s->Pointer=buffer;
    } else { s->Size=size+length; auto* buffer=oldCapacity<8?s->Buffer:s->Pointer; std::memmove(buffer+size,text,length*2); buffer[size+length]=0; }
    return self;
}
REIMPL_REPLACE(0x14002d480,leaf::Append_WString_ST);

void Assign_Member_WString_And_Tidy_ST(void*,void* object,void* source) {
    struct TextMember { std::uint8_t Pad00[0x20]; WString Text; };
    struct Holder { std::uint8_t Pad00[0xc0]; TextMember* Member; };
    static_assert(offsetof(TextMember,Text)==0x20); static_assert(offsetof(Holder,Member)==0xc0);
    auto* destination=&static_cast<Holder*>(object)->Member->Text; auto* s=static_cast<WString*>(source);
    if(destination!=s) {
        const auto* text=s->c_str(); const auto length=s->Size,oldCapacity=destination->Capacity;
        if(length>oldCapacity) {
            const auto capacity=Text_Growth_ST(oldCapacity,length,7,0x7ffffffffffffffe);
            auto* buffer=static_cast<wchar_t*>(Allocate_Count_Wchars_IY(destination,capacity+1)); destination->Capacity=capacity; destination->Size=length;
            std::memmove(buffer,text,length*2); buffer[length]=0;
            if(oldCapacity>=8) game_stl::Deallocate_Bytes(destination->Pointer,(oldCapacity+1)*2);
            destination->Pointer=buffer;
        } else { auto* buffer=oldCapacity<8?destination->Buffer:destination->Pointer; destination->Size=length; std::memmove(buffer,text,length*2); buffer[length]=0; }
    }
    Tidy_WString_Member_Entry(s);
}
REIMPL_REPLACE(0x1404344d0,leaf::Assign_Member_WString_And_Tidy_ST);

void* Find_Current_Global_Child_ST(void* self,std::int32_t id) {
    auto* match=Find_Child_By_Id(engine::modes::Manager_Field<void,0x0>(),id);
    auto* owner=static_cast<PointerOwner*>(self);
    if(match) for(auto* p=owner->First;p!=owner->Last;++p) if(Find_Global_Child_SF(*p)==match) return p==owner->Last?nullptr:*p;
    return nullptr;
}
REIMPL_REPLACE(0x1404b06d0,leaf::Find_Current_Global_Child_ST);

void Remove_Global_Child_ST(void* self,void* object) {
    if(!object) return; auto* owner=static_cast<PointerOwner*>(self);
    for(auto* p=owner->First;p!=owner->Last;++p) {
        if(Find_Global_Child_SF(*p)!=object) continue;
        if(p==owner->Last) return;
        auto* child=*p;
        // signature from call site 0x1404b0a7e: rcx=child only; slot 2, result unused.
        Slot_ST<void(*)(void*)>(child,2)(child);
        // Scalar deleting destructor slot 0, edx=1, 0x1404b0a8c.
        Slot_ST<void*(*)(void*,std::uint32_t)>(child,0)(child,1);
        std::memmove(p,p+1,reinterpret_cast<std::uintptr_t>(owner->Last)-reinterpret_cast<std::uintptr_t>(p+1)); --owner->Last;
        // signature from call site 0x1404b0aac: rcx=object, EAX tested; slot 28.
        if(Slot_ST<std::uint32_t(*)(void*)>(object,28)(object)==0) {
            if(owner->Extra) Slot_ST<void*(*)(void*,std::uint32_t)>(owner->Extra,0)(owner->Extra,1);
            owner->Extra=nullptr;
        }
        return;
    }
}
REIMPL_REPLACE(0x1404b0a10,leaf::Remove_Global_Child_ST);

void* Copy_Reference_Collections_ST(void* self,const void* source) {
    struct Collections { Vector<void*> References; Vector<void*> Pointers; std::uint32_t Value; };
    struct Referenced { std::uint8_t Pad00[0x18]; void** Vtable; };
    static_assert(offsetof(Collections,Pointers)==0x18); static_assert(offsetof(Collections,Value)==0x30); static_assert(offsetof(Referenced,Vtable)==0x18);
    auto* v=static_cast<Collections*>(self); auto* s=static_cast<const Collections*>(source);
    if(v!=s) {
        auto size=v->References.size(); const auto count=s->References.size();
        auto* first=s->References.First; auto* last=s->References.Last;
        if(size<count) {
            if(v->References.capacity()<count) { Discard_And_Grow_References_SR(self,count); size=0; }
            auto* split=first+size; Copy_References_18_OS(first,split,v->References.First);
            auto* out=v->References.Last;
            for(auto* p=split;p!=last;++p,++out) {
                *out=*p;
                // signature from call site 0x1400ccdf3: rcx=member +0x18 only; slot 0, no result.
                if(*p) { auto* member=&static_cast<Referenced*>(*p)->Vtable; Slot_ST<void(*)(void*)>(member,0)(member); }
            }
            v->References.Last=out;
        } else {
            auto* end=v->References.First+count; Copy_References_18_OS(first,last,v->References.First); auto* oldLast=v->References.Last;
            for(auto* p=end;p!=oldLast;++p) if(*p) {
                auto* member=&static_cast<Referenced*>(*p)->Vtable;
                // signature from call site 0x1400cce40: rcx=member +0x18 only; release slot 1.
                Slot_ST<void(*)(void*)>(member,1)(member);
            }
            v->References.Last=end;
        }
    }
    Assign_Pointer_Vector_NO(&v->Pointers,&s->Pointers); v->Value=s->Value; return self;
}
REIMPL_REPLACE(0x1400ccd60,leaf::Copy_Reference_Collections_ST);

void* Select_Hierarchy_Name_ST(void*,void* output,void* object,const void* names) {
    auto* result=static_cast<String*>(output); auto* v=static_cast<const Vector<String>*>(names);
    auto* o=static_cast<GameObject*>(object);
    if(o && o->Model) if(auto* model=game::Get_Hierarchy_Model(o->Model)) {
        for(auto* p=v->First;p!=v->Last;++p) if(Find_Owner_String_Index_RW(model,p->c_str())>=0) { Copy_String_Construct(output,p); return output; }
    }
    result->Pointer=nullptr; result->Capacity=15; result->Size=4;
    std::memcpy(result->Buffer,"ROOT",4); result->Buffer[4]=0; return output;
}
REIMPL_REPLACE(0x14048cf60,leaf::Select_Hierarchy_Name_ST);



void Detach_Retreat_Object_ST(void* self,void* object) {
    struct Coordinator { void** Vtable; std::uint8_t Pad08[0x1c-8]; std::int32_t Id; std::uint8_t Pad20[0x30-0x20]; std::uint64_t VectorVtable; GameObject** Items; std::int32_t Count; std::uint8_t Pad44[0x7c-0x44]; std::uint8_t Active,Track; std::uint8_t Pad7e[6]; std::int32_t Remaining; };
    static_assert(offsetof(Coordinator,Id)==0x1c); static_assert(offsetof(Coordinator,VectorVtable)==0x30); static_assert(offsetof(Coordinator,Items)==0x38); static_assert(offsetof(Coordinator,Count)==0x40); static_assert(offsetof(Coordinator,Active)==0x7c); static_assert(offsetof(Coordinator,Track)==0x7d); static_assert(offsetof(Coordinator,Remaining)==0x84);
    auto* s=static_cast<Coordinator*>(self); auto* o=static_cast<GameObject*>(object);
    if(s->Active==1 && s->Track==1 && o->Retreat!=-1) --s->Remaining;
    if(s->Id==-1 || !s->Count || !s->Items) return;
    const auto count=s->Count;
    for(std::int32_t i=0;i<count;++i) if(s->Items[i]==o) {
        Debug_Printf("RetreatCoordinator: Detach(): %s destroyed, removing from retreatable objects list (index %d).\012",o->Type->Name.c_str(),i); Erase_Pointer_Vector_BP(&s->VectorVtable,i);
        // Snapshot identities before cancellation can release the object list.
        const auto* unit=static_cast<GameObjectClass*>(object);
        const auto id=unit->Unknown50,source=unit->Unknown54,player=s->Id,remaining=s->Count;
        // signature from call site 0x14033fe0b: rcx=self, edx=Id, r8d=0; slot 15, no result used.
        if(remaining<1) Slot_ST<void(*)(void*,std::uint32_t,std::uint32_t)>(self,15)(self,static_cast<std::uint32_t>(player),0);
        engine::application::Observe_Retreat_Detach(self,player,id,source,count,remaining);
        return;
    }
}
REIMPL_REPLACE(0x14033fd40,leaf::Detach_Retreat_Object_ST);

bool Add_Persistent_Position_ST(void* self,void* type,const float* point,std::uint32_t kind,std::uint32_t value) {
    struct Entry { std::uint32_t Id; float Position[3]; std::uint32_t Kind,Value; };
    struct Owner { std::uint64_t Vtable; std::uint64_t VectorVtable; Entry* Items; std::int32_t Count,Capacity; };
    static_assert(sizeof(Entry)==24); static_assert(offsetof(Entry,Position)==4); static_assert(offsetof(Entry,Kind)==16); static_assert(offsetof(Entry,Value)==20);
    static_assert(offsetof(Owner,VectorVtable)==8); static_assert(offsetof(Owner,Items)==16); static_assert(offsetof(Owner,Count)==24); static_assert(offsetof(Owner,Capacity)==28);
    if(!type || kind>5 || Last_Matching_Vector2_Record_CR(self,point)>=0) return false;
    auto* s=static_cast<Owner*>(self); auto* t=static_cast<ObjectType*>(type); const auto id=t->Id; const float position[3]={point[0],point[1],point[2]};
    const auto capacity=static_cast<std::int32_t>(static_cast<std::uint32_t>(s->Capacity)<<1)>>1;
    if(s->Count>=capacity) Resize_Records24_NV(&s->VectorVtable,capacity+(std::max)(capacity/10,10),0,1);
    auto* out=&s->Items[s->Count++]; out->Position[0]=position[0]; out->Position[1]=position[1]; out->Position[2]=position[2]; out->Id=id; out->Value=value; out->Kind=kind;
    Debug_Printf("%s: Successfully added to persistent tracking\012",t->Name.c_str()); return true;
}
REIMPL_REPLACE(0x1404b6c70,leaf::Add_Persistent_Position_ST);

bool Add_Persistent_Object_ST(void* self,void* object) {
    struct Entry { ObjectType* Type; std::int32_t Id; std::uint32_t Mode; };
    struct Owner { std::uint8_t Pad00[0x20]; std::uint64_t VectorVtable; Entry* Items; std::int32_t Count,Capacity; };
    static_assert(sizeof(Entry)==16); static_assert(offsetof(Entry,Id)==8); static_assert(offsetof(Entry,Mode)==12);
    static_assert(offsetof(Owner,VectorVtable)==0x20); static_assert(offsetof(Owner,Items)==0x28); static_assert(offsetof(Owner,Count)==0x30); static_assert(offsetof(Owner,Capacity)==0x34);
    auto* o=static_cast<GameObject*>(object); if(!o || o->Persistent==-1) return false; auto* s=static_cast<Owner*>(self); const auto id=o->Id; const auto count=s->Count;
    for(std::int32_t i=0;i<count;++i) if(s->Items[i].Id==id && s->Items[i].Type==o->Type) return false;
    auto* type=o->Type; auto* global=*engine::modes::Manager_Field<void*,0x38>(); std::uint32_t mode;
    // GameModeClass slot 28: Land 0x14018ceb0, Space 0x14018cec0, Galactic 0x14017d070 return EAX constants and read no arguments; base is purecall.
    if(global) mode=Slot_ST<std::uint32_t(*)(void*)>(global,28)(global); else mode=*engine::modes::Manager_Field<std::uint32_t,0x1c>();
    const auto capacity=static_cast<std::int32_t>(static_cast<std::uint32_t>(s->Capacity)<<1)>>1;
    if(s->Count>=capacity) Resize_Tagged_Pair_Vector_NQ(&s->VectorVtable,capacity+(std::max)(capacity/10,10),0,1);
    s->Items[s->Count]={type,id,mode}; ++s->Count;
    Debug_Printf("%s: Successfully added to persistent tracking\012",o->Type->Name.c_str()); return true;
}
REIMPL_REPLACE(0x1404b7090,leaf::Add_Persistent_Object_ST);

void Read_Two_Name_Records_ST(void* self,void* packet,void* stream) {
    struct Handler { std::uint8_t Pad00[0x30]; void* Receiver; };
    struct Packet { std::uint8_t Pad00[0x18]; std::uint32_t Id; };
    static_assert(offsetof(Handler,Receiver)==0x30); static_assert(offsetof(Packet,Id)==0x18);
    auto* reader=static_cast<BitStreamClass*>(stream); const auto id=reader->Read_Bits(32); const auto count=static_cast<std::int32_t>(reader->Read_Bits(32)); Vector<TwoNames> records{};
    for(std::int32_t i=0;i<count;++i) {
        const auto size=records.size(); const auto next=size+1;
        if(next<size) { auto* end=records.First+next; for(auto* p=end;p!=records.Last;++p) Tidy_Names_ST(p); records.Last=end; }
        else if(next>size) {
            if(next>records.capacity()) { /* 0x140250620 never reads the tag. */ const std::uint8_t tag=0; Grow_Two_String_Vector_SR(&records,next,&tag); }
            else { auto* p=records.Last; std::memset(p,0,sizeof(*p)); p->First.Capacity=15; p->Second.Capacity=15; ++records.Last; }
        }
        auto* item=records.Last-1; item->FirstId=reader->Read_Bits(32); reader->Read_String(*reinterpret_cast<std::string*>(&item->First));
        item->SecondId=reader->Read_Bits(32); reader->Read_String(*reinterpret_cast<std::string*>(&item->Second));
    }
    auto* receiver=static_cast<Handler*>(self)->Receiver;
    // signature from call site 0x14024e4b8: rcx=receiver, edx=packet Id, r8d=id, r9=&records; slot 6, no result used.
    if(receiver) Slot_ST<void(*)(void*,std::uint32_t,std::uint32_t,void*)>(receiver,6)(receiver,static_cast<Packet*>(packet)->Id,id,&records);
    if(records.First) { for(auto* p=records.First;p!=records.Last;++p) Tidy_Names_ST(p); game_stl::Deallocate_Bytes(records.First,records.capacity()*80); }
}
REIMPL_REPLACE(0x14024e230,leaf::Read_Two_Name_Records_ST);

void Apply_Circle_Border_ST(void* self,void* object) {
    if(!object) return; auto* o=static_cast<GameObject*>(object);
    const auto height=engine::modes::Terrain_Grid().Height,width=engine::modes::Terrain_Grid().Width;
    const auto radius=_mm_cvttss_si32(_mm_set_ss(o->Type->Radius/20.0f+0.5f)); const auto diameter=radius*2; const std::int64_t count=static_cast<std::int32_t>(diameter+1);
    Vector<Pair> extents{}; Grow_Pair_Vector_SR(&extents,static_cast<std::uint64_t>(count));
    for(std::int64_t i=0;i<count;++i) extents.First[i]={width-1,0};
    using Widen=void(*)(Vector<Pair>*,std::int32_t,std::int32_t,std::int32_t,std::int32_t,std::int32_t);
    auto widen=engine::visibility::Widen_Diamond_Extents; auto apply=reimpl::original<void(*)(void*,std::int32_t,std::int32_t,std::int32_t)>(0x14056ae30);
    auto decision=1-radius,delta=5-2*radius; widen(&extents,0,radius,radius,0,radius);
    if(radius>0) { auto y=radius,x=0,step=3; do { const bool positive=decision>=0; if(positive) --y; ++x; widen(&extents,0,radius,radius,x,y); const auto add=positive?delta:step; delta+=positive?4:2; decision+=add; step+=2; } while(x<y); }
    const auto xbase=_mm_cvttss_si32(_mm_set_ss((engine::modes::Terrain_Grid().Offset_X+o->Position[0])/ engine::modes::Terrain_Grid().Cell_Width))-radius;
    const auto ybase=_mm_cvttss_si32(_mm_set_ss((engine::modes::Terrain_Grid().Offset_Y+o->Position[1])/ engine::modes::Terrain_Grid().Cell_Height))-radius;
    auto row=ybase;
    for(std::int64_t i=0;i<count;++i,++row) if(row>=0 && row<height) {
        const auto low=extents.First[i].Low+xbase,high=extents.First[i].High+xbase;
        if(i==0 || row-ybase==diameter) apply(self,row,low,high);
        else {
            auto end=low; const auto previous=extents.First[i-1].Low+xbase,next=extents.First[i+1].Low+xbase;
            if(low<previous && low<=previous-1) end=previous-1;
            if(low<next && end<=next-1) end=next-1;
            apply(self,row,low,end);
            auto begin=high; const auto prevHigh=extents.First[i-1].High+xbase,nextHigh=extents.First[i+1].High+xbase;
            if(prevHigh<high && prevHigh+1<=high) begin=prevHigh+1;
            if(nextHigh<high && nextHigh+1<=begin) begin=nextHigh+1;
            apply(self,row,begin,high);
        }
    }
    if(extents.First) game_stl::Deallocate_Bytes(extents.First,extents.capacity()*8);
}
REIMPL_REPLACE(0x14056af70,leaf::Apply_Circle_Border_ST);

bool Is_Animation_At_End_ST(void* object) {
    struct Request { std::uint8_t Prefix[0x1c]; float TailFrames; std::uint8_t Suffix[0x10]; };
    static_assert(sizeof(Request)==0x30); static_assert(offsetof(Request,TailFrames)==0x1c);
    auto* o=static_cast<GameObject*>(object); if(!o->Model) return false; Request request;
    Init_Record30_Default(&request); Copy_Referenced_Member_SF(o->Model,&request); const auto frame=Gated_Float_Or_Minus1(o->Model);
    const auto frames=Model_Get_Animation_Frame_Count_LX(o->Model);
    bool result=frame>=(static_cast<float>(static_cast<std::int32_t>(frames))-2.0f)-request.TailFrames;
    if(!result && o->Model) result=reimpl::original<std::int32_t(*)(void*)>(0x140264800)(o->Model)==2;
    Reset_Animation_Request_OS(&request); return result;
}
REIMPL_REPLACE(0x14039a180,leaf::Is_Animation_At_End_ST);




void Position_Interface_Object_ST(void* self,const void* data) {
    struct Owner { std::uint8_t Pad00[0xfc0]; void* Camera; std::uint8_t Padfc8[0x1008-0xfc8]; float Width,Height; std::uint8_t Pad1010[0x211c-0x1010]; std::int32_t Mode; };
    struct Item { void* Object; void* Unused; void* Anchor; GameObject* WorldObject; };
    struct Manager { std::uint8_t Pad00[0x90]; void* Camera; };
    static_assert(offsetof(Owner,Camera)==0xfc0); static_assert(offsetof(Owner,Width)==0x1008); static_assert(offsetof(Owner,Height)==0x100c); static_assert(offsetof(Owner,Mode)==0x211c);
    static_assert(offsetof(Item,Anchor)==0x10); static_assert(offsetof(Item,WorldObject)==0x18); static_assert(offsetof(Manager,Camera)==0x90);
    const auto* item=static_cast<const Item*>(data); auto* owner=static_cast<Owner*>(self); float position[3]; float x,y;
    if(item->Anchor) {
        // signature from call site 0x14031d5fd: rcx=anchor, rdx=12-byte position; slot 10, result unused.
        Slot_ST<void(*)(void*,float*)>(item->Anchor,10)(item->Anchor,position); x=position[0]; y=position[1]; position[2]=-100.0f;
    } else {
        if(!item->WorldObject || owner->Mode!=1) return;
        std::memcpy(position,item->WorldObject->Position,sizeof position); float screen[2]={0,0};
        Project_World_Point_BW((*engine::modes::Manager_Field<Manager*,0x38>())->Camera,position,&screen[0],&screen[1],nullptr);
        screen[0]*=owner->Width; screen[1]*=owner->Height;
        float origin[4],direction[4];
        Camera_Pixel_Ray_RY(owner->Camera,_mm_cvttss_si32(_mm_set_ss(screen[0])),_mm_cvttss_si32(_mm_set_ss(screen[1])),origin,direction);
        x=origin[0]; y=origin[1]; origin[2]=-100.0f;
    }
    const float matrix[12]={1,0,0,x,0,1,0,y,0,0,1,-100};
    // signature from call site 0x14031d720: rcx=object, rdx=48-byte matrix; slot 5, no result read.
    Slot_ST<void(*)(void*,const float*)>(item->Object,5)(item->Object,matrix); Set_Flag_Pair(item->Object,0);
}
REIMPL_REPLACE(0x14031d5d0,leaf::Position_Interface_Object_ST);

bool Set_Pending_Object_ST(void* self,void* object,float value,std::int32_t delay) {
    struct Pending { std::uint8_t Pad00[0x200]; std::int32_t Id; float Value; std::uint32_t Deadline,Zero; std::uint8_t Flag; std::uint8_t Pad211[7]; ObjectType* Type; void* Effective; };
    struct Link { std::uint8_t Pad00[0xb8]; Pending* State; };
    struct Owner { std::uint8_t Pad00[0x28]; Link* Object; };
    struct Alternate { std::uint8_t Pad00[0x337]; std::int8_t Valid; };
    struct Manager { void** Vtable; std::uint8_t Pad08[8]; std::uint32_t Time; };
    static_assert(offsetof(Pending,Id)==0x200); static_assert(offsetof(Pending,Value)==0x204); static_assert(offsetof(Pending,Deadline)==0x208); static_assert(offsetof(Pending,Zero)==0x20c); static_assert(offsetof(Pending,Flag)==0x210); static_assert(offsetof(Pending,Type)==0x218); static_assert(offsetof(Pending,Effective)==0x220);
    static_assert(offsetof(Link,State)==0xb8); static_assert(offsetof(Owner,Object)==0x28); static_assert(offsetof(Alternate,Valid)==0x337); static_assert(offsetof(Manager,Time)==0x10);
    auto* o=static_cast<GameObject*>(object); if(!o) return false; auto* state=static_cast<Owner*>(self)->Object->State;
    if(!state || state->Id!=-1 || !o->Alternate || static_cast<Alternate*>(o->Alternate)->Valid==-1) return false;
    auto* effective=GameObject_Get_Effective_Type_OV(o->Alternate); if(!effective) return false; std::int32_t scale=0;
    auto* manager=*engine::modes::Manager_Field<Manager*,0x38>();
    // GameModeClass slot 31: Galactic 0x14017dc70 returns AL=1; Land/Space 0x14013b7d0 return AL=0; base is purecall.
    if(manager && Slot_ST<std::uint8_t(*)(void*)>(manager,31)(manager)==1) scale=Refresh_Global_Scaled_Count_SP();
    state->Id=o->Id; if(state->Id==-1) return false; state->Value=value;
    manager=*engine::modes::Manager_Field<Manager*,0x38>(); const auto time=manager?manager->Time:0;
    state->Zero=0; state->Flag=0; state->Deadline=static_cast<std::uint32_t>(scale)*static_cast<std::uint32_t>(delay)+time; state->Type=o->Type; state->Effective=effective; return true;
}
REIMPL_REPLACE(0x1403f6520,leaf::Set_Pending_Object_ST);

void Validate_Galactic_Ability_ST(void* self) {
    struct Ability { std::uint8_t Pad00[0x18]; String Name; std::uint8_t Pad38[4]; std::int32_t Activation; std::uint8_t Pad40; std::uint8_t Flag; std::uint8_t Pad42[0x60-0x42]; std::uint64_t Categories; std::uint8_t Pad68[0x78-0x68]; std::int32_t Types; std::uint8_t Pad7c[0x178-0x7c]; float Reduction; };
    static_assert(offsetof(Ability,Name)==0x18); static_assert(offsetof(Ability,Activation)==0x3c); static_assert(offsetof(Ability,Flag)==0x41); static_assert(offsetof(Ability,Categories)==0x60); static_assert(offsetof(Ability,Types)==0x78); static_assert(offsetof(Ability,Reduction)==0x178);
    auto* s=static_cast<Ability*>(self); Validate_Special_Ability_NT(self);
    auto warn=[&](const char* format) {engine::abilities::Warn(format,s->Name.c_str());};
    if(s->Activation!=3) { warn("Error: (%s) The only currently supported Activation_Style is Galactic_Automatic."); s->Activation=3; s->Flag=0; }
    if(s->Categories==0 && s->Types<=0) warn("Warning: (%s) You should really specify a value for either Applicable_Unit_Categories\nor Applicable_Unit_Types, otherwise this ability won't affect any units at all.");
    if(s->Reduction>=1.0f) { warn("Error: (%s) Price_Reduction_Percentage must be < 1.0"); s->Reduction=1.0f; }
}
REIMPL_REPLACE(0x14070af70,leaf::Validate_Galactic_Ability_ST);

void Draw_Animated_Spline_ST(void* self) {
    struct Clock { std::uint8_t Pad00[0x2e0]; float Time; };
    struct Spline { std::uint8_t Pad00[0x20]; std::uint8_t Points[0x28]; std::uint8_t Pad48[0xf0-0x48]; Clock* ClockObject; float Start; std::uint8_t Flags; std::uint8_t Padfd[0x168-0xfd]; void* Vertices; void* Indices; std::int32_t VertexCount,IndexCount; std::uint8_t Pad180[0x1e8-0x180]; float RateX,RateY; float Matrix[12]; void* Texture; std::uint8_t Pad228[0x270-0x228]; std::uint8_t Sampler1,Sampler2; };
    static_assert(offsetof(Clock,Time)==0x2e0); static_assert(offsetof(Spline,Points)==0x20); static_assert(offsetof(Spline,ClockObject)==0xf0); static_assert(offsetof(Spline,Start)==0xf8); static_assert(offsetof(Spline,Flags)==0xfc); static_assert(offsetof(Spline,Vertices)==0x168); static_assert(offsetof(Spline,Indices)==0x170); static_assert(offsetof(Spline,VertexCount)==0x178); static_assert(offsetof(Spline,IndexCount)==0x17c); static_assert(offsetof(Spline,RateX)==0x1e8); static_assert(offsetof(Spline,RateY)==0x1ec); static_assert(offsetof(Spline,Matrix)==0x1f0); static_assert(offsetof(Spline,Texture)==0x220); static_assert(offsetof(Spline,Sampler1)==0x270); static_assert(offsetof(Spline,Sampler2)==0x271);
    auto blocked=[] { const auto thread=(*reimpl::at<DWORD(WINAPI*)()>(reimpl::Import::KERNEL32_GetCurrentThreadId))(); return thread==*engine::threading::Main_Id_Field<DWORD>() && *engine::graphics::Render_Pass_Active_Field<std::uint8_t>()!=0; };
    if(blocked()) return; auto* s=static_cast<Spline*>(self);
    if(!blocked() && s->ClockObject) {
        const float elapsed=s->ClockObject->Time-s->Start;
        auto fraction=[](float rate,float time) { if(rate==0 || std::isnan(rate)) return 0.0f; const float v=rate*time; auto i=_mm_cvttss_si32(_mm_set_ss(v)); float integral=v; if(i!=INT32_MIN && static_cast<float>(i)!=v) { i-=std::signbit(v)?1:0; integral=static_cast<float>(i); } return v-integral; };
        const float y=fraction(s->RateY,elapsed),x=fraction(s->RateX,elapsed);
        const float identity[12]={1,0,0,0,0,1,0,0,0,0,1,0}; std::memcpy(s->Matrix,identity,sizeof identity);
        s->Matrix[3]=x; s->Matrix[7]=x*s->Matrix[4]+y*s->Matrix[5]+s->Matrix[7]; s->Matrix[11]=x*s->Matrix[8]+y*s->Matrix[9]+s->Matrix[11];
    }
    const auto count=static_cast<std::int32_t>(reimpl::original<std::int64_t(*)(const void*)>(0x14022fe40)(s->Points));
    if(count<=0) return;
    if(!engine::graphics::Terrain_Spline_Surface_Only() && (s->Flags&1)) Draw_Spline_Points_SP(self);
    if(count<3) return;
    if(engine::graphics::Terrain_Spline_Surface_Only() || (s->Flags&4)) {
        if(!blocked()) {
            void* vertices; void* indices;
            reimpl::original<std::uint8_t(*)(std::int32_t,std::uint64_t,std::uint64_t,std::uint64_t)>(0x14013d5a0)(s->VertexCount,reinterpret_cast<std::uint64_t>(&vertices),static_cast<std::uint32_t>(s->IndexCount),reinterpret_cast<std::uint64_t>(&indices));
            std::memmove(vertices,s->Vertices,static_cast<std::int64_t>(s->VertexCount)*36); std::memmove(indices,s->Indices,static_cast<std::int64_t>(s->IndexCount)*2);
            Set_Global_Stage_Transform_RX(0,1,s->Matrix);
            reimpl::original<void(*)(std::int32_t,void*,std::uint8_t,std::uint8_t)>(0x14013d400)(0,s->Texture,s->Sampler1,s->Sampler2);
            reimpl::original<std::uint8_t(*)(std::uint64_t,std::uint64_t,std::uint64_t,std::uint64_t)>(0x14013d5e0)(0,7,0,0);
            Set_Global_Stage_Transform_RX(0,0,nullptr);
        }
        if(engine::graphics::Terrain_Spline_Surface_Only()) return;
    }
    if(s->Flags&2) Draw_Spline_Lines_SO(self);
}
REIMPL_REPLACE(0x140154c30,leaf::Draw_Animated_Spline_ST);
}
