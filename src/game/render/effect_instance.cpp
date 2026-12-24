#include "game/application/development_session.hpp"
#include "game/render/render_state.hpp"
#include <cstdio>
#include "game/render/effect_instance.hpp"
#include "game/render/effect_bindings.hpp"
#include "game/foundation/memory.hpp"
#include "core/hook.hpp"
#include <cstring>
#include <cstdlib>
#include <new>
namespace leaf {std::uint32_t crc32_bytes_Entry(const void*,std::uint32_t,std::uint32_t);}
namespace game {std::uint32_t crc32_words(const void*,std::uint32_t,std::uint32_t) noexcept;}
namespace {
template<class F> F Slot(void* p,unsigned index){return reinterpret_cast<F>((*static_cast<void***>(p))[index]);}
void Trace_Planet_Material(alD3dEffectInstance* self,std::uint32_t passes){
 static const bool enabled=engine::development::Background()&&!engine::development::Environment("EAW_FORK_CAPTURE_FRAME").empty();
 static unsigned count=0;if(!enabled||count>=8)return;
 const auto* name=self->Name_Text();if(!name||(_stricmp(name,"PLANET")&&_stricmp(name,"Planet.fx")&&_stricmp(name,"data/art/shaders/Planet.fx")))return;
 ++count;auto* effect=self->Effect;
 std::fprintf(stderr,"Fork planet material: draw=%u instance=%p effect=%s passes=%u lod=%d visible_passes=%u\n",count,self,name,passes,effect->Lod,effect->Visible_Passes);
 for(int i=0;i<self->Parameter_Count();++i){auto* p=self->Parameters.First[i];const auto kind=p->Methods->Type(p);const auto* parameter=self->Parameter_Name(i);
  if(kind==6){auto* t=reinterpret_cast<engine::graphics::Instance_Texture_Parameter*>(p);auto* gpu=t->Texture?Slot<void*(*)(void*)>(t->Texture,7)(t->Texture):nullptr;std::fprintf(stderr,"Fork planet texture: parameter=%s handle=%p name=%s texture=%p gpu=%p\n",parameter?parameter:"<missing>",p->Handle,t->Name.c_str(),t->Texture,gpu);}
  else if(kind>=0&&kind<=3){float v[4]{};std::memcpy(v,reinterpret_cast<const char*>(p)+0x18,(kind+1)*4);std::fprintf(stderr,"Fork planet value: parameter=%s handle=%p kind=%d value=%.6g,%.6g,%.6g,%.6g\n",parameter?parameter:"<missing>",p->Handle,kind,v[0],v[1],v[2],v[3]);}
 }
 const auto* ambient=engine::graphics::Lighting_Field<float,0x140a70080>();const auto* diffuse=engine::graphics::Lighting_Field<float,0x140a700b8>();
 std::fprintf(stderr,"Fork planet lights: ambient=%.6g,%.6g,%.6g,%.6g diffuse=%.6g,%.6g,%.6g,%.6g\n",ambient[0],ambient[1],ambient[2],ambient[3],diffuse[0],diffuse[1],diffuse[2],diffuse[3]);std::fflush(stderr);
}
[[noreturn]] void Abstract_Render(){_purecall();std::abort();}
}
namespace engine::graphics {
const Effect_Runtime_Type* Effect_Instance_Type() noexcept {static const Effect_Runtime_Type type{0,Shader_Instance_Type()};return &type;}
void* Find_Effect_Parameter_Handle_Hash(void* owner,std::uint32_t hash){auto* effect=*reinterpret_cast<void**>(static_cast<std::byte*>(owner)+0x68);struct Description{const char* Creator;unsigned Parameters,Techniques,Functions;};Description desc{};if(FAILED(Slot<HRESULT(*)(void*,Description*)>(effect,3)(effect,&desc)))return nullptr;for(unsigned i=0;i<desc.Parameters;++i){auto* handle=Slot<void*(*)(void*,void*,unsigned)>(effect,8)(effect,nullptr,i);Effect_Parameter_Description detail{};if(SUCCEEDED(Slot<HRESULT(*)(void*,void*,Effect_Parameter_Description*)>(effect,4)(effect,handle,&detail))&&leaf::crc32_bytes_Entry(detail.Name,static_cast<unsigned>(std::strlen(detail.Name)),0)==hash)return handle;}return nullptr;}
}
void* ValShaderInstance::operator new(std::size_t n){return foundation::Allocate(n);}void ValShaderInstance::operator delete(void* p) noexcept{foundation::Deallocate(p);}
ValShaderInstance::ValShaderInstance() noexcept:Phase(3),Processing(0),Context(nullptr){}
ValShaderInstance::ValShaderInstance(const ValShaderInstance& source) noexcept:RefCountClass(),MultiLinkedListMember(),Phase(source.Phase),Processing(source.Processing),Context(source.Context){}
ValShaderInstance::~ValShaderInstance()=default;
const engine::graphics::Effect_Runtime_Type* ValShaderInstance::Runtime_Type() const noexcept{return engine::graphics::Shader_Instance_Type();}
ValShaderInstance* ValShaderInstance::Clone(){return nullptr;}
const char* ValShaderInstance::Name_Text() const noexcept{return "UnNamed";}
bool ValShaderInstance::Uses_CPU_Skinning() const noexcept{return false;}
std::uint32_t ValShaderInstance::Begin(void*,void*){Abstract_Render();}std::int32_t ValShaderInstance::Begin_Pass(std::uint32_t){Abstract_Render();}std::int32_t ValShaderInstance::End_Pass(){Abstract_Render();}std::uintptr_t ValShaderInstance::End(){Abstract_Render();}
void ValShaderInstance::Set_Context(void* p) noexcept{Context=p;}std::uint32_t ValShaderInstance::Generation() const noexcept{return 0;}std::int32_t ValShaderInstance::Parameter_Count() const noexcept{return 0;}std::int32_t ValShaderInstance::Parameter_Type(std::int32_t){return -1;}const char* ValShaderInstance::Parameter_Name(std::int32_t){return nullptr;}
std::int32_t ValShaderInstance::Find_Parameter(const char* name){for(int i=0;i<Parameter_Count();++i)if(_stricmp(Parameter_Name(i),name)==0)return i;return -1;}
// Six exact RET base methods; concrete instances override every setter.
void ValShaderInstance::Set_Float(std::int32_t,float){}void ValShaderInstance::Set_Vector2(std::int32_t,const void*){}void ValShaderInstance::Set_Vector3(std::int32_t,const void*){}void ValShaderInstance::Set_Vector4(std::int32_t,const void*){}void ValShaderInstance::Set_Int(std::int32_t,const void*){}void ValShaderInstance::Set_Texture(std::int32_t,void*){}
alD3dEffectInstance::alD3dEffectInstance() noexcept:Effect(nullptr),Parameters{},Zero(0),Cached_Generation(0),Key_Hash(0){}
alD3dEffectInstance::alD3dEffectInstance(const alD3dEffectInstance& source):ValShaderInstance(source),Effect(source.Effect),Parameters{},Zero(0),Cached_Generation(source.Cached_Generation),Key_Hash(source.Key_Hash){
 if(Effect)Effect->AddRef();try{const auto count=source.Parameters.First?source.Parameters.Last-source.Parameters.First:0;if(count){auto* values=static_cast<engine::graphics::Instance_Parameter**>(game_stl::Allocate_Bytes(count*sizeof(void*)));Parameters={values,values,values+count};for(auto* p=source.Parameters.First;p!=source.Parameters.Last;++p){auto* copy=static_cast<engine::graphics::Instance_Parameter*>((*p)->Methods->Clone(*p));if(!copy)throw std::bad_alloc();*Parameters.Last++=copy;}}}catch(...){Clear_Parameters();if(Parameters.First)game_stl::Free_Storage(&Parameters);if(Effect)Effect->Release();throw;}}
