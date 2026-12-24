#include "scoring_manager.hpp"
#include "game/lua/script/callback_names.hpp"
namespace leaf_f {void Log_Masked_Formatted(std::uint32_t,const char*,...);}
#include "game/ai/data_manager.hpp"
#include "game/foundation/singleton_registry.hpp"
#include "game/foundation/signal_listener.hpp"
#include "game/foundation/string_case.hpp"
#include "game/config/game_constants.hpp"
#include "game/modes/manager.hpp"
#include "game/signals/runtime.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_zq/leaf_api_zq.hpp"
#include "game/leaf/leaf_zm/leaf_api_zm.hpp"
#include "game/leaf/leaf_xb/leaf_api_xb.hpp"
#include "game/leaf/leaf_xc/leaf_api_xc.hpp"
#include "game/leaf/leaf_yw/leaf_api_yw.hpp"
#include "game/leaf/leaf_yv/leaf_api_yv.hpp"
#include "game/leaf/leaf_yq/leaf_api_yq.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_qq/leaf_api_qq.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/lua/script/lua_script.hpp"
#include "game/lua/script/target_recovery.hpp"
#include <cstdlib>
#include <cstring>
#include <exception>
#include <stdexcept>
namespace engine::ai {
namespace {
using Delete=void*(*)(void*,std::uint32_t);
struct Table{Delete Destroy;void(*Signal)(void*,void*,std::uint32_t,void*);bool(*True)(void*);};
bool True(void*){return true;}
void Ignore_Signal(void*,void*,std::uint32_t,void*){}
const Table retiring_table{Delete_Scoring_Manager,Ignore_Signal,True};
const Table table{Delete_Scoring_Manager,leaf::Receive_Scoring_Signal_ZQ,True};
struct Holder_Table{void(*Release)(void*);Delete Destroy;};
struct Holder{const Holder_Table* Table;void* Instance;};
void Release_Holder(void*);void* Delete_Holder(void*,std::uint32_t);
const Holder_Table holder_table{Release_Holder,Delete_Holder};
constinit Holder holder{&holder_table,nullptr};bool registered=false,constructing=false,shutting=false;void* retiring=nullptr;
void Finish(void*,bool);
struct Operation{
 void* Self;Operation* Previous;bool Pending=false,Free=false,Destroying=false;
 static thread_local Operation* Active;
 explicit Operation(void* p,bool destroying=false):Self(p),Previous(Active),Destroying(destroying){Active=this;}
 ~Operation()noexcept(false){Active=Previous;if(Destroying){if(Free)game_stl::Game_Delete(Self,0x20);if(Self==retiring)retiring=nullptr;}else if(Pending){if(std::uncaught_exceptions()){try{Finish(Self,Free);}catch(...){}}else Finish(Self,Free);}}
};
thread_local Operation* Operation::Active=nullptr;
bool Retiring(void* p){for(auto* f=Operation::Active;f;f=f->Previous)if(f->Self==p&&(f->Pending||f->Destroying))return true;return false;}
void Ref(void* p,unsigned slot){if(p)(*static_cast<std::uint32_t(***)(void*)>(p))[slot](p);}
void Finish(void* p,bool remove){
 Operation* outer=nullptr;for(auto* f=Operation::Active;f;f=f->Previous)if(f->Self==p)outer=f;
 if(outer){outer->Pending=true;outer->Free|=remove;return;}
 Operation dying(p,true);dying.Free=remove;auto* m=static_cast<Scoring_Manager*>(p);void* script=m->Script;m->Script=nullptr;m->Table=const_cast<Table*>(&retiring_table);std::exception_ptr error;
 try{Ref(script,1);}catch(...){error=std::current_exception();}
 try{reinterpret_cast<MultiLinkedListMember*>(p)->Unlink_All();}catch(...){if(!error)error=std::current_exception();}
 SignalListenerClass base;m->Table=*reinterpret_cast<void**>(&base);
 if(error)std::rethrow_exception(error);
}
void Release_Holder(void* p){auto* h=static_cast<Holder*>(p);void* value=h->Instance;h->Instance=nullptr;if(!value)return;
 foundation::Remove_Singleton_Holder(h);retiring=value;bool prior=shutting;shutting=true;try{Delete_Scoring_Manager(value,1);shutting=prior;}catch(...){shutting=prior;throw;}}
void* Delete_Holder(void* p,std::uint32_t flags){static_cast<Holder*>(p)->Table=&holder_table;if(flags&1)game_stl::Game_Delete(p,0x10);return p;}
void Cache_Name(Scoring_Manager* m){if(!m->Script)return;auto* name=reinterpret_cast<game_stl::String*>(static_cast<char*>(m->Script)+0x88);if(name->Size)leaf::Cache_File_Timestamp_QQ(Get_Data_Manager(),name);}
}
void* Construct_Scoring_Manager(void* p){auto* m=static_cast<Scoring_Manager*>(p);m->Table=const_cast<Table*>(&table);m->Chain=nullptr;m->Script=nullptr;m->Loaded=m->SuppressReset=0;return p;}
void* Delete_Scoring_Manager_Impl(void* p,std::uint32_t flags){if(p){if(holder.Instance==p){holder.Instance=nullptr;foundation::Remove_Singleton_Holder(&holder);retiring=p;}Finish(p,(flags&1)!=0);}return p;}
void* Get_Scoring_Manager(){if(shutting||constructing||retiring)throw std::logic_error("Reentrant scoring singleton lifetime");if(holder.Instance)return holder.Instance;
 foundation::Singleton_Registry();if(!registered){if(std::atexit(Destroy_Scoring_Manager))throw std::runtime_error("Scoring exit registration failed");registered=true;}
 constructing=true;void* raw=nullptr;try{raw=game_stl::Game_New(0x20);Construct_Scoring_Manager(raw);foundation::Append_Singleton_Holder(&holder);holder.Instance=raw;constructing=false;return raw;}
 catch(...){if(raw)Delete_Scoring_Manager(raw,1);constructing=false;throw;}
}
void* Peek_Scoring_Manager()noexcept{return holder.Instance;}void* Scoring_Holder()noexcept{return &holder;}
void* Restore_Scoring_Holder()noexcept{holder.Table=&holder_table;return const_cast<Holder_Table*>(&holder_table);}
void Destroy_Scoring_Manager(){Release_Holder(&holder);}
void Drop_Scoring_Script_Impl(void* p){if(!p||Retiring(p))return;Operation operation(p);auto* m=static_cast<Scoring_Manager*>(p);void* script=m->Script;m->Script=nullptr;if(!script)return;
 std::exception_ptr error;try{leaf::Shutdown_Script_YQ(script);}catch(...){error=std::current_exception();}try{Ref(script,1);}catch(...){if(!error)error=std::current_exception();}if(error)std::rethrow_exception(error);
}
bool Attach_Scoring_Script_Impl(void* p,const char* name,std::uint8_t fresh,std::uint8_t discard){
 if(!p||!name||Retiring(p))return false;Operation operation(p);auto* m=static_cast<Scoring_Manager*>(p);
 leaf_f::Log_Masked_Formatted(8,"TheGameScoringManagerClass::Attach_Lua_Script -- name: %s\n",name);
 struct Resources{game_stl::String Text{};void* Acquired=nullptr;void* Held=nullptr;void* Callback=nullptr;} r;r.Text.Capacity=15;
 return engine::lua::With_Cleanup(&r,+[](void* ptr)noexcept{auto& r=*static_cast<Resources*>(ptr);Ref(r.Callback,1);Ref(r.Held,1);Ref(r.Acquired,1);game_stl::Tidy(&r.Text);},[&]{
  leaf::Assign_String_TA(&r.Text,name,std::strlen(name));void* script=nullptr;
  if(fresh)script=leaf::Allocate_Named_Lua_Script_ZM(&r.Text);else {leaf::Acquire_Pooled_Lua_Script_ZM(&r.Acquired,&r.Text,discard);script=r.Acquired;}
  if(Retiring(p))return false;
  if(m->Script!=script){Ref(script,0);void* old=m->Script;m->Script=script;Ref(old,1);}
  if(!script||Retiring(p))return false;Ref(script,0);r.Held=script;
  auto* state=*reinterpret_cast<lua50::lua_State**>(static_cast<char*>(script)+0x58);if(!state)return false;
  engine::lua::With_Target_Recovery(state,[&]{
   leaf::Register_Script_Builtins_XB(script);leaf::Register_Game_Lua_Commands_XC(script);
   if(!fresh&&!Retiring(p)){
    if(*reinterpret_cast<std::uint8_t*>(static_cast<char*>(script)+0x122))leaf::Invoke_Named_Callback_YW(script,&r.Callback,engine::lua::callback_names::Base_Definitions,nullptr,0);
    if(!Retiring(p))leaf::Create_Script_Thread_YV(script,"main",nullptr,0);
   }
  });
  return !Retiring(p);
 });
}
std::uint8_t Initialize_Scoring_Script_Impl(void* p){if(!p||Retiring(p))return 0;Operation operation(p);auto* m=static_cast<Scoring_Manager*>(p);auto* name=engine::config::Game_Constants_Field<game_stl::String,0x300>();if(!name->Size){m->Loaded=1;return 1;}
 auto result=Attach_Scoring_Script(p,name->c_str(),0,0);if(Retiring(p))return 0;Cache_Name(m);if(result){leaf::Attach_Signal_If_Present_QP(engine::signals::Get_Dispatcher(),engine::modes::Manager_Field<void,0x0>(),p,0x23);leaf::Attach_Signal_If_Present_QP(engine::signals::Get_Dispatcher(),engine::modes::Manager_Field<void,0x0>(),p,0x24);}m->Loaded=1;return result?1:0;
}
bool Reset_Scoring_Script_Impl(void* p){if(!p||Retiring(p))return false;Operation operation(p);auto* m=static_cast<Scoring_Manager*>(p);if(m->SuppressReset)return false;
 leaf_f::Log_Masked_Formatted(8,"TheGameScoringManagerClass::Player_List_Reset -- \n");Drop_Scoring_Script(p);if(Retiring(p))return false;auto* name=engine::config::Game_Constants_Field<game_stl::String,0x300>();return name->Size?Attach_Scoring_Script(p,name->c_str(),0,1):false;
}
void Reload_Scoring_Script_Impl(void* p,void* names){if(!p||!names||Retiring(p))return;Operation operation(p);auto* m=static_cast<Scoring_Manager*>(p);auto& files=*static_cast<game_stl::Vector<game_stl::String>*>(names);
 if(!m->Script)return;auto* current=reinterpret_cast<game_stl::String*>(static_cast<char*>(m->Script)+0x88);
 for(auto* name=files.First;name!=files.Last;++name){if(foundation::Compare_Case_Insensitive(name->c_str(),current->c_str()))continue;leaf_f::Log_Masked_Formatted(8,"TheGameScoringManagerClass::Reload_Script -- \n");Drop_Scoring_Script(p);if(Retiring(p))return;auto* global=engine::config::Game_Constants_Field<game_stl::String,0x300>();if(global->Size){Attach_Scoring_Script(p,global->c_str(),0,1);if(!Retiring(p))Cache_Name(m);}return;}
}
bool Scoring_Retiring(void* p)noexcept{return Retiring(p);}
lua50::lua_State* Scoring_Script_State(void* p) noexcept {
 if(!p || Retiring(p))return nullptr;
 auto* script=static_cast<Scoring_Manager*>(p)->Script;
 return script?*reinterpret_cast<lua50::lua_State**>(static_cast<char*>(script)+0x58):nullptr;
}
std::uint32_t Run_Scoring_Operation(void* p,std::uint32_t(*call)(void*),void* context,bool protect_initial_state){
 if(!p||Retiring(p))return 0;
 return engine::lua::With_User_Invocation(nullptr,[&]{Operation operation(p);std::uint32_t result=0;auto* state=Scoring_Script_State(p);
  if(state&&protect_initial_state)engine::lua::With_Target_Recovery(state,[&]{result=call(context);});else result=call(context);return result;
 });
}
void* Delete_Scoring_Manager(void* p,std::uint32_t f){return engine::lua::With_User_Invocation(nullptr,[&]{return Delete_Scoring_Manager_Impl(p,f);});}
void Drop_Scoring_Script(void* p){engine::lua::With_User_Invocation(nullptr,[&]{Drop_Scoring_Script_Impl(p);});}
bool Attach_Scoring_Script(void* p,const char* n,std::uint8_t f,std::uint8_t d){return engine::lua::With_User_Invocation(nullptr,[&]{return Attach_Scoring_Script_Impl(p,n,f,d);});}
std::uint8_t Initialize_Scoring_Script(void* p){return engine::lua::With_User_Invocation(nullptr,[&]{return Initialize_Scoring_Script_Impl(p);});}
bool Reset_Scoring_Script(void* p){return engine::lua::With_User_Invocation(nullptr,[&]{return Reset_Scoring_Script_Impl(p);});}
void Reload_Scoring_Script(void* p,void* n){engine::lua::With_User_Invocation(nullptr,[&]{Reload_Scoring_Script_Impl(p,n);});}

}
