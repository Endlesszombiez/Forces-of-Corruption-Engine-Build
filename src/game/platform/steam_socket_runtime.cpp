#include "game/platform/steam_socket.hpp"
#include "game/platform/steam_lifecycle.hpp"
#include "game/net/primary_network.hpp"
#include "game/net/callbacks.hpp"
#include <stdexcept>
namespace engine::steam {
namespace {
Interfaces* Context(){return Shared_Context().Get();}
std::uint8_t& Logged_On(){return Shared_Lease().Logged_On();}
void Notify(std::uint64_t peer){
    auto* handler=net::Primary_Handler();
    if(!handler)throw std::logic_error("Steam peer failure without primary network handler");
    net::Error_Callbacks(handler).Dispatch_Error(handler,&peer);
}
}
const Socket_Runtime& Socket_Services(){
    static const Socket_Runtime services{Context,Acquire_API,Release_API,Callbacks,Logged_On,Notify};return services;
}
}