alD3dEffectInstance::~alD3dEffectInstance(){Clear_Parameters();if(Parameters.First)game_stl::Free_Storage(&Parameters);if(Effect)Effect->Release();}
void alD3dEffectInstance::Clear_Parameters() noexcept{for(auto* p=Parameters.First;p!=Parameters.Last;++p)if(*p)(*p)->Methods->Delete(*p,1);Parameters.Last=Parameters.First;}
void alD3dEffectInstance::Set_Effect(alD3dEffect* next){if(Effect!=next){if(next)next->AddRef();auto* old=Effect;Effect=next;if(old)old->Release();Cached_Generation=0;}}
const engine::graphics::Effect_Runtime_Type* alD3dEffectInstance::Runtime_Type() const noexcept{return engine::graphics::Effect_Instance_Type();}
alD3dEffectInstance* alD3dEffectInstance::Clone(){try{return new alD3dEffectInstance(*this);}catch(...){return nullptr;}}
const char* alD3dEffectInstance::Name_Text() const noexcept{return Effect?Effect->Name_Text():"unknown";}bool alD3dEffectInstance::Uses_CPU_Skinning() const noexcept{return Effect->Uses_CPU_Skinning();}
std::uint32_t alD3dEffectInstance::Generation() const noexcept{return Effect->Generation();}std::int32_t alD3dEffectInstance::Parameter_Count() const noexcept{return static_cast<std::int32_t>(Parameters.First?Parameters.Last-Parameters.First:0);}
std::uint32_t alD3dEffectInstance::Refresh_Parameters(){auto generation=Effect->Generation();if(Cached_Generation!=generation){for(auto* p=Parameters.First;p!=Parameters.Last;++p)(*p)->Handle=engine::graphics::Find_Effect_Parameter_Handle_Hash(Effect,(*p)->Hash);Cached_Generation=Effect->Generation();}return Cached_Generation;}
std::int32_t alD3dEffectInstance::Find_Parameter(const char* name){const auto hash=leaf::crc32_bytes_Entry(name,static_cast<unsigned>(std::strlen(name)),0);for(int i=0;i<Parameter_Count();++i)if(Parameters.First[i]->Hash==hash)return i;return -1;}
std::int32_t alD3dEffectInstance::Parameter_Type(std::int32_t i){Refresh_Parameters();auto* p=Parameters.First[i];return p->Methods->Type(p);}const char* alD3dEffectInstance::Parameter_Name(std::int32_t i){Refresh_Parameters();auto* p=Parameters.First[i];if(!p->Handle)return nullptr;engine::graphics::Effect_Parameter_Description description{};Slot<HRESULT(*)(void*,void*,engine::graphics::Effect_Parameter_Description*)>(Effect->Effect,4)(Effect->Effect,p->Handle,&description);return description.Name;}
void alD3dEffectInstance::Set_Float(std::int32_t i,float value){Set_Vector2(i,&value);}void alD3dEffectInstance::Set_Vector2(std::int32_t i,const void* value){Refresh_Parameters();auto* p=Parameters.First[i];p->Methods->Set(p,value);}void alD3dEffectInstance::Set_Vector3(std::int32_t i,const void* v){Set_Vector2(i,v);}void alD3dEffectInstance::Set_Vector4(std::int32_t i,const void* v){Set_Vector2(i,v);}void alD3dEffectInstance::Set_Int(std::int32_t i,const void* v){Set_Vector2(i,v);}void alD3dEffectInstance::Set_Texture(std::int32_t i,void* v){Refresh_Parameters();engine::graphics::Set_Instance_Texture(Parameters.First[i],v);}
void alD3dEffectInstance::Set_Context(void* value) noexcept{Context=value;Key_Hash=game::crc32_words(&Context,8,0);for(auto* p=Parameters.First;p!=Parameters.Last;++p)if((*p)->Methods->Type(*p)==6){auto* texture=static_cast<engine::graphics::Instance_Texture_Parameter*>(static_cast<void*>(*p))->Texture;Key_Hash=game::crc32_words(&texture,8,Key_Hash);}}
std::uint32_t alD3dEffectInstance::Begin(void* a,void* b){Refresh_Parameters();for(auto* p=Parameters.First;p!=Parameters.Last;++p)(*p)->Methods->Apply(*p,Effect);if(*engine::graphics::Alternate_Effect_Bindings_Storage()){if(FAILED(engine::graphics::Apply_Effect_Bindings(Effect,a,b)))return 0;Slot<HRESULT(*)(void*)>(Effect->Effect,65)(Effect->Effect);Trace_Planet_Material(this,1);return 1;}const auto passes=Effect->Begin(a,b);Trace_Planet_Material(this,passes);return passes;}
std::int32_t alD3dEffectInstance::Begin_Pass(std::uint32_t pass){return *engine::graphics::Alternate_Effect_Bindings_Storage()?0:Effect->Begin_Pass(pass);}std::int32_t alD3dEffectInstance::End_Pass(){return *engine::graphics::Alternate_Effect_Bindings_Storage()?0:Effect->End_Pass();}std::uintptr_t alD3dEffectInstance::End(){return *engine::graphics::Alternate_Effect_Bindings_Storage()?0:Effect->End();}

