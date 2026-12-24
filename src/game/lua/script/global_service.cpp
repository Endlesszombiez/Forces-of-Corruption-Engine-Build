#include "global_service.hpp"
#include "game/render/ref_count.hpp"
#include <atomic>
#include <cstdlib>
#include <mutex>
namespace engine::lua {
namespace {
constinit void* script=nullptr;
constinit std::uint8_t enabled=0;
constinit std::atomic<bool> registered{false};
std::mutex registration_mutex;
void Ensure_Registration() {
    if(registered.load(std::memory_order_acquire)) return;
    const std::lock_guard lock(registration_mutex);
    if(!registered.load(std::memory_order_relaxed) && std::atexit(Release_Global_Service)==0)
        registered.store(true,std::memory_order_release);
}
}
void*& Global_Service_Script() { Ensure_Registration();return script; }
std::uint8_t& Global_Service_Enabled() { Ensure_Registration();return enabled; }
std::int32_t Initialize_Global_Service() {
    const std::lock_guard lock(registration_mutex);
    // Explicit calls retain the recovered initializer's duplicate registrations.
    const auto result=std::atexit(Release_Global_Service);
    if(result==0) registered.store(true,std::memory_order_release);
    return result;
}
void Release_Global_Service() {
    // Release sees the current slot; it may reenter or replace that slot.
    auto* current=static_cast<RefCountClass*>(script);
    if(current) current->Release();
}
}
REIMPL_REPLACE(0x140011ce0,engine::lua::Initialize_Global_Service);
REIMPL_REPLACE(0x1407e6550,engine::lua::Release_Global_Service);
