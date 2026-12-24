#include "map_resources.hpp"
#include "list_resources.hpp"
#include "game/foundation/memory.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include <cstring>
#include <memory>
#include <stdexcept>
namespace engine::signals {
namespace {
struct Free {void operator()(void* p) const noexcept {foundation::Deallocate(p);}};
struct Delete_Map {void operator()(Signal_Map* p) const noexcept {if(p)Delete_Signal_Map(p);}};
RefCountClass* Reference(std::uint64_t value) noexcept {return reinterpret_cast<RefCountClass*>(static_cast<std::uintptr_t>(value)+0x48);}
struct Retained {
    RefCountClass* Value;
    explicit Retained(std::uint64_t value):Value(value?Reference(value):nullptr){if(Value)Value->AddRef();}
    ~Retained(){if(Value)Value->Release();}
};
}
Signal_Map* Create_Signal_Map(){
    std::unique_ptr<Signal_Map,Free> map(static_cast<Signal_Map*>(foundation::Allocate(sizeof(Signal_Map))));
    // Preserve the three opaque policy bytes while initializing its low flag byte.
    foundation::Initialize_UInt32_Pointer_Map(map.get());return map.release();
}
void Delete_Signal_Map(void* self) noexcept {
    auto* map=static_cast<Signal_Map*>(self);if(!map)return;
    for(auto* n=map->Head->Next;n!=map->Head;n=n->Next)if(n->Value)Reference(n->Value)->Release();
    foundation::Destroy_UInt32_Pointer_Map(map);foundation::Deallocate_Sized(map,sizeof(Signal_Map));
}
void* Insert_Signal_List(void* self,void* output,const void* pair){
    auto* map=static_cast<Signal_Map*>(self);auto* result=static_cast<foundation::UInt32PointerResult*>(output);
    std::int32_t key;std::uint64_t value;std::memcpy(&key,pair,4);std::memcpy(&value,static_cast<const unsigned char*>(pair)+8,8);
    if(auto* found=foundation::Find_Int32_Pointer_Map(map,key)){result->Node=found;result->Inserted=0;return output;}
    Retained retained(value);
    foundation::Insert_Int32_Pointer_Map(map,result,key);
    result->Node->Value=value;retained.Value=nullptr;return output;
}
bool Attach_Listener(void* self,std::int32_t signal,void* listener,Register_Generator_Callback registration){
    if(!listener)throw std::invalid_argument("Null signal listener");
    auto& generator=*static_cast<Generator_Layout*>(self);
    std::unique_ptr<Signal_Map,Delete_Map> prepared;
    auto* map=generator.Map;
    if(!map){prepared.reset(Create_Signal_Map());map=prepared.get();}
    auto* found=foundation::Find_Int32_Pointer_Map(map,signal);
    if(found && found->Value)return leaf::Prepend_Intrusive_Membership_BS(reinterpret_cast<void*>(found->Value),listener,1);
    std::unique_ptr<Signal_List> list(new Signal_List(self));
    const bool attached=leaf::Prepend_Intrusive_Membership_BS(list.get(),listener,1);
    // Complete every fallible local allocation before publishing the value.
    if(!found){foundation::UInt32PointerResult result;foundation::Insert_Int32_Pointer_Map(map,&result,signal);found=result.Node;}
    list->AddRef();found->Value=reinterpret_cast<std::uint64_t>(list.release());
    if(prepared){
        if(!registration)throw std::invalid_argument("Missing signal registration service");
        registration(self);generator.Map=prepared.release();
    }
    return attached;
}
}
