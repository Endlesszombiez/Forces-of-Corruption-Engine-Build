#include "asset_registration.hpp"
#include "asset_loading.hpp"
#include "unit_models.hpp"
#include "renderable_mesh.hpp"
#include "render_thread.hpp"
#include "game/foundation/trivial_vector_storage.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_oj/leaf_api_oj.hpp"
#include "game/leaf/leaf_pu/leaf_api_pu.hpp"
#include <cstring>
#include <limits>
#include <memory>
#include <stdexcept>
namespace engine::graphics {
namespace {
Asset_Manager* reserved_manager=nullptr;
using References=DynamicVectorClass<void*>;
void Reserve_Reference(References& v){
 if(v.ActiveCount<0||v.VectorMax<0||v.ActiveCount>v.VectorMax||(v.ActiveCount&&!v.Vector))throw std::out_of_range("Invalid asset reference array");
 if(v.ActiveCount==v.VectorMax){const auto capacity=static_cast<std::uint32_t>(v.VectorMax);foundation::resize_trivial_vector(&v,capacity+std::max(capacity/10,10u),false,true);}
}
void Retain(void* p){if(p)static_cast<RefCountClass*>(p)->AddRef();}
void Append(References& v,void* p){
 // Reserve before acquiring the reference: failed growth must not leak ownership.
 Reserve_Reference(v);Retain(p);v.Vector[v.ActiveCount++]=p;
}
void* Element(const References& v,std::int32_t i) noexcept{return i>=0&&i<v.ActiveCount?v.Vector[i]:nullptr;}
template<class F> F Slot(void* p,unsigned i){return reinterpret_cast<F>((*static_cast<void***>(p))[i]);}
const char* Name(void* p){return Slot<const char*(*)(void*)>(p,6)(p);}
bool Duplicate(const References& v,void* emitter,std::uint32_t& previous){
 bool unique=true;previous=1;for(int i=0;i<v.ActiveCount;++i){const auto* name=Name(emitter);const auto* other=Name(v.Vector[i]);if(!name||!other)throw std::invalid_argument("Null emitter name");previous=unique?1u:0u;unique=std::strcmp(other,name)!=0&&unique;}return !unique;
}
struct Release_Reference {void operator()(Renderable_Mesh* p)const{if(p)p->Release();}};
}
Asset_Load_Scope::Asset_Load_Scope(){leaf::Construct_Load_Context_OJ(Storage);Active=true;}
Asset_Load_Scope::~Asset_Load_Scope() noexcept(false){Clear();}
void Asset_Load_Scope::Clear(){
 if(!Active)return;auto& context=Get();auto* root=context.Root;context.Root=nullptr;
 try{leaf::Clear_Asset_PU(Storage);}catch(...){context.Root=root;throw;}
 if(root){try{root->Release();}catch(...){root->AddRef();context.Root=root;throw;}}
 context.Name.~basic_string();Active=false;
}
void Set_Load_Skeleton(void* p,void* skeleton) noexcept{
 // This folded setter is also used on a script record's pointer at +20.
 std::memcpy(static_cast<std::byte*>(p)+0x20,&skeleton,sizeof skeleton);
}
void* Get_Load_Skeleton(const void* p) noexcept{return static_cast<const Asset_Load_Context*>(p)->Renderable;}
void Set_Load_Root(void* p,void* value){
 auto& current=static_cast<Asset_Load_Context*>(p)->Root;auto* next=static_cast<RefCountClass*>(value);if(current==next)return;
 Retain(next);if(current){try{current->Release();}catch(...){current->AddRef();if(next)next->Release();throw;}}current=next;
}
void* Get_Load_Root(const void* p) noexcept{return static_cast<const Asset_Load_Context*>(p)->Root;}
void Add_Load_Renderable(void* p,void* value){Append(static_cast<Asset_Load_Context*>(p)->Renderables,value);}
std::int32_t Load_Renderable_Count(const void* p) noexcept{return static_cast<const Asset_Load_Context*>(p)->Renderables.ActiveCount;}
void* Get_Load_Renderable(const void* p,std::int32_t i) noexcept{return Element(static_cast<const Asset_Load_Context*>(p)->Renderables,i);}
void Add_Load_Animation(void* p,void* value){if(value)Append(static_cast<Asset_Load_Context*>(p)->Animations,value);}
void* Get_Load_Animation(const void* p,std::int32_t i) noexcept{return Element(static_cast<const Asset_Load_Context*>(p)->Animations,i);}
void Add_Load_Emitter(void* p,void* value){if(value)Append(static_cast<Asset_Load_Context*>(p)->Emitters,value);}
std::int32_t Load_Emitter_Count(const void* p) noexcept{return static_cast<const Asset_Load_Context*>(p)->Emitters.ActiveCount;}
void* Get_Load_Emitter(const void* p,std::int32_t i) noexcept{return Element(static_cast<const Asset_Load_Context*>(p)->Emitters,i);}
std::uintptr_t Add_Unique_Asset_Emitter(void* p,void* emitter){
 if(!emitter)return 0;Asset_Registration registration(*static_cast<Asset_Manager*>(p));auto& array=static_cast<Asset_Manager*>(p)->Emitters;std::uint32_t previous;if(Duplicate(array,emitter,previous))return previous;Append(array,emitter);return reinterpret_cast<std::uintptr_t>(array.Vector);
}
Asset_Registration::Asset_Registration(Asset_Manager& manager):Manager(&manager){if(reserved_manager)throw std::logic_error("Reentrant asset registration");reserved_manager=&manager;}
Asset_Registration::~Asset_Registration(){reserved_manager=nullptr;}
void Asset_Registration::Reserve_Renderable(){Reserve_Reference(Manager->Renderables);}
void Asset_Registration::Add_Renderable(void* value){if(value)Append(Manager->Renderables,value);}
bool Asset_Registration_Active(const void* manager)noexcept{return reserved_manager&&(!manager||reserved_manager==manager);}
void Require_Unreserved_Asset_Manager(const void* manager){if(Asset_Registration_Active(manager))throw std::logic_error("Asset manager is being registered");}
void Reserve_Asset_Renderable(Asset_Manager& manager){Asset_Registration registration(manager);registration.Reserve_Renderable();}
void Add_Asset_Renderable(Asset_Manager& manager,void* value){if(!value)return;Asset_Registration registration(manager);registration.Add_Renderable(value);}
void Add_Asset_Animation(Asset_Manager& manager,void* value){if(!value)return;Asset_Registration registration(manager);Append(manager.Animations,value);}
void Publish_Load_Context(Asset_Manager& manager,const Asset_Load_Context& context){
 Asset_Registration registration(manager);
 void* renderable=context.Root;void* emitter=nullptr;if(!renderable){if(context.Renderables.ActiveCount==1)renderable=Element(context.Renderables,0);else if(context.Emitters.ActiveCount==1)emitter=Element(context.Emitters,0);}
 const auto animation=Element(context.Animations,0);std::uint32_t ignored=0;if(emitter&&Duplicate(manager.Emitters,emitter,ignored))emitter=nullptr;
 // Reserve every affected array before changing any active count or reference.
 if(renderable)Reserve_Reference(manager.Renderables);if(emitter)Reserve_Reference(manager.Emitters);if(animation)Reserve_Reference(manager.Animations);
 if(renderable)Append(manager.Renderables,renderable);if(emitter)Append(manager.Emitters,emitter);if(animation)Append(manager.Animations,animation);
 units::Attach(context);
}
void* Clone_Asset_Renderable(void* p,const char* name){
 if(!name)return nullptr;auto& manager=*static_cast<Asset_Manager*>(p);for(auto* array:{&manager.Renderables,&manager.Emitters})for(int i=0;i<array->ActiveCount;++i){auto* object=array->Vector[i];if(!object)continue;const auto* text=Name(object);if(text&&_stricmp(name,text)==0)return Slot<void*(*)(void*)>(object,5)(object);}return nullptr;
}
HRESULT Load_Context_Mesh(Asset_Load_Context& context,ChunkReaderClass& reader,const Model_Load_Options& options) noexcept{
 if(!Is_Render_Thread())return D3DERR_INVALIDCALL;
 try{Reserve_Reference(context.Renderables);auto* raw=new Renderable_Mesh;raw->AddRef();std::unique_ptr<Renderable_Mesh,Release_Reference> mesh(raw);const auto status=Load_Renderable_Mesh(raw,reader,options);if(FAILED(status)){Add_Load_Renderable(&context,nullptr);return status;}Add_Load_Renderable(&context,raw);return status;}
 catch(const std::bad_alloc&){return E_OUTOFMEMORY;}catch(...){return E_FAIL;}
}
}
REIMPL_REPLACE(0x140149e20,engine::graphics::Set_Load_Skeleton);
REIMPL_REPLACE(0x140149e30,engine::graphics::Get_Load_Skeleton);
REIMPL_REPLACE(0x140149e40,engine::graphics::Set_Load_Root);
REIMPL_REPLACE(0x140149e90,engine::graphics::Get_Load_Root);
//149ea0 remains the existing owned AW compatibility entry; native callers use Add_Load_Renderable directly.
REIMPL_REPLACE(0x140149f20,engine::graphics::Load_Renderable_Count);
REIMPL_REPLACE(0x140149f30,engine::graphics::Get_Load_Renderable);
REIMPL_REPLACE(0x140149f50,engine::graphics::Add_Load_Animation);
REIMPL_REPLACE(0x140149fe0,engine::graphics::Get_Load_Animation);
REIMPL_REPLACE(0x14014a000,engine::graphics::Add_Load_Emitter);
REIMPL_REPLACE(0x14014a080,engine::graphics::Load_Emitter_Count);
REIMPL_REPLACE(0x14014a090,engine::graphics::Get_Load_Emitter);
REIMPL_REPLACE(0x140143190,engine::graphics::Add_Unique_Asset_Emitter);
REIMPL_REPLACE(0x1401440f0,engine::graphics::Clone_Asset_Renderable);
