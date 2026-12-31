#include "game/application/development_session.hpp"
#include "game/render/render_state.hpp"
#include <cstdio>
#include "game/render/effect_instance.hpp"
#include "material_frame.hpp"
#include "rigid_parameters.hpp"
#include "material_values.hpp"
#include "frame_tape.hpp"
#include "primitive_program.hpp"
#include "texture.hpp"
#include <memory>
#include <optional>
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
bool Planet_Inspection_Enabled() noexcept {
 static const bool enabled=engine::development::Background() && GetEnvironmentVariableA("EAW_FORK_CAPTURE_FRAME",nullptr,0)>1;
 return enabled;
}
bool Inspect_Planet(const char* name) noexcept {
 return name && (!_stricmp(name,"PLANET") || !_stricmp(name,"Planet.fx") || !_stricmp(name,"data/art/shaders/Planet.fx"));
}
// Only the first eight diagnostic observations need native parameter
// names. Keep collecting the immutable values while inspection is active.
unsigned planet_observations=0;
bool Inspecting_Planets() noexcept {
 return Planet_Inspection_Enabled() && planet_observations<8;
}
void Trace_Planet_Material(alD3dEffectInstance* self,std::uint32_t passes){
 if(!Inspecting_Planets())return;
 const auto* name=self->Name_Text();if(!Inspect_Planet(name))return;
 const auto count=++planet_observations;auto* effect=self->Effect;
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
alD3dEffectInstance::alD3dEffectInstance() noexcept:Effect(nullptr),Parameters{},Zero(0),Cached_Generation(0),Key_Hash(0){engine::graphics::materials::instance.Register(this);}
alD3dEffectInstance::alD3dEffectInstance(const alD3dEffectInstance& source):ValShaderInstance(source),Effect(source.Effect),Parameters{},Zero(0),Cached_Generation(source.Cached_Generation),Key_Hash(source.Key_Hash){
 engine::graphics::materials::instance.Register(this);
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
static std::uint32_t Begin_Bound_Effect(alD3dEffectInstance* owner,void* a,void* b,bool* clean=nullptr) {
    auto* asset=owner->Effect;
    if (*engine::graphics::Alternate_Effect_Bindings_Storage()) {
        if (FAILED(engine::graphics::Apply_Effect_Bindings(asset,a,b))) return 0;
        const auto status=Slot<HRESULT(*)(void*)>(asset->Effect,65)(asset->Effect);
        // Preserve the native pass count, but never certify a failed commit.
        if (clean && status!=S_OK) *clean=false;
        Trace_Planet_Material(owner,1);
        return 1;
    }
    const auto passes=asset->Begin(a,b);
    Trace_Planet_Material(owner,passes);
    return passes;
}
std::uint32_t alD3dEffectInstance::Begin(void* a,void* b) {
    Refresh_Parameters();
    for(auto* p=Parameters.First;p!=Parameters.Last;++p) (*p)->Methods->Apply(*p,Effect);
    return Begin_Bound_Effect(this,a,b);
}

namespace engine::graphics::materials {
namespace {
Table proxy_type;
struct Proxy final : alD3dEffectInstance {
    Binding<IDirect3DBaseTexture9> binding;
    unsigned* applied;
    unsigned* endpoint_applied;
    unsigned* refreshed;
    IUnknown* original;
    void* technique;
    std::uint32_t Begin(void* a,void* b) override {
        ++*applied;
        auto* raw=Effect->Effect;
        if (!raw) return 0;
        const auto generation=Effect->File_Generation;
        const bool reload=generation!=Cached_Generation || original!=raw || technique!=Effect->Technique;
        bool clean=!reload;
        Apply(binding,reload,
            [&](unsigned hash) { return Find_Effect_Parameter_Handle_Hash(Effect,hash); },
            [&](void* handle,const void* data,unsigned bytes) {
                clean&=Slot<HRESULT(*)(void*,void*,const void*,unsigned)>(raw,20)(raw,handle,data,bytes)==S_OK;
            },
            [&](void* handle,IDirect3DBaseTexture9* texture) {
                clean&=Slot<HRESULT(*)(void*,void*,void*)>(raw,52)(raw,handle,texture)==S_OK;
            });
        if (reload) {
            ++*refreshed;
            Cached_Generation=generation;
            original=raw;
            technique=Effect->Technique;
        }
        const auto passes=Begin_Bound_Effect(this,a,b,&clean);
        if (endpoint_applied && clean && passes && Effect->Effect==raw &&
            Cached_Generation==Effect->File_Generation && technique==Effect->Technique) ++*endpoint_applied;
        return passes;
    }
};
bool Read_Texture(void* object,IDirect3DBaseTexture9*& resource) noexcept {
    if (texture2d.Matches(object)) resource=static_cast<alD3dTexture2D*>(object)->Resource;
    else if (cube.Matches(object)) resource=static_cast<alD3dTextureCube*>(object)->Resource;
    else return false;
    return true;
}
}

// These two exact tables share the side-effect-free Runtime_Type slot.
// No user implementation is queried speculatively during bucket admission.
void* Native_Group(void* renderer) noexcept {
    if (!proxy_type.Matches(renderer) && !instance.Matches(renderer)) return nullptr;
    return static_cast<alD3dEffectInstance*>(renderer)->Effect;
}

bool Rigid_Material(const void* renderer,const void* asset) noexcept {
    if (!proxy_type.Matches(renderer)) return false;
    const auto& proxy=*static_cast<const Proxy*>(renderer);
    const auto* bound=proxy.Effect;
    return bound && bound==asset && proxy.original==bound->Effect &&
        proxy.technique==bound->Technique && proxy.Cached_Generation==bound->File_Generation;
}
// Even two identical authored lists can alias an engine parameter or
// contain repeated handles. Require the actual D3DX pass state to agree
// before omitting writes. A failed getter always takes the original path.
static bool Still_Bound(const Proxy& p,IUnknown* raw) {
    for (unsigned i=0;i<p.binding.count;++i) {
        const auto& v=p.binding.first[i];
        if (v.bytes) {
            alignas(16) std::byte data[16]{};
            if (v.bytes>sizeof data || Slot<HRESULT(*)(void*,void*,void*,unsigned)>(raw,21)(
                    raw,p.binding.handles[i],data,v.bytes)!=S_OK || std::memcmp(data,v.data,v.bytes)) return false;
        } else {
            Microsoft::WRL::ComPtr<IDirect3DBaseTexture9> texture;
            if (Slot<HRESULT(*)(void*,void*,IDirect3DBaseTexture9**)>(raw,53)(
                    raw,p.binding.handles[i],texture.GetAddressOf())!=S_OK || texture.Get()!=v.resource.Get()) return false;
        }
    }
    return true;
}

unsigned Run::Begin(void* renderer,void* context,void* constants) {
    auto& p=*static_cast<Proxy*>(renderer);
    auto* prior=static_cast<const Proxy*>(previous);
    previous=nullptr;
    auto* asset=p.Effect;
    auto* raw=asset->Effect;
    ++*p.applied;
    bool clean=true;
    const bool held=prior && p.binding.count && Same(prior->binding,p.binding) && Still_Bound(p,raw);
    if (held) {
        ++inherited;
    } else {
        for (unsigned i=0;i<p.binding.count;++i) {
            const auto& v=p.binding.first[i];
            const auto hr=v.bytes
                ? Slot<HRESULT(*)(void*,void*,const void*,unsigned)>(raw,20)(raw,p.binding.handles[i],v.data,v.bytes)
                : Slot<HRESULT(*)(void*,void*,void*)>(raw,52)(raw,p.binding.handles[i],v.resource.Get());
            clean&=hr==S_OK;
        }
    }
    // Keep native entry and exit commits. An interior can only inherit
    // from a clean commit on the very same proxy generation and technique.
    const bool candidate=numeric && numeric->interior;
    const bool compiled=candidate && held && Rigid_Material(prior,asset) && numeric->Prepare(asset);
    if (candidate && !compiled) {
        auto& s=*numeric->stats;
        ++s.original;
        if (!held) ++s.material;
        else if (!numeric->reason || !std::strcmp(numeric->reason,"stale")) ++s.stale;
        else if (!std::strcmp(numeric->reason,"external")) ++s.external;
        else ++s.layout;
    }
    const auto status=compiled ? numeric->Apply(asset,context,constants) :
        Apply_Effect_Bindings(asset,context,constants);
    if (FAILED(status)) {
        if (compiled) ++numeric->stats->failed;
        return 0;
    }
    // Binding code can replace an effect. Commit only through the current
    // interface, as in Begin_Bound_Effect, and cut inheritance on reload.
    auto* current=asset->Effect;
    if (!current) return 0;
    // Preserve the full native transaction, including implicit state
    // dependencies not represented by numeric parameter getters.
    if (compiled && !numeric->changed) ++numeric->stats->unchanged;
    programs::Capture capture(commit);
    if (Slot<HRESULT(*)(void*)>(current,65)(current)==S_OK && clean &&
        current==raw && Rigid_Material(renderer,asset)) {
        previous=renderer;
        if (p.endpoint_applied) ++*p.endpoint_applied;
    }
    return 1;
}

namespace {
using Material_Page=Page<8192,2048>;
std::uint64_t Renderer_Hash(const void* renderer) noexcept {
    return (reinterpret_cast<std::uintptr_t>(renderer)>>4)*11400714819323198485ull;
}
bool Supported_Asset(alD3dEffect* asset,bool publishing=false) noexcept {
    if (!effect.Matches(asset) || !asset->Effect || asset->CPU_Skinning==1) return false;
    const auto refs=std::atomic_ref<std::uint32_t>(asset->RefCount).load(std::memory_order_relaxed);
    // The planet inspector needs original parameter names on this asset only.
    return refs && refs!=UINT32_MAX && (publishing || !Inspecting_Planets() || !Inspect_Planet(asset->Name.c_str()));
}
}

std::shared_ptr<void> New_Tick_Page() noexcept {
    try { return std::make_shared<Material_Page>(); }
    catch (const std::bad_alloc&) { return {}; }
}

bool Excludes_Texture(const void* page,IUnknown* target) noexcept {
    return page && static_cast<const Material_Page*>(page)->Excludes_Texture(target);
}

unsigned Publish_Tick_List(void* page,const void* renderer,unsigned& slot) noexcept {
    slot=0;
    if (!page || !instance.Matches(renderer)) return 0;
    const auto& source=*static_cast<const alD3dEffectInstance*>(renderer);
    auto* asset=source.Effect;
    if (!Supported_Asset(asset,true) || source.Cached_Generation!=asset->File_Generation) return 0;
    const Inputs list(source.Parameters);
    if (!list.count || list.count>256) return 0;
    auto& target=*static_cast<Material_Page*>(page);
    const auto tag=unsigned(Renderer_Hash(renderer)>>32);
    // Discard handles immediately. Only a vacant tag may allocate records
    // or retain textures. A collision leaves the first list immutable.
    void* scratch[256];
    Binding<IDirect3DBaseTexture9> binding{nullptr,scratch,0};
    if (target.Find(tag,source.Cached_Generation,list,Read_Texture,binding,&slot)!=Failure::Miss) return 0;
    return target.Add(tag,source.Cached_Generation,list,Read_Texture,binding,&slot)==Failure::None ? list.count : 0;
}

struct Frame::Storage {
    static constexpr unsigned limit=8192,slots=2*limit;
    static inline thread_local std::unique_ptr<Storage> spare;
    static constexpr unsigned max_values=65536;
    Values<max_values> values;
    void* handles[max_values];
    unsigned used;
    // The tape can be drained before task cleanup. Hold independent owners
    // for the ACT proxies, never a pointer into another frame's scratch.
    Supplement<> writing,reading;
    std::shared_ptr<const Material_Page> tick;
    // A source and its translated view can both have a paid page and
    // no supplemental page. Keep the role independent of allocation.
    unsigned long long owner_serial;
    bool publishing,endpoint,sky;
    unsigned endpoint_applied;
    unsigned tick_hits,tick_values,tick_misses,direct;
    unsigned published,reused,borrowed,misses,mismatch,full,allocation;
    std::optional<Proxy> entries[limit];
    struct Index { const void* source; unsigned index; };
    Index cache[slots];
    unsigned count,bound,hits,applied,refreshed,unsupported,stale,capacity,unknown,textures;
    bool Ensure_Supplement(frames::Tape& tape) noexcept {
        if (writing) return true;
        if (allocation) return false;
        try { writing.Create(tape.material_page,bool(tick)); }
        catch (const std::bad_alloc&) { ++allocation; return false; }
        return true;
    }
    void Reset(unsigned long long serial,bool background) noexcept {
        std::memset(cache,0,sizeof cache);
        count=bound=hits=applied=refreshed=unsupported=stale=capacity=unknown=textures=0;
        published=reused=borrowed=misses=mismatch=full=allocation=used=0;
        tick_hits=tick_values=tick_misses=direct=0;
        owner_serial=serial;
        publishing=endpoint=false;
        sky=background;
        endpoint_applied=0;
        auto* tape=frames::capturing;
        if (!tape || tape->serial!=serial) return;
        if (sky) {
            tick=std::static_pointer_cast<const Material_Page>(tape->sky_material);
            return;
        }
        if (const auto* source=tape->View_Assets()) {
            reading.Read(source->material_page);
        } else if (tape->Publishing_Assets() && !tape->material_page) {
            publishing=true;
        } else if (tape->Endpoint_Assets()) endpoint=true;
        else return;
        tick=std::static_pointer_cast<const Material_Page>(tape->tick_material);
        // Preserve eager publication without a paid catalogue. Otherwise
        // allocate only when a nonempty list actually needs its own copy.
        if (publishing && !tick) Ensure_Supplement(*tape);
    }
    Failure Capture(const alD3dEffectInstance& source,unsigned tag,unsigned hint,Binding<IDirect3DBaseTexture9>& out) noexcept {
        const Inputs list(source.Parameters);
        if (list.count>256) return Failure::Range;
        if (list.count>max_values-used) return Failure::Capacity;
        out.handles=handles+used;
        auto* tape=frames::capturing;
        const bool current=list.count && tape && tape->serial==owner_serial;
        if (sky) {
            // Never substitute a private or main-world page for an
            // unverified sky list. Leave that task's native renderer intact.
            if (current && tick && tape->sky_material==tick && tape->sky_geometry &&
                !tape->offer && !tape->source && !tape->view_source && !tape->world.before &&
                frames::display_updates.Closed()) {
                const bool indexed=hint && tick->At(hint,tag,source.Cached_Generation,list,Read_Texture,out)==Failure::None;
                if (indexed || tick->Find(tag,source.Cached_Generation,list,Read_Texture,out)==Failure::None) {
                    direct+=indexed;
                    ++tick_hits;
                    tick_values+=list.count;
                    return Failure::None;
                }
            }
            return Failure::Miss;
        }
        const bool publish=current && publishing && tape->material_page.get()==writing.Identity() &&
                           tape->tick_material.get()==tick.get() && tape->Publishing_Assets();
        const auto* prior=current && !publishing && (reading || tick) ? tape->View_Assets() : nullptr;
        const bool translate=prior && prior->material_page.get()==reading.Identity();
        if (list.count && tick) {
            // A second camera must name the same paid publication. Rebind
            // through fresh ACT handles even for identical ordered values.
            const bool valid=tape && tape->tick_material.get()==tick.get() &&
                (publish || (translate && prior->tick_material.get()==tick.get()) ||
                 (endpoint && current && tape->Endpoint_Assets()));
            const bool indexed=valid && hint &&
                tick->At(hint,tag,source.Cached_Generation,list,Read_Texture,out)==Failure::None;
            if (indexed || (valid && tick->Find(tag,source.Cached_Generation,list,Read_Texture,out)==Failure::None)) {
                direct+=indexed;
                ++tick_hits;
                tick_values+=list.count;
                if (publish) ++published;
                else { ++reused; borrowed+=list.count; }
                return Failure::None;
            }
            ++tick_misses;
        }
        if (publish && Ensure_Supplement(*tape)) {
            const auto status=writing.Add(tag,source.Cached_Generation,list,Read_Texture,out,allocation);
            if (status==Failure::None) { ++published; return status; }
            if (status!=Failure::Capacity) return status;
            // Exhaustion after the stable overflow block uses the private
            // arena below. Allocation failure has its own receipt.
            if (!allocation) ++full;
        } else if (translate) {
            const auto status=reading.Find(tag,source.Cached_Generation,list,Read_Texture,out);
            if (status==Failure::None) {
                ++reused;
                borrowed+=list.count;
                return status;
            }
            if (status==Failure::Miss) ++misses;
            else ++mismatch;
        }
        // A changed list, page limit, invalidated view or missing page
        // always takes a new local copy (including fresh texture pins).
        const auto start=values.Size();
        const auto status=values.Copy(list,Read_Texture,out.handles);
        if (status==Failure::None) {
            out.first=values.At(start);
            out.count=list.count;
        }
        return status;
    }
    void Bind(void*& renderer,unsigned hint) noexcept {
        if (!instance.Matches(renderer)) { ++unsupported; return; }
        auto& source=*static_cast<const alD3dEffectInstance*>(renderer);
        auto* asset=source.Effect;
        if (!Supported_Asset(asset)) { ++unsupported; return; }
        // Let the ordinary first use refresh stale handles on the source.
        if (source.Cached_Generation!=asset->File_Generation) { ++stale; return; }
        const auto hash=Renderer_Hash(renderer);
        Index* slot=nullptr;
        for (unsigned i=0;i<32;++i) {
            auto& item=cache[((hash>>50)+i)&(slots-1)];
            if (!item.source) { slot=&item; break; }
            if (item.source==renderer) {
                renderer=&*entries[item.index];
                ++bound;
                ++hits;
                return;
            }
        }
        if (!slot || count==limit) { ++capacity; return; }
        Binding<IDirect3DBaseTexture9> binding{};
        const auto before=tick_hits;
        switch (Capture(source,unsigned(hash>>32),hint,binding)) {
          case Failure::None: break;
          case Failure::Capacity: ++capacity; return;
          case Failure::Texture: ++textures; return;
          case Failure::Miss: ++tick_misses; return;
          default: ++unknown; return;
        }
        auto& target=entries[count].emplace();
        if (!count) proxy_type.Register(&target);
        target.Phase=source.Phase;
        target.Processing=source.Processing;
        target.Key_Hash=source.Key_Hash;
        target.Set_Effect(asset);
        target.Cached_Generation=source.Cached_Generation;
        target.original=asset->Effect;
        target.technique=asset->Technique;
        target.binding=binding;
        used+=binding.count;
        target.applied=&applied;
        // Count actual uses of matched nonempty endpoint lists, never
        // a locally copied fallback, failed setter or a stale effect.
        target.endpoint_applied=(endpoint || sky) && tick_hits!=before ? &endpoint_applied : nullptr;
        target.refreshed=&refreshed;
        *slot={renderer,count++};
        renderer=&target;
        ++bound;
    }
};

void Frame::Bind(void*& renderer,unsigned long long id,unsigned hint,bool background) noexcept {
    if (!serial) {
        serial=id;
        storage=Storage::spare.release();
        if (!storage) storage=new(std::nothrow) Storage;
        if (storage) storage->Reset(id,background);
        else std::fprintf(stderr,"Fork material unavailable serial=%llu reason=allocation\n",id);
    }
    if (storage && id==serial && storage->sky==background) storage->Bind(renderer,hint);
}

Frame::~Frame() {
    if (!storage) return;
    auto& s=*storage;
    if (s.sky) {
        std::fprintf(stderr,"Fork sky materials serial=%llu bound=%u unique=%u shared=%u values=%u direct=%u misses=%u applied=%u clean=%u refreshed=%u unsupported=%u stale=%u capacity=%u unknown=%u textures=%u\n",
            serial,s.bound,s.count,s.hits,s.tick_values,s.direct,s.tick_misses,s.applied,s.endpoint_applied,
            s.refreshed,s.unsupported,s.stale,s.capacity,s.unknown,s.textures);
    } else {
        std::fprintf(stderr,"Fork material inputs serial=%llu bound=%u unique=%u shared=%u values=%u applied=%u refreshed=%u unsupported=%u stale=%u capacity=%u unknown=%u textures=%u\n",
            serial,s.bound,s.count,s.hits,s.used,s.applied,s.refreshed,s.unsupported,s.stale,s.capacity,s.unknown,s.textures);
        const std::size_t bytes=s.writing.Bytes();
        const unsigned stored=s.writing.Size()+(s.publishing ? s.tick_values : 0u);
        if (s.tick) std::fprintf(stderr,"Fork indexed material serial=%llu direct=%u\n",serial,s.direct);
        if (s.endpoint) std::fprintf(stderr,"Fork endpoint material serial=%llu applied=%u\n",serial,s.endpoint_applied);
        if (s.tick && s.publishing)
            std::fprintf(stderr,"Fork material supplement serial=%llu bytes=%zu\n",serial,bytes);
        if (s.publishing || s.reading || s.tick) std::fprintf(stderr,
            "Fork material page serial=%llu bytes=%zu published=%u stored=%u reused=%u borrowed=%u misses=%u mismatch=%u full=%u allocation=%u\n",
            serial,bytes,s.published,stored,
            s.reused,s.borrowed,s.misses,s.mismatch,s.full,s.allocation);
        if (s.tick) std::fprintf(stderr,"Fork tick material serial=%llu hits=%u values=%u misses=%u\n",
            serial,s.tick_hits,s.tick_values,s.tick_misses);
    }
    while (s.count) s.entries[--s.count].reset();
    s.tick.reset();
    s.reading.Reset();
    s.writing.Reset();
    s.values.Clear();
    if (!Storage::spare) Storage::spare.reset(storage);
    else delete storage;
}
}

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
