#include "startup_fonts.hpp"
#include "game/foundation/integer_parsing.hpp"
#include "game/foundation/string_case.hpp"
#include <cstring>
#include <memory>
#include <stdexcept>
namespace engine::text {
namespace {
struct Entry {void* Owner;Startup_Font_Configuration Value;Entry* Next;};
struct Configuration_Owner {
 Entry* Head=nullptr;Entry* Bound=nullptr;
 ~Configuration_Owner(){while(Head){auto* next=Head->Next;Head->~Entry();foundation::Deallocate_Sized(Head,sizeof(Entry));Head=next;}}
};
Configuration_Owner& Configurations(){static Configuration_Owner entries;return entries;}
Entry& Get(void* owner){
 if(!owner)throw std::invalid_argument("Game font configuration owner");
 auto& entries=Configurations();for(auto* p=entries.Head;p;p=p->Next)if(p->Owner==owner)return *p;
 auto* memory=foundation::Allocate(sizeof(Entry));Entry* entry=nullptr;try{entry=new(memory) Entry{owner,{},entries.Head};}catch(...){foundation::Deallocate_Sized(memory,sizeof(Entry));throw;}entries.Head=entry;return *entry;
}
struct Pending_Name {
 game_stl::String Text{};
 explicit Pending_Name(const game_stl::String& source){Text.Size=source.Size;Text.Capacity=15;if(source.Size<16)std::memcpy(Text.Buffer,source.c_str(),static_cast<std::size_t>(source.Size)+1);else{Text.Capacity=source.Size|15ULL;Text.Pointer=static_cast<char*>(game_stl::Allocate_Bytes(Text.Capacity+1));std::memcpy(Text.Pointer,source.c_str(),static_cast<std::size_t>(source.Size)+1);}}
 ~Pending_Name(){game_stl::Tidy(&Text);}
};
}
void Construct_Startup_Font_Configuration(void* owner){auto& value=Get(owner).Value;value=Startup_Font_Configuration{};}
void Reset_Startup_Font_Configuration(void* owner){
 auto& value=Get(owner).Value;std::string win="Arial Unicode MS",pending="Arial Unicode MS";
 value.Win_Lose_Name.swap(win);value.Battle_Pending_Name.swap(pending);value.Size=7;value.Win_Lose_Size=value.Battle_Pending_Size=36;
}
void Destroy_Startup_Font_Configuration(void* owner)noexcept{
 auto& entries=Configurations();for(auto** p=&entries.Head;*p;p=&(*p)->Next)if((*p)->Owner==owner){auto* old=*p;*p=old->Next;if(entries.Bound==old)entries.Bound=nullptr;old->~Entry();foundation::Deallocate_Sized(old,sizeof(Entry));return;}
}
void Bind_Startup_Font_Configuration(void* owner){Configurations().Bound=&Get(owner);}
const Startup_Font_Configuration& Startup_Font_Configuration_For(void* owner){return Get(owner).Value;}
const Startup_Font_Configuration& Current_Startup_Font_Configuration(){auto* entry=Configurations().Bound;if(!entry)throw std::logic_error("Game font configuration has not been bound");return entry->Value;}
bool Apply_Startup_Font_Property(void* owner,const game_stl::String& key,const game_stl::String& value){
 struct Property {const char* Key;std::size_t Offset;unsigned Kind;bool Name;};
 static constexpr Property properties[]={
  {"Game_Object_Name_Font_Name",0x510,0,true},{"Game_Object_Name_Font_Size",0x530,0,false},
  {"Win_Lose_Message_Font",0x380,1,true},{"Win_Lose_Message_Font_Size",0x3a0,1,false},
  {"Battle_Pending_Message_Font",0x548,2,true},{"Battle_Pending_Message_Font_Size",0x568,2,false}};
 const Property* property=nullptr;for(const auto& candidate:properties)if(!foundation::Compare_Case_Insensitive(key.c_str(),candidate.Key)){property=&candidate;break;}
 if(!property)return false;
 // The enclosing GameConstants parser skips these before type conversion.
 if(!value.Size || (value.Size==3 && !std::memcmp(value.c_str(),"TBD",3)))return true;
 auto& config=Get(owner).Value;
 std::string* names[]={&config.Object_Name,&config.Win_Lose_Name,&config.Battle_Pending_Name};
 std::int32_t* sizes[]={&config.Size,&config.Win_Lose_Size,&config.Battle_Pending_Size};
 if(property->Name){
  std::string native(value.c_str(),static_cast<std::size_t>(value.Size));Pending_Name legacy(value);
  auto& target=*reinterpret_cast<game_stl::String*>(static_cast<unsigned char*>(owner)+property->Offset);
  const auto previous=target;target=legacy.Text;legacy.Text=previous;names[property->Kind]->swap(native);
 }else{
  const auto parsed=foundation::Parse_Integer(value.c_str());std::memcpy(static_cast<unsigned char*>(owner)+property->Offset,&parsed,4);*sizes[property->Kind]=parsed;
 }
 return true;
}
}
