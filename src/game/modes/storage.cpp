#include "resources.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include <cstring>
#include <stdexcept>
namespace engine::modes {
namespace {
void Clear(game_stl::String& text) noexcept {
    text.Size=0;if(text.Capacity>=16)text.Pointer[0]=0;else text.Buffer[0]=0;
}
void Empty(game_stl::String& text) noexcept {
    // Recovered constructors store only the first8 buffer bytes.
    std::memset(text.Buffer,0,8);text.Size=0;text.Capacity=15;
}
using Mode_Vector=foundation::OwnedTrivialVector<void*>;
}
void Reset_Mode_Request(void* self) noexcept {
    auto& r=*static_cast<Mode_Request*>(self);
    r.Active=0;r.Kind=r.Attacker=-1;r.Planet_Id=0x3fffff;
    Clear(r.Map);Clear(r.Defender);r.Preferred=nullptr;Clear(r.Override);
    r.Persistent=0;r.Camera_Mode=1;r.Cinematic=r.Alternate=0;r.Campaign_Id=0;
    r.Started=0;r.Ready=1;r.Pathfinder=1;
}
REIMPL_REPLACE(0x14028c640,Reset_Mode_Request);
void Destroy_Mode_Request(void* self) noexcept {
    auto& r=*static_cast<Mode_Request*>(self);Reset_Mode_Request(self);
    game_stl::Tidy(&r.Override);game_stl::Tidy(&r.Defender);game_stl::Tidy(&r.Map);
}
REIMPL_REPLACE(0x140289840,Destroy_Mode_Request);
Request_Copy::Request_Copy(const Mode_Request& source){
    std::memcpy(&Value,&source,sizeof(Value));
    Empty(Value.Map);Empty(Value.Defender);Empty(Value.Override);
    try{
        leaf::Assign_String_TA(&Value.Map,source.Map.c_str(),source.Map.Size);
        leaf::Assign_String_TA(&Value.Defender,source.Defender.c_str(),source.Defender.Size);
        leaf::Assign_String_TA(&Value.Override,source.Override.c_str(),source.Override.Size);
    }catch(...){Destroy_Mode_Request(&Value);throw;}
}
void* Construct_Mode_Vector(void* self) noexcept {new(self)Mode_Vector;return self;}
void Destroy_Mode_Vector(void* self) noexcept {
    // Works on the recovered raw layout as well as a native placement instance.
    // Install the native table even when no element allocation exists.
    alignas(Mode_Vector) std::byte bytes[sizeof(Mode_Vector)];
    auto* prototype=new(bytes)Mode_Vector;
    std::memcpy(self,bytes,sizeof(void*));prototype->~Mode_Vector();
    foundation::resize_trivial_vector(static_cast<DynamicVectorClass<void*>*>(self),0,false,false);
}
REIMPL_REPLACE(0x1402896e0,Destroy_Mode_Vector);
void* Delete_Mode_Vector(void* self,std::uint32_t flags){Destroy_Mode_Vector(self);if(flags&1)foundation::Deallocate_Sized(self,0x18);return self;}
REIMPL_REPLACE(0x140289a10,Delete_Mode_Vector);
void* Construct_Vote_Resources(void* self){
    auto& vote=*static_cast<Vote_Resources*>(self);
    new(&vote.Packets)foundation::OwnedTrivialVector<PacketClass*>;
    Empty(vote.Name);vote.Active=0;vote.Records=nullptr;
    // Offline image value101, no recovered writers; shared native player limit.
    vote.Records=static_cast<Vote_Record*>(foundation::Allocate(players::kPlayerCapacity*sizeof(Vote_Record)));
    return self;
}
REIMPL_REPLACE(0x140490610,Construct_Vote_Resources);
void Destroy_Vote_Resources(void* self) noexcept {
    auto& vote=*static_cast<Vote_Resources*>(self);
    foundation::Deallocate(vote.Records);vote.Records=nullptr;
    game_stl::Tidy(&vote.Name);vote.Packets.~OwnedTrivialVector();
}
REIMPL_REPLACE(0x140490670,Destroy_Vote_Resources);

namespace {
struct Global_Vote_Owner {
    alignas(Vote_Resources) std::byte Storage[sizeof(Vote_Resources)]{};
    bool Ready=false, Initializing=false;
    Vote_Resources* Get(){
        auto* vote=reinterpret_cast<Vote_Resources*>(Storage);
        if(!Ready){
            if(Initializing)throw std::logic_error("Global dialog vote initialization reentry");
            Initializing=true;
            // General instances leave Hash/Count unwritten; the original global
            // has zero-initialized static storage. Preserve that distinction.
            std::memset(Storage,0,sizeof(Storage));
            try{Construct_Vote_Resources(vote);}
            catch(...){Destroy_Vote_Resources(vote);Initializing=false;throw;}
            Ready=true;Initializing=false;
        }
        return vote;
    }
    void Shutdown() noexcept {
        if(!Ready)return;
        Ready=false;Destroy_Vote_Resources(Storage);
    }
    ~Global_Vote_Owner(){Shutdown();}
};
Global_Vote_Owner& Dialog_Owner(){static Global_Vote_Owner owner;return owner;}
}
Vote_Resources* Global_Dialog_Votes(){return Dialog_Owner().Get();}
void Shutdown_Global_Dialog_Votes() noexcept {Dialog_Owner().Shutdown();}

}
