#pragma once
#include <Windows.h>
#include <imm.h>
#include <cstdint>
namespace engine::ime {
struct Imm_Private_Api {
    void* (WINAPI* Lock_Context)(HIMC);
    BOOL (WINAPI* Unlock_Context)(HIMC);
    void* (WINAPI* Lock_Private)(HIMCC);
    BOOL (WINAPI* Unlock_Private)(HIMCC);
};
const Imm_Private_Api& Private_IMM();
std::uintptr_t Initialize_IMM();
void* Get_Context(void* window);
void Release_Context(void* window,void* context);
void* Associate_Context(void* window,void* context);
std::int32_t Composition_String(void* context,std::uint32_t kind,void* output,std::uint32_t bytes);
std::uint32_t Candidate_List(void* context,void* output,std::uint32_t bytes);
BOOL Notify_IME(void* context,std::uint32_t action,std::uint32_t index,std::uint32_t value);
std::uint32_t Capture_Context(void* window,void*& borrowed);
std::uint32_t Release_Reading_Module(HMODULE&,FARPROC& reading,FARPROC& show);
std::uint32_t Reset_Shared_Extensions();
}

namespace engine::ime {
class Owned_Context_Lease {
 void* Window;void* Context;
public:
 Owned_Context_Lease(void* w,void* c):Window(w),Context(c){}
 ~Owned_Context_Lease(){Release();}
 void Release(){if(Context){Release_Context(Window,Context);Context=nullptr;}}
 Owned_Context_Lease(const Owned_Context_Lease&)=delete;
};
}
