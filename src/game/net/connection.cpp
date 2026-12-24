#include "game/net/packet_publication.hpp"
#include "game/net/acquired_packet.hpp"
#include "game/net/connection_metrics.hpp"
#include "game/net/connection.hpp"
#include "game/net/connection_events.hpp"
#include "game/net/packet_filter.hpp"
#include "game/timing/clock.hpp"
#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include "game/leaf/leaf_sx/leaf_api_sx.hpp"
#include <algorithm>
#include <climits>
#include <cstring>
#include <memory>
#include <stdexcept>
#include <system_error>
namespace {
struct HandlerLock {
    net::MutexPair* Mutex=nullptr;
    explicit HandlerLock(void* handler){
        if(!handler)return;
        Mutex=&static_cast<net::PacketReceiverView*>(handler)->Mutex;
        const auto result=WaitForSingleObject(Mutex->Handle,10000);
        if(result!=WAIT_OBJECT_0 && result!=WAIT_ABANDONED)throw std::system_error(result==WAIT_TIMEOUT?ERROR_TIMEOUT:GetLastError(),std::system_category(),"connection handler mutex");
    }
    ~HandlerLock(){if(Mutex)ReleaseMutex(Mutex->Handle);}
};
struct ConnectionLock {
    net::Connection& Owner;HandlerLock Handler;
    explicit ConnectionLock(net::Connection& c):Owner(c),Handler(c.Handler){EnterCriticalSection(&c.Lock.Value);}
    ~ConnectionLock(){LeaveCriticalSection(&Owner.Lock.Value);}
};
struct Free {void operator()(void* p)const noexcept{foundation::Deallocate(p);}};
using Text=std::unique_ptr<char,Free>;
Text copy_name(const char* text){
    if(!text)return {};
    const auto n=std::strlen(text);
    // The protocol has a one-byte name length; do not emit wrapped lengths.
    if(n>255)throw std::length_error("Connection name exceeds wire length");
    Text copy(static_cast<char*>(foundation::Allocate(n+1)));std::memcpy(copy.get(),text,n+1);return copy;
}
template<class T,class... A>T* make(A&&... args){
    void* storage=foundation::Allocate(sizeof(T));
    try{return ::new(storage)T(std::forward<A>(args)...);}catch(...){foundation::Deallocate(storage);throw;}
}
struct DeleteSequencer {void operator()(net::Sequencer* p)const{if(p){p->~Sequencer();foundation::Deallocate(p);}}};
using Reliable=std::unique_ptr<net::Sequencer,DeleteSequencer>;
Reliable sequencer(const void* address,void* handler,net::Connection& c){
    Reliable value(make<net::Sequencer>(address,handler));value->Callback=net::Connection_Event;value->Context=&c;return value;
}
void delete_handler(void* handler){if(handler){leaf::Destroy_Packet_Handler_TJ(handler);foundation::Deallocate(handler);}}
struct HandlerOwner {void* Value=nullptr;~HandlerOwner(){delete_handler(Value);}void* Release(){auto* p=Value;Value=nullptr;return p;}};
bool prepare_handler(void*& handler,HandlerOwner& owner,std::uint16_t port){
    if(handler)return true;
    void* storage=foundation::Allocate(sizeof(net::PacketReceiverView));
    try{owner.Value=leaf::Construct_Packet_Handler_PN(storage,"Connection packets");}catch(...){foundation::Deallocate(storage);throw;}
    if(!leaf::Initialize_Packet_Handler_ST(owner.Value,port,0))return false;
    handler=owner.Value;return true;
}
struct Acquired {
    PacketClass* Packet=nullptr;
    ~Acquired(){if(Packet)net::Primary_Packet_Pool()->Discard_Acquired(Packet);}
    PacketClass* Release(){auto* p=Packet;Packet=nullptr;return p;}
};
bool view(BitStreamClass& out,const PacketClass& p){
    if(!p.Storage || p.Buffer!=p.Storage || p.Length<0 || p.Length>p.BufferBytes || p.BufferBytes>INT_MAX/8 || p.Read_Position<0 || p.Read_Position>=p.Length*8)return false;
    out.Buffer=p.Storage;out.Read_Position=p.Read_Position;
    out.Read_Limit=(std::min)(p.Read_Limit,p.Length*8+1);return true;
}
void handshake(PacketClass& p,const char* token,const char* name){
    p.Reset();
    if(!net::Write_Packet_Filter(net::Packet_Filter(net::PacketFilterId::Handshake0),&p) || !p.Write_CString(token) || !p.Write_CString(name))throw std::length_error("Connection handshake exceeds packet buffer");
}
void dispose(net::PacketQueue& queue)noexcept{
    for(auto* n=queue.Head->Next;n!=queue.Head;n=n->Next)net::Primary_Packet_Pool()->Discard_Acquired(n->Packet);
    queue.Destroy();
}
}
net::Connection::Connection(){Incoming.Initialize();}
net::Connection::~Connection() noexcept(false){
    void* owned=OwnsHandler?Handler:nullptr;
    if(owned){auto& thread=Handler_Thread(owned);if(thread.Id==GetCurrentThreadId() && thread.Handle!=INVALID_HANDLE_VALUE)throw std::logic_error("Cannot destroy connection from its owned worker");engine::threading::Stop(thread);}
    {
        ConnectionLock guard(*this);
        if(Handler)Packet_Callbacks(Handler).Remove(reinterpret_cast<void*>(Connection_Packet_Callback),this);
        DeleteSequencer{}(Reliable);Reliable=nullptr;
        dispose(Incoming);foundation::Deallocate(LocalName);foundation::Deallocate(RemoteName);
        LocalName=RemoteName=nullptr;Handler=nullptr;
    }
    delete_handler(owned);
}
net::Connection* net::Create_Connection(){return make<Connection>();}
void net::Delete_Connection(Connection* c){if(c){c->~Connection();foundation::Deallocate(c);}}
bool net::Connection::Listen(const char* name,ConnectionAccept accept,void* context,void* handler,std::uint16_t port){
    if(!name || Handler || State)return false;
    auto local=copy_name(name);HandlerOwner owned;if(!prepare_handler(handler,owned,port))return false;
    HandlerLock guard(handler);
    Packet_Callbacks(handler).Add(reinterpret_cast<void*>(Connection_Packet_Callback),this);
    LocalName=local.release();Accept=accept;Context=context;Accepting=1;Handler=handler;OwnsHandler=owned.Value?1:0;owned.Release();State=1;return true;
}
bool net::Connection::Connect(const void* address,const char* name,void* handler,std::uint16_t port,const char* expectedPeer){
    if(!address || !name || Handler || State)return false;
    auto local=copy_name(name),remote=copy_name(expectedPeer);HandlerOwner owned;if(!prepare_handler(handler,owned,port))return false;
    HandlerLock guard(handler);auto reliable=sequencer(address,handler,*this);
    Packet_Callbacks(handler).Add(reinterpret_cast<void*>(Connection_Packet_Callback),this);
    LocalName=local.release();RemoteName=remote.release();std::memcpy(&Address,address,8);Reliable=reliable.release();
    Handler=handler;OwnsHandler=owned.Value?1:0;owned.Release();StartTime=engine::timing::Clock_Elapsed();LastHello=0;State=2;return true;
}
void net::Connection::Service(){Service_At(engine::timing::Clock_Elapsed());}
void net::Connection::Service_At(std::uint32_t now){
    ConnectionLock guard(*this);
    if(State==3 || State==4){
        if(Reliable)Reliable->Service_At(now);
        if(State==3 && Reliable && !Reliable->Pending.Count)State=4;
        return;
    }
    if(State!=2)return;
    auto* response=Reliable?static_cast<PacketClass*>(leaf::Peek_Complete_Packet_SX(Reliable)):nullptr;
    if(response){
        BitStreamClass stream(nullptr,0);char token[256]{},peer[256]{};
        const bool accepted=view(stream,*response) && Consume_Packet_Filter(Packet_Filter(PacketFilterId::Handshake0),&stream) && stream.Read_Char_Buffer(token,256) && !std::strcmp(token,kConnectionResponse) && stream.Read_Char_Buffer(peer,256) &&
            (!std::memcmp(&response->TagValue,&Address,8) || !RemoteName || !std::strcmp(RemoteName,peer));
        auto remote=accepted && !RemoteName?copy_name(peer):Text{};
        auto replacement=accepted?::Reliable{}:sequencer(&Address,Handler,*this);
        Acquired consumed{static_cast<PacketClass*>(leaf::Pop_Sequenced_Packet_BW(Reliable))};
        if(accepted){if(remote)RemoteName=remote.release();std::memcpy(&Address,&response->TagValue,8);Reliable->Address=Address;State=4;return;}
        DeleteSequencer{}(Reliable);Reliable=replacement.release();
    }
    if(now-StartTime>60000U){State=5;return;}
    if(now-LastHello>1000U){
        Acquired hello{Primary_Packet_Pool()->Acquire()};handshake(*hello.Packet,kConnectionHello,LocalName);
        hello.Packet->Kind=1;std::memcpy(&hello.Packet->TagValue,&Address,8);std::uint8_t blocked=0;
        leaf::Send_Packet_With_Rate_Limit_BS(Handler,hello.Packet,&blocked,0);LastHello=now;
    }
}
bool net::Connection::Receive(PacketClass* packet){
    if(!packet)return false;ConnectionLock guard(*this);BitStreamClass stream(nullptr,0);char token[256]{},name[256]{};
    if(!view(stream,*packet))return false;
    if(Peek_Packet_Filter(Packet_Filter(PacketFilterId::Handshake1),&stream)){
        if(!Consume_Packet_Filter(Packet_Filter(PacketFilterId::Handshake1),&stream) || !stream.Read_Char_Buffer(name,256) || !RemoteName || std::strcmp(name,RemoteName))return false;
        std::memcpy(&Address,&packet->TagValue,8);if(Reliable)Reliable->Address=Address;
        Primary_Packet_Pool()->Discard_Acquired(packet);LastReceive=engine::timing::Clock_Elapsed();return true;
    }
    if(State==4){
        if(packet->Kind!=1 || std::memcmp(&Address,&packet->TagValue,8))return false;
        Incoming.Push_Back(packet);LastReceive=engine::timing::Clock_Elapsed();return true;
    }
    if(State!=1 || packet->Kind!=1 || !Consume_Packet_Filter(Packet_Filter(PacketFilterId::Handshake0),&stream) || !stream.Read_Char_Buffer(token,256) || std::strcmp(token,kConnectionHello) || !stream.Read_Char_Buffer(name,256))return false;
    // Complete all owned allocation before consulting an accept callback that
    // can publish this listener into its connection group.
    auto remote=copy_name(name);auto reliable=sequencer(&packet->TagValue,Handler,*this);
    Acquired response{Primary_Packet_Pool()->Acquire()};handshake(*response.Packet,kConnectionResponse,LocalName);
    reliable->Pending.Push_Back(response.Packet);response.Packet->Kind=0;response.Packet->Sequence=reliable->NextSequence++;
    std::memcpy(&response.Packet->TagValue,&packet->TagValue,8);
    if(Accept && !Accept(&packet->TagValue,name,Context))return false;
    std::memcpy(&Address,&packet->TagValue,8);RemoteName=remote.release();Reliable=reliable.release();State=3;response.Release();
    Primary_Packet_Pool()->Discard_Acquired(packet);LastReceive=engine::timing::Clock_Elapsed();
    // A published response remains pending if the initial send fails. Never
    // throw back into the receive pump after consuming its input packet.
    try{
        auto* pending=Reliable->Pending.Head->Next->Packet;std::uint8_t blocked=0;
        if(leaf::Send_Packet_With_Rate_Limit_BS(Handler,pending,&blocked,0))
            pending->Field88=pending->Field8c=engine::timing::Clock_Elapsed();
    }catch(...){OutputDebugStringA("Connection response send failed; pending response retained for retry\n");}
    return true;
}
bool net::Connection_Packet_Callback(void* packet,void* connection){return connection && static_cast<Connection*>(connection)->Receive(static_cast<PacketClass*>(packet));}
bool net::Connection::Send(PacketClass* packet,bool reliable,std::uint8_t* blocked){
    ConnectionLock guard(*this);if(!packet || State!=4 || !Handler || (reliable && !Reliable))return false;
    std::uint8_t local=0;bool result;
    if(reliable)result=Reliable->Queue_Reliable(packet,&local)!=0;
    else{packet->Kind=1;std::memcpy(&packet->TagValue,&Address,8);result=leaf::Send_Packet_With_Rate_Limit_BS(Handler,packet,&local,0);}
    if(blocked)*blocked=local;return result;
}
bool net::Send_Acquired_Packet(Connection* connection,PacketClass* packet,bool reliable) {
    Acquired_Packet owner{*Primary_Packet_Pool(),packet};
    if(!connection || !packet) { owner.Return();return false; }
    ConnectionLock guard(*connection);
    if(connection->State!=4 || !connection->Handler || (reliable && !connection->Reliable)) {owner.Return();return false;}
    bool consumed=false,result=false;std::uint8_t blocked=0;
    try {
        if(reliable)result=Queue_Reliable_Tracked(*connection->Reliable,packet,&blocked,consumed)!=0;
        else result=connection->Send(packet,false,&blocked);
    }catch(...) {if(consumed)owner.Release();throw;}
    if(consumed)owner.Release();else owner.Return();
    return result;
}
PacketClass* net::Connection::Read(bool reliable,bool pop,const void* filter){
    ConnectionLock guard(*this);if(State!=4)return nullptr;
    if(reliable){
        if(!Reliable)return nullptr;
        auto* p=static_cast<PacketClass*>(leaf::Peek_Complete_Packet_SX(Reliable));
        if(!p || (filter && !Peek_Packet_Filter(filter,p)))return nullptr;
        return pop?static_cast<PacketClass*>(leaf::Pop_Sequenced_Packet_BW(Reliable)):p;
    }
    if(!Incoming.Count)return nullptr;auto* p=Incoming.Head->Next->Packet;
    if(filter && !Peek_Packet_Filter(filter,p))return nullptr;
    if(pop)Incoming.Pop_Front();return p;
}
std::uint32_t net::Connection::State_Value(){ConnectionLock guard(*this);return State;}
std::uint64_t net::Connection::Address_Value(){ConnectionLock guard(*this);return Address;}
namespace leaf {
void* Construct_Synchronized_Record_NY(void* self){return ::new(self)net::Connection;}
void Destroy_Connection_PG(void* self){static_cast<net::Connection*>(self)->~Connection();}
bool Start_Packet_Handler_UC(void* self,const char* name,void* accept,void* context,void* handler,std::uint16_t port){return static_cast<net::Connection*>(self)->Listen(name,reinterpret_cast<net::ConnectionAccept>(accept),context,handler,port);}
bool Begin_Connection_TS(void* self,const void* address,const char* name,void* handler,std::uint16_t port,const char* peer){return static_cast<net::Connection*>(self)->Connect(address,name,handler,port,peer);}
void Service_Connection_TS(void* self){static_cast<net::Connection*>(self)->Service();}
bool Formatted_Packet_Callback_TT(void* self,void* packet){return static_cast<net::Connection*>(self)->Receive(static_cast<PacketClass*>(packet));}
bool Send_Connection_Message(void* self,void* packet){return static_cast<net::Connection*>(self)->Send(static_cast<PacketClass*>(packet),false);}
void* Pop_Filtered_Packet_PG(void* self,void* filter){return static_cast<net::Connection*>(self)->Read(false,true,filter);}
void* Find_Locked_Stream_Payload_MK(void* self,void* filter){return static_cast<net::Connection*>(self)->Read(false,false,filter);}
bool Query_Connection_Reliable(void* c,const void* packet,std::uint8_t* blocked){return static_cast<net::Connection*>(c)->Send(static_cast<PacketClass*>(const_cast<void*>(packet)),true,blocked);}
void* Pop_Connection_Reliable(void* c,void* filter){return static_cast<net::Connection*>(c)->Read(true,true,filter);}
std::uint64_t Pop_Connection_Reliable_Value(void* c,void* filter){return reinterpret_cast<std::uint64_t>(Pop_Connection_Reliable(c,filter));}
void* Peek_Connection_Reliable(const void* c,void* filter){return const_cast<net::Connection*>(static_cast<const net::Connection*>(c))->Read(true,false,filter);}
}
namespace {
bool stamp(std::uintptr_t packet,void* c){return net::Connection_Packet_Callback(reinterpret_cast<void*>(packet),c);}
}
REIMPL_REPLACE(0x1402096a0,leaf::Construct_Synchronized_Record_NY);
REIMPL_REPLACE(0x140209730,leaf::Destroy_Connection_PG);
REIMPL_REPLACE(0x1402097f0,leaf::Start_Packet_Handler_UC);
REIMPL_REPLACE(0x140209900,leaf::Begin_Connection_TS);
REIMPL_REPLACE(0x140209ac0,leaf::Service_Connection_TS);
REIMPL_REPLACE(0x14020a290,leaf::Formatted_Packet_Callback_TT);
REIMPL_REPLACE(0x14020a180,stamp);
REIMPL_REPLACE(0x140209e70,leaf::Send_Connection_Message);
REIMPL_REPLACE(0x140209ef0,leaf::Query_Connection_Reliable);
REIMPL_REPLACE(0x140209f40,leaf::Pop_Filtered_Packet_PG);
REIMPL_REPLACE(0x14020a090,leaf::Find_Locked_Stream_Payload_MK);
REIMPL_REPLACE(0x14020a020,leaf::Pop_Connection_Reliable_Value);
REIMPL_REPLACE(0x14020a120,leaf::Peek_Connection_Reliable);

bool net::Connection::Has_Timed_Out(){
    ConnectionLock guard(*this);
    if(State==6)return true;
    if(!Reliable || !Reliable->Timeout || !Reliable->Now || !Reliable->LastState)return false;
    return Reliable->Timeout < Reliable->Now-Reliable->LastState;
}

std::uint32_t net::Connection_Round_Trip(void* self) noexcept {const auto* connection=static_cast<const net::Connection*>(self);return connection->Reliable?connection->Reliable->Average:0;}
REIMPL_REPLACE(0x14020a7a0,net::Connection_Round_Trip);
