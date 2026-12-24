#include "game/platform/steam_persona.hpp"
#include "game/leaf/leaf_cw/leaf_api_cw.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "core/hook.hpp"
#include <bit>
#include <charconv>
#include <cstring>
#include <string_view>
namespace engine::steam {
namespace {
template<class Function> Function Method(void* object,unsigned slot) {
    return reinterpret_cast<Function>((*static_cast<void***>(object))[slot]);
}
const std::uint64_t* User_Id(void* user,std::uint64_t* storage) {
    return Method<const std::uint64_t*(*)(void*,std::uint64_t*)>(user,2)(user,storage);
}
}
Persona_Throttle& Shared_Persona_Throttle(){static Persona_Throttle value;return value;}
void Persona_Throttle::Refresh(void* owner,std::uint32_t elapsed,const Persona_Runtime& services) {
    // Original comparison is signed 64-bit after unsigned threshold addition;
    // elapsed already contains the wrapping 32-bit clock subtraction.
    const auto threshold=Last_+std::uint64_t{5000};
    if(std::int64_t{elapsed}<=std::bit_cast<std::int64_t>(threshold))return;
    Last_=elapsed; // Publish before SDK calls, including reentrant refresh/failure.
    auto* user=services.Context()->Fields[1];
    auto* friends=services.Context()->Fields[2];
    const auto name_function=Method<const char*(*)(void*,std::uint64_t)>(friends,7);
    std::uint64_t storage;
    const auto* id=User_Id(user,&storage);
    const std::string_view name=name_function(friends,*id);
    auto* self=static_cast<Persona_Owner*>(owner);
    if(name.size()==self->Name.Size && std::memcmp(name.data(),self->Name.c_str(),name.size())==0)return;
    leaf::Assign_String_TA(&self->Name,name.data(),name.size());
    user=services.Context()->Fields[1];
    id=User_Id(user,&storage);
    char decimal[20];
    const auto result=std::to_chars(decimal,decimal+sizeof(decimal),*id);
    leaf::Assign_String_TA(&self->Identity,decimal,static_cast<std::uint64_t>(result.ptr-decimal));
}
void Refresh_Persona(void* owner){const auto& services=Persona_Services();Shared_Persona_Throttle().Refresh(owner,services.Elapsed(),services);}
game_stl::String* Persona_Identity(void* owner) noexcept{return &static_cast<Persona_Owner*>(owner)->Identity;}
}
namespace leaf {void Refresh_Steam_Persona_CW(void* object){engine::steam::Refresh_Persona(object);}}
REIMPL_REPLACE(0x1400736c0,leaf::Refresh_Steam_Persona_CW);
