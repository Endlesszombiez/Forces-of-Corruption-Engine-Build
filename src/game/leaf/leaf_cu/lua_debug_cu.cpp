#include "game/leaf/leaf_yc/leaf_api_yc.hpp"
#include "leaf_api_cu.hpp"
#include "core/hook.hpp"
#include <bit>
#include <cstddef>
#include <cstdint>
#include "game/leaf/leaf_api.hpp"
#include "game/lua/lua_d/leaf_api_lua_d.hpp"
#include "game/lua/lua_api.hpp"
namespace {
struct LuaDebug {std::int32_t Event;std::uint32_t Padding;const char* Name;const char* NameWhat;const char* What;const char* Source;std::int32_t CurrentLine,Upvalues,DefinedLine;char ShortSource[60];std::int32_t CallIndex;};
static_assert(offsetof(LuaDebug,CurrentLine)==0x28 && offsetof(LuaDebug,CallIndex)==0x70 && sizeof(LuaDebug)==0x78);
struct LuaState {std::uint8_t Gap0[0x58];std::uintptr_t CurrentCall;std::uint8_t Gap60[0x20];std::uintptr_t BaseCall;std::uint8_t Gap88[4];std::uint8_t HookMask,AllowHook,HookActive,Padding;std::uint32_t BaseHookCount,HookCount;void* Hook;};
static_assert(offsetof(LuaState,BaseCall)==0x80 && offsetof(LuaState,HookMask)==0x8c && offsetof(LuaState,Hook)==0x98);
struct LuaCall {std::uint8_t Gap0[0x10];std::uint8_t Flags;std::uint8_t Gap11[0x17];std::int32_t TailCalls;std::uint32_t Padding;};
static_assert(sizeof(LuaCall)==0x30 && offsetof(LuaCall,TailCalls)==0x28);
struct LuaThreadRecord {LuaState* State;std::uint8_t Gap8[0x38];};
static_assert(sizeof(LuaThreadRecord)==0x40);
struct LuaOwner {std::uint8_t Gap0[0x40];LuaThreadRecord* Begin;LuaThreadRecord* End;LuaThreadRecord* Capacity;LuaState* Main;std::uint8_t Gap60[0xd4];std::uint32_t Mode;};
static_assert(offsetof(LuaOwner,Mode)==0x134);
std::int32_t WrappedAdd(std::int32_t a,std::int32_t b) {return std::bit_cast<std::int32_t>(std::uint32_t(a)+std::uint32_t(b));}
std::int32_t ThreadCount(LuaOwner* owner) {return std::bit_cast<std::int32_t>(std::uint32_t(std::bit_cast<std::int64_t>(reinterpret_cast<std::uintptr_t>(owner->End)-reinterpret_cast<std::uintptr_t>(owner->Begin))>>6));}
LuaState* Thread(LuaOwner* owner,std::int32_t index) {return index==-1?owner->Main:owner->Begin[index].State;}
}
namespace leaf {
// Lua 5.x debug ABI recovered from native offsets. Mask keeps its low byte.
std::uint32_t Lua_Set_Hook_CU(void* stateData,void* hook,std::int32_t mask,std::uint32_t count) {
    auto* state=static_cast<LuaState*>(stateData);
    if(!hook || mask==0) {hook=nullptr;mask=0;}
    state->HookMask=std::uint8_t(mask);state->Hook=hook;state->BaseHookCount=count;state->HookCount=count;state->HookActive=0;return 1;
}
REIMPL_REPLACE(0x1407bb640,Lua_Set_Hook_CU);
std::uint32_t Lua_Get_Stack_CU(void* stateData,std::int32_t level,void* debugData) {
    auto* state=static_cast<LuaState*>(stateData);auto* debug=static_cast<LuaDebug*>(debugData);auto call=state->CurrentCall;
    if(level>0) {
        const auto base=state->BaseCall;
        do {
            if(call<=base) return 0;
            level=WrappedAdd(level,-1);
            auto* frame=reinterpret_cast<const LuaCall*>(call);
            if(!(frame->Flags&1)) level=std::bit_cast<std::int32_t>(std::uint32_t(level)-std::uint32_t(frame->TailCalls));
            call-=0x30;
        } while(level>0);
    }
    const auto base=state->BaseCall;if(call==base) return 0;
    debug->CallIndex=level<0?0:std::bit_cast<std::int32_t>(std::uint32_t(std::bit_cast<std::int64_t>(call-base)/0x30));
    return 1;
}
REIMPL_REPLACE(0x1407bb5c0,Lua_Get_Stack_CU);
void Enable_Lua_Debug_Hooks_CU(void* self,std::uint8_t mode) {
    auto* owner=static_cast<LuaOwner*>(self);auto* state=owner->Main;if(!state) return;
    if(owner->Mode!=0) {if(owner->Mode==2 && mode==0) owner->Mode=1;return;}
    owner->Mode=std::uint32_t(mode)+1U;
    auto* hook=reinterpret_cast<void*>(leaf::Lua_Debug_Hook_YC);Lua_Set_Hook_CU(state,hook,4,0);
    auto* begin=owner->Begin;std::int32_t i=0;std::uint64_t offset=0;
    if(ThreadCount(owner)>0) do {
        state=reinterpret_cast<LuaThreadRecord*>(reinterpret_cast<std::uintptr_t>(begin)+offset)->State;
        if(state) Lua_Set_Hook_CU(state,hook,4,0);
        begin=owner->Begin;i=WrappedAdd(i,1);offset+=0x40;
    } while(i<ThreadCount(owner));
}
REIMPL_REPLACE(0x140251650,Enable_Lua_Debug_Hooks_CU);
void Disable_Lua_Debug_Hooks_CU(void* self) {
    auto* owner=static_cast<LuaOwner*>(self);owner->Mode=0;auto* state=owner->Main;if(!state) return;
    Lua_Set_Hook_CU(state,nullptr,0,0);
    auto* begin=owner->Begin;std::int32_t i=0;std::uint64_t offset=0;
    if(ThreadCount(owner)>0) do {
        state=reinterpret_cast<LuaThreadRecord*>(reinterpret_cast<std::uintptr_t>(begin)+offset)->State;
        if(state) Lua_Set_Hook_CU(state,nullptr,0,0);
        begin=owner->Begin;i=WrappedAdd(i,1);offset+=0x40;
    } while(i<ThreadCount(owner));
}
REIMPL_REPLACE(0x1402517b0,Disable_Lua_Debug_Hooks_CU);
std::int32_t Query_Last_Lua_Stack_Line_CU(void* self,std::int32_t thread) {
    auto* owner=static_cast<LuaOwner*>(self);auto* state=Thread(owner,thread);if(!state) return -1;
    LuaDebug debug;std::int32_t index=0,last;
    do {last=index;index=WrappedAdd(index,1);} while(Lua_Get_Stack_CU(state,last,&debug)==1);
    if(last<=0) return -1;
    state=Thread(owner,thread);
    if(Lua_Get_Stack_CU(state,WrappedAdd(last,-1),&debug)!=1) return -1;
    if(static_cast<std::uint32_t>(leaf::lua_getinfo(reinterpret_cast<lua50::lua_State*>(state),reimpl::at<const char>(0x1408567b4),&debug))!=1) return -1;
    return debug.CurrentLine;
}
REIMPL_REPLACE(0x140252060,Query_Last_Lua_Stack_Line_CU);
}
