#include "converter_registry.hpp"
#include "game/leaf/leaf_ld/leaf_api_ld.hpp"
#include "core/hook.hpp"
#include <string>
extern "C" int __cdecl _purecall();
std::int64_t Name_Hash_Schrage(std::uint64_t,const std::string*);
namespace foundation {
namespace {
struct Registry {
 Converter_Names Names{};
 void Clear() noexcept {
  if(!Names.Head)return;
  game_stl::Deallocate_Bytes(Names.BucketsBegin,(Names.BucketsEnd-Names.BucketsBegin)*8);
  auto* head=Names.Head;for(auto* p=head->Next;p!=head;){auto* next=p->Next;game_stl::Tidy(&p->Key);Deallocate_Sized(p,0x38);p=next;}
  Deallocate_Sized(head,0x38);Names={};
 }
 ~Registry(){Clear();}
};
Registry& Owned(){static Registry registry;return registry;}
void* Base_Table[]={reinterpret_cast<void*>(leaf::DatabaseUIntConversionClass_Deleting_Destructor),reinterpret_cast<void*>(_purecall),reinterpret_cast<void*>(_purecall)};
}
Converter_Names* Conversion_Names(){
 auto& map=Owned().Names;if(!map.Head){try{map.Construct();}catch(...){Deallocate(map.Head);map={};throw;}}
 return &map;
}
void Initialize_Conversion_Names(){(void)Conversion_Names();}
void Destroy_Conversion_Names() noexcept{Owned().Clear();}
void Install_Conversion_Base_Table(void* self) noexcept{*static_cast<void**>(self)=Base_Table;}
bool Erase_Conversion_Owner(std::uint64_t owner){
 auto& map=*Conversion_Names();auto* head=map.Head;
 for(auto* p=head->Next;p!=head;p=p->Next)if(p->Value==owner){
  const auto hash=static_cast<std::uint64_t>(Name_Hash_Schrage(0,reinterpret_cast<const std::string*>(&p->Key)));
  auto** endpoints=map.BucketsBegin+(hash&map.Mask)*2;
  if(endpoints[1]==p){if(endpoints[0]==p)endpoints[0]=endpoints[1]=head;else endpoints[1]=p->Prev;}
  else if(endpoints[0]==p)endpoints[0]=p->Next;
  --map.Size;p->Prev->Next=p->Next;p->Next->Prev=p->Prev;game_stl::Tidy(&p->Key);Deallocate_Sized(p,0x38);return true;
 }
 return false;
}
}
REIMPL_REPLACE(0x140015080,foundation::Initialize_Conversion_Names);
