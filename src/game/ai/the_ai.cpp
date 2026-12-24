#include "the_ai.hpp"
#include "game/foundation/memory.hpp"
#include "game/foundation/singleton_registry.hpp"
#include "game/leaf/leaf_mg/leaf_api_mg.hpp"
#include <cstdlib>
#include <stdexcept>
// Existing recovered query; keep its single field-reading implementation.
namespace leaf_ei {std::uint32_t Gated_Table_Byte(const void*,std::int32_t);}
namespace engine::ai {
namespace {
const The_AI_Delete object_table[]{Delete_The_AI};
const The_AI_Holder_Table holder_table{leaf::Steam_Singleton_Clear_MG,Delete_The_AI_Holder};
constinit The_AI_Holder holder{&holder_table,nullptr};
bool exit_registered=false,holder_exit_registered=false;
}
const The_AI_Delete* The_AI_Table() noexcept{return object_table;}
void* Delete_The_AI(void* p,std::uint32_t flags){
 static_cast<The_AI_State*>(p)->Table=object_table;
 if(flags&1)foundation::Deallocate_Sized(p,0x10);return p;
}
void* Delete_The_AI_Holder(void* p,std::uint32_t flags){
 static_cast<The_AI_Holder*>(p)->Table=&holder_table;
 if(flags&1)foundation::Deallocate_Sized(p,0x10);return p;
}
The_AI_Holder& Shared_The_AI_Holder() noexcept{return holder;}
The_AI_State* Peek_The_AI() noexcept{return holder.Instance;}
void Reset_The_AI_Holder() noexcept{holder.Table=&holder_table;}
void Destroy_The_AI(){holder_table.Release(&holder);}
std::int32_t Register_The_AI_Exit(){if(exit_registered)return 0;const auto result=std::atexit(Destroy_The_AI);if(!result)exit_registered=true;return result;}
std::int32_t Register_The_AI_Holder_Exit(){if(holder_exit_registered)return 0;const auto result=std::atexit(Reset_The_AI_Holder);if(!result)holder_exit_registered=true;return result;}
The_AI_State* Get_The_AI(){
 if(holder.Instance)return holder.Instance;
 foundation::Singleton_Registry();
 if(Register_The_AI_Holder_Exit() || Register_The_AI_Exit())throw std::runtime_error("Cannot register TheAIClass cleanup");
 void* p=foundation::Allocate(0x10);
 try{Construct_The_AI(p);}catch(...){foundation::Deallocate_Sized(p,0x10);throw;}
 holder.Instance=static_cast<The_AI_State*>(p);
 try{foundation::Append_Singleton_Holder(&holder);}catch(...){Delete_The_AI(p,1);holder.Instance=nullptr;throw;}
 return holder.Instance;
}
std::uint32_t The_AI_Mode_Enabled(const void* p,std::int32_t mode){return leaf_ei::Gated_Table_Byte(p,mode);}
}
