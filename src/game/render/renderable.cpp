#include "game/render/renderable.hpp"
#include "tick_transforms.hpp"
#include "game/anim/animation_math.hpp"
#include "game/leaf/leaf_lv/leaf_api_lv.hpp"
#include "game/leaf/leaf_lz/leaf_api_lz.hpp"
#include "game/leaf/leaf_pm/leaf_api_pm.hpp"
#include "game/leaf/leaf_ow/leaf_api_ow.hpp"
#include "game/leaf/leaf_lk/leaf_api_lk.hpp"
#include "game/foundation/memory.hpp"
#include <cmath>
#include <cstring>
#include <cstdlib>
namespace {
template<class F>F Slot(void* p,std::size_t n){return (*reinterpret_cast<F**>(p))[n];}
template<class F>F Virtual_Slot(void* p,std::size_t n){return Slot<F>(p,n);}
struct Bounds {float Center[3],Extent[3];};
struct Matrix {float Row[3][4];};
struct CullNode {void* Owner;void* Previous;CullNode* Next;};
struct Renderable {
    void* VTable;std::uint8_t Pad08[0x20];CullNode* Nodes;
    std::uint8_t Flags,TransformFlags;std::uint8_t Pad32[6];
    float Transform[12],Relative[12];Bounds WorldBounds;Renderable* Parent;
};
}
namespace leaf {
void alRenderable_Update_Parent_LV(void* self) {
    void* parent = static_cast<Renderable*>(self)->Parent;
    if (parent != nullptr) {
        // alRenderable slot 15: this routine, or alHModel 14012c7c0.
        // Both update the ancestor chain; neither has a value return.
        Virtual_Slot<void (*)(void*)>(parent, 15)(parent);
    }
}
REIMPL_REPLACE(0x14012ef10, leaf::alRenderable_Update_Parent_LV);

void* alHModel_Get_Transform_LZ(void* self) {
    auto* object = static_cast<Renderable*>(self);
    if (object->Parent) {
        // alRenderable slot 15: 14012ef10 and alHModel 14012c7c0
        // both take only this. The return is ignored here.
        using Fn = std::uintptr_t (*)(void*);
        Slot<Fn>(object->Parent, 15)(object->Parent);
    }
    return object->Transform;
}
REIMPL_REPLACE(0x14013f890, leaf::alHModel_Get_Transform_LZ);

std::uintptr_t alBlob_Set_Transform_PM(void* self,const float* transform) {
    auto* s=static_cast<Renderable*>(self);
    if(s->TransformFlags&2) multiply_resource_transforms(transform,s->Relative,s->Transform);
    else for(int i=0;i<12;++i) s->Transform[i]=transform[i];
    if (auto* tick=engine::graphics::tick_transforms::writer) tick->Write(s->Transform,s->Parent);
    s->Flags|=0x10;
    auto result=reinterpret_cast<std::uintptr_t>(s->Parent);
    if(s->Parent && (s->Parent->Flags&0x40)) {
        result=Update_Renderable_Bounds_OW(self,nullptr);
        for(auto* node=s->Nodes;node;node=node->Next) {
            // CullSystemClass/TreeCullClass slot 4, 20f0a0: (this,node,bounds).
            result=Slot<std::uintptr_t(*)(void*,void*,const Bounds*)>(node->Owner,4)(node->Owner,node,&s->WorldBounds);
        }
    }
    return result;
}
REIMPL_REPLACE(0x14013f7c0,leaf::alBlob_Set_Transform_PM);

std::uintptr_t Update_Renderable_Bounds_OW(void* self, void* output) {
    auto* object = static_cast<Renderable*>(self); std::uintptr_t result = 0;
    // alRenderable parent slot 15: alHModel 12c7c0, base 12ef10; no additional arguments.
    // Their residual integer returns pass through when no output/transform is requested.
    if (object->Parent) result = Slot<std::uintptr_t (*)(void*)>(object->Parent, 15)(object->Parent);
    if (object->Flags & 0x10) {
        // alRenderable slot 10 writes local bounds (alHModel 12c660, mesh 14c4e0,
        // plane 7de490); slot 12 returns the world matrix (13f890).
        Slot<void (*)(void*, Bounds*)>(self, 10)(self, &object->WorldBounds);
        auto* matrix = Slot<Matrix* (*)(void*)>(self, 12)(self);
        result = reinterpret_cast<std::uintptr_t>(matrix);
        const Bounds local = object->WorldBounds; Bounds world;
        for (std::size_t i = 0; i < 3; ++i) {
            const auto& row = matrix->Row[i];
            world.Extent[i] = (std::fabs(row[0] * local.Extent[0]) + std::fabs(row[1] * local.Extent[1])) + std::fabs(row[2] * local.Extent[2]);
            world.Center[i] = (row[2] * local.Center[2] + row[1] * local.Center[1]) + (row[0] * local.Center[0] + row[3]);
        }
        object->WorldBounds = world; object->Flags &= 0xef;
    }
    if (output) {
        // Six dword copies in the original, ending with the zero-extended last dword in RAX.
        auto* words = static_cast<std::uint32_t*>(output);
        for (std::size_t i = 0; i < 3; ++i) std::memcpy(words + i, &object->WorldBounds.Center[i], 4);
        for (std::size_t i = 0; i < 3; ++i) std::memcpy(words + i + 3, &object->WorldBounds.Extent[i], 4);
        result = words[5];
    }
    return result;
}
REIMPL_REPLACE(0x14013fc40, leaf::Update_Renderable_Bounds_OW);

}
namespace engine::graphics {
bool Refresh_Renderable_Parent_Flag(void* object) {
    auto* p=static_cast<Renderable*>(object);
    if(p->Parent) Slot<void(*)(void*)>(p->Parent,15)(p->Parent);
    return (p->Flags[0]&2)!=0;
}
Renderable* Find_Renderable_Scene(Renderable* object) noexcept {
    auto** link=&object->Parent;
    for(auto* parent=*link;parent;parent=*link) {
        for(auto* type=parent->Runtime_Type();type;type=type->Parent)
            if(type==Scene_Renderable_Type()) return parent;
        // Runtime_Type can mutate the owning link. Advance from its live value,
        // matching 13fe60; a callback clearing that link is an unsafe boundary.
        link=&(*link)->Parent;
    }
    return nullptr;
}
void Initialize_Renderable_Fields(Renderable* p,bool preserve_flags){
    mesh_lifetime::End_Object(p,false); // cancel any observation of previous storage
    motion::Created(p->Transform);
    p->Flags[2]=preserve_flags?static_cast<std::uint8_t>(p->Flags[2]&0xfe):0;
    p->State=1;p->Flags[0]=0x10;p->Flags[1]=1;
    for(unsigned i=0;i<12;++i)p->Transform[i]=p->Relative[i]=(i%5==0)?1.0f:0.0f;
    p->Chain=nullptr;p->Cull_Link=nullptr;p->Parent=nullptr;p->Owner=nullptr;p->Enabled=1;p->Index=-1;
}
Renderable::Renderable(){Initialize_Renderable_Fields(this,false);World_Bounds={};}
const Renderable_Type* Renderable::Runtime_Type() const noexcept{return Base_Renderable_Type();}
std::uintptr_t Renderable::Set_Transform(const float* input){return leaf::alBlob_Set_Transform_PM(this,input);}
void* Renderable::Get_Transform(){return leaf::alHModel_Get_Transform_LZ(this);}
void Renderable::Update_Parent(){leaf::alRenderable_Update_Parent_LV(this);}
void Renderable::Set_Render_Flag(std::uint8_t value){Flags[1]=static_cast<std::uint8_t>((Flags[1]&0xbf)|(value<<6));}
Renderable_Bounds* Renderable::Cull_Bounds(){leaf::Update_Renderable_Bounds_OW(this,nullptr);return &World_Bounds;}
namespace {
using R=Renderable;
std::uint32_t Add(void* p){return static_cast<R*>(p)->RefCountClass::AddRef();}
std::uint32_t Release(void* p){return static_cast<R*>(p)->RefCountClass::Release();}
void Destroy(void* p){static_cast<R*>(p)->RefCountClass::Destroy();}
void* Delete(void* p,std::uint32_t f){leaf::Destroy_Al_Renderable_LK(p);if(f&1)foundation::Deallocate(p);return p;}
const Renderable_Type* Type(void*){return Base_Renderable_Type();}
void Empty(){} // Original table entries7/8/9/13/14 are verified RET-only.
// Slot 16 has both byte and full-width callers. Returning only AL
// leaves the high bytes of a hierarchy's accumulated hit undefined.
std::uint32_t False(void*,void*){return 0;}
std::uintptr_t Transform(void* p,const float* m){return leaf::alBlob_Set_Transform_PM(p,m);}
void* Matrix_Get(void* p){return leaf::alHModel_Get_Transform_LZ(p);}
void Parent(void* p){leaf::alRenderable_Update_Parent_LV(p);}
void Flag(void* p,std::uint8_t f){static_cast<R*>(p)->R::Set_Render_Flag(f);}
void* Delete_Member(void* p,std::uint32_t f){return Delete(static_cast<unsigned char*>(p)-0x10,f);}
void* Delete_Cull(void* p,std::uint32_t f){return Delete(static_cast<unsigned char*>(p)-0x20,f);}
void* Bounds_Get(void* p){auto* object=static_cast<unsigned char*>(p)-0x20;leaf::Update_Renderable_Bounds_OW(object,nullptr);return object+0x98;}
}
void** Base_Renderable_Table(){static void* t[]={reinterpret_cast<void*>(&Add),reinterpret_cast<void*>(&Release),reinterpret_cast<void*>(&Delete),reinterpret_cast<void*>(&Destroy),reinterpret_cast<void*>(&Type),reinterpret_cast<void*>(&_purecall),reinterpret_cast<void*>(&_purecall),reinterpret_cast<void*>(&Empty),reinterpret_cast<void*>(&Empty),reinterpret_cast<void*>(&Empty),reinterpret_cast<void*>(&_purecall),reinterpret_cast<void*>(&Transform),reinterpret_cast<void*>(&Matrix_Get),reinterpret_cast<void*>(&Empty),reinterpret_cast<void*>(&Empty),reinterpret_cast<void*>(&Parent),reinterpret_cast<void*>(&False),reinterpret_cast<void*>(&Flag)};return t;}
void** Base_Renderable_Member_Table(){static void* t[]={reinterpret_cast<void*>(&Delete_Member)};return t;}
void** Base_Renderable_Cull_Table(){static void* t[]={reinterpret_cast<void*>(&Delete_Cull),reinterpret_cast<void*>(&Bounds_Get)};return t;}
}
namespace leaf {
void* Construct_Al_Renderable_LK(void* self){
    auto* p=static_cast<engine::graphics::Renderable*>(self);
    // ABI constructor for legacy recovered derived classes. Actual native
    // derived objects use the C++ base constructor and owned compiler tables.
    ::new(self)RefCountClass;
    ::new(static_cast<MultiLinkedListMember*>(p))MultiLinkedListMember;
    *reinterpret_cast<void***>(p)=engine::graphics::Base_Renderable_Table();
    *reinterpret_cast<void***>(static_cast<MultiLinkedListMember*>(p))=engine::graphics::Base_Renderable_Member_Table();
    *reinterpret_cast<void***>(static_cast<engine::graphics::Cull_Interface*>(p))=engine::graphics::Base_Renderable_Cull_Table();
    engine::graphics::Initialize_Renderable_Fields(p,true);return self;
}
REIMPL_REPLACE(0x14013f590,leaf::Construct_Al_Renderable_LK);
void* Destroy_Al_Renderable_LK(void* self){auto* p=static_cast<engine::graphics::Renderable*>(self);p->Renderable::~Renderable();return *static_cast<void**>(self);}
REIMPL_REPLACE(0x14013f770,leaf::Destroy_Al_Renderable_LK);
void* Delete_Al_Renderable_LK(void* self,std::uint32_t flags){Destroy_Al_Renderable_LK(self);if(flags&1)foundation::Deallocate(self);return self;}
REIMPL_REPLACE(0x14013ffa0,leaf::Delete_Al_Renderable_LK);
}

namespace {const void* Base_Type(){return engine::graphics::Base_Renderable_Type();}}
REIMPL_REPLACE(0x14013b810,Base_Type);

namespace {
void* Delete_Cull_Interface(void* self,std::uint32_t flags){
    auto* p=static_cast<engine::graphics::Cull_Interface*>(self);p->Cull_Interface::~Cull_Interface();
    if(flags&1)foundation::Deallocate(self);return self;
}
}
REIMPL_REPLACE(0x14013ff70,Delete_Cull_Interface);

REIMPL_REPLACE(0x14013fc10,engine::graphics::Refresh_Renderable_Parent_Flag);
REIMPL_REPLACE(0x14013fe60,engine::graphics::Find_Renderable_Scene);
