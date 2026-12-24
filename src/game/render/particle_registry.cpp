#include "game/render/particle_registry.hpp"
#include "game/render/ref_count.hpp"
#include "game/foundation/allocator.hpp"
#include "game/leaf/leaf_oj/leaf_api_oj.hpp"
#include "game/leaf/leaf_ade/leaf_api_ade.hpp"
#include "game/net/packet_pool.hpp"
#include "core/hook.hpp"
#include <vector>
#include <stdexcept>
namespace {
struct Particle_Constants_View {std::uint8_t Prefix[0x1360];net::MembershipListLayout Particles;};
static_assert(offsetof(Particle_Constants_View,Particles)==0x1360);
struct Registry {
    std::vector<RefCountClass*,foundation::Allocator<RefCountClass*>> Items;
    ~Registry(){for(auto* item:Items)if(item)item->Release();}
};
Registry& Storage(){static Registry r;return r;}
}
namespace engine::graphics {
void Clear_Particle_Membership_List(void* list) {
    auto& owner=*static_cast<net::MembershipListLayout*>(list);
    while(owner.Sentinel.RingNext!=&owner.Sentinel) {
        auto* member=static_cast<unsigned char*>(owner.Sentinel.RingNext->Reserved18);
        if(!member || reinterpret_cast<std::uintptr_t>(member)==0x10) {
            void* removed=nullptr;net::Take_Membership(list,&removed);continue;
        }
        // Keep the list's reference and node until resource release succeeds.
        // Final destruction unlinks the member through its native base; an
        // external owner leaves it alive and requires explicit detachment.
        const auto count=owner.Count;
        Release_Owned_Render_Reference(reinterpret_cast<RefCountClass*>(member-0x10));
        if(owner.Count==count)net::Detach_Membership(list,member);
    }
}
void Register_Particle_Constants(void* object) {
    if(!object)throw std::invalid_argument("Null particle constants");
    auto* item=static_cast<RefCountClass*>(object);Storage().Items.push_back(item);item->AddRef();
}
std::size_t Particle_Registry_Count() noexcept {return Storage().Items.size();}
std::uintptr_t Clear_Particle_Registry() {
    auto& items=Storage().Items;
    for(auto* item:items)if(item) {
        Clear_Particle_Membership_List(&reinterpret_cast<Particle_Constants_View*>(item)->Particles);
    }
    std::uintptr_t result=0;
    for(auto*& item:items)if(item){result=Release_Owned_Render_Reference(item);item=nullptr;}
    items.clear();return result;
}
void Destroy_Particle_Registry() {
    auto& items=Storage().Items;for(auto*& item:items)if(item){Release_Owned_Render_Reference(item);item=nullptr;}
    std::vector<RefCountClass*,foundation::Allocator<RefCountClass*>>{}.swap(items);
}
}
namespace leaf {
std::uintptr_t Clear_Particle_Constants_OJ(){return engine::graphics::Clear_Particle_Registry();}
REIMPL_REPLACE(0x14019dcf0,leaf::Clear_Particle_Constants_OJ);
void Destroy_Static_Reference_Vector_ADE(){engine::graphics::Destroy_Particle_Registry();}
REIMPL_REPLACE(0x1407ebe00,leaf::Destroy_Static_Reference_Vector_ADE);
}
