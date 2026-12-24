#pragma once
#include "game/input/imm_runtime.hpp"
#include <span>
namespace engine::ime {
using Reading_Function=UINT(WINAPI*)(HIMC,UINT,wchar_t*,UINT*,BOOL*,UINT*);
using Reading_Row=wchar_t[256];
struct Reading_View {
    HKL Layout;
    std::uint8_t &Visible,&Horizontal;
    std::uint32_t &Count,&Selected,&Page_Size;
    std::int32_t& Joined_Error;
    std::span<Reading_Row,10> Rows;
    std::span<wchar_t,32> Joined;
};
struct Reading_Api {
    decltype(&ImmGetContext) Get_Context;
    decltype(&ImmReleaseContext) Release_Context;
    Imm_Private_Api Private;
    decltype(&GetVersionExW) Version;
    decltype(&GetLocaleInfoW) Locale_Info;
    decltype(&IsDBCSLeadByteEx) Lead_Byte;
    decltype(&MultiByteToWideChar) Convert;
    std::uintptr_t (*Mapping)(HKL,std::uint32_t,std::uint8_t&);
};
const Reading_Api& Windows_Reading_Api();
enum class Reading_Result { Updated,Unavailable,Failed };
Reading_Result Update_Reading(Reading_View,HWND,std::uint32_t version,std::uint32_t version_low,Reading_Function,
                              const Reading_Api& = Windows_Reading_Api());
void Update_Shared_Reading(void*);
}
