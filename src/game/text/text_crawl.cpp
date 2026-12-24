#include "text_crawl.hpp"
#include "text_record.hpp"
#include "game/modes/mode_vectors.hpp"
#include "game/foundation/memory.hpp"
#include "game/foundation/property_registry.hpp"
#include "game/foundation/string_case.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_tm/leaf_api_tm.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_lh/leaf_api_lh.hpp"
#include "game/leaf/leaf_rj/leaf_api_rj.hpp"
#include "game/core/debug.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_ap/leaf_api_ap.hpp"
#include "game/xml/document.hpp"
#include <memory>
#include <atomic>
#include <string>
#include <cstring>
#include <stdexcept>
#include "game/leaf/leaf_api.hpp"
namespace leaf {void Select_Text_Crawl_Language(void*,std::int32_t);}
namespace game {std::uint32_t crc32_bytes(const void*,std::uint32_t,std::uint32_t) noexcept;}
namespace engine::text {
namespace {
using Links=foundation::StringTreeLinks;
int dataDepth=0,crawlDepth=0;
struct Free {void operator()(void* p)const noexcept{foundation::Deallocate(p);}};
struct DeleteData {void operator()(Crawl_Data* p)const{if(p){Destroy_Crawl_Data(p);foundation::Deallocate_Sized(p,0x198);}}};
struct DeleteCrawl {void operator()(Text_Crawl* p)const{if(p){Destroy_Text_Crawl(p);foundation::Deallocate_Sized(p,0xf8);}}};
std::uint32_t AddRef(void* p){return std::atomic_ref<std::uint32_t>(*reinterpret_cast<std::uint32_t*>(static_cast<std::byte*>(p)+8)).fetch_add(1,std::memory_order_relaxed)+1;}
void* DeleteRuntime(void* p,std::uint32_t flags){Destroy_Text_Crawl(p);if(flags&1)foundation::Deallocate_Sized(p,0xf8);return p;}
void* DeleteLanguage(void* p,std::uint32_t flags){Destroy_Crawl_Data(p);if(flags&1)foundation::Deallocate_Sized(p,0x198);return p;}
void FinalRelease(void* p){if(p){auto** t=*static_cast<void***>(p);reinterpret_cast<void*(*)(void*,std::uint32_t)>(t[2])(p,1);}}
std::uint32_t Release(void* p){auto& n=*reinterpret_cast<std::uint32_t*>(static_cast<std::byte*>(p)+8);const auto count=std::atomic_ref<std::uint32_t>(n).fetch_sub(1,std::memory_order_acq_rel)-1;if(count)return count;try{auto** t=*static_cast<void***>(p);reinterpret_cast<void(*)(void*)>(t[3])(p);}catch(...){std::atomic_ref<std::uint32_t>(n).fetch_add(1,std::memory_order_relaxed);throw;}return 0;}
const void* RuntimeTable[]={reinterpret_cast<void*>(AddRef),reinterpret_cast<void*>(Release),reinterpret_cast<void*>(DeleteRuntime),reinterpret_cast<void*>(FinalRelease)};
const void* DataTable[]={reinterpret_cast<void*>(AddRef),reinterpret_cast<void*>(Release),reinterpret_cast<void*>(DeleteLanguage),reinterpret_cast<void*>(FinalRelease)};
void TreeInit(Crawl_Tree& t){auto* h=static_cast<Links*>(foundation::Allocate(0x30));*h={h,h,h,1,1,{}};t={h,0};}
template<class K> Crawl_Node* Find(Crawl_Tree& t,K key){if(!t.Head)return nullptr;auto* p=t.Head->Parent;while(!p->IsNil){auto* n=reinterpret_cast<Crawl_Node*>(p);if(static_cast<K>(n->Key)==key)return n;p=key<static_cast<K>(n->Key)?p->Left:p->Right;}return nullptr;}
template<class K> void Insert(Crawl_Tree& t,Crawl_Node* n,K key){auto* parent=t.Head;auto* p=parent->Parent;std::uint32_t left=0;while(!p->IsNil){parent=p;left=key<static_cast<K>(reinterpret_cast<Crawl_Node*>(p)->Key);p=left?p->Left:p->Right;}struct Position{Links* Parent;std::uint32_t Left;} pos{parent,left};n->Links={t.Head,t.Head,t.Head,0,0,{}};leaf::Insert_Tree_Node_QI(&t,&pos,n);}
void Remove(Crawl_Tree& t,Crawl_Node* n){foundation::Deallocate_Sized(leaf::Extract_Tree_Node_LH(&t,n),0x30);}
void Upper(std::string& s){if(s.size()<1024)foundation::Uppercase(s.data());}
std::uint32_t Hash(const char* p){std::string s(p);foundation::Uppercase(s.data());return game::crc32_bytes(s.data(),static_cast<std::uint32_t>(s.size()),0);}
void DestroyVector(Crawl_Vector& v){if(v.Table)reinterpret_cast<void*(*)(void*,std::uint32_t)>(*static_cast<void**>(v.Table))(&v,0);}
void InitData(Crawl_Data& p){Initialize_Text_Record(p.Record);p.Table=const_cast<void*>(static_cast<const void*>(DataTable));p.References=0;
 for(auto* v:{&p.Lines,&p.HeaderLines}){v->Data=nullptr;v->Count=0;v->Capacity=0;modes::Install_Vector_Table(v,modes::Vector_Kind::Strings);}
 for(auto* s:{&p.Font,&p.HeaderFont,&p.Shader,&p.TextureParameter,&p.Model,&p.Bone})game_stl::Construct_Empty(s);
}
void InitRuntime(Text_Crawl& p){Initialize_Text_Record(p.Record);p.Table=const_cast<void*>(static_cast<const void*>(RuntimeTable));p.References=0;p.Render=p.Texture=p.Transform=p.Raster=p.Auxiliary=p.Font=p.Unknown90=p.Pending=nullptr;p.Enabled=1;p.Flags=0;p.Language=0;p.Pair[0]=p.Pair[1]=0;p.Current=nullptr;p.OwnsItems=1;p.Languages={};game_stl::Construct_Empty(&p.Name);}
struct Traversal {engine_xml::Document& Doc;engine_xml::Node* Start;int& Depth;int Saved;bool Done=false;~Traversal(){Depth=Saved;if(!Done)Doc.Selected=Start;}};
template<class F> void Traverse(void* cursor,int& depth,F process){if(!cursor)return;auto& doc=*static_cast<engine_xml::Document*>(cursor);Traversal g{doc,doc.Selected,depth,depth};do{process();if(engine_xml::Has_Children(cursor)){struct Child{engine_xml::Document& Doc;engine_xml::Node* Parent;int& Depth;int Saved;~Child(){Doc.Selected=Parent;Depth=Saved;}} child{doc,doc.Selected,depth,depth};auto status=engine_xml::Enter(cursor);if(static_cast<std::int32_t>(status)>=0 && status!=1){++depth;Traverse(cursor,depth,process);}}if(depth<1 || engine_xml::Next(cursor)!=0){g.Done=true;return;}}while(true);}
struct Document{engine_xml::Document Value;~Document(){engine_xml::Clear(Value);}};
struct Manager{Crawl_Manager Value{};Manager(){Construct_Crawl_Manager(Value);}~Manager(){Destroy_Crawl_Manager(Value);}};
struct Global{Crawl_Manager Value{};bool Active=false;~Global(){if(Active)Destroy_Crawl_Manager(Value);}};
Global& State(){static Global p;return p;}
}
void* Delete_Text_Crawl(void* p,std::uint32_t flags){return DeleteRuntime(p,flags);}
void* Delete_Crawl_Data(void* p,std::uint32_t flags){return DeleteLanguage(p,flags);}
std::int32_t Crawl_Data_Depth() noexcept{return dataDepth;}
std::int32_t Text_Crawl_Depth() noexcept{return crawlDepth;}
void* Construct_Crawl_Data(void* raw,const void* source,void* cursor){auto& p=*static_cast<Crawl_Data*>(raw);InitData(p);try{if(source)leaf::Copy_Description_Fields_TM(raw,const_cast<void*>(source));else leaf::Reset_Text_Crawl_Defaults_TZ(raw);if(cursor)Parse_Crawl_Data(raw,cursor);}catch(...){Destroy_Crawl_Data(raw);throw;}return raw;}
std::uintptr_t Destroy_Crawl_Data(void* raw){auto& p=*static_cast<Crawl_Data*>(raw);p.Table=const_cast<void*>(static_cast<const void*>(DataTable));for(auto* s:{&p.Bone,&p.Model,&p.TextureParameter,&p.Shader,&p.HeaderFont})game_stl::Tidy(s);DestroyVector(p.HeaderLines);game_stl::Tidy(&p.Font);DestroyVector(p.Lines);return Destroy_Text_Record(p.Record);}
void* Construct_Text_Crawl(void* raw,void* cursor){auto& p=*static_cast<Text_Crawl*>(raw);InitRuntime(p);try{TreeInit(p.Languages);leaf::Assign_String_TA(&p.Name,"Draw3DTextCrawlClass_Default",28);if(cursor)Parse_Text_Crawl(raw,cursor);leaf::Select_Text_Crawl_Language(raw,p.Language);}catch(...){Destroy_Text_Crawl(raw);throw;}return raw;}
void* Copy_Text_Crawl(void* raw,const void* source){auto& p=*static_cast<Text_Crawl*>(raw);const auto& from=*static_cast<const Text_Crawl*>(source);InitRuntime(p);p.OwnsItems=0;try{TreeInit(p.Languages);leaf::Assign_String_TA(&p.Name,from.Name.c_str(),from.Name.Size);p.Language=from.Language;
 for(auto* node=from.Languages.Head->Left;node!=from.Languages.Head;){auto* n=reinterpret_cast<Crawl_Node*>(node);if(n->Value){std::unique_ptr<Crawl_Node,Free> copy(static_cast<Crawl_Node*>(foundation::Allocate(0x30)));copy->Key=n->Key;copy->Value=n->Value;Insert(p.Languages,copy.get(),static_cast<std::int32_t>(n->Key));copy.release();}if(!node->Right->IsNil){node=node->Right;while(!node->Left->IsNil)node=node->Left;}else{auto* parent=node->Parent;while(!parent->IsNil && node==parent->Right){node=parent;parent=parent->Parent;}node=parent;}}
 leaf::Select_Text_Crawl_Language(raw,p.Language);
 }catch(...){Destroy_Text_Crawl(raw);throw;}return raw;}
std::uintptr_t Destroy_Text_Crawl(void* raw){auto& p=*static_cast<Text_Crawl*>(raw);p.Table=const_cast<void*>(static_cast<const void*>(RuntimeTable));leaf::Detach_Hero_Pair_RJ(raw);
 if(p.Languages.Head){while(p.Languages.Count){auto* n=reinterpret_cast<Crawl_Node*>(p.Languages.Head->Left);if(p.OwnsItems && n->Value){if(p.Current==n->Value)p.Current=nullptr;DeleteData{}(static_cast<Crawl_Data*>(n->Value));n->Value=nullptr;}Remove(p.Languages,n);}foundation::Deallocate_Sized(p.Languages.Head,0x30);p.Languages={};}p.Current=nullptr;game_stl::Tidy(&p.Name);
 for(auto** field:{&p.Font,&p.Auxiliary,&p.Transform,&p.Texture,&p.Render})if(*field){auto** t=*static_cast<void***>(*field);reinterpret_cast<void(*)(void*)>(t[1])(*field);*field=nullptr;}return Destroy_Text_Record(p.Record);}
void Parse_Crawl_Data(void* raw,void* cursor){Traverse(cursor,dataDepth,[&](){std::string key,value;engine_xml::Name(cursor,&key);Upper(key);engine_xml::Text(cursor,&value);if(value.empty())return;if(value=="TBD"){Debug_Printf("Warning: Draw3DTextCrawlDataClass::Parse_Database_Entry() - key %s value is TBD.\n",key.c_str());return;}auto* indexes=static_cast<void**>(foundation::Property_Indexes());leaf::Parse_Named_Property(indexes,&key,&value,raw,foundation::Property_Tables()[14].Data,indexes[14],27,cursor,false);});}
void Parse_Text_Crawl(void* raw,void* cursor){if(!cursor)return;auto& p=*static_cast<Text_Crawl*>(raw);if(!p.OwnsItems)throw std::logic_error("Cannot parse borrowed text-crawl language data");if(crawlDepth==0){std::string name;engine_xml::Lookup(cursor,"name",&name);Upper(name);leaf::Assign_String_TA(&p.Name,name.data(),name.size());}
 Traverse(cursor,crawlDepth,[&](){std::string key,value,language;engine_xml::Name(cursor,&key);Upper(key);engine_xml::Text(cursor,&value);engine_xml::Lookup(cursor,"language",&language);if(value.empty() && language.empty())return;if(value=="TBD"){Debug_Printf("Warning: SurfaceFXEventClass::Parse_Database_Entry() - key %s value is TBD.\n",key.c_str());return;}if(key!="DATA_SPECIFICATIONS")return;
 const auto id=leaf::Find_Name_Index_CaseInsensitive(language.c_str());auto* defaults=id?Find(p.Languages,0):nullptr;
 std::unique_ptr<void,Free> memory(foundation::Allocate(0x198));auto* data=static_cast<Crawl_Data*>(Construct_Crawl_Data(memory.get(),defaults?defaults->Value:nullptr,cursor));memory.release();std::unique_ptr<Crawl_Data,DeleteData> result(data);data->Language=id;
 if(auto* prior=Find(p.Languages,id)){const std::string message="Error while parsing TextCrawlDataFile: duplicate entry found for \nentry \""+std::string(p.Name.c_str())+"\" for language \""+language+"\".";leaf::Log_Warn_Message_Popup("%s",reinterpret_cast<std::uintptr_t>(message.c_str()),0);const bool selected=p.Current==prior->Value;if(selected)p.Current=nullptr;DeleteData{}(static_cast<Crawl_Data*>(prior->Value));prior->Value=result.release();if(selected)p.Current=prior->Value;}
 else{std::unique_ptr<Crawl_Node,Free> node(static_cast<Crawl_Node*>(foundation::Allocate(0x30)));node->Key=static_cast<std::uint32_t>(id);node->Value=data;Insert(p.Languages,node.get(),id);node.release();result.release();}
 });}
void Construct_Crawl_Manager(Crawl_Manager& p){TreeInit(p.Objects);p.Loaded=0;game_stl::Construct_Empty(&p.Filename);p.Timestamp=0;}
void Clear_Crawl_Manager(Crawl_Manager& p){if(p.Objects.Head)while(p.Objects.Count){auto* n=reinterpret_cast<Crawl_Node*>(p.Objects.Head->Left);if(n->Value){DeleteCrawl{}(static_cast<Text_Crawl*>(n->Value));n->Value=nullptr;}Remove(p.Objects,n);}p.Loaded=0;}
void Destroy_Crawl_Manager(Crawl_Manager& p){Clear_Crawl_Manager(p);foundation::Deallocate_Sized(p.Objects.Head,0x30);p.Objects={};game_stl::Tidy(&p.Filename);}
Crawl_Manager& Text_Crawl_Database(){auto& p=State();if(!p.Active){Construct_Crawl_Manager(p.Value);p.Active=true;}return p.Value;}
void Shutdown_Text_Crawl_Database(){auto& p=State();if(p.Active){Destroy_Crawl_Manager(p.Value);p.Active=false;}}
Text_Crawl* Find_Text_Crawl(Crawl_Manager& p,const char* name){auto* n=Find(p.Objects,Hash(name));return n?static_cast<Text_Crawl*>(n->Value):nullptr;}
void* Clone_Text_Crawl(Crawl_Manager& p,const game_stl::String& name){auto* from=name.Size?Find_Text_Crawl(p,name.c_str()):nullptr;if(!from)return nullptr;std::unique_ptr<void,Free> raw(foundation::Allocate(0xf8));Copy_Text_Crawl(raw.get(),from);return raw.release();}
bool Load_Text_Crawl(Crawl_Manager& target,const game_stl::String& filename){target.Loaded=1;const std::string path(filename.c_str(),filename.Size);leaf::Assign_String_TA(&target.Filename,path.data(),path.size());Debug_Printf("Creating objects from Draw3DTextCrawl database file %s...\n",path.c_str());Document doc;if(engine_xml::Load(doc.Value,path,true))return false;Manager stage;
 for(int i=0;i<doc.Value.Root->Children.ActiveCount;++i){doc.Value.Selected=doc.Value.Root->Children.Vector[i];std::unique_ptr<void,Free> raw(foundation::Allocate(0xf8));auto* p=static_cast<Text_Crawl*>(Construct_Text_Crawl(raw.get(),&doc.Value));raw.release();std::unique_ptr<Text_Crawl,DeleteCrawl> value(p);auto key=Hash(p->Name.c_str());if(Find(target.Objects,key)||Find(stage.Value.Objects,key))continue;std::unique_ptr<Crawl_Node,Free> node(static_cast<Crawl_Node*>(foundation::Allocate(0x30)));node->Key=key;node->Value=p;Insert(stage.Value.Objects,node.get(),key);node.release();value.release();}
 while(stage.Value.Objects.Count){auto* n=reinterpret_cast<Crawl_Node*>(stage.Value.Objects.Head->Left);leaf::Extract_Tree_Node_LH(&stage.Value.Objects,n);Insert(target.Objects,n,n->Key);}return true;}
}
