// Production-owned imports; no original image access. Proxy host binding lives
// in host_import_table.cpp and is selected explicitly by install_all.
#include "core/hook.hpp"
#include "core/import_table.hpp"
#include <windows.h>
#include <atomic>
#include <cstdio>
#include <cstdlib>
#include <cstring>
namespace reimpl {
namespace {
constexpr std::size_t count=static_cast<std::size_t>(Import::Count);
struct Module { INIT_ONCE Once{}; HMODULE Handle=nullptr; };
struct Slot { INIT_ONCE Once{}; void* Target=nullptr; };
Module modules[count]{};
Slot slots[count]{};
std::atomic<void***> host_slots{nullptr};
SRWLOCK directory_lock=SRWLOCK_INIT;
wchar_t dependency_directory[32768]{};
bool System_DLL(const char* name) {
 for(auto* dll:{"KERNEL32.dll","USER32.dll","GDI32.dll","ADVAPI32.dll","OLE32.dll","OLEAUT32.dll","SHLWAPI.dll","SHELL32.dll","WINMM.dll","WS2_32.dll","COMCTL32.dll","POWRPROF.dll","d3d9.dll"})
  if(_stricmp(name,dll)==0)return true;
 return false;
}
bool Dependency_Path(const char* dll,wchar_t* path) {
 AcquireSRWLockShared(&directory_lock);
 const auto size=wcslen(dependency_directory);
 if(size)wcscpy_s(path,32768,dependency_directory);
 ReleaseSRWLockShared(&directory_lock);
 if(!size){
  const DWORD n=GetModuleFileNameW(nullptr,path,32768);
  if(!n||n>=32768){SetLastError(ERROR_INSUFFICIENT_BUFFER);return false;}
  auto* slash=wcsrchr(path,L'\\');if(!slash){SetLastError(ERROR_BAD_PATHNAME);return false;}slash[1]=0;
 }
 const auto n=wcslen(path);const bool separator=n&&(path[n-1]!=L'\\'&&path[n-1]!=L'/');
 if(n+separator+strlen(dll)+1>32768){SetLastError(ERROR_INSUFFICIENT_BUFFER);return false;}
 if(separator)wcscat_s(path,32768,L"\\");
 auto* end=path+wcslen(path);while(*dll)*end++=static_cast<unsigned char>(*dll++);*end=0;
 return true;
}
BOOL CALLBACK Load_Module(PINIT_ONCE,void* parameter,void**) {
 const auto i=static_cast<std::size_t>(reinterpret_cast<std::uintptr_t>(parameter));const char* dll=kImportNames[i].dll;
 HMODULE module=nullptr;
 if(System_DLL(dll)||_stricmp(dll,"d3dx9_43.dll")==0){
  wchar_t path[32768];const UINT n=GetSystemDirectoryW(path,32768);
  if(!n||n>=32768||n+strlen(dll)+2>32768){SetLastError(ERROR_INSUFFICIENT_BUFFER);return FALSE;}
  auto* end=path+n;*end++=L'\\';while(*dll)*end++=static_cast<unsigned char>(*dll++);*end=0;
  module=LoadLibraryExW(path,nullptr,LOAD_LIBRARY_SEARCH_DLL_LOAD_DIR|LOAD_LIBRARY_SEARCH_SYSTEM32);
  dll=kImportNames[i].dll;
 }
 if(!module&&!System_DLL(dll)){
  wchar_t path[32768];if(!Dependency_Path(dll,path))return FALSE;
  module=LoadLibraryExW(path,nullptr,LOAD_LIBRARY_SEARCH_DLL_LOAD_DIR|LOAD_LIBRARY_SEARCH_SYSTEM32);
 }
 if(!module)return FALSE;
 modules[i].Handle=module;return TRUE; // Keep the module alive while published slots exist.
}
BOOL CALLBACK Resolve_Slot(PINIT_ONCE,void* parameter,void**) {
 const auto i=static_cast<std::size_t>(reinterpret_cast<std::uintptr_t>(parameter));const auto& name=kImportNames[i];
 std::size_t moduleIndex=0;while(_stricmp(kImportNames[moduleIndex].dll,name.dll)!=0)++moduleIndex;
 if(!InitOnceExecuteOnce(&modules[moduleIndex].Once,Load_Module,reinterpret_cast<void*>(moduleIndex),nullptr))return FALSE;
 const auto target=GetProcAddress(modules[moduleIndex].Handle,name.ordinal?MAKEINTRESOURCEA(name.ordinal):name.name);
 if(!target)return FALSE;
 slots[i].Target=reinterpret_cast<void*>(target);return TRUE;
}
[[noreturn]] void Missing(Import id,DWORD error){
 const auto i=static_cast<std::size_t>(id);
 if(i<count){const auto& n=kImportNames[i];std::fprintf(stderr,"Engine import failed: %s/%s (ordinal %u), Windows error %lu\n",n.dll,n.name?n.name:"",unsigned(n.ordinal),error);}
 else std::fprintf(stderr,"Engine import failed: invalid import %zu, Windows error %lu\n",i,error);
 std::abort();
}
}
bool set_import_dependency_directory(const wchar_t* directory) noexcept {
 if(!directory){SetLastError(ERROR_INVALID_PARAMETER);return false;}
 const auto n=wcslen(directory);
 if(n<3||n>=32768||!((directory[1]==L':'&&(directory[2]==L'\\'||directory[2]==L'/'))||(directory[0]==L'\\'&&directory[1]==L'\\'))){SetLastError(ERROR_BAD_PATHNAME);return false;}
 AcquireSRWLockExclusive(&directory_lock);wcscpy_s(dependency_directory,directory);ReleaseSRWLockExclusive(&directory_lock);return true;
}
void** try_native_import_slot(Import id,unsigned long* error) noexcept {
 const DWORD incoming=GetLastError();const auto i=static_cast<std::size_t>(id);DWORD failure=ERROR_SUCCESS;
 if(i>=count)failure=ERROR_INVALID_PARAMETER;
 else if(InitOnceExecuteOnce(&slots[i].Once,Resolve_Slot,reinterpret_cast<void*>(i),nullptr)){if(error)*error=0;SetLastError(incoming);return &slots[i].Target;}
 else failure=GetLastError();
 if(error)*error=failure;SetLastError(failure);return nullptr;
}
void bind_host_import_slots(void*** map) noexcept {host_slots.store(map,std::memory_order_release);}
void resolve_imports() noexcept {
 // Resolve the Windows platform eagerly; optional middleware stays lazy.
 for(std::size_t i=0;i<count;++i)if(System_DLL(kImportNames[i].dll))import_slot(static_cast<Import>(i));
}
void** import_slot(Import id) noexcept {
 const auto i=static_cast<std::size_t>(id);
 if(i>=count)Missing(id,ERROR_INVALID_PARAMETER);
 if(auto** map=host_slots.load(std::memory_order_acquire)){if(!map[i])Missing(id,ERROR_PROC_NOT_FOUND);return map[i];}
 DWORD error=0;auto** slot=try_native_import_slot(id,&error);if(!slot)Missing(id,error);return slot;
}
}
