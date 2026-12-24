#include "game/input/ime_locale.hpp"
#include "game/input/ime_locale_data.hpp"
#include "game/foundation/memory.hpp"
#include "core/hook.hpp"
#include <cwctype>
#include <memory>
#include <new>

namespace engine::ime {
const Locale_Api& Windows_Locale_Api() {
    static const Locale_Api api{&GetKeyboardLayout,&GetLocaleInfoW,&ImmGetIMEFileNameA,&CompareStringA,
        &GetFileVersionInfoSizeA,&GetFileVersionInfoA,&VerQueryValueA,&RegOpenKeyExW,&RegQueryValueExW,&RegCloseKey};
    return api;
}
Locale_State& Locale() { static Locale_State state;return state; }
std::uint32_t Lookup_Codepage(std::uint32_t language) {
    for(const auto& entry:Codepage_Table) {
        if(entry.Language==0xffff) break;
        if(entry.Language==language) return entry.Codepage;
    }
    return 1252;
}
std::uint32_t Chinese_Version(Version_Cache& cache,HKL layout,bool reading_export,std::uint32_t index,const Locale_Api& api) {
    if(index>1) return 0;
    if(cache.Layout==layout) return cache.Words[index];
    cache.Layout=layout;
    auto value=reinterpret_cast<std::uintptr_t>(layout);
    char filename[1024]{};
    bool valid=value==0xe0080404u || value==0xe0090404u || value==0xe00e0804u;
    if(valid) valid=api.IME_Filename(layout,filename,1023)!=0;
    filename[1023]=0;
    if(valid && !reading_export) {
        valid=false;
        for(const char* name:{"TINTLGNT.IME","CINTLGNT.IME","MSTCIPHA.IME","PINTLGNT.IME","MSSCIPYA.IME"})
            if(api.Compare_Name(0x409,NORM_IGNORECASE,filename,-1,name,-1)==CSTR_EQUAL) { valid=true;break; }
    }
    if(!valid) { cache.Words[0]=cache.Words[1]=0;return cache.Words[index]; }
    // Historical cache policy: key changes immediately; resource/allocation/
    // version rejection failures retain the preceding words and suppress retries.
    DWORD ignored=0;const auto size=api.Version_Size(filename,&ignored);
    if(!size) return cache.Words[index];
    using Block=std::unique_ptr<void,decltype(&foundation::Deallocate)>;
    Block block(nullptr,&foundation::Deallocate);
    try { block.reset(foundation::Allocate(size)); } catch(const std::bad_alloc&) { return cache.Words[index]; }
    void* root=nullptr;UINT bytes=0;
    if(api.Version_Info(filename,ignored,size,block.get()) && api.Version_Query(block.get(),"\\",&root,&bytes) &&
       root && bytes>=sizeof(VS_FIXEDFILEINFO)) {
        auto* info=static_cast<const VS_FIXEDFILEINFO*>(root);
        if(info->dwSignature==VS_FFI_SIGNATURE) {
            const auto packed=((info->dwFileVersionMS&255u)<<8 | (info->dwFileVersionMS&0xffff0000u))<<8;
            const auto language=static_cast<std::uint16_t>(value);
            bool accepted=reading_export;
            if(language==0x404) accepted=accepted || packed==0x4020000 || packed==0x4030000 || packed==0x4040000 ||
                packed==0x5000000 || packed==0x5010000 || packed==0x5020000 || packed==0x6000000;
            else if(language==0x804) accepted=accepted || packed==0x4010000 || packed==0x4020000 || packed==0x5030000;
            if(accepted) { cache.Words[0]=language|packed;cache.Words[1]=info->dwFileVersionLS; }
        }
    }
    return cache.Words[index];
}
std::uintptr_t Refresh_Locale(Locale_State& state,HKL& current,std::uint8_t& reading_enabled,bool reading_export,const Locale_Api& api) {
    current=api.Keyboard_Layout(0);
    if(state.Cached_Layout==current) return reinterpret_cast<std::uintptr_t>(current);
    const auto language=static_cast<std::uint16_t>(reinterpret_cast<std::uintptr_t>(current));
    state.Codepage=Lookup_Codepage(language);state.Cached_Layout=current;
    const auto primary=language&0x3ff;
    if(primary==0x12) { reading_enabled=0;state.Label=state.Korean;return reinterpret_cast<std::uintptr_t>(state.Label); }
    if(primary==0x11) { reading_enabled=1;state.Label=state.Japanese;return reinterpret_cast<std::uintptr_t>(state.Label); }
    if(primary==4) {
        reading_enabled=1;
        if((language>>10)==1) { state.Label=state.Traditional;return reinterpret_cast<std::uintptr_t>(state.Label); }
        if((language>>10)==2) {
            state.Label=state.Simplified;
            reading_enabled=Chinese_Version(state.Version,current,reading_export,0,api)==0?1:0;
            return reinterpret_cast<std::uintptr_t>(state.Fallback);
        }
    }
    state.Label=state.Fallback;
    wchar_t abbreviation[12]{};
    // Failed/short queries preserve the prior fallback label rather than reading
    // unwritten stack characters. A successful label always has two characters.
    if(api.Locale_Info(language,LOCALE_SABBREVLANGNAME,abbreviation,5)<3) return reinterpret_cast<std::uintptr_t>(state.Label);
    state.Fallback[0]=abbreviation[0];state.Fallback[1]=static_cast<wchar_t>(std::towupper(abbreviation[1]));
    return static_cast<std::uint32_t>(state.Fallback[1]);
}
std::uintptr_t Probe_Mapping(HKL current,std::uint32_t version,std::uint8_t& horizontal,const Locale_Api& api) {
    const auto value=reinterpret_cast<std::uintptr_t>(current);
    if(value==0xe00e0804u || value==0xe0090404u || !version) { horizontal=1;return value; }
    horizontal=0;
    if(static_cast<std::uint16_t>(version)!=0x404) return value;
    version&=0xffff0000u;
    const auto* path=version>=0x5010000u?L"software\\microsoft\\windows\\currentversion\\MSTCIPH":
                                         L"software\\microsoft\\windows\\currentversion\\TINTLGNT";
    HKEY key=nullptr;auto status=api.Open_Key(HKEY_CURRENT_USER,path,0,KEY_READ,&key);
    if(status) return static_cast<std::uint32_t>(status);
    DWORD size=4,type=0;BYTE bytes[8];
    auto query=api.Query_Value(key,L"Keyboard Mapping",nullptr,&type,bytes,&size);
    if(!query && size>=1 && ((version<=0x5000000u && static_cast<std::uint8_t>(bytes[0]-0x22)<=1) ||
       (((version-0x5010000u)&0xfffeffffu)==0 && static_cast<std::uint8_t>(bytes[0]-0x22)<=2))) horizontal=1;
    return static_cast<std::uint32_t>(api.Close_Key(key));
}
std::uint32_t Current_Codepage() { return Locale().Codepage; }
wchar_t* Locale_Label(bool enabled) { auto& state=Locale();return enabled?state.Label:state.Fallback; }
}
REIMPL_REPLACE(0x140200200,engine::ime::Lookup_Codepage);
REIMPL_REPLACE(0x1401d2fb0,engine::ime::Current_Codepage);
