#include "radar_database.hpp"
#include "game/ui/input_suspension.hpp"
#include "game/leaf/leaf_kj/leaf_api_kj.hpp"
#include "game/leaf/leaf_rh/leaf_api_rh.hpp"
#include "game/leaf/leaf_rn/leaf_api_rn.hpp"
#include "game/leaf/leaf_pa/leaf_api_pa.hpp"
#include "game/statics/static_templates.hpp"
#include "game/leaf/leaf_uf/leaf_api_uf.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_ls/leaf_api_ls.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/foundation/string_case.hpp"
#include "game/xml/document.hpp"
#include "game/core/debug.hpp"
#include "game/leaf/leaf_vx/leaf_api_vx.hpp"
#include "game/leaf/leaf_vu/leaf_api_vu.hpp"
#include "game/leaf/leaf_yi/leaf_api_yi.hpp"
#include "game/leaf/leaf_oz/leaf_api_oz.hpp"
#include "game/render/asset_manager_state.hpp"
#include "game/render/color_conversion.hpp"
#include "game/io/file_class.hpp"
#include <algorithm>
#include <utility>
#include <stdexcept>
#include <memory>
#include <string>
#include <cstring>
namespace leaf_ex {void Fill_Opaque_Palette_64(void*);}
namespace engine::graphics {
namespace {
void Release(void*& p){if(p){reinterpret_cast<void(*)(void*)>((*static_cast<void***>(p))[1])(p);p=nullptr;}}
void Ones(float* p){for(unsigned i=0;i<4;++i)p[i]=1;}
Radar_Node* Next(Radar_Node* p){if(!p->Right->Nil){p=p->Right;while(!p->Left->Nil)p=p->Left;return p;}auto* q=p->Parent;while(!q->Nil && p==q->Right){p=q;q=q->Parent;}return q;}
}
void Destroy_Radar_Event(Radar_Event*& p){if(!p)return;Release(p->Resource);game_stl::Tidy(&p->Model);game_stl::Tidy(&p->Name);game_stl::Game_Delete(p,sizeof *p);p=nullptr;}
void Reset_Radar_Manager(Radar_Manager& p,bool preserve){
 if(p.Minimap)*reinterpret_cast<void**>(static_cast<std::uint8_t*>(p.Minimap)+0x460)=nullptr;
 leaf::Clear_Radar_Entries_PA(&p);
 if(!preserve){
  if(p.Minimap){leaf::Destroy_Texture_Resources_RN(p.Minimap);game_stl::Game_Delete(p.Minimap,0x4c8);p.Minimap=nullptr;}
  if(p.Scene){reinterpret_cast<void(*)(void*,std::uint32_t)>((*static_cast<void***>(p.Scene))[2])(p.Scene,1);p.Scene=nullptr;}
  if(p.Palettes){game_stl::Game_Delete(p.Palettes,0x120);p.Palettes=nullptr;p.Palette=nullptr;}
  Release(p.Reference);
 }
 p.SpaceResource=nullptr;p.LandResource=nullptr; // borrowed texture-cache values
 p.Current=nullptr;
 if(p.Head){
  for(auto* n=p.Head->Left;n!=p.Head;n=Next(n))Destroy_Radar_Event(n->Value);
  statics::Erase_Tree_Trivial<0x30>(&p.Head,&p.Head,reinterpret_cast<statics::TreeNodeLayout*>(p.Head->Parent));
  p.Head->Left=p.Head->Parent=p.Head->Right=p.Head;p.Count=0;
 }
 for(auto& c:p.Colors)c=0xff000000;p.Current=nullptr;
}
void Destroy_Radar_Manager(Radar_Manager& p){
 p.Loaded=0;Reset_Radar_Manager(p,false);
 if(p.Entries.First)game_stl::Free_Storage(&p.Entries);
 Release(p.ScratchResource);game_stl::Tidy(&p.ScratchModel);game_stl::Tidy(&p.ScratchName);
 if(p.Head){game_stl::Game_Delete(p.Head,sizeof *p.Head);p.Head=nullptr;p.Count=0;}
 game_stl::Tidy(&p.LandTexture);game_stl::Tidy(&p.SpaceTexture);game_stl::Tidy(&p.Filename);
}
void Construct_Radar_Manager(Radar_Manager& p){
 std::memset(&p,0,sizeof p);
 for(auto* text:{&p.SpaceTexture,&p.LandTexture,&p.ScratchName,&p.ScratchModel,&p.Filename})game_stl::Construct_Empty(text);
 p.SpaceBounds[0]=p.LandBounds[0]=.5f;p.SpaceBounds[1]=p.LandBounds[1]=-.95f;
 p.SpaceBounds[2]=p.LandBounds[2]=.95f;p.SpaceBounds[3]=p.LandBounds[3]=-.5f;
 Ones(p.SpaceFowColor);Ones(p.AsteroidColor);Ones(p.AsteroidBorderColor);Ones(p.LandFowColor);Ones(p.ScratchColor);
 p.ScratchScale=1;p.Active=p.UseEvents=1;
 try{
  p.Head=static_cast<Radar_Node*>(game_stl::Game_New(sizeof(Radar_Node)));
  std::memset(p.Head,0,sizeof *p.Head);p.Head->Left=p.Head->Parent=p.Head->Right=p.Head;p.Head->Color=p.Head->Nil=1;
  leaf::Construct_Float_Defaults_KJ(p.Camera);leaf::Initialize_Scene_RH(&p,0);
 }catch(...){Destroy_Radar_Manager(p);throw;}
}
}


