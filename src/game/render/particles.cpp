#include "game/render/particle_slots.hpp"
#include "game/render/particles.hpp"
#include "game/foundation/array_storage.hpp"
#include "game/render/particle_geometry.hpp"
#include "game/render/particle_curves.hpp"
#include "game/render/asset_manager_state.hpp"
#include "game/leaf/leaf_yi/leaf_api_yi.hpp"
#include "game/leaf/leaf_kb/leaf_api_kb.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_mo/leaf_api_mo.hpp"
#include "game/leaf/leaf_lp/leaf_api_lp.hpp"
#include "game/leaf/leaf_yt/leaf_api_yt.hpp"
#include <cstring>
#include <cmath>
#include <bit>
#include <new>
#include <stdexcept>
namespace {
using namespace engine::graphics;
using UP=std::uintptr_t;
struct Box {U32 Tag;Point Minimum,Maximum;};
struct Constants {
    void* VTable;
    U8 Pad_8[0x408];
    I32 Id;
    U8 Pad_414[0x50];
    I32 State;
    U8 Pad_468[0x18];
    float HalfLifetime;
    U8 Pad_484[0x28];
    Box SpawnBounds;
    U8 Pad_4c8[0x398];
    float Variation;
    U8 Pad_864[0x8];
    I32 Mode;
    I32 RenderMode;
    U8 Pad_874[0x4];
    float Duration;
    U8 Pad_87c[0x3];
    U8 Burst;
    float Lifetime;
    U8 Pad_884[0x14];
    U32 Counter;
    U8 Pad_89c[0x4];
    U8 RateMode;
    U8 Pad_8a1[0xf];
    I32 EmissionMode;
    U8 Pad_8b4[0x4];
    float Interval;
    I32 RateCount;
    I32 Count;
    I32 Pending;
    void* Texture;
    char TextureName[0x400];
    void* OtherTexture;
    char OtherTextureName[0x400];
    U8 Pad_10d8[0x4];
    U8 Flag10dc;
    U8 Pad_10dd[0xb];
    Point Offset;
    U8 Pad_10f4[0x4];
    U32 Counter10f8;
    U8 Pad_10fc[0x4];
    U32 Counter1100;
    U8 Pad_1104[0x3];
    U8 Linked;
    Constants* FirstLink;
    Constants* SecondLink;
};
static_assert(offsetof(Constants, VTable) == 0x0);
static_assert(offsetof(Constants, Id) == 0x410);
static_assert(offsetof(Constants, State) == 0x464);
static_assert(offsetof(Constants, HalfLifetime) == 0x480);
static_assert(offsetof(Constants, SpawnBounds) == 0x4ac);
static_assert(offsetof(Constants, Variation) == 0x860);
static_assert(offsetof(Constants, Mode) == 0x86c);
static_assert(offsetof(Constants, RenderMode) == 0x870);
static_assert(offsetof(Constants, Duration) == 0x878);
static_assert(offsetof(Constants, Burst) == 0x87f);
static_assert(offsetof(Constants, Lifetime) == 0x880);
static_assert(offsetof(Constants, Counter) == 0x898);
static_assert(offsetof(Constants, RateMode) == 0x8a0);
static_assert(offsetof(Constants, EmissionMode) == 0x8b0);
static_assert(offsetof(Constants, Interval) == 0x8b8);
static_assert(offsetof(Constants, RateCount) == 0x8bc);
static_assert(offsetof(Constants, Count) == 0x8c0);
static_assert(offsetof(Constants, Pending) == 0x8c4);
static_assert(offsetof(Constants, Texture) == 0x8c8);
static_assert(offsetof(Constants, TextureName) == 0x8d0);
static_assert(offsetof(Constants, OtherTexture) == 0xcd0);
static_assert(offsetof(Constants, OtherTextureName) == 0xcd8);
static_assert(offsetof(Constants, Flag10dc) == 0x10dc);
static_assert(offsetof(Constants, Offset) == 0x10e8);
static_assert(offsetof(Constants, Counter10f8) == 0x10f8);
static_assert(offsetof(Constants, Counter1100) == 0x1100);
static_assert(offsetof(Constants, Linked) == 0x1107);
static_assert(offsetof(Constants, FirstLink) == 0x1108);
static_assert(offsetof(Constants, SecondLink) == 0x1110);


using P=engine::graphics::Particles;
Constants* Definition_View(P* p){return reinterpret_cast<Constants*>(p->Definition);}
std::uint32_t Retain_YI(void* p){return static_cast<RefCountClass*>(p)->AddRef();}
std::uint32_t Release_YI(void* p){return static_cast<RefCountClass*>(p)->Release();}
void Assign_Reference_YI(void*& field,void* value){if(field==value)return;if(field)Release_YI(field);field=value;if(value)Retain_YI(value);}
}
namespace engine::graphics {
void Begin_Particle_Refresh(void* self){
    auto* p=static_cast<P*>(self);
    leaf::Release_Record_Buffers(self);
    auto* d=Definition_View(p);
    if(d->Burst) {
        d->HalfLifetime=d->Lifetime*0.5f; // 1408007c0
        Definition_View(p)->State=2;
        Definition_View(p)->Counter10f8=0;
        d=Definition_View(p); d->Offset.X=0; d->Offset.Y=0; d->Offset.Z=0;
        Definition_View(p)->RateMode=0;
        Definition_View(p)->Counter1100=0;
        Definition_View(p)->Flag10dc=0;
        Definition_View(p)->Counter=0;
        d=Definition_View(p);
    }
    Point high{d->Duration,0,0};
    const float span=high.X-high.X*d->Variation;
    Point low{span>0.0f?span:0.0f,0,0}; // MAXSS chooses zero on unordered.
    engine::render::Min_Max_Of_Two_Points(&d->SpawnBounds,&low,&high);
    p->Position.X=0; p->Position.Y=0; p->Position.Z=0;
    d=Definition_View(p); p->Reset=0;
    if(d->Mode==0) { d->RenderMode=3; p->Mode=0; }
    else if(d->Mode==1) { d->RenderMode=4; p->Mode=4; }
}
std::uintptr_t Finish_Particle_Refresh(void* self){
    auto* p=static_cast<P*>(self);
    auto* d=Definition_View(p); p->CountF8=0; p->ZeroE8=0;
    if(d->Mode==0) p->ModeTable=engine::graphics::Base_Triangle<void>();
    else if(d->Mode==1) p->ModeTable=engine::graphics::Base_Quad<void>();
    leaf::Reset_State_And_Record_Indices_BV(self);
    d=Definition_View(p);
    if(d->Linked || (d->RateMode && d->Pending)) { leaf::Reset_State_And_Record_Indices_BV(self); p->Pending=0; }
    d=Definition_View(p);
    void* texture=leaf::Find_Load_Texture_YI(*engine::graphics::Asset_Manager_Field<void*>(),d->TextureName,1,1,0);
    d=Definition_View(p);
    // signature from call sites 14016834b/360: rcx reference, slot 1/0, no other defined argument.
    Assign_Reference_YI(d->Texture,texture);
    d=Definition_View(p);
    if(!d->Texture) std::memcpy(d->TextureName,"None selected.\000",15);
    d=Definition_View(p);
    texture=leaf::Find_Load_Texture_YI(*engine::graphics::Asset_Manager_Field<void*>(),d->OtherTextureName,1,1,0);
    d=Definition_View(p);
    UP result=reinterpret_cast<UP>(texture);
    // Preserve the final lookup/addref rax for legacy tail-forwarding callers.
    // signature from call sites 1401683ec/401: rcx reference, slot 1/0.
    if(d->OtherTexture!=texture) {
        if(d->OtherTexture) Release_YI(d->OtherTexture);
        d->OtherTexture=texture;
        if(texture) result=Retain_YI(texture);
    }
    d=Definition_View(p);
    if(!d->OtherTexture) { std::memcpy(d->OtherTextureName,"None selected.\000",15); result=0; }
    p->Zero2c4=0;
    return result;
}

void Reserve_Particle_Indices(Particles& p,std::size_t count){
    const auto capacity=p.Indices.First?static_cast<std::size_t>(p.Indices.End-p.Indices.First):0;
    if(count<=capacity)return;
    foundation::Reallocate_Words(&p.Indices,count);
}
void* Particles::operator new(std::size_t bytes){return foundation::Allocate(bytes);}
void Particles::operator delete(void* p) noexcept {foundation::Deallocate(p);}
Particles::Particles(void* group,Particle_Constants* definition){
    // All tail fields are scalar or trivial recovered vector storage.
    std::memset(reinterpret_cast<U8*>(this)+0xc8,0,sizeof(*this)-0xc8);
    Initialize_Particle_Geometry();Group=group;
    Definition=definition?definition:new Particle_Constants;
    Definition->AddRef();
    Value120=-1;Value1c0=-1;Scale=1;LinkIds=~U64{0};Amount=*Particle_Detail_Field();
    try {Begin_Particle_Refresh(this);Finish_Particle_Refresh(this);}
    catch(...) {Release_Owned();throw;}
}
void Particles::Release_Owned(){
    leaf::Release_Record_Buffers(this);
    if(Definition){auto* d=Definition;d->Release();Definition=nullptr;}
    if(Vector2a8.First)game_stl::Free_Storage(&Vector2a8);
    if(Vector270.First)game_stl::Free_Storage(&Vector270);
    if(Vector1f8.First)game_stl::Free_Storage(&Vector1f8);
    if(Indices.First)game_stl::Free_Storage(&Indices);
}
Particles::~Particles(){Release_Owned();}
void Particles::Destroy(){try{Release_Owned();}catch(...){if(!RefCount)RefCount=1;throw;}delete this;}
const Renderable_Type* Particles::Runtime_Type() const noexcept{return Particle_Runtime_Type();}
const char* Particles::Name() const noexcept{return Definition->Name;}
void* Particles::Clone(){
    auto* p=new Particles(nullptr,Definition);auto* d=::Definition_View(this);
    const auto first=d->FirstLink?d->FirstLink->Id:-1,second=d->SecondLink?d->SecondLink->Id:-1;
    p->LinkIds=static_cast<U32>(first)|(static_cast<U64>(static_cast<U32>(second))<<32);return p;
}
float Particles::Local_Bounds(float* bounds){
    if(Definition->Flag1107){for(unsigned i=0;i<3;++i){bounds[i]=(Minimum[i]+Maximum[i])*0.5f;bounds[i+3]=std::fabs(Maximum[i]-Minimum[i])*0.5f;}return bounds[5];}
    std::memcpy(bounds,Bounds,sizeof(Bounds));return bounds[5];
}
}
namespace leaf {
void* Construct_Particles_YI(void* self,void* group,void* definition){return ::new(self) engine::graphics::Particles(group,static_cast<engine::graphics::Particle_Constants*>(definition));}
REIMPL_REPLACE(0x14015e2d0,leaf::Construct_Particles_YI);
void* Destroy_Particles_MO(void* self){auto* p=static_cast<engine::graphics::Particles*>(self);p->Release_Owned();p->~Particles();return *static_cast<void**>(self);}
REIMPL_REPLACE(0x14015e4f0,leaf::Destroy_Particles_MO);
float alParticles_Get_Bounds_LP(void* self,float* output){return static_cast<engine::graphics::Particles*>(self)->Local_Bounds(output);}
REIMPL_REPLACE(0x140163510,leaf::alParticles_Get_Bounds_LP);
void* Clone_Particle_Identifiers_YT(void* self){return static_cast<engine::graphics::Particles*>(self)->Clone();}
REIMPL_REPLACE(0x140162980,leaf::Clone_Particle_Identifiers_YT);
void Release_Record_Buffers(void* self){
    auto* p=static_cast<engine::graphics::Particles*>(self);
    engine::graphics::particle_slots::Index::Forget(p->Records);
    if(p->Records){foundation::Deallocate(p->Records);p->Records=nullptr;}
    p->Vector270.Last=p->Vector270.First;p->Count=0;p->ZeroE8=0;p->ModeTable=nullptr;
    if(p->Zero288){foundation::Deallocate(reinterpret_cast<void*>(p->Zero288));p->Zero288=0;}
    if(p->Zero298){foundation::Deallocate(reinterpret_cast<void*>(p->Zero298));p->Zero298=0;}
}
REIMPL_REPLACE(0x140168470,leaf::Release_Record_Buffers);
void Reset_State_And_Record_Indices_BV(void* self){
    auto* p=static_cast<engine::graphics::Particles*>(self);if(p->Reset)return;
    p->CountF8=0;p->Indices.Last=p->Indices.First;
    const auto n=static_cast<std::size_t>(p->Count>0?p->Count:0);
    engine::graphics::Reserve_Particle_Indices(*p,n);
    for(std::size_t i=0;i<n;++i){p->Records[i].Time=-1;p->Records[i].State=0;p->Records[i].FirstIndex=0;p->Records[i].SecondIndex=0;*p->Indices.Last++=static_cast<std::uint16_t>(i);}
    engine::graphics::particle_slots::Index::Reset(p->Records, p->Count);
    p->Value10c=p->Value124=0;p->Pending=p->Flag1bd=p->Flag290=0;p->Value120=-1;
    for(auto& v:p->Minimum)v=std::bit_cast<float>(std::uint32_t{0x5d5e0b6b});for(auto& v:p->Maximum)v=std::bit_cast<float>(std::uint32_t{0xdd5e0b6b});
}
REIMPL_REPLACE(0x1401610d0,leaf::Reset_State_And_Record_Indices_BV);
}

