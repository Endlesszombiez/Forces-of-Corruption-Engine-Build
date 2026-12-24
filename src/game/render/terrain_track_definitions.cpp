#include "terrain_track_definitions.hpp"
#include "game/leaf/leaf_api.hpp"
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <limits>
#include <stdexcept>
#include <utility>
namespace engine::graphics {
namespace {
constexpr Track_Property_Descriptor Properties[]={
 {"texture_name",0x17,0,0x28,0},{"width",8,0,0x20,0},{"opacity",8,0,0x48,0},
 {"segment_length",8,0,0x4c,0},{"Render_Mode",0x17,0,0x50,0},
 {"fade_begin_distance",8,0,0x74,0},{"fade_end_distance",8,0,0x78,0},
 {"fade_distance_per_second",8,0,0x7c,0},{"min_geometry_lod",8,0,0x70,0}};
std::unique_ptr<Track_Effect_Registry>& Owner(){static std::unique_ptr<Track_Effect_Registry> owner;return owner;}
void Text(game_stl::String& to,std::string_view from){
 if(from.size()==SIZE_MAX)throw std::length_error("Track definition text too long");game_stl::String fresh{{},from.size(),from.size()>15?from.size():15};
 if(from.size()>15)fresh.Pointer=static_cast<char*>(game_stl::Allocate_Bytes(from.size()+1));char* out=fresh.Capacity>15?fresh.Pointer:fresh.Buffer;
 if(from.size())std::memcpy(out,from.data(),from.size());out[from.size()]=0;game_stl::Tidy(&to);to=fresh;
}
std::string Upper(std::string_view input,bool bounded){std::string s(input);if(!bounded||s.size()<1024){s.resize(std::strlen(s.c_str()));for(auto& c:s)if(c>='a'&&c<='z')c=char(c-'a'+'A');}return s;}
std::uint32_t Hash(std::string_view name){auto upper=Upper(name,false);if(upper.size()>INT32_MAX)throw std::length_error("Track definition name too long");return leaf::crc32_bytes_Entry(upper.data(),std::uint32_t(upper.size()),0);}
void Scalars(Terrain_Track_Effect& to,const Terrain_Track_Effect& from){to.Path_Width=from.Path_Width;to.Opacity=from.Opacity;to.Spacing=from.Spacing;to.Detail=from.Detail;to.Fade_Start=from.Fade_Start;to.Fade_End=from.Fade_End;to.Speed=from.Speed;}
void Publish(Terrain_Track_Effect& to,Terrain_Track_Effect& from){std::swap(to.Name,from.Name);std::swap(to.Texture_Name,from.Texture_Name);std::swap(to.Mode_Name,from.Mode_Name);Scalars(to,from);}
Track_Definition_Ptr Definition(engine_xml::Document& doc){void* memory=foundation::Allocate(sizeof(Terrain_Track_Effect));try{return Track_Definition_Ptr(static_cast<Terrain_Track_Effect*>(Construct_Terrain_Track_Definition(memory,&doc)));}catch(...){foundation::Deallocate(memory);throw;}}
void Property(Terrain_Track_Effect& out,const engine_xml::Node& node){
 const auto key=Upper(node.Name?node.Name:"",true),value=Upper(node.Text?node.Text:"",true);if(value.empty())return;
 if(value=="TBD"){std::fprintf(stderr,"Track definition property %s is TBD\n",key.c_str());return;}
 if(!Assign_Terrain_Track_Property(out,key,value))std::fprintf(stderr,"Unprocessed track property %s in %s\n",key.c_str(),out.Name.c_str());
}
}
const Track_Property_Descriptor* Terrain_Track_Properties()noexcept{return Properties;}
Track_Property_Index* Build_Terrain_Track_Property_Index(){
 auto* out=static_cast<Track_Property_Index*>(foundation::Allocate(sizeof(Track_Property_Index)*std::size(Properties)));
 try{for(std::uint32_t i=0;i<std::size(Properties);++i)out[i]={Hash(Properties[i].Name),i};std::sort(out,out+std::size(Properties),[](const auto& a,const auto& b){return a.Hash<b.Hash;});return out;}catch(...){foundation::Deallocate(out);throw;}
}
bool Assign_Terrain_Track_Property(Terrain_Track_Effect& out,std::string_view input,std::string_view value){
 if(input.empty())return false;if(value.empty())return true;const auto key=Upper(input,false);
 for(const auto& p:Properties)if(Upper(p.Name,false)==key){
  auto* destination=reinterpret_cast<std::byte*>(&out)+p.Offset;
  if(p.Type==0x17)Text(*reinterpret_cast<game_stl::String*>(destination),value);
  else{const std::string terminated(value);*reinterpret_cast<float*>(destination)=float(std::strtod(terminated.c_str(),nullptr));}
  return true;
 }
 return false;
}

void Track_Definition_Delete::operator()(Terrain_Track_Effect* p)const noexcept{if(p){p->~Terrain_Track_Effect();foundation::Deallocate(p);}}
void* Track_Effect_Registry::operator new(std::size_t n){return foundation::Allocate(n);}void Track_Effect_Registry::operator delete(void* p)noexcept{foundation::Deallocate(p);}
Track_Effect_Registry::~Track_Effect_Registry(){Clear();game_stl::Tidy(&Filename);}
void Track_Effect_Registry::Clear(){Definitions.clear();Loaded=0;}
void Track_Effect_Registry::Reset(){Clear();game_stl::Tidy(&Filename);}
Track_Effect_Registry& Track_Effects(){auto& owner=Owner();if(!owner)owner.reset(new Track_Effect_Registry);return *owner;}
void Destroy_Track_Effects()noexcept{Owner().reset();}
void Parse_Terrain_Track_Definition(Terrain_Track_Effect& to,engine_xml::Document& doc){
 if(!doc.Root||!doc.Selected)throw std::invalid_argument("Missing track definition XML node");Terrain_Track_Effect next;
 Text(next.Name,{to.Name.c_str(),std::size_t(to.Name.Size)});Text(next.Texture_Name,{to.Texture_Name.c_str(),std::size_t(to.Texture_Name.Size)});Text(next.Mode_Name,{to.Mode_Name.c_str(),std::size_t(to.Mode_Name.Size)});Scalars(next,to);
 auto* root=doc.Selected;const char* name="";for(int i=0;i<root->Attributes.ActiveCount;++i)if(std::strcmp(root->Attributes.Vector[i].Key,"name")==0){name=root->Attributes.Vector[i].Value;break;}
 Text(next.Name,Upper(name?name:"",true));
 // Walk only this entry's subtree. No shared recursion-depth global and no
 // cursor mutation,even for deeply nested definitions or exceptional exits.
 for(auto* node=root;;){Property(next,*node);if(node->Children.ActiveCount>0){node=node->Children.Vector[0];continue;}
  while(node!=root&&node->SiblingIndex+1>=node->Parent->Children.ActiveCount)node=node->Parent;
  if(node==root)break;node=node->Parent->Children.Vector[node->SiblingIndex+1];
 }
 Publish(to,next);
}
void* Construct_Terrain_Track_Definition(void* memory,engine_xml::Document* doc){if(!memory)throw std::invalid_argument("Missing track definition storage");auto* p=::new(memory)Terrain_Track_Effect;try{if(doc)Parse_Terrain_Track_Definition(*p,*doc);return p;}catch(...){p->~Terrain_Track_Effect();throw;}}
bool Load_Terrain_Track_Definitions(Track_Effect_Registry& registry,const game_stl::String& filename){
 engine_xml::Document doc;struct Cleanup{engine_xml::Document& D;~Cleanup(){engine_xml::Clear(D);}}cleanup{doc};
 const std::string path(filename.c_str(),std::size_t(filename.Size));if(engine_xml::Load(doc,path,true)!=0)return false;
 Track_Effect_Registry staged;Text(staged.Filename,path);
 do{auto def=Definition(doc);auto key=Hash({def->Name.c_str(),std::size_t(def->Name.Size)});staged.Definitions.try_emplace(key,std::move(def));}while(engine_xml::Next(&doc)==0);
 // Same allocator/comparator;node transfer does not allocate. Duplicates stay
 // in staged and are destroyed,while preexisting definitions keep precedence.
 registry.Definitions.merge(staged.Definitions);std::swap(registry.Filename,staged.Filename);registry.Loaded=1;return true;
}
const Terrain_Track_Effect* Find_Terrain_Track_Definition(const Track_Effect_Registry& registry,std::string_view name){if(name.empty()||registry.Definitions.empty())return nullptr;const auto found=registry.Definitions.find(Hash(name));return found==registry.Definitions.end()?nullptr:found->second.get();}
Terrain_Track_Effect* Create_Terrain_Track_Effect(const Track_Effect_Registry& registry,std::string_view name,float detail){
 const auto* def=Find_Terrain_Track_Definition(registry,name);if(!def||!(detail>=def->Detail))return nullptr;
 void* memory=foundation::Allocate(sizeof(Terrain_Track_Effect));try{return static_cast<Terrain_Track_Effect*>(Construct_Terrain_Track_Effect(memory,*def));}catch(...){foundation::Deallocate(memory);throw;}
}
}
