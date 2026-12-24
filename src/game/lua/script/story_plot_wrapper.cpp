#include "story_plot_wrapper.hpp"
#include "game/lua/script/lua_script.hpp"
#include "game/lua/script/user_value.hpp"
#include "game/lua/script/script_lifetime.hpp"
#include "game/lua/script/script_proxy.hpp"
#include "game/render/multi_linked_list_member.hpp"
#include "game/leaf/leaf_wi/leaf_api_wi.hpp"
#include "game/leaf/leaf_lo/leaf_api_lo.hpp"
#include "game/leaf/leaf_tt/leaf_api_tt.hpp"
#include "game/leaf/leaf_io/leaf_api_io.hpp"
#include "game/leaf/leaf_sc/leaf_api_sc.hpp"
#include "game/lua/lua_ag/leaf_api_lua_ag.hpp"
namespace {
using namespace engine::lua;
struct Wrapper : luascript::LuaUserVar {void* Listener;void* Links;void* Plot;void* Script;};
static_assert(sizeof(Wrapper)==0x48 && offsetof(Wrapper,Listener)==0x28 && offsetof(Wrapper,Plot)==0x38 && offsetof(Wrapper,Script)==0x40);
struct Type {std::uint64_t Unused;const void* Parent;};
const void* Descriptor(void*){return Story_Plot_Wrapper_Type();}
std::uint32_t Save(void* p,void* script,void* out){return leaf::StoryPlotWrapper_Save(p,script,out);}
luascript::LuaTable* PoolSafe(luascript::LuaUserVar*,luascript::LuaScriptClass*,luascript::LuaTable*){return static_cast<luascript::LuaTable*>(leaf::Return_False_TT());}
const auto& Table(){static const auto table=[] {auto t=User_Table();t.Delete=Delete_Story_Plot_Value;t.Descriptor=Descriptor;t.B=Save;t.C=leaf::StoryPlotWrapper_Load;t.PoolSafe=PoolSafe;return t;}();return table;}
void* Delete_Listener(void* p,std::uint32_t flags){return Delete_Story_Plot_Value(static_cast<char*>(p)-0x28,flags);}
void Invalidate(void* p,void*,std::int32_t,void*){leaf::Clear_Record_Pointer_SC(p);}
std::uint8_t Persistent(void*){return 1;}
struct Listener_Table {void*(*Delete)(void*,std::uint32_t);void(*Receive)(void*,void*,std::int32_t,void*);std::uint8_t(*Persist)(void*);};
const Listener_Table listener{Delete_Listener,Invalidate,Persistent};
void Install(Wrapper* p){*reinterpret_cast<const User_Method_Table**>(p)=&Table();p->Listener=const_cast<Listener_Table*>(&listener);}
std::uintptr_t Activate(void* p,std::uintptr_t,std::uintptr_t,std::uintptr_t){return Set_Holder_Flag_660_True(p);}
std::uintptr_t Suspend(void* p,std::uintptr_t,std::uintptr_t,std::uintptr_t){return Set_Holder_Flag_660_False(p);}
}
const void* engine::lua::Story_Plot_Wrapper_Type() noexcept {static const Type type{0,User_Type()};return &type;}
void* engine::lua::Construct_Story_Plot_Value(void* raw){
    leaf::Construct_Lua_User_WI(raw,0,1);auto* p=static_cast<Wrapper*>(raw);Install(p);p->Links=nullptr;p->Plot=nullptr;p->Script=nullptr;
    try {
        Bind_Adjusted_Script_Member(p,"Is_Valid",reinterpret_cast<User_Call>(&leaf::StoryEventWrapper_Is_Valid),0);
        Bind_Adjusted_Script_Member(p,"Get_Event",reinterpret_cast<User_Call>(&leaf::StoryPlotWrapper_Get_Event),0);
        Bind_Adjusted_Script_Member(p,"Activate",Activate,0);Bind_Adjusted_Script_Member(p,"Suspend",Suspend,0);
        Bind_Adjusted_Script_Member(p,"Reset",reinterpret_cast<User_Call>(&leaf::StoryPlotWrapper_Reset),0);
        return p;
    }catch(...){Delete_Story_Plot_Value(p,0);throw;}
}
void* engine::lua::New_Story_Plot_Value(void* plot,void* script){
    if(!plot||!script)return nullptr;
    auto* p=static_cast<Wrapper*>(game_stl::Game_New(0x48));
    try{Construct_Story_Plot_Value(p);p->Pool_Index=0x821;p->Plot=plot;p->Script=script;return p;}
    catch(...){game_stl::Game_Delete(p,0x48);throw;}
}
void* engine::lua::Delete_Story_Plot_Value(void* raw,std::uint32_t flags){
    auto* p=static_cast<Wrapper*>(raw);Install(p);Install_Script_Proxy_Listener_Base(&p->Listener);
    reinterpret_cast<MultiLinkedListMember*>(&p->Listener)->Unlink_All();Destroy_User_Base(p);
    if(flags&1)game_stl::Game_Delete(p,0x48);return p;
}
