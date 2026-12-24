#pragma once
#include <cstdint>
#include <cstddef>
namespace engine::simulation {
struct Auto_Resolve_Runtime {void* Resolver;std::uintptr_t Name,Notify,Other,Selection;};
static_assert(sizeof(Auto_Resolve_Runtime)==0x28 && offsetof(Auto_Resolve_Runtime,Notify)==0x10 && offsetof(Auto_Resolve_Runtime,Selection)==0x20);
inline Auto_Resolve_Runtime& Auto_Resolve_State() noexcept {static constinit Auto_Resolve_Runtime state{};return state;}
template<class T,std::size_t Offset>T* Auto_Resolve_Field() noexcept {static_assert(Offset<0x28);return reinterpret_cast<T*>(reinterpret_cast<unsigned char*>(&Auto_Resolve_State())+Offset);}
void Install_Auto_Resolve_Table(void*,bool base=false);
void* New_Auto_Resolve();
void* Delete_Auto_Resolve(void*,unsigned);
void* Delete_Auto_Resolve_Base(void*,unsigned);
void Install_Auto_Resolve(std::uintptr_t,std::uintptr_t,std::uintptr_t,std::uintptr_t);
void Install_Default_Auto_Resolve();
void Shutdown_Auto_Resolve();
}
