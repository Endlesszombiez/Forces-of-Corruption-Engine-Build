#include "weather_system.hpp"
#include "game/lua/script/game_interfaces.hpp"
#include "game/foundation/string_container_cleanup.hpp"
#include "game/foundation/string_case.hpp"
#include "game/foundation/enum_conversion.hpp"
#include "game/foundation/thread_text.hpp"
#include "game/xml/document.hpp"
#include "game/core/debug.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_te/leaf_api_te.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_jx/leaf_api_jx.hpp"
#include <cstdlib>
#include <cstring>
#include <exception>
#include <stdexcept>
#include <string>
namespace engine::graphics {
namespace {
constinit Weather_Modifier_System system{};constinit bool ready=false,busy=false,registered=false;int depth=0;
struct Guard{Guard(){if(busy)throw std::logic_error("Reentrant weather system lifetime");busy=true;}~Guard(){busy=false;}};
void Tidy(Weather_Modifier_System& value){
 auto* renderable=value.Renderable;value.Renderable=nullptr;value.Current=nullptr;std::exception_ptr error;
 try{if(renderable)(*static_cast<void(***)(void*)>(renderable))[1](renderable);}catch(...){error=std::current_exception();}
 game_stl::Tidy(&value.Filename);
 for(int i=4;i>=0;--i){auto& e=value.Entries[i];for(auto* text:{&e.Objective,&e.Description,&e.Class,&e.Display,&e.Icon})game_stl::Tidy(text);
  for(auto* tree:{&e.Sight,&e.Speed,&e.Accuracy}){if(tree->Head){foundation::Erase_Trivial_Tree_Storage(tree->Head->Parent,0x28);game_stl::Game_Delete(tree->Head,0x28);}*tree={};}
 }
 if(error)std::rethrow_exception(error);
}
void Construct(Weather_Modifier_System& value){
 value={};value.Selected_Index=-1;value.Invalid_Index=-1;value.Filename.Capacity=15;
 for(auto& e:value.Entries)for(auto* text:{&e.Icon,&e.Display,&e.Class,&e.Description,&e.Objective})text->Capacity=15;
 try{for(auto& e:value.Entries)for(auto* tree:{&e.Accuracy,&e.Speed,&e.Sight}){auto* h=static_cast<Weather_Modifier_Node*>(game_stl::Game_New(0x28));*h={h,h,h,1,1,{},0,0,0};tree->Head=h;}
  leaf::Store_Pair_With_Global_Base(value.Timer,0);
 }catch(...){Tidy(value);throw;}
}
struct Text{game_stl::String Value{};Text(){Value.Capacity=15;}~Text(){game_stl::Tidy(&Value);}void Assign(const std::string& s){leaf::Assign_String_TA(&Value,s.data(),s.size());}};
void Upper(std::string& value){if(value.size()<0x400){foundation::Uppercase(value.data());value.resize(std::strlen(value.c_str()));}}
void Parse(Weather_Modifier_System& value,engine_xml::Document& doc){
 if(!depth){std::string state;leaf::Lookup_Text_Attribute_BP(&doc,"name",&state);Upper(state);int index=-1;
  if(state=="CLEAR")index=0;else if(state=="RAIN")index=1;else if(state=="SNOW")index=2;else if(state=="SANDSTORM")index=3;else if(state=="ASH")index=4;
  value.Current_Index=index;if(index<0)return;value.Current=&value.Entries[index];
 }
 for(;;){std::string name,key,text;engine_xml::Name(&doc,&name);leaf::Lookup_Text_Attribute_BP(&doc,"name",&key);engine_xml::Text(&doc,&text);Upper(name);Upper(key);Upper(text);
  if(name=="SIGHT_RANGE_MODIFIER"||name=="SPEED_MODIFIER"||name=="WEAPON_ACCURACY_MODIFIER"){
   Text key_value;key_value.Assign(key);std::int32_t id=-1;bool valid=false;
   if(name=="WEAPON_ACCURACY_MODIFIER"){id=leaf::Classify_Weapon_Type_Name_Entry(&key_value.Value);valid=id!=-1;}
   else{auto* names=static_cast<game::EnumConversionClass<std::int32_t>*>(foundation::Startup_Enum_Slot(foundation::Startup_Enum::Weather_Category));if(names)valid=names->String_To_Enum(&key_value.Value,&id);}
   if(valid){auto* tree=name=="SIGHT_RANGE_MODIFIER"?&value.Current->Sight:name=="SPEED_MODIFIER"?&value.Current->Speed:&value.Current->Accuracy;
    *static_cast<float*>(leaf::Tree_Int_Value_TE(tree,&id))=static_cast<float>(std::atof(text.c_str()));
   }else Debug_Printf("Weather System: unknown modifier category %s.\n",key.c_str());
  }else{
   game_stl::String* target=nullptr;
   if(name=="ICON_NAME")target=&value.Current->Icon;else if(name=="DISPLAY_TEXT")target=&value.Current->Display;else if(name=="CLASS_TEXT")target=&value.Current->Class;else if(name=="DESCRIPTION_TEXT")target=&value.Current->Description;else if(name=="OBJECTIVE_TEXT")target=&value.Current->Objective;
   if(target){auto* trimmed=foundation::Trim_Thread_Text(text.c_str());leaf::Assign_String_TA(target,trimmed->c_str(),trimmed->Size);}
  }
  if(engine_xml::Has_Children(&doc)){auto child=engine_xml::Enter(&doc);if(static_cast<std::int32_t>(child)>=0&&child!=1){++depth;Parse(value,doc);engine_xml::Leave(&doc);--depth;}}
  if(depth<=0||engine_xml::Next(&doc)!=0)break;
 }
 value.Current_Index=0;
}
void Parse_Restored(Weather_Modifier_System& value,engine_xml::Document& doc){auto* selected=doc.Selected;auto before=depth;
 struct Restore{engine_xml::Document& Doc;engine_xml::Node* Node;int Depth;~Restore(){Doc.Selected=Node;depth=Depth;}}restore{doc,selected,before};Parse(value,doc);
}
}
void Construct_Weather_System(Weather_Modifier_System& value){Guard guard;Construct(value);}
void Destroy_Weather_System(Weather_Modifier_System& value){Guard guard;Tidy(value);}
Weather_Modifier_System& Weather_System(){if(busy)throw std::logic_error("Reentrant weather singleton access");if(ready)return system;Guard guard;Weather_Modifier_System pending{};Construct(pending);
 try{if(!registered){if(std::atexit(Shutdown_Weather_System))throw std::runtime_error("Weather system exit registration failed");registered=true;}}
 catch(...){Tidy(pending);throw;}system=pending;ready=true;return system;
}
const Weather_Modifier_System* Peek_Weather_System()noexcept{return ready?&system:nullptr;}
std::int32_t Initialize_Weather_System(){(void)Weather_System();return 0;}
void Shutdown_Weather_System(){if(busy||!ready)return;Guard guard;auto pending=system;system={};ready=false;Tidy(pending);}
int Weather_System_Parse_Depth()noexcept{return depth;}
void Parse_Weather_Modifier(Weather_Modifier_System& value,void* cursor){Guard guard;if(!cursor){value.Current_Index=0;return;}Parse_Restored(value,*static_cast<engine_xml::Document*>(cursor));}
bool Load_Weather_Modifiers(Weather_Modifier_System& value,const game_stl::String& filename){Guard guard;
 if(&filename!=&value.Filename)leaf::Assign_String_TA(&value.Filename,filename.c_str(),filename.Size);
 leaf::Clear_Five_Map_Groups_KR(&value);
 struct Document{engine_xml::Document Value;~Document(){engine_xml::Clear(Value);}}doc;
 if(static_cast<std::int32_t>(engine_xml::Load(doc.Value,value.Filename.c_str(),true))<0)return false;
 do{Parse_Restored(value,doc.Value);}while(engine_xml::Next(&doc.Value)==0);return true;
}
}
