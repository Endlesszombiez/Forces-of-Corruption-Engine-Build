#include "game/render/effect_object.hpp"
#include "material_frame.hpp"
#include "game/render/effect_lifecycle.hpp"
#include "game/foundation/memory.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_mu/leaf_api_mu.hpp"
#include "game/leaf/leaf_oz/leaf_api_oz.hpp"
#include <cstring>
#include <new>
namespace engine::graphics {
namespace {
constexpr Effect_Runtime_Type shader_type{0,nullptr};
constexpr Effect_Runtime_Type effect_type{0,&shader_type};
}
const Effect_Runtime_Type* Effect_Type() noexcept {return &effect_type;}
const Effect_Runtime_Type* Shader_Instance_Type() noexcept {return &shader_type;}
void* Delete_Effect_Object(void* owner,std::uint64_t flags) {
    static_cast<alD3dEffect*>(owner)->alD3dEffect::~alD3dEffect();
    if(flags&1)foundation::Deallocate_Sized(owner,sizeof(alD3dEffect));
    return owner;
}
void* Delete_Effect_Membership(void* member,std::uint32_t flags) {return Delete_Effect_Object(static_cast<std::byte*>(member)-0x10,flags);}
void* Delete_Effect_Resource(void* resource,std::uint64_t flags) {return Delete_Effect_Object(static_cast<std::byte*>(resource)-0x30,flags);}
}
void* alD3dEffect::operator new(std::size_t bytes) {return foundation::Allocate(bytes);}
void alD3dEffect::operator delete(void* block) noexcept {foundation::Deallocate_Sized(block,sizeof(alD3dEffect));}
alD3dEffect::alD3dEffect():Phase(3),Processing(0),Context(nullptr),Name{},Effect(nullptr),Technique(nullptr),Software_Processing(0),CPU_Skinning(0),Lod(0),Index(-1),Visible_Passes(0),Cleanup_Pass(-1),State(0),Cache(nullptr),Saved_Fog(0),Bindings{},Textures{engine::graphics::Effect_Texture_Vector_Vtable(),nullptr,0,0},Invalid(-1),Parameters{},Filename{},File_Context(nullptr),File_Generation(0),Source(nullptr),Cached{},Tail{} {
    engine::graphics::materials::effect.Register(this);
    leaf::Construct_D3dResource_Linked(&Resource);Resource.Methods=&engine::graphics::Effect_Resource_Methods;
    Name.Capacity=Filename.Capacity=15;
    engine::graphics::Clear_Effect_Bindings(this);
    ++*engine::graphics::Effect_Instance_Count_Field();
}
alD3dEffect::~alD3dEffect() {
    engine::graphics::Destroy_Effect_Contents(this);
    engine::graphics::Unlink_Resource(&Resource);
    // Native membership/refcount base destructors finish teardown and install
    // their owned tables; no original intermediate base table is needed.
}
const engine::graphics::Effect_Runtime_Type* alD3dEffect::Runtime_Type() const noexcept {return engine::graphics::Effect_Type();}
std::uintptr_t alD3dEffect::Reserved_Result() const noexcept {return 0;}
const char* alD3dEffect::Name_Text() const noexcept {return Name.c_str();}
bool alD3dEffect::Uses_CPU_Skinning() const noexcept {return CPU_Skinning==1;}
std::uint32_t alD3dEffect::Begin(void* a,void* b) {unsigned passes=0;return SUCCEEDED(engine::graphics::Begin_Effect_Rendering(this,a,b,&passes))?passes:0;}
std::int32_t alD3dEffect::Begin_Pass(std::uint32_t pass) {return engine::graphics::Begin_Effect_Pass(this,pass);}
std::int32_t alD3dEffect::End_Pass() {return engine::graphics::End_Effect_Pass(this);}
std::uintptr_t alD3dEffect::End() {return static_cast<std::uint32_t>(engine::graphics::End_Effect_Rendering(this));}
void alD3dEffect::Set_Context(void* context) noexcept {Context=context;}
std::uint32_t alD3dEffect::Generation() const noexcept {return File_Generation;}
std::int32_t alD3dEffect::Parameter_Count() const noexcept {return 0;}
std::int32_t alD3dEffect::Instance_Index() const noexcept {return -1;}
const char* alD3dEffect::Parameter_Name(std::int32_t) const noexcept {return nullptr;}
std::int32_t alD3dEffect::Find_Parameter(const char* name) {return leaf::alD3dEffect_Find_Parameter_OZ(this,name);}
void alD3dEffect::Set_Parameter() {}
void alD3dEffect::Set_Texture_Parameter() {}
void alD3dEffect::Set_Vector_Parameter() {}
void alD3dEffect::Set_Matrix_Parameter() {}
void alD3dEffect::Apply_Parameters() {}
void alD3dEffect::Restore_Parameters() {}
namespace leaf {
void* Construct_D3d_Effect_QI(void* self) {return ::new(self) alD3dEffect;}
void* alD3dEffect_Destroy_MU(void* self) {
    static_cast<alD3dEffect*>(self)->alD3dEffect::~alD3dEffect();
    // Original returns its final RefCountClass table. Native base teardown
    // leaves the corresponding owned table in the same storage.
    void* table;std::memcpy(&table,self,sizeof(table));return table;
}
std::int32_t alD3dEffect_Find_Parameter_OZ(void* self,const char* name) {
    using Count=std::int32_t(*)(void*);using Name=const char*(*)(void*,std::int32_t);
    auto slot=[&]<class F>(std::size_t n){return reinterpret_cast<F>((*static_cast<void***>(self))[n]);};
    for(std::int32_t index=0;index<slot.template operator()<Count>(14)(self);++index)
        if(_stricmp(slot.template operator()<Name>(16)(self,index),name)==0)return index;
    return -1;
}
}
REIMPL_REPLACE(0x1401ae0f0,leaf::Construct_D3d_Effect_QI);
REIMPL_REPLACE(0x1401ae250,leaf::alD3dEffect_Destroy_MU);
REIMPL_REPLACE(0x1401b14e0,engine::graphics::Delete_Effect_Object);
REIMPL_REPLACE(0x1401b1484,engine::graphics::Delete_Effect_Membership);
REIMPL_REPLACE(0x1401b1490,engine::graphics::Delete_Effect_Resource);
REIMPL_REPLACE(0x1401b1590,engine::graphics::Effect_Type);
REIMPL_REPLACE(0x1401b5640,leaf::alD3dEffect_Find_Parameter_OZ);
