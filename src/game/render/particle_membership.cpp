#include "game/simulation/type_index.hpp"
#include "game/modes/threat_cells.hpp"
#include "game/render/particle_state.hpp"
#include "game/render/particles.hpp"
#include "game/net/packet_pool.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_ml/leaf_api_ml.hpp"
#include <limits>
#include <stdexcept>
namespace {
std::uintptr_t Prepend(void* list,void* object,bool unique){
    if(!list||!object)throw std::invalid_argument("Null membership owner or member");
    auto& owner=*static_cast<net::MembershipListLayout*>(list);auto& member=*static_cast<MultiLinkedListMember*>(object);
    if(unique)for(auto* n=member.Chain;n;n=n->ChainNext)if(n->Owner==list)return reinterpret_cast<std::uintptr_t>(n)&~std::uintptr_t{0xff};
    if(owner.Count==(std::numeric_limits<std::uint32_t>::max)())throw std::length_error("Membership count overflow");
    auto* node=static_cast<MultiLinkedListNode*>(foundation::Allocate(sizeof(MultiLinkedListNode)));
    node->Reserved18=object;node->Owner=list;node->ChainNext=member.Chain;
    // Original20aa60 inserts through offset0 (next). The existing20a9b0
    // inserts through offset8 (previous); retain both ring directions.
    engine::modes::Threat_Cells::Invalidate(list);
    engine::simulation::Membership_Changed(list);
    node->RingPrev=owner.Sentinel.RingPrev;node->RingNext=&owner.Sentinel;
    owner.Sentinel.RingPrev=node;node->RingPrev->RingNext=node;member.Chain=node;
    ++owner.Count;owner.Cache=-999;
    return (reinterpret_cast<std::uintptr_t>(node->RingPrev)&~std::uintptr_t{0xff})|1;
}
}
namespace leaf {
void* First_Registered_Particle(void* self) {
    auto& list=static_cast<engine::graphics::Particle_Constants*>(self)->Particles;
    auto* node=list.Sentinel.RingNext;
    if(node==&list.Sentinel || !node->Reserved18) return nullptr;
    return static_cast<unsigned char*>(node->Reserved18)-0x10;
}
bool Prepend_Intrusive_Membership_BS(void* list,void* member,std::uint8_t unique){return static_cast<std::uint8_t>(Prepend(list,member,unique!=0))==1;}
REIMPL_REPLACE(0x14020aa60,leaf::Prepend_Intrusive_Membership_BS);
std::uintptr_t Attach_Render_Membership_ML(void* self,void* target){
    auto* p=static_cast<engine::graphics::Particles*>(target);
    const auto result=Prepend(static_cast<unsigned char*>(self)+0x1360,p?static_cast<MultiLinkedListMember*>(p):nullptr,true);
    if(static_cast<std::uint8_t>(result)!=1)return result;return p->AddRef();
}
REIMPL_REPLACE(0x14019dca0,leaf::Attach_Render_Membership_ML);
}

REIMPL_REPLACE(0x14019dc30,leaf::First_Registered_Particle);
