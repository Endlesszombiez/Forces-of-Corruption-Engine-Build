#include "ai_hint_zone.hpp"
#include "memory.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_la/leaf_api_la.hpp"
#include <cstring>
#include <new>
namespace foundation {
void* AI_Hint_Zone::operator new(std::size_t bytes){return Allocate(bytes);}
void AI_Hint_Zone::operator delete(void* block) noexcept{Deallocate_Sized(block,0x158);}
AI_Hint_Zone::AI_Hint_Zone(){
    auto& state=State();
    std::memset(state.Values,0,sizeof(state.Values));
    const float white[4]={1,1,1,1};std::memcpy(state.Record,white,16);
    Initialize_Named_State_Storage(state);
    state.Value150=UINT32_MAX;state.Enabled=1;
}
AI_Hint_Zone::~AI_Hint_Zone(){Destroy_Named_State_Storage(State());}
}
namespace leaf {
void* Construct_AIHintZone_LA(void* self){return ::new(self) foundation::AI_Hint_Zone;}
REIMPL_REPLACE(0x1405a8cc0,leaf::Construct_AIHintZone_LA);
void* AIHintZoneClass_Delete(void* self,std::uint32_t flags){
    auto* hint=static_cast<foundation::AI_Hint_Zone*>(self);hint->~AI_Hint_Zone();
    if(flags&1)foundation::AI_Hint_Zone::operator delete(self);return self;
}
REIMPL_REPLACE(0x1405a8e20,AIHintZoneClass_Delete);
}
