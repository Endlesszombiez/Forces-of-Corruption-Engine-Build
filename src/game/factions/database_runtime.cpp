#include "database_runtime.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/foundation/trivial_vector_storage.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/foundation/converter_registry.hpp"
#include "game/foundation/string_case.hpp"
#include "game/foundation/name_references.hpp"
#include "game/foundation/named_reference_registry.hpp"
#include "game/audio/sfx_event_reference.hpp"
#include "game/audio/music_event_reference.hpp"
#include "game/io/file_class.hpp"
#include "game/xml/document.hpp"
#include "game/leaf/leaf_wj/leaf_api_wj.hpp"
#include "game/leaf/leaf_rn/leaf_api_rn.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_qk/leaf_api_qk.hpp"
#include "game/leaf/leaf_jk/leaf_api_jk.hpp"
#include "game/leaf/leaf_si/leaf_api_si.hpp"
#include "game/leaf/leaf_k/leaf_api_k.hpp"
#include "game/leaf/leaf_ld/leaf_api_ld.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include "core/hook.hpp"
#include <algorithm>
#include <memory>
#include <string>
#include <vector>
namespace leaf_eb {bool DatabaseObjectManagerClass_Faction_Find_Into(void*,std::uintptr_t,void**);}
namespace engine::factions {
namespace {
struct Text {game_stl::String Value;Text(){game_stl::Construct_Empty(&Value);}~Text(){game_stl::Tidy(&Value);}void Set(const std::string& s){leaf::Assign_String_TA(&Value,s.data(),s.size());}};
struct Document {engine_xml::Document Value;~Document(){engine_xml::Clear(Value);}};
struct Converter {const void* Table;foundation::Converter_Names Names{};};
static_assert(sizeof(Converter)==0x48 && offsetof(Converter,Names)==8);
void Noop(void*,void*){}
void Destroy_Converter_Base(void*);
const void* const derived_table[]={reinterpret_cast<const void*>(Delete_Converter),reinterpret_cast<const void*>(leaf_eb::DatabaseObjectManagerClass_Faction_Find_Into),reinterpret_cast<const void*>(leaf::DatabaseObjectManagerClass_FactionClass_Get_Name),reinterpret_cast<const void*>(Noop)};
const void* const base_table[]={reinterpret_cast<const void*>(Delete_Converter),reinterpret_cast<const void*>(leaf_eb::DatabaseObjectManagerClass_Faction_Find_Into),reinterpret_cast<const void*>(leaf::DatabaseObjectManagerClass_FactionClass_Get_Name),reinterpret_cast<const void*>(_purecall)};
void Release_Values(Converter& p){using Release=void(*)(void*,void*);auto release=reinterpret_cast<Release>(const_cast<void*>(static_cast<const void* const*>(p.Table)[3]));for(auto* n=p.Names.Head->Next;n!=p.Names.Head;n=n->Next)if(n->Value)release(&p,reinterpret_cast<void*>(n->Value));}
void Destroy_Map(Converter& p){
 auto& m=p.Names;if(!m.Head)return;
 Clear_Converter(&p);game_stl::Deallocate_Bytes(m.BucketsBegin,m.BucketsBegin?(m.BucketsCapacity-m.BucketsBegin)*8:0);foundation::Deallocate_Sized(m.Head,0x38);m={};
}
void Destroy_Converter_Base(void* self){auto& p=*static_cast<Converter*>(self);p.Table=base_table;Release_Values(p);Destroy_Map(p);leaf::Unregister_DatabaseUInt_JK(self);}
void Reset_Converter(void* p){if(!p)return;Release_Values(*static_cast<Converter*>(p));Clear_Converter(p);Delete_Converter(p,1);}
struct Converter_State {
 void* Value=nullptr;
 // Native reload replaces the slot but leaves prior name registration intact.
 // Retain ownership until shutdown without changing that registration identity.
 std::vector<void*> Displaced;
 Converter_State(){foundation::Initialize_Conversion_Names();}
 ~Converter_State(){Reset_Converter(Value);for(auto* p:Displaced)Reset_Converter(p);}
};
Converter_State& Converters(){static Converter_State state;return state;}
void Publish_Converter(void* p){auto& state=Converters();try{if(state.Value)state.Displaced.push_back(state.Value);}catch(...){Reset_Converter(p);throw;}state.Value=p;}
void Destroy_Records(Database& db){auto& list=db.Objects;auto count=list.ActiveCount;while(count){auto index=count-1;auto* p=list.Vector[index];auto current=count;if(p){leaf::Destroy_Type_Record_RN(p);game_stl::Game_Delete(p,0x30b8);current=list.ActiveCount;}if(index>=0&&index<current){auto move=current-index-1;if(move>0)std::memmove(list.Vector+index,list.Vector+count,static_cast<std::size_t>(move)*8);--list.ActiveCount;current=list.ActiveCount;}count=current;}}
void Clear_Stamps(Database& db){for(auto* p=db.Stamps.First;p!=db.Stamps.Last;++p)game_stl::Tidy(&p->Name);db.Stamps.Last=db.Stamps.First;}
void Clear_Contents(Database& db){auto& slot=Converter_Slot();auto* p=slot;Reset_Converter(p);slot=nullptr;Destroy_Records(db);db.Loaded=0;leaf::Assign_String_TA(&db.Filename,"",0);Clear_Stamps(db);}
void Destroy_Pointer_Vector(void* p);
void* Delete_Pointer_Vector(void* p,std::uint32_t flags){Destroy_Pointer_Vector(p);if(flags&1)game_stl::Game_Delete(p,0x18);return p;}
const void* const pointer_table[]={reinterpret_cast<const void*>(Delete_Pointer_Vector)};
void Destroy_Pointer_Vector(void* p){*static_cast<const void* const**>(p)=pointer_table;foundation::free_dynamic_vector_storage(p);}
struct Primary_State {
 Database Value{};
 Primary_State(){(void)Converters();(void)audio::Sound_References();(void)audio::Music_References();(void)foundation::Named_References(foundation::Named_Reference_Kind::Speech);(void)foundation::Named_References(foundation::Named_Reference_Kind::Faction);(void)foundation::Name_Vector_Registry();(void)foundation::Name_Entry_Registry();Initialize_Database(Value);}
 ~Primary_State(){Destroy_Database(Value);}
};
std::string Path(const std::string& name){return ".\\Data\\XML\\"+name;}
struct Record_Guard {void* Value;bool Constructed=false;~Record_Guard(){if(Value){if(Constructed)leaf::Destroy_Type_Record_RN(Value);game_stl::Game_Delete(Value,0x30b8);}}};
}
Database& Primary(){static Primary_State state;return state.Value;}
void*& Converter_Slot(){return Converters().Value;}
void Initialize_Database(Database& db) noexcept{db={};db.Objects.VTable=const_cast<void*>(static_cast<const void*>(pointer_table));game_stl::Construct_Empty(&db.Filename);}
void Clear_Converter(void* self){auto& m=static_cast<Converter*>(self)->Names;if(!m.Head)return;auto* head=m.Head;for(auto* n=head->Next;n!=head;){auto* next=n->Next;game_stl::Tidy(&n->Key);foundation::Deallocate_Sized(n,0x38);n=next;}head->Next=head->Prev=head;m.Size=0;if(m.BucketsBegin)std::fill(m.BucketsBegin,m.BucketsEnd,head);}
void* Delete_Converter(void* p,std::uint32_t flags){Destroy_Converter_Base(p);if(flags&1)game_stl::Game_Delete(p,0x48);return p;}
void* Create_Converter(Database& db){
 auto* p=static_cast<Converter*>(game_stl::Game_New(0x48));p->Names={};
 try{
  Text type;type.Set("FactionType");leaf::Construct_UInt_Conversion_QP(p,&type.Value);p->Table=base_table;p->Names.Construct();p->Table=derived_table;
  for(int i=0;i<db.Objects.ActiveCount;++i){auto* faction=db.Objects.Vector[i];if(!faction||leaf::Tree_Find_Value_Or_Zero(p,faction))continue;
   auto& input=*static_cast<game_stl::String*>(faction);std::string upper(input.c_str(),input.Size);foundation::Uppercase(upper.data());
   struct Pair {game_stl::String Name;std::uint64_t Value;};Text key;key.Set(upper);Pair value{key.Value,reinterpret_cast<std::uint64_t>(faction)};game_stl::Construct_Empty(&key.Value);
   struct Tidy{Pair& P;~Tidy(){game_stl::Tidy(&P.Name);}}tidy{value};std::uint64_t result[2]{};leaf::Insert_Moved_String_Word_QK(&p->Names,result,&value);
  }
 }catch(...){Destroy_Map(*p);leaf::Unregister_DatabaseUInt_JK(p);game_stl::Game_Delete(p,0x48);throw;}
 return p;
}
void Reset_Database(Database& db){if(db.Loaded)Clear_Contents(db);}
void Destroy_Database(Database& db){Clear_Contents(db);for(auto* p:Converters().Displaced)Reset_Converter(p);Converters().Displaced.clear();foundation::free_dynamic_vector_storage(&db.Objects);game_stl::Tidy(&db.Filename);if(db.Stamps.First)game_stl::Deallocate_Bytes(db.Stamps.First,reinterpret_cast<char*>(db.Stamps.End)-reinterpret_cast<char*>(db.Stamps.First));db.Stamps={};}
std::uint64_t Load_Database(Database& db,const game_stl::String& name){
 leaf::Debug_Printf_RZ("Creating faction list entries from XML database file %s...\n",name.c_str());leaf::Assign_String_TA(&db.Filename,name.c_str(),name.Size);
 Document manifest;if(static_cast<std::int32_t>(engine_xml::Load(manifest.Value,std::string(name.c_str(),name.Size),true))<0)return 0;
 Clear_Stamps(db);
 for(;;){std::string filename;engine_xml::Text(&manifest.Value,&filename);FileClass file(Path(filename));if(!file.FileClass::Open(0,false))leaf::Debug_Printf_RZ("Error: Unable to open listed XML file '%s'\n",Path(filename).c_str());else{
   Text text;text.Set(filename);Stamp stamp{text.Value,file.FileClass::Get_Date_Time()};
   if(db.Stamps.Last==db.Stamps.End)leaf::Insert_Name_Qword_SI(&db.Stamps,db.Stamps.Last,&stamp);
   else{auto* dest=db.Stamps.Last;leaf::Copy_String_Construct(&dest->Name,&stamp.Name);dest->Time=stamp.Time;++db.Stamps.Last;}
  }if(engine_xml::Next(&manifest.Value))break;
 }
 for(auto* stamp=db.Stamps.First;stamp!=db.Stamps.Last;++stamp){std::string filename=Path(std::string(stamp->Name.c_str(),stamp->Name.Size));leaf::Debug_Printf_RZ("Creating data entries from database file %s\n",stamp->Name.c_str());Document document;
  if(static_cast<std::int32_t>(engine_xml::Load(document.Value,filename,true))<0){leaf::Debug_Printf_RZ("Error: Can't create data entries from database file %s\n",filename.c_str());return 0;}
  for(;;){std::string key;engine_xml::Lookup(&document.Value,"Name",&key);foundation::Uppercase(key.data());Record_Guard guard{game_stl::Game_New(0x30b8)};leaf::Construct_Faction_WJ(guard.Value,&document.Value);guard.Constructed=true;
   leaf::Assign_String_TA(static_cast<game_stl::String*>(guard.Value),key.data(),key.size());*reinterpret_cast<std::uint32_t*>(static_cast<char*>(guard.Value)+0x20)=leaf::crc32_bytes_Entry(key.c_str(),static_cast<std::uint32_t>(std::strlen(key.c_str())),0);
   foundation::append_trivial_vector(&db.Objects,guard.Value);guard.Value=nullptr;if(engine_xml::Next(&document.Value))break;
  }
 }
 db.Loaded=1;
 for(int i=0;i<db.Objects.ActiveCount;++i){auto* entry=static_cast<char*>(db.Objects.Vector[i]);auto& enemy=*reinterpret_cast<game_stl::String*>(entry+0x3b8);void* found=nullptr;
  if(enemy.Size)for(int j=0;j<db.Objects.ActiveCount;++j){auto* candidate=db.Objects.Vector[j];if(foundation::Compare_Case_Insensitive(static_cast<game_stl::String*>(candidate)->c_str(),enemy.c_str())==0){found=candidate;break;}}
  *reinterpret_cast<void**>(entry+0x3d8)=found;
 }
 Publish_Converter(Create_Converter(db));return 1;
}
std::int32_t Initialize_Primary(){(void)Primary();return 0;}
REIMPL_REPLACE(0x140017a00,Initialize_Primary);
REIMPL_REPLACE(0x14032ffb0,Destroy_Converter_Base);
REIMPL_REPLACE(0x140330120,Delete_Converter);
REIMPL_REPLACE(0x140330020,Destroy_Pointer_Vector);
REIMPL_REPLACE(0x140330160,Delete_Pointer_Vector);
}
