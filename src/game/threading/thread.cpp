#include "game/io/verbose_log.hpp"
#include "game/threading/thread.hpp"
#include "game/foundation/owned_trivial_vector.hpp"
#include "game/foundation/memory.hpp"
#include "core/hook.hpp"
#include <process.h>
#include <mutex>
#include <cstring>
#include <stdexcept>
#include <system_error>
#include <cstdio>
namespace {
using engine::threading::Thread;
using engine::threading::ThreadRecord;
struct Registry {std::mutex Lock;foundation::OwnedTrivialVector<ThreadRecord> Records;};
Registry& registry(){static Registry r;return r;}
void erase(Registry& r,unsigned id){for(int i=0;i<r.Records.Count();++i)if(r.Records[i].Id==id){const auto tail=r.Records.Count()-i-1;if(tail)std::memmove(&r.Records[i],&r.Records[i+1],tail*sizeof(ThreadRecord));--r.Records.ActiveCount;return;}}
[[noreturn]] void pure_run(void*){std::terminate();}
void* delete_thread(void* self,unsigned flags){auto& t=*static_cast<Thread*>(self);if(t.Handle!=INVALID_HANDLE_VALUE && t.Id==GetCurrentThreadId())throw std::logic_error("Cannot destroy active engine thread from its worker");engine::threading::Stop(*static_cast<Thread*>(self));if(flags&1)foundation::Deallocate(self);return self;}
void** base_table(){static void* slots[]={reinterpret_cast<void*>(delete_thread),reinterpret_cast<void*>(pure_run)};return slots;}
void run(Thread& t) noexcept {
    engine::verbose::Log("thread", "started %s", t.Name ? t.Name : "Unnamed");
    try{reinterpret_cast<void(*)(void*)>(t.Vtable[1])(&t);}
    catch(const std::exception& e){char text[512];std::snprintf(text,sizeof(text),"Engine thread %s stopped after exception: %s\n",t.Name?t.Name:"Unnamed",e.what());engine::verbose::Log("exception", "%s", text);OutputDebugStringA(text);std::fputs(text,stderr);}
    catch(...){engine::verbose::Log("exception", "unknown engine thread failure");OutputDebugStringA("Engine thread stopped after unknown exception\n");}
    engine::verbose::Log("thread", "stopped");
    engine::threading::Running(t).store(0);engine::threading::Finished(t).store(1);
}
struct StartContext {Thread* Object;std::atomic<bool> Ready{false};};
unsigned __stdcall worker(void* raw){auto* context=static_cast<StartContext*>(raw);while(!context->Ready.load(std::memory_order_acquire))Sleep(0);auto* object=context->Object;context->~StartContext();foundation::Deallocate(context);run(*object);return 0;}
void clear_registry(){auto& r=registry();std::lock_guard lock(r.Lock);r.Records.Clear();}
void erase_entry(int id){engine::threading::Remove_Thread_Record(static_cast<unsigned>(id));}
}
namespace engine::threading {
void Initialize(Thread& t,const char* name) noexcept {t={};t.Vtable=base_table();t.Name=name;}
Thread& Main_Thread(){static Thread main=[] {Thread t;Initialize(t,"Main");t.Id=GetCurrentThreadId();return t;}();return main;}
std::uint32_t* Main_Id_Storage(){return &Main_Thread().Id;}
void Add_Thread_Record(const char* name,std::uint32_t id){auto& r=registry();std::lock_guard lock(r.Lock);r.Records.Append({name,id,0});}
void Remove_Thread_Record(std::uint32_t id){auto& r=registry();std::lock_guard lock(r.Lock);erase(r,id);}
std::vector<ThreadRecord> Thread_Registry_Snapshot(){auto& r=registry();std::lock_guard lock(r.Lock);if(!r.Records.Count())return {};return {r.Records.Vector,r.Records.Vector+r.Records.Count()};}
std::uintptr_t Start(Thread& t){
    // Lifecycle operations on one object are serialized by its owner. Run and
    // cooperative Stop communicate through atomic byte flags at recovered offsets.
    if(t.Handle!=INVALID_HANDLE_VALUE){if(!Finished(t).load())return reinterpret_cast<std::uintptr_t>(t.Handle);Stop(t);}
    auto* context=::new(foundation::Allocate(sizeof(StartContext)))StartContext{&t};
    auto& r=registry();std::unique_lock lock(r.Lock);
    try{r.Records.Append({t.Name,0,0});}catch(...){context->~StartContext();foundation::Deallocate(context);throw;}
    Running(t).store(1);Finished(t).store(0);unsigned id=0;
    const auto handle=_beginthreadex(nullptr,0,worker,context,0,&id);
    if(!handle){--r.Records.ActiveCount;Running(t).store(0);Finished(t).store(1);context->~StartContext();foundation::Deallocate(context);throw std::system_error(errno,std::generic_category(),"begin engine thread");}
    t.Handle=reinterpret_cast<HANDLE>(handle);t.Id=id;r.Records[r.Records.Count()-1].Id=id;
    // No throwing work after thread creation. Parameter storage outlives Start;
    // worker cannot use the object until its real handle and registry are ready.
    lock.unlock();context->Ready.store(true,std::memory_order_release);return handle;
}
void Stop(Thread& t){
    if(t.Handle==INVALID_HANDLE_VALUE)return;
    Running(t).store(0);
    if(t.Id==GetCurrentThreadId())return; // request only; external owner later joins
    const auto result=WaitForSingleObject(t.Handle,INFINITE);
    if(result!=WAIT_OBJECT_0)throw std::system_error(GetLastError(),std::system_category(),"join engine thread");
    if(!CloseHandle(t.Handle))throw std::system_error(GetLastError(),std::system_category(),"close engine thread");
    t.Handle=INVALID_HANDLE_VALUE;Finished(t).store(1);Remove_Thread_Record(t.Id);
}
}
namespace leaf {
void* Construct_Thread_PF(void* self,const char* name){auto& t=*static_cast<Thread*>(self);engine::threading::Initialize(t,name);if(self==&engine::threading::Main_Thread()){t.Id=GetCurrentThreadId();engine::threading::Add_Thread_Record(name,t.Id);}return self;}
void* Reset_Thread_Vtable_RX(void* self){static_cast<Thread*>(self)->Vtable=base_table();return base_table();}
std::uint32_t ThreadClass_Entry_OY(void* argument){auto* t=*static_cast<Thread**>(argument);if(t){leaf::Mark_Current_Thread_Running_OD(t);run(*t);}return 0;}
std::uint32_t Mark_Current_Thread_Running_OD(void* self){auto& t=*static_cast<Thread*>(self);if(t.Handle==INVALID_HANDLE_VALUE){HANDLE current=nullptr;if(!DuplicateHandle(GetCurrentProcess(),GetCurrentThread(),GetCurrentProcess(),&current,0,FALSE,DUPLICATE_SAME_ACCESS))throw std::system_error(GetLastError(),std::system_category(),"associate current engine thread");t.Handle=current;}t.Id=GetCurrentThreadId();engine::threading::Running(t).store(1);return t.Id;}
std::int32_t Set_Thread_Priority_SB(void* self,std::int32_t priority){return SetThreadPriority(static_cast<Thread*>(self)->Handle,priority);}
std::uintptr_t Start_Thread_QJ(void* self){return engine::threading::Start(*static_cast<Thread*>(self));}
void Stop_Thread_SU(void* self){engine::threading::Stop(*static_cast<Thread*>(self));}
std::int32_t Initialize_Main_Thread_PE(){auto& t=engine::threading::Main_Thread();t.Id=GetCurrentThreadId();engine::threading::Remove_Thread_Record(t.Id);engine::threading::Add_Thread_Record(t.Name,t.Id);return 0;}
void Destroy_Static_Thread_ADE(){auto& t=engine::threading::Main_Thread();engine::threading::Remove_Thread_Record(t.Id);t.Vtable=base_table();}
void Append_Global_Record_XO(std::int32_t id,void* name){engine::threading::Add_Thread_Record(static_cast<const char*>(name),static_cast<unsigned>(id));}
void Append_Global_Record_XQ(void* source){if(source){const char* name;unsigned id;std::memcpy(&name,static_cast<char*>(source)+0x10,8);std::memcpy(&id,static_cast<char*>(source)+0x20,4);engine::threading::Add_Thread_Record(name,id);}}
void Remove_Registry_Object_KP(void* self){if(self){unsigned id;std::memcpy(&id,static_cast<char*>(self)+0x20,4);engine::threading::Remove_Thread_Record(id);}}
}
REIMPL_REPLACE(0x14022e310,leaf::Construct_Thread_PF);
REIMPL_REPLACE(0x14022e3e0,leaf::Reset_Thread_Vtable_RX);
REIMPL_REPLACE(0x14022e400,leaf::ThreadClass_Entry_OY);
REIMPL_REPLACE(0x14022e440,leaf::Mark_Current_Thread_Running_OD);
REIMPL_REPLACE(0x14022e470,leaf::Set_Thread_Priority_SB);
REIMPL_REPLACE(0x14022e490,leaf::Start_Thread_QJ);
REIMPL_REPLACE(0x14022e560,leaf::Stop_Thread_SU);
REIMPL_REPLACE(0x14022e2e0,delete_thread);
REIMPL_REPLACE(0x140014fa0,leaf::Initialize_Main_Thread_PE);
REIMPL_REPLACE(0x1407edbc0,leaf::Destroy_Static_Thread_ADE);
REIMPL_REPLACE(0x14022e7a0,leaf::Append_Global_Record_XO);
REIMPL_REPLACE(0x14022e710,leaf::Append_Global_Record_XQ);
REIMPL_REPLACE(0x14022e820,leaf::Remove_Registry_Object_KP);
REIMPL_REPLACE(0x14022e950,erase_entry);
REIMPL_REPLACE(0x1407edb50,clear_registry);
