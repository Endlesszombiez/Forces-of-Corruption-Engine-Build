#include "game/platform/steam_connection.hpp"
#include "game/platform/steam_socket.hpp"
#include "game/platform/steam_lobby.hpp"
#include "game/platform/steam_persona.hpp"
#include "game/net/primary_network.hpp"
#include "game/net/nat_utility.hpp"
#include "game/leaf/leaf_ux/leaf_api_ux.hpp"
#include "game/leaf/leaf_uu/leaf_api_uu.hpp"
#include "core/hook.hpp"
#include <memory>
#include <stdexcept>
namespace {
void Retain(void* p){(*static_cast<std::uint32_t(***)(void*)>(p))[0](p);}
void Release(void* p){(*static_cast<std::uint32_t(***)(void*)>(p))[1](p);}
}
namespace leaf {
bool Initialize_Custom_Socket_UU(const void* name,void** socket) {
    const auto* text=static_cast<const game_stl::String*>(name);
    const bool previous=net::Primary_Nat_Lease().load()!=0;
    net::Primary_Nat_Utility().Acquire();
    auto release_nat=[&]{
        net::Primary_Nat_Utility().Release();
        if(previous && !net::Primary_Network_Initialized().load()){net::Primary_Nat_Utility().Release();net::Primary_Nat_Lease()=0;}
    };
    bool success=false;
    try {
        success=net::Configure_Primary_Custom(text?text->c_str():nullptr,socket);
    }catch(...){release_nat();throw;}
    if(previous || !success)release_nat();
    if(success)net::Primary_Nat_Lease()=1;
    return success;
}
REIMPL_REPLACE(0x1402086f0,leaf::Initialize_Custom_Socket_UU);
bool Initialize_Steam_Connection_UX(void* self) {
    auto* service=static_cast<engine::steam::Connection*>(self);
    if(service->Socket)return true;
    if(service->Implementation)throw std::logic_error("Reentrant Steam connection initialization");
    net::Shutdown_Primary_Services();
    std::unique_ptr<engine::steam::Steam_Socket> pending(new engine::steam::Steam_Socket);
    service->Implementation=pending.get();
    struct Release_Reference {void operator()(engine::steam::Steam_Socket* value)const{value->Release();}};
    std::unique_ptr<engine::steam::Steam_Socket,Release_Reference> retained;
    void* temporary=nullptr;
    struct Reference {void*& Value;~Reference(){if(Value)Release(Value);}} reference{temporary};
    try {
        if(!pending->Initialize()){service->Implementation=nullptr;return false;}
        engine::steam::Arm_Connection_Exit_Cleanup();
        pending->AddRef();retained.reset(pending.release());
        temporary=retained.get();Retain(temporary);
        auto* lobby=engine::steam::Get_Lobby();
        if(Initialize_Custom_Socket_UU(engine::steam::Persona_Identity(lobby),&temporary)){service->Socket=retained.release();return true;}
    }catch(...){
        service->Socket=nullptr;service->Implementation=nullptr;throw;
    }
    service->Socket=nullptr;service->Implementation=nullptr;return false;
}
REIMPL_REPLACE(0x14006a250,leaf::Initialize_Steam_Connection_UX);
}
