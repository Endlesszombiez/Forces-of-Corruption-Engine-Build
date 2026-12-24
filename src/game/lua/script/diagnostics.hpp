#pragma once
#include "game/lua/lua50.hpp"
#include "game/lua/script/debugger_query.hpp"
namespace engine::lua {
using Script_Output = void (*)(const char*);
struct Script_Callbacks {
    Script_Output Message{}, Error{}, Warning{}, Files{}, Shutdown{};
};
// Native publication point. No original setter contract was recovered.
Script_Callbacks& Callbacks() noexcept;
void*& Network_Debugger() noexcept;
// Separate recovered b09e58 service. No original constructor/setter was found.
// Adoption takes one already-owned reference; normal startup preserves null.
// Failure leaves the reference with the caller; duplicate adoption is rejected.
// A throwing Release must leave its object alive for cleanup retry.
void* Connection_Debugger() noexcept;
void Adopt_Connection_Debugger(void* owned);
void Service_Connection_Debugger();
void Release_Connection_Debugger();
void Reset_Callbacks() noexcept;
lua50::lua_CFunction Panic_Handler() noexcept;
lua50::lua_CFunction Alert_Handler() noexcept;
void Publish_Alert(lua50::lua_State* state);
}
