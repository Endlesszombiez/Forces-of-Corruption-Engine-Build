#include "game/config/production.hpp"
#include "game/foundation/integer_parsing.hpp"
#include "game/foundation/string_case.hpp"
#include <cstdlib>
#include <cstring>
#include <new>
#include <stdexcept>
namespace engine::config {
namespace {
struct Entry {void* Owner;Production_Configuration Value;Entry* Next;};
struct Store {
 Entry* Head=nullptr;Entry* Bound=nullptr;
 ~Store(){while(Head){auto* next=Head->Next;Head->~Entry();foundation::Deallocate_Sized(Head,sizeof(Entry));Head=next;}}
};
Store& Configurations(){static Store value;return value;}
Entry& Get(void* owner){
 if(!owner)throw std::invalid_argument("Production configuration requires GameConstants owner");
 auto& store=Configurations();for(auto* p=store.Head;p;p=p->Next)if(p->Owner==owner)return *p;
 auto* entry=::new(foundation::Allocate(sizeof(Entry)))Entry{owner,{},store.Head};store.Head=entry;return *entry;
}
enum class Kind {Float,Integer,Boolean};
struct Property {const char* Name;std::size_t OwnerOffset,ValueOffset;Kind Type;std::uint32_t Default;};
constexpr Property properties[]{
 {"Production_Speed_Factor",0x120,offsetof(Production_Configuration,Speed_Factor),Kind::Float,0x3f800000},
 {"Pay_As_You_Go",0x320,offsetof(Production_Configuration,Pay_As_You_Go),Kind::Boolean,1},
 {"Max_Build_Queue",0x11778,offsetof(Production_Configuration,Queue_Limit),Kind::Integer,5},
 {"AI_Uses_Galactic_Pop_Cap",0x11ebc,offsetof(Production_Configuration,AI_Uses_Pop_Cap),Kind::Boolean,0},
 {"Production_Speed_Mod_Base_Vs_Tech_0",0x15d4,offsetof(Production_Configuration,Tech_Speed),Kind::Float,0x3f800000},
 {"Production_Speed_Mod_Base_Vs_Tech_1",0x15d8,offsetof(Production_Configuration,Tech_Speed)+4,Kind::Float,0x3f800000},
 {"Production_Speed_Mod_Base_Vs_Tech_2",0x15dc,offsetof(Production_Configuration,Tech_Speed)+8,Kind::Float,0x3f800000},
 {"Production_Speed_Mod_Base_Vs_Tech_3",0x15e0,offsetof(Production_Configuration,Tech_Speed)+12,Kind::Float,0x3f800000},
 {"Production_Speed_Mod_Base_Vs_Tech_4",0x15e4,offsetof(Production_Configuration,Tech_Speed)+16,Kind::Float,0x3f800000},
 {"CB_Flash_Count",0x1248,offsetof(Production_Configuration,CB_Flash_Count),Kind::Integer,3},
 {"Allow_Reinforcement_Percentage_Normalized",0x10cc,offsetof(Production_Configuration,Allow_Reinforcement_Percentage_Normalized),Kind::Float,0x3ecccccd}
};
void Publish(void* owner,const Property& p,std::uint32_t bits){
 auto& value=Get(owner).Value;const auto bytes=p.Type==Kind::Boolean?1:4;
 std::memcpy(reinterpret_cast<unsigned char*>(&value)+p.ValueOffset,&bits,bytes);
 std::memcpy(static_cast<unsigned char*>(owner)+p.OwnerOffset,&bits,bytes);
}
}
void Construct_Production_Configuration(void* owner){Get(owner).Value={};}
void Destroy_Production_Configuration(void* owner) noexcept {
 auto& store=Configurations();for(auto** p=&store.Head;*p;p=&(*p)->Next)if((*p)->Owner==owner){auto* old=*p;*p=old->Next;if(store.Bound==old)store.Bound=nullptr;old->~Entry();foundation::Deallocate_Sized(old,sizeof(Entry));return;}
}
void Reset_Production_Setting(void* owner,Production_Setting setting){const auto i=static_cast<unsigned>(setting);if(i>=sizeof(properties)/sizeof(*properties))throw std::invalid_argument("Unknown production setting");Publish(owner,properties[i],properties[i].Default);}
void Bind_Production_Configuration(void* owner){Configurations().Bound=owner?&Get(owner):nullptr;}
void* Production_Configuration_Owner() noexcept {auto* p=Configurations().Bound;return p?p->Owner:nullptr;}
const Production_Configuration& Production_Configuration_For(void* owner){return Get(owner).Value;}
const Production_Configuration& Current_Production_Configuration(){auto* p=Configurations().Bound;if(!p)throw std::logic_error("Production configuration has not been bound");return p->Value;}
bool Apply_Production_Property(void* owner,const game_stl::String& name,const game_stl::String& value){
 const Property* property=nullptr;for(const auto& p:properties)if(!foundation::Compare_Case_Insensitive(name.c_str(),p.Name)){property=&p;break;}
 if(!property)return false;if(!value.Size || (value.Size==3&&!std::memcmp(value.c_str(),"TBD",3)))return true;
 std::uint32_t bits=0;switch(property->Type){
 case Kind::Float:{const auto number=static_cast<float>(std::atof(value.c_str()));std::memcpy(&bits,&number,4);break;}
 case Kind::Integer:bits=static_cast<std::uint32_t>(foundation::Parse_Integer(value.c_str()));break;
 case Kind::Boolean:{const auto c=value.c_str()[0];bits=(value.Size==1&&c=='1')||c=='Y'||c=='y'||c=='T'||c=='t';break;}
 }Publish(owner,*property,bits);return true;
}
}