namespace engine::graphics {
namespace {
std::int32_t parseDepth=0;
struct Text{game_stl::String Value;explicit Text(const std::string& s){game_stl::Construct_Empty(&Value);leaf::Assign_String_TA(&Value,s.data(),s.size());}~Text(){game_stl::Tidy(&Value);}};
std::string Upper(std::string value){if(value.size()<1024)foundation::Uppercase(value.data());return value;}
struct EventGuard{Radar_Event* Value=nullptr;~EventGuard(){Destroy_Radar_Event(Value);}};
void NewEvent(Radar_Manager& p,const std::string& name){
 const auto hash=leaf::crc32_bytes_Entry(name.c_str(),static_cast<std::uint32_t>(name.size()),0);
 EventGuard event;event.Value=static_cast<Radar_Event*>(game_stl::Game_New(sizeof(Radar_Event)));std::memset(event.Value,0,sizeof(Radar_Event));
 game_stl::Construct_Empty(&event.Value->Name);game_stl::Construct_Empty(&event.Value->Model);event.Value->Scale=.012500000186264515f;event.Value->Duration=2;
 leaf::Assign_String_TA(&event.Value->Name,name.data(),name.size());event.Value->Hash=hash;
 auto* head=p.Head;auto* current=head->Parent;auto* candidate=head;
 struct Location{Radar_Node* Parent;std::uint32_t Left,Padding;} location{current,0,0};
 while(!current->Nil){location.Parent=current;if(current->Hash>=hash){candidate=current;location.Left=1;current=current->Left;}else{location.Left=0;current=current->Right;}}
 if(candidate->Nil || hash<candidate->Hash){
  auto* node=static_cast<Radar_Node*>(game_stl::Game_New(sizeof(Radar_Node)));std::memset(node,0,sizeof *node);
  node->Hash=hash;node->Left=node->Parent=node->Right=head;
  candidate=static_cast<Radar_Node*>(leaf::Insert_Tree_Node_QI(&p.Head,&location,node));
 }
 // Last event wins; release displaced ownership before attaching the replacement.
 Destroy_Radar_Event(candidate->Value);candidate->Value=event.Value;p.Current=event.Value;event.Value=nullptr;
}
void Traverse(Radar_Manager& p,engine_xml::Document& doc){
 do{
 std::string key;engine_xml::Name(&doc,&key);key=Upper(key);Text keyText(key);
 if(key=="COLOR"){
  std::string name;engine_xml::Lookup(&doc,"name",&name);name=Upper(name);Text copy(name);
  auto color=static_cast<std::int32_t>(leaf::Consume_Surface_Name_LS(&copy.Value)); // consumes string; Text tidy is idempotent
  int palette=0;
  if(color<0 || color>18){
   const char* names[]={"PASSABILITY_STEEP","PASSABILITY_WATER","PASSABILITY_OBSTACLE","PASSABILITY_WALL","PASSABILITY_IMPASSABLE","PASSABILITY_INFANTRYONLY","PASSABILITY_CLEAR"};
   for(int i=0;i<7;++i)if(name==names[i])palette=i+1;
  }
  if((color>=0 && color<=18) || palette){std::string value;engine_xml::Text(&doc,&value);Text text(value);leaf::Parse_Radar_Entry_UF(&p,&keyText.Value,&text.Value,reinterpret_cast<std::uintptr_t>(&doc),color>=0 && color<=18?color:-1,palette);}
  else Debug_Printf("WARNING - (RadarMapClass::Parse_Database) Unsupported type \"%s\" in definition .",name.c_str());
  p.Current=nullptr;
 }else if(key=="PASSABILITY_COLOR_SETTINGS"){
  std::string name;engine_xml::Lookup(&doc,"name",&name);name=Upper(name);unsigned index=8;
  const char* names[]={"TEMPERATE","ARCTIC","DESERT","FOREST","SWAMP","VOLCANIC","URBAN","SPACE"};for(unsigned i=0;i<8;++i)if(name==names[i])index=i;
  p.Palette=p.Palettes+index*8;p.Current=nullptr;
 }else if(key=="RADAR_MAP_EVENT"){
  std::string name;engine_xml::Lookup(&doc,"name",&name);NewEvent(p,Upper(name));
 }else{
  std::string value;engine_xml::Text(&doc,&value);value=Upper(value);
  if(!value.empty()){if(value=="TBD")Debug_Printf("Warning: SurfaceFXEventClass::Parse_Database_Entry() - key %s value is TBD.\n",key.c_str());
   else{Text text(value);leaf::Parse_Radar_Entry_UF(&p,&keyText.Value,&text.Value,reinterpret_cast<std::uintptr_t>(&doc),-1,0);}}
 }
 if(engine_xml::Has_Children(&doc)){auto status=engine_xml::Enter(&doc);if(static_cast<std::int32_t>(status)>=0 && status!=1){++parseDepth;Traverse(p,doc);engine_xml::Leave(&doc);--parseDepth;}}
 if(parseDepth<1 || engine_xml::Next(&doc)!=0)return;
 }while(true);
}
}
std::int32_t Radar_Parse_Depth()noexcept{return parseDepth;}
void Parse_Radar_Database(Radar_Manager& p,void* cursor){if(!cursor)return;auto& doc=*static_cast<engine_xml::Document*>(cursor);
 struct Restore{Radar_Manager& P;engine_xml::Document& Doc;engine_xml::Node* Node;bool HadCurrent;std::uint32_t Hash;std::uint32_t* Palette;int Depth;bool Done=false;
 ~Restore(){parseDepth=Depth;if(!Done){Doc.Selected=Node;P.Current=nullptr;if(HadCurrent && P.Head){auto* n=P.Head->Parent;while(!n->Nil){if(n->Hash==Hash){P.Current=n->Value;break;}n=Hash<n->Hash?n->Left:n->Right;}}P.Palette=Palette;}}} restore{p,doc,doc.Selected,p.Current!=nullptr,p.Current?p.Current->Hash:0,p.Palette,parseDepth};
 Traverse(p,doc);restore.Done=true;
}
}


