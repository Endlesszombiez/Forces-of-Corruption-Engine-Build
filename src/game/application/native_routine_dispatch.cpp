#include "native_routine_dispatch.hpp"
#include "core/hook.hpp"
#include <Windows.h>
#include <atomic>
#include <cerrno>
namespace reimpl::native_entry {
namespace {
std::atomic<bool> enabled{false};
struct Restore_Errors {DWORD Win=GetLastError();int C=errno;unsigned long Dos=0;Restore_Errors(){(void)_get_doserrno(&Dos);}~Restore_Errors(){(void)_set_doserrno(Dos);errno=C;SetLastError(Win);}};
struct Binding {std::uintptr_t Address;void* Target;bool Ambiguous;};
struct Index {
 Binding* Slots=nullptr;std::size_t Capacity=0,Count=0,Ambiguous=0;std::atomic<std::uint64_t> Resolved{0},Missing{0};
 Index() noexcept {
  std::size_t count=0;for(auto* e=replacements();e;e=e->next)++count;
  Capacity=8;while(Capacity<count*2)Capacity*=2;
  Slots=static_cast<Binding*>(HeapAlloc(GetProcessHeap(),HEAP_ZERO_MEMORY,Capacity*sizeof(Binding)));
  if(!Slots){Capacity=0;return;}
  for(auto* e=replacements();e;e=e->next){
   auto i=Hash(e->va)&(Capacity-1);while(Slots[i].Address&&Slots[i].Address!=e->va)i=(i+1)&(Capacity-1);
   auto& b=Slots[i];
   if(!b.Address){b.Address=e->va;b.Target=e->target;++Count;}
   else if(b.Target!=e->target&&!b.Ambiguous){b.Ambiguous=true;++Ambiguous;}
  }
 }
 ~Index(){enabled.store(false,std::memory_order_release);if(Slots)HeapFree(GetProcessHeap(),0,Slots);}
 static std::size_t Hash(std::uintptr_t value) noexcept {value^=value>>33;value*=0xff51afd7ed558ccdULL;value^=value>>33;return static_cast<std::size_t>(value);}
 void* Find(std::uintptr_t address) noexcept {
  if(Capacity){auto i=Hash(address)&(Capacity-1);while(Slots[i].Address){auto& b=Slots[i];if(b.Address==address){if(!b.Ambiguous&&b.Target){Resolved.fetch_add(1,std::memory_order_relaxed);return b.Target;}break;}i=(i+1)&(Capacity-1);}}
  Missing.fetch_add(1,std::memory_order_relaxed);return nullptr;
 }
};
Index& State(){static Index index;return index;}
}
void Enable_Routine_Dispatch() noexcept {Restore_Errors restore;auto& state=State();enabled.store(state.Capacity!=0,std::memory_order_release);}
void* Registered_Routine(std::uintptr_t address) noexcept {if(!enabled.load(std::memory_order_acquire))return nullptr;Restore_Errors restore;return State().Find(address);}
Routine_Dispatch_Stats Routine_Dispatch_Statistics() noexcept {if(!enabled.load(std::memory_order_acquire))return {};auto& s=State();return {s.Count,s.Ambiguous,s.Resolved.load(std::memory_order_relaxed),s.Missing.load(std::memory_order_relaxed)};}
}
