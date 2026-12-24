#include "surface_fx_database.hpp"
#include "game/foundation/memory.hpp"
#include "game/foundation/enum_conversion.hpp"
#include "game/foundation/string_case.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_at/leaf_api_at.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_vy/leaf_api_vy.hpp"
#include "game/leaf/leaf_um/leaf_api_um.hpp"
#include "game/leaf/leaf_ls/leaf_api_ls.hpp"
#include "game/leaf/leaf_zy/leaf_api_zy.hpp"
#include "game/leaf/leaf_aac/leaf_api_aac.hpp"
#include "game/io/file_class.hpp"
#include "game/xml/document.hpp"
#include "game/core/debug.hpp"
#include <cstring>
#include <memory>
#include <string>
#include <utility>
#include <stdexcept>
#include <limits>
namespace engine::graphics {
namespace {
int depth=0;Surface_FX_Record* current=nullptr;
struct Text {game_stl::String Value;Text(const std::string& p){game_stl::Construct_Empty(&Value);leaf::Assign_String_TA(&Value,p.data(),p.size());}~Text(){game_stl::Tidy(&Value);}};
struct Free{void operator()(void* p)const noexcept{foundation::Deallocate(p);}};
struct DeleteDefinition{void operator()(Surface_FX_Definition* p)const noexcept{if(p){leaf::Reset_Slot_Array(p);foundation::Deallocate_Sized(p,0x1298);}}};
struct Manager{Surface_FX_Manager Value;Manager(){Construct_Surface_FX_Manager(Value);}~Manager(){Destroy_Surface_FX_Manager(Value);}};
struct Global{Surface_FX_Manager Value;Global(){Construct_Surface_FX_Manager(Value);}~Global(){Destroy_Surface_FX_Manager(Value);}};
Global& State(){static Global p;return p;}
struct Document{engine_xml::Document Value;~Document(){engine_xml::Clear(Value);}};
std::uint64_t EnumCount(){auto* p=foundation::Surface_Enum_Slot();if(!p)throw std::logic_error("SurfaceFX requires its trigger enum");const auto last=*reinterpret_cast<const std::uint64_t*>(static_cast<const std::byte*>(p)+0x88);if(last>=static_cast<std::uint64_t>(INT32_MAX))throw std::length_error("SurfaceFX trigger count");return last+1;}
std::int32_t Trigger(const std::string& name){auto* p=foundation::Surface_Enum_Slot();if(!p)throw std::logic_error("SurfaceFX requires its trigger enum");Text text(name);auto** table=*static_cast<void***>(p);std::int64_t result=-1;if(!reinterpret_cast<bool(*)(void*,const void*,std::int64_t*)>(table[1])(p,&text.Value,&result))return -1;return static_cast<std::int32_t>(result);}
void AllocateSlots(Surface_FX_Manager& p,std::uint64_t count){if(count>(SIZE_MAX-8)/8)throw std::length_error("SurfaceFX slot storage");auto* block=static_cast<std::uint64_t*>(foundation::Allocate(count*8+8));*block=count;p.Entries=reinterpret_cast<Surface_FX_Definition**>(block+1);std::memset(p.Entries,0,count*8);}
void FreeSlots(Surface_FX_Manager& p)noexcept{if(!p.Entries)return;auto count=Surface_FX_Slot_Count(p);for(std::uint64_t i=0;i<count;++i){DeleteDefinition{}(p.Entries[i]);p.Entries[i]=nullptr;}foundation::Deallocate_Sized(reinterpret_cast<std::uint64_t*>(p.Entries)-1,count*8+8);p.Entries=nullptr;}
void Upper(std::string& p){if(p.size()<1024)foundation::Uppercase(p.data());}
void Warn(const std::string& message){leaf::Log_Warn_Message_Popup("%s",reinterpret_cast<std::uintptr_t>(message.c_str()),0);}
void Traverse(Surface_FX_Definition& owner,void* cursor){auto& doc=*static_cast<engine_xml::Document*>(cursor);do{
 std::string key,value;engine_xml::Name(cursor,&key);Upper(key);
 if(key=="SURFACE_SETTINGS"){engine_xml::Lookup(cursor,"name",&value);Upper(value);Text copy(value);const auto surface=leaf::Consume_Surface_Name_LS(&copy.Value);current=surface<18?owner.Records+surface:nullptr;if(!current)Warn("WARNING - Unsupported surface type \""+value+"\" in SurfaceFX definition.");}
 else{engine_xml::Text(cursor,&value);Upper(value);if(current && !value.empty()){if(value=="TBD")Debug_Printf("Warning: SurfaceFXEventClass::Parse_Database_Entry() - key %s value is TBD.\n",key.c_str());else{Text k(key),v(value);leaf::Parse_Surface_Fx_Entry_UM(&owner,&k.Value,&v.Value,current);}}}
 if(engine_xml::Has_Children(cursor)){struct Child{engine_xml::Document& Doc;engine_xml::Node* Parent;int Depth;~Child(){Doc.Selected=Parent;depth=Depth;}} child{doc,doc.Selected,depth};const auto status=engine_xml::Enter(cursor);if(static_cast<std::int32_t>(status)>=0 && status!=1){++depth;Traverse(owner,cursor);}}
 if(depth<1 || engine_xml::Next(cursor)!=0)return;
 }while(true);}
}
void Construct_Surface_FX_Manager(Surface_FX_Manager& p)noexcept{p.Loaded=0;game_stl::Construct_Empty(&p.Filename);p.Timestamp=0;p.Entries=nullptr;}
std::uint64_t Surface_FX_Slot_Count(const Surface_FX_Manager& p)noexcept{return p.Entries?*(reinterpret_cast<std::uint64_t*>(p.Entries)-1):0;}
void Clear_Surface_FX_Manager(Surface_FX_Manager& p)noexcept{FreeSlots(p);p.Loaded=0;p.Timestamp=0;p.Filename.Size=0;const_cast<char*>(p.Filename.c_str())[0]=0;}
void Destroy_Surface_FX_Manager(Surface_FX_Manager& p)noexcept{Clear_Surface_FX_Manager(p);game_stl::Tidy(&p.Filename);}
Surface_FX_Manager& Surface_FX_Database(){return State().Value;}
std::int32_t Initialize_Surface_FX_Database(){(void)Surface_FX_Database();return 0;}
void Shutdown_Surface_FX_Database()noexcept{Destroy_Surface_FX_Manager(Surface_FX_Database());}
Surface_FX_Definition* Find_Surface_FX(Surface_FX_Manager& p,std::int32_t index)noexcept{return index>=0 && static_cast<std::uint64_t>(index)<Surface_FX_Slot_Count(p)?p.Entries[index]:nullptr;}
std::int32_t Surface_FX_Parse_Depth()noexcept{return depth;}
const Surface_FX_Record* Surface_FX_Parse_Record()noexcept{return current;}
void Parse_Surface_FX(void* raw,void* cursor){if(!cursor)return;auto& p=*static_cast<Surface_FX_Definition*>(raw);auto& doc=*static_cast<engine_xml::Document*>(cursor);struct Restore{engine_xml::Document& Doc;engine_xml::Node* Start;int Depth;Surface_FX_Record* Current;bool Done=false;~Restore(){depth=Depth;current=Current;if(!Done)Doc.Selected=Start;}} restore{doc,doc.Selected,depth,current};
 if(!depth){std::string name;engine_xml::Lookup(cursor,"name",&name);Upper(name);p.Trigger=Trigger(name);current=nullptr;if(p.Trigger<0 || static_cast<std::uint64_t>(p.Trigger)>=EnumCount())Warn("ERROR - Unsupported SurfaceFX Trigger \""+name+"\" in SurfaceFX definition.");}
 Traverse(p,cursor);restore.Done=true;
}
bool Load_Surface_FX(Surface_FX_Manager& target,const game_stl::String& filename,bool reload){
 const std::string path(filename.c_str(),filename.Size);leaf::Assign_String_TA(&target.Filename,path.data(),path.size());std::uint64_t timestamp=target.Timestamp;
 if(reload){FileClass file(path);if(!file.Open(FILE_ACCESS_READ,false))return false;const auto date=file.Get_Date_Time();file.Close();if(target.Entries && target.Loaded && date<=timestamp)return true;if(date>timestamp)timestamp=date;}
 const auto count=EnumCount();Document doc;if(engine_xml::Load(doc.Value,path,true))return false;Manager stage;const auto oldCount=Surface_FX_Slot_Count(target);const auto slotCount=reload && oldCount>count?oldCount:count;AllocateSlots(stage.Value,slotCount);
 for(int i=0;i<doc.Value.Root->Children.ActiveCount;++i){doc.Value.Selected=doc.Value.Root->Children.Vector[i];std::unique_ptr<void,Free> memory(foundation::Allocate(0x1298));auto* value=static_cast<Surface_FX_Definition*>(leaf::Construct_Surface_Records_VY(memory.get(),&doc.Value));memory.release();std::unique_ptr<Surface_FX_Definition,DeleteDefinition> definition(value);if(value->Trigger<0 || static_cast<std::uint64_t>(value->Trigger)>=count)return false;auto*& entry=stage.Value.Entries[value->Trigger];DeleteDefinition{}(entry);entry=definition.release();}
 if(reload){
  // Parse/allocation precede publication. Existing borrowed definition addresses
  // survive by swapping fully owned values; old values retire with the stage.
  for(std::uint64_t i=0;i<slotCount;++i){auto*& fresh=stage.Value.Entries[i];if(i<oldCount && target.Entries[i]){if(fresh){std::swap(*target.Entries[i],*fresh);DeleteDefinition{}(fresh);}fresh=target.Entries[i];target.Entries[i]=nullptr;}}
 }
 FreeSlots(target);target.Entries=stage.Value.Entries;stage.Value.Entries=nullptr;target.Timestamp=timestamp;target.Loaded=1;return true;
}
void* Create_Surface_FX_Runtime(Surface_FX_Manager& p,std::int32_t index){if(index<0 || static_cast<std::uint64_t>(index)>=Surface_FX_Slot_Count(p))return nullptr;std::unique_ptr<void,Free> raw(foundation::Allocate(0x30));leaf::Init_Record_With_Value(raw.get(),reinterpret_cast<std::uintptr_t>(p.Entries[index]));return raw.release();}
std::uint64_t Emit_Surface_FX(Surface_FX_Manager& p,std::int32_t index,const void* matrix,std::uint32_t surface){auto* value=Find_Surface_FX(p,index);return value && surface<18?leaf::Place_Named_Terrain_Effect_ZY(value,static_cast<const float*>(matrix),static_cast<std::int32_t>(surface)):false;}
std::uint64_t Emit_Surface_FX_Impact(Surface_FX_Manager& p,std::int32_t index,const void* matrix){auto* value=Find_Surface_FX(p,index);return value?leaf::Emit_Terrain_Impact_AAC(value,static_cast<const float*>(matrix)):false;}
}
