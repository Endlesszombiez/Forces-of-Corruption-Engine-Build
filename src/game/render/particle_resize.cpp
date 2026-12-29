#include "game/render/particle_slots.hpp"
#include "game/render/particles.hpp"
#include "game/render/particle_geometry.hpp"
#include "game/leaf/leaf_yi/leaf_api_yi.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_cn/leaf_api_cn.hpp"
#include "game/leaf/leaf_m/leaf_api_m.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_jj/leaf_api_jj.hpp"
#include "game/leaf/leaf_ou/leaf_api_ou.hpp"
#include "game/leaf/leaf_se/leaf_api_se.hpp"
#include <xmmintrin.h>
#include <limits>
#include <cstring>
#include <memory>
#include <new>
namespace {
using namespace engine::graphics;
using P=engine::graphics::Particles;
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



Constants* Definition_View(P* p){return reinterpret_cast<Constants*>(p->Definition);}
struct ParticleGroup {U8 Prefix[0x1f0];void* Model;};
I32 Truncate_YI(float x){return _mm_cvtt_ss2si(_mm_set_ss(x));}
float Round_Up_YI(float x){
    const I32 integer=Truncate_YI(x);
    if(integer!=std::numeric_limits<I32>::min() && static_cast<float>(integer)!=x){
        const U32 sign=static_cast<U32>(_mm_movemask_ps(_mm_set1_ps(x)))&1;
        return static_cast<float>(static_cast<I32>(static_cast<U32>(integer)+(sign^1)));
    }return x;
}
struct Free_Record {void operator()(Particle_Record* p) const noexcept {foundation::Deallocate(p);}};
}
namespace leaf {
std::uintptr_t Refresh_Particles_YI(void* self,std::uint8_t resize){
    engine::graphics::Begin_Particle_Refresh(self);
    if(resize)Resize_Particles_YI(self);
    return engine::graphics::Finish_Particle_Refresh(self);
}
REIMPL_REPLACE(0x140168130,leaf::Refresh_Particles_YI);
void Update_Particle_Activity_YI(void* self) {
    auto* p=static_cast<P*>(self);
    if(!p->Group) return;
    p->Amount=*engine::graphics::Particle_Detail_Field();
    const float amount=*static_cast<float*>(Select_Slot_Address_By_Index_Entry(p->Group,2));
    I32 count=p->Count;
    for(I32 i=0;i<count;++i) {
        p->Records[i].Active=1;
        auto* link=Definition_View(p)->SecondLink;
        if(link && !link->RateMode) {
            auto* other=static_cast<P*>(Find_Holder_Index_By_Id(p->Group,link->Id,nullptr));
            other->Position.X=p->Records[i].Position.X;
            other->Position.Y=p->Records[i].Position.Y;
            other->Position.Z=p->Records[i].Position.Z;
            other->Previous.Z=other->Position.Z;
            other->Previous.X=other->Position.X;
            other->Previous.Y=other->Position.Y;
            std::memcpy(&other->Value120,&p->Value10c,4);
            other->Counter1b8=0;
        }
        count=p->Count;
    }
    auto* d=Definition_View(p);
    if(!d->Burst && d->EmissionMode==3) return;
    if(p->Reset) { Refresh_Particles_YI(self,1); count=p->Count; p->Reset=0; }
    float clamped=0;
    if(amount>=0) clamped=amount<1.0f?amount:1.0f; // MINSS, 1407ffaf8 = 1.
    const I32 selected=Truncate_YI(Round_Up_YI((clamped * *engine::graphics::Particle_Detail_Field())*static_cast<float>(count)));
    if(selected==count) return;
    if(selected==0) {
        for(I32 i=0;i<p->Count;++i) p->Records[i].Active=0;
    } else {
        U32 random=0xedf1;
        for(I32 i=0;i<p->Count;++i) {
            p->Records[i].Active=(static_cast<I32>(random)%p->Count)<selected;
            random+=0xecf3;
        }
    }
}

REIMPL_REPLACE(0x140161e60,leaf::Update_Particle_Activity_YI);
void Resize_Particles_YI(void* self){
    auto* p=static_cast<P*>(self);auto* d=Definition_View(p);
    const I32 old_count=p->Count;const auto old_link=p->LinkedParticles;const float old_interval=d->Interval;
    const float duration=d->Burst?1.0f:d->Duration;float number,interval,scale;
    if(d->RateMode){number=static_cast<float>(d->RateCount);interval=d->Interval;scale=number/interval;}
    else{number=static_cast<float>(d->Count);interval=1.0f/number;scale=number;}
    if(!(interval>duration))number=Round_Up_YI(scale*duration);
    I32 count=Truncate_YI(number);if(count>0x138b)count=0x138b;
    auto* linked=p->LinkedParticles;
    if(p->Group){linked=static_cast<P*>(Find_Particle_Linked_Definition_CN(p->Group,p->Definition));if(linked)count=static_cast<I32>(static_cast<U32>(count)*static_cast<U32>(linked->Count));}
    if(p->Group && Definition_View(p)->EmissionMode==3){
        auto* group=static_cast<ParticleGroup*>(p->Group);
        if(group->Model){void* out=nullptr;if(Resolve_Model_Id_OU(group->Model,&out)&&out){const I32 multiplier=Get_Texture_Field_SE(out);count=static_cast<I32>(static_cast<U32>(multiplier)*static_cast<U32>(count));}}
    }
    if(p->Records && old_count==count){p->LinkedParticles=linked;d->Interval=interval;return;}
    if(count<0)throw std::bad_array_new_length();
    const auto requested=static_cast<std::size_t>(count);
    if(requested>static_cast<std::size_t>(PTRDIFF_MAX)/sizeof(Particle_Record))throw std::bad_array_new_length();
    const auto bytes=requested*sizeof(Particle_Record);
    std::unique_ptr<Particle_Record,Free_Record> records(static_cast<Particle_Record*>(foundation::Allocate(bytes)));
    // New records have a defined inactive/zero position state before activity
    // propagation; spawn/update subsequently fill their simulation fields.
    if(bytes)std::memset(records.get(),0,bytes);
    engine::graphics::Reserve_Particle_Indices(*p,requested);
    // Linked refreshes can observe the new count before storage changes.
    engine::graphics::particle_slots::Index::Forget(p->Records);
    p->Count=count;p->LinkedParticles=linked;d->Interval=interval;
    try {
        auto* link=Definition_View(p)->FirstLink;
        if(link&&p->Group){void* found=Find_Holder_Index_By_Id(p->Group,link->Id,nullptr);if(found)Refresh_Particles_YI(found,1);}
        link=Definition_View(p)->SecondLink;
        if(link&&p->Group){void* found=Find_Holder_Index_By_Id(p->Group,link->Id,nullptr);if(found)Refresh_Particles_YI(found,1);}
    }catch(...){p->Count=old_count;p->LinkedParticles=old_link;d->Interval=old_interval;throw;}
    engine::graphics::particle_slots::Index::Forget(p->Records);
    foundation::Deallocate(p->Records);p->Records=records.release();
    Update_Particle_Activity_YI(self);
}
REIMPL_REPLACE(0x140163da0,leaf::Resize_Particles_YI);
}
