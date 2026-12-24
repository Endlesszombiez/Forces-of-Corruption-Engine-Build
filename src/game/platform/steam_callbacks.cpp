#include "game/platform/steam_callbacks.hpp"
#include "game/platform/steam_context.hpp"
#include <stdexcept>
namespace engine::steam {
Callback_Service::Callback_Service(Callback_Api api):Api_(api){
    if(!api.Run || !api.Register || !api.Unregister || !api.Register_Result || !api.Unregister_Result)
        throw std::invalid_argument("Incomplete Steam callback API");
}
void Callback_Service::Run(){Api_.Run();}
void Callback_Service::Register(void* callback,std::int32_t kind){Api_.Register(callback,kind);}
void Callback_Service::Unregister(void* callback){Api_.Unregister(callback);}
std::uintptr_t Callback_Service::Register_Result(void* result,std::uint64_t handle){return Api_.Register_Result(result,handle);}
void Callback_Service::Unregister_Result(void* result,std::uint64_t handle){Api_.Unregister_Result(result,handle);}
Callback_Service& Callbacks(){static Callback_Service service(Shared_Callback_Api());return service;}
}
