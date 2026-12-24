#include "cursor_database.hpp"
#include "cursor_resources.hpp"
#include "game/xml/document.hpp"
#include "game/io/file_class.hpp"
#include "game/foundation/integer_parsing.hpp"
#include "game/foundation/string_case.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_wq/leaf_api_wq.hpp"
#include "game/leaf/leaf_wl/leaf_api_wl.hpp"
#include "game/leaf/leaf_we/leaf_api_we.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include "game/leaf/leaf_xb/leaf_api_xb.hpp"
#include "game/threading/thread_identity.hpp"
#include <cstdint>
namespace game {std::uint32_t crc32_bytes(const void*,std::uint32_t,std::uint32_t) noexcept;}
#include "core/hook.hpp"
#include <algorithm>
#include <array>
#include <cstdio>
#include <cstring>
namespace engine::input {
namespace {
struct Document {engine_xml::Document Value;~Document(){engine_xml::Clear(Value);}};
std::uint32_t Crc(const std::string& name){return game::crc32_bytes(name.data(),static_cast<std::uint32_t>(name.size()),0);}
std::string Upper(const char* name){std::string result=name?name:"";foundation::Uppercase(result.data());return result;}
void Read_Field(Cursor_Definition& entry,const engine_xml::Node& node){
 const char* value=node.Text;if(!value || !*value)return;
 if(std::strcmp(value,"TBD")==0){std::fprintf(stderr,"Mouse pointer %s: TBD property %s\n",entry.Name.c_str(),node.Name);return;}
 const auto key=Crc(Upper(node.Name));
 if(key==Crc("BASE_TEXTURE"))entry.Texture=value;
 else if(key==Crc("HOT_X"))entry.Hot_X=foundation::Parse_Integer(value);
 else if(key==Crc("HOT_Y"))entry.Hot_Y=foundation::Parse_Integer(value);
 else if(key==Crc("ANIM_FRAME_DELAY"))entry.Delay=foundation::Parse_Integer(value);
 else std::fprintf(stderr,"Mouse pointer %s: unknown property %s\n",entry.Name.c_str(),node.Name);
}
struct Configuration {
 std::array<game_stl::String,53> Textures;std::array<bool,53> Changed{};
 std::array<std::array<std::int32_t,3>,53> Values{};
 Configuration(){for(auto& text:Textures)game_stl::Construct_Empty(&text);}
 ~Configuration(){for(auto& text:Textures)game_stl::Tidy(&text);}
};
}
void Cursor_Database::Swap(Cursor_Database& other)noexcept{std::swap(Loaded,other.Loaded);Filename.swap(other.Filename);Entries.swap(other.Entries);Files.swap(other.Files);}
void Cursor_Database::Clear()noexcept{Cursor_Database empty;Swap(empty);}
std::size_t Cursor_Database::Count()const noexcept{
 if(!Loaded)return 0;
 for(std::size_t i=0;i<Entries.size();++i)for(std::size_t j=0;j<i;++j)if(Entries[i].Crc==Entries[j].Crc)return 0;
 return Entries.size();
}
Cursor_Database& Mouse_Database(){static Cursor_Database database;return database;}
const std::string& Mouse_Database_Filename(){static const std::string filename=".\\Data\\XML\\MousePointerFiles.xml";return filename;}
void Parse_Cursor_Definition(Cursor_Definition& entry,void* raw){
 if(!raw)return;auto* root=static_cast<engine_xml::Document*>(raw)->Selected;if(!root)return;
 entry.Name.clear();
 for(int i=0;i<root->Attributes.ActiveCount;++i)if(std::strcmp(root->Attributes.Vector[i].Key,"Name")==0){entry.Name=root->Attributes.Vector[i].Value;break;}
 entry.Crc=Crc(entry.Name);
 // Iterative preorder retains recursive field override order without global depth.
 auto* node=root;
 for(;;){Read_Field(entry,*node);if(node->Children.ActiveCount){node=node->Children.Vector[0];continue;}
  for(;;){if(node==root)return;auto* parent=node->Parent;const auto next=node->SiblingIndex+1;
   if(next<parent->Children.ActiveCount){node=parent->Children.Vector[next];break;}node=parent;
  }
 }
}
bool Load_Cursor_Database(Cursor_Database& database,const std::string& filename){
 Document list;if(engine_xml::Load(list.Value,filename,true))return false;
 Cursor_Database pending=database;pending.Filename=filename;pending.Files.clear();
 const auto& children=list.Value.Root->Children;
 for(int i=0;i<children.ActiveCount;++i){const char* text=children.Vector[i]->Text;if(!text)text="";
  const std::string name=text,path=std::string(".\\Data\\XML\\")+name;FileClass file(path);
  if(!file.Open(FILE_ACCESS_READ,false)){std::fprintf(stderr,"Missing mouse definition file %s\n",path.c_str());continue;}
  const auto crc=Crc(name);const auto stamp=file.Get_Date_Time();
  const auto found=std::find_if(pending.Files.begin(),pending.Files.end(),[&](const Cursor_File& v){return v.Crc==crc;});
  if(found==pending.Files.end())pending.Files.push_back({crc,name,stamp});else *found={crc,name,stamp};
 }
 std::sort(pending.Files.begin(),pending.Files.end(),[](const auto& a,const auto& b){return a.Crc<b.Crc;});
 for(const auto& file:pending.Files){Document definitions;if(engine_xml::Load(definitions.Value,std::string(".\\Data\\XML\\")+file.Name,true))return false;
  const auto& nodes=definitions.Value.Root->Children;
  for(int i=0;i<nodes.ActiveCount;++i){definitions.Value.Selected=nodes.Vector[i];Cursor_Definition definition;Parse_Cursor_Definition(definition,&definitions.Value);
   definition.Name=Upper(definition.Name.c_str());definition.Crc=Crc(definition.Name);pending.Entries.push_back(std::move(definition));
  }
 }
 pending.Loaded=true;database.Swap(pending);return true;
}
void Configure_Cursor_Mode(void* raw,const char* name,const char* texture,std::int32_t x,std::int32_t y,std::int32_t delay){
 auto& manager=*static_cast<Cursor_Manager*>(raw);if(manager.Initialized==1 || !name || !texture || x<0 || y<0 || delay<0)return;
 const auto index=Find_Cursor_Mode(raw,name);if(index>=53)return;
 auto& entry=manager.Records[index];leaf::Assign_String_TA(&entry.Texture,texture,std::strlen(texture));entry.Hotspot_X=x;entry.Hotspot_Y=y;entry.Delay=delay;
}
bool Apply_Cursor_Database(const Cursor_Database& database,void* raw){
 auto& manager=*static_cast<Cursor_Manager*>(raw);if(manager.Initialized==1)return false;
 Configuration pending;
 for(std::size_t n=0;n<database.Count();++n){const auto& source=database.Entries[n];if(source.Hot_X<0 || source.Hot_Y<0 || source.Delay<0)continue;
  const auto i=Find_Cursor_Mode(raw,source.Name.c_str());if(i>=53)continue;
  leaf::Assign_String_TA(&pending.Textures[i],source.Texture.c_str(),source.Texture.size());pending.Values[i]={source.Hot_X,source.Hot_Y,source.Delay};pending.Changed[i]=true;
 }
 for(unsigned i=0;i<53;++i)if(pending.Changed[i]){auto& entry=manager.Records[i];std::swap(entry.Texture,pending.Textures[i]);entry.Hotspot_X=pending.Values[i][0];entry.Hotspot_Y=pending.Values[i][1];entry.Delay=pending.Values[i][2];}
 return true;
}
bool Reload_Cursor_Database(Cursor_Database& database,void* raw){
 Cursor_Database pending;if(!Load_Cursor_Database(pending,database.Filename))return false;
 auto& manager=*static_cast<Cursor_Manager*>(raw);
 // Live reload changes numeric configuration only; loaded frame textures survive.
 for(const auto& source:pending.Entries){if(source.Name.empty() || source.Hot_X<0 || source.Hot_Y<0 || source.Delay<0)continue;
  const auto i=Find_Cursor_Mode(raw,source.Name.c_str());if(i>=53)continue;auto& target=manager.Records[i];target.Hotspot_X=source.Hot_X;target.Hotspot_Y=source.Hot_Y;target.Delay=source.Delay;
 }
 database.Swap(pending);return true;
}
void Initialize_Configured_Cursors(const Cursor_Database& database,void* raw){
 auto& manager=*static_cast<Cursor_Manager*>(raw);if(manager.Initialized==1)Stop_Cursor_Resources(raw);
 Apply_Cursor_Database(database,raw);Initialize_Cursor_Resources(raw);
 Request_Cursor_Visibility(raw,0,*engine::threading::Main_Id_Field<std::uint32_t>());
}
}
namespace leaf {
std::uint8_t Load_Mouse_Database_WQ(void* raw,const void* filename){return engine::input::Load_Cursor_Database(*static_cast<engine::input::Cursor_Database*>(raw),*static_cast<const std::string*>(filename));}
void* Construct_Mouse_Database_WL(void* raw,void* cursor){auto* entry=::new(raw) engine::input::Cursor_Definition{};try{engine::input::Parse_Cursor_Definition(*entry,cursor);}catch(...){entry->~Cursor_Definition();throw;}return raw;}
void Parse_Mouse_Database_WE(void* raw,void* cursor){engine::input::Parse_Cursor_Definition(*static_cast<engine::input::Cursor_Definition*>(raw),cursor);}
void Set_Pointer_Mode_TY(void* raw,const char* name,const char* texture,std::int32_t x,std::int32_t y,std::int32_t delay){engine::input::Configure_Cursor_Mode(raw,name,texture,x,y,delay);}
std::uint32_t Reload_Mouse_Database_XB(void* raw){return engine::input::Reload_Cursor_Database(*static_cast<engine::input::Cursor_Database*>(raw),engine::input::Get_Cursor_Manager());}
void Destroy_Identity_Registry_ADB(){engine::input::Mouse_Database().Clear();}
}
REIMPL_REPLACE(0x14048b8a0,leaf::Load_Mouse_Database_WQ);
REIMPL_REPLACE(0x140607720,leaf::Construct_Mouse_Database_WL);
REIMPL_REPLACE(0x140607770,leaf::Parse_Mouse_Database_WE);
REIMPL_REPLACE(0x140262a00,leaf::Set_Pointer_Mode_TY);
REIMPL_REPLACE(0x14048b4c0,leaf::Reload_Mouse_Database_XB);
REIMPL_REPLACE(0x1407f3070,leaf::Destroy_Identity_Registry_ADB);
