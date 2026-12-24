#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_rb/leaf_api_rb.hpp"
#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
#include "game/render/model_class.hpp"
#include "game/leaf/leaf_api.hpp"
#include "core/hook.hpp"
#include <cstddef>
#include <cstdint>
#include "game/statics/msvc_stl.hpp"
namespace {
template<class F> F Slot(void* p,std::size_t n){return reinterpret_cast<F>((*static_cast<void***>(p))[n]);}
#define OFF(T,F,O) static_assert(offsetof(T,F)==O)
#define FIELD(T,F,O) OFF(T,F,O)
struct Record30 {std::uint8_t Bytes[0x30];};
struct ParentRef {std::uint8_t Pad[0xb8];void* Parent;};
struct AnimationStateRO {
    void* Resource; std::uint32_t Id,Group,Mode,Index; float Frame,Speed;
    std::uint8_t Fading; std::uint8_t pad21[3]; float FadeDuration,FadeRemaining,FadeValue;
};
OFF(AnimationStateRO,Resource,0); OFF(AnimationStateRO,Id,8); OFF(AnimationStateRO,Group,0xc);
OFF(AnimationStateRO,Mode,0x10); OFF(AnimationStateRO,Index,0x14); OFF(AnimationStateRO,Frame,0x18);
OFF(AnimationStateRO,Speed,0x1c); OFF(AnimationStateRO,Fading,0x20); OFF(AnimationStateRO,FadeDuration,0x24);
OFF(AnimationStateRO,FadeRemaining,0x28); OFF(AnimationStateRO,FadeValue,0x2c); static_assert(sizeof(AnimationStateRO)==0x30);
struct ModelRO {
    void* Vtable; std::uint32_t RefCount; std::uint8_t pad0c[4]; void* RefVtable; std::uint64_t RefData;
    std::uint64_t State20,State28,State30,State38; float Scale; std::uint8_t pad44[4];
    void* RenderObject; std::uint64_t State50,State58; std::uint32_t State60; std::uint8_t pad64[4];
    void* Ref68; std::uint64_t State70; float Red,Green,Blue,Alpha;
    std::int32_t Index; std::uint8_t Flag; std::uint8_t pad8d[3]; std::uint64_t State90;
    std::uint32_t State98; float RadiusX,RadiusY,RadiusZ; std::int64_t Key; void* Animations;
    AnimationStateRO Current,Previous,Overlay; float Time;
};
OFF(ModelRO,RefCount,8); OFF(ModelRO,RefVtable,0x10); OFF(ModelRO,RefData,0x18);
OFF(ModelRO,State20,0x20); OFF(ModelRO,State28,0x28); OFF(ModelRO,State30,0x30); OFF(ModelRO,State38,0x38);
OFF(ModelRO,Scale,0x40); OFF(ModelRO,RenderObject,0x48); OFF(ModelRO,State50,0x50); OFF(ModelRO,State58,0x58);
OFF(ModelRO,State60,0x60); OFF(ModelRO,Ref68,0x68); OFF(ModelRO,State70,0x70);
OFF(ModelRO,Red,0x78); OFF(ModelRO,Green,0x7c); OFF(ModelRO,Blue,0x80); OFF(ModelRO,Alpha,0x84);
OFF(ModelRO,Index,0x88); OFF(ModelRO,Flag,0x8c); OFF(ModelRO,State90,0x90); OFF(ModelRO,State98,0x98);
OFF(ModelRO,RadiusX,0x9c); OFF(ModelRO,RadiusY,0xa0); OFF(ModelRO,RadiusZ,0xa4); OFF(ModelRO,Key,0xa8);
OFF(ModelRO,Animations,0xb0); OFF(ModelRO,Current,0xb8); OFF(ModelRO,Previous,0xe8); OFF(ModelRO,Overlay,0x118); OFF(ModelRO,Time,0x148);
struct Model { void* Vtable; std::uint32_t RefCount; std::uint8_t Pad0c[4]; void* SecondaryVtable; void* Owner; std::uint32_t Parameters[8]; std::uint32_t Type; std::uint8_t Pad44[4]; void* Render; void* Context; std::uint32_t Position[3]; std::uint8_t Pad64[4]; void* Field68; void* Field70; std::uint32_t Values78[4]; std::int32_t Index; std::uint8_t Flag; std::uint8_t Pad8d[3]; void* Field90; std::uint32_t Field98; float Extent[3]; std::int64_t Invalid; void* Shared; Record30 Animation[3]; std::uint32_t State; };
FIELD(Model,RefCount,8); FIELD(Model,SecondaryVtable,0x10); FIELD(Model,Owner,0x18); FIELD(Model,Parameters,0x20); FIELD(Model,Type,0x40); FIELD(Model,Render,0x48); FIELD(Model,Context,0x50); FIELD(Model,Position,0x58); FIELD(Model,Field68,0x68); FIELD(Model,Field70,0x70); FIELD(Model,Values78,0x78); FIELD(Model,Index,0x88); FIELD(Model,Flag,0x8c); FIELD(Model,Field90,0x90); FIELD(Model,Field98,0x98); FIELD(Model,Extent,0x9c); FIELD(Model,Invalid,0xa8); FIELD(Model,Shared,0xb0); FIELD(Model,Animation,0xb8); FIELD(Model,State,0x148);
#undef OFF
#undef FIELD
}
namespace leaf {
void* ModelClass_Construct_RO(void* self) {
    auto* model=static_cast<ModelRO*>(self);
    engine::graphics::Install_Model_Class_Tables(self); model->RefCount=0;
    model->Scale=1.0f; model->RefData=0;
    model->RenderObject=nullptr; model->State58=0; model->State60=0; model->State50=0; model->Ref68=nullptr;
    model->RadiusY=2.0f; model->RadiusZ=2.0f; model->RadiusX=2.0f;
    model->RadiusX=model->RadiusX*0.5f; model->State70=0;
    model->Red=1.0f; model->Green=1.0f; model->RadiusY=model->RadiusY*0.5f;
    model->Blue=1.0f; model->Alpha=0.0f; model->Index=-1; model->Flag=0;
    model->State90=0; model->State98=0; model->Key=-1; model->RadiusZ=model->RadiusZ*0.5f;
    model->Animations=nullptr; Init_Record30_Default(&model->Current); Init_Record30_Default(&model->Previous); Init_Record30_Default(&model->Overlay);
    model->Time=0.0f; void* memory=game_stl::Game_New(0x1660);
    void* animations=memory?Construct_Model_Anims_List_KX(memory):nullptr;
    if(model->Animations!=animations) {
        // signature from call sites 140263bbc/3bd1: RCX reference only, slots 1/0; results unused.
        if(model->Animations) Slot<void(*)(void*)>(model->Animations,1)(model->Animations);
        model->Animations=animations; if(animations) Slot<void(*)(void*)>(animations,0)(animations);
    }
    Reset_Animation_State_RB(&model->Current); Reset_Animation_State_RB(&model->Previous); Reset_Animation_State_RB(&model->Overlay);
    if(model->Ref68) {
        // signature from call site 140263c03: RCX member only, slot 1; result unused.
        Slot<void(*)(void*)>(model->Ref68,1)(model->Ref68); model->Ref68=nullptr;
    }
    model->State20=0; model->State28=0; model->State30=0; model->State38=0; return self;
}
REIMPL_REPLACE(0x140263a20,leaf::ModelClass_Construct_RO);

void* Model_Copy_Construct_RG(void* self,void* source,void* context) {
    auto* s=static_cast<Model*>(self); auto* from=static_cast<Model*>(source);
    engine::graphics::Install_Model_Class_Tables(s); s->RefCount=0;
    s->Owner=nullptr;
    s->Type=from->Type; s->Render=nullptr; s->Context=nullptr;
    for(int i=0;i<3;++i) s->Position[i]=from->Position[i];
    s->Field68=nullptr; s->Field70=nullptr;
    for(int i=0;i<4;++i) s->Values78[i]=from->Values78[i];
    s->Extent[1]=2; s->Extent[2]=2; s->Extent[0]=2;
    s->Index=-1; s->Flag=0; s->Field90=nullptr; s->Extent[0]*=0.5f;
    s->Field98=0; s->Invalid=-1; s->Extent[1]*=0.5f; s->Extent[2]*=0.5f; s->Shared=nullptr;
    for(auto& animation:s->Animation) Init_Record30_Default(&animation);
    s->State=0;
    if(from->Render) {
        // signature from call site 0x1402638eb: RCX source render, slot 5 RAX cloned object.
        void* cloned=Slot<void*(*)(void*)>(from->Render,5)(from->Render);
        if(s->Render!=cloned) {
            // signature from call site 0x140263902: RCX old reference, RDX its vtable loaded explicitly; slot 1.
            if(s->Render) { void* old=s->Render; Slot<void(*)(void*,void**)>(old,1)(old,*static_cast<void***>(old)); }
            s->Render=cloned;
            // signature from call site 0x140263914: RCX cloned reference; slot 0, other registers volatile.
            if(cloned) Slot<void(*)(void*)>(cloned,0)(cloned);
        }
        static_cast<ParentRef*>(s->Render)->Parent=self;
        void* receiver=s->Render; auto setter=Slot<void(*)(void*,void*)>(receiver,11);
        // signature from call site 0x14026392f: RCX source render, slot 12 RAX transform pointer.
        void* transform=Slot<void*(*)(void*)>(from->Render,12)(from->Render);
        // signature from call site 0x140263938: RCX clone, RDX returned transform; slot 11.
        setter(receiver,transform);
    } else if(s->Render) {
        // signature from call site 0x14026394e: RCX old reference only; slot 1.
        Slot<void(*)(void*)>(s->Render,1)(s->Render); s->Render=nullptr;
    }
    Refresh_Model_Bounds_PC(self); void* shared=from->Shared;
    if(shared) {
        if(s->Shared!=shared) {
            // signature from call site 0x14026397d: RCX old reference only; slot 1.
            if(s->Shared) Slot<void(*)(void*)>(s->Shared,1)(s->Shared);
            s->Shared=shared;
            // signature from call site 0x140263990: RCX new reference only; slot 0.
            Slot<void(*)(void*)>(shared,0)(shared);
        }
    } else if(s->Shared) {
        // signature from call site 0x14026399c: RCX old reference only; slot 1.
        Slot<void(*)(void*)>(s->Shared,1)(s->Shared); s->Shared=nullptr;
    }
    s->Context=context;
    for(auto& animation:s->Animation) Reset_Animation_State_RB(&animation);
    for(int i=0;i<8;++i) s->Parameters[i]=from->Parameters[i];
    return self;
}
REIMPL_REPLACE(0x140263760,leaf::Model_Copy_Construct_RG);
}
