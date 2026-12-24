#include "game/platform/steam_identity.hpp"
#include <cstring>
namespace engine::steam {
namespace {
template<class T>T Method(void* object,unsigned slot) {
    return reinterpret_cast<T>((*static_cast<void***>(object))[slot]);
}
}
Identity_State& Shared_Identity() { static Identity_State state;return state; }
bool Identity_State::Initialize(Provider& context,Lease_State& lease,Lifecycle_Api api,Warning_Hook warning) {
    Reset_Startup_Values();
    if(!Enabled)return true;
    lease.Acquire(context,api,warning);
    if(!context.Get()->Fields[6] || !context.Get()->Fields[1])return false;
    User_Id id;
    auto* user=context.Get()->Fields[1];
    const auto* value=Method<User_Id*(*)(void*,User_Id*)>(user,2)(user,&id);
    const auto attributes=value->Attributes;
    const auto kind=attributes&0xf00000u;
    const auto universe=attributes>>24;
    if(kind-1u>0xaffffeu || universe-1u>3u)return false;
    if(kind==0x100000u && (!value->Account || (attributes&0xfffffu)>4))return false;
    if(kind==0x700000u && (!value->Account || (attributes&0xfffffu)))return false;
    if(kind==0x300000u && !value->Account)return false;
    auto* apps=context.Get()->Fields[6];
    if(!Method<bool(*)(void*)>(apps,0)(apps))return false;
    user=context.Get()->Fields[1];
    Method<void(*)(void*,User_Id*)>(user,2)(user,&id);
    std::memcpy(&Id,&id,sizeof Id);Account=id.Account;
    apps=context.Get()->Fields[6];
    Apps_Flag=Method<std::uint8_t(*)(void*)>(apps,3)(apps);
    return true;
}
}
