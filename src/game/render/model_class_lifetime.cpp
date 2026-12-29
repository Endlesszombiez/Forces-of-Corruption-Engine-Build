#include "game/leaf/leaf_f/leaf_f.hpp"
#include "game/leaf/leaf_rb/leaf_api_rb.hpp"
#include "game/leaf/leaf_os/leaf_api_os.hpp"
#include "game/render/model_class.hpp"
#include "game/leaf/leaf_api.hpp"
#include "core/hook.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <cstdlib>
#include <exception>
#include <stdexcept>
#include "game/foundation/memory.hpp"
#include "game/render/ref_count.hpp"
#include "game/render/renderable.hpp"
#include "game/render/multi_linked_list_member.hpp"
namespace {
using Byte=std::uint8_t;using U32=std::uint32_t;using U64=std::uint64_t;
template<class F> F Slot(void* p,std::size_t n){return reinterpret_cast<F>((*static_cast<void***>(p))[n]);}
#define FIELD(T,F,O) static_assert(offsetof(T,F)==O)
struct ModelReference { void* VTable; Byte Unknown08[0xb0]; void* Model; };
FIELD(ModelReference,VTable,0); FIELD(ModelReference,Model,0xb8);
struct AnimationRequest { Byte Storage[0x30]; };
static_assert(sizeof(AnimationRequest)==0x30);
// ModelClass RTTI, vtables 0x140859718 and 0x140859788.
struct Model {
    void* VTable; Byte Unknown08[8]; Byte Links[0x38]; ModelReference* Render;
    Byte Unknown50[0x18]; void* Resource; void* ResourceState;
    Byte Unknown78[0x38]; void* Animation; AnimationRequest Requests[3]; U32 Count;
};
FIELD(Model,VTable,0); FIELD(Model,Links,0x10); FIELD(Model,Render,0x48); FIELD(Model,Resource,0x68);
FIELD(Model,ResourceState,0x70); FIELD(Model,Animation,0xb0); FIELD(Model,Requests,0xb8); FIELD(Model,Count,0x148);
void Release(void*& object) {
    if(object) { engine::graphics::Release_Owned_Render_Reference(static_cast<RefCountClass*>(object)); object=nullptr; }
}
#undef FIELD
struct Pending_Clone {void* Model;Pending_Clone* Next;void* Unlinked;};
Pending_Clone* pending_clones=nullptr;
void Forget_Clone(Pending_Clone* node) noexcept{auto** at=&pending_clones;while(*at&&*at!=node)at=&(*at)->Next;if(*at){*at=node->Next;foundation::Deallocate_Sized(node,sizeof(Pending_Clone));}}
}
namespace engine::graphics {
void Drain_Pending_Model_Construction(){while(auto* p=pending_clones){if(p->Unlinked){Slot<void(*)(void*)>(p->Unlinked,3)(p->Unlinked);p->Unlinked=nullptr;}leaf::Model_Delete_RP(p->Model,0);foundation::Deallocate(p->Model);Forget_Clone(p);}}
void* Construct_Configured_Model(void* context,void*(*create)(void*),void(*configure)(void*,void*,void*)) {
    Drain_Pending_Model_Construction();
    static const bool registered=[] {if(std::atexit(Drain_Pending_Model_Construction))throw std::runtime_error("Model cleanup registration failed");return true;}();(void)registered;
    auto* pending=static_cast<Pending_Clone*>(foundation::Allocate(sizeof(Pending_Clone)));
    void* memory;
    try{memory=foundation::Allocate(0x150);}catch(...){foundation::Deallocate_Sized(pending,sizeof(Pending_Clone));throw;}
    std::memset(memory,0,0x150);*pending={memory,pending_clones,nullptr};pending_clones=pending;
    try {
        leaf::ModelClass_Construct_RO(memory);
        pending->Unlinked=create(context);
        if(!pending->Unlinked){Drain_Pending_Model_Construction();return nullptr;}
        void* render=pending->Unlinked;
        // The link helper publishes the pointer before any callback/bounds work.
        pending->Unlinked=nullptr;
        leaf_f::Set_Owned_Object_Linked(static_cast<leaf_f::LinkedOwner*>(memory),static_cast<leaf_f::LinkedObject*>(render));
        configure(context,memory,render);Forget_Clone(pending);return memory;
    } catch(...) {auto failure=std::current_exception();Drain_Pending_Model_Construction();std::rethrow_exception(failure);}
}
std::size_t Pending_Model_Construction_Count() noexcept{std::size_t n=0;for(auto* p=pending_clones;p;p=p->Next)++n;return n;}
}
namespace leaf {
void* Model_Clone_RP(void* self,void* context) {
    engine::graphics::Drain_Pending_Model_Construction();
    static const bool registered=[] {if(std::atexit(engine::graphics::Drain_Pending_Model_Construction))throw std::runtime_error("Model cleanup registration failed");return true;}();(void)registered;
    auto* pending=static_cast<Pending_Clone*>(foundation::Allocate(sizeof(Pending_Clone)));
    void* memory;
    try{memory=foundation::Allocate(0x150);}catch(...){foundation::Deallocate_Sized(pending,sizeof(Pending_Clone));throw;}
    std::memset(memory,0,0x150);*pending={memory,pending_clones,nullptr};pending_clones=pending;
    try{void* result=Model_Copy_Construct_RG(memory,self,context);Forget_Clone(pending);return result;}
    catch(...){auto failure=std::current_exception();engine::graphics::Drain_Pending_Model_Construction();std::rethrow_exception(failure);}
}
REIMPL_REPLACE(0x140264150,leaf::Model_Clone_RP);

void* Model_Delete_RP(void* self,U32 flags) {
    auto* model=static_cast<Model*>(self);
    engine::graphics::Install_Model_Class_Tables(self);
    // signature from call site 0x140263e88: rcx member, edx still the entry flags, slot 1.
    Release(model->Resource);
    model->ResourceState=nullptr;
    if(model->Render) {
        engine::graphics::Invalidate_Renderable_Motion(model->Render);
        model->Render->Model=nullptr;
        // signature from call site 0x140263eaf: rcx member; edx flags only on the path with no preceding release.
        engine::graphics::Release_Owned_Render_Reference(reinterpret_cast<RefCountClass*>(model->Render));
        model->Render=nullptr;
    }
    Reset_Animation_State_RB(&model->Requests[0]); Reset_Animation_State_RB(&model->Requests[1]); Reset_Animation_State_RB(&model->Requests[2]);
    // signature from call site 0x140263ee9/f2d/f3c/f4b: rcx member only, slot 1, after direct calls.
    Release(model->Animation); model->Count=0;
    Reset_Animation_Request_OS(&model->Requests[2]); Reset_Animation_Request_OS(&model->Requests[1]); Reset_Animation_Request_OS(&model->Requests[0]);
    if(model->Animation) Slot<void(*)(void*)>(model->Animation,1)(model->Animation);
    if(model->Resource) Slot<void(*)(void*)>(model->Resource,1)(model->Resource);
    if(model->Render) Slot<void(*)(void*)>(model->Render,1)(model->Render);
    reinterpret_cast<MultiLinkedListMember*>(&model->Links)->MultiLinkedListMember::~MultiLinkedListMember();
    reinterpret_cast<RefCountClass*>(self)->RefCountClass::~RefCountClass();
    if(flags&1) foundation::Deallocate_Sized(self,0x150);
    return self;
}
REIMPL_REPLACE(0x140263e40,leaf::Model_Delete_RP);
}
