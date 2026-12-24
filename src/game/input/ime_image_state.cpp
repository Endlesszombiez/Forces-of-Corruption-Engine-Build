#include "game/input/ime_state.hpp"
#include "core/hook.hpp"
namespace engine::ime {
bool Process_Shared(void* window,std::uint32_t message,std::uint64_t wparam,std::int64_t lparam) {
    return Process(Dispatch_View(Shared_State()),static_cast<HWND>(window),message,wparam,lparam);
}
std::uintptr_t Update_Shared_Status(void* window) {return Update_Status(Dispatch_View(Shared_State()),static_cast<HWND>(window));}
}
REIMPL_REPLACE(0x1401d4170,engine::ime::Process_Shared);
REIMPL_REPLACE(0x1401d2ed0,engine::ime::Update_Shared_Status);
