#include "game/localization/database.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_tx/leaf_api_tx.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include <initializer_list>
#include "event_mutators.hpp"
#include "game/lua/cleanup.hpp"
#include "game/lua/script/lua_script.hpp"
#include "game/leaf/leaf_vr/leaf_api_vr.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_td/leaf_api_td.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_kq/leaf_api_kq.hpp"
#include <emmintrin.h>
namespace engine::story {
namespace {
using namespace luascript;
using Names=game_stl::Vector<game_stl::String>;
struct Wrapper:LuaUserVar {void* Listener;void* Links;void* Event;void* Script;};
static_assert(offsetof(Wrapper,Event)==0x38);
struct References {LuaVar* Object=nullptr;LuaVar* Type=nullptr;LuaVar* Text=nullptr;LuaVar* Number=nullptr;};
void Release_References(void* p) noexcept{auto* r=static_cast<References*>(p);for(auto** v:{&r->Number,&r->Text,&r->Type,&r->Object})if(auto* value=*v){*v=nullptr;Release(value);}}
LuaVar* Retain(LuaVar* p,std::uintptr_t type){if(!p||!Is_Kind_Of(p,type))return nullptr;Add_Ref(p);return p;}
void Destroy_Names(void* p) noexcept{auto* v=static_cast<Names*>(p);for(auto* s=v->First;s!=v->Last;++s)game_stl::Tidy(s);game_stl::Free_Storage(v);}
void Append(Names* v,const game_stl::String* s){
 if(v->Last==v->End)leaf::Insert_String_Copy_Reallocate_TD(v,v->Last,s);
 else{leaf::Construct_String_At_KQ(v,v->Last,s);++v->Last;}
}
std::int32_t Index(LuaVar* p){return _mm_cvttsd_si32(_mm_set_sd(static_cast<LuaNumber*>(p)->Value+0.5));}
}
void Collect_Parameter_Names(void** first,void** last,void* output){
 auto* names=static_cast<Names*>(output);
 for(;first!=last;++first){References r;
  engine::lua::With_Cleanup(&r,Release_References,[&]{
   auto* v=static_cast<LuaVar*>(*first);r.Object=Retain(v,0x140a43b18);r.Type=Retain(v,0x140a44270);r.Text=Retain(v,0x140a157d0);r.Number=Retain(v,0x140a157c0);
   if(r.Object){auto* object=*reinterpret_cast<void**>(reinterpret_cast<char*>(r.Object)+0x60);if(!object)return;
    auto* type=leaf::GameObject_Get_Effective_Type_OV(object);Append(names,reinterpret_cast<game_stl::String*>(static_cast<char*>(type)+0xf8));}
   else if(r.Type){auto* type=*reinterpret_cast<void**>(reinterpret_cast<char*>(r.Type)+0x28);if(type)Append(names,reinterpret_cast<game_stl::String*>(static_cast<char*>(type)+0xf8));}
   else if(r.Text)Append(names,&static_cast<LuaString*>(r.Text)->Value);
   else if(r.Number){game_stl::String text;game_stl::Construct_Empty(&text);
    engine::lua::With_Cleanup(&text,engine::lua::Tidy_String,[&]{leaf::Format_String_UA(&text,"%d",Index(r.Number));Append(names,&text);});}
  });
 }
}
std::uintptr_t Set_Event_Parameter(void* self,void* script,void* arguments){
 auto* wrapper=static_cast<Wrapper*>(self);if(!wrapper->Event)return 0;
 auto* args=static_cast<LuaTable*>(arguments);const auto count=Param_Count(args);
 if(count<2){leaf::Script_Error_VR(script,"StoryEventWrapper::Set_Event_Parameter -- invalid number of parameters.  Expected 2, got %d.",count);return 0;}
 auto* number=Retain(Param(args,0),0x140a157c0);
 if(!number){leaf::Script_Error_VR(script,"StoryEventWrapper::Set_Event_Parameter -- invalid type for parameter 1. Expected number.");return 0;}
 return engine::lua::With_Reference(number,[&]()->std::uintptr_t{const auto index=Index(number);Names names{};
  return engine::lua::With_Cleanup(&names,Destroy_Names,[&]()->std::uintptr_t{
   Collect_Parameter_Names(reinterpret_cast<void**>(args->Value.First+1),reinterpret_cast<void**>(args->Value.Last),&names);
   if(!wrapper->Event)return 0;
   auto fn=(*static_cast<void(***)(void*,std::int32_t,void*)>(wrapper->Event))[2];fn(wrapper->Event,index,&names);return 0;
  });
 });
}
std::uintptr_t Set_Reward_Parameter(void* self,void* script,void* arguments){
 auto* wrapper=static_cast<Wrapper*>(self);if(!wrapper->Event)return 0;
 auto* args=static_cast<LuaTable*>(arguments);const auto count=Param_Count(args);
 if(count!=2){leaf::Script_Error_VR(script,"StoryEventWrapper::Set_Reward_Parameter -- invalid number of parameters.  Expected 2, got %d.",count);return 0;}
 auto* number=Retain(Param(args,0),0x140a157c0);
 if(!number){leaf::Script_Error_VR(script,"StoryEventWrapper::Set_Reward_Parameter -- invalid type for parameter 1. Expected number.");return 0;}
 return engine::lua::With_Reference(number,[&]()->std::uintptr_t{const auto index=Index(number);Names names{};
  return engine::lua::With_Cleanup(&names,Destroy_Names,[&]()->std::uintptr_t{
   Collect_Parameter_Names(reinterpret_cast<void**>(args->Value.First+1),reinterpret_cast<void**>(args->Value.Last),&names);
   if(names.Last-names.First!=1)leaf::Script_Error_VR(script,"StoryEventWrapper::Set_Reward_Parameter -- must set exactly one parameter per parameter index.");
   else if(wrapper->Event){auto* target=reinterpret_cast<game_stl::String*>(static_cast<char*>(wrapper->Event)+0x50)+index;leaf::Assign_String_TA(target,names.First->c_str(),names.First->Size);}return 0;
  });
 });
}
}

