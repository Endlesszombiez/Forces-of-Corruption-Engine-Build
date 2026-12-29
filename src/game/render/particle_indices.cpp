#include "game/render/particle_slots.hpp"
#include "game/render/particles.hpp"
#include "game/foundation/array_storage.hpp"
#include "game/leaf/leaf_ct/leaf_api_ct.hpp"
#include "game/leaf/leaf_xp/leaf_api_xp.hpp"
#include "game/leaf/leaf_vq/leaf_api_vq.hpp"
#include <bit>
#include <cstring>
namespace {
template<class Visit>
void Visit_Particle_Records(engine::graphics::Particles* p, Visit visit) {
    const engine::graphics::particle_slots::Index slots(p->Records,p->Count);
    if (!slots) {
        for (std::int32_t i=0;i<p->Count;++i) visit(i,p->Records[i]);
        return;
    }
    const unsigned n=p->Count;
    for (unsigned i=0;i<n;++i) {
        i=slots.Next<true>(i,n,[&](unsigned j){return p->Records[j].Time;});
        if (i==n) break;
        visit(static_cast<std::int32_t>(i),p->Records[i]);
    }
}
}
namespace leaf {
// COMISS rejects only strictly negative time: both signs of NaN remain eligible.
void Collect_Active_Particle_Indices_CT(void* self,void* output){
    auto* p=static_cast<engine::graphics::Particles*>(self);
    Visit_Particle_Records(p,[&](std::int32_t i,const auto& record){
        if(!(0.0f>record.Time) && record.Active)foundation::Append_Qword(output,static_cast<std::uint32_t>(i));
    });
}
REIMPL_REPLACE(0x140168a10,leaf::Collect_Active_Particle_Indices_CT);
void Collect_Particle_Distances_XP(void* self,const void* matrix,void* output){
    auto* p=static_cast<engine::graphics::Particles*>(self);
    if(p->Definition->Flag1358){Collect_Active_Particle_Indices_CT(p,output);return;}
    const auto* cells=static_cast<const float*>(matrix);
    const float x=cells[3],y=cells[7],z=cells[11];
    Visit_Particle_Records(p,[&](std::int32_t i,const auto& record){
        // Original sorted path tests the signed bits at3c, unlike COMISS above.
        if(!record.Active || std::bit_cast<std::int32_t>(record.Time)<0)return;
        const auto& position=p->Definition->Flags87c[3]?record.Transformed:record.Position;
        const float dx=position.X-x,dy=position.Y-y,dz=position.Z-z;
        const float squared=(dy*dy+dx*dx)+dz*dz;
        const std::uint64_t value=static_cast<std::uint32_t>(i)|(static_cast<std::uint64_t>(std::bit_cast<std::uint32_t>(squared))<<32);
        foundation::Append_Qword(output,value);
    });
    struct Range {void* First;void* Last;void* End;};Range range;std::memcpy(&range,output,sizeof range);
    const auto count=range.First?(static_cast<unsigned char*>(range.Last)-static_cast<unsigned char*>(range.First))/8:0;
    if(count>1)Sort_Descending_Key_Pairs_VQ(range.First,range.Last,count,0);
    // The recovered sort's fourth parameter is an unused comparator byte.
}
REIMPL_REPLACE(0x140168810,leaf::Collect_Particle_Distances_XP);
}
