#include "weather_audio.hpp"
#include "game/foundation/dynamic_vector_destructors.hpp"
#include "game/foundation/property_registry.hpp"
#include "game/foundation/string_case.hpp"
#include "game/xml/document.hpp"
#include "game/io/file_class.hpp"
#include "game/core/debug.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_kq/leaf_api_kq.hpp"
#include <algorithm>
#include <cstdlib>
#include <cstring>
#include <stdexcept>
#include <string>
#include <vector>
namespace game {std::uint32_t crc32_bytes(const void*,std::uint32_t,std::uint32_t) noexcept;}
namespace audio {
namespace {
constinit Weather_Audio_Manager manager{};
constinit bool ready=false,busy=false,registered=false;
int depth=0;
using Any=foundation::AnyDynamicVector;
template<class T>void Delete_Array(void* p){
 if constexpr(std::is_same_v<T,Weather_Loop>)leaf::Delete_Weather_Loop_KQ(p,3);
 else if constexpr(std::is_same_v<T,Weather_Intermittent>)leaf::Delete_Weather_Intermittent_KQ(p,3);
 else leaf::Delete_Ambient_Entries_KQ(p,3);
}
template<class T>void Clear_Vector(void* p){
 if constexpr(std::is_same_v<T,Weather_Audio_Record>)foundation::Free_Dynamic_Vector_Storage(static_cast<Any*>(p),nullptr);
 else foundation::Free_Dynamic_Vector_Storage(static_cast<Any*>(p),Delete_Array<T>);
}
template<class T>void* Delete_Vector(void* p,std::uint32_t flags){Weather_Audio_Operation operation;Clear_Vector<T>(p);if(flags&1)foundation::Deallocate_Sized(p,0x18);return p;}
template<class T>void Install(DynamicVectorClass<T>& v){static void* table[]={reinterpret_cast<void*>(&Delete_Vector<T>)};v.VTable=table;}
template<class T>void Empty(T& value){value={};value.First.Capacity=15;value.Second.Capacity=15;}
template<class T>void Copy(T& to,const T& from){
 leaf::Assign_String_TA(&to.First,from.First.c_str(),from.First.Size);
 leaf::Assign_String_TA(&to.Second,from.Second.c_str(),from.Second.Size);
 if constexpr(std::is_same_v<T,Weather_Loop>)to.Threshold=from.Threshold;
 else std::copy(std::begin(from.Values),std::end(from.Values),std::begin(to.Values));
}
template<class T>void Resize(void* self,std::uint32_t requested,std::uint8_t activate,std::uint8_t preserve){
 if(requested>0x7fffffffu)throw std::length_error("Invalid weather audio capacity");
 auto& v=*static_cast<DynamicVectorClass<T>*>(self);const auto n=static_cast<std::int32_t>(requested);
 if(!n)Clear_Vector<T>(self);
 else{
  auto* old=v.Vector;T* data;const bool had=old!=nullptr;
  if(v.IsAllocated){const auto bytes=static_cast<std::size_t>(requested)*sizeof(T);data=static_cast<T*>(had?HeapReAlloc(GetProcessHeap(),0,old,bytes):HeapAlloc(GetProcessHeap(),0,bytes));if(!data)throw std::bad_alloc();}
  else{
   auto* cookie=static_cast<std::uint64_t*>(foundation::Allocate(static_cast<std::size_t>(requested)*sizeof(T)+8));*cookie=0;data=reinterpret_cast<T*>(cookie+1);
   try{for(std::int32_t i=0;i<n;++i){Empty(data[i]);++*cookie;}if(had&&preserve)for(std::int32_t i=0;i<std::min(n,static_cast<std::int32_t>(v.VectorMax));++i)Copy(data[i],old[i]);}
   catch(...){Delete_Array<T>(data);throw;}
   if(had)Delete_Array<T>(old);
  }
  v.Vector=data;v.VectorMax=n;v.ActiveCount=had?std::min(v.ActiveCount,n):0;
 }
 if(activate)v.ActiveCount=v.VectorMax;
}
void Construct(Weather_Audio_Manager& value){
 value={};value.Filename.Capacity=15;value.Weather=-1;
 Install(value.Intermittent);Install(value.Loops);Install(value.Ambient);
 for(int i=0;i<5;++i){Install(value.Loop_Groups[i]);Install(value.Intermittent_Groups[i]);}
}
void Clear(Weather_Audio_Manager& value){
 value.Loaded=0;value.Pause_Count=0;value.Active=0;value.Weather=-1;value.Countdown=0;
 value.Loop=nullptr;value.Event=nullptr;value.Minimum=0;value.Maximum=0;value.Flags=0;
 Clear_Vector<Weather_Intermittent>(&value.Intermittent);Clear_Vector<Weather_Loop>(&value.Loops);Clear_Vector<Weather_Ambient>(&value.Ambient);
 for(int i=0;i<5;++i){Clear_Vector<Weather_Audio_Record>(&value.Loop_Groups[i]);Clear_Vector<Weather_Audio_Record>(&value.Intermittent_Groups[i]);}
 for(auto& e:value.Environments)e={};
}
template<class T>struct Temporary{T Value;Temporary(){Empty(Value);}~Temporary(){game_stl::Tidy(&Value.Second);game_stl::Tidy(&Value.First);}};
template<class T>void Append(void* self,T& record){
 auto& v=*static_cast<DynamicVectorClass<T>*>(self);
 if(v.ActiveCount<0||v.VectorMax<0||v.ActiveCount>v.VectorMax)throw std::length_error("Invalid weather audio vector state");
 if(v.ActiveCount==v.VectorMax){auto capacity=static_cast<std::int32_t>(v.VectorMax);auto growth=std::max(capacity/10,10);if(capacity>0x7fffffff-growth)throw std::length_error("Weather audio vector too long");Resize<T>(self,capacity+growth,0,1);}
 auto& target=v.Vector[v.ActiveCount];
 // All string allocations and vector copies succeeded. Transfer ownership before publication.
 std::swap(target.First,record.First);std::swap(target.Second,record.Second);if constexpr(std::is_same_v<T,Weather_Loop>)target.Threshold=record.Threshold;else std::copy(std::begin(record.Values),std::end(record.Values),std::begin(target.Values));
 ++v.ActiveCount;
}
bool Convert(void* self,std::uint32_t type,const game_stl::String& text){
 if(text.Size>=0x2000)return true;
 // Local tokenization preserves the original delimiter set without shared strtok state.
 std::string buffer(text.c_str());std::vector<char*> tokens;char* p=buffer.data();
 while(*p){p+=std::strspn(p," ,\t\n\r");if(!*p)break;auto* first=p;p+=std::strcspn(p," ,\t\n\r");if(*p)*p++=0;tokens.push_back(first);}
 const auto needed=type==0x23?3u:type==0x24?5u:4u;if(tokens.size()<needed)return true;
 if(type==0x23){Temporary<Weather_Loop> pending;auto& rec=pending.Value;leaf::Assign_String_TA(&rec.First,tokens[0],std::strlen(tokens[0]));rec.Threshold=static_cast<float>(std::atof(tokens[1]));leaf::Assign_String_TA(&rec.Second,tokens[2],std::strlen(tokens[2]));Append(self,rec);}
 else if(type==0x24){Temporary<Weather_Intermittent> pending;auto& rec=pending.Value;leaf::Assign_String_TA(&rec.First,tokens[0],std::strlen(tokens[0]));leaf::Assign_String_TA(&rec.Second,tokens[2],std::strlen(tokens[2]));rec.Values[0]=static_cast<float>(std::atof(tokens[1]));rec.Values[1]=static_cast<float>(std::atof(tokens[3]));rec.Values[2]=static_cast<float>(std::atof(tokens[4]));Append(self,rec);}
 else if(type==0x26){Temporary<Weather_Ambient> pending;auto& rec=pending.Value;leaf::Assign_String_TA(&rec.First,tokens[0],std::strlen(tokens[0]));leaf::Assign_String_TA(&rec.Second,tokens[1],std::strlen(tokens[1]));rec.Values[0]=static_cast<float>(std::atof(tokens[2]));rec.Values[1]=static_cast<float>(std::atof(tokens[3]));Append(self,rec);}
 else return false;return true;
}
struct Cursor{engine_xml::Document& Doc;engine_xml::Node* Selected;int Depth;Cursor(engine_xml::Document& d):Doc(d),Selected(d.Selected),Depth(depth){}~Cursor(){Doc.Selected=Selected;depth=Depth;}};
void Parse(Weather_Audio_Manager& value,engine_xml::Document& doc){
 for(;;){std::string key,text;engine_xml::Name(&doc,&key);engine_xml::Text(&doc,&text);
  if(!text.empty()){
   if(text=="TBD")Debug_Printf("Warning: WeatherAudioManagerClass::Parse_Database_Entry() - key %s value is TBD.\n",key.c_str());
   else{
    // Reuse the immutable native table; do not feed long keys to BR's fixed stack buffer.
    const auto* descriptors=foundation::Property_Descriptors(0x140a41450);const foundation::Property_Descriptor* found=nullptr;
    if(key.size()<256){char upper[256];std::memcpy(upper,key.c_str(),key.size()+1);foundation::Uppercase(upper);auto hash=game::crc32_bytes(upper,static_cast<std::uint32_t>(std::strlen(upper)),0);
     for(unsigned i=0;i<3;++i){char candidate[256];std::strcpy(candidate,descriptors[i].Name);foundation::Uppercase(candidate);if(game::crc32_bytes(candidate,static_cast<std::uint32_t>(std::strlen(candidate)),0)==hash){found=descriptors+i;break;}}
    }
    if(found){Temporary<Weather_Ambient> input;leaf::Assign_String_TA(&input.Value.First,text.c_str(),text.size());Convert(reinterpret_cast<char*>(&value)+found->Member,found->Type,input.Value.First);}
    else Debug_Printf("Warning: WeatherAudioManagerClass::Parse_Database_Entry() - Unprocessed entry '%s'.\n",key.c_str());
   }
  }
  if(engine_xml::Has_Children(&doc)){auto result=engine_xml::Enter(&doc);if(static_cast<std::int32_t>(result)>=0&&result!=1){++depth;Parse(value,doc);engine_xml::Leave(&doc);--depth;}}
  if(depth<=0||engine_xml::Next(&doc)!=0)return;
 }
}
}
Weather_Audio_Operation::Weather_Audio_Operation(){if(busy)throw std::logic_error("Reentrant weather audio mutation");busy=true;}
Weather_Audio_Operation::~Weather_Audio_Operation(){busy=false;}
void Construct_Weather_Audio(Weather_Audio_Manager& value){Weather_Audio_Operation operation;Construct(value);}
void Clear_Weather_Audio(Weather_Audio_Manager& value){Weather_Audio_Operation operation;Clear(value);}
void Destroy_Weather_Audio(Weather_Audio_Manager& value){Weather_Audio_Operation operation;Clear(value);game_stl::Tidy(&value.Filename);}
Weather_Audio_Manager& Weather_Audio(){if(busy)throw std::logic_error("Reentrant weather audio singleton access");if(!ready){Weather_Audio_Operation operation;Construct(manager);if(!registered){if(std::atexit(Shutdown_Weather_Audio))throw std::runtime_error("Weather audio exit registration failed");registered=true;}ready=true;}return manager;}
std::int32_t Initialize_Weather_Audio(){(void)Weather_Audio();return 0;}
void Shutdown_Weather_Audio(){if(busy||!ready)return;Weather_Audio_Operation operation;auto pending=manager;manager={};ready=false;Clear(pending);game_stl::Tidy(&pending.Filename);}
void Parse_Weather_Audio(Weather_Audio_Manager& value,void* cursor){Weather_Audio_Operation operation;if(!cursor)return;auto& doc=*static_cast<engine_xml::Document*>(cursor);Cursor restore(doc);Parse(value,doc);}
int Weather_Audio_Parse_Depth()noexcept{return depth;}
bool Load_Weather_Audio(Weather_Audio_Manager& value,const game_stl::String& filename){
 Weather_Audio_Operation operation;std::string path(filename.c_str());value.Timestamp=0;Clear(value);
 struct Document{engine_xml::Document Value;~Document(){engine_xml::Clear(Value);}}doc;
 if(static_cast<std::int32_t>(engine_xml::Load(doc.Value,path,true))<0){Debug_Printf("Error: Can't create weather audio database from file %s\n",path.c_str());return false;}
 FileClass file(path.c_str());if(file.FileClass::Open(0,false)){value.Timestamp=file.FileClass::Get_Date_Time();file.FileClass::Close();}
 do{Cursor restore(doc.Value);Parse(value,doc.Value);}while(engine_xml::Next(&doc.Value)==0);
 leaf::Assign_String_TA(&value.Filename,path.c_str(),path.size());value.Loaded=1;value.Pause_Count=0;return true;
}
bool Convert_Weather_Audio_Record(void* vector,std::uint32_t type,const game_stl::String& text){Weather_Audio_Operation operation;return Convert(vector,type,text);}
void Resize_Weather_Audio_Vector(void* vector,std::uint32_t type,std::uint32_t capacity,std::uint8_t activate,std::uint8_t preserve){Weather_Audio_Operation operation;if(type==0x23)Resize<Weather_Loop>(vector,capacity,activate,preserve);else if(type==0x24)Resize<Weather_Intermittent>(vector,capacity,activate,preserve);else if(type==0x26)Resize<Weather_Ambient>(vector,capacity,activate,preserve);else throw std::invalid_argument("Unknown weather audio vector type");}
}
