#pragma once
#include "game/text/mutable_text.hpp"
#include <imm.h>
#include <cstdint>
#include <span>

namespace engine::ime {
struct Layout_Record {
    HKL Layout;
    wchar_t Short_Name[3], Long_Name[64];
    std::uint8_t Padding[2];
};
// Shared view of owned composition/locale state; also supports provider tests.
struct State_View {
    std::uint8_t &Enabled, &Korean_Mode, &Chinese;
    std::uint32_t& Status;
    HKL& Layout;
    std::uint32_t& Cursor;
    std::span<std::uint8_t,256> Attributes;
    text::Buffer& Composition;
    HMODULE& Reading_Module;
    FARPROC &Reading_String, &Show_Reading_Window;
    void (*Refresh_Locale)();
};
// Windows provider also makes uncommon API failure contracts independently
// testable. Production always uses the real Windows provider.
struct Api {
    decltype(&GetKeyboardLayoutList) Layout_List;
    decltype(&ImmIsIME) Is_IME;
    decltype(&GetLocaleInfoW) Locale_Info;
    decltype(&ImmGetContext) Get_Context;
    decltype(&ImmReleaseContext) Release_Context;
    decltype(&ImmGetOpenStatus) Open_Status;
    decltype(&ImmGetConversionStatus) Conversion_Status;
    decltype(&ImmGetIMEFileNameA) IME_Filename;
    decltype(&LoadLibraryA) Load_Module;
    decltype(&FreeLibrary) Free_Module;
    decltype(&GetProcAddress) Export;
};
const Api& Windows_Api();
void Register(void* listener);
void Remove(void* listener);
void Clear_Listeners();
void Clear_Layouts();
std::int32_t Initialize_Listeners();
std::int32_t Initialize_Layouts();
std::size_t Listener_Count();
std::span<const Layout_Record> Layouts();
std::uintptr_t Update_Status(State_View,HWND,const Api& = Windows_Api(),bool refresh=true);
bool Process(State_View,HWND,std::uint32_t,std::uint64_t,std::int64_t,const Api& = Windows_Api());
// Production adapters use the process-owned shared IME state.
bool Process_Shared(void*,std::uint32_t,std::uint64_t,std::int64_t);
std::uintptr_t Update_Shared_Status(void*);
}
