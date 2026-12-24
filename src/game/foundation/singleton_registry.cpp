#include "singleton_registry.hpp"
#include <algorithm>
#include <cstdlib>
#include <cstring>
#include <stdexcept>
namespace foundation {
namespace {
constinit Singleton_Registry_Vector storage{};
constinit bool exit_registered=false;
#ifdef REIMPL_ALLOCATION_FAULT_TESTING
thread_local void(*allocation_observer)()=nullptr;
#endif
}
Singleton_Registry_Vector& Singleton_Registry(){
    if(!exit_registered && Register_Singleton_Registry_Exit())throw std::runtime_error("Singleton registry exit registration failed");
    return storage;
}
const Singleton_Registry_Vector& Peek_Singleton_Registry() noexcept{return storage;}
void Destroy_Singleton_Registry() noexcept{if(storage.First)game_stl::Free_Storage(&storage);else storage={};}
std::int32_t Register_Singleton_Registry_Exit(){const auto result=std::atexit(Destroy_Singleton_Registry);if(!result)exit_registered=true;return result;}
void* Append_Singleton_Registration(Singleton_Registry_Vector& registry,void* holder){
    for(;;){
        if(registry.Last!=registry.End){auto* slot=registry.Last;*registry.Last++=holder;return slot;}
        constexpr std::uint64_t maximum=0x1fffffffffffffffULL;
        const auto before=registry;
        const auto count=before.First?static_cast<std::uint64_t>(before.Last-before.First):0;
        const auto capacity=before.First?static_cast<std::uint64_t>(before.End-before.First):0;
        if(count==maximum)throw std::length_error("Singleton registration vector exceeded");
        if(capacity>maximum-capacity/2)throw std::bad_array_new_length();
        const auto grown=(std::max)(count+1,capacity+capacity/2);
#ifdef REIMPL_ALLOCATION_FAULT_TESTING
        if(auto observer=allocation_observer){allocation_observer=nullptr;observer();}
#endif
        auto* fresh=static_cast<void**>(game_stl::Allocate_Bytes(grown*8));
        // The engine new-handler may register/remove another holder. Do not
        // consume cached storage or bounds if an allocation callback changed them.
        if(registry.First!=before.First || registry.Last!=before.Last || registry.End!=before.End){game_stl::Deallocate_Bytes(fresh,grown*8);continue;}
        if(count)std::memcpy(fresh,before.First,count*8);fresh[count]=holder;
        if(before.First)game_stl::Deallocate_Bytes(before.First,capacity*8);
        registry={fresh,fresh+count+1,fresh+grown};return fresh+count;
    }
}
void* Append_Singleton_Holder(void* holder){return Append_Singleton_Registration(Singleton_Registry(),holder);}
bool Remove_Singleton_Registration(Singleton_Registry_Vector& registry,void* holder) noexcept{
    auto* found=registry.First;while(found!=registry.Last && *found!=holder)++found;
    if(found==registry.Last)return false;
    std::memmove(found,found+1,static_cast<std::size_t>(registry.Last-found-1)*8);--registry.Last;return true;
}
bool Remove_Singleton_Holder(void* holder) noexcept{return Remove_Singleton_Registration(storage,holder);}
#ifdef REIMPL_ALLOCATION_FAULT_TESTING
namespace testing {void Observe_Singleton_Registration_Allocation(void(*observer)()) noexcept{allocation_observer=observer;}}
#endif
}
