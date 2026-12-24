#include "completion_callbacks.hpp"
#include <algorithm>
#include <cstdlib>
#include <cstring>
#include <stdexcept>
namespace foundation {
namespace {
constinit Completion_List lists[2]{};
constinit bool exit_registered[2]{};
std::uint64_t Count(const Completion_List& list) noexcept {return list.First?static_cast<std::uint64_t>(list.Last-list.First):0;}
std::uint64_t Capacity(const Completion_List& list) noexcept {return list.First?static_cast<std::uint64_t>(list.End-list.First):0;}
void Destroy(bool alternate) noexcept {
    auto& list=lists[alternate];
    for(auto* entry=list.First;entry!=list.Last;++entry)release_owned_completion(*entry);
    if(list.First)game_stl::Deallocate_Bytes(list.First,Capacity(list)*16);
    list={};
}
}
const Completion_List& completion_callbacks(bool alternate) noexcept{return lists[alternate];}
void append_completion_callback(bool alternate,void* function,void* context){
    if(!exit_registered[alternate]){
        const auto result=alternate?register_alternate_completion_exit():register_primary_completion_exit();
        if(result)throw std::runtime_error("Completion list exit registration failed");
    }
    auto& list=lists[alternate];const Completion_Callback value{function,context};
    if(list.Last!=list.End){*list.Last++=value;return;}
    // The recovered 117a40 append uses 1.5x growth and the aligned engine allocator.
    const auto count=Count(list),capacity=Capacity(list);
    constexpr std::uint64_t maximum=0xfffffffffffffff;
    if(count==maximum)throw std::length_error("Completion list size exceeded");
    if(capacity>maximum-(capacity>>1))throw std::bad_array_new_length();
    const auto grown=(std::max)(count+1,capacity+(capacity>>1));
    auto* fresh=static_cast<Completion_Callback*>(game_stl::Allocate_Bytes(grown*16));
    fresh[count]=value;
    if(count)std::memcpy(fresh,list.First,count*16);
    if(list.First)game_stl::Deallocate_Bytes(list.First,capacity*16);
    list={fresh,fresh+count+1,fresh+grown};
}
void run_completion_callbacks(bool alternate){
    auto& list=lists[alternate];auto* begin=list.First;auto* end=list.Last;
    for(std::int32_t index=0;index<static_cast<std::int32_t>(begin?end-begin:0);++index){
        const auto entry=begin[index];
        if(entry.Function){
            reinterpret_cast<void(*)(void*)>(entry.Function)(entry.Context);
            // Callbacks may append/reallocate/reset either list. Null callbacks
            // preserve the cached bounds,matching the original execution loop.
            begin=list.First;end=list.Last;
        }
    }
}
void* reset_completion_callbacks(bool alternate) noexcept{auto& list=lists[alternate];for(auto* entry=list.First;entry!=list.Last;++entry)release_owned_completion(*entry);list.Last=list.First;return list.First;}
void destroy_primary_completion_callbacks() noexcept{Destroy(false);}
void destroy_alternate_completion_callbacks() noexcept{Destroy(true);}
std::int32_t register_primary_completion_exit(){const auto result=std::atexit(destroy_primary_completion_callbacks);if(!result)exit_registered[0]=true;return result;}
std::int32_t register_alternate_completion_exit(){const auto result=std::atexit(destroy_alternate_completion_callbacks);if(!result)exit_registered[1]=true;return result;}
}
