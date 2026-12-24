#include "frame_information.hpp"
#include "frame_synchronizer.hpp"
#include "game/foundation/owned_trivial_vector.hpp"
#include "game/players/registry_access.hpp"
#include "game/net/primary_network.hpp"
#include "game/net/connection_metrics.hpp"
#include <bit>
#include <stdexcept>
namespace engine::simulation {
namespace {
template<class T>T& At(void* self,std::size_t offset){return *reinterpret_cast<T*>(static_cast<std::byte*>(self)+offset);}
}
void Register_Frame_Information(void* self,std::int32_t player,std::uint32_t frame,std::uint32_t commands,std::uint32_t checksum){
 auto& histories=At<History_Vector>(self,0xc60);
 if(player<0 || player>=histories.Count())throw std::out_of_range("Frame information sender is outside synchronizer history storage");
 auto* history=histories[player];if(!history || (history->Latest!=UINT32_MAX && history->Latest>=frame))return;
 // Recovered ordering commits Latest before the connection service lookup.
 history->Latest=frame;
 auto* connection=net::Primary_Connections()->By_Id(player);
 const auto measured_rate=At<std::int32_t>(self,0x1c);
 if(connection && measured_rate){const auto half=std::bit_cast<std::int32_t>(net::Connection_Round_Trip(connection))>>1;const auto step=1000/measured_rate;if(step)history->Estimated=frame+static_cast<std::uint32_t>(half/step);}
 const auto slot=static_cast<std::uint8_t>(frame);history->Frames[slot]={frame,checksum,commands};
 const auto current=At<std::uint32_t>(self,0);auto& mismatch=At<std::uint8_t>(self,0x35);
 const auto& local=At<Frame_History>(self,0x54).Frames[slot];
 if(current && frame<=current && static_cast<std::uint16_t>(checksum)!=static_cast<std::uint16_t>(local.Checksum) && !mismatch){mismatch=1;At<std::uint32_t>(self,0x28)=current;}
 if(frame)for(unsigned i=0;i<128;++i){--frame;if(std::bit_cast<std::int32_t>(frame)<0)break;auto& old=history->Frames[static_cast<std::uint8_t>(frame)];if(old.Frame!=frame && old.Frame!=UINT32_MAX)old={frame,0,commands};}
}
}
