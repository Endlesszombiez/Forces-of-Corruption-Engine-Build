#include "game/net/async_socket.hpp"
#include "game/application/development_session.hpp"
#include <cstdio>
#include <cstring>
#include <limits>
#include <mutex>
#pragma comment(lib,"ws2_32.lib")

namespace net {
namespace {
struct WinsockRuntime { std::mutex Lock; unsigned Users=0; };
WinsockRuntime& Runtime() { static WinsockRuntime runtime; return runtime; }
int Acquire_Winsock() {
    auto& runtime=Runtime();std::lock_guard lock(runtime.Lock);
    if(!runtime.Users) { WSADATA data{};const int error=::WSAStartup(MAKEWORD(2,2),&data);if(error) return error; }
    ++runtime.Users;return 0;
}
int Release_Winsock(bool* last=nullptr) noexcept {
    auto& runtime=Runtime();std::lock_guard lock(runtime.Lock);
    const bool final=--runtime.Users==0;if(last) *last=final;
    return final ? ::WSACleanup() : 0;
}
void Report(const char* operation,int error) noexcept {
    char description[512]{},message[768];
    ::FormatMessageA(FORMAT_MESSAGE_FROM_SYSTEM|FORMAT_MESSAGE_IGNORE_INSERTS,nullptr,error,0,description,sizeof(description),nullptr);
    std::snprintf(message,sizeof(message),"WinsockAsyncSocketImpl - %s failed, error %d: %s\n",operation,error,description);
    ::OutputDebugStringA(message);std::fputs(message,stderr);
    ::WSASetLastError(error);
}
bool Valid_Length(std::int64_t length) noexcept {
    if(length<0 || length>(std::numeric_limits<int>::max)()) { ::WSASetLastError(WSAEINVAL);return false; }
    return true;
}
}
void* Endpoint_To_Sockaddr(const void* source,void* destination) noexcept {
    const auto* in=static_cast<const unsigned char*>(source);auto* out=static_cast<unsigned char*>(destination);
    std::uint16_t port;std::memcpy(&port,in+4,2);
    const std::uint16_t family=AF_INET;std::memcpy(out,&family,2);
    port=::htons(port);std::memcpy(out+2,&port,2);
    std::uint32_t host;std::memcpy(&host,in,4);host=::htonl(host);std::memcpy(out+4,&host,4);
    return destination;
}
void* Endpoint_From_Sockaddr(void* destination,const void* source) noexcept {
    auto* out=static_cast<unsigned char*>(destination);const auto* in=static_cast<const unsigned char*>(source);
    // Preserve recovered access order, including aliasing behavior.
    std::memset(out,0,8);
    std::uint16_t port;std::memcpy(&port,in+2,2);port=::ntohs(port);std::memcpy(out+4,&port,2);
    std::uint32_t host;std::memcpy(&host,in+4,4);host=::ntohl(host);std::memcpy(out,&host,4);
    return destination;
}
AsyncSocket::AsyncSocket(const SocketConfiguration& configuration) : Configuration(configuration) { Initialize(); }
AsyncSocket::~AsyncSocket() { Close(); }
std::uint32_t AsyncSocket::Maximum_Datagram_Size() { return 1200; }
void AsyncSocket::Initialize() {
    if(Handle!=INVALID_SOCKET) return;
    if(engine::development::Current().Enabled){
        const auto port=Configuration.Address.Port;const auto base=engine::development::Current().Port;
        if(port && (port<base||port>base+15)){Report("development port outside leased block",WSAEACCES);return;}
    }
    const int error=Acquire_Winsock();
    if(error) { ::WSASetLastError(error);Report("WSAStartup",error);return; }
    Handle=::socket(AF_INET,SOCK_DGRAM,0);
    if(Handle==INVALID_SOCKET) { const int failure=::WSAGetLastError();Release_Winsock();::WSASetLastError(failure);Report("socket",failure);return; }
    sockaddr_in address{};Endpoint_To_Sockaddr(&Configuration.Address,&address);
    if(::bind(Handle,reinterpret_cast<const sockaddr*>(&address),sizeof(address))==SOCKET_ERROR) {
        const int failure=::WSAGetLastError();Close();Report("bind",failure);return;
    }
    auto option=[&](int name,const void* value,int bytes,const char* operation) {
        if(::setsockopt(Handle,SOL_SOCKET,name,static_cast<const char*>(value),bytes)==SOCKET_ERROR) Report(operation,::WSAGetLastError());
    };
    option(SO_RCVBUF,&Configuration.ReceiveSize,sizeof(Configuration.ReceiveSize),"SO_RCVBUF");
    option(SO_SNDBUF,&Configuration.SendSize,sizeof(Configuration.SendSize),"SO_SNDBUF");
    u_long nonblocking=Configuration.Nonblocking!=0;
    if(::ioctlsocket(Handle,FIONBIO,&nonblocking)==SOCKET_ERROR) Report("FIONBIO",::WSAGetLastError());
    const BOOL broadcast=Configuration.Broadcast!=0;option(SO_BROADCAST,&broadcast,sizeof(broadcast),"SO_BROADCAST");
}
std::int32_t AsyncSocket::Close() noexcept {
    if(Handle==INVALID_SOCKET) return 0;
    const int result=::closesocket(Handle);Handle=INVALID_SOCKET;
    bool last;const int cleanup=Release_Winsock(&last);return last ? cleanup : result;
}
bool AsyncSocket::Local_Endpoint(Endpoint& output) const noexcept {
    sockaddr_in address{};int bytes=sizeof(address);
    if(::getsockname(Handle,reinterpret_cast<sockaddr*>(&address),&bytes)==SOCKET_ERROR) return false;
    Endpoint_From_Sockaddr(&output,&address);return true;
}
std::int32_t AsyncSocket::Clear_Error() {
    if(Handle==INVALID_SOCKET) return 0;
    int error=0,bytes=sizeof(error);
    ::getsockopt(Handle,SOL_SOCKET,SO_ERROR,reinterpret_cast<char*>(&error),&bytes);
    error=0;return ::setsockopt(Handle,SOL_SOCKET,SO_ERROR,reinterpret_cast<const char*>(&error),bytes);
}
bool AsyncSocket::Bytes_Available(std::uint64_t* output) {
    u_long bytes=0;
    if(::ioctlsocket(Handle,FIONREAD,&bytes)==SOCKET_ERROR) { Report("FIONREAD",::WSAGetLastError());return false; }
    *output=bytes;return true;
}
bool AsyncSocket::Receive(char* buffer,std::int64_t length,std::uint64_t* received,void* endpoint) {
    if(!Valid_Length(length)) return false;
    sockaddr_in address{};int bytes=sizeof(address);
    const int result=::recvfrom(Handle,buffer,static_cast<int>(length),0,reinterpret_cast<sockaddr*>(&address),&bytes);
    if(result==SOCKET_ERROR) return false;
    *received=static_cast<std::uint64_t>(result);Endpoint_From_Sockaddr(endpoint,&address);return true;
}
bool AsyncSocket::Send(const char* buffer,std::int64_t length,std::uint64_t* sent,const void* endpoint) {
    if(!Valid_Length(length)) return false;
    sockaddr_in address{};Endpoint_To_Sockaddr(endpoint,&address);
    const int result=::sendto(Handle,buffer,static_cast<int>(length),0,reinterpret_cast<const sockaddr*>(&address),sizeof(address));
    if(result==SOCKET_ERROR) return false;
    *sent=static_cast<std::uint64_t>(result);return true;
}
std::int32_t AsyncSocket::Last_Error() { return ::WSAGetLastError(); }
void* Read_Host_Endpoint(void* destination,const void* source) { return Endpoint_From_Sockaddr(destination,source); }
std::int32_t Close_Socket(void* self) { return static_cast<AsyncSocket*>(self)->Close(); }
}

