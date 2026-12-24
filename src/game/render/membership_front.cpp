#include "membership_front.hpp"
#include "game/net/packet_pool.hpp"
#include "game/leaf/leaf_lo/leaf_api_lo.hpp"
#include "core/hook.hpp"
namespace net {
void* Front_Membership(void* self) {
    auto& list=*static_cast<MembershipListLayout*>(self);
    return list.Sentinel.RingNext==&list.Sentinel?nullptr:list.Sentinel.RingNext->Reserved18;
}
}
REIMPL_REPLACE(0x14053bd80,net::Front_Membership);
namespace leaf {void* List_Front_Value_Or_Null_LO_Entry(void* self){return net::Front_Membership(self);}}
