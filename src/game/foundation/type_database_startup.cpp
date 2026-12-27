#include "type_database_startup.hpp"
#include "game/foundation/reference_batch.hpp"
#include "game/foundation/owned_trivial_vector.hpp"
#include "game/foundation/name_references.hpp"
#include "game/foundation/named_reference_registry.hpp"
#include "game/audio/sfx_database.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/audio/sfx_event_reference.hpp"
#include "game/audio/music_database.hpp"
#include "game/audio/music_event_reference.hpp"
#include "game/leaf/leaf_abs/leaf_api_abs.hpp"
#include "game/leaf/leaf_bb/leaf_api_bb.hpp"
#include "game/leaf/leaf_zf/leaf_api_zf.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/io/file_class.hpp"
#include "game/xml/document.hpp"
#include "game/core/debug.hpp"
#include <cstring>
#include <memory>
#include <string>
#include <limits>
#include <utility>
namespace foundation {
namespace {
struct Lock {CRITICAL_SECTION& Value;explicit Lock(CRITICAL_SECTION& value):Value(value){EnterCriticalSection(&Value);}~Lock(){LeaveCriticalSection(&Value);}};
struct Document {engine_xml::Document Value;~Document(){engine_xml::Clear(Value);}};
struct Filename {game_stl::ListNode Link;game_stl::String Name;};
static_assert(sizeof(Filename)==0x30&&offsetof(Filename,Name)==0x10);
struct Free_Filename {void operator()(Filename* p)const noexcept{if(p){game_stl::Tidy(&p->Name);Deallocate_Sized(p,0x30);}}};
struct Files {
 game_stl::ListNode Head{&Head,&Head};std::uint64_t Count=0;OwnedTrivialVector<std::uint64_t> Times;
 ~Files(){auto* p=Head.Next;while(p!=&Head){auto* next=p->Next;Free_Filename{}(reinterpret_cast<Filename*>(p));p=next;}}
 void Append(Filename* p){p->Link={&Head,Head.Prev};Head.Prev->Next=&p->Link;Head.Prev=&p->Link;++Count;}
};
struct Script {Type_Directory_Record Value;Script(){game_stl::Construct_Empty(&Value.Name);Value.First=Value.Second=0;}~Script(){game_stl::Tidy(&Value.Name);}};
// Existing coordinator fields, from its native type reparse/script passes.
struct Type_View {std::uint8_t Pad0[0x68];std::uint8_t Parsed;std::uint8_t Pad69[0xf7];game_stl::String Filename;std::uint8_t Pad180[0x1958];game_stl::String Script;};
static_assert(offsetof(Type_View,Filename)==0x160&&offsetof(Type_View,Script)==0x1ad8);
bool Read_Files(Type_Directory_Storage& d,const char* manifest){
 if(!manifest)return false;
 Document doc;if(static_cast<std::int32_t>(engine_xml::Load(doc.Value,manifest,true))<0)return false;
 Files staged;staged.Times.IsAllocated=(d.Timestamps.CapacityFlags>>31)?-1:0;
 auto* times=static_cast<const std::uint64_t*>(d.Timestamps.Data);for(int i=0;i<d.Timestamps.Count;++i)staged.Times.Append(times[i]);
 do{
  std::string name;engine_xml::Text(&doc.Value,&name);const std::string path=".\\Data\\XML\\"+name;FileClass file(path);
  if(file.Open(FILE_ACCESS_READ,false)){
   if(d.Filenames.Size+staged.Count>=0x555555555555555ULL)throw std::length_error("Type filename list too long");
   auto* raw=static_cast<Filename*>(Allocate(0x30));game_stl::Construct_Empty(&raw->Name);std::unique_ptr<Filename,Free_Filename> node(raw);
   leaf::Assign_String_TA(&raw->Name,name.data(),name.size());const auto timestamp=file.Get_Date_Time();staged.Times.Append(timestamp);staged.Append(node.release());
  }else Debug_Printf("Error: Read_Parse_Game_Object_Databases failed to find specified file - %s\n",path.c_str());
 }while(engine_xml::Next(&doc.Value)==0);
 // All nodes and the matching timestamp array are complete before publication.
 if(staged.Count){auto* head=d.Filenames.Head;auto* first=staged.Head.Next;auto* last=staged.Head.Prev;first->Prev=head->Prev;head->Prev->Next=first;last->Next=head;head->Prev=last;d.Filenames.Size+=staged.Count;staged.Head.Next=staged.Head.Prev=&staged.Head;staged.Count=0;}
 auto* native=reinterpret_cast<Type_Directory_Vector*>(staged.Times.Storage());std::swap(d.Timestamps.Data,native->Data);std::swap(d.Timestamps.Count,native->Count);std::swap(d.Timestamps.CapacityFlags,native->CapacityFlags);return true;
}
bool Track_Script(Type_Directory_Storage& d,const char* script,void* type){
 if(!script||!*script)return false;
 std::string path=".\\Data\\Scripts\\GameObject\\";path+=script;if(!std::strchr(script,'.'))path+=".lua";
 FileClass file(path);if(!file.Open(FILE_ACCESS_READ,false)){Debug_Printf("Error: Read_Parse_Game_Object_Databases failed to find specified file - %s\n",path.c_str());return false;}
 Script pending;leaf::Assign_String_TA(&pending.Value.Name,path.data(),path.size());pending.Value.First=file.Get_Date_Time();pending.Value.Second=reinterpret_cast<std::uint64_t>(type);
 auto& v=d.Scripts;
 if(v.Last==v.End){
  const auto size=v.First?v.size():0;const auto capacity=v.First?v.capacity():0;constexpr auto maximum=0x555555555555555ULL;if(size==maximum)throw std::length_error("Type script list too long");
  const auto grown=capacity>maximum-capacity/2?maximum:capacity+capacity/2;const auto next=(std::max)(size+1,grown);auto* data=static_cast<Type_Directory_Record*>(game_stl::Allocate_Bytes(next*0x30));
  Move_Type_Directory_Records(v.First,v.Last,data,&v);if(v.First)game_stl::Free_Storage(&v);v={data,data+size,data+next};
 }
 *v.Last=pending.Value;game_stl::Construct_Empty(&pending.Value.Name);++v.Last;return true;
}
}
bool Read_Type_Database_Files(Type_Directory_Storage& directory,const char* manifest){Lock lock(directory.Lock);return Read_Files(directory,manifest);}
bool Track_Type_Database_Script(Type_Directory_Storage& directory,const char* script,void* type){Lock lock(directory.Lock);return Track_Script(directory,script,type);}
bool Load_Type_Databases(Type_Directory_Storage& d,const char* manifest){
 Lock lock(d.Lock);if(!Read_Files(d,manifest))return false;
 for(std::int32_t pass=0;pass<10;++pass){
  {
   ReferenceBatch names(Name_Entry_Registry());
   ReferenceBatch vectors(Name_Vector_Registry());
   ReferenceBatch sounds(audio::Sound_References());
   for(auto* node=d.Filenames.Head->Next;node!=d.Filenames.Head;node=node->Next){auto& name=reinterpret_cast<Filename*>(node)->Name;
    if(pass==0)leaf::Load_Game_Object_Database_ABS(&d,&name,0,0);
    else for(std::int32_t i=0;i<d.Types.Count;++i){auto* type=static_cast<Type_View*>(static_cast<void**>(d.Types.Data)[i]);if(type&&!type->Parsed&&type->Filename.Size==name.Size&&std::memcmp(type->Filename.c_str(),name.c_str(),name.Size)==0)leaf::Load_Game_Object_Database_ABS(&d,&name,0,1);}
   }
  }
  leaf::Call_Entries_Of_Two_Lists();audio::Resolve_SFX_References(*audio::Primary_Sound_Manager_Field<audio::SoundManagerStorage,0>());Resolve_Primary_Speech_References();audio::Resolve_Primary_Music_References();Resolve_Primary_Faction_References();
  const auto count=static_cast<std::int64_t>(d.Types.Count);bool complete=true;
  for(std::int64_t i=0;i<count;++i){auto* type=static_cast<Type_View*>(static_cast<void**>(d.Types.Data)[i]);leaf::Resolve_Type_Definitions_ZF(type);if(!type->Parsed){complete=false;continue;}if(type->Script.Size)Track_Script(d,type->Script.c_str(),type);}
  if(complete)break;
 }
 leaf::Release_Two_Static_Buffers();d.ExtraTypes.Count=0;audio::Clear_Sound_References();Clear_Speech_References();audio::Clear_Music_References();Clear_Faction_References();return true;
}
}
