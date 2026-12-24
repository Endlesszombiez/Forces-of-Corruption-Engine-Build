#include "game/net/connection_manager.hpp"
#include "core/hook.hpp"
#include "game/net/packet_port.hpp"
#include <algorithm>
#include <cstring>
#include <limits>
#include <memory>
#include <mutex>
#include <stdexcept>
#include <system_error>
#include <vector>
namespace {
std::recursive_mutex groups;
// Never block on a handler while holding the group mutex. Receive callbacks
// already hold a handler mutex; they get one nonblocking attempt and may reject
// a hello for its ordinary retry. This also covers alternate outbound handlers.
class GroupGuard {
    std::unique_lock<std::recursive_mutex> Group{groups,std::defer_lock};
    std::vector<HANDLE> Held;
    void release()noexcept{for(auto h:Held)ReleaseMutex(h);Held.clear();if(Group.owns_lock())Group.unlock();}
public:
    bool Locked=false;
    GroupGuard(net::ConnectionManager& g,void* extra=nullptr,bool once=false){
        const auto start=GetTickCount64();
        for(;;){
            if(once){if(!Group.try_lock())return;}else Group.lock();
            try{
                std::vector<HANDLE> needed;
                auto add=[&](void* h){if(h){auto handle=static_cast<net::PacketReceiverView*>(h)->Mutex.Handle;if(std::find(needed.begin(),needed.end(),handle)==needed.end())needed.push_back(handle);}};
                add(g.Handler);add(extra);if(g.Pending)add(g.Pending->Handler);
                for(int i=0;i<g.Items.Count();++i)if(g.Items[i])add(g.Items[i]->Handler);
                Held.reserve(needed.size());
                bool acquired=true;
                for(auto h:needed){const auto result=WaitForSingleObject(h,0);if(result==WAIT_OBJECT_0 || result==WAIT_ABANDONED)Held.push_back(h);else if(result==WAIT_TIMEOUT){acquired=false;break;}else throw std::system_error(GetLastError(),std::system_category(),"connection group handler mutex");}
                if(acquired){Locked=true;return;}
            }catch(...){release();throw;}
            release();if(once)return;
            if(GetTickCount64()-start>10000)throw std::runtime_error("Connection group lock timeout");
            Sleep(1);
        }
    }
    ~GroupGuard(){release();}
};
struct Free{void operator()(char* p)const noexcept{foundation::Deallocate(p);}};
using Text=std::unique_ptr<char,Free>;
Text copy(const char* s){if(!s)return {};auto n=std::strlen(s);if(n>255)throw std::length_error("Connection group name exceeds wire length");Text p(static_cast<char*>(foundation::Allocate(n+1)));std::memcpy(p.get(),s,n+1);return p;}
using OwnedConnection=std::unique_ptr<net::Connection,decltype(&net::Delete_Connection)>;
OwnedConnection connection(){return {net::Create_Connection(),net::Delete_Connection};}
void destroy_handler(void* h){if(h){leaf::Destroy_Packet_Handler_TJ(h);foundation::Deallocate(h);}}
struct OwnedHandler{void* Value=nullptr;~OwnedHandler(){destroy_handler(Value);}void* release(){auto* p=Value;Value=nullptr;return p;}};
// Stage capacity without publishing it, so replacement listener failure cannot
// change the group's pointer/count/capacity or orphan the accepted connection.
class Growth {
    foundation::OwnedTrivialVector<net::Connection*>& V;
    net::Connection** Prepared=nullptr;int Capacity=0;
    void free(void* p)noexcept{if(V.IsAllocated){if(p)HeapFree(GetProcessHeap(),0,p);}else foundation::Deallocate(p);}
public:
    explicit Growth(decltype(V) v):V(v){
        if(V.Count()<V.VectorMax)return;
        auto next=static_cast<unsigned>(V.VectorMax)+(std::max)(static_cast<unsigned>(V.VectorMax)/10,10U);
        if(next>static_cast<unsigned>((std::numeric_limits<int>::max)()>>1))throw std::length_error("Connection group capacity");
        Capacity=static_cast<int>(next);auto bytes=static_cast<std::size_t>(Capacity)*sizeof(void*);
        Prepared=static_cast<net::Connection**>(V.IsAllocated?HeapAlloc(GetProcessHeap(),0,bytes):foundation::Allocate(bytes));if(!Prepared)throw std::bad_alloc();
        if(V.Count())std::memcpy(Prepared,V.Vector,static_cast<std::size_t>(V.Count())*sizeof(void*));
    }
    ~Growth(){free(Prepared);}
    void Commit()noexcept{if(Prepared){free(V.Vector);V.Vector=Prepared;V.VectorMax=Capacity;Prepared=nullptr;}}
};
net::Connection* by_address(net::ConnectionManager& g,const void* address){
    if(address)for(int i=0;i<g.Items.Count();++i)if(g.Items[i] && !std::memcmp(&g.Items[i]->Address,address,8))return g.Items[i];return nullptr;
}
OwnedConnection listener(net::ConnectionManager& g){auto p=connection();if(!p->Listen(g.Name,net::Accept_Managed_Connection,&g,g.Handler,g.Port))return {nullptr,net::Delete_Connection};return p;}
bool promote(net::ConnectionManager& g,const void* address,const char* name){
    if(!address || !name || !g.Pending || !g.Name || !g.Handler || by_address(g,address))return false;
    Growth growth(g.Items);auto next=listener(g);if(!next)return false;
    growth.Commit();g.Items.Vector[g.Items.ActiveCount++]=g.Pending;g.Pending=next.release();return true;
}
void clear(net::ConnectionManager& g){
    while(g.Items.Count()){auto* p=g.Items.Vector[--g.Items.ActiveCount];net::Delete_Connection(p);}
    net::Delete_Connection(g.Pending);g.Pending=nullptr;
    if(g.Handler){auto& h=*static_cast<net::PacketReceiverView*>(g.Handler);EnterCriticalSection(&h.Critical);
        while(h.Incoming.Count){net::Primary_Packet_Pool()->Discard_Acquired(h.Incoming.Head->Next->Packet);h.Incoming.Pop_Front();}
        LeaveCriticalSection(&h.Critical);}
}
void stop(void* h){if(h){auto& t=net::Handler_Thread(h);if(t.Id==GetCurrentThreadId() && t.Handle!=INVALID_HANDLE_VALUE)throw std::logic_error("Cannot shut down group from its owned worker");engine::threading::Stop(t);}}
}
net::ConnectionManager::~ConnectionManager() noexcept(false){Shutdown();}
bool net::ConnectionManager::Initialize(const char* name,void* handler,std::uint16_t port){
    // Lifecycle calls require owner serialization. Stage fallible resources
    // first; stop/join outside GroupGuard so workers can finish callbacks.
    auto text=copy(name?name:Name);OwnedHandler staged;
    if(!handler)port=Packet_Port(port);
    bool reuse=Handler && OwnsHandler && (handler==Handler || (!handler && port==Port));
    if(reuse)handler=Handler;
    if(!handler){void* storage=foundation::Allocate(sizeof(PacketReceiverView));try{staged.Value=leaf::Construct_Packet_Handler_PN(storage,"Connection group packets");}catch(...){foundation::Deallocate(storage);throw;}
        if(!leaf::Initialize_Packet_Handler_ST(staged.Value,port,0))return false;handler=staged.Value;}
    void* old=OwnsHandler && Handler!=handler?Handler:nullptr;stop(old);
    {GroupGuard guard(*this,handler);clear(*this);foundation::Deallocate(Name);Name=text.release();Handler=handler;OwnsHandler=static_cast<std::uint8_t>(reuse || staged.Value);Port=port;staged.release();}
    destroy_handler(old);return true;
}
void net::ConnectionManager::Shutdown(){void* owned=OwnsHandler?Handler:nullptr;stop(owned);{GroupGuard guard(*this);clear(*this);Handler=nullptr;OwnsHandler=0;foundation::Deallocate(Name);Name=nullptr;}destroy_handler(owned);}
void net::ConnectionManager::Clear(){GroupGuard guard(*this);clear(*this);}
bool net::ConnectionManager::Start(){GroupGuard guard(*this);if(!Name || !Handler || Pending)return false;auto p=listener(*this);if(!p)return false;Pending=p.release();return true;}
bool net::ConnectionManager::Stop_Listening(){GroupGuard guard(*this);if(!Pending)return false;Delete_Connection(Pending);Pending=nullptr;return true;}
bool net::ConnectionManager::Promote(const void* address,const char* name,bool callback){GroupGuard guard(*this,nullptr,callback);return guard.Locked && promote(*this,address,name);}
bool net::Accept_Managed_Connection(const void* address,const char* name,void* context){return context && static_cast<ConnectionManager*>(context)->Promote(address,name,true);}
bool net::ConnectionManager::Add(const void* address,void* handler,const char* peer){
    if(!address)return false;GroupGuard guard(*this,handler);if(!Name || !Handler || by_address(*this,address))return false;
    Growth growth(Items);auto p=connection();if(!p->Connect(address,Name,handler?handler:Handler,Port,peer))return false;
    growth.Commit();Items.Vector[Items.ActiveCount++]=p.release();return true;
}
void net::ConnectionManager::Remove(Connection* p){if(p && p->OwnsHandler)stop(p->Handler);GroupGuard guard(*this,p?p->Handler:nullptr);for(int i=0;i<Items.Count();++i)if(Items[i]==p){std::memmove(Items.Vector+i,Items.Vector+i+1,static_cast<std::size_t>(Items.Count()-i-1)*sizeof(void*));--Items.ActiveCount;break;}if(Pending==p)Pending=nullptr;Delete_Connection(p);}
void net::ConnectionManager::Rename(const char* name){GroupGuard guard(*this);auto text=copy(name);foundation::Deallocate(Name);Name=text.release();}
void net::ConnectionManager::Service(){GroupGuard guard(*this);if(Pending){Pending->Service();if(Pending->State==4)promote(*this,&Pending->Address,Pending->RemoteName);}for(int i=0;i<Items.Count();++i)if(Items[i])Items[i]->Service();}
net::Connection* net::ConnectionManager::By_Address(const void* address){GroupGuard guard(*this);return by_address(*this,address);}
net::Connection* net::ConnectionManager::By_Name(const char* name){GroupGuard guard(*this);if(name)for(int i=0;i<Items.Count();++i)if(Items[i] && Items[i]->RemoteName && !_stricmp(Items[i]->RemoteName,name))return Items[i];return nullptr;}
net::Connection* net::ConnectionManager::By_Id(std::int32_t id){GroupGuard guard(*this);for(int i=0;i<Items.Count();++i)if(Items[i] && Items[i]->Index==id)return Items[i];return nullptr;}
net::Connection* net::ConnectionManager::At(std::int32_t i){GroupGuard guard(*this);return i>=0 && i<Items.Count()?Items[i]:nullptr;}
namespace leaf {
void* Construct_Connection_Vector(void* p){return new(p)net::ConnectionManager;}
void Destroy_Connection_Owner_RA(void* p){static_cast<net::ConnectionManager*>(p)->~ConnectionManager();}
bool Initialize_Connection_Handler_UA(void* p,const char* name,void* handler,std::uint16_t port){return static_cast<net::ConnectionManager*>(p)->Initialize(name,handler,port);}
void Clear_Owned_Connections_RC(void* p){static_cast<net::ConnectionManager*>(p)->Shutdown();}
void Clear_Connections_QD(void* p){static_cast<net::ConnectionManager*>(p)->Clear();}
bool Start_Connection_UP(void* p){return static_cast<net::ConnectionManager*>(p)->Start();}
bool Destroy_Owned_Object_30(void* p){return static_cast<net::ConnectionManager*>(p)->Stop_Listening();}
void Service_Connection_Group_VR(void* p){static_cast<net::ConnectionManager*>(p)->Service();}
bool Add_Connection_UC(void* p,const void* address,void* handler,const char* peer){return static_cast<net::ConnectionManager*>(p)->Add(address,handler,peer);}
bool Add_Connection_If_Missing_UZ(void* address,void* name,void* p){return net::Accept_Managed_Connection(address,static_cast<const char*>(name),p);}
bool Add_Connection_If_Absent_UW(void* p,const void* address,void* name){return static_cast<net::ConnectionManager*>(p)->Promote(address,static_cast<const char*>(name));}
void* Find_Connection_By_Address(void* p,const void* address){return static_cast<net::ConnectionManager*>(p)->By_Address(address);}
void* Find_Element_By_Key_18(void* p,std::int32_t id){return net::Manager_By_Id(p,id);}
void* Find_Connection_By_Name(void* p,const char* name){return static_cast<net::ConnectionManager*>(p)->By_Name(name);}
bool Find_Kind4_Entry_Matching_Key(void* p,void* address){auto& g=*static_cast<net::ConnectionManager*>(p);GroupGuard guard(g);auto* c=by_address(g,address);return c && c->State==4;}
bool Find_Ordered_Kind_SH(void* p,const void* address){auto& g=*static_cast<net::ConnectionManager*>(p);GroupGuard guard(g);auto* c=by_address(g,address);return c && c->Has_Timed_Out();}
bool Kind_Six_Or_Parent_Ordered(void* p){return net::Connection_Timed_Out(p);}
}
REIMPL_REPLACE(0x140207a80,leaf::Construct_Connection_Vector);
REIMPL_REPLACE(0x140207ac0,leaf::Destroy_Connection_Owner_RA);
REIMPL_REPLACE(0x140207b20,leaf::Initialize_Connection_Handler_UA);
REIMPL_REPLACE(0x140207c10,leaf::Clear_Owned_Connections_RC);
REIMPL_REPLACE(0x140207c70,leaf::Clear_Connections_QD);
REIMPL_REPLACE(0x140207d40,leaf::Start_Connection_UP);
REIMPL_REPLACE(0x140207df0,leaf::Destroy_Owned_Object_30);
REIMPL_REPLACE(0x140207e50,leaf::Service_Connection_Group_VR);
REIMPL_REPLACE(0x140207ee0,leaf::Add_Connection_UC);
REIMPL_REPLACE(0x140208030,leaf::Add_Connection_If_Missing_UZ);
REIMPL_REPLACE(0x1402080f0,leaf::Add_Connection_If_Absent_UW);
REIMPL_REPLACE(0x1402081a0,net::Manager_Remove);
REIMPL_REPLACE(0x140208210,leaf::Find_Connection_By_Address);
REIMPL_REPLACE(0x140208290,leaf::Find_Element_By_Key_18);
REIMPL_REPLACE(0x1402082d0,(net::Manager_At<void>));
REIMPL_REPLACE(0x1402082f0,leaf::Find_Connection_By_Name);
REIMPL_REPLACE(0x140208380,leaf::Find_Kind4_Entry_Matching_Key);
REIMPL_REPLACE(0x140208410,leaf::Find_Ordered_Kind_SH);
REIMPL_REPLACE(0x1402084a0,net::Manager_Rename);
REIMPL_REPLACE(0x14020a7c0,leaf::Kind_Six_Or_Parent_Ordered);

int net::ConnectionManager::Count(){GroupGuard guard(*this);return Items.Count();}
