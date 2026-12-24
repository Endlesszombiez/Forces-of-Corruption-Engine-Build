#include "game/config/modal.hpp"
#include "game/foundation/integer_parsing.hpp"
#include "game/foundation/string_case.hpp"
#include <cstdlib>
#include <cstring>
#include <new>
#include <stdexcept>
namespace engine::config {
namespace {
struct Entry {void* Owner;Modal_Configuration Value;Entry* Next;};
struct Store {
 Entry* Head=nullptr;Entry* Bound=nullptr;
 ~Store(){while(Head){auto* next=Head->Next;Head->~Entry();foundation::Deallocate_Sized(Head,sizeof(Entry));Head=next;}}
};
Store& Configurations(){static Store value;return value;}
Entry& Get(void* owner){
 if(!owner)throw std::invalid_argument("Modal configuration requires GameConstants owner");
 auto& store=Configurations();for(auto* p=store.Head;p;p=p->Next)if(p->Owner==owner)return *p;
 auto* entry=::new(foundation::Allocate(sizeof(Entry)))Entry{owner,{},store.Head};store.Head=entry;return *entry;
}
enum class Kind {Float,Integer,Boolean};
struct Property {const char* Name;std::size_t OwnerOffset,ValueOffset;Kind Type;std::uint32_t Default;};
constexpr Property properties[]{
 {"Camera_FX_Manager_Letterbox_Height",0x11b34,offsetof(Modal_Configuration,Letterbox_Height),Kind::Float,0x3d4ccccd}
};
void Publish(void* owner,const Property& p,std::uint32_t bits){
 auto& value=Get(owner).Value;const auto bytes=p.Type==Kind::Boolean?1:4;
 std::memcpy(reinterpret_cast<unsigned char*>(&value)+p.ValueOffset,&bits,bytes);
 std::memcpy(static_cast<unsigned char*>(owner)+p.OwnerOffset,&bits,bytes);
}
}
void Construct_Modal_Configuration(void* owner){Get(owner).Value={};}
void Destroy_Modal_Configuration(void* owner) noexcept {
 auto& store=Configurations();for(auto** p=&store.Head;*p;p=&(*p)->Next)if((*p)->Owner==owner){auto* old=*p;*p=old->Next;if(store.Bound==old)store.Bound=nullptr;old->~Entry();foundation::Deallocate_Sized(old,sizeof(Entry));return;}
}
void Reset_Modal_Setting(void* owner,Modal_Setting setting){const auto i=static_cast<unsigned>(setting);if(i>=sizeof(properties)/sizeof(*properties))throw std::invalid_argument("Unknown modal setting");Publish(owner,properties[i],properties[i].Default);}
void Bind_Modal_Configuration(void* owner){Configurations().Bound=owner?&Get(owner):nullptr;}
void* Modal_Configuration_Owner() noexcept {auto* p=Configurations().Bound;return p?p->Owner:nullptr;}
const Modal_Configuration& Modal_Configuration_For(void* owner){return Get(owner).Value;}
const Modal_Configuration& Current_Modal_Configuration(){auto* p=Configurations().Bound;if(!p)throw std::logic_error("Modal configuration has not been bound");return p->Value;}
bool Apply_Modal_Property(void* owner,const game_stl::String& name,const game_stl::String& value){
 const Property* property=nullptr;for(const auto& p:properties)if(!foundation::Compare_Case_Insensitive(name.c_str(),p.Name)){property=&p;break;}
 if(!property)return false;if(!value.Size || (value.Size==3&&!std::memcmp(value.c_str(),"TBD",3)))return true;
 std::uint32_t bits=0;switch(property->Type){
 case Kind::Float:{const auto number=static_cast<float>(std::atof(value.c_str()));std::memcpy(&bits,&number,4);break;}
 case Kind::Integer:bits=static_cast<std::uint32_t>(foundation::Parse_Integer(value.c_str()));break;
 case Kind::Boolean:{const auto c=value.c_str()[0];bits=(value.Size==1&&c=='1')||c=='Y'||c=='y'||c=='T'||c=='t';break;}
 }Publish(owner,*property,bits);return true;
}
}
