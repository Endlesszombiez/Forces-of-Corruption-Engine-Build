#include "factory.hpp"
#include "game/foundation/owned_trivial_vector.hpp"
#include <cstdlib>
#include <new>
#include <stdexcept>

namespace events {
namespace {
using Registry=foundation::OwnedTrivialVector<Factory*>;
alignas(Registry) std::byte storage[sizeof(Registry)];
Registry* registry=nullptr;
bool exit_registered=false;
// The original base slots are _purecall. Calling an unconstructed factory is
// still a contract failure, rather than a successful null event/type result.
void* Pure_Create(void*) { _purecall(); std::abort(); }
std::int32_t Pure_Type(void*) { _purecall(); std::abort(); }
const Factory_Table base_table{Pure_Create,Pure_Type};
Registry& Acquire() {
    Register_Factory_Shutdown();
    if(!registry) registry=new(storage) Registry;
    return *registry;
}
void Remove_At(int index) noexcept {
    for(int i=index+1;i<registry->ActiveCount;++i)
        registry->Vector[i-1]=registry->Vector[i];
    --registry->ActiveCount;
}
}
void Register_Factory_Shutdown(Exit_Registrar registrar) {
    if(!exit_registered) {
        if(registrar(Shutdown_Factories))
            throw std::runtime_error("Could not register event factory registry shutdown");
        exit_registered=true;
    }
}
void* Register_Factory(Factory* factory) {
    if(!factory) throw std::invalid_argument("Cannot register a null event factory");
    auto& r=Acquire();r.Append(factory);return r.Vector;
}
bool Unregister_Factory(Factory* factory) noexcept {
    if(registry) for(int i=0;i<registry->Count();++i)
        if((*registry)[i]==factory) { Remove_At(i);return true; }
    return false;
}
void* Create_Event(std::int32_t type) {
    if(registry) for(int i=0;i<registry->Count();++i) {
        auto* factory=(*registry)[i];
        if(factory->Table->Type(factory)==type)
            return factory->Table->Create(factory);
    }
    return nullptr;
}
void* Construct_Base_Factory(void* self) {
    auto* factory=static_cast<Factory*>(self);factory->Table=&base_table;
    Register_Factory(factory);return self;
}
bool Destroy_Base_Factory(void* self) noexcept {
    auto* factory=static_cast<Factory*>(self);factory->Table=&base_table;
    return Unregister_Factory(factory);
}
const Factory_Table* Base_Factory_Table() noexcept { return &base_table; }
std::size_t Factory_Count() noexcept { return registry?registry->Count():0; }
void Shutdown_Factories() noexcept {
    if(registry) { registry->~Registry();registry=nullptr; }
}
void Initialize_Factory(Factory& factory,const Factory_Table& table,
                        void (*cleanup)(),Exit_Registrar registrar) {
    const auto* previous=factory.Table;
    Register_Factory(&factory);
    const int membership=registry->Count()-1;
    factory.Table=&table;
    try {
        if(registrar(cleanup)) throw std::runtime_error("Could not register event factory shutdown");
    } catch(...) {
        Remove_At(membership);factory.Table=previous;throw;
    }
}
}
