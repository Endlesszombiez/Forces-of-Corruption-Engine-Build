#include "game/render/frame_handoff.hpp"
#include "game/ai/planet_evaluator.hpp"
#include "game/modes/victory_state.hpp"
#include "game/modes/perception_grid.hpp"
#include "game/modes/manager.hpp"
#include "game/text/text_record.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/render/device_cache.hpp"
#include "game/render/device_state.hpp"
// Original names unknown except RTTI class names. Evidence: assigned disassembly and virtual_methods.tsv.
#include "game/foundation/byte_memory.hpp"
#include "leaf_api_ov.hpp"
#include "core/hook.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ky/leaf_api_ky.hpp"
#include "game/gameobject/game_object.hpp"
#include "game/datapack/dp_a/ai_data_pack.hpp"
#include "game/leaf/leaf_mw/leaf_api_mw.hpp"
#include <windows.h>
#include <d3d9.h>
#include <bit>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <utility>
namespace {
template<class F> F Slot(void* o,std::size_t n) { return reinterpret_cast<F>((*static_cast<void***>(o))[n]); }
#define FIELD(T,F,O) static_assert(offsetof(T,F)==O)
struct Vector2 { std::uint32_t X,Y; };
struct Vector2Array { void* Vtable; Vector2* Items; std::int32_t Count; std::uint32_t Capacity; };
FIELD(Vector2Array,Vtable,0); FIELD(Vector2Array,Items,8); FIELD(Vector2Array,Count,0x10); FIELD(Vector2Array,Capacity,0x14);
struct Texture { std::uint8_t Unknown[0x78]; IDirect3DTexture9* Native; }; FIELD(Texture,Native,0x78);
struct Effect { std::uint8_t Unknown[0x68]; void* Native; }; FIELD(Effect,Native,0x68);
// D3DXEFFECT_DESC and D3DXPARAMETER_DESC, x64 SDK layouts.
struct EffectDesc { const char* Creator; UINT Parameters,Techniques,Functions; };
struct ParameterDesc { const char* Name; const char* Semantic; std::int32_t Class,Type; UINT Rows,Columns,Elements,Annotations,Members; DWORD Flags; UINT Bytes; };
FIELD(EffectDesc,Parameters,8); FIELD(ParameterDesc,Name,0); static_assert(sizeof(EffectDesc)==0x18 && sizeof(ParameterDesc)==0x38);
struct TextRecord { void* Texture; void* Shadow; std::uint8_t Unknown[0x10]; game_stl::WString Text; std::uint8_t Tail[0x10]; };
FIELD(TextRecord,Texture,0); FIELD(TextRecord,Shadow,8); FIELD(TextRecord,Text,0x20); static_assert(sizeof(TextRecord)==0x50);
struct TextRegistry { void* Vtable; TextRecord** Items; std::int32_t Count; std::uint32_t Capacity; };
FIELD(TextRegistry,Items,8); FIELD(TextRegistry,Count,0x10);
struct Bounds { float Center[3],Extent[3]; };
struct Matrix { float Row[3][4]; };
FIELD(Bounds,Center,0); FIELD(Bounds,Extent,0xc); FIELD(Matrix,Row,0);
struct VictoryState {
    void* Owner; std::uint64_t Zero08,Zero10,Zero18;
    std::uint8_t Flag20,Unwritten21[3]; std::uint32_t Zero24;
    std::uint64_t Invalid28,Zero30; std::uint32_t Zero38; std::uint16_t Flags3c;
    std::uint8_t Unwritten3e[2]; game_stl::Vector<game_stl::String> Strings;
    std::uint32_t Kind,Zero5c; void* VectorVtable; void* Items;
    std::uint64_t CountAndCapacity; std::uint16_t Flags78; std::uint8_t Flag7a;
};
FIELD(VictoryState,Owner,0); FIELD(VictoryState,Zero08,8); FIELD(VictoryState,Zero10,0x10); FIELD(VictoryState,Zero18,0x18);
FIELD(VictoryState,Flag20,0x20); FIELD(VictoryState,Zero24,0x24); FIELD(VictoryState,Invalid28,0x28); FIELD(VictoryState,Zero30,0x30);
FIELD(VictoryState,Zero38,0x38); FIELD(VictoryState,Flags3c,0x3c); FIELD(VictoryState,Strings,0x40); FIELD(VictoryState,Kind,0x58);
FIELD(VictoryState,Zero5c,0x5c); FIELD(VictoryState,VectorVtable,0x60); FIELD(VictoryState,Items,0x68); FIELD(VictoryState,CountAndCapacity,0x70);
FIELD(VictoryState,Flags78,0x78); FIELD(VictoryState,Flag7a,0x7a);
struct Object { std::uint8_t Unknown[0x298]; void* Type; }; FIELD(Object,Type,0x298);
void* Query(void* o,std::int32_t id) {
    // IRootClass / GameObjectClass primary slot 2, 140395ac0: pointer result.
    return Slot<void*(*)(void*,std::int32_t)>(o,2)(o,id);
}
struct StringRecord { std::uint64_t Unknown; game_stl::String First,Second; };
FIELD(StringRecord,First,8); FIELD(StringRecord,Second,0x28); static_assert(sizeof(StringRecord)==0x48);
struct StringOwner { std::uint8_t Unknown[0x18]; StringRecord** Items; std::int32_t Count; std::uint32_t Capacity; };
FIELD(StringOwner,Items,0x18); FIELD(StringOwner,Count,0x20); FIELD(StringOwner,Capacity,0x24);
void Heap_Free(void* p) {
    auto heap=(*reimpl::at<HANDLE(WINAPI*)()>(reimpl::Import::KERNEL32_GetProcessHeap))();
    (*reimpl::at<BOOL(WINAPI*)(HANDLE,DWORD,LPVOID)>(reimpl::Import::KERNEL32_HeapFree))(heap,0,p);
}
// PassRecordStruct: retained OcclusionRenderPassClass pointer, producer 14048a3e0.
struct PassRecord { std::uint8_t Color[16]; std::uint32_t Mode,Unknown; void* Pass; };
FIELD(PassRecord,Pass,0x18); static_assert(sizeof(PassRecord)==0x20);
struct PassArray { void* Vtable; PassRecord* Items; std::int32_t Count; std::uint32_t Capacity; };
FIELD(PassArray,Items,8); FIELD(PassArray,Count,0x10); FIELD(PassArray,Capacity,0x14);
struct LookupNode { LookupNode* Next; LookupNode* Previous; std::uintptr_t Key; void* Target; std::uint64_t* First; std::uint64_t* Last; };
FIELD(LookupNode,Previous,8); FIELD(LookupNode,Key,0x10); FIELD(LookupNode,Target,0x18); FIELD(LookupNode,First,0x20); FIELD(LookupNode,Last,0x28);
struct Lookup { LookupNode* Head; std::uint64_t Size; LookupNode** Buckets; std::uint8_t Unknown[0x10]; std::uint64_t Mask; };
FIELD(Lookup,Head,0); FIELD(Lookup,Buckets,0x10); FIELD(Lookup,Mask,0x28);
struct LookupOwner { std::uint8_t Unknown[0x150]; Lookup Low; std::uint8_t Middle[0x50]; Lookup High; };
FIELD(LookupOwner,Low,0x150); FIELD(LookupOwner,High,0x1d0);
std::uint32_t Count_Empty(Lookup* table,std::uintptr_t key,void* target) {
    // Planet/TacticalUnit/TacticalRegionAITargetLocationClass slots 0/1: 1401f92b0/1401f92c0.
    if(target) Slot<void(*)(void*)>(target,0)(target);
    const auto bucket=((key^0xdeadbeefULL)+(reinterpret_cast<std::uintptr_t>(target)^0xdeadbeefULL))&table->Mask;
    auto* n=table->Buckets[2*bucket+1]; auto* head=table->Head;
    if(n!=head) {
        auto* first=table->Buckets[2*bucket];
        for(;;) {
            if(key>=n->Key) {
                if(key>n->Key) { n=head; break; }
                const auto k=reinterpret_cast<std::uintptr_t>(n->Target),t=reinterpret_cast<std::uintptr_t>(target);
                if(t>=k) { if(t>k) n=head; break; }
            }
            if(n==first) { n=head; break; } n=n->Previous;
        }
    }
    if(!n) n=head;
    if(target) Slot<std::uint32_t(*)(void*)>(target,1)(target);
    std::uint32_t count=0;
    if(n!=table->Head) {
        const auto length=static_cast<std::uint64_t>((reinterpret_cast<std::intptr_t>(n->Last)-reinterpret_cast<std::intptr_t>(n->First))>>3);
        std::uint32_t index=0;
        if(length) do { if(*reinterpret_cast<std::uint8_t*>(n->First+index)==0) ++count; ++index; } while(static_cast<std::uint64_t>(index)<length);
    }
    return count;
}
struct StoryEvent { void* Vtable; std::uint8_t Unknown[0x34]; std::int32_t Kind; std::uint8_t Unknown40[0xc]; std::uint8_t Disabled,Active,Multiplayer,Triggered; };
FIELD(StoryEvent,Kind,0x3c); FIELD(StoryEvent,Disabled,0x4c); FIELD(StoryEvent,Active,0x4d); FIELD(StoryEvent,Multiplayer,0x4e); FIELD(StoryEvent,Triggered,0x4f);
struct StoryPlot { std::uint8_t Unknown[0x78]; StoryEvent** First; std::int32_t Count; std::uint8_t Middle[0x114]; StoryEvent** Other; std::int32_t OtherCount; };
FIELD(StoryPlot,First,0x78); FIELD(StoryPlot,Count,0x80); FIELD(StoryPlot,Other,0x198); FIELD(StoryPlot,OtherCount,0x1a0);
bool Check_Story_Event(StoryEvent* e,void* a,void* b) {
    if(!e || !e->Active || e->Disabled || e->Triggered) return false;
    const auto mode=*engine::modes::Manager_Field<std::int32_t,0x18>();
    if(mode!=0 && mode!=3 && !e->Multiplayer) return false;
    if(e->Kind!=0x3e) return false;
    // StoryEventClass slot 12, Enter 1404529f0/HeroMove 140452bb0: two pointers, AL.
    return Slot<bool(*)(void*,void*,void*)>(e,12)(e,b,a);
}
struct BehaviorOwner { std::uint8_t Unknown[0x28]; GameObjectClass* Owner; };
FIELD(BehaviorOwner,Owner,0x28);
#undef FIELD
}
namespace leaf {
void* DynamicVector_Vector2_Copy_OV(void* self,const void* source) {
    auto* d=static_cast<Vector2Array*>(self); auto* s=static_cast<const Vector2Array*>(source);
    reimpl::use_original_vtable(d,0x1407ff920); d->Items=nullptr; d->Count=0;
    d->Capacity=s->Capacity;
    const auto capacity=std::bit_cast<std::int32_t>(d->Capacity*2U)>>1;
    if(capacity) {
        const auto n=static_cast<std::uint64_t>(static_cast<std::int64_t>(capacity));
        if(d->Capacity&0x80000000U) {
            auto heap=(*reimpl::at<HANDLE(WINAPI*)()>(reimpl::Import::KERNEL32_GetProcessHeap))();
            d->Items=static_cast<Vector2*>((*reimpl::at<LPVOID(WINAPI*)(HANDLE,DWORD,SIZE_T)>(reimpl::Import::KERNEL32_HeapAlloc))(heap,0,n*8));
        } else {
            d->Items=static_cast<Vector2*>(reimpl::call<void*>(0x140769c9c,n>UINT64_MAX/8?UINT64_MAX:n*8));
            if(d->Items) for(std::uint64_t i=0;i<n;++i) d->Items[i]={0,0};
        }
        d->Capacity=(d->Capacity&0x80000000U)|(static_cast<std::uint32_t>(capacity)&0x7fffffffU);
        d->Count=0; auto count=s->Count;
        for(std::int32_t i=0;i<count;++i) { d->Items[i].X=s->Items[i].X; d->Items[i].Y=s->Items[i].Y; count=s->Count; }
        d->Count=count;
    }
    return d;
}
REIMPL_REPLACE(0x14007a820,leaf::DynamicVector_Vector2_Copy_OV);

bool alD3dTexture2D_Copy_Pixels_OV(void* self,void* destination) {
    auto* t=static_cast<Texture*>(self); D3DLOCKED_RECT locked;
    // IDirect3DTexture9 slots 19 LockRect, 17 GetLevelDesc, 20 UnlockRect.
    engine::graphics::frames::Barrier("texture_read");
    if(t->Native->LockRect(0,&locked,nullptr,0)!=0) return false;
    auto* pixels=static_cast<std::uint8_t*>(locked.pBits);
    if(t->Native) {
        D3DSURFACE_DESC desc;
        if(t->Native->GetLevelDesc(0,&desc)==0 && static_cast<std::int32_t>(desc.Height)>0) {
            const auto bytes=static_cast<std::int64_t>(std::bit_cast<std::int32_t>(desc.Width*4U));
            auto* out=static_cast<std::uint8_t*>(destination);
            for(std::uint32_t i=0;i<desc.Height;++i) { foundation::Move_Bytes(out,pixels,static_cast<std::uint64_t>(bytes)); out+=bytes; pixels+=locked.Pitch; }
        }
    }
    t->Native->UnlockRect(0); return true;
}
REIMPL_REPLACE(0x14018dbc0,leaf::alD3dTexture2D_Copy_Pixels_OV);
void ModelClass_World_Bounds_OV(void* self,void* output) {
    if(!output) return;
    auto* box=static_cast<Bounds*>(output);
    // ModelClass slots 11 140264920 writes bounds, 7 140264a60 returns matrix.
    Slot<void(*)(void*,Bounds*)>(self,11)(self,box);
    auto* m=Slot<const Matrix*(*)(void*)>(self,7)(self);
    const Bounds input=*box; Bounds result;
    for(int i=0;i<3;++i) {
        const auto* r=m->Row[i];
        result.Extent[i]=(std::fabs(input.Extent[0]*r[0])+std::fabs(r[1]*input.Extent[1]))+std::fabs(r[2]*input.Extent[2]);
        const float translated=input.Center[0]*r[0]+r[3];
        const float yz=r[2]*input.Center[2]+r[1]*input.Center[1];
        result.Center[i]=yz+translated;
    }
    box->Center[0]=result.Center[0]; box->Center[1]=result.Center[1]; box->Extent[0]=result.Extent[0];
    box->Center[2]=result.Center[2]; box->Extent[2]=result.Extent[2]; box->Extent[1]=result.Extent[1];
}
REIMPL_REPLACE(0x140264ab0,leaf::ModelClass_World_Bounds_OV);
std::int32_t Clear_Text_Records_OV() {
    return engine::text::Clear_Heap_Text_Records();
}
REIMPL_REPLACE(0x14026dbe0,leaf::Clear_Text_Records_OV);
std::uintptr_t Median_Of_Three_Pointers_OV(void** first,void** middle,void** last,std::uintptr_t(*compare)(const void*,const void*)) {
    // 1402998c0 establishes the comparator's two pointer arguments and AL predicate.
    // Rule 5: capture raw RAX because the final swap returns a pointer instead of the callback's residual RAX.
    auto result=compare(*middle,*first);
    if(static_cast<std::uint8_t>(result)) { result=reinterpret_cast<std::uintptr_t>(*first); const auto value=*middle; *middle=*first; *first=value; }
    result=compare(*last,*middle);
    if(static_cast<std::uint8_t>(result)) {
        const auto value=*last; *last=*middle; *middle=value;
        result=compare(value,*first);
        if(static_cast<std::uint8_t>(result)) { result=reinterpret_cast<std::uintptr_t>(*first); const auto previous=*middle; *middle=*first; *first=previous; }
    }
    return result;
}
REIMPL_REPLACE(0x140298d60,leaf::Median_Of_Three_Pointers_OV);
void* Victory_State_Construct_OV(void* self,void* owner,std::uint32_t kind) {
    return engine::modes::Construct_Victory_State(self,owner,kind);
}
REIMPL_REPLACE(0x140341850,leaf::Victory_State_Construct_OV);

float GameObject_Get_Bounds_Radius_OV(void* self) {
    void* team=Query(self,0x16); void* locomotor=Query(self,1);
    // LocomotorCommonClass slot 70 14013b7d0; team-container override 14017dc70, both AL.
    if(team && locomotor && Slot<bool(*)(void*)>(locomotor,70)(locomotor)) {
        float width,height;
        reimpl::original<void(*)(void*,float*,float*)>(0x140396850)(self,&width,&height);
        return foundation::Square_Root(width*width+height*height);
    }
    auto* type=static_cast<Object*>(self)->Type;
    return type?Scaled_Child_Value_KY_Entry(type):0.0f;
}
REIMPL_REPLACE(0x140397780,leaf::GameObject_Get_Bounds_Radius_OV);
// Native tutorial record cleanup: game/story/tutorial_state.cpp.
std::uint32_t Destroy_Pass_Record_Array_OV(void* self) {
    auto* s=static_cast<PassArray*>(self);
    if(s->Items) {
        if(s->Capacity&0x80000000U) HeapFree(GetProcessHeap(),0,s->Items);
        else {
            auto* cookie=reinterpret_cast<std::uint64_t*>(s->Items)-1;
            auto count=*cookie; auto* end=s->Items+count;
            while(count) {
                --end; --count;
                // OcclusionRenderPassClass slot 1 1401f92c0.
                if(end->Pass) Slot<std::uint32_t(*)(void*)>(end->Pass,1)(end->Pass);

            }
            foundation::Deallocate_Sized(cookie,*cookie*0x20+8);
        }
        s->Capacity&=0x80000000U; s->Items=nullptr; s->Count=0;
    }
    return 0;
}
REIMPL_REPLACE(0x14048a2d0,leaf::Destroy_Pass_Record_Array_OV);

bool StoryPlot_Check_Enter_Events_OV(void* self,void* a,void* b) {
    auto* s=static_cast<StoryPlot*>(self);
    for(std::int32_t i=0;i<s->Count;++i) if(Check_Story_Event(s->First[i],a,b)) return true;
    for(std::int32_t i=0;i<s->OtherCount;++i) if(Check_Story_Event(s->Other[i],a,b)) return true;
    return false;
}
REIMPL_REPLACE(0x14052ed20,leaf::StoryPlot_Check_Enter_Events_OV);
std::uint32_t Count_Empty_High_Target_Entries_OV(void* self,std::uintptr_t key,void* target) { return Count_Empty(&static_cast<LookupOwner*>(self)->High,key,target); }
REIMPL_REPLACE(0x140588760,leaf::Count_Empty_High_Target_Entries_OV);
std::uint32_t Count_Empty_Low_Target_Entries_OV(void* self,std::uintptr_t key,void* target) { return Count_Empty(&static_cast<LookupOwner*>(self)->Low,key,target); }
REIMPL_REPLACE(0x140588980,leaf::Count_Empty_Low_Target_Entries_OV);
void* Create_Planet_Evaluator_For_Object_OV(void* owner,void* object) {
    if(!object || !Query(object,3)) return nullptr;
    void* memory=game_stl::Game_New(0xe8); if(!memory) return nullptr;
    void* result=Construct_Planet_Perceptual_Evaluator(memory,owner); if(!result) return nullptr;
    // PlanetPerceptualEvaluatorClass slots 9 140661da0 (object pointer), 8 14065f7b0 (this only).
    Slot<void(*)(void*,void*)>(result,9)(result,object); Slot<void(*)(void*)>(result,8)(result); return result;
}
REIMPL_REPLACE(0x14065a900,leaf::Create_Planet_Evaluator_For_Object_OV);
}
