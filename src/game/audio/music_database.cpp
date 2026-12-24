#include "music_database.hpp"
#include "music_event_reference.hpp"
#include "lifecycle.hpp"
#include "game/factions/database_runtime.hpp"
#include "game/foundation/memory.hpp"
#include "game/foundation/string_case.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ky/leaf_api_ky.hpp"
#include "game/leaf/leaf_ng/leaf_api_ng.hpp"
#include "game/leaf/leaf_v/leaf_api_v.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/statics/static_templates.hpp"
#include "game/xml/document.hpp"
#include "game/core/debug.hpp"
#include <cstring>
#include <limits>
#include <memory>
#include <stdexcept>
#include <utility>
namespace audio {
namespace {
std::int32_t depth=0,savedKind=-1;void* savedEvent=nullptr;
struct Text{game_stl::String Value;explicit Text(const std::string& s){game_stl::Construct_Empty(&Value);leaf::Assign_String_TA(&Value,s.data(),s.size());}~Text(){game_stl::Tidy(&Value);}};
struct Document{engine_xml::Document Value;~Document(){engine_xml::Clear(Value);}};
std::uint32_t Hash(std::string text){foundation::Uppercase(text.data());return leaf::crc32_bytes_Entry(text.c_str(),static_cast<std::uint32_t>(text.size()),0);}
void Put(Music_Manager& p,std::uint32_t key,Music_Event* event){struct Pair{std::uint32_t Key,Padding;std::uint64_t Value;} value{key,0,reinterpret_cast<std::uint64_t>(event)};foundation::UInt32PointerResult result{};leaf::Insert_Unsigned_Qword_NG(&p.Map,&result,&value);}
void Free_Storage(Music_Manager& p,std::size_t borrowed=0)noexcept{
 for(auto** at=p.Events.First? p.Events.First+borrowed:nullptr;at!=p.Events.Last;++at)if(*at){Destroy_Music_Event(**at);game_stl::Game_Delete(*at,0x48);*at=nullptr;}
 for(auto** at=p.Playbacks.First;at!=p.Playbacks.Last;++at)if(*at)game_stl::Game_Delete(*at,0x30);
 if(p.Events.First)game_stl::Free_Storage(&p.Events);if(p.Playbacks.First)game_stl::Free_Storage(&p.Playbacks);if(p.State.First)game_stl::Free_Storage(&p.State);
 foundation::Destroy_UInt32_Pointer_Map(&p.Map);p.Enabled=0;p.Kind=-1;p.Paused=0;p.Suspended=0;
}
struct Stage{Music_Manager Value;std::size_t Borrowed=0;Stage(){Construct_Music_Manager(Value);}~Stage(){Free_Storage(Value,Borrowed);}};
struct Global{Music_Manager Value;Global(){Construct_Music_Manager(Value);}~Global(){Destroy_Music_Manager(Value);}};
Global& Owner(){(void)Primary_Audio();(void)Music_References();(void)engine::factions::Primary();static Global value;return value;}
void Dispatch(Music_Event& p,engine_xml::Document& doc,Text& name,Text& value){if(!statics::Script_Dispatch_Thunk<0x140a33b70,0x30,6>(foundation::Property_Indexes(),reinterpret_cast<std::uint64_t>(&name.Value),reinterpret_cast<std::uint64_t>(&value.Value),reinterpret_cast<std::uint64_t>(&p),reinterpret_cast<std::uint64_t>(&doc),false))Debug_Printf("Warning: MusicEventClass::Parse_Database_Entry() - Unprocessed entry '%s' in object '%s'.\n",name.Value.c_str(),p.Name.c_str());}
void Traverse(Music_Event& p,engine_xml::Document& doc){do{
 std::string name,value;engine_xml::Name(&doc,&name);engine_xml::Text(&doc,&value);Text key(name),text(value);
 if(value=="TBD")Debug_Printf("Warning: MusicEventClass::Parse_Database_Entry() - %s key %s value is TBD.\n",p.Name.c_str(),name.c_str());else Dispatch(p,doc,key,text);
 if(engine_xml::Has_Children(&doc)){
  std::string sub;engine_xml::Lookup(&doc,"SubObjectList",&sub);
  if(sub=="Yes")Dispatch(p,doc,key,key);
  else{const auto status=engine_xml::Enter(&doc);if(static_cast<std::int32_t>(status)>=0 && status!=1){++depth;Traverse(p,doc);engine_xml::Leave(&doc);--depth;}}
 }
 if(depth<=0 || engine_xml::Next(&doc)!=0)return;
 }while(true);}
template<class T>void Allocate(game_stl::Vector<T>& v,std::size_t count){if(!count)return;if(count>SIZE_MAX/sizeof(T))throw std::length_error("Music metadata too large");v.First=static_cast<T*>(game_stl::Allocate_Bytes(count*sizeof(T)));v.Last=v.First;v.End=v.First+count;}
}
void*& Saved_Music_Event()noexcept{return savedEvent;}std::int32_t& Saved_Music_Kind()noexcept{return savedKind;}
Music_Manager& Music_Database(){return Owner().Value;}
std::int32_t Initialize_Music_Database(){auto& p=Music_Database();if(!p.Map.Head)Construct_Music_Manager(p);return 0;}
void Shutdown_Music_Database(){Destroy_Music_Manager(Music_Database());}
std::int32_t Clear_Primary_Music_Playback(){Clear_Music_Playback(Music_Database(),true);return 0;}
void Construct_Music_Manager(Music_Manager& p){std::memset(&p,0,sizeof p);p.Enabled=1;p.NextId=1;p.Kind=-1;foundation::Initialize_UInt32_Pointer_Map(&p.Map);}
void Destroy_Music_Event(Music_Event& p)noexcept{leaf::Reset_Name_And_Sub_Object_Fields_KY_Entry(&p);}
void Construct_Music_Event(Music_Event& p,void* cursor,std::int32_t index){std::memset(&p,0,sizeof p);game_stl::Construct_Empty(&p.Name);p.Index=index;p.Volume=100;p.Loop=1;p.FadeIn=p.FadeOut=2;
 try{if(cursor)Parse_Music_Event(p,cursor);p.Index=index;p.Volume=p.Volume<100?p.Volume:100;p.FadeIn=p.FadeIn>0?p.FadeIn:0;p.FadeOut=p.FadeOut>0?p.FadeOut:0;}catch(...){Destroy_Music_Event(p);throw;}}
std::int32_t Music_Parse_Depth()noexcept{return depth;}
void Parse_Music_Event(Music_Event& p,void* cursor){if(!cursor)return;auto& doc=*static_cast<engine_xml::Document*>(cursor);
 struct Restore{engine_xml::Document& Doc;engine_xml::Node* Node;int Depth;bool Done=false;~Restore(){depth=Depth;if(!Done)Doc.Selected=Node;}} restore{doc,doc.Selected,depth};
 if(!depth){std::string name;engine_xml::Lookup(&doc,"Name",&name);leaf::Assign_String_TA(&p.Name,name.data(),name.size());}
 Traverse(p,doc);restore.Done=true;
}
Music_Event* Find_Music_Event(Music_Manager& p,const game_stl::String& name){if(!name.Size || !p.Map.Head || !p.Map.Count)return nullptr;auto* node=foundation::Find_UInt32_Pointer_Map(&p.Map,Hash(std::string(name.c_str(),name.Size)));return node && node!=p.Map.Head?reinterpret_cast<Music_Event*>(node->Value):nullptr;}
void* Find_Music_Event_Text(void* raw,const std::string& name){auto& p=*static_cast<Music_Manager*>(raw);if(name.empty() || !p.Map.Head || !p.Map.Count)return nullptr;auto* node=foundation::Find_UInt32_Pointer_Map(&p.Map,Hash(name));return node && node!=p.Map.Head?reinterpret_cast<void*>(node->Value):nullptr;}
void Invalidate_Music_Borrowers(Music_Event* event)noexcept{
 Invalidate_Live_Music_References(event);if(savedEvent==event){savedEvent=nullptr;savedKind=-1;}
 auto& factions=engine::factions::Primary();
 for(int i=0;i<factions.Objects.ActiveCount;++i){auto* raw=static_cast<std::uint8_t*>(factions.Objects.Vector[i]);if(!raw)continue;
  auto* lists=reinterpret_cast<DynamicVectorClass<void*>*>(raw+0x2b50);
  for(unsigned j=0;j<16;++j){auto& list=lists[j];int kept=0;for(int k=0;k<list.ActiveCount;++k)if(list.Vector[k]!=event)list.Vector[kept++]=list.Vector[k];for(int k=kept;k<list.ActiveCount;++k)list.Vector[k]=nullptr;list.ActiveCount=kept;}
 }
}
void Clear_Music_Playback(Music_Manager& p,bool closeStreams){if(closeStreams)leaf::Pause_And_Close_Stream_Pair(Primary_Audio_Field<void,0x10>());if(p.Playbacks.First!=p.Playbacks.Last)p.Kind=-1;
 for(auto** at=p.Playbacks.First;at!=p.Playbacks.Last;++at){if(*at){game_stl::Game_Delete(*at,0x30);*at=nullptr;}}p.Playbacks.Last=p.Playbacks.First;
}
void Reset_Music_Manager(Music_Manager& p){Clear_Music_Playback(p,true);
 for(auto** at=p.Events.First;at!=p.Events.Last;++at)if(*at){Invalidate_Music_Borrowers(*at);Destroy_Music_Event(**at);game_stl::Game_Delete(*at,0x48);*at=nullptr;}
 foundation::Clear_UInt32_Pointer_Map(&p.Map);p.Events.Last=p.Events.First;p.State.Last=p.State.First;p.Kind=-1;p.Enabled=0;p.Paused=0;p.Suspended=0;
}
void Destroy_Music_Manager(Music_Manager& p){Reset_Music_Manager(p);Free_Storage(p);}
bool Load_Music_Database(Music_Manager& target,const game_stl::String& filename){const std::string path(filename.c_str(),filename.Size);Document doc;if(engine_xml::Load(doc.Value,path,true))return false;
 const auto oldCount=target.Events.size();const auto additional=static_cast<std::size_t>(doc.Value.Root->Children.ActiveCount);if(oldCount>INT32_MAX || additional>INT32_MAX-oldCount)throw std::length_error("Music event index overflow");
 if(target.State.size()!=oldCount)throw std::logic_error("Music event/state count mismatch");
 Stage stage;auto& p=stage.Value;Allocate(p.Events,oldCount+additional);if(oldCount)std::memcpy(p.Events.First,target.Events.First,oldCount*sizeof(Music_Event*));p.Events.Last=p.Events.First+oldCount;stage.Borrowed=oldCount;
 Allocate(p.State,oldCount+additional);if(oldCount)std::memcpy(p.State.First,target.State.First,oldCount*sizeof(std::uint32_t));p.State.Last=p.State.First+oldCount;
 if(target.Map.Head)for(auto* n=target.Map.Head->Next;n!=target.Map.Head;n=n->Next)Put(p,n->Key,reinterpret_cast<Music_Event*>(n->Value));
 for(std::size_t i=0;i<additional;++i){doc.Value.Selected=doc.Value.Root->Children.Vector[i];
  void* memory=foundation::Allocate(sizeof(Music_Event));try{Construct_Music_Event(*static_cast<Music_Event*>(memory),&doc.Value,static_cast<std::int32_t>(oldCount+i));}catch(...){foundation::Deallocate(memory);throw;}
  auto* value=static_cast<Music_Event*>(memory);*p.Events.Last++=value;*p.State.Last++=0;Put(p,Hash(std::string(value->Name.c_str(),value->Name.Size)),value);
 }
 p.Enabled=1;p.Paused=0;p.Kind=-1;p.Suspended=0;p.NextId=target.NextId;
 std::swap(p.Playbacks,target.Playbacks);std::swap(p,target);return true;
}
}
