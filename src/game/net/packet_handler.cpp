#include "game/net/async_socket.hpp"
#include "game/net/packet_handler.hpp"
#include "game/net/packet_port.hpp"
#include "game/application/development_session.hpp"
#include "game/net/local_addresses.hpp"
#include "game/timing/clock.hpp"
#include "core/hook.hpp"
#include <memory>
#include <system_error>
#include <cstdio>
std::uint16_t net::Packet_Port(std::uint16_t requested) noexcept {
    if(requested)return requested;
    const auto& session=engine::development::Current();
    return session.Enabled?static_cast<std::uint16_t>(session.Port):std::uint16_t{1234};
}

namespace {
template<class Fn> Fn slot(void* object,unsigned index){return reinterpret_cast<Fn>((*static_cast<void***>(object))[index]);}
void release(void* object){if(object)slot<void(*)(void*)>(object,1)(object);}
void retain(void* object){if(object)slot<void(*)(void*)>(object,0)(object);}
struct Reference {void* Object;~Reference(){release(Object);}};
struct Mutex {
    net::MutexPair& Pair;
    explicit Mutex(net::MutexPair& pair):Pair(pair){const auto result=WaitForSingleObject(Pair.Handle,10000);if(result!=WAIT_OBJECT_0 && result!=WAIT_ABANDONED)throw std::system_error(result==WAIT_TIMEOUT?ERROR_TIMEOUT:GetLastError(),std::system_category(),"packet handler lifecycle mutex");Pair.Owner="PacketHandler lifecycle";}
    ~Mutex(){Pair.Owner=nullptr;ReleaseMutex(Pair.Handle);}
};
void* delete_handler(void* self,unsigned flags){leaf::Destroy_Packet_Handler_TJ(self);if(flags&1)foundation::Deallocate(self);return self;}
void** handler_table(){static void* table[]={reinterpret_cast<void*>(delete_handler),reinterpret_cast<void*>(leaf::Packet_Thread_Loop_SS)};return table;}
bool open(void* self,std::uint16_t port,bool privateBind){
    auto& h=*static_cast<net::PacketReceiverView*>(self);leaf::Shutdown_Packet_Handler_TY(self);
    net::SocketConfiguration config;config.Address.Port=net::Packet_Port(port);if(privateBind)config.Address.Host=net::First_Private_Address();
    auto socket=std::unique_ptr<net::AsyncSocket>(new net::AsyncSocket(config));if(socket->Handle==INVALID_SOCKET)return false;
    Mutex lock(h.Mutex);socket->AddRef();h.Transport=socket.release();h.State=config.Address.Port;
    try{engine::threading::Start(net::Handler_Thread(self));}catch(...){release(h.Transport);h.Transport=nullptr;throw;}return true;
}
}
std::atomic<std::uint8_t>& net::Network_Pause_Flag() noexcept {static std::atomic<std::uint8_t> flag{0};return flag;}
void net::Set_Handler_Budget(void* self,RateBudget* budget){auto& h=*static_cast<PacketReceiverView*>(self);Mutex lock(h.Mutex);h.Budget=budget;}
namespace leaf {
void* Construct_Packet_Handler_PN(void* self,const char* name){
    auto* h=::new(self)net::PacketReceiverView;bool critical=false;
    try{
        engine::threading::Initialize(net::Handler_Thread(self),name);net::Handler_Thread(self).Vtable=handler_table();
        h->Incoming.Initialize();if(!InitializeCriticalSectionAndSpinCount(&h->Critical,4000))throw std::system_error(GetLastError(),std::system_category(),"packet queue critical section");critical=true;
        Create_Mutex_Handle_Pair(&h->Mutex);if(!h->Mutex.Handle)throw std::system_error(GetLastError(),std::system_category(),"packet handler mutex");
    }catch(...){if(critical)DeleteCriticalSection(&h->Critical);h->Incoming.Destroy();h->~PacketReceiverView();throw;}return self;
}
void* Pop_Received_Packet_MO(void* self){auto& h=*static_cast<net::PacketReceiverView*>(self);EnterCriticalSection(&h.Critical);PacketClass* packet=nullptr;if(h.Incoming.Count){packet=h.Incoming.Head->Next->Packet;h.Incoming.Pop_Front();}LeaveCriticalSection(&h.Critical);return packet;}
void Shutdown_Packet_Handler_TY(void* self){
    auto& h=*static_cast<net::PacketReceiverView*>(self);
    engine::threading::Stop(net::Handler_Thread(self));
    {Mutex lock(h.Mutex);void* old=h.Transport;h.Transport=nullptr;release(old);}
    Drain_Keyed_Queue_OU(self);
}
void* Destroy_Packet_Handler_TJ(void* self){
    auto& h=*static_cast<net::PacketReceiverView*>(self);auto& t=net::Handler_Thread(self);if(t.Handle!=INVALID_HANDLE_VALUE && t.Id==GetCurrentThreadId())throw std::logic_error("Cannot destroy packet handler from its worker");engine::threading::Stop(t);
    {Mutex lock(h.Mutex);void* old=h.Transport;h.Transport=nullptr;release(old);}
    try{Drain_Keyed_Queue_OU(self);}catch(...){
        // Final destruction cannot leave a throwing pool staging operation to
        // orphan queue packets. Drop pool ownership without allocating, then
        // release each queue reference; external packet references remain valid.
        EnterCriticalSection(&h.Critical);while(h.Incoming.Count){net::Primary_Packet_Pool()->Discard_Acquired(h.Incoming.Head->Next->Packet);h.Incoming.Pop_Front();}LeaveCriticalSection(&h.Critical);
    }
    h.Incoming.Destroy();Close_Handle_Pair(&h.Mutex);DeleteCriticalSection(&h.Critical);h.~PacketReceiverView();return Reset_Thread_Vtable_RX(self);
}
std::uint32_t Initialize_Packet_Handler_ST(void* self,std::uint16_t port,std::uint8_t privateBind){return open(self,port,privateBind!=0)?1:0;}
bool Rebind_Packet_Handler_TN(void* self,std::uint16_t port){return open(self,port,false);}
bool Rebind_Packet_Handler_TH(void* self,void** source){
    if(!source)return false;void* selected=*source;Reference consumed{selected};retain(selected);Reference extra{selected};
    auto& h=*static_cast<net::PacketReceiverView*>(self);
    Shutdown_Packet_Handler_TY(self);
    Mutex lock(h.Mutex);h.Transport=selected;extra.Object=nullptr; // extra reference is now handler-owned
    if(!selected)return false;h.State=1;
    try{engine::threading::Start(net::Handler_Thread(self));}catch(...){h.Transport=nullptr;release(selected);throw;}return true;
}
std::uint32_t Packet_Thread_Loop_SS(void* self){
    SYSTEM_INFO info{};GetSystemInfo(&info);if(info.dwNumberOfProcessors>1)SetThreadPriority(GetCurrentThread(),THREAD_PRIORITY_ABOVE_NORMAL);
    auto& h=*static_cast<net::PacketReceiverView*>(self);auto& t=net::Handler_Thread(self);
    while(engine::threading::Running(t).load(std::memory_order_acquire)){
        Sleep(3);if(!engine::threading::Running(t).load())break;
        if(!net::Network_Pause_Flag().load()){Mutex lock(h.Mutex);if(h.Budget)h.Budget->Update(engine::timing::Clock_Ticks()-engine::timing::Clock_Origin());Service_Packets_SM(self);}
    }
    engine::threading::Finished(t).store(1);return 0;
}
}
REIMPL_REPLACE(0x1402053b0,leaf::Construct_Packet_Handler_PN);
REIMPL_REPLACE(0x1402054c0,leaf::Destroy_Packet_Handler_TJ);
REIMPL_REPLACE(0x1402073d0,delete_handler);
REIMPL_REPLACE(0x140205870,leaf::Shutdown_Packet_Handler_TY);
REIMPL_REPLACE(0x1402056d0,leaf::Initialize_Packet_Handler_ST);
REIMPL_REPLACE(0x1402059f0,leaf::Rebind_Packet_Handler_TN);
REIMPL_REPLACE(0x140205de0,leaf::Rebind_Packet_Handler_TH);
REIMPL_REPLACE(0x1402060b0,leaf::Packet_Thread_Loop_SS);
REIMPL_REPLACE(0x140206200,leaf::Pop_Received_Packet_MO);
