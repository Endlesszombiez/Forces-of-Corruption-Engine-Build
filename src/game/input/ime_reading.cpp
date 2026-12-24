#include "game/input/ime_reading.hpp"
#include "game/input/ime_locale.hpp"
#include "game/foundation/memory.hpp"
#include <algorithm>
#include <array>
#include <cstring>
#include <cwchar>
#include <limits>
#include <memory>
#include <new>
namespace engine::ime {
namespace {
std::uintptr_t Mapping(HKL layout,std::uint32_t version,std::uint8_t& flag) { return Probe_Mapping(layout,version,flag); }
template<class T> T Field(const void* object,std::size_t offset) {
    T value;std::memcpy(&value,static_cast<const std::byte*>(object)+offset,sizeof value);return value;
}
struct Context_Lease {
    const Reading_Api& Api;HWND Window;HIMC Context;
    ~Context_Lease() { Api.Release_Context(Window,Context); }
};
struct Context_Lock {
    const Imm_Private_Api& Api;HIMC Context;
    ~Context_Lock() { Api.Unlock_Context(Context); }
};
struct Private_Lock {
    const Imm_Private_Api& Api;HIMCC Handle;
    ~Private_Lock() { Api.Unlock_Private(Handle); }
};
struct Parsed {std::array<wchar_t,10> Characters{};std::uint32_t Count=0,Selected=UINT32_MAX;std::uint8_t Horizontal=0;};
bool Unicode(Parsed& out,const void* text,std::uint32_t count,std::uint32_t error) {
    if(count>out.Characters.size())return false;
    for(std::uint32_t i=0;i<count;++i) {
        out.Characters[i]=Field<wchar_t>(text,i*sizeof(wchar_t));
        if(out.Selected==UINT32_MAX && i>=error) out.Selected=i;
    }
    out.Count=count;return true;
}
bool Ansi(Parsed& out,const void* text,std::uint32_t bytes,std::uint32_t error,HKL layout,const Reading_Api& api) {
    // These legacy layouts store text at40 and length at50: sixteen source bytes.
    if(bytes>16)return false;
    wchar_t locale[8]{};UINT codepage=CP_ACP;
    if(api.Locale_Info(static_cast<LCID>(reinterpret_cast<std::uintptr_t>(layout)&0xffff),LOCALE_IDEFAULTANSICODEPAGE,locale,8)>0)
        codepage=static_cast<UINT>(std::wcstoul(locale,nullptr,0));
    const auto* data=static_cast<const BYTE*>(text);
    for(std::uint32_t offset=0;offset<bytes;) {
        if(out.Count==out.Characters.size())return false;
        const auto units=api.Lead_Byte(codepage,data[offset])?2u:1u;
        if(units>bytes-offset)return false;
        wchar_t character=0;
        if(api.Convert(codepage,0,reinterpret_cast<const char*>(data+offset),static_cast<int>(units),&character,1)!=1)return false;
        if(out.Selected==UINT32_MAX && offset>=error)out.Selected=out.Count;
        out.Characters[out.Count++]=character;offset+=units;
    }
    return true;
}
bool Supported(std::uint32_t version) {
    switch(version) {
    case 0x04020404:case 0x04030404:case 0x04040404:case 0x04010804:case 0x04020804:
    case 0x05000404:case 0x05010404:case 0x05020404:case 0x05030804:return true;
    default:return false;
    }
}
bool Private_Reading(Parsed& out,HIMC context,HKL layout,std::uint32_t version,std::uint32_t low,const Reading_Api& api) {
    void* imc=api.Private.Lock_Context(context);if(!imc)return false;
    Context_Lock context_lock{api.Private,context};
    auto handle=Field<HIMCC>(imc,0x138);if(!handle)return false;
    void* block=api.Private.Lock_Private(handle);if(!block)return false;
    Private_Lock private_lock{api.Private,handle};
    const void* node=nullptr;std::size_t text=0,count=0,error=0;bool unicode=true;
    switch(version) {
    case 0x04020404:case 0x04030404:case 0x04040404:
        node=Field<void*>(block,0x18);text=0x38;count=0x9c;error=0xa0;break;
    case 0x04010804:
        node=Field<void*>(block,low<2?0x1c:0x20);text=0x38;count=0x9c;error=0xa0;break;
    case 0x04020804: {
        OSVERSIONINFOW os{};os.dwOSVersionInfoSize=sizeof os;if(!api.Version(&os))return false;
        unicode=os.dwPlatformId==VER_PLATFORM_WIN32_NT;
        node=Field<void*>(block,0x20);text=0x40;count=unicode?0x60:0x50;error=count+4;break;
    }
    case 0x05000404: {
        auto* inner=Field<void*>(block,0xc);if(!inner)return false;
        node=Field<void*>(inner,0x20);text=0x40;count=0x50;error=0x54;unicode=false;break;
    }
    case 0x05010404:case 0x05020404:case 0x05030804: {
        auto* inner=Field<void*>(block,4);if(!inner)return false;
        node=Field<void*>(inner,0x18);text=0x40;count=0x60;error=0x64;break;
    }
    default:return false;
    }
    if(!node)return false;
    auto length=Field<std::uint32_t>(node,count);auto position=Field<std::uint32_t>(node,error);
    if(version==0x04010804)position=std::min(position,length);
    const auto* source=static_cast<const std::byte*>(node)+text;
    return unicode?Unicode(out,source,length,position):Ansi(out,source,length,position,layout,api);
}
void Publish(Reading_View state,const Parsed& result) {
    for(std::size_t i=0;i<4;++i)state.Rows[i][0]=0;
    for(std::size_t i=0;i<result.Count;++i) {state.Rows[i][0]=result.Characters[i];state.Rows[i][1]=0;}
    // The original sentinel at index10 overwrote the adjacent candidate Buffer.
    if(result.Count<state.Rows.size())state.Rows[result.Count][0]=0;
    state.Count=result.Count;state.Selected=result.Selected;state.Horizontal=result.Horizontal;
    state.Visible=result.Count!=0?1:0;
    if(result.Horizontal) {
        state.Joined_Error=-1;state.Joined[0]=0;std::size_t used=0;
        for(std::uint32_t i=0;i<result.Count;++i) {
            if(i==result.Selected)state.Joined_Error=static_cast<std::int32_t>(used);
            // Each published reading row is one UTF-16 unit plus its terminator.
            if(result.Characters[i]!=0 && used+1<state.Joined.size()) {state.Joined[used++]=result.Characters[i];state.Joined[used]=0;}
        }
    }
    state.Page_Size=10;
}
}
const Reading_Api& Windows_Reading_Api() {
    static const Reading_Api api{&ImmGetContext,&ImmReleaseContext,Private_IMM(),&GetVersionExW,&GetLocaleInfoW,
                                &IsDBCSLeadByteEx,&MultiByteToWideChar,&Mapping};return api;
}
Reading_Result Update_Reading(Reading_View state,HWND window,std::uint32_t version,std::uint32_t low,Reading_Function reading,const Reading_Api& api) {
    if(!version) {state.Visible=0;return Reading_Result::Unavailable;}
    using Block=std::unique_ptr<void,decltype(&foundation::Deallocate)>;
    Block temporary(nullptr,&foundation::Deallocate);Parsed result;
    {
        auto context=api.Get_Context(window);
        if(!context) {state.Visible=0;return Reading_Result::Unavailable;}
        Context_Lease lease{api,window,context};
        if(reading) {
            UINT error=UINT32_MAX,maximum=0;BOOL vertical=TRUE;
            auto capacity=reading(context,0,nullptr,&error,&vertical,&maximum);
            if(capacity>result.Characters.size())return Reading_Result::Failed;
            UINT count=0;
            if(capacity) {
                try {temporary.reset(foundation::Allocate(static_cast<std::size_t>(capacity)*sizeof(wchar_t)));}
                catch(const std::bad_alloc&) {return Reading_Result::Failed;}
                // Fill outputs stand alone; never consume unwritten size-query
                // outputs as if they described the data returned by the fill.
                error=UINT32_MAX;vertical=TRUE;maximum=0;
                count=reading(context,capacity,static_cast<wchar_t*>(temporary.get()),&error,&vertical,&maximum);
                if(count>capacity)return Reading_Result::Failed;
            }
            if(!Unicode(result,temporary.get(),count,error))return Reading_Result::Failed;
            result.Horizontal=vertical==FALSE?1:0;
        } else {
            if(!Supported(version)) {state.Visible=0;return Reading_Result::Unavailable;}
            if(!Private_Reading(result,context,state.Layout,version,low,api))return Reading_Result::Failed;
            // Both successful locks have released before registry/orientation work.
            api.Mapping(state.Layout,version,result.Horizontal);
        }
    } // borrowed context is released before temporary text is freed
    Publish(state,result);return Reading_Result::Updated;
}
}
