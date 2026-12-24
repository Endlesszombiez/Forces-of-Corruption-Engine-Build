#include <string>
#include "bitfield_enums.hpp"
#include "identity_map.hpp"
#include "thread_text.hpp"
#include "game/foundation/scanning.hpp"
#include "game/leaf/leaf_qj/leaf_api_qj.hpp"
#include "game/leaf/leaf_xp/leaf_api_xp.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include <cmath>
#include <limits>
#include <stdexcept>
namespace leaf_ds {
std::uint64_t DynamicBitfieldConversionClass_Read_Qword(void*,const void*,std::uint64_t*);
std::uintptr_t DynamicBitfieldConversionClass_Forward_Then_Return(void*,std::uintptr_t,std::uintptr_t);
}
std::int64_t Name_Hash_Schrage(std::uint64_t,const std::string*);
#include "enum_conversion.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_jk/leaf_api_jk.hpp"
#include "game/leaf/leaf_kp/leaf_api_kp.hpp"
#include "game/leaf/leaf_xs/leaf_api_xs.hpp"
#include "game/leaf/leaf_vb/leaf_api_vb.hpp"
#include "game/leaf/leaf_vu/leaf_api_vu.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/xml/document.hpp"
#include "integer_parsing.hpp"
#include "core/hook.hpp"
#include <memory>
#include <string>
namespace foundation {
namespace {
void* Reverse(void* self,void* out,std::int32_t id){leaf::Lookup_String_Or_Bad_Value_KP(self,out,id);return out;}
void* Table[]={reinterpret_cast<void*>(Destroy_UInt_Enum),reinterpret_cast<void*>(leaf::Get_Named_Integer_Output_XS),reinterpret_cast<void*>(Reverse),reinterpret_cast<void*>(leaf::Get_Named_Integer_XS),reinterpret_cast<void*>(leaf::Resolve_Enum_Thunk_VB),reinterpret_cast<void*>(Reverse)};
template<class M,class Tidy>void Destroy_Map(M& map,Tidy tidy){
 if(!map.Head)return;
 game_stl::Deallocate_Bytes(map.BucketsBegin,(map.BucketsCapacity-map.BucketsBegin)*8);
 auto* head=map.Head;for(auto* p=head->Next;p!=head;){auto* next=p->Next;tidy(p);Deallocate_Sized(p,0x38);p=next;}Deallocate_Sized(head,0x38);map={};
}
struct Owned_Text {game_stl::String Value;Owned_Text(){game_stl::Construct_Empty(&Value);}~Owned_Text(){game_stl::Tidy(&Value);}};
struct Free_Enum {void operator()(void* p)const{if(p)Destroy_UInt_Enum(p,1);}};
struct Document {engine_xml::Document Value;~Document(){engine_xml::Clear(Value);}};
struct Surface_State {
 void* Value=nullptr;
 Surface_State(){Initialize_Conversion_Names();}
 ~Surface_State(){if(Value)Destroy_UInt_Enum(Value,1);}
};
}
void Install_UInt_Enum_Table(void* self) noexcept{*static_cast<void**>(self)=Table;}
void* Construct_UInt_Enum(void* self,const game_stl::String* name){
 auto* p=static_cast<UInt_Enum*>(self);p->IDs={};p->Names={};
 leaf::Construct_UInt_Conversion_QP(p,name);Install_UInt_Enum_Table(p);
 try{p->IDs.Construct();p->Names.Construct();p->Maximum=0;}
 catch(...){Destroy_Map(p->Names,[](auto* n){game_stl::Tidy(&n->Key);});Destroy_Map(p->IDs,[](auto* n){game_stl::Tidy(&n->Value);});leaf::Unregister_DatabaseUInt_JK(p);throw;}
 return p;
}
void* Destroy_UInt_Enum(void* self,std::uint32_t flags){
 auto* p=static_cast<UInt_Enum*>(self);
 Destroy_Map(p->Names,[](auto* n){game_stl::Tidy(&n->Key);});Destroy_Map(p->IDs,[](auto* n){game_stl::Tidy(&n->Value);});leaf::Unregister_DatabaseUInt_JK(p);if(flags&1)Deallocate_Sized(p,0x90);return p;
}
void* Load_UInt_Enum(const game_stl::String* prefix,const game_stl::String* name){
 auto* raw=static_cast<UInt_Enum*>(Allocate(sizeof(UInt_Enum)));
 try{Construct_UInt_Enum(raw,name);}catch(...){Deallocate(raw);throw;}
 std::unique_ptr<void,Free_Enum> result(raw);
 const std::string path=std::string(prefix->c_str(),prefix->Size)+std::string(name->c_str(),name->Size)+".XML";
 Document document;auto status=static_cast<std::int32_t>(engine_xml::Load(document.Value,path,true));
 if(status<0){leaf::Debug_Printf_RZ("Error: can't open XML file %s\012",path.c_str());leaf::Debug_Printf_RZ("Error: Can't create database data from file %s\012",path.c_str());return nullptr;}
 std::uint32_t next=0;
 while(status==0){
  std::string key,value;leaf::Xml_Cursor_Get_Name(&document.Value,&key);leaf::Xml_Cursor_Get_Text(&document.Value,&value);
  Owned_Text token;leaf::Assign_String_TA(&token.Value,key.c_str(),key.size());
  const auto id=value.empty()?next:static_cast<std::uint32_t>(Parse_Integer(value.c_str()));
  if(!leaf::Register_Enum_Name_VU(raw,static_cast<std::int32_t>(id),&token.Value)){leaf::Debug_Printf_RZ("ERROR: couldn't add enum entry (%s) with value %x to enum %s",key.c_str(),id,name->c_str());return nullptr;}
  ++next;status=static_cast<std::int32_t>(leaf::Xml_Cursor_Next_Sibling(&document.Value));
 }
 return result.release();
}
void* Load_Surface_Enum(const game_stl::String* prefix,const game_stl::String* name){return Load_UInt_Enum(prefix,name);}
namespace {
struct Startup_Enums {
 void* Values[3]{};
 Startup_Enums(){Initialize_Conversion_Names();}
 ~Startup_Enums(){for(auto p:Values)if(p)Destroy_UInt_Enum(p,1);}
};
Startup_Enums& Startup_Enum_State(){static Startup_Enums state;return state;}
}
void*& Startup_Enum_Slot(Startup_Enum kind){return Startup_Enum_State().Values[static_cast<unsigned>(kind)];}
void Destroy_Startup_Enums() noexcept{for(auto& p:Startup_Enum_State().Values)if(p){Destroy_UInt_Enum(p,1);p=nullptr;}}
bool Initialize_Startup_Enum(Startup_Enum kind){
 auto& slot=Startup_Enum_Slot(kind);if(slot)return true;
 const char* labels[]={"AIGoalCategoryType","PerceptionTokenType","ObjectWeatherCategoryType"};
 Owned_Text prefix,name;const char path[]=".\\Data\\XML\\Enum\\";
 leaf::Assign_String_TA(&prefix.Value,path,sizeof(path)-1);const auto* label=labels[static_cast<unsigned>(kind)];leaf::Assign_String_TA(&name.Value,label,std::strlen(label));
 slot=Load_UInt_Enum(&prefix.Value,&name.Value);return slot!=nullptr;
}
void*& Surface_Enum_Slot(){static Surface_State state;return state.Value;}
bool Initialize_Surface_Enum(){
 auto& slot=Surface_Enum_Slot();Owned_Text prefix,name;
 const char path[]=".\\Data\\XML\\Enum\\";const char label[]="SurfaceFXTriggerType";
 leaf::Assign_String_TA(&prefix.Value,path,sizeof(path)-1);leaf::Assign_String_TA(&name.Value,label,sizeof(label)-1);
 slot=Load_Surface_Enum(&prefix.Value,&name.Value);return slot!=nullptr;
}
}
REIMPL_REPLACE(0x1401d9640,foundation::Destroy_UInt_Enum);

