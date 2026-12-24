#include "game/input/imm_runtime.hpp"
#include "core/hook.hpp"
#include <stdexcept>
namespace engine::ime {
const Imm_Private_Api& Private_IMM() {
    // Public IMM imports keep this system module loaded for engine lifetime.
    static const auto api=[] {
        auto module=GetModuleHandleW(L"imm32.dll");
        if(!module) throw std::runtime_error("Windows IMM module is unavailable");
        Imm_Private_Api result{
            reinterpret_cast<decltype(Imm_Private_Api::Lock_Context)>(GetProcAddress(module,"ImmLockIMC")),
            reinterpret_cast<decltype(Imm_Private_Api::Unlock_Context)>(GetProcAddress(module,"ImmUnlockIMC")),
            reinterpret_cast<decltype(Imm_Private_Api::Lock_Private)>(GetProcAddress(module,"ImmLockIMCC")),
            reinterpret_cast<decltype(Imm_Private_Api::Unlock_Private)>(GetProcAddress(module,"ImmUnlockIMCC"))};
        if(!result.Lock_Context || !result.Unlock_Context || !result.Lock_Private || !result.Unlock_Private)
            throw std::runtime_error("Required Windows IMM private access is unavailable");
        return result;
    }();
    return api;
}
std::uintptr_t Initialize_IMM() { return reinterpret_cast<std::uintptr_t>(Private_IMM().Unlock_Private); }
void* Get_Context(void* window) { return ImmGetContext(static_cast<HWND>(window)); }
void Release_Context(void* window,void* context) { ImmReleaseContext(static_cast<HWND>(window),static_cast<HIMC>(context)); }
void* Associate_Context(void* window,void* context) { return ImmAssociateContext(static_cast<HWND>(window),static_cast<HIMC>(context)); }
std::int32_t Composition_String(void* context,std::uint32_t kind,void* output,std::uint32_t bytes) {
    return ImmGetCompositionStringW(static_cast<HIMC>(context),kind,output,bytes);
}
std::uint32_t Candidate_List(void* context,void* output,std::uint32_t bytes) { return ImmGetCandidateListW(static_cast<HIMC>(context),0,static_cast<CANDIDATELIST*>(output),bytes); }
BOOL Notify_IME(void* context,std::uint32_t action,std::uint32_t index,std::uint32_t value) { return ImmNotifyIME(static_cast<HIMC>(context),action,index,value); }
std::uint32_t Capture_Context(void* window,void*& borrowed) {
    borrowed=Get_Context(window);if(borrowed)Release_Context(window,borrowed);return 0;
}
std::uint32_t Release_Reading_Module(HMODULE& module,FARPROC& reading,FARPROC& show) {
    reading=nullptr;show=nullptr;
    if(!module) return 0;
    const auto result=FreeLibrary(module);if(result)module=nullptr;
    return static_cast<std::uint32_t>(result);
}
}
REIMPL_REPLACE(0x1401d3c20,engine::ime::Initialize_IMM);
