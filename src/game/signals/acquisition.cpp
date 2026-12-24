#include "game/foundation/singleton_registry.hpp"
#include "acquisition.hpp"
#include <algorithm>
#include <cstring>
#include <memory>
#include <stdexcept>
namespace engine::signals {
namespace {
struct Raw_Free {void operator()(void* p) const noexcept{foundation::Deallocate_Sized(p,0x78);}};
struct Complete_Free {void operator()(void* p) const noexcept{Delete_Dispatcher(p,1);}};

}
std::uintptr_t Reset_Dispatcher_Holder(void* self,Pointer_Vector& registry){
    auto& holder=*static_cast<Dispatcher_Holder*>(self);if(!holder.Instance)return 0;
    foundation::Remove_Singleton_Registration(registry,self);
    void* instance=holder.Instance;using Delete=void*(*)(void*,std::uint32_t);
    const auto result=reinterpret_cast<std::uintptr_t>((*static_cast<Delete**>(instance))[0](instance,1));
    holder.Instance=nullptr;return result;
}
void* Acquire_Dispatcher(void*& instance,Pointer_Vector& registry,void* holder){
    if(instance)return instance;
    std::unique_ptr<void,Raw_Free> storage(foundation::Allocate(0x78));
    Construct_Dispatcher(storage.get());
    std::unique_ptr<void,Complete_Free> constructed(storage.release());
    // Allocation/new-handler reentry can finish this same singleton first.
    if(instance)return instance;
    foundation::Append_Singleton_Registration(registry,holder);
    if(instance){
        // Append commits at the current end after all callbacks. Remove exactly
        // our last registration, preserving the nested owner's earlier entry.
        --registry.Last;return instance;
    }
    instance=constructed.release();return instance;
}
}
