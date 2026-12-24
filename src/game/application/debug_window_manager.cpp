#include "debug_window_manager.hpp"
#include "game/foundation/memory.hpp"
#include "game/foundation/singleton_registry.hpp"
#include "game/leaf/leaf_qq/leaf_api_qq.hpp"
#include "game/leaf/leaf_rd/leaf_api_rd.hpp"
#include <cstdlib>
#include <stdexcept>
namespace engine::application {
namespace {
using Delete=void*(*)(void*,std::uint32_t);
Delete manager_table[]={leaf::DebugWindowManager_Delete_RD};
struct Holder_Table{void(*Release)(void*);Delete Destroy;};
struct Holder{const Holder_Table* Table;void* Instance;};
void Release(void*);
const Holder_Table holder_table{Release,Delete_Debug_Window_Holder};
constinit Holder holder{&holder_table,nullptr};
constinit Diagnostic_Command command=nullptr;
bool exit_registered=false;
void Release(void* p){auto* h=static_cast<Holder*>(p);if(!h->Instance)return;
 foundation::Remove_Singleton_Holder(h);leaf::DebugWindowManager_Delete_RD(h->Instance,1);h->Instance=nullptr;
}
}
void Install_Debug_Manager_Table(void* p) noexcept{*static_cast<void**>(p)=manager_table;}
void* Get_Debug_Window_Manager(){if(holder.Instance)return holder.Instance;
 foundation::Singleton_Registry();
 if(!exit_registered){if(std::atexit(Destroy_Debug_Window_Manager))throw std::runtime_error("Debug manager exit registration failed");exit_registered=true;}
 auto* p=foundation::Allocate(0x40);leaf::Construct_Debug_Manager_QQ(p);
 holder.Instance=p;
 try{foundation::Append_Singleton_Holder(&holder);}catch(...){holder.Instance=nullptr;leaf::DebugWindowManager_Delete_RD(p,1);throw;}
 return p;
}
void* Peek_Debug_Window_Manager() noexcept{return holder.Instance;}
void Destroy_Debug_Window_Manager(){Release(&holder);}
void* Debug_Window_Holder() noexcept{return &holder;}
void* Delete_Debug_Window_Holder(void* p,std::uint32_t flags){static_cast<Holder*>(p)->Table=&holder_table;if(flags&1)foundation::Deallocate_Sized(p,0x10);return p;}
void Reset_Debug_Window_Holder() noexcept{holder.Table=&holder_table;}
int Initialize_Debug_Window_Holder(){return std::atexit(Reset_Debug_Window_Holder);}
Diagnostic_Command Debug_Command() noexcept{return command;}
void Set_Debug_Command(std::uint64_t value) noexcept{command=reinterpret_cast<Diagnostic_Command>(value);}
}