namespace engine::story {
std::uintptr_t Add_Dialog_Text(void* self,void* script,void* arguments){
 auto* wrapper=static_cast<Wrapper*>(self);if(!wrapper->Event)return 0;auto* args=static_cast<LuaTable*>(arguments);const auto count=Param_Count(args);
 if(count>3){leaf::Script_Error_VR(script,"StoryEventWrapper::Add_Dialog_Text -- invalid number of parameters.  Expected 2.");return 0;}
 auto* format=Retain(count?Param(args,0):nullptr,0x140a157d0);
 if(!format){leaf::Script_Error_VR(script,"StoryEventWrapper::Add_Dialog_Text -- invalid type for parameter 1.  Expected string.");return 0;}
 return engine::lua::With_Reference(format,[&]()->std::uintptr_t{
  struct Texts {game_stl::WString Output{},Values[2]{};};Texts texts;texts.Output.Capacity=texts.Values[0].Capacity=texts.Values[1].Capacity=7;
  return engine::lua::With_Cleanup(&texts,+[](void* p) noexcept{auto* t=static_cast<Texts*>(p);game_stl::Tidy(&t->Values[1]);game_stl::Tidy(&t->Values[0]);game_stl::Tidy(&t->Output);},[&]()->std::uintptr_t{
   bool valid=true;
   for(std::uint64_t i=0;i+1<count;++i){References r;engine::lua::With_Cleanup(&r,Release_References,[&]{
    auto* v=Param(args,i+1);r.Object=Retain(v,0x140a43b18);r.Type=Retain(v,0x140a44270);r.Text=Retain(v,0x140a157d0);r.Number=Retain(v,0x140a157c0);
    void* type=nullptr;
    if(r.Object){auto* object=*reinterpret_cast<void**>(reinterpret_cast<char*>(r.Object)+0x60);if(!object){valid=false;return;}type=leaf::GameObject_Get_Effective_Type_OV(object);}
    else if(r.Type){type=*reinterpret_cast<void**>(reinterpret_cast<char*>(r.Type)+0x28);if(!type){valid=false;return;}}
    if(type){leaf::Assign_Wide_String_TX(&texts.Values[i],reinterpret_cast<game_stl::WString*>(static_cast<char*>(type)+0x140));}
    else if(r.Text){auto& db=localization::Master_Text();if(db.Loaded){auto* value=localization::Find_Name_Value(&db,{static_cast<LuaString*>(r.Text)->Value.c_str(),static_cast<LuaString*>(r.Text)->Value.Size},true);leaf::Assign_Wide_Text_TC(&texts.Values[i],value->c_str(),value->size());}}
    else if(r.Number)leaf::Format_Wide_String_TZ(&texts.Values[i],L"%d",Index(r.Number));
    else leaf::Script_Error_VR(script,"StoryEventWrapper::Add_Dialog_Text -- invalid type for parameter %d.",static_cast<std::int32_t>(i)+1);
   });if(!valid)break;}
   if(valid && wrapper->Event){auto* localized=localization::Find_Name_Value(&localization::Master_Text(),{static_cast<LuaString*>(format)->Value.c_str(),static_cast<LuaString*>(format)->Value.Size},true);leaf::Format_Wide_String_TZ(&texts.Output,localized->c_str(),texts.Values[0].c_str(),texts.Values[1].c_str());
    auto* target=reinterpret_cast<game_stl::Vector<game_stl::WString>*>(static_cast<char*>(wrapper->Event)+0x2c0);
    if(target->Last==target->End)leaf::Insert_Wide_String_TC(target,target->Last,&texts.Output);
    else{auto* dest=target->Last;dest->Pointer=nullptr;dest->Size=0;dest->Capacity=7;leaf::Assign_Wide_Text_TC(dest,texts.Output.c_str(),texts.Output.Size);++target->Last;}
   }return 0;
  });
 });
}
}