namespace {
void* Delete_Particles(void* self,std::uint32_t flags){leaf::Destroy_Particles_MO(self);if(flags&1)foundation::Deallocate(self);return self;}
void* Delete_Particle_Member(void* self,std::uint32_t flags){return Delete_Particles(static_cast<unsigned char*>(self)-0x10,flags);}
void* Delete_Particle_Cull(void* self,std::uint32_t flags){return Delete_Particles(static_cast<unsigned char*>(self)-0x20,flags);}
const char* Particle_Name(void* self){return static_cast<engine::graphics::Particles*>(self)->Name();}
const void* Particle_Type(){return engine::graphics::Particle_Runtime_Type();}
}
REIMPL_REPLACE(0x14016f4c0,Delete_Particles);
REIMPL_REPLACE(0x14016f4a0,Delete_Particle_Member);
REIMPL_REPLACE(0x14016f4ac,Delete_Particle_Cull);
REIMPL_REPLACE(0x14016f640,Particle_Name);
REIMPL_REPLACE(0x14016f650,Particle_Type);

#include "game/application/development_session.hpp"
namespace engine::graphics::particle_slots {
Mode Setting() noexcept {
    static const auto mode = [] {
        try {
            if (development::Background()) {
                const auto value = development::Environment("EAW_FORK_PARTICLE_SLOTS");
                if (value == "0") return Mode::Off;
                if (value == "verify") return Mode::Verify;
            }
        } catch (...) { return Mode::Off; }
        return Mode::Indexed;
    }();
    return mode;
}
}
