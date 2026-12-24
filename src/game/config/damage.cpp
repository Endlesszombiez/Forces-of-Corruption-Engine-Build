#include "damage.hpp"
#include "game/foundation/string_case.hpp"
#include "game/leaf/leaf_abk/leaf_api_abk.hpp"
#include "game/leaf/leaf_tt/leaf_api_tt.hpp"
#include <cstring>
#include <utility>
#include <initializer_list>
#include <new>
#include <stdexcept>
namespace game {std::uint32_t crc32_bytes(const void*,std::uint32_t,std::uint32_t) noexcept;}
namespace engine::config {
namespace {
void Clear(Damage_Storage& data) noexcept {
    for(auto* p=data.Damage.First;p!=data.Damage.Last;++p)game_stl::Tidy(p);
    for(auto* p=data.Armor.First;p!=data.Armor.Last;++p)game_stl::Tidy(p);
    for(auto* p=data.Rules.First;p!=data.Rules.Last;++p){game_stl::Tidy(&p->Armor);game_stl::Tidy(&p->Damage);}
    data.Damage.Last=data.Damage.First;data.Armor.Last=data.Armor.First;data.Rules.Last=data.Rules.First;
    data.DamageHashes.Last=data.DamageHashes.First;data.ArmorHashes.Last=data.ArmorHashes.First;
    data.DamageCount=data.ArmorCount=0;std::memset(data.Matrix,0,sizeof data.Matrix);
}
void Release(Damage_Storage& data) noexcept {
    Clear(data);game_stl::Free_Storage(&data.ArmorHashes);game_stl::Free_Storage(&data.DamageHashes);
    game_stl::Free_Storage(&data.Rules);game_stl::Free_Storage(&data.Armor);game_stl::Free_Storage(&data.Damage);
}
struct Entry{void* Owner;Entry* Next;Damage_Storage Data;};
struct Store{Entry* Head=nullptr;Entry* Bound=nullptr;~Store(){while(Head){auto* next=Head->Next;Release(Head->Data);Head->~Entry();foundation::Deallocate_Sized(Head,sizeof(Entry));Head=next;}}};
Store& Configurations(){static Store store;return store;}
Entry& Get(void* owner){
    if(!owner)throw std::invalid_argument("Damage configuration requires GameConstants owner");
    auto& store=Configurations();for(auto* p=store.Head;p;p=p->Next)if(p->Owner==owner)return *p;
    auto* fresh=::new(foundation::Allocate(sizeof(Entry)))Entry{owner,store.Head,{}};store.Head=fresh;return *fresh;
}
void Publish(const Entry& entry,bool matrix=true) noexcept {
    // Legacy members borrow the native arrays. UK/LU/UR delegate their ownership
    // here; publication never gives them a second allocation to destroy.
    auto* target=static_cast<unsigned char*>(entry.Owner);const auto* source=reinterpret_cast<const unsigned char*>(&entry.Data);
    for(const auto [offset,bytes]:{std::pair{0x1660u,0x48u},std::pair{0x16a8u,4u},std::pair{0x16b0u,0x18u},std::pair{0x16c8u,4u},std::pair{0x16d0u,0x18u}})std::memcpy(target+offset,source+offset,bytes);
    if(matrix)std::memcpy(target+0x16e8,source+0x16e8,0x10000);
}
struct Publication{Entry& State;bool Matrix=true;~Publication(){Publish(State,Matrix);}};
}
const char* Default_Damage_Name() noexcept{return "Damage_Default";}
std::uint32_t Default_Damage_Hash() noexcept{static std::uint32_t cached=0;if(!cached)cached=game::crc32_bytes(Default_Damage_Name(),14,0);return cached;}
void Construct_Damage_Configuration(void* owner){auto& entry=Get(owner);Clear(entry.Data);Publish(entry);}
void* Reset_Damage_Configuration(void* owner){auto& entry=Get(owner);Clear(entry.Data);Publish(entry);return static_cast<unsigned char*>(owner)+0x16e8;}
void Destroy_Damage_Configuration(void* owner) noexcept {
    auto& store=Configurations();for(auto** p=&store.Head;*p;p=&(*p)->Next)if((*p)->Owner==owner){auto* entry=*p;*p=entry->Next;if(store.Bound==entry)store.Bound=nullptr;Release(entry->Data);entry->Data.Damage={};entry->Data.Armor={};entry->Data.Rules={};entry->Data.DamageHashes={};entry->Data.ArmorHashes={};Publish(*entry);entry->~Entry();foundation::Deallocate_Sized(entry,sizeof(Entry));return;}
}
void Bind_Damage_Configuration(void* owner){Configurations().Bound=&Get(owner);}
const Damage_Storage& Damage_Configuration_For(void* owner){return Get(owner).Data;}
void* Current_Damage_Source(){auto* bound=Configurations().Bound;if(!bound)throw std::logic_error("Damage configuration has not been bound");return &bound->Data;}
std::int32_t Find_Damage_Index(std::uint32_t hash){const auto& d=*static_cast<Damage_Storage*>(Current_Damage_Source());for(std::int32_t i=0;i<d.DamageCount;++i)if(d.DamageHashes.First[i]==hash)return i;return -1;}
std::int32_t Find_Armor_Index(std::uint32_t hash){const auto& d=*static_cast<Damage_Storage*>(Current_Damage_Source());for(std::int32_t i=0;i<d.ArmorCount;++i)if(d.ArmorHashes.First[i]==hash)return i;return -1;}
void Build_Damage_Configuration(void* owner){auto& entry=Get(owner);Publication guard{entry};leaf::Build_Name_Weight_Storage_TT(&entry.Data);}
bool Apply_Damage_Property(void* owner,const game_stl::String& name,const game_stl::String& value){
    unsigned offset=0,kind=0;
    if(!foundation::Compare_Case_Insensitive(name.c_str(),"Damage_Types")){offset=0x1660;kind=0x1b;}
    else if(!foundation::Compare_Case_Insensitive(name.c_str(),"Armor_Types")){offset=0x1678;kind=0x1b;}
    else if(!foundation::Compare_Case_Insensitive(name.c_str(),"Damage_To_Armor_Mod")){offset=0x1690;kind=0x3e;}
    else return false;
    if(!value.Size||(value.Size==3&&!std::memcmp(value.c_str(),"TBD",3)))return true;
    auto& entry=Get(owner);Publication guard{entry,false};
    struct Descriptor{const char* Name;std::uint32_t Type,Padding;std::uintptr_t Member,Extra;} descriptor{name.c_str(),kind,0,offset,0};
    return leaf::Convert_Database_Member_ABK(&entry.Data,&descriptor,&value,nullptr,false);
}
std::int32_t& Game_Constants_Parse_Depth() noexcept{static thread_local std::int32_t depth=0;return depth;}
}
