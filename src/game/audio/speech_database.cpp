#include "speech_database.hpp"
#include "game/core/debug.hpp"
#include "lifecycle.hpp"
#include "game/foundation/named_reference_registry.hpp"
#include "game/foundation/memory.hpp"
#include "game/foundation/string_case.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ng/leaf_api_ng.hpp"
#include "game/leaf/leaf_jm/leaf_api_jm.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_wa/leaf_api_wa.hpp"
#include "game/leaf/leaf_bk/leaf_api_bk.hpp"
#include "game/leaf/leaf_fv/leaf_api_fv.hpp"
#include "game/leaf/leaf_oe/leaf_api_oe.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/factions/database_runtime.hpp"
#include "game/localization/language.hpp"
#include "game/modes/manager.hpp"
#include "game/statics/static_templates.hpp"
#include "game/xml/document.hpp"
#include <cstring>
#include <new>
#include <stdexcept>
#include <utility>
namespace audio {
namespace {
std::int32_t depth=0,conversationPhase=-1;Speech_Conversation conversation;std::uint8_t dispatching=0,completion=1;
struct Reset_Frame {Speech_Manager* Owner;Reset_Frame* Previous;bool ClearCallbacks=false,Destroy=false;static thread_local Reset_Frame* Active;Reset_Frame(Speech_Manager& p,bool clear):Owner(&p),Previous(Active),ClearCallbacks(clear){Active=this;}~Reset_Frame(){Active=Previous;}};
thread_local Reset_Frame* Reset_Frame::Active=nullptr;
Reset_Frame* Resetting(Speech_Manager& p){for(auto* f=Reset_Frame::Active;f;f=f->Previous)if(f->Owner==&p)return f;return nullptr;}
struct Event_Borrow {Speech_Event* Event;Event_Borrow* Previous;bool Retired=false;static thread_local Event_Borrow* Active;explicit Event_Borrow(Speech_Event* p):Event(p),Previous(Active){Active=this;}~Event_Borrow(){Active=Previous;if(Retired){Destroy_Speech_Event(*Event);foundation::Deallocate(Event);}}};
thread_local Event_Borrow* Event_Borrow::Active=nullptr;
bool Retired(Speech_Event* p){for(auto* f=Event_Borrow::Active;f;f=f->Previous)if(f->Event==p && f->Retired)return true;return false;}
void Retire(Speech_Event* p){Event_Borrow* oldest=nullptr;for(auto* f=Event_Borrow::Active;f;f=f->Previous)if(f->Event==p)oldest=f;if(oldest)oldest->Retired=true;else{Destroy_Speech_Event(*p);foundation::Deallocate(p);}}

struct Text {game_stl::String Value;explicit Text(const std::string& s){game_stl::Construct_Empty(&Value);leaf::Assign_String_TA(&Value,s.data(),s.size());}~Text(){game_stl::Tidy(&Value);}};
struct Document{engine_xml::Document Value;~Document(){engine_xml::Clear(Value);}};
std::uint32_t Hash(std::string text){foundation::Uppercase(text.data());return leaf::crc32_bytes_Entry(text.c_str(),static_cast<std::uint32_t>(text.size()),0);}
void Put(foundation::UInt32PointerMap& p,std::uint32_t key,Speech_Event* event){struct Pair{std::uint32_t Key,Padding;std::uint64_t Value;}value{key,0,reinterpret_cast<std::uint64_t>(event)};foundation::UInt32PointerResult result{};leaf::Insert_Unsigned_Qword_NG(&p,&result,&value);}
void Free_Events(game_stl::Vector<Speech_Event*>& p,std::size_t borrowed=0)noexcept {if(p.First){for(auto** at=p.First+borrowed;at!=p.Last;++at)if(*at){Destroy_Speech_Event(**at);foundation::Deallocate(*at);}game_stl::Free_Storage(&p);}}
struct Stage {foundation::UInt32PointerMap Map{};game_stl::Vector<Speech_Event*> Events{};std::size_t Borrowed=0;Stage(){foundation::Initialize_UInt32_Pointer_Map(&Map);}~Stage(){Free_Events(Events,Borrowed);foundation::Destroy_UInt32_Pointer_Map(&Map);}};
struct Global {Speech_Manager Value;Global(){foundation::Initialize_UInt32_Pointer_Map(&Value.Map);}~Global(){conversation={};conversationPhase=-1;Destroy_Speech_Manager(Value);}};
Global& Owner(){(void)Primary_Audio();(void)foundation::Named_References(foundation::Named_Reference_Kind::Speech);(void)engine::factions::Primary();static Global p;return p;}
void Dispatch(Speech_Event& p,engine_xml::Document& doc,Text& key,Text& value,bool sub=false){if(!statics::Script_Dispatch_Thunk<0x140a33c30,0x38,3>(foundation::Property_Indexes(),reinterpret_cast<std::uint64_t>(&key.Value),reinterpret_cast<std::uint64_t>(&value.Value),reinterpret_cast<std::uint64_t>(&p),reinterpret_cast<std::uint64_t>(&doc),false))Debug_Printf(sub?"Warning: SpeechEventClass::Parse_Database_Entry() - Unprocessed sub-object list '%s' in object '%s'.\n":"Warning: SpeechEventClass::Parse_Database_Entry() - Unprocessed entry '%s' in object '%s'.\n",key.Value.c_str(),p.Name.c_str());}
void Traverse(Speech_Event& p,engine_xml::Document& doc){do{
 std::string name,value;engine_xml::Name(&doc,&name);engine_xml::Text(&doc,&value);Text key(name),text(value);if(value=="TBD")Debug_Printf("Warning: SpeechEventClass::Parse_Database_Entry() - %s key %s value is TBD.\n",p.Name.c_str(),key.Value.c_str());else Dispatch(p,doc,key,text);
 if(engine_xml::Has_Children(&doc)){std::string sub;engine_xml::Lookup(&doc,"SubObjectList",&sub);if(sub=="Yes")Dispatch(p,doc,key,key,true);else{auto status=engine_xml::Enter(&doc);if(static_cast<std::int32_t>(status)>=0 && status!=1){++depth;Traverse(p,doc);engine_xml::Leave(&doc);--depth;}}}
 if(depth<=0 || engine_xml::Next(&doc)!=0)return;
 }while(true);}
// Native callback ABI: vtable,data,count,capacity. Stage all name copies before
// releasing any queue record; a stream-close failure keeps every record retryable.
struct Killed_Names {virtual ~Killed_Names(){for(int i=0;i<Count;++i)game_stl::Tidy(Data+i);if(Data)game_stl::Deallocate_Bytes(Data,static_cast<std::size_t>(Capacity)*sizeof(*Data));}
 game_stl::String* Data=nullptr;int Count=0,Capacity=0;
 void Prepare(const Speech_Manager& p){Capacity=static_cast<int>(p.Queue.size());if(!Capacity)return;Data=static_cast<game_stl::String*>(game_stl::Allocate_Bytes(static_cast<std::size_t>(Capacity)*sizeof(*Data)));for(int i=0;i<Capacity;++i)game_stl::Construct_Empty(Data+i);Count=Capacity;int i=0;for(auto** at=p.Queue.First;at!=p.Queue.Last;++at,++i)if(*at && (*at)->Event)leaf::Assign_String_TA(Data+i,(*at)->Event->Name.c_str(),(*at)->Event->Name.Size);}
};
}
const char* const* Speech_Conversation_Names()noexcept{static const char* const names[]={"Hero_Clash_Obiwan_Vader__Vader_01","Hero_Clash_Obiwan_Vader__Obiwan_01","Hero_Clash_Obiwan_Vader__Vader_02","Hero_Clash_Obiwan_Vader__Obiwan_02","Hero_Clash_Obiwan_Vader__Vader_03","Hero_Clash_Obiwan_Vader__Obiwan_03","Hero_Clash_Obiwan_Vader__Vader_04","Hero_Clash_Obiwan_Vader__Obiwan_04",nullptr};return names;}
Speech_Conversation& Speech_Conversation_State()noexcept{return conversation;}std::int32_t& Speech_Conversation_Phase()noexcept{return conversationPhase;}
Speech_Manager& Speech_Database(){return Owner().Value;}
std::int32_t Initialize_Speech_Database(){auto& p=Speech_Database();if(!p.Map.Head)foundation::Initialize_UInt32_Pointer_Map(&p.Map);return 0;}
void Shutdown_Speech_Database(){Destroy_Speech_Manager(Speech_Database());}
void Construct_Speech_Manager(Speech_Manager& p){new(&p)Speech_Manager;foundation::Initialize_UInt32_Pointer_Map(&p.Map);}
void Destroy_Speech_Event(Speech_Event& p)noexcept{leaf::Reset_Member_Block_JM(&p);}
void Construct_Speech_Event(Speech_Event& p,void* cursor){std::memset(&p,0,sizeof p);game_stl::Construct_Empty(&p.Name);p.Volume=100;try{if(cursor)Parse_Speech_Event(p,cursor);p.Volume=p.Volume<100?p.Volume:100;}catch(...){Destroy_Speech_Event(p);throw;}}
std::int32_t Speech_Parse_Depth()noexcept{return depth;}
void Parse_Speech_Event(Speech_Event& p,void* cursor){if(!cursor)return;auto& doc=*static_cast<engine_xml::Document*>(cursor);struct Restore{engine_xml::Document& Doc;engine_xml::Node* Node;int Depth;bool Done=false;~Restore(){depth=Depth;if(!Done)Doc.Selected=Node;}}restore{doc,doc.Selected,depth};
 if(!depth){std::string name;engine_xml::Lookup(&doc,"Name",&name);leaf::Assign_String_TA(&p.Name,name.data(),name.size());p.Crc=leaf::crc32_bytes_Entry(name.data(),static_cast<std::uint32_t>(name.size()),0);}Traverse(p,doc);restore.Done=true;}
Speech_Event* Find_Speech_Event(Speech_Manager& p,const game_stl::String& name){if(!name.Size || !p.Map.Head || !p.Map.Count)return nullptr;auto* node=foundation::Find_UInt32_Pointer_Map(&p.Map,Hash(std::string(name.c_str(),name.Size)));return node && node!=p.Map.Head?reinterpret_cast<Speech_Event*>(node->Value):nullptr;}
bool Load_Speech_Database(Speech_Manager& target,const game_stl::String& filename){const std::string path(filename.c_str(),filename.Size);Document doc;if(engine_xml::Load(doc.Value,path,true))return false;
 auto oldCount=target.Events.size();auto additional=static_cast<std::size_t>(doc.Value.Root->Children.ActiveCount);if(oldCount>INT32_MAX || additional>INT32_MAX-oldCount)throw std::length_error("Speech count overflow");Stage stage;auto count=oldCount+additional;
 if(count){stage.Events.First=static_cast<Speech_Event**>(game_stl::Allocate_Bytes(count*sizeof(Speech_Event*)));stage.Events.Last=stage.Events.First;stage.Events.End=stage.Events.First+count;}
 if(oldCount){std::memcpy(stage.Events.First,target.Events.First,oldCount*sizeof(Speech_Event*));stage.Events.Last+=oldCount;}stage.Borrowed=oldCount;
 if(target.Map.Head)for(auto* n=target.Map.Head->Next;n!=target.Map.Head;n=n->Next)Put(stage.Map,n->Key,reinterpret_cast<Speech_Event*>(n->Value));
 for(std::size_t i=0;i<additional;++i){doc.Value.Selected=doc.Value.Root->Children.Vector[i];auto* p=static_cast<Speech_Event*>(foundation::Allocate(sizeof(Speech_Event)));try{Construct_Speech_Event(*p,&doc.Value);}catch(...){foundation::Deallocate(p);throw;}*stage.Events.Last++=p;Put(stage.Map,Hash(std::string(p->Name.c_str(),p->Name.Size)),p);}
 std::swap(target.Map,stage.Map);std::swap(target.Events,stage.Events);target.Enabled=1;target.State=0;return true;
}
bool Queue_Speech(Speech_Manager& p,Speech_Event* event){if(!event || Retired(event))return false;auto* queued=static_cast<Speech_Queued*>(foundation::Allocate(sizeof(Speech_Queued)));std::memset(queued,0,sizeof *queued);queued->Event=event;queued->Language=localization::Current_As<std::uint32_t>();queued->Handle=-1;
 try{if(p.Queue.Last==p.Queue.End)leaf::Insert_Qword_SV(&p.Queue,p.Queue.Last,&queued);else *p.Queue.Last++=queued;}catch(...){foundation::Deallocate(queued);throw;}return true;}
void Clear_Speech_Queue(Speech_Manager& p,std::uint8_t notify){if(p.Queue.First==p.Queue.Last)return;Killed_Names names;names.Prepare(p);
 for(auto** at=p.Queue.First;at!=p.Queue.Last;++at){auto* q=*at;if(q && q->Playing==1 && leaf::Is_Ambient_Stream_Playing(Primary_Audio_Field<void,0xf40>(),static_cast<int>(q->Handle)))leaf::Remove_Stream_Record_By_Id(Primary_Audio_Field<void,0xf40>(),static_cast<int>(q->Handle));}
 leaf::Close_All_Audio_Streams_OE(Primary_Audio_Field<void,0xf40>());
 for(auto** at=p.Queue.First;at!=p.Queue.Last;++at){foundation::Deallocate(*at);*at=nullptr;}p.Queue.Last=p.Queue.First;
 if(notify==1)if(auto* mode=*engine::modes::Manager_Field<std::uint8_t*,0x38>())leaf::Notify_Speech_Finished_WA(mode+0xa0,&names);
}
void Invalidate_Speech_Borrowers(Speech_Event* event)noexcept{foundation::Invalidate_Live_Speech_References(event);if(conversation.Event==event)conversation.Event=nullptr;
 auto invalidate=[&](void* mode){if(!mode)return;auto* bytes=static_cast<std::uint8_t*>(mode);auto** value=reinterpret_cast<void**>(bytes+0x2d8);if(*value==event){*value=nullptr;*reinterpret_cast<std::int32_t*>(bytes+0x2d4)=0;}};
 auto& manager=*static_cast<engine::modes::ModeManagerGlobals*>(engine::modes::Manager_Storage());invalidate(manager.Pointer38);auto& modes=*reinterpret_cast<DynamicVectorClass<void*>*>(&manager.ModesVTable);for(int i=0;i<modes.ActiveCount;++i)invalidate(modes.Vector[i]);
}
std::uint8_t& Speech_Completion_Flag()noexcept{return completion;}
std::uint8_t& Speech_Dispatch_Flag()noexcept{return dispatching;}
void Dispatch_Speech_Callbacks(Speech_Manager& p,Speech_Event* event,bool guarded){if(guarded && dispatching)return;struct Flag{bool Guarded;std::uint8_t Previous;Flag(bool value):Guarded(value),Previous(dispatching){if(Guarded)dispatching=1;}~Flag(){if(Guarded)dispatching=Previous;}} flag(guarded);Event_Borrow borrow(event);
 for(int i=0;i<p.Callbacks.Count();++i)if(auto* target=p.Callbacks[i])reinterpret_cast<void(*)(void*)>(target)(event);
}
void Reset_Speech_Manager(Speech_Manager& p,bool clearCallbacks,bool notify){
 if(auto* active=Resetting(p)){active->ClearCallbacks|=clearCallbacks;return;}
 Reset_Frame frame(p,clearCallbacks);Clear_Speech_Queue(p,notify?1:0);
 // Notification may load definitions or queue new speech. Reset owns the full
 // transition:drain requeued records without recursively notifying them.
 Clear_Speech_Queue(p,0);
 for(auto** at=p.Events.First;at!=p.Events.Last;++at)if(*at){Invalidate_Speech_Borrowers(*at);Retire(*at);*at=nullptr;}
 if(p.Events.First)game_stl::Free_Storage(&p.Events);foundation::Clear_UInt32_Pointer_Map(&p.Map);p.Enabled=0;p.State=0;if(frame.ClearCallbacks)p.Callbacks.Clear();
 if(frame.Destroy){if(p.Queue.First)game_stl::Free_Storage(&p.Queue);foundation::Destroy_UInt32_Pointer_Map(&p.Map);}
}
void Destroy_Speech_Manager(Speech_Manager& p){if(auto* active=Resetting(p)){active->ClearCallbacks=true;active->Destroy=true;return;}Reset_Speech_Manager(p,true,false);if(p.Queue.First)game_stl::Free_Storage(&p.Queue);foundation::Destroy_UInt32_Pointer_Map(&p.Map);}
void Destroy_Speech_Callbacks(void* raw){static_cast<foundation::OwnedTrivialVector<void*>*>(raw)->Clear();}
void* Delete_Speech_Callbacks(void* raw,std::uint32_t flags){Destroy_Speech_Callbacks(raw);if(flags&1)foundation::Deallocate(raw);return raw;}
}
