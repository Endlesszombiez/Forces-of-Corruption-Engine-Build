#include "game/lua/script/target_wrapper.hpp"
#include "game/lua/script/lua_script.hpp"
#include "game/lua/script/user_value.hpp"
#include "game/lua/script/script_lifetime.hpp"
#include "game/lua/script/script_proxy.hpp"
#include "game/lua/script/game_interfaces.hpp"
#include "game/lua/cleanup.hpp"
#include "game/signals/runtime.hpp"
#include "game/signals/attachment.hpp"
#include "game/signals/generator.hpp"
#include "game/leaf/leaf_wi/leaf_api_wi.hpp"
#include "game/leaf/leaf_qj/leaf_api_qj.hpp"
#include "game/leaf/leaf_lg/leaf_api_lg.hpp"
#include "game/leaf/leaf_mi/leaf_api_mi.hpp"
#include "game/leaf/leaf_th/leaf_api_th.hpp"
#include "game/leaf/leaf_tt/leaf_api_tt.hpp"
#include "game/leaf/leaf_pu/leaf_api_pu.hpp"
#include "game/leaf/leaf_vr/leaf_api_vr.hpp"
#include "game/lua/lua_ag/leaf_api_lua_ag.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/render/multi_linked_list_member.hpp"
#include "core/hook.hpp"
#include <cstdlib>
#include <stdexcept>
namespace {
using namespace engine::lua;using Wrapper=luascript::AITargetLocationWrapper;
constinit Object_Wrapper_Cache* cache=nullptr;constinit bool constructing=false;
struct Type {std::uint64_t Unused;const void* Parent;};
std::uint64_t Hash(std::uint64_t a,std::uint64_t b){return (a^0xdeadbeefULL)+(b^0xdeadbeefULL);}
void Free(Object_Wrapper_Cache* p) noexcept{
 if(!p)return;if(p->Buckets)game_stl::Deallocate_Bytes(p->Buckets,static_cast<std::uint64_t>(p->Capacity-p->Buckets)*sizeof(Object_Wrapper_Bucket));
 if(p->Head){auto* n=p->Head->Next;while(n!=p->Head){auto* next=n->Next;game_stl::Game_Delete(n,0x28);n=next;}game_stl::Game_Delete(p->Head,0x28);}game_stl::Game_Delete(p,0x40);
}
void Erase(Object_Wrapper_Node* n) noexcept{
 auto& b=cache->Buckets[Hash(n->Object_Key,n->Script_Key)&cache->Mask];if(b.Last==n){if(b.First==n)b.First=b.Last=cache->Head;else b.Last=n->Prev;}else if(b.First==n)b.First=n->Next;
 --cache->Count;n->Prev->Next=n->Next;n->Next->Prev=n->Prev;game_stl::Game_Delete(n,0x28);
}
const void* Descriptor(void*){return Target_Wrapper_Type();}
std::uint32_t Save(void* p,void* script,void* out){return leaf::LuaScriptWrapper_Save(p,script,out);}
std::uint32_t Format(void* p,void* out){leaf::Copy_Target_Name_TH(p,out);return 0;}
luascript::LuaTable* PoolSafe(luascript::LuaUserVar*,luascript::LuaScriptClass*,luascript::LuaTable*){return static_cast<luascript::LuaTable*>(leaf::Return_False_TT());}
std::uintptr_t Distance(void* raw,std::uintptr_t script,std::uintptr_t input,std::uintptr_t){
 auto* self=static_cast<Wrapper*>(raw);auto* args=reinterpret_cast<luascript::LuaTable*>(input);
 if(!self->Target){leaf::Script_Error_VR(reinterpret_cast<void*>(script),"AITargetLocationWrapper::Get_Distance -- this object is already dead.");return 0;}
 const auto count=luascript::Param_Count(args);if(count!=1){leaf::Script_Error_VR(reinterpret_cast<void*>(script),"AITargetLocationWrapper::Get_Distance -- invalid number of parameters.  Expceted 1, got %d.",count);return 0;}
 float position[3];if(!leaf::Resolve_Wrapper_Position_PU(luascript::Param(args,0),position,nullptr)){leaf::Script_Error_VR(reinterpret_cast<void*>(script),"AITargetLocationWrapper::Get_Distance -- could not extract a position from parameter 1.");return 0;}
 auto* source=self->Target->Get_Position();const float x=source[0]-position[0],y=source[1]-position[1],z=source[2]-position[2];
 return reinterpret_cast<std::uintptr_t>(luascript::Return_Variable(self,luascript::New_Number(static_cast<double>(foundation::Square_Root((x*x+y*y)+z*z)))));
}
struct Complete_Table {User_Method_Table Base;void*(*Identity)(void*);};
const auto& Table(){static const Complete_Table table=[] {auto t=User_Table();t.Delete=Delete_Target_Wrapper;t.Descriptor=Descriptor;t.Equal=Target_Wrapper_Equals;t.Format=Format;t.B=Save;t.C=leaf::AITargetLocationWrapper_Load_MI;t.PoolSafe=PoolSafe;return Complete_Table{t,+[](void* p){return p;}};}();return table;}
void* Delete_Listener(void* p,std::uint32_t f){return Delete_Target_Wrapper(static_cast<char*>(p)-0x28,f);}
void Receive(void* p,void* generator,std::int32_t,void*){Invalidate_Target_Wrapper(p,generator);}
std::uint8_t Persist(void* p){return static_cast<std::uint8_t*>(p)[0x20];}
struct Listener {void*(*Delete)(void*,std::uint32_t);void(*Signal)(void*,void*,std::int32_t,void*);std::uint8_t(*Persist)(void*);};
const Listener listener{Delete_Listener,Receive,Persist};
void Install(Wrapper* p){*reinterpret_cast<const User_Method_Table**>(p)=&Table().Base;p->Secondary_VTable=const_cast<Listener*>(&listener);}
}
engine::lua::Object_Wrapper_Cache& engine::lua::Target_Wrapper_Cache(){
 if(cache)return *cache;if(constructing)throw std::logic_error("Recursive object wrapper cache initialization");constructing=true;Object_Wrapper_Cache* pending=nullptr;
 try{pending=static_cast<Object_Wrapper_Cache*>(game_stl::Game_New(0x40));*pending={};pending->Head=static_cast<Object_Wrapper_Node*>(game_stl::Game_New(0x28));pending->Head->Next=pending->Head->Prev=pending->Head;pending->Mask=7;pending->BucketCount=8;pending->MaximumLoad=1;
  pending->Buckets=static_cast<Object_Wrapper_Bucket*>(game_stl::Allocate_Bytes(8*sizeof(Object_Wrapper_Bucket)));pending->End=pending->Capacity=pending->Buckets+8;for(unsigned i=0;i<8;++i)pending->Buckets[i]={pending->Head,pending->Head};
  if(std::atexit(Destroy_Target_Wrapper_Cache))throw std::runtime_error("Object wrapper cache exit registration failed");cache=pending;constructing=false;return *cache;
 }catch(...){Free(pending);constructing=false;throw;}
}
engine::lua::Object_Wrapper_Cache* engine::lua::Peek_Target_Wrapper_Cache() noexcept{return cache;}
void engine::lua::Destroy_Target_Wrapper_Cache() noexcept{auto* old=cache;cache=nullptr;Free(old);}
void engine::lua::Remove_Target_Wrapper_Token(void* p) noexcept{
 auto* w=static_cast<Wrapper*>(p);if(!w->Script || !cache)return;const auto first=reinterpret_cast<std::uint64_t>(w->Target),second=reinterpret_cast<std::uint64_t>(w->Script);auto& b=cache->Buckets[Hash(first,second)&cache->Mask];auto* n=b.Last;if(n==cache->Head)return;
 for(;;){if(n->Object_Key<=first){if(n->Object_Key!=first)return;if(n->Script_Key<=second){if(n->Script_Key!=second)return;break;}}if(n==b.First)return;n=n->Prev;}if(n->Value!=w)return;Erase(n);w->Script=nullptr;
}
const void* engine::lua::Target_Wrapper_Type() noexcept{static const Type type{0,User_Type()};return &type;}
bool engine::lua::Target_Wrapper_Equals(void* a,void* b){auto* other=static_cast<luascript::LuaVar*>(b);if(!other||!luascript::Is_Kind_Of(other,0x140a44280))return false;other->AddRef();return With_Reference(other,[&]{return static_cast<Wrapper*>(a)->Target==static_cast<Wrapper*>(b)->Target;});}
void* engine::lua::New_Target_Wrapper(std::uint32_t type){auto* p=static_cast<Wrapper*>(game_stl::Game_New(0x50));bool ready=false;
 try{leaf::Construct_Lua_User_WI(p,0,1);ready=true;Install(p);p->Links=nullptr;p->Target=nullptr;p->Script=nullptr;p->Factory_Flag=1;
 Bind_Adjusted_Script_Member(p,"Get_Game_Object",reinterpret_cast<User_Call>(&leaf::AITargetLocationWrapper_Get_Game_Object),0);
 Bind_Adjusted_Script_Member(p,"Is_Valid",reinterpret_cast<User_Call>(&leaf::StoryEventWrapper_Is_Valid),0);Bind_Adjusted_Script_Member(p,"Get_Distance",Distance,0);
 p->Pool_Index=static_cast<std::int32_t>(type);return p;
 }catch(...){if(ready)Delete_Target_Wrapper(p,1);else game_stl::Game_Delete(p,0x50);throw;}
}
void* engine::lua::Delete_Target_Wrapper(void* p,std::uint32_t flags){auto* w=static_cast<Wrapper*>(p);Install(w);Remove_Target_Wrapper_Token(w);if(w->Target)reinterpret_cast<RefCountClass*>(w->Target)->Release();Install_Script_Proxy_Listener_Base(&w->Secondary_VTable);reinterpret_cast<MultiLinkedListMember*>(&w->Secondary_VTable)->Unlink_All();Destroy_User_Base(w);if(flags&1)game_stl::Game_Delete(w,0x50);return p;}
std::uintptr_t engine::lua::Invalidate_Target_Wrapper(void* p,void* generator){auto* w=reinterpret_cast<Wrapper*>(static_cast<char*>(p)-0x28);if(generator)engine::signals::Detach_Listener(generator,0x10,p);Remove_Target_Wrapper_Token(w);std::uintptr_t result=0;if(w->Target){result=reinterpret_cast<RefCountClass*>(w->Target)->Release();w->Target=nullptr;}return result;}
void* engine::lua::Wrap_Target(void* target,void* script,std::uint8_t flag){
 struct Pending {Wrapper* Value;Object_Wrapper_Node* Node;Object_Wrapper_Cache* Cache;} pending{};
 return With_Cleanup(&pending,+[](void* raw) noexcept {auto* s=static_cast<Pending*>(raw);if(s->Value)Delete_Target_Wrapper(s->Value,1);if(s->Node&&cache==s->Cache)Erase(s->Node);},[&]()->void* {
 if(script){struct Key{void* Target;void* Script;void* Value;} key{target,script,nullptr};struct Result{Object_Wrapper_Node* Node;bool Inserted;} result;pending.Cache=&Target_Wrapper_Cache();leaf::Insert_Pair_Auto_Growth_QJ(pending.Cache,&result,&key);if(!result.Inserted){auto* w=static_cast<Wrapper*>(result.Node->Value);w->Factory_Flag=flag;return w;}pending.Node=result.Node;}
 auto* w=static_cast<Wrapper*>(New_Target_Wrapper(0x810));pending.Value=w;w->Target=static_cast<game::AITargetLocationClass*>(target);if(target)reinterpret_cast<RefCountClass*>(target)->AddRef();
 if(w->Target&&w->Target->Get_Target_Object()){auto* source=w->Target->Get_Target_Object();void* generator=source?static_cast<void*>(reinterpret_cast<char*>(source)+0x38):nullptr;(void)engine::signals::Get_Dispatcher();if(generator)engine::signals::Attach_Registered_Listener(generator,0x10,&w->Secondary_VTable);}
 if(pending.Node){pending.Node->Value=w;w->Script=static_cast<luascript::LuaScriptClass*>(script);}w->Factory_Flag=flag;pending.Value=nullptr;pending.Node=nullptr;return w;
 });
}
REIMPL_REPLACE(0x14060e3f0,Distance);
