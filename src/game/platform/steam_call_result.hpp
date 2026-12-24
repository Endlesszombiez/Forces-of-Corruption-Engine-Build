#pragma once
#include "game/platform/steam_callbacks.hpp"
#include <cstddef>
#include <cstdint>
namespace engine::steam {
// The recovered result table orders handle-qualified dispatch before ordinary Run.
using Result_Function=std::uintptr_t(*)(void*,void*,std::uintptr_t,std::uintptr_t);
struct Call_Result {
    const void* Table;
    std::uint8_t Flags,Padding[3];
    std::int32_t Id;
    std::uint64_t Handle;
    void* Owner;
    Result_Function Function;
};
static_assert(sizeof(Call_Result)==0x28 && offsetof(Call_Result,Flags)==8 && offsetof(Call_Result,Id)==0xc);
static_assert(offsetof(Call_Result,Handle)==0x10 && offsetof(Call_Result,Owner)==0x18 && offsetof(Call_Result,Function)==0x20);
// Install only the table, preserving the live record and registration state.
void Install_Result_Table(Call_Result&,std::int32_t id);
std::uintptr_t Run_Result(Call_Result&,void*,std::uintptr_t failure,std::uint64_t handle);
std::uintptr_t Run_Result_Without_Handle(Call_Result&,void*,std::uintptr_t r9=0);
std::uintptr_t Set_Result(Call_Result&,Callback_Service&,void* owner,std::uint64_t,Result_Function);
void Cancel_Result(Call_Result&,Callback_Service&);
}
