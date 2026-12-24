#include "core/hook.hpp"
#include "game/leaf/leaf_ly/leaf_api_ly.hpp"
#include "game/leaf/leaf_lv/leaf_api_lv.hpp"
#include "game/platform/steam_call_result.hpp"
#include <stdexcept>
namespace engine::steam {
namespace {
struct Result_Table {
    std::uintptr_t(*With_Handle)(Call_Result*,void*,std::uintptr_t,std::uint64_t);
    std::uintptr_t(*Without_Handle)(Call_Result*,void*,std::uintptr_t,std::uintptr_t);
    std::int32_t(*Size)(const Call_Result*);
};
std::uintptr_t With_Handle(Call_Result* self,void* payload,std::uintptr_t failure,std::uint64_t handle){return Run_Result(*self,payload,failure,handle);}
std::uintptr_t Without_Handle(Call_Result* self,void* payload,std::uintptr_t,std::uintptr_t r9){return Run_Result_Without_Handle(*self,payload,r9);}
template<int Bytes>std::int32_t Size(const Call_Result*){return Bytes;}
const Result_Table list_table{With_Handle,Without_Handle,Size<4>};
const Result_Table created_table{With_Handle,Without_Handle,Size<16>};
const Result_Table entered_table{With_Handle,Without_Handle,Size<24>};
const Result_Table query_table{With_Handle,Without_Handle,Size<24>};
}
void Install_Result_Table(Call_Result& result,std::int32_t id){
    switch(id){
    case 510:result.Table=&list_table;break;
    case 513:result.Table=&created_table;break;
    case 504:result.Table=&entered_table;break;
    case 3401:result.Table=&query_table;break;
    default:throw std::invalid_argument("Unsupported Steam result payload");
    }
}
std::uintptr_t Run_Result(Call_Result& result,void* payload,std::uintptr_t failure,std::uint64_t handle){
    if(handle!=result.Handle)return reinterpret_cast<std::uintptr_t>(&result);
    result.Handle=0;
    return result.Function(result.Owner,payload,failure,handle);
}
std::uintptr_t Run_Result_Without_Handle(Call_Result& result,void* payload,std::uintptr_t r9){
    result.Handle=0;
    return result.Function(result.Owner,payload,0,r9);
}
std::uintptr_t Set_Result(Call_Result& result,Callback_Service& api,void* owner,std::uint64_t handle,Result_Function function){
    Install_Result_Table(result,result.Id);
    if(result.Handle)api.Unregister_Result(&result,result.Handle);
    result.Handle=handle;result.Owner=owner;result.Function=function;
    return api.Register_Result(&result,handle);
}
void Cancel_Result(Call_Result& result,Callback_Service& api){
    if(result.Handle){api.Unregister_Result(&result,result.Handle);result.Handle=0;}
}
}

namespace leaf {
std::uintptr_t Steam_Lobby_Run_Result_LY(void* self, void* result, std::uintptr_t failure, std::uint64_t handle) {
    return engine::steam::Run_Result(*static_cast<engine::steam::Call_Result*>(self),result,failure,handle);
}
REIMPL_REPLACE(0x14007c380, leaf::Steam_Lobby_Run_Result_LY);

std::uintptr_t Steam_Call_Result_Run_LV(void* self, void* result, std::uintptr_t, std::uintptr_t r9) {
    return engine::steam::Run_Result_Without_Handle(*static_cast<engine::steam::Call_Result*>(self),result,r9);
}
REIMPL_REPLACE(0x14007c360, leaf::Steam_Call_Result_Run_LV);
}
