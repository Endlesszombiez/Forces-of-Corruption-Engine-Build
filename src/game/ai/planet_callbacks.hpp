#pragma once
#include <cstdint>
namespace engine::ai {
using Planet_Callback=bool(*)(void*,void*,const double*,std::uint32_t);
Planet_Callback Resolve_Planet_Callback(std::uintptr_t recovered_address);
void* New_Planet_Callback_Evaluator(std::uint32_t kind,std::uintptr_t callback,std::int32_t age,void* borrowed_owner,std::uint32_t mask,bool force_family=false);
void* Delete_Fogged_Planet_Callback(void*,std::uint32_t);
}
