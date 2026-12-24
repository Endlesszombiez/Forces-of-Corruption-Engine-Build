#include "game/input/ime_dispatch.hpp"
#include "game/foundation/allocator.hpp"
#include "core/hook.hpp"
#include <algorithm>
#include <cstddef>
#include <cwchar>
#include <cwctype>
#include <vector>

namespace engine::ime {
static_assert(sizeof(Layout_Record)==0x90 && offsetof(Layout_Record,Short_Name)==8 &&
              offsetof(Layout_Record,Long_Name)==0xe);
namespace {
template<class T> using Vector=std::vector<T,foundation::Allocator<T>>;
struct Collections { Vector<void*> Listeners;Vector<Layout_Record> Layouts; };
Collections& Owned() { static Collections owner;return owner; }
template<class F> F Method(void* object,std::size_t slot) { return (*static_cast<F**>(object))[slot]; }
void Enumerate(const Api& api) {
    auto& output=Owned().Layouts;
    output.clear(); // Failure publishes an empty list, preserving its capacity.
    try {
        const int requested=api.Layout_List(0,nullptr);
        if(requested<=0) return;
        Vector<HKL> input(static_cast<std::size_t>(requested));
        const int copied=std::clamp(api.Layout_List(requested,input.data()),0,requested);
        for(int i=0;i<copied;++i) {
            auto layout=input[static_cast<std::size_t>(i)];
            const auto language=static_cast<std::uint16_t>(reinterpret_cast<std::uintptr_t>(layout));
            auto primary=language&0x3ff;
            if((primary==4 || primary==0x11 || primary==0x12) && !api.Is_IME(layout)) continue;
            if(std::any_of(output.begin(),output.end(),[language](const auto& v) {
                return static_cast<std::uint16_t>(reinterpret_cast<std::uintptr_t>(v.Layout))==language;
            })) break; // Original duplicate-language rule terminates enumeration.
            Layout_Record record{};record.Layout=layout;
            const wchar_t* label=nullptr;
            if(primary==4 && (language>>10)==1) label=L"\u7e41";
            else if(primary==4 && (language>>10)==2) label=L"\u7b80";
            else if(primary==0x11) label=L"\u3042";
            else if(primary==0x12) label=L"\uac00";
            wchar_t scratch[128]{};
            if(label) std::wcscpy(record.Short_Name,label);
            else if(api.Locale_Info(language,LOCALE_SABBREVLANGNAME,scratch,128)>0) {
                record.Short_Name[0]=scratch[0];
                record.Short_Name[1]=static_cast<wchar_t>(std::towupper(scratch[1]));
            }
            // Independent queries: a failed display-name query cannot republish
            // the abbreviation left by the preceding call.
            std::fill(std::begin(scratch),std::end(scratch),L'\0');
            if(api.Locale_Info(language,LOCALE_SLANGUAGE,scratch,128)>0)
                std::wcsncpy(record.Long_Name,scratch,63);
            record.Long_Name[63]=0;
            if(output.size()==output.capacity()) output.reserve(std::max(output.size()+1,output.size()+output.size()/2));
            output.push_back(record);
        }
    } catch(const std::bad_alloc&) {
        // Preserve records already completed before output growth failed, as the
        // original enumeration publishes incrementally. Initial failure is empty.
    }
}
void Refresh_Extensions(State_View state,HWND window,const Api& api) {
    state.Reading_String=nullptr;state.Show_Reading_Window=nullptr;
    char filename[MAX_PATH]{};
    if(api.IME_Filename(state.Layout,filename,MAX_PATH)) {
        filename[MAX_PATH-1]=0;
        if(state.Reading_Module) api.Free_Module(state.Reading_Module);
        state.Reading_Module=api.Load_Module(filename);
        if(state.Reading_Module) {
            state.Reading_String=api.Export(state.Reading_Module,"GetReadingString");
            state.Show_Reading_Window=api.Export(state.Reading_Module,"ShowReadingWindow");
        }
    }
    if(state.Show_Reading_Window) {
        if(auto context=api.Get_Context(window)) {
            using Show=BOOL(WINAPI*)(HIMC,BOOL);
            reinterpret_cast<Show>(state.Show_Reading_Window)(context,FALSE);
            api.Release_Context(window,context);
        }
    }
}
}
const Api& Windows_Api() {
    static const Api api{&GetKeyboardLayoutList,&ImmIsIME,&GetLocaleInfoW,&ImmGetContext,&ImmReleaseContext,
        &ImmGetOpenStatus,&ImmGetConversionStatus,&ImmGetIMEFileNameA,&LoadLibraryA,&FreeLibrary,&GetProcAddress};
    return api;
}
void Register(void* listener) {
    auto& list=Owned().Listeners;
    const auto found=std::find(list.begin(),list.end(),listener);
    if(found==list.end() && list.size()==list.capacity()) list.reserve(list.capacity()+std::max<std::size_t>(10,list.capacity()/10));
    Remove(listener);
    list.push_back(listener);
}
void Remove(void* listener) {
    auto& list=Owned().Listeners;auto found=std::find(list.begin(),list.end(),listener);
    if(found!=list.end()) list.erase(found);
}
void Clear_Listeners() { Vector<void*>().swap(Owned().Listeners); }
void Clear_Layouts() { Vector<Layout_Record>().swap(Owned().Layouts); }
std::int32_t Initialize_Listeners() { (void)Owned();return 0; }
std::int32_t Initialize_Layouts() { (void)Owned();return 0; }
std::size_t Listener_Count() { return Owned().Listeners.size(); }
std::span<const Layout_Record> Layouts() { return Owned().Layouts; }
std::uintptr_t Update_Status(State_View state,HWND window,const Api& api,bool refresh) {
    if(refresh) state.Refresh_Locale();
    const bool ime=api.Is_IME(state.Layout)!=FALSE;
    state.Chinese=((reinterpret_cast<std::uintptr_t>(state.Layout)&0x3ff)==4 && ime)?1:0;
    auto context=api.Get_Context(window);
    if(!context) { state.Status=0;return 0; }
    if(state.Chinese) {
        DWORD conversion,sentence;
        // Failed providers may write neither output or arbitrary values. Neither
        // constitutes a new status; retain the last successfully observed status.
        if(api.Conversion_Status(context,&conversion,&sentence)) state.Status=((~conversion)&1)+1;
    } else state.Status=ime && api.Open_Status(context)?1:0;
    return static_cast<std::uint32_t>(api.Release_Context(window,context));
}
bool Process(State_View state,HWND window,std::uint32_t message,std::uint64_t wparam,std::int64_t lparam,const Api& api) {
    if(!state.Enabled) return false;
    // Reread both size and storage after callbacks. Removal skips the shifted
    // successor; appending extends this same traversal, matching production.
    for(std::size_t i=0;i<Owned().Listeners.size();++i) {
        void* listener=Owned().Listeners[i];
        if(Method<bool(*)(void*,HWND,std::uint32_t,std::uint64_t,std::int64_t)>(listener,2)(listener,window,message,wparam,lparam)) return true;
    }
    switch(message) {
    case WM_IME_STARTCOMPOSITION:case WM_IME_ENDCOMPOSITION:case WM_IME_COMPOSITION:
        state.Cursor=0;text::Assign(&state.Composition,L"");
        std::fill(state.Attributes.begin(),state.Attributes.end(),std::uint8_t{0});return true;
    case WM_ACTIVATEAPP:
        if(wparam) { Enumerate(api);state.Refresh_Locale(); }
        return false;
    case WM_INPUTLANGCHANGEREQUEST:return Owned().Listeners.empty();
    case WM_INPUTLANGCHANGE: {
        const auto old_primary=reinterpret_cast<std::uintptr_t>(state.Layout)&0x3ff;
        state.Refresh_Locale();Update_Status(state,window,api,false);
        const auto primary=reinterpret_cast<std::uintptr_t>(state.Layout)&0x3ff;
        if(old_primary!=primary) state.Korean_Mode=primary==0x12?1:0;
        Refresh_Extensions(state,window,api);
        for(std::size_t i=0;i<Owned().Listeners.size();++i) {
            void* listener=Owned().Listeners[i];Method<void(*)(void*)>(listener,1)(listener);
        }
        return true;
    }
    default:return false;
    }
}
}
REIMPL_REPLACE(0x1401d4060,engine::ime::Register);
REIMPL_REPLACE(0x1401d4900,engine::ime::Remove);
REIMPL_REPLACE(0x1407ec170,engine::ime::Clear_Listeners);
REIMPL_REPLACE(0x1407ec1e0,engine::ime::Clear_Layouts);
REIMPL_REPLACE(0x140013d60,engine::ime::Initialize_Listeners);
REIMPL_REPLACE(0x140013d70,engine::ime::Initialize_Layouts);