namespace engine::graphics {
void* Delete_Shader_Instance(void* p,std::uint32_t flags){static_cast<ValShaderInstance*>(p)->ValShaderInstance::~ValShaderInstance();if(flags&1)foundation::Deallocate_Sized(p,0x30);return p;}
void* Delete_Shader_Member(void* p,std::uint32_t flags){return Delete_Shader_Instance(static_cast<std::byte*>(p)-0x10,flags);}
void* Delete_Effect_Instance(void* p,std::uint32_t flags){static_cast<alD3dEffectInstance*>(p)->alD3dEffectInstance::~alD3dEffectInstance();if(flags&1)foundation::Deallocate_Sized(p,0x60);return p;}
void* Delete_Instance_Member(void* p,std::uint32_t flags){return Delete_Effect_Instance(static_cast<std::byte*>(p)-0x10,flags);}
void* Destroy_Shader_Instance(void* p){static_cast<ValShaderInstance*>(p)->ValShaderInstance::~ValShaderInstance();void* table;std::memcpy(&table,p,8);return table;}
const char* Shader_Unnamed(){return "UnNamed";}
std::int32_t Instance_Parameter_Count(void* p){return static_cast<alD3dEffectInstance*>(p)->Parameter_Count();}
void Set_Shader_Context(void* p,void* value){static_cast<ValShaderInstance*>(p)->ValShaderInstance::Set_Context(value);}
void* Construct_Shader_Copy(void* p,void* source){return ::new(p) ValShaderInstance(*static_cast<ValShaderInstance*>(source));}
}
namespace leaf {
void* Construct_ShaderInstance_Base(void* p){return ::new(p) ValShaderInstance;}
void* Construct_D3dEffectInstance(void* p){return ::new(p) alD3dEffectInstance;}
void* Copy_D3d_Effect_Instance_TL(void* p,void* source){return ::new(p) alD3dEffectInstance(*static_cast<alD3dEffectInstance*>(source));}
void* Clone_D3d_Effect_Instance_TP(void* p){return static_cast<alD3dEffectInstance*>(p)->alD3dEffectInstance::Clone();}
void* alD3dEffectInstance_Destroy_ON(void* p){static_cast<alD3dEffectInstance*>(p)->alD3dEffectInstance::~alD3dEffectInstance();void* table;std::memcpy(&table,p,8);return table;}
void* alD3dEffectInstance_Delete_ON(void* p,std::uint32_t flags){return engine::graphics::Delete_Effect_Instance(p,flags);}
const char* alD3dEffectInstance_Get_Name_LX(void* p){return static_cast<alD3dEffectInstance*>(p)->Name_Text();}
std::uint32_t Refresh_Effect_Parameters_PA(void* p){return static_cast<alD3dEffectInstance*>(p)->Refresh_Parameters();}
void* alD3dEffect_Find_Parameter_Hash_OV(void* p,std::uint32_t hash){return engine::graphics::Find_Effect_Parameter_Handle_Hash(p,hash);}
std::uint64_t Clear_Effect_Parameters_OD(void* p){static_cast<alD3dEffectInstance*>(p)->Clear_Parameters();return 0;}
std::uintptr_t Apply_Effect_Passes_TB(void* p,void* a,void* b){return static_cast<alD3dEffectInstance*>(p)->Begin(a,b);}
std::uintptr_t alD3dEffectInstance_Commit_Pass_LZ(void* p,std::uint32_t pass){return static_cast<alD3dEffectInstance*>(p)->Begin_Pass(pass);}
std::uintptr_t alD3dEffectInstance_End_LZ(void* p){return static_cast<alD3dEffectInstance*>(p)->End();}
std::int32_t alD3dEffectInstance_End_Pass_LY(void* p){return static_cast<alD3dEffectInstance*>(p)->End_Pass();}
std::uintptr_t alD3dEffectInstance_Set_Key_MB(void* p,std::uintptr_t key){auto* instance=static_cast<alD3dEffectInstance*>(p);instance->Set_Context(reinterpret_cast<void*>(key));return instance->Parameter_Count();}
}
REIMPL_REPLACE(0x1401b5580,leaf::Construct_ShaderInstance_Base);
REIMPL_REPLACE(0x1401b55c0,engine::graphics::Construct_Shader_Copy);
REIMPL_REPLACE(0x14018b120,leaf::Construct_D3dEffectInstance);
REIMPL_REPLACE(0x14018b170,leaf::Copy_D3d_Effect_Instance_TL);
REIMPL_REPLACE(0x14018cbf0,leaf::Clone_D3d_Effect_Instance_TP);
REIMPL_REPLACE(0x14018b270,leaf::alD3dEffectInstance_Destroy_ON);
REIMPL_REPLACE(0x14018c7a0,leaf::alD3dEffectInstance_Delete_ON);
REIMPL_REPLACE(0x14018ce50,leaf::alD3dEffectInstance_Get_Name_LX);
REIMPL_REPLACE(0x14018cfb0,leaf::Refresh_Effect_Parameters_PA);
REIMPL_REPLACE(0x1401b02f0,leaf::alD3dEffect_Find_Parameter_Hash_OV);
REIMPL_REPLACE(0x14018bd80,leaf::Clear_Effect_Parameters_OD);
REIMPL_REPLACE(0x14018b570,leaf::Apply_Effect_Passes_TB);
REIMPL_REPLACE(0x14018b630,leaf::alD3dEffectInstance_Commit_Pass_LZ);
REIMPL_REPLACE(0x14018b670,leaf::alD3dEffectInstance_End_LZ);
REIMPL_REPLACE(0x14018b650,leaf::alD3dEffectInstance_End_Pass_LY);
REIMPL_REPLACE(0x14018b690,leaf::alD3dEffectInstance_Set_Key_MB);
REIMPL_REPLACE(0x1401b5600,engine::graphics::Destroy_Shader_Instance);
REIMPL_REPLACE(0x1401b5720,engine::graphics::Delete_Shader_Instance);
REIMPL_REPLACE(0x14018ce70,engine::graphics::Instance_Parameter_Count);
REIMPL_REPLACE(0x14018ce80,engine::graphics::Effect_Instance_Type);
REIMPL_REPLACE(0x14018c734,engine::graphics::Delete_Instance_Member);
REIMPL_REPLACE(0x1401b5714,engine::graphics::Delete_Shader_Member);
REIMPL_REPLACE(0x1401b5780,engine::graphics::Shader_Unnamed);
REIMPL_REPLACE(0x1401b5790,engine::graphics::Shader_Instance_Type);
REIMPL_REPLACE(0x14018cfa0,engine::graphics::Set_Shader_Context);
