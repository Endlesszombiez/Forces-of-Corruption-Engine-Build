#pragma once
#include <Windows.h>
#include <imm.h>
#include <cstdint>

namespace engine::ime {
struct Locale_Api {
    decltype(&GetKeyboardLayout) Keyboard_Layout;
    decltype(&GetLocaleInfoW) Locale_Info;
    decltype(&ImmGetIMEFileNameA) IME_Filename;
    decltype(&CompareStringA) Compare_Name;
    decltype(&GetFileVersionInfoSizeA) Version_Size;
    decltype(&GetFileVersionInfoA) Version_Info;
    decltype(&VerQueryValueA) Version_Query;
    decltype(&RegOpenKeyExW) Open_Key;
    decltype(&RegQueryValueExW) Query_Value;
    decltype(&RegCloseKey) Close_Key;
};
const Locale_Api& Windows_Locale_Api();
struct Version_Cache {
    HKL Layout{};
    std::uint32_t Words[2]{};
};
struct Locale_State {
    HKL Cached_Layout{};
    std::uint32_t Codepage=1252;
    wchar_t Fallback[3]{L'E',L'n',0};
    wchar_t Simplified[3]{L'\u7b80',0,0},Traditional[3]{L'\u7e41',0,0};
    wchar_t Korean[3]{L'\uac00',0,0},Japanese[3]{L'\u3042',0,0};
    wchar_t* Label=Fallback;
    Version_Cache Version;
    Locale_State()=default;
    Locale_State(const Locale_State&)=delete;
    Locale_State& operator=(const Locale_State&)=delete;
};
Locale_State& Locale();
std::uint32_t Lookup_Codepage(std::uint32_t language);
std::uint32_t Chinese_Version(Version_Cache&,HKL,bool reading_export,std::uint32_t index,const Locale_Api& = Windows_Locale_Api());
std::uintptr_t Refresh_Locale(Locale_State&,HKL& current,std::uint8_t& reading_enabled,bool reading_export,const Locale_Api& = Windows_Locale_Api());
std::uintptr_t Probe_Mapping(HKL current,std::uint32_t version,std::uint8_t& horizontal,const Locale_Api& = Windows_Locale_Api());
std::uint32_t Current_Codepage();
wchar_t* Locale_Label(bool enabled);
// Production adapters use the process-owned shared IME state.
std::uintptr_t Refresh_Shared_Locale();
std::uint32_t Shared_Chinese_Version(std::uint32_t index);
std::uintptr_t Probe_Shared_Mapping(std::uint32_t version);
void* Shared_Locale_Label();
}
