#include "light_shadow.hpp"
#include "terrain_shadow_resources.hpp"
#include "terrain_shadow.hpp"
#include "light_source.hpp"
#include "hierarchy_model.hpp"
#include "model_access.hpp"
#include "game/foundation/memory.hpp"
#include "core/hook.hpp"
#include <bit>
#include <cmath>
#include <cstring>
#include <memory>
#include <stdexcept>
namespace engine::graphics {
namespace {
template<class F>F Slot(void* p,unsigned n){return reinterpret_cast<F>((*static_cast<void***>(p))[n]);}
void* Terrain(Renderable* p){auto* scene=Find_Renderable_Scene(p);return scene?*reinterpret_cast<void**>(reinterpret_cast<std::byte*>(scene)+0x208):nullptr;}
}
void* Light_Source::operator new(std::size_t n){return foundation::Allocate(n);}
void Light_Source::operator delete(void* p)noexcept{foundation::Deallocate(p);}
Light_Source::Light_Source():Inner_Angle(std::bit_cast<float>(0x3e32b8c3u)),Outer_Angle(std::bit_cast<float>(0x3eb2b8c3u)),Outer_Cosine(std::bit_cast<float>(0x3f7c1c61u)),Cone_Scale(1.f/(0x1.fe0d3cp-1f-std::cos(Outer_Angle*.5f))){}
Light_Source::Light_Source(const Light_Source& p):Light_Source(){
 Light_Name=p.Light_Name;On=p.On;Mode=p.Mode;std::memcpy(Color,p.Color,sizeof Color);Intensity=p.Intensity;Outer_Radius=p.Outer_Radius;Inner_Radius=p.Inner_Radius;Inner_Angle=p.Inner_Angle;Outer_Angle=p.Outer_Angle;Outer_Cosine=p.Outer_Cosine;Cone_Scale=p.Cone_Scale;Fade_Remaining=p.Fade_Remaining;Fade_Duration=p.Fade_Duration;Shadow_Size=p.Shadow_Size;Shadow_Flags=p.Shadow_Flags;Cache=p.Cache;Scale=p.Scale;
 // Original light copies reset the Renderable base, unlike hierarchy copies.
 if(p.Shadow){Shadow=new Terrain_Shadow_Blob;Shadow->AddRef();try{Set_Shadow_Active(Shadow,1);Refresh_Shadow();if(auto* t=Terrain(this))Attach_Terrain_Shadow(t,Shadow);}catch(...){Release_Shadow();throw;}}
}
void Light_Source::Release_Shadow(){if(!Shadow)return;if(auto* t=Terrain(this))Detach_Terrain_Shadow(t,Shadow);try{Shadow->Release();}catch(...){if(!Shadow->RefCount)Shadow->AddRef();throw;}Shadow=nullptr;}
Light_Source::~Light_Source(){Release_Shadow();}
void Light_Source::Destroy(){try{Release_Shadow();}catch(...){if(!RefCount)RefCount=1;throw;}delete this;}
const Renderable_Type* Light_Source::Runtime_Type()const noexcept{return Light_Renderable_Type();}
void* Light_Source::Clone(){return new Light_Source(*this);}
const char* Light_Source::Name()const noexcept{return Light_Name.c_str();}
float Light_Source::Local_Bounds(float* out){for(int i=0;i<3;++i){out[i]=0;out[i+3]=std::fabs(Outer_Radius*2.f)*.5f;}return out[4];}
std::uintptr_t Light_Source::Set_Transform(const float* p){auto result=Renderable::Set_Transform(p);Refresh_Shadow();return result;}
void Light_Source::Refresh_Shadow(){if(Shadow&&Find_Renderable_Scene(this))Update_Light_Shadow(this);}
void Light_Source::Attach_Scene(void* scene){if(!scene)throw std::invalid_argument("Null light scene");Slot<void(*)(void*,void*,std::uint32_t,void*)>(scene,27)(scene,this,1,scene);if(Shadow){Refresh_Shadow();if(auto* t=Terrain(this))Attach_Terrain_Shadow(t,Shadow);}}
void Light_Source::Detach_Scene(void* scene){if(!scene)throw std::invalid_argument("Null light scene");if(Shadow)if(auto* t=Terrain(this))Detach_Terrain_Shadow(t,Shadow);Slot<void(*)(void*,void*,std::uint32_t)>(scene,28)(scene,this,1);}
void Light_Source::Update(float elapsed){if(!(Fade_Remaining>0))return;Fade_Remaining-=elapsed;if(Fade_Remaining>0){Refresh_Shadow();return;}if(auto* scene=Find_Renderable_Scene(this))Slot<void(*)(void*,void*,std::uint32_t)>(scene,27)(scene,this,0);if(Parent){for(auto* type=Parent->Runtime_Type();type;type=type->Parent)if(type==Hierarchy_Type<Renderable_Type>()){static_cast<Hierarchy_Model*>(Parent)->Remove_Child(this);return;}}}
void* Construct_Light(void* p){return ::new(p)Light_Source;}
void* Copy_Light(void* p,const void* from){return ::new(p)Light_Source(*static_cast<const Light_Source*>(from));}
void* Destroy_Light(void* p){auto* light=static_cast<Light_Source*>(p);light->Release_Shadow();light->~Light_Source();return *static_cast<void**>(p);}
void* Delete_Light(void* p,std::uint32_t flags){Destroy_Light(p);if(flags&1)foundation::Deallocate(p);return p;}
}
namespace {
using L=engine::graphics::Light_Source;
void* Clone(void* p){return static_cast<L*>(p)->Clone();}
const char* Name(void* p){return static_cast<L*>(p)->Name();}
void Bounds(void* p,float* out){static_cast<L*>(p)->Local_Bounds(out);}
void Transform(void* p,const float* m){static_cast<L*>(p)->Set_Transform(m);}
void Attach(void* p,void* s){static_cast<L*>(p)->Attach_Scene(s);}
void Detach(void* p,void* s){static_cast<L*>(p)->Detach_Scene(s);}
void Update(void* p,float dt){static_cast<L*>(p)->Update(dt);}
void* Delete_Member(void* p,std::uint32_t f){return engine::graphics::Delete_Light(static_cast<std::byte*>(p)-0x10,f);}
void* Delete_Cull(void* p,std::uint32_t f){return engine::graphics::Delete_Light(static_cast<std::byte*>(p)-0x20,f);}
}
REIMPL_REPLACE(0x14014a0b0,engine::graphics::Construct_Light);
REIMPL_REPLACE(0x14014a200,engine::graphics::Copy_Light);
REIMPL_REPLACE(0x14014a840,engine::graphics::Destroy_Light);
REIMPL_REPLACE(0x14014ba30,engine::graphics::Delete_Light);
REIMPL_REPLACE(0x14014aa20,Clone);
REIMPL_REPLACE(0x14014aa60,Name);
REIMPL_REPLACE(0x14014aab0,Bounds);
REIMPL_REPLACE(0x14014acd0,Transform);
REIMPL_REPLACE(0x14014ab40,Attach);
REIMPL_REPLACE(0x14014abb0,Detach);
REIMPL_REPLACE(0x14014ac20,Update);
REIMPL_REPLACE(0x14014ba14,Delete_Member);
REIMPL_REPLACE(0x14014ba20,Delete_Cull);
