#include "game/leaf/leaf_ps/leaf_api_ps.hpp"
#include "game/leaf/leaf_xo/leaf_api_xo.hpp"
#include "game/leaf/leaf_xw/leaf_api_xw.hpp"
#include "game/leaf/leaf_rj/leaf_api_rj.hpp"
#include "game/platform/steam_workshop.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include <algorithm>
#include <cctype>
#include <cstring>
#include <limits>
#include <stdexcept>
#include <string_view>
namespace engine::steam {
namespace {
template<class Function>Function Method(void* object,unsigned slot){return reinterpret_cast<Function>((*static_cast<void***>(object))[slot]);}
void* Ugc(){return Workshop_Services().Context()->Fields[14];}
struct Staged_Item {
    Workshop_Item Value{};
    Staged_Item(){game_stl::Construct_Empty(&Value.Path);game_stl::Construct_Empty(&Value.Title);}
    ~Staged_Item(){game_stl::Tidy(&Value.Title);game_stl::Tidy(&Value.Path);}
};
void Destroy_Item(Workshop_Item& item) noexcept{game_stl::Tidy(&item.Title);game_stl::Tidy(&item.Path);}
void Append(Workshop_Items& items,Workshop_Item& item){
    const auto count=items.First?items.size():0,capacity=items.First?items.capacity():0;
    constexpr auto maximum=std::uint64_t{0x7fffffffffffffff}/sizeof(Workshop_Item);
    if(count==maximum)throw std::length_error("Workshop item vector too long");
    if(count==capacity){
        const auto grown=(std::max)(count+1,capacity>maximum-(capacity>>1)?maximum:capacity+(capacity>>1));
        auto* fresh=static_cast<Workshop_Item*>(game_stl::Allocate_Bytes(grown*sizeof(Workshop_Item)));
        if(count)std::memcpy(fresh,items.First,count*sizeof(Workshop_Item));
        if(items.First)game_stl::Free_Storage(&items);
        items={fresh,fresh+count,fresh+grown};
    }
    *items.Last++=item;game_stl::Construct_Empty(&item.Path);game_stl::Construct_Empty(&item.Title);
}
std::size_t Bounded_Length(const char* text,std::size_t capacity){
    const auto* end=static_cast<const char*>(std::memchr(text,0,capacity));
    if(!end)throw std::runtime_error("Unterminated Steam Workshop string");
    return static_cast<std::size_t>(end-text);
}
char Upper(unsigned char c) noexcept{return static_cast<char>(std::toupper(c));}
bool Has_Tag(std::string_view tags,std::string_view pattern){
    // Recovered Contains_Any_Token searches each comma-delimited token at the
    // START of the three-letter pattern (ignore case, allow_skip=false).
    // Thus F and FO match FOC too; whitespace is not trimmed.
    for(std::size_t first=0;first<tags.size();){
        const auto end=tags.find(',',first),last=end==std::string_view::npos?tags.size():end;
        const auto token=tags.substr(first,last-first);
        if(!token.empty() && token.size()<=pattern.size()){
            bool same=true;for(std::size_t i=0;i<token.size();++i)if(Upper(static_cast<unsigned char>(token[i]))!=pattern[i]){same=false;break;}
            if(same)return true;
        }
        if(end==std::string_view::npos)break;first=end+1;
    }
    return false;
}
std::uintptr_t Complete_Result(void* owner,void* payload,std::uintptr_t failed,std::uintptr_t){Complete_Workshop(owner,payload,static_cast<std::uint8_t>(failed));return 0;}
}
void Clear_Workshop_Items(Workshop_Items& items) noexcept{
    for(auto* item=items.First;item!=items.Last;++item)Destroy_Item(*item);
    items.Last=items.First;
}
void Destroy_Workshop_Items(Workshop_Items& items) noexcept{
    Clear_Workshop_Items(items);if(items.First)game_stl::Free_Storage(&items);items={};
}
std::uintptr_t Request_Workshop(void* self){
    auto& lobby=*static_cast<Workshop_Lobby*>(self);Clear_Workshop_Items(lobby.Items);
    // An empty subscription list or rejected query will never deliver a callback.
    lobby.Complete=1;
    std::uint64_t items[2048];auto* ugc=Ugc();
    auto count=Method<std::uint32_t(*)(void*,std::uint64_t*,std::uint32_t)>(ugc,57)(ugc,items,2048);count=(std::min)(count,2048u);
    if(!count)return 0;
    ugc=Ugc();const auto query=Method<std::uint64_t(*)(void*,const std::uint64_t*,std::uint32_t)>(ugc,2)(ugc,items,count);
    if(query==~std::uint64_t{0})return query;
    ugc=Ugc();const auto handle=Method<std::uint64_t(*)(void*,std::uint64_t)>(ugc,3)(ugc,query);if(!handle)return 0;
    lobby.Complete=0;
    return Set_Result(lobby.Query_Result,Workshop_Services().Registration(),self,handle,Complete_Result);
}
void Request_Workshop_Details(void* self,const std::uint32_t* event){
    auto* utils=Workshop_Services().Context()->Fields[3];
    if(*event!=Method<std::uint32_t(*)(void*)>(utils,9)(utils))return;
    auto* ugc=Ugc();const auto query=Method<std::uint64_t(*)(void*,const void*,std::uint32_t)>(ugc,2)(ugc,event+2,1);
    if(query==~std::uint64_t{0})return;
    ugc=Ugc();const auto handle=Method<std::uint64_t(*)(void*,std::uint64_t)>(ugc,3)(ugc,query);
    if(handle)Set_Result(static_cast<Workshop_Lobby*>(self)->Query_Result,Workshop_Services().Registration(),self,handle,Complete_Result);
}
bool Add_Workshop_Item(void* self,std::uint64_t id){
    auto* ugc=Ugc();const auto state=Method<std::uint32_t(*)(void*,std::uint64_t)>(ugc,58)(ugc,id);
    if(!(state&4))return false;
    char path[1024]{};std::uint64_t disk_bytes=0;std::uint32_t timestamp=0;ugc=Ugc();
    if(!Method<bool(*)(void*,std::uint64_t,std::uint64_t*,char*,std::uint32_t,std::uint32_t*)>(ugc,59)(ugc,id,&disk_bytes,path,1024,&timestamp) || (state&2) || !path[0])return false;
    const auto length=Bounded_Length(path,sizeof path);Staged_Item staged;
    // The former TLS helper uppercased the bytes before slash normalization.
    char normalized[1025];for(std::size_t i=0;i<length;++i)normalized[i]=path[i]=='/'?'\\':Upper(static_cast<unsigned char>(path[i]));
    auto size=length;if(normalized[size-1]!='\\')normalized[size++]='\\';normalized[size]=0;
    leaf::Assign_String_TA(&staged.Value.Path,normalized,size);
    staged.Value.Id=id;staged.Value.Timestamp=timestamp;staged.Value.Disk_Bytes=disk_bytes;
    Append(static_cast<Workshop_Lobby*>(self)->Items,staged.Value);return true;
}
void Complete_Workshop(void* self,void* payload,std::uint8_t failed){
    auto& lobby=*static_cast<Workshop_Lobby*>(self);lobby.Complete=1;
    const auto* query=static_cast<const Workshop_Query*>(payload);if(failed || !query || query->Result!=1)return;
    for(std::uint32_t i=0;i<query->Count;++i){
        Workshop_Details details{};auto* ugc=Ugc();
        if(!Method<bool(*)(void*,std::uint64_t,std::uint32_t,void*)>(ugc,4)(ugc,query->Handle,i,&details) || !Add_Workshop_Item(self,details.Id))continue;
        auto& item=lobby.Items.Last[-1];
        try{
            leaf::Assign_String_TA(&item.Title,details.Title,Bounded_Length(details.Title,129));
            const std::string_view tags(details.Tags,Bounded_Length(details.Tags,1025));
            item.Eaw=Has_Tag(tags,"EAW");item.Foc=Has_Tag(tags,"FOC");
        }catch(...){Destroy_Item(item);--lobby.Items.Last;throw;}
        if(!item.Foc){Destroy_Item(item);--lobby.Items.Last;}
    }
}
}

namespace leaf {
std::uintptr_t Request_Subscribed_UGC_PS(void* self) {
    return engine::steam::Request_Workshop(self);
}
REIMPL_REPLACE(0x1400791b0,leaf::Request_Subscribed_UGC_PS);

bool Add_Steam_Workshop_Item_XO(void* self,std::uint64_t id) {
    return engine::steam::Add_Workshop_Item(self,id);
}
REIMPL_REPLACE(0x140078e20,leaf::Add_Steam_Workshop_Item_XO);

void Complete_Workshop_Query_XW(void* self,void* query,std::uint8_t failed){
    engine::steam::Complete_Workshop(self,query,failed);
}
REIMPL_REPLACE(0x140072c90,leaf::Complete_Workshop_Query_XW);

void Request_UGC_Details_RJ(void* self, const std::uint32_t* event) {
    engine::steam::Request_Workshop_Details(self,event);
}
REIMPL_REPLACE(0x140072730, Request_UGC_Details_RJ);
}
