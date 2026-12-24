#include "publication.hpp"
#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/net/acquired_packet.hpp"
#include "game/net/packet_publication.hpp"
#include "game/net/primary_network.hpp"
#include "game/players/registry_access.hpp"
#include <cstring>
namespace events {
void Broadcast_Packet(PacketClass* packet,bool reliable) {
    if(!packet)return;
    auto& pool=*net::Primary_Packet_Pool();
    net::Acquired_Packet source{pool,packet};
    auto& connections=*net::Primary_Connections();
    for(int i=0;i<players::Primary_Count();++i) {
        void* player=collision::Find_Owner_By_Index(players::Primary_Storage(),i);
        if(!player)continue;
        std::int32_t id;std::memcpy(&id,static_cast<std::byte*>(player)+0x4c,sizeof(id));
        if(id==leaf::Current_Pointer_Field_4C(players::Primary_Storage()))continue;
        auto* connection=connections.By_Id(id);if(!connection)continue;
        net::Acquired_Packet copy{pool,pool.Acquire()};
        copy.Packet->Assign(packet);
        net::Send_Acquired_Packet(connection,copy.Release(),reliable);
    }
    source.Return();
}
}
