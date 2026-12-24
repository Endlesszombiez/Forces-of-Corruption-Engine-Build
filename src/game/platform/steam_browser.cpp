#include "game/platform/steam_browser.hpp"
#include "game/foundation/scanning.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_tf/leaf_api_tf.hpp"
#include "game/leaf/leaf_ts/leaf_api_ts.hpp"
#include "game/leaf/leaf_ps/leaf_api_ps.hpp"
#include "core/hook.hpp"
#include <cstring>
namespace engine::steam {
namespace {
template<class Function>Function Method(void* object,unsigned slot){return reinterpret_cast<Function>((*static_cast<void***>(object))[slot]);}
void* Matchmaking(){return Browser_Services().Context()->Fields[4];}
const char* Data(std::uint64_t lobby,const char* key){auto* api=Matchmaking();return Method<const char*(*)(void*,std::uint64_t,const char*)>(api,19)(api,lobby,key);}
struct Staged_Descriptor {Lobby_Descriptor Value;Staged_Descriptor(){Initialize_Descriptor(Value);}~Staged_Descriptor(){Destroy_Descriptor(Value);}};
std::uintptr_t Complete_List(void* owner,void* payload,std::uintptr_t,std::uintptr_t){Populate_Lobbies(owner,static_cast<const std::int32_t*>(payload));return 0;}
}
std::uint32_t Read_Lobby_Info(std::uint64_t lobby,Lobby_Descriptor& value){
    constexpr const char* text_keys[]={"HO_NAME","HO_PASSWORD","HO_MAPNAME","HO_CUSTOMMAPNAME"};
    constexpr unsigned fields[]={0,1,3,4};
    for(unsigned i=0;i<4;++i)if(const char* text=Data(lobby,text_keys[i]))leaf::Assign_String_TA(&value.Text[fields[i]],text,std::strlen(text));
    constexpr const char* number_keys[]={"HO_GAMEVERSION","HO_GAMETYPE","HO_CUSTOMMAPCRC","HO_MAXPLAYERS","HO_PASSWORDED","HO_PLAYERCOUNT","HO_HOSTSAVESLOT"};
    constexpr unsigned number_fields[]={2,0,1,4,0,5,6};
    for(unsigned i=0;i<7;++i){
        const char* text=Data(lobby,number_keys[i]);if(!text)continue;
        std::int64_t number=0;
        if(foundation::scanning::Narrow_Secure(text,"%lld",&number)!=1)continue;
        if(i==4)value.Flag=number!=0;else value.Fields[number_fields[i]]=static_cast<std::uint32_t>(number);
    }
    return true;
}
void Populate_Lobbies(void* object,const std::int32_t* count){
    auto& browser=*static_cast<Browser_Owner*>(object);Clear_Descriptors(browser.Lobbies);
    for(std::int32_t i=0;i<*count;++i){
        Staged_Descriptor record;auto* api=Matchmaking();
        Method<void(*)(void*,std::uint64_t*,std::int32_t)>(api,12)(api,&record.Value.Lobby,i);
        std::uint64_t owner;api=Matchmaking();
        record.Value.Owner=*Method<const std::uint64_t*(*)(void*,std::uint64_t*,std::uint64_t)>(api,35)(api,&owner,record.Value.Lobby);
        Read_Lobby_Info(record.Value.Lobby,record.Value);Append_Descriptor(browser.Lobbies,record.Value);
    }
    browser.Ready=1;
}
std::uintptr_t Request_Lobbies(void* object){
    auto& browser=*static_cast<Browser_Owner*>(object);browser.Ready=0;
    auto* api=Matchmaking();Method<void(*)(void*,std::int32_t)>(api,9)(api,3);
    api=Matchmaking();const auto handle=Method<std::uint64_t(*)(void*)>(api,4)(api);if(!handle)return 0;
    // The owner constructor supplies Id510; installation also supports live legacy owners.
    Install_Result_Table(browser.Result,510);
    return Set_Result(browser.Result,Browser_Services().Registration(),object,handle,Complete_List);
}
}
namespace leaf {
std::uint32_t Read_Lobby_Info_TF(void*,std::uint64_t lobby,void* output){return engine::steam::Read_Lobby_Info(lobby,*static_cast<engine::steam::Lobby_Descriptor*>(output));}
void Populate_Steam_Lobbies_TS(void* self,const std::int32_t* count){engine::steam::Populate_Lobbies(self,count);}
std::uintptr_t Request_Lobby_List_PS(void* self){return engine::steam::Request_Lobbies(self);}
}
REIMPL_REPLACE(0x1400750e0,leaf::Read_Lobby_Info_TF);
REIMPL_REPLACE(0x140072800,leaf::Populate_Steam_Lobbies_TS);
REIMPL_REPLACE(0x14006d090,leaf::Request_Lobby_List_PS);