namespace engine::graphics {
namespace {
struct Manager{Radar_Manager Value;Manager(){Construct_Radar_Manager(Value);}~Manager(){Destroy_Radar_Manager(Value);}};
Manager& State(){static Manager state;return state;}
struct Document{engine_xml::Document Value;~Document(){engine_xml::Clear(Value);}};
void Bind(Radar_Manager& p){
 if(p.Minimap)*reinterpret_cast<void**>(static_cast<std::uint8_t*>(p.Minimap)+0x468)=p.Colors;
 if(p.Scene)reinterpret_cast<void(*)(void*,void*)>((*static_cast<void***>(p.Scene))[18])(p.Scene,p.Camera);
}
void SwapBytes(void* a,void* b,std::size_t size)noexcept{auto* x=static_cast<std::uint8_t*>(a);auto* y=static_cast<std::uint8_t*>(b);for(std::size_t i=0;i<size;++i)std::swap(x[i],y[i]);}
}
float& Minimap_Visible_Fraction() noexcept {static float fraction=1.0f;return fraction;}
Radar_Manager& Radar_Database(){return State().Value;}
std::int32_t Initialize_Radar_Database(){auto& p=Radar_Database();if(!p.Head)Construct_Radar_Manager(p);return 0;}
void Shutdown_Radar_Database(){Destroy_Radar_Manager(Radar_Database());}
bool Load_Radar_Database(Radar_Manager& target,const game_stl::String& filename,bool reuse){
 const std::string path(filename.c_str(),filename.Size);Document doc;
 if(engine_xml::Load(doc.Value,path,true))return false;
 Manager stage;auto& p=stage.Value;
 p.Minimap=game_stl::Game_New(0x4c8);std::memset(p.Minimap,0,0x4c8);leaf::Construct_Minimap_VX(p.Minimap);
 for(std::size_t offset:{0xb8,0xc0,0xc8,0xd0,0x118,0x120})if(!*reinterpret_cast<void**>(static_cast<std::uint8_t*>(p.Minimap)+offset))throw std::runtime_error("Radar minimap texture creation failed");
 if(reuse && target.Minimap){
  auto* fresh=static_cast<std::uint8_t*>(p.Minimap);auto* old=static_cast<std::uint8_t*>(target.Minimap);
  const auto width=*reinterpret_cast<std::int32_t*>(old+0xe8),height=*reinterpret_cast<std::int32_t*>(old+0xec);
  *reinterpret_cast<std::int32_t*>(fresh+0xe8)=width;*reinterpret_cast<std::int32_t*>(fresh+0xec)=height;
  if(!leaf::Ensure_Minimap_Textures_VU(p.Minimap,width,height,1))throw std::runtime_error("Radar resized minimap texture creation failed");
 }
 if(reuse && target.Palettes)std::memcpy(p.Palettes+64,target.Palettes+64,8*sizeof(std::uint32_t));
 leaf_ex::Fill_Opaque_Palette_64(&p);
 p.Palette=nullptr;
 for(int i=0;i<doc.Value.Root->Children.ActiveCount;++i){doc.Value.Selected=doc.Value.Root->Children.Vector[i];p.Palette=nullptr;Parse_Radar_Database(p,&doc.Value);p.Palette=nullptr;}
 leaf::Assign_String_TA(&p.Filename,path.data(),path.size());p.Timestamp=0;
 FileClass file(path);if(file.Open(FILE_ACCESS_READ,false)){p.Timestamp=file.Get_Date_Time();file.Close();}
 if(p.SpaceTexture.Size){p.SpaceResource=leaf::Find_Load_Texture_YI(*Asset_Manager_Field<void*>(),p.SpaceTexture.c_str(),1,1,0);leaf::RadarMapClass_Set_Texture_OZ(p.Minimap,p.SpaceResource);}
 if(p.LandTexture.Size){p.LandResource=leaf::Find_Load_Texture_YI(*Asset_Manager_Field<void*>(),p.LandTexture.c_str(),1,1,0);leaf::RadarMapClass_Set_Texture_OZ(p.Minimap,p.LandResource);}
 std::uint8_t r,g,b,a;Float_Color_To_Bytes(p.SpaceFowColor,&r,&g,&b,&a);*reinterpret_cast<std::uint32_t*>(static_cast<std::uint8_t*>(p.Minimap)+0x130)=(std::uint32_t(a)<<24)|(std::uint32_t(r)<<16)|(std::uint32_t(g)<<8)|b;
 std::memcpy(static_cast<std::uint8_t*>(p.Minimap)+0x138,p.AsteroidColor,16);std::memcpy(static_cast<std::uint8_t*>(p.Minimap)+0x148,p.AsteroidBorderColor,16);
 p.Loaded=1;Bind(p);
 // A reload retires live event instances before event definitions, as native reset does.
 Reset_Radar_Manager(target,reuse);
 if(reuse){
  p.Mode=target.Mode;p.Index=target.Index;
  std::swap(p.Reference,target.Reference); // transfer the existing owning reference through publication
  if(target.Minimap){
   // Native reuse preserves dimensions, world transforms and geometry. Only
   // newly acquired textures and parsed display colors replace retained data.
   auto* fresh=static_cast<std::uint8_t*>(p.Minimap);auto* old=static_cast<std::uint8_t*>(target.Minimap);
   for(std::size_t offset:{0xb8,0xc0,0xc8,0xd0,0xd8,0x118,0x120})std::swap(*reinterpret_cast<void**>(fresh+offset),*reinterpret_cast<void**>(old+offset));
   SwapBytes(fresh+0x130,old+0x130,4);SwapBytes(fresh+0x138,old+0x138,32);
   std::swap(p.Minimap,target.Minimap);
  }
  if(target.Scene)std::swap(p.Scene,target.Scene);
  if(target.Palettes){for(unsigned i=0;i<72;++i)std::swap(p.Palettes[i],target.Palettes[i]);std::swap(p.Palettes,target.Palettes);}
 }
 p.Palette=nullptr;target.Palette=nullptr;
 // An art reload must not release a live modal or cinematic suspension.
 p.State4e8=target.State4e8;
 std::swap(target,p);Bind(target);Bind(p);return true;
}
}

namespace engine::ui {
std::int32_t& Input_Disable_Count(){
 // The native input counter is the radar manager's disable field.
 static_assert(offsetof(graphics::Radar_Manager,State4e8)==0x4e8);
 return *graphics::Radar_Field<std::int32_t,0x4e8>();
}
}