namespace foundation {
namespace {
using Wide_ID_Map=HashMapLayout<std::uint64_t,game_stl::String>;
std::uint64_t Wide_Hash(std::uint64_t key){const auto x=(static_cast<std::uint32_t>(key)^0xdeadbeefu)&0x7fffffffu;auto h=static_cast<std::int32_t>((x%127773)*16807-(x/127773)*2836);if(h<0)h+=0x7fffffff;return static_cast<std::uint64_t>(h);}
Wide_ID_Map::Node* Wide_Find(Wide_ID_Map& map,std::uint64_t key){auto** b=map.BucketsBegin+(Wide_Hash(key)&map.Mask)*2;auto* n=b[1];if(n==map.Head)return n;while(n->Key>key){if(n==b[0])return map.Head;n=n->Prev;}return n->Key==key?n:map.Head;}
template<class Map>void Unlink_Enum_Node(Map& map,typename Map::Node* node,std::uint64_t hash){auto** b=map.BucketsBegin+(hash&map.Mask)*2;if(b[0]==node && b[1]==node)b[0]=b[1]=map.Head;else if(b[0]==node)b[0]=node->Next;else if(b[1]==node)b[1]=node->Prev;node->Prev->Next=node->Next;node->Next->Prev=node->Prev;--map.Size;}
Wide_ID_Map::Node* Insert_Wide_ID(Wide_ID_Map& map,std::uint64_t value,const game_stl::String& name){
 if(map.Size==0x492492492492492ULL)throw std::length_error("uint64 enum map");
 auto* n=static_cast<Wide_ID_Map::Node*>(Allocate(sizeof(Wide_ID_Map::Node)));game_stl::Construct_Empty(&n->Value);n->Key=value;
 try{leaf::Assign_String_TA(&n->Value,name.c_str(),name.Size);
  if(static_cast<float>(map.Size+1)/static_cast<float>(map.MaxIndex)>map.MaxLoadFactor){auto needed=static_cast<std::uint64_t>(std::ceil(static_cast<float>(map.Size+1)/map.MaxLoadFactor));if(needed<8)needed=8;auto growth=map.MaxIndex<512?map.MaxIndex*8:map.MaxIndex;if(growth<needed)growth=needed;rebuild_identity_buckets(reinterpret_cast<IdentityMap*>(&map),growth);}
 }catch(...){game_stl::Tidy(&n->Value);Deallocate(n);throw;}
 auto** b=map.BucketsBegin+(Wide_Hash(value)&map.Mask)*2;auto* before=map.Head;
 if(b[1]!=map.Head){auto* at=b[1];while(value<at->Key){if(at==b[0]){before=at;break;}at=at->Prev;}if(before==map.Head)before=at->Next;}
 auto* previous=before->Prev;n->Next=before;n->Prev=previous;previous->Next=n;before->Prev=n;++map.Size;
 if(b[0]==map.Head)b[0]=b[1]=n;else if(b[0]==before)b[0]=n;else if(b[1]==previous)b[1]=n;return n;
}
struct Name_Position {void* Next;void* Found;};
auto* Find_Wide_Name(UInt64_Enum* p,const game_stl::String& normalized){Name_Position pos{};const auto hash=Name_Hash_Schrage(0,reinterpret_cast<const std::string*>(&normalized));leaf::Find_String_Hash_Position_KO(&p->Names,&pos,&normalized,static_cast<std::uint64_t>(hash));return pos.Found?static_cast<HashMapLayout<game_stl::String,std::uint64_t>::Node*>(pos.Found):p->Names.Head;}
void* Wide_Table[]={reinterpret_cast<void*>(Destroy_UInt_Enum),reinterpret_cast<void*>(leaf_ds::DynamicBitfieldConversionClass_Read_Qword),reinterpret_cast<void*>(leaf_ds::DynamicBitfieldConversionClass_Forward_Then_Return),reinterpret_cast<void*>(leaf::Lookup_Category_XP),reinterpret_cast<void*>(Parse_UInt64_Mask),reinterpret_cast<void*>(Format_UInt64_Mask)};
struct Object_Bitfield_Owner {void* Slots[2]{};Object_Bitfield_Owner(){Initialize_Conversion_Names();}~Object_Bitfield_Owner(){for(auto* p:Slots)if(p)Destroy_UInt_Enum(p,1);}};
Object_Bitfield_Owner& Object_Bitfields(){static Object_Bitfield_Owner state;return state;}
}
void Rollback_UInt_Enum_Name(UInt_Enum& owner,void* value,std::uint64_t hash) noexcept{
 auto* node=static_cast<decltype(owner.Names)::Node*>(value);
 Unlink_Enum_Node(owner.Names,node,hash);game_stl::Tidy(&node->Key);Deallocate(node);
}
void* Construct_UInt64_Enum(void* self,const game_stl::String* name){
 auto* p=static_cast<UInt64_Enum*>(self);p->IDs={};p->Names={};leaf::Construct_UInt_Conversion_QP(p,name);p->Table=Wide_Table;
 try{p->IDs.Construct();p->Names.Construct();p->Maximum=0;}
 catch(...){Destroy_Map(p->Names,[](auto* n){game_stl::Tidy(&n->Key);});Destroy_Map(p->IDs,[](auto* n){game_stl::Tidy(&n->Value);});leaf::Unregister_DatabaseUInt_JK(p);throw;}return p;
}
bool Register_UInt64_Enum(void* self,std::uint64_t value,const game_stl::String* input){
 auto* p=static_cast<UInt64_Enum*>(self);auto* normalized=Uppercase_Thread_Text(Trim_Thread_Text(input->c_str()));
 if(Find_Wide_Name(p,*normalized)!=p->Names.Head){leaf::Debug_Printf_RZ("ERROR: enum entry (%s) already exists!\012",input->c_str());return false;}
 if(Wide_Find(p->IDs,value)!=p->IDs.Head)return false;
 auto* n=Insert_Wide_ID(p->IDs,value,*input);
 try{struct Named{game_stl::String Key;std::uint64_t Value;};Named named{*normalized,value};Name_Position result{};leaf::Insert_String_Pointer_QJ(&p->Names,&result,&named);}
 catch(...){Unlink_Enum_Node(p->IDs,n,Wide_Hash(value));game_stl::Tidy(&n->Value);Deallocate(n);throw;}
 if(value>p->Maximum)p->Maximum=value;return true;
}
bool Lookup_UInt64_Enum(void* self,const game_stl::String* input,std::uint64_t* output){auto* p=static_cast<UInt64_Enum*>(self);auto* normalized=Uppercase_Thread_Text(Trim_Thread_Text(input->c_str()));auto* n=Find_Wide_Name(p,*normalized);if(n==p->Names.Head)return false;*output=n->Value;return true;}
std::uint32_t Parse_UInt64_Mask(void* self,const void* input,std::uint64_t* output){
 const auto saved=*output;*output=0;const auto* text=static_cast<const game_stl::String*>(input);Owned_Text copy;leaf::Assign_String_TA(&copy.Value,text->c_str(),std::strlen(text->c_str()));
 auto* cursor=const_cast<char*>(copy.Value.c_str());bool valid=true;
 while(*cursor){while(*cursor && std::strchr("| ,\t\n",*cursor))++cursor;if(!*cursor)break;auto* start=cursor;while(*cursor && !std::strchr("| ,\t\n",*cursor))++cursor;if(*cursor)*cursor++=0;
  Owned_Text name;leaf::Assign_String_TA(&name.Value,start,std::strlen(start));std::uint64_t bits=0;if(!Lookup_UInt64_Enum(self,&name.Value,&bits))valid=false;*output|=bits;
 }if(!valid)*output=saved;return valid;
}
void* Format_UInt64_Mask(void* self,void* result,std::uint64_t mask){
 auto* p=static_cast<UInt64_Enum*>(self);auto* out=static_cast<game_stl::String*>(result);game_stl::Construct_Empty(out);Owned_Text text;bool previous=false;
 auto append=[&](const char* data,std::uint64_t size){if(size>text.Value.Capacity-text.Value.Size)leaf::Grow_String_Append_SW(&text.Value,size,0,data,size);else{auto* to=const_cast<char*>(text.Value.c_str());std::memcpy(to+text.Value.Size,data,size);text.Value.Size+=size;to[text.Value.Size]=0;}};
 for(std::uint64_t bit=1;mask;mask>>=1,bit+=bit)if(mask&1){if(previous)append(" | ",3);auto* n=Wide_Find(p->IDs,bit);if(n!=p->IDs.Head)append(n->Value.c_str(),n->Value.Size);else append("-BAD VALUE-",11);previous=true;}
 *out=text.Value;game_stl::Construct_Empty(&text.Value);return result;
}
void* Load_UInt64_Enum(const game_stl::String* prefix,const game_stl::String* name){
 auto* raw=static_cast<UInt64_Enum*>(Allocate(sizeof(UInt64_Enum)));try{Construct_UInt64_Enum(raw,name);}catch(...){Deallocate(raw);throw;}std::unique_ptr<void,Free_Enum> result(raw);
 const std::string path=std::string(prefix->c_str(),prefix->Size)+std::string(name->c_str(),name->Size)+".XML";Document document;auto status=static_cast<std::int32_t>(engine_xml::Load(document.Value,path,true));
 if(status<0){leaf::Debug_Printf_RZ("Error - can't open XML file %s\012",path.c_str());leaf::Debug_Printf_RZ("Error: Can't create database data from file %s\012",path.c_str());return nullptr;}
 std::uint32_t remaining=64;while(status==0){if(!remaining){leaf::Debug_Printf_RZ("Error - too many entries for bitfield %s, max_bits: %d\012",name->c_str(),64);return nullptr;}
  std::string key,value;leaf::Xml_Cursor_Get_Name(&document.Value,&key);leaf::Xml_Cursor_Get_Text(&document.Value,&value);Owned_Text token;leaf::Assign_String_TA(&token.Value,key.c_str(),key.size());std::uint64_t bits=remaining;
  if(!value.empty()){bits=0;scanning::Narrow(value.c_str(),"%llx",&bits);}if(!Register_UInt64_Enum(raw,bits,&token.Value)){leaf::Debug_Printf_RZ("ERROR: couldn't add enum entry (%s) with value %x to enum %s",key.c_str(),static_cast<std::uint32_t>(bits),name->c_str());return nullptr;}
  --remaining;status=static_cast<std::int32_t>(leaf::Xml_Cursor_Next_Sibling(&document.Value));
 }return result.release();
}
void*& Object_Bitfield_Slot(Object_Bitfield kind){return Object_Bitfields().Slots[static_cast<unsigned>(kind)];}
bool Initialize_Object_Bitfield(Object_Bitfield kind){auto& slot=Object_Bitfield_Slot(kind);if(slot)return true;Owned_Text prefix,name;leaf::Assign_String_TA(&prefix.Value,".\\Data\\XML\\Enum\\",16);const char* label=kind==Object_Bitfield::Category?"GameObjectCategoryType":"GameObjectPropertiesType";leaf::Assign_String_TA(&name.Value,label,std::strlen(label));slot=Load_UInt64_Enum(&prefix.Value,&name.Value);return slot!=nullptr;}
void Destroy_Object_Bitfields(){for(auto& slot:Object_Bitfields().Slots){auto* p=slot;slot=nullptr;if(p)Destroy_UInt_Enum(p,1);}}
}
