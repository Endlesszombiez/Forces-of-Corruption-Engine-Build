#pragma once
#include "map_resources.hpp"
namespace engine::signals {
struct Delivery_Observer {
    void* Context=nullptr;
    void(*Write)(void*,const char*,void*,void*) noexcept=nullptr;
};
void* Construct_Generator(void* generator) noexcept;
void Destroy_Generator(void* generator);
// Derived owners defer their entire destruction until retained delivery frames
// have unwound. The completion owns the derived cleanup and allocation size.
using Owner_Destruction=void(*)(void*,bool);
void Destroy_Owner_Generator(void* generator,void* destruction_table,Owner_Destruction upgrade);
bool Defer_Owner_Destruction(void* generator,Owner_Destruction completion,bool delete_storage) noexcept;
void* Delete_Generator(void* generator,std::uint32_t flags);
void Clear_Generator(void* generator);
bool Detach_Listener(void* generator,std::uint32_t signal,void* listener);
void Dispatch(void* generator,std::uint32_t signal,std::uintptr_t data,Delivery_Observer observer={});
// Signal operations are serialized. Clear stops active deliveries;their retained
// lists are released on unwind. Destruction requested by a callback is deferred
// until the outermost delivery returns. Destruction sends signal0 before cleanup.
}
