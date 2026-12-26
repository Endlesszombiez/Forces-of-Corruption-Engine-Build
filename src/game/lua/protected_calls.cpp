#include "game/io/verbose_log.hpp"
#include "game/lua/protected_calls.hpp"
#include "core/hook.hpp"
#include "game/lua/cleanup.hpp"
#include <setjmp.h>
#include <cstdlib>

static_assert(sizeof(jmp_buf) == sizeof(lua50::lua_longjmp::b));
static_assert(alignof(lua50::lua_longjmp) >= alignof(jmp_buf));

namespace {
using engine::lua::Cleanup_Record;
thread_local Cleanup_Record* cleanups=nullptr;
struct Recovery_Frame {Recovery_Frame* Previous;lua50::lua_State* State;lua50::lua_longjmp* Recovery;Cleanup_Record* Boundary;};
thread_local Recovery_Frame* recoveries=nullptr;
void Drain(Cleanup_Record* boundary) noexcept{while(cleanups!=boundary)engine::lua::Run_Cleanup(cleanups);}
}
void engine::lua::Register_Cleanup(Cleanup_Record* record,void* context,void(*callback)(void*) noexcept) noexcept{
 record->Previous=cleanups;record->Context=context;record->Callback=callback;cleanups=record;
}
void engine::lua::Cancel_Cleanup(Cleanup_Record* record) noexcept{
 if(!record->Callback)return;
 for(auto** link=&cleanups;*link;link=&(*link)->Previous)if(*link==record){*link=record->Previous;record->Callback=nullptr;return;}
 std::abort(); // A live cleanup record must belong to this thread's chain.
}
void engine::lua::Run_Cleanup(Cleanup_Record* record) noexcept{
 auto callback=record->Callback;auto* context=record->Context;Cancel_Cleanup(record);if(callback)callback(context);
}
namespace leaf {
int luaD_rawrunprotected(lua50::lua_State* L, void (*function)(lua50::lua_State*, void*), void* userdata) {
    lua50::lua_longjmp recovery;
    recovery.status = 0;
    recovery.previous = L->errorJmp;
    L->errorJmp = &recovery;
    Recovery_Frame frame{recoveries,L,&recovery,cleanups};recoveries=&frame;
    // All locals crossed by a Lua jump are trivial; cleanups run before the jump.
    try {if(setjmp(reinterpret_cast<jmp_buf&>(recovery.b))==0)function(L,userdata);}
    catch(...){L->errorJmp=recovery.previous;recoveries=frame.Previous;cleanups=frame.Boundary;throw;}
    L->errorJmp = recovery.previous;
    recoveries=frame.Previous;cleanups=frame.Boundary;
    return recovery.status;
}
REIMPL_REPLACE(0x1407bc0d0, luaD_rawrunprotected);

[[noreturn]] void luaD_throw(lua50::lua_State* L, int status) {
    if (engine::verbose::Enabled()) {
        // Only observe a string already on the stack. No conversion, allocation
        // in the VM, or installation of a debugger callback.
        const char* message = "(no string error)";
        if ((status == lua50::LUA_ERRRUN || status == lua50::LUA_ERRSYNTAX) &&
            L->top > L->base && L->top[-1].tt == lua50::LUA_TSTRING)
            message = lua50::getstr(reinterpret_cast<lua50::TString*>(L->top[-1].value.gc));
        engine::verbose::Log("lua", "status=%d protected=%d %s", status, L->errorJmp != nullptr, message);
    }
    if (auto* recovery = L->errorJmp) {
        auto* target=recoveries;
        while(target && (target->State!=L || target->Recovery!=recovery))target=target->Previous;
        if(target){
            Drain(target->Boundary);
            // A jump to another state's outer recovery abandons inner recovery frames too.
            while(recoveries!=target){recoveries->State->errorJmp=recoveries->Recovery->previous;recoveries=recoveries->Previous;}
        }
        recovery->status = status;
        longjmp(reinterpret_cast<jmp_buf&>(recovery->b), 1);
    }
    // Original panic receives L; even a returning panic terminates the process.
    L->l_G->panic(L);
    std::exit(1);
}
REIMPL_REPLACE(0x1407bc470, luaD_throw);
}
