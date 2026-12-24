#include "game/platform/steam_lobby.hpp"
#include "game/platform/steam_persona.hpp"
#include "game/platform/steam_connection.hpp"
#include "game/leaf/leaf_abm/leaf_api_abm.hpp"
#include "game/leaf/leaf_wg/leaf_api_wg.hpp"
#include "game/leaf/leaf_py/leaf_api_py.hpp"
#include "game/leaf/leaf_lh/leaf_api_lh.hpp"
#include "game/leaf/leaf_oh/leaf_api_oh.hpp"
#include "game/leaf/leaf_add/leaf_api_add.hpp"
#include "core/hook.hpp"
#include <cstdlib>
#include <cstring>
#include <memory>
#include <stdexcept>
namespace engine::steam {
namespace {
struct Callback_Table {
    Result_Function With_Handle,Without_Handle;
    std::int32_t(*Size)(const void*);
};
std::uintptr_t Dispatch(void* object,void* payload,std::uintptr_t r8,std::uintptr_t r9){
    auto& callback=*static_cast<Lobby_Callback*>(object);
    return callback.Function(callback.Owner,payload,r8,r9);
}
std::uintptr_t Forward(void* object,void* payload,std::uintptr_t r8,std::uintptr_t r9){
    auto& callback=*static_cast<Lobby_Callback*>(object);
    return static_cast<const Callback_Table*>(callback.Table)->Without_Handle(object,payload,r8,r9);
}
std::uintptr_t Destroyed(void*,void*,std::uintptr_t,std::uintptr_t){throw std::logic_error("Dispatch to destroyed Steam lobby callback");}
template<int Bytes>std::int32_t Size(const void*){return Bytes;}
const Callback_Table live24{Forward,Dispatch,Size<24>},live32{Forward,Dispatch,Size<32>},live16{Forward,Dispatch,Size<16>};
const Callback_Table dead24{Forward,Destroyed,Size<24>},dead32{Forward,Destroyed,Size<32>},dead16{Forward,Destroyed,Size<16>};
// 503 is an actual empty operation in the recovered engine. Its wrapper leaves
// the callback object in RAX. Semantically void handlers below have no RAX contract.
std::uintptr_t Ignore(void* owner,void*,std::uintptr_t,std::uintptr_t){return reinterpret_cast<std::uintptr_t>(owner);}
std::uintptr_t Key_Changed(void* owner,void* payload,std::uintptr_t,std::uintptr_t){
    auto& lobby=*static_cast<Lobby*>(owner);const auto key=*static_cast<std::uint64_t*>(payload);
    if(lobby.Descriptor.Lobby==key)lobby.State=2;return key;
}
std::uintptr_t Chat(void* owner,void* payload,std::uintptr_t,std::uintptr_t){leaf::Receive_Steam_Chat_ABM(owner,payload);return 0;}
std::uintptr_t Changed(void* owner,void*,std::uintptr_t,std::uintptr_t){
    auto& lobby=*static_cast<Lobby*>(owner);reinterpret_cast<std::uint8_t*>(&lobby.Pending)[3]=1;
    return reinterpret_cast<std::uintptr_t>(&lobby.Callbacks[3]);
}
std::uintptr_t Membership(void* owner,void* payload,std::uintptr_t,std::uintptr_t){leaf::Handle_Lobby_Membership_WG(owner,payload);return 0;}
std::uintptr_t Workshop_Changed(void* owner,void* payload,std::uintptr_t,std::uintptr_t){Request_Workshop_Details(owner,static_cast<const std::uint32_t*>(payload));return 0;}
constexpr std::int32_t ids[]={503,512,507,505,506,3405};
const Callback_Table* Live(unsigned i){return i==4?&live32:i==5?&live16:&live24;}
const Callback_Table* Dead(unsigned i){return i==4?&dead32:i==5?&dead16:&dead24;}
struct Proxy {void* Owner;std::uintptr_t Unknown;};
struct Holder {const void* Table;Lobby* Instance;};
void Clear_Holder(void*);
void* Delete_Holder(void*,std::uint32_t);
struct Holder_Table {void(*Clear)(void*);void*(*Delete)(void*,std::uint32_t);};
const Holder_Table holder_table{Clear_Holder,Delete_Holder};
// Deliberately trivial storage: late atexit cleanup must precede SDK services.
Holder holder{&holder_table,nullptr};
enum class Phase {Empty,Constructing,Ready,Destroying};
Phase phase=Phase::Empty;
bool exit_armed=false,exiting=false;
void Clear_Holder(void* object){
    auto& target=*static_cast<Holder*>(object);
    if(&target==&holder && (phase==Phase::Constructing || phase==Phase::Destroying))throw std::logic_error("Reentrant Steam lobby cleanup");
    if(!target.Instance)return;
    if(&target==&holder)phase=Phase::Destroying;
    auto* value=target.Instance;
    Destroy_Lobby(value);foundation::Deallocate_Sized(value,sizeof(Lobby));target.Instance=nullptr;
    if(&target==&holder)phase=Phase::Empty;
}
void* Delete_Holder(void* object,std::uint32_t flags){
    static_cast<Holder*>(object)->Table=&holder_table;
    if(flags&1)foundation::Deallocate_Sized(object,sizeof(Holder));return object;
}
void Exit(){exiting=true;Clear_Holder(&holder);}
struct Block_Delete {void operator()(void* object)const noexcept{foundation::Deallocate_Sized(object,sizeof(Lobby));}};
}
void Acquire_Lobby_Lease(Lease_State& state,Provider& context,Lifecycle_Api api,Warning_Hook hook){
    const auto previous=state.Count();
    try{state.Acquire(context,api,hook);}catch(...){if(state.Count()!=previous)state.Release(api);throw;}
}
void Reset_Lobby(void* object){
    auto& lobby=*static_cast<Lobby*>(object);lobby.State=1;lobby.Pending=0;lobby.Ready=0;
    Lobby_Descriptor empty;Initialize_Descriptor(empty);empty.Fields[4]=9;empty.Fields[6]=0xffffffffu;
    Move_Assign_Descriptor(lobby.Descriptor,empty);Destroy_Descriptor(empty);
    config::Snapshot_Multiplayer_Options(&lobby.Options);lobby.Index=-1;
    for(auto& vector:{&lobby.Players,&lobby.Other_Players}){
        for(auto* player=vector->First;player!=vector->Last;++player)net::Destroy_Internet_Player(player);
        vector->Last=vector->First;
    }
    auto* proxy=static_cast<Proxy*>(foundation::Allocate(sizeof(Proxy)));proxy->Unknown=0;proxy->Owner=&lobby.Messages;
    Clear_Messages(&lobby.Messages);foundation::Deallocate_Sized(lobby.Messages.Proxy,sizeof(Proxy));
    lobby.Messages={proxy,nullptr,0,0,0};Refresh_Persona(object);
}
void Destroy_Lobby(void* object){
    auto& lobby=*static_cast<Lobby*>(object);
    Destroy_Workshop_Items(lobby.Workshop);Destroy_Descriptors(&lobby.Lobbies);
    Clear_Messages(&lobby.Messages);foundation::Deallocate_Sized(lobby.Messages.Proxy,sizeof(Proxy));lobby.Messages.Proxy=nullptr;
    net::Destroy_Internet_Players(&lobby.Other_Players);net::Destroy_Internet_Players(&lobby.Players);
    game_stl::Tidy(&lobby.Identity);game_stl::Tidy(&lobby.Name);game_stl::Tidy(&lobby.Wide_Name);Destroy_Descriptor(lobby.Descriptor);
    if(!lobby.Api_Lease)return;
    auto& registration=Lobby_Registration();
    for(int i=3;i>=0;--i)Cancel_Result(lobby.Results[i],registration);
    for(int i=5;i>=0;--i){auto& callback=lobby.Callbacks[i];callback.Table=Dead(i);if(callback.Flags&1)registration.Unregister(&callback);}
    lobby.Api_Lease=0;Lobby_Services().Release();
}
void* Construct_Lobby(void* object){
    auto& lobby=*static_cast<Lobby*>(object);
    // Establish every owned field before any SDK call can publish or throw.
    constexpr Result_Function functions[]={Ignore,Key_Changed,Chat,Changed,Membership,Workshop_Changed};
    for(unsigned i=0;i<6;++i){auto& c=lobby.Callbacks[i];c.Table=Live(i);c.Flags=0;c.Id=0;c.Owner=object;c.Function=functions[i];}
    constexpr std::int32_t result_ids[]={510,513,504,3401};
    for(unsigned i=0;i<4;++i){auto& r=lobby.Results[i];r.Flags=0;r.Id=result_ids[i];r.Handle=0;r.Owner=nullptr;r.Function=nullptr;Install_Result_Table(r,r.Id);}
    Initialize_Descriptor(lobby.Descriptor);
    lobby.Wide_Name.Pointer=nullptr;lobby.Wide_Name.Size=0;lobby.Wide_Name.Capacity=7;game_stl::Construct_Empty(&lobby.Name);game_stl::Construct_Empty(&lobby.Identity);
    lobby.Players={};lobby.Other_Players={};lobby.Messages={};lobby.Lobbies={};lobby.Workshop={};
    config::Snapshot_Multiplayer_Options(&lobby.Options);lobby.State=0;lobby.Index=-1;lobby.Pending=0;lobby.Ready=0;lobby.Workshop_Complete=0;lobby.Api_Lease=0;
    try {
        Lobby_Services().Acquire();lobby.Api_Lease=1;
        auto& registration=Lobby_Registration();
        for(unsigned i=0;i<6;++i)registration.Register(&lobby.Callbacks[i],ids[i]);
        // Reset allocates the only initial queue proxy; the old double allocation
        // was temporary storage, not an observable engine resource.
        Reset_Lobby(object);Request_Workshop(object);return object;
    }catch(...){Destroy_Lobby(object);throw;}
}
Lobby* Get_Lobby(){
    if(exiting || phase==Phase::Constructing || phase==Phase::Destroying)throw std::logic_error("Reentrant Steam lobby acquisition");
    if(phase==Phase::Ready)return holder.Instance;
    phase=Phase::Constructing;
    try {
        std::unique_ptr<void,Block_Delete> block(foundation::Allocate(sizeof(Lobby)));
        auto* value=static_cast<Lobby*>(Construct_Lobby(block.get()));
        try {
            Arm_Connection_Exit_Cleanup(); // Also enforce lobby-before-connection teardown for accessor-first acquisition.
            if(!exit_armed){if(std::atexit(Exit))throw std::runtime_error("Cannot register Steam lobby cleanup");exit_armed=true;}
        }catch(...){Destroy_Lobby(value);throw;}
        holder.Instance=value;phase=Phase::Ready;block.release();return value;
    }catch(...){phase=Phase::Empty;throw;}
}
void Clear_Lobby(){Clear_Holder(&holder);}
void Reset_Lobby_Holder_Table() noexcept{holder.Table=&holder_table;}
}
namespace leaf {
void* Construct_Steam_Peer_Lobby_PY(void* self){return engine::steam::Construct_Lobby(self);}
void Reset_Lobby_State_LH(void* self){engine::steam::Reset_Lobby(self);}
void SteamPeerLobbyClass_Destroy_OH(void* self){engine::steam::Destroy_Lobby(self);}
void Destroy_Steam_Lobby_Singleton_ADD(){engine::steam::Reset_Lobby_Holder_Table();}
}
REIMPL_REPLACE(0x14006ca10,leaf::Construct_Steam_Peer_Lobby_PY);
REIMPL_REPLACE(0x140077d80,leaf::Reset_Lobby_State_LH);
REIMPL_REPLACE(0x14006cdf0,leaf::SteamPeerLobbyClass_Destroy_OH);
REIMPL_REPLACE(0x1407e6450,leaf::Destroy_Steam_Lobby_Singleton_ADD);
REIMPL_REPLACE(0x140025770,engine::steam::Get_Lobby);
REIMPL_REPLACE(0x14001d940,engine::steam::Clear_Holder);
REIMPL_REPLACE(0x14001d990,engine::steam::Delete_Holder);
REIMPL_REPLACE(0x140072550,engine::steam::Key_Changed);
