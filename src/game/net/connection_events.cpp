#include "game/net/connection_events.hpp"
#include "core/hook.hpp"
#include <windows.h>
#include <cstddef>
#include <cstdio>
#include <cstring>
namespace {
// ConnectionClass event prefix; the complete owned layout is in connection.hpp.
struct ConnectionEventView {
    std::uint32_t State;
    unsigned char Reserved04[0x3c];
    std::uint64_t Address;
};
static_assert(offsetof(ConnectionEventView,Address)==0x40);
void diagnostic(const ConnectionEventView& c,const char* message) noexcept {
    std::uint32_t host;std::uint16_t port;
    std::memcpy(&host,&c.Address,4);
    std::memcpy(&port,reinterpret_cast<const char*>(&c.Address)+4,2);
    char text[192];
    std::snprintf(text,sizeof(text),"Connection: %s for %u.%u.%u.%u:%u\n",
        message,host>>24,(host>>16)&255,(host>>8)&255,host&255,port);
    OutputDebugStringA(text);std::fputs(text,stderr);
}
}
std::uint8_t net::Connection_Event(std::uint32_t event,void* connection) noexcept {
    if(!connection)return 0;
    auto& c=*static_cast<ConnectionEventView*>(connection);
    if(event==0){c.State=6;diagnostic(c,"timed out");}
    else if(event==1){
        if(c.State!=4){diagnostic(c,"ignoring unreachable while connecting");return 1;}
        c.State=7;diagnostic(c,"peer unreachable");
    }
    return 0;
}
bool leaf::Connection_Error_Callback_SQ(std::int32_t error,void* connection){
    return net::Connection_Event(static_cast<std::uint32_t>(error),connection)!=0;
}
REIMPL_REPLACE(0x14020a1d0,leaf::Connection_Error_Callback_SQ);
