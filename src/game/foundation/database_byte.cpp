#include "database_byte.hpp"
#include "singleton_registry.hpp"
#include "game/leaf/leaf_lk/leaf_api_lk.hpp"
#include "game/statics/msvc_stl.hpp"
#include <cstdlib>
#include <stdexcept>
namespace foundation {
namespace {
void* table[]={reinterpret_cast<void*>(leaf::Release_Registered_Byte_LK),reinterpret_cast<void*>(Delete_Database_Byte_Holder)};
constinit Database_Byte_Holder holder{table,nullptr};
static_assert(sizeof(holder)==0x10);
}
Database_Byte_Holder& Database_Byte_Record() noexcept{return holder;}
void Restore_Database_Byte_Table() noexcept{holder.Table=table;}
std::int32_t Register_Database_Byte_Restore(){return std::atexit(Restore_Database_Byte_Table);}
void Shutdown_Database_Byte() noexcept{leaf::Release_Registered_Byte_LK(&holder);}
void* Database_Byte(){
 auto& registry=Singleton_Registry();
 // Register after the registry's exit so release can still unregister itself.
 static const bool registered=[]{if(std::atexit(Shutdown_Database_Byte))throw std::runtime_error("Database byte exit registration failed");return true;}();(void)registered;
 if(!holder.Instance){
  void* fresh=game_stl::Game_New(1);
  if(holder.Instance){game_stl::Game_Delete(fresh,1);return holder.Instance;}
  try{Append_Singleton_Registration(registry,&holder);}catch(...){game_stl::Game_Delete(fresh,1);throw;}
  if(holder.Instance){--registry.Last;game_stl::Game_Delete(fresh,1);return holder.Instance;}
  holder.Instance=fresh;
 }
 return holder.Instance;
}
void* Delete_Database_Byte_Holder(void* self,std::uint32_t flags){
 *static_cast<void***>(self)=table;
 if(flags&1)game_stl::Game_Delete(self,0x10);
 return self;
}
}
