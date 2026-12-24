#include "sfx_parser.hpp"
#include "game/core/debug.hpp"
#include "game/foundation/string_records.hpp"
#include "game/foundation/string_case.hpp"
#include "game/foundation/integer_parsing.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_ks/leaf_api_ks.hpp"
#include "game/leaf/leaf_kq/leaf_api_kq.hpp"
#include "game/leaf/leaf_vo/leaf_api_vo.hpp"
#include "game/leaf/leaf_vr/leaf_api_vr.hpp"
#include "game/leaf/leaf_api.hpp"
#include "core/hook.hpp"
#include <algorithm>
#include <array>
#include <cstdlib>
#include <cstring>
#include <string>
namespace audio {
namespace {
constexpr SFXProperty properties[]={
 {"Is_Preset",0x0,0,0x28,0},
 {"Use_Preset",0x17,0,0x30,0},
 {"Samples",0x1b,0,0x58,0},
 {"Pre_Samples",0x1b,0,0x70,0},
 {"Post_Samples",0x1b,0,0x88,0},
 {"Text_ID",0x1b,0,0xa0,0},
 {"Play_Sequentially",0x0,0,0x50,0},
 {"Priority",0x2,0,0xb8,0},
 {"Probability",0x4,0,0xb9,0},
 {"Play_Count",0x3,0,0xba,0},
 {"Loop_Fade_In_Seconds",0x8,0,0xbc,0},
 {"Loop_Fade_Out_Seconds",0x8,0,0xc0,0},
 {"Max_Instances",0x3,0,0xc4,0},
 {"Min_Volume",0x4,0,0xc5,0},
 {"Max_Volume",0x4,0,0xc6,0},
 {"Min_Pitch",0x2,0,0xc7,0},
 {"Max_Pitch",0x2,0,0xc8,0},
 {"Min_Pan2D",0x2,0,0xc9,0},
 {"Max_Pan2D",0x2,0,0xca,0},
 {"Min_Predelay",0x5,0,0xcc,0},
 {"Max_Predelay",0x5,0,0xd0,0},
 {"Min_Postdelay",0x5,0,0xd4,0},
 {"Max_Postdelay",0x5,0,0xd8,0},
 {"Volume_Saturation_Distance",0x8,0,0xdc,0},
 {"Kills_Previous_Object_SFX",0x0,0,0xe0,0},
 {"Overlap_Test",0x17,0,0xe8,0},
 {"Localize",0x0,0,0x2f,0},
 {"Is_2D",0x0,0,0x2a,0},
 {"Is_3D",0x0,0,0x29,0},
 {"Is_GUI",0x0,0,0x2b,0},
 {"Is_HUD_VO",0x0,0,0x2c,0},
 {"Is_Unit_Response_VO",0x0,0,0x2d,0},
 {"Is_Ambient_VO",0x0,0,0x2e,0},
 {"Chained_SFXEvent",0x1f,0,0x110,0}};
static_assert(std::size(properties)==SFX_Property_Count);
std::uint32_t Hash(std::string_view name){std::string upper(name);foundation::Uppercase(upper.data());return leaf::crc32_bytes_Entry(upper.c_str(),static_cast<std::uint32_t>(std::strlen(upper.c_str())),0);}
const auto& Hashes(){static const auto hashes=[]{std::array<std::uint32_t,SFX_Property_Count> out{};for(unsigned i=0;i<out.size();++i)out[i]=Hash(properties[i].Name);return out;}();return hashes;}
struct OwnedDefinition {
 alignas(SFXDefinition) unsigned char Storage[sizeof(SFXDefinition)];
 SFXDefinition& Value(){return *reinterpret_cast<SFXDefinition*>(Storage);}
 explicit OwnedDefinition(std::int32_t id){Initialize_SFX_Definition(Storage,id);}
 ~OwnedDefinition(){leaf::Destroy_Named_Sound_Owner_KS(Storage);}
};
void Assign(game_stl::String& to,std::string_view value){leaf::Assign_String_TA(&to,value.data(),value.size());}
void Apply_Node(SFXDefinition& target,const engine_xml::Node& node,void* presets){
 const std::string_view key=node.Name?node.Name:"",value=node.Text?node.Text:"";
 if(value.empty())return;
 if(value=="TBD"){Debug_Printf("Warning: SFXEventClass::Parse_Database_Entry() - %s key %s value is TBD.\n",target.Name.c_str(),node.Name);return;}
 if(key=="Use_Preset"){
  auto* preset=presets?static_cast<SFXDefinition*>(leaf::Find_Name_Hash_KQ(presets,node.Text)):nullptr;
  if(preset){
   const std::string name(target.Name.c_str(),static_cast<std::size_t>(target.Name.Size));const auto crc=target.NameHash;
   Assign_SFX_Definition(&target,preset);Assign(target.Name,name);target.NameHash=crc;
   reinterpret_cast<std::uint8_t*>(&target.Flags)[0]=0;
  }
 }
 if(!Assign_SFX_Property(target,key,value))Debug_Printf("Warning: SFXEventClass::Parse_Database_Entry() - Unprocessed entry '%s' in object '%s'.\n",node.Name,target.Name.c_str());
}
}
const SFXProperty* SFX_Properties() noexcept{return properties;}
SFXPropertyIndex* Build_SFX_Property_Index(){
 auto* result=static_cast<SFXPropertyIndex*>(game_stl::Allocate_Bytes(sizeof(SFXPropertyIndex)*SFX_Property_Count));
 try{for(unsigned i=0;i<SFX_Property_Count;++i)result[i]={Hashes()[i],i};std::sort(result,result+SFX_Property_Count,[](auto a,auto b){return a.Hash<b.Hash;});return result;}
 catch(...){game_stl::Deallocate_Bytes(result,sizeof(SFXPropertyIndex)*SFX_Property_Count);throw;}
}
bool Assign_SFX_Property(SFXDefinition& out,std::string_view key,std::string_view value,bool clear){
 if(key.empty())return false;if(value.empty())return true;
 const auto hash=Hash(key);const SFXProperty* property=nullptr;
 for(unsigned i=0;i<SFX_Property_Count;++i)if(Hashes()[i]==hash){property=properties+i;break;}
 if(!property)return false;
 auto* destination=reinterpret_cast<unsigned char*>(&out)+property->Offset;
 const std::string text(value);const char* input=text.c_str();
 switch(property->Kind){
 case 0:*destination=(value=="1" || input[0]=='Y'||input[0]=='y'||input[0]=='T'||input[0]=='t');break;
 case 2:case 3:*destination=static_cast<std::uint8_t>(foundation::Parse_Integer(input));break;
 case 4:*destination=(std::min)(static_cast<std::uint8_t>(foundation::Parse_Integer(input)),std::uint8_t{100});break;
 case 5:{const auto n=foundation::Parse_Integer(input);std::memcpy(destination,&n,4);break;}
 case 8:{const auto n=static_cast<float>(std::atof(input));std::memcpy(destination,&n,4);break;}
 case 0x17:Assign(*reinterpret_cast<game_stl::String*>(destination),value);break;
 case 0x1b:{
  auto& strings=*reinterpret_cast<foundation::StringRecordVector*>(destination);
  if(clear){for(auto* p=strings.First;p!=strings.Last;++p)game_stl::Tidy(p);strings.Last=strings.First;}
  if(value.size()>=8192)break;
  const std::string_view tokens(input);std::size_t start=tokens.find_first_not_of(" \t,\n\r");
  while(start!=std::string_view::npos){auto end=tokens.find_first_of(" \t,\n\r",start);if(end==std::string_view::npos)end=tokens.size();foundation::Append_String_Record(strings,tokens.data()+start,end-start);start=tokens.find_first_not_of(" \t,\n\r",end);}
  break;
 }
 case 0x1f:Set_SFX_Reference_Name(destination,text);break;
 default:std::abort();
 }
 return true;
}
void Parse_SFX_Definition(SFXDefinition& out,engine_xml::Document& document,void* presets){
 OwnedDefinition stage(out.Id);Assign_SFX_Definition(&stage.Value(),&out);auto* root=document.Selected;
 const char* name="";if(root)for(int i=0;i<root->Attributes.ActiveCount;++i)if(std::strcmp(root->Attributes.Vector[i].Key,"Name")==0){name=root->Attributes.Vector[i].Value;break;}
 Assign(stage.Value().Name,name);stage.Value().NameHash=leaf::crc32_bytes_Entry(name,static_cast<std::uint32_t>(std::strlen(name)),0);
 if(root)for(auto* node=root;;){
  Apply_Node(stage.Value(),*node,presets);
  if(node->Children.ActiveCount>0){node=node->Children.Vector[0];continue;}
  while(node!=root && node->SiblingIndex+1>=node->Parent->Children.ActiveCount)node=node->Parent;
  if(node==root)break;node=node->Parent->Children.Vector[node->SiblingIndex+1];
 }
 Exchange_SFX_Definitions(out,stage.Value());
}
}
namespace leaf {
void Parse_SFX_Event_VO(void* self,void* cursor,void* presets){if(cursor)audio::Parse_SFX_Definition(*static_cast<audio::SFXDefinition*>(self),*static_cast<engine_xml::Document*>(cursor),presets);}
void* Construct_SFX_Definition_VR(void* self,void* cursor,void* presets,std::int32_t id){
 audio::Initialize_SFX_Definition(self,id);
 try{if(cursor){Parse_SFX_Event_VO(self,cursor,presets);static_cast<audio::SFXDefinition*>(self)->Id=id;}audio::Normalize_SFX_Definition(self);return self;}
 catch(...){Destroy_Named_Sound_Owner_KS(self);throw;}
}
}
namespace {
std::uint64_t Dispatch_SFX_Property(void*,std::uint64_t key,std::uint64_t value,std::uint64_t target,std::uint64_t,bool clear){
 const auto& k=*reinterpret_cast<const game_stl::String*>(key);const auto& v=*reinterpret_cast<const game_stl::String*>(value);
 return audio::Assign_SFX_Property(*reinterpret_cast<audio::SFXDefinition*>(target),{k.c_str(),static_cast<std::size_t>(k.Size)},{v.c_str(),static_cast<std::size_t>(v.Size)},clear);
}
}
REIMPL_REPLACE(0x140519970,Dispatch_SFX_Property);
REIMPL_REPLACE(0x140522910,leaf::Parse_SFX_Event_VO);
REIMPL_REPLACE(0x140522010,leaf::Construct_SFX_Definition_VR);
