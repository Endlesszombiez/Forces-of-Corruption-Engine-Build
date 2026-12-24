#pragma once
#include "game/threading/thread_identity.hpp"
#include <windows.h>
#include <atomic>
#include <cstddef>
#include <cstdint>
#include <vector>
namespace engine::threading {
struct Thread {
    void** Vtable=nullptr;
    std::uint8_t Running=0,Finished=0,Padding[6]{};
    const char* Name=nullptr;
    HANDLE Handle=INVALID_HANDLE_VALUE;
    std::uint32_t Id=0,Padding24=0;
};
static_assert(sizeof(Thread)==0x28 && offsetof(Thread,Handle)==0x18);
struct ThreadRecord {const char* Name;std::uint32_t Id,Padding=0;};
static_assert(sizeof(ThreadRecord)==16);
inline std::atomic_ref<std::uint8_t> Running(Thread& t){return std::atomic_ref(t.Running);}
inline std::atomic_ref<std::uint8_t> Finished(Thread& t){return std::atomic_ref(t.Finished);}
void Initialize(Thread& thread,const char* name) noexcept;
std::uintptr_t Start(Thread& thread);
void Stop(Thread& thread);
Thread& Main_Thread();
std::vector<ThreadRecord> Thread_Registry_Snapshot();
void Add_Thread_Record(const char* name,std::uint32_t id);
void Remove_Thread_Record(std::uint32_t id);
}
namespace leaf {
void* Construct_Thread_PF(void*,const char*);
void* Reset_Thread_Vtable_RX(void*);
std::uint32_t ThreadClass_Entry_OY(void*);
std::uint32_t Mark_Current_Thread_Running_OD(void*);
std::int32_t Set_Thread_Priority_SB(void*,std::int32_t);
std::uintptr_t Start_Thread_QJ(void*);
void Stop_Thread_SU(void*);
std::int32_t Initialize_Main_Thread_PE();
void Destroy_Static_Thread_ADE();
void Append_Global_Record_XO(std::int32_t,void*);
void Append_Global_Record_XQ(void*);
void Remove_Registry_Object_KP(void*);
}
