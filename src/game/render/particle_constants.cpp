#include "game/render/particle_constants.hpp"
#include "game/render/particle_registry.hpp"
#include "game/render/particle_curves.hpp"
#include "game/net/packet_pool.hpp"
#include "game/leaf/leaf_tl/leaf_api_tl.hpp"
#include "game/leaf/leaf_sr/leaf_api_sr.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/leaf/leaf_kv/leaf_api_kv.hpp"
#include "core/hook.hpp"
#include <cstring>
#include <new>
namespace engine::graphics {
Particle_Reference_List::Particle_Reference_List() noexcept
    : Sentinel{}, Count(0), Growth(1), Cache(-999), Tail(nullptr) {
    Sentinel.RingPrev=Sentinel.RingNext=&Sentinel;
}
const void* Particle_Reference_List::Type_Identity() const noexcept {return Particle_List_Type_Identity();}
void Particle_Reference_List::Clear() {
    Clear_Particle_Membership_List(this);
}
Particle_Reference_List::~Particle_Reference_List() {Clear();}
void* Particle_Constants::operator new(std::size_t bytes){return foundation::Allocate(bytes);}
void Particle_Constants::operator delete(void* block) noexcept {foundation::Deallocate(block);}
Particle_Constants::Particle_Constants() {
    auto* p=this;
    leaf::Initialize_Render_Settings_NA(&p->Position); leaf::Initialize_Render_Settings_NA(&p->Velocity); leaf::Initialize_Render_Settings_NA(&p->Size);
    for(auto& curve:p->Colors) { curve.Count=0; curve.Keys={}; }
    p->Lifetime.Count=0; p->Scale.Count=0; p->Rotation.Count=0;
    p->Lifetime.Keys={}; p->Scale.Keys={}; p->Rotation.Keys={};
    p->Texture=nullptr; p->DepthTexture=nullptr;
    p->Link0.First=nullptr;
    p->Link1.First=nullptr;
    p->Link2.First=nullptr;
    p->Link3.First=nullptr;
    p->Link4.First=nullptr;
    p->Link5.First=nullptr;
    p->Link6.First=nullptr;
    p->Link7.First=nullptr;
    p->Link8.First=nullptr;
    p->Link9.First=nullptr;
    p->Link10.First=nullptr;
    p->Link11.First=nullptr;
    p->Link12.First=nullptr;
    p->Link13.First=nullptr;
    p->Link14.First=nullptr;
    p->Link15.First=nullptr;
    p->Link16.First=nullptr;
    p->Link17.First=nullptr;
    p->Link18.First=nullptr;
    p->Link19.First=nullptr;
    p->Link20.First=nullptr;
    p->Link21.First=nullptr;
    p->Link22.First=nullptr;
    p->Link23.First=nullptr;

    std::memcpy(p->Name,"particles",sizeof "particles");
    p->Flag1107=0; p->Zero1108=0; p->Zero1110=0; p->Flags=0; p->Flags87c[0]=1; p->Zero10fc=0;
    // signature from call site 14019d478: RCX Texture, slot 1, no return consumed.
    if(p->Texture) { static_cast<RefCountClass*>(p->Texture)->Release(); p->Texture=nullptr; }
    p->Mode=1; p->Mode86c=1; p->Mode870=6; p->Zero10ec=0; p->Zero848=0; p->Zero850=0;
    p->Position.Extra[0]=60; p->Position.Extra[1]=60; p->Position.Extra[2]=60;
    p->Count874=10; p->Flag8a0=0; p->Value8b8=1; p->Count8bc=10; p->Count8c0=5;
    p->Zero898=0; p->Value89c=1; p->Flag10f4=0; p->Flags1105=0; p->Flag10dc=0; p->Value10e0=1;
    p->Value10e4=0x447a0000; p->Zero10f8=0; p->Flag1104=1; p->EnabledFlags=1;
    p->Zero8a4=0; p->Zero8ac=0; p->Half=0.5f; p->Flags87c[1]=0; p->Flags87c[2]=0; p->Flags87c[3]=0;
    p->Distance=500; p->Value884=50; p->Value888=0x42c80000; p->Flag890=0; p->Value894=50;
    p->Flag858=0; p->Zero85c=0; p->Zero864=0; p->Mode8c4=1; p->Flags868=1; p->Flag1358=0;
    p->Position.Mode=1;
    float high[3]={60.5f,60.5f,60.5f},low[3]={-60.5f,-60.5f,-60.5f};
    engine::render::Min_Max_Of_Two_Points(&p->Position,low,high);
    low[0]=2;low[1]=0;low[2]=0; high[0]=1;high[1]=0;high[2]=0;
    p->SizeScale=2; p->Size.Mode=1;
    engine::render::Min_Max_Of_Two_Points(&p->Size,high,low);
    p->Size.Extra[0]=p->SizeScale; std::memset(p->Size.Extra+1,0,8);
    p->Velocity.Mode=0; p->Velocity.Value=50;
    low[0]=10;low[1]=10;low[2]=10;high[0]=-10;high[1]=-10;high[2]=-10;
    engine::render::Min_Max_Of_Two_Points(&p->Velocity,high,low);
    std::memset(p->Velocity.Extra,0,12); p->Velocity.Flag=0;
    // Set final endpoints before sampling; intermediate original samples read
    // indeterminate endpoints and are overwritten before publication.
    for(auto& curve:p->Colors) { curve.Start=curve.Finish=255; leaf::Sample_Byte_Curve_KV(&curve,curve.Samples,32); }
    p->Lifetime.Start=p->Lifetime.Finish=5; leaf::Sample_Float_Curve_KV(&p->Lifetime,p->Lifetime.Samples,32);
    p->Scale.Start=p->Scale.Finish=2; p->Scale.Count=2; leaf::Sample_Float_Curve_KV(&p->Scale,p->Scale.Samples,32);
    p->Rotation.Start=p->Rotation.Finish=0; p->Rotation.Count=0; leaf::Sample_Float_Curve_KV(&p->Rotation,p->Rotation.Samples,32);
    p->TextureSize=64;
    std::memcpy(p->TextureName,Particle_Texture_Name,22);
    std::memcpy(p->DepthTextureName,Particle_Depth_Texture_Name,28);
    p->Registered=0;
    // alParticlesConstants slots 0/1 are AddRef/Release; call sites 14019d8e4/8ff/921 define RCX only.
    engine::graphics::Register_Particle_Constants(p); p->Registered=1;
}

namespace {
void Release_Resource(void*& field) {
    if(!field)return;auto* resource=static_cast<RefCountClass*>(field);
    try {resource->Release();}catch(...) {resource->AddRef();throw;}field=nullptr;
}
}
void Particle_Constants::Release_Owned() {
    Particles.Clear();Release_Resource(DepthTexture);Release_Resource(Texture);
    if(Rotation.Keys.First)game_stl::Free_Storage(&Rotation.Keys);
    if(Scale.Keys.First)game_stl::Free_Storage(&Scale.Keys);
    if(Lifetime.Keys.First)game_stl::Free_Storage(&Lifetime.Keys);
    for(int i=3;i>=0;--i)if(Colors[i].Keys.First)game_stl::Free_Storage(&Colors[i].Keys);
    // Settings destructors1401a4ec0 are verified RET-only in original code.
    // The three scalar settings objects own no storage.
}
Particle_Constants::~Particle_Constants() {Release_Owned();}
void Particle_Constants::Destroy() {
    // GPU deletion can queue work and fail allocation. Preserve this owner
    // and the failed resource for a retry outside the noexcept destructor.
    try {Release_Owned();}catch(...) {if(!RefCount)RefCount=1;throw;}delete this;
}
}
namespace leaf {
void* Construct_Particle_Constants_TL(void* self) {return ::new(self) engine::graphics::Particle_Constants;}
REIMPL_REPLACE(0x14019d200,leaf::Construct_Particle_Constants_TL);
void Destroy_Particle_Constants_SR(void* self) {
    auto* p=static_cast<engine::graphics::Particle_Constants*>(self);p->Release_Owned();p->~Particle_Constants();
}
REIMPL_REPLACE(0x14019d950,leaf::Destroy_Particle_Constants_SR);
}
namespace {
void* Delete_Constants(void* self,std::uint32_t flags) {
    leaf::Destroy_Particle_Constants_SR(self);if(flags&1)foundation::Deallocate(self);return self;
}
void* Delete_Particle_List(void* self,std::uint32_t flags) {
    auto* p=static_cast<engine::graphics::Particle_Reference_List*>(self);p->Clear();p->~Particle_Reference_List();if(flags&1)foundation::Deallocate(self);return self;
}
const void* Particle_List_Identity_Entry() {return engine::graphics::Particle_List_Type_Identity();}
}
REIMPL_REPLACE(0x14019de50,Delete_Constants);
REIMPL_REPLACE(0x14019ddd0,Delete_Particle_List);
REIMPL_REPLACE(0x14012ef80,Particle_List_Identity_Entry);
