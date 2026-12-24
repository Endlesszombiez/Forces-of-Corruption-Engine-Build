#include "game/render/weather.hpp"
#include "game/core/debug.hpp"
#include "game/foundation/string_case.hpp"
#include "game/foundation/property_registry.hpp"
#include "game/statics/static_templates.hpp"
#include "game/xml/document.hpp"
#include "game/io/file_class.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_kt/leaf_api_kt.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include <cstring>
#include <memory>
#include <stdexcept>
#include <string>
namespace engine::graphics {
namespace {
using Links=foundation::StringTreeLinks;
int parse_depth=0;
void Upper_Parsed(std::string& text){if(text.size()<0x400){foundation::Uppercase(text.data());text.resize(std::strlen(text.c_str()));}}
std::uint32_t Hash(const char* text,std::size_t size){return leaf::crc32_bytes_Entry(text,static_cast<std::uint32_t>(size),0);}
struct Free{void operator()(void* p)const noexcept{foundation::Deallocate(p);}};
struct Delete_Phase{void operator()(Weather_Phase* p)const noexcept{if(p){game_stl::Tidy(&p->Name);game_stl::Game_Delete(p,0x38);}}};
struct Delete_Scenario{void operator()(Weather_Scenario* p)const noexcept{if(p){leaf::Destroy_Named_Node_Owner_KT(p);game_stl::Game_Delete(p,0x60);}}};
void Erase(Links* link)noexcept{while(!link->IsNil){Erase(link->Right);auto* left=link->Left;auto* node=reinterpret_cast<Weather_Node*>(link);Delete_Scenario{}(node->Value);game_stl::Game_Delete(node,0x30);link=left;}}
Weather_Node* Find(Weather_Tree& tree,std::uint32_t key){if(!tree.Head)return nullptr;auto* link=tree.Head->Parent;while(!link->IsNil){auto* node=reinterpret_cast<Weather_Node*>(link);if(key==node->Key)return node;link=key<node->Key?link->Left:link->Right;}return nullptr;}
void Insert(Weather_Tree& tree,Weather_Node* node){auto* parent=tree.Head;auto* link=parent->Parent;std::uint32_t left=0;while(!link->IsNil){parent=link;left=node->Key<reinterpret_cast<Weather_Node*>(link)->Key;link=left?link->Left:link->Right;}struct Position{Links* Parent;std::uint32_t Left;}position{parent,left};node->Links={tree.Head,tree.Head,tree.Head,0,0,{}};leaf::Insert_Tree_Node_QI(&tree,&position,node);}
struct Global{Weather_Database Value{};bool Active=false;~Global(){if(Active)Destroy_Weather_Database(Value);}};
Global& State(){static Global state;return state;}
}
int Weather_Parse_Depth()noexcept{return parse_depth;}
void Parse_Weather_Phase(void* self,void* cursor){
 if(!cursor)return;auto& phase=*static_cast<Weather_Phase*>(self);auto& doc=*static_cast<engine_xml::Document*>(cursor);
 auto* selected=doc.Selected;const auto depth=parse_depth;
 struct Restore{engine_xml::Document& Doc;engine_xml::Node* Selected;int Depth;~Restore(){Doc.Selected=Selected;parse_depth=Depth;}}restore{doc,selected,depth};
 if(!parse_depth){std::string name;leaf::Lookup_Text_Attribute_BP(cursor,"name",&name);Upper_Parsed(name);leaf::Assign_String_TA(&phase.Name,name.data(),name.size());
  if(name=="CLEAR")phase.Weather=0;else if(name=="RAIN")phase.Weather=1;else if(name=="SNOW")phase.Weather=2;else if(name=="SANDSTORM")phase.Weather=3;else if(name=="ASH")phase.Weather=4;
  else{Debug_Printf("Warning: WeatherPatternClass::Parse_Database_Entry() - unknown phase %s; using CLEAR.\n",name.c_str());phase.Weather=0;}
 }
 for(;;){std::string key,value;engine_xml::Name(cursor,&key);engine_xml::Text(cursor,&value);Upper_Parsed(key);Upper_Parsed(value);
  if(!value.empty()){
   if(value=="TBD")Debug_Printf("Warning: WeatherPatternClass::Parse_Database_Entry() - key %s value is TBD.\n",key.c_str());
   else if(!static_cast<std::uint8_t>(statics::Script_Dispatch_Thunk<0x140a3a210,0x78,5>(foundation::Property_Indexes(),reinterpret_cast<std::uint64_t>(&key),reinterpret_cast<std::uint64_t>(&value),reinterpret_cast<std::uint64_t>(self),reinterpret_cast<std::uint64_t>(cursor),false)))Debug_Printf("Warning: WeatherPatternClass::Parse_Database_Entry() - Unprocessed entry '%s' with value '%s'.\n",key.c_str(),value.c_str());
  }
  if(engine_xml::Has_Children(cursor)){auto child=engine_xml::Enter(cursor);if(static_cast<std::int32_t>(child)>=0&&child!=1){++parse_depth;Parse_Weather_Phase(self,cursor);engine_xml::Leave(cursor);--parse_depth;}}
  if(parse_depth<=0||engine_xml::Next(cursor)!=0)return;
 }
}
void* Construct_Weather_Phase(void* self,void* cursor){auto& phase=*static_cast<Weather_Phase*>(self);phase.Emitter_Intensity=phase.Lightning_Intensity=phase.Fog_Plane_Interpolation_Alpha=phase.Duration=phase.Ease_Out_Duration=0;phase.Weather=0;game_stl::Construct_Empty(&phase.Name);try{if(cursor)Parse_Weather_Phase(self,cursor);}catch(...){game_stl::Tidy(&phase.Name);throw;}return self;}
void* Construct_Weather_Scenario(void* self,void* cursor){
 auto& scenario=*static_cast<Weather_Scenario*>(self);game_stl::Construct_Empty(&scenario.Name);game_stl::Construct_Empty(&scenario.Emitter_Name);scenario.Randomize=0;scenario.Phases={};
 if(!cursor)return self;auto& doc=*static_cast<engine_xml::Document*>(cursor);auto* selected=doc.Selected;
 struct Restore{engine_xml::Document& Doc;engine_xml::Node* Selected;~Restore(){Doc.Selected=Selected;}}restore{doc,selected};
 try{std::string text;
  if(leaf::Lookup_Text_Attribute_BP(cursor,"name",&text)){Upper_Parsed(text);leaf::Assign_String_TA(&scenario.Name,text.data(),text.size());}
  text.clear();if(leaf::Lookup_Text_Attribute_BP(cursor,"emitter_name",&text)){Upper_Parsed(text);leaf::Assign_String_TA(&scenario.Emitter_Name,text.data(),text.size());}
  text.clear();if(leaf::Lookup_Text_Attribute_BP(cursor,"randomize_phase_selection",&text)){Upper_Parsed(text);const auto first=text.empty()?0:text[0];scenario.Randomize=(text=="1"||first=='Y'||first=='y'||first=='T'||first=='t');}
  if(engine_xml::Has_Children(cursor)){const auto child=engine_xml::Enter(cursor);if(static_cast<std::int32_t>(child)>=0&&child!=1){do{
   std::unique_ptr<void,Free> raw(game_stl::Game_New(0x38));auto* phase=static_cast<Weather_Phase*>(Construct_Weather_Phase(raw.get(),cursor));raw.release();std::unique_ptr<Weather_Phase,Delete_Phase> pending(phase);
   if(scenario.Phases.Last==scenario.Phases.End)leaf::Insert_Qword_SV(&scenario.Phases,scenario.Phases.Last,&phase);else *scenario.Phases.Last++=phase;pending.release();
  }while(engine_xml::Next(cursor)==0);engine_xml::Leave(cursor);}}
 }catch(...){leaf::Destroy_Named_Node_Owner_KT(self);throw;}return self;
}
void Construct_Weather_Database(Weather_Database& self){self.Loaded=0;self.Timestamp=0;game_stl::Construct_Empty(&self.Filename);self.Objects={};auto* head=static_cast<Links*>(game_stl::Game_New(0x30));*head={head,head,head,1,1,{}};self.Objects.Head=head;}
void Clear_Weather(Weather_Database& self)noexcept{auto* head=self.Objects.Head;if(head){Erase(head->Parent);head->Left=head->Parent=head->Right=head;}self.Objects.Size=0;self.Loaded=0;}
void Destroy_Weather_Database(Weather_Database& self)noexcept{Clear_Weather(self);game_stl::Game_Delete(self.Objects.Head,0x30);self.Objects={};game_stl::Tidy(&self.Filename);self.Timestamp=0;}
Weather_Database& Weather_Scenarios(){auto& state=State();if(!state.Active){Construct_Weather_Database(state.Value);state.Active=true;}return state.Value;}
void Shutdown_Weather()noexcept{auto& state=State();if(state.Active){Destroy_Weather_Database(state.Value);state.Active=false;}}
Weather_Scenario* Find_Weather(Weather_Database& self,const char* name){if(!name||!*name||!self.Objects.Size)return nullptr;std::string text=name;foundation::Uppercase(text.data());auto* node=Find(self.Objects,Hash(text.c_str(),std::strlen(text.c_str())));return node?node->Value:nullptr;}
bool Load_Weather(Weather_Database& self,const game_stl::String& filename,std::uint8_t update){
 if(&filename!=&self.Filename)leaf::Assign_String_TA(&self.Filename,filename.c_str(),filename.Size);const std::string path=self.Filename.c_str();
 if(update){bool changed=false;FileClass file(path);if(file.FileClass::Open(0,false)){auto timestamp=file.FileClass::Get_Date_Time();if(timestamp>self.Timestamp){self.Timestamp=timestamp;changed=true;}file.FileClass::Close();}if(!changed){self.Loaded=1;return true;}}
 // Recovered replacement semantics deliberately discard old scenarios before I/O.
 Clear_Weather(self);struct Document{engine_xml::Document Value;~Document(){engine_xml::Clear(Value);}}doc;
 if(static_cast<std::int32_t>(engine_xml::Load(doc.Value,path,true))<0)return false;
 do{std::string name;leaf::Lookup_Text_Attribute_BP(&doc.Value,"name",&name);Upper_Parsed(name);const auto key=Hash(name.data(),name.size());
  std::unique_ptr<void,Free> raw(game_stl::Game_New(0x60));auto* scenario=static_cast<Weather_Scenario*>(Construct_Weather_Scenario(raw.get(),&doc.Value));raw.release();std::unique_ptr<Weather_Scenario,Delete_Scenario> pending(scenario);
  if(!Find(self.Objects,key)){if(self.Objects.Size==0x555555555555555ull)throw std::length_error("weather database too long");std::unique_ptr<Weather_Node,Free> node(static_cast<Weather_Node*>(game_stl::Game_New(0x30)));node->Key=key;node->Value=scenario;Insert(self.Objects,node.get());node.release();pending.release();}
 }while(engine_xml::Next(&doc.Value)==0);self.Loaded=1;return true;
}
}
