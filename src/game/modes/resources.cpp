#include "game/net/acquired_packet.hpp"
#include "game/net/packet_filter.hpp"
#include "game/core/debug.hpp"
#include "resources.hpp"
#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include <array>
#include <cstring>
#include <stdexcept>
namespace game {std::uint32_t crc32_bytes(const void*,std::uint32_t,std::uint32_t) noexcept;}
namespace engine::modes {
void Begin_Vote(void* self,const char* name){
    auto& vote=*static_cast<Vote_Resources*>(self);
    std::array<Vote_Record,players::kPlayerCapacity> records;int count=0;
    for(int i=0;i<players::Primary_Count();++i){
        auto* player=static_cast<std::byte*>(collision::Find_Owner_By_Index(players::Primary_Storage(),i));
        if(!player)throw std::logic_error("Vote player index is missing");
        if(player[0x62]==std::byte{0})continue;
        if(count==players::kPlayerCapacity)throw std::length_error("Vote player capacity exceeded");
        std::int32_t id;std::memcpy(&id,player+0x4c,4);records[count++]={id,0,0};
    }
    // Complete fallible preparation before publishing a new vote session.
    leaf::Assign_String_TA(&vote.Name,name,std::strlen(name));
    vote.Hash=game::crc32_bytes(vote.Name.c_str(),static_cast<std::uint32_t>(vote.Name.Size),0);
    std::memcpy(vote.Records,records.data(),count*sizeof(Vote_Record));vote.Count=count;vote.Active=1;
}
REIMPL_REPLACE(0x1404907c0,Begin_Vote);
void Enqueue_Vote_Packet(void* self,PacketClass* packet){
    net::Acquired_Packet owner{*net::Primary_Packet_Pool(),packet};
    static_cast<Vote_Resources*>(self)->Packets.Append(packet);owner.Release();
}
void Process_Vote_Packets(void* self){
    auto& vote=*static_cast<Vote_Resources*>(self);if(!vote.Active)return;
    while(vote.Packets.ActiveCount>0){
        auto* packet=vote.Packets.Vector[0];
        --vote.Packets.ActiveCount;
        if(vote.Packets.ActiveCount)std::memmove(vote.Packets.Vector,vote.Packets.Vector+1,static_cast<std::size_t>(vote.Packets.ActiveCount)*sizeof(PacketClass*));
        net::Acquired_Packet owner{*net::Primary_Packet_Pool(),packet};
        if(net::Consume_Packet_Filter(net::Packet_Filter(net::PacketFilterId::Kind5),packet)){
            const auto dialog=packet->Read_Bits(32);const auto voter=static_cast<std::int32_t>(packet->Read_Bits(32));
            const auto type=static_cast<std::int32_t>(packet->Read_Bits(32));const auto parameter=packet->Read_Bits(32);
            if(voter!=-1 && dialog==vote.Hash)for(int i=0;i<vote.Count;++i){
                auto& record=vote.Records[i];if(record.Player==voter){
                    record.Type=type;record.Parameter=parameter;
                    Debug_Printf("Registered vote for dialog %s. Type = %d, Param = %d\n",vote.Name.c_str(),type,parameter);break;
                }
            }
        }
        owner.Return();
    }
}

}
