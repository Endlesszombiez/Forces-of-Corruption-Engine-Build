#include "list_resources.hpp"
#include "game/net/packet_pool.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/foundation/memory.hpp"
#include "game/render/particle_constants.hpp"
#include <cstring>
#include <new>
namespace engine::signals {
const List_Type* Signal_List_Type_Identity() noexcept {
    static const List_Type type{nullptr,static_cast<const List_Type*>(graphics::Particle_List_Type_Identity()),1};return &type;
}
Signal_List::Signal_List(void* generator) noexcept:Owner(generator) {}
const void* Signal_List::Type_Identity() const noexcept {return Signal_List_Type_Identity();}
Signal_List::~Signal_List() {
    // List memberships borrow listeners; removing a link never releases a listener.
    while(Sentinel.RingNext!=&Sentinel){void* removed=nullptr;net::Take_Membership(this,&removed);}
    graphics::Install_Generic_Object_List_Table(this);
}
void* Construct_Signal_List(void* storage,void* generator) noexcept {return ::new(storage)Signal_List(generator);}
void* Delete_Signal_List(void* list,std::uint32_t flags) noexcept {
    static_cast<Signal_List*>(list)->~Signal_List();
    if(flags&1)foundation::Deallocate_Sized(list,0x60);return list;
}
void* Delete_Signal_List_Reference(void* reference,std::uint32_t flags) noexcept {
    return Delete_Signal_List(static_cast<unsigned char*>(reference)-0x48,flags);
}
REIMPL_REPLACE(0x140241658,Delete_Signal_List_Reference);
namespace {
const void* Get_Type(void*) noexcept {return Signal_List_Type_Identity();}
}
REIMPL_REPLACE(0x140241810,Get_Type);
void Detach_Typed_Memberships(std::uintptr_t,void* listener) {
    if(!listener)return;
    for(auto* node=static_cast<MultiLinkedListMember*>(listener)->Chain;node;){
        auto* next=node->ChainNext;void* owner=node->Owner;
        if(owner){
            using Get=const List_Type*(*)(void*);
            auto* type=(*static_cast<Get**>(owner))[0](owner);
            for(;type;type=type->Next)if(type==Signal_List_Type_Identity()){
                net::Detach_Membership(owner,listener);
                void* generator;std::memcpy(&generator,static_cast<unsigned char*>(owner)+0x58,sizeof(generator));
                *(static_cast<std::uint8_t*>(generator)+8)=1;
                // Owner points at the generator base. Modified is its byte+8.
                break;
            }
        }
        node=next;
    }
}
}