namespace leaf {
void** Create_Winsock_Async_Socket_CU(void** output,const void* configuration) {
    *output=nullptr;
    net::SocketConfiguration config;std::memcpy(&config,configuration,sizeof(config));
    auto* socket=new net::AsyncSocket(config);
    if(socket->Handle==INVALID_SOCKET) { delete socket;return output; }
    socket->AddRef();*output=socket;return output;
}
void* Construct_Async_Socket_TC(void* self,const void* configuration) {
    net::SocketConfiguration config;std::memcpy(&config,configuration,sizeof(config));
    return ::new(self) net::AsyncSocket(config);
}
void* WinsockAsyncSocketImpl_Destroy_OI(void* self) {
    static_cast<net::AsyncSocket*>(self)->~AsyncSocket();
    void* baseTable;std::memcpy(&baseTable,self,sizeof(baseTable));return baseTable;
}
void* WinsockAsyncSocketImpl_Delete_OS(void* self,std::uint32_t flags) {
    static_cast<net::AsyncSocket*>(self)->~AsyncSocket();
    if(flags&1) net::AsyncSocket::operator delete(self);return self;
}
void Initialize_Async_Socket_SR(void* self) { static_cast<net::AsyncSocket*>(self)->Initialize(); }
std::int32_t WinsockAsyncSocketImpl_Clear_Error_OP(void* self) { return static_cast<net::AsyncSocket*>(self)->Clear_Error(); }
bool Socket_Bytes_Available_SK(void* self,std::uint64_t* output) { return static_cast<net::AsyncSocket*>(self)->Bytes_Available(output); }
std::uint32_t Receive_Datagram_SY(void* self,char* data,std::int32_t length,std::int64_t* received,void* address) {
    std::uint64_t count;if(!static_cast<net::AsyncSocket*>(self)->Receive(data,length,&count,address)) return 0;
    *received=static_cast<std::int64_t>(count);return 1;
}
bool WinsockAsyncSocketImpl_Send_To_NM(void* self,const char* data,std::int32_t length,std::int64_t* sent,const void* address) {
    std::uint64_t count;if(!static_cast<net::AsyncSocket*>(self)->Send(data,length,&count,address)) return false;
    *sent=static_cast<std::int64_t>(count);return true;
}
std::int32_t Socket_Last_Error_SE() { return ::WSAGetLastError(); }
void* Address_To_Sockaddr(const void* source,void* destination) { return net::Endpoint_To_Sockaddr(source,destination); }
}
REIMPL_REPLACE(0x140227030,leaf::Create_Winsock_Async_Socket_CU);
REIMPL_REPLACE(0x140227110,leaf::Construct_Async_Socket_TC);
REIMPL_REPLACE(0x140227160,leaf::WinsockAsyncSocketImpl_Destroy_OI);
REIMPL_REPLACE(0x1402276d0,leaf::WinsockAsyncSocketImpl_Delete_OS);
REIMPL_REPLACE(0x140227410,leaf::Initialize_Async_Socket_SR);
REIMPL_REPLACE(0x1402271b0,leaf::WinsockAsyncSocketImpl_Clear_Error_OP);
REIMPL_REPLACE(0x140227230,leaf::Socket_Bytes_Available_SK);
REIMPL_REPLACE(0x1402272f0,leaf::Receive_Datagram_SY);
REIMPL_REPLACE(0x140227380,leaf::WinsockAsyncSocketImpl_Send_To_NM);
REIMPL_REPLACE(0x140227400,leaf::Socket_Last_Error_SE);
REIMPL_REPLACE(0x140227690,net::Close_Socket);
REIMPL_REPLACE(0x140202390,net::Read_Host_Endpoint);
REIMPL_REPLACE(0x1402023e0,leaf::Address_To_Sockaddr);
