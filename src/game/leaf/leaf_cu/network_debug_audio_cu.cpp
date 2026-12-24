#include "game/lua/script/debugger_state.hpp"
#include "game/lua/script/instance_registry.hpp"
#include "game/timing/clock.hpp"
#include "game/statics/static_templates.hpp"
#include "leaf_api_cu.hpp"
#include "core/hook.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <xmmintrin.h>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_sr/leaf_api_sr.hpp"
#include "game/leaf/leaf_vx/leaf_api_vx.hpp"
namespace {
// WinsockAsyncSocketImpl is named by native RTTI; configuration bytes are opaque.
struct WinsockAsyncSocketCU {void** Vtable;std::uint32_t References;std::uint32_t UnwrittenC;std::uint64_t Socket;std::uint8_t Configuration[24];};
struct AudioFadeChannelCU {float Current,Target,Velocity,Previous;std::uint32_t Unwritten10;};
struct AudioFadeOwnerCU {std::uint8_t Enabled;std::uint8_t Gap1[0xf9f];AudioFadeChannelCU Channels[4];std::uint8_t GapFF0[0x10];std::uint8_t Output1000[12],Output100c[12],Output1018[12];};
struct LuaDebugNodeCU {LuaDebugNodeCU* Next;LuaDebugNodeCU* Previous;std::uint64_t Key;void* Script;};
static_assert(sizeof(WinsockAsyncSocketCU)==0x30 && offsetof(WinsockAsyncSocketCU,Socket)==0x10 && offsetof(WinsockAsyncSocketCU,Configuration)==0x18);
static_assert(sizeof(AudioFadeChannelCU)==0x14 && offsetof(AudioFadeOwnerCU,Channels)==0xfa0 && offsetof(AudioFadeOwnerCU,Output1000)==0x1000 && offsetof(AudioFadeOwnerCU,Output1018)==0x1018);
}
namespace leaf {


float Restore_Audio_Fade_Channel_CU(void* object,std::uint32_t index) {
    auto* self=static_cast<AudioFadeOwnerCU*>(object);if(!self->Enabled || index>=4)return 1.0f;
    auto& channel=self->Channels[index];const auto previous=channel.Previous;
    if(previous!=-1.0f) {
        channel.Current=previous;
        const auto nonnegative=_mm_max_ss(_mm_setzero_ps(),_mm_set_ss(previous));
        channel.Target=previous;
        const auto clamped=_mm_min_ss(_mm_set_ss(1.0f),nonnegative);
        channel.Target=_mm_cvtss_f32(clamped);
        const auto difference=_mm_sub_ss(clamped,_mm_set_ss(channel.Current));
        channel.Current=_mm_cvtss_f32(clamped);
        channel.Velocity=_mm_cvtss_f32(_mm_div_ss(difference,_mm_set_ss(1000.0f)));
        const auto tick=engine::timing::Clock_Ticks();
        leaf::Update_Audio_Listener_VX(self,tick-engine::timing::Clock_Origin(),reinterpret_cast<const float*>(self->Output1000),reinterpret_cast<const float*>(self->Output100c),reinterpret_cast<const float*>(self->Output1018));
    }
    return previous;
}
REIMPL_REPLACE(0x14021cfa0,Restore_Audio_Fade_Channel_CU);
void Reset_Lua_Debugger_State_CU() {
    auto** waitingBegin=engine::lua::Debugger_Field<void*,0x140b09e90>();
    statics::Destroy_Range_Two_Strings<0x30,0x8,0x50>(static_cast<std::uint8_t*>(*waitingBegin),static_cast<std::uint8_t*>(*engine::lua::Debugger_Field<void*,0x140b09e98>()));
    auto** end=*engine::lua::Debugger_Field<void**,0x140b09eb0>();auto** current=*engine::lua::Debugger_Field<void**,0x140b09ea8>();
    *engine::lua::Debugger_Field<void*,0x140b09e98>()=*waitingBegin;
    while(current!=end) {
        auto* item=*current;
        if(item)reinterpret_cast<void(*)(void*)>((*static_cast<void***>(item))[1])(item);
        ++current;
    }
    *engine::lua::Debugger_Field<void**,0x140b09eb0>()=*engine::lua::Debugger_Field<void**,0x140b09ea8>();
    *engine::lua::Debugger_Field<std::uint32_t,0x140b09e80>()=0;*engine::lua::Debugger_Field<std::uint32_t,0x140b09e74>()=0;
    *engine::lua::Debugger_Field<std::uint64_t,0x140b09e78>()=0;*engine::lua::Debugger_Field<std::uint8_t,0x140b09e71>()=0;
    *engine::lua::Debugger_Field<std::int32_t,0x140a15834>()=-1;
    auto* node=(*engine::lua::Instance_Registry_Field<LuaDebugNodeCU*,0x8>())->Next;
    while(node!=*engine::lua::Instance_Registry_Field<LuaDebugNodeCU*,0x8>()) {Disable_Lua_Debug_Hooks_CU(node->Script);node=node->Next;}
}
REIMPL_REPLACE(0x140253640,Reset_Lua_Debugger_State_CU);
}
