#include "completion_callbacks.hpp"
#include "memory.hpp"
#include <memory>
#include <stdexcept>
namespace foundation {
struct Owned_Completion {void(*Function)(void*);void* Context;void(*Cleanup)(void*) noexcept;bool Running;bool Detached;bool Cancelled;unsigned Holds;};
namespace {
void Clean(Owned_Completion* entry) noexcept{if(entry->Context){auto* context=entry->Context;entry->Context=nullptr;entry->Cleanup(context);}}
void Free(Owned_Completion* entry) noexcept{Clean(entry);Deallocate(entry);}
void Invoke(void* context){
    auto* entry=static_cast<Owned_Completion*>(context);
    if(!entry->Context)return; // Previously completed or explicitly cancelled.
    if(entry->Running || entry->Holds)throw std::logic_error("Owned completion invoked recursively or during publication");
    entry->Running=true;
    try{entry->Function(entry->Context);}catch(...){entry->Running=false;if(entry->Cancelled)Clean(entry);if(entry->Detached)Free(entry);throw;}
    entry->Running=false;Clean(entry);if(entry->Detached)Free(entry);
}
}
Owned_Completion* append_owned_completion_callback(bool alternate,void(*function)(void*),void* context,void(*cleanup)(void*) noexcept){
    // Append failure must leave context with its caller, not invoke cleanup.
    std::unique_ptr<Owned_Completion,decltype(&Deallocate)> entry(static_cast<Owned_Completion*>(Allocate(sizeof(Owned_Completion))),Deallocate);
    *entry={function,context,cleanup,false,false,false,0};
    append_completion_callback(alternate,reinterpret_cast<void*>(Invoke),entry.get());return entry.release();
}
void cancel_owned_completion_callback(Owned_Completion* entry) noexcept{entry->Cancelled=true;if(!entry->Running && !entry->Holds)Clean(entry);}
void cancel_owned_completion_callbacks(void(*function)(void*),bool(*matches)(const void*,const void*) noexcept,const void* key) noexcept{
    for(bool alternate:{false,true}){const auto& list=completion_callbacks(alternate);for(auto* item=list.First;item!=list.Last;++item){const auto& value=*item;
        if(value.Function!=reinterpret_cast<void*>(Invoke))continue;
        auto* entry=static_cast<Owned_Completion*>(value.Context);
        if(entry->Context && entry->Function==function && matches(entry->Context,key))cancel_owned_completion_callback(entry);
    }}
}
void hold_owned_completion_publication(Owned_Completion* entry) noexcept{++entry->Holds;}
bool owned_completion_pending(const Owned_Completion* entry) noexcept{return !entry->Cancelled;}
bool finish_owned_completion_publication(Owned_Completion* entry) noexcept{
    const bool pending=!entry->Cancelled;--entry->Holds;
    if(!entry->Holds && !entry->Running){if(entry->Cancelled)Clean(entry);if(entry->Detached)Free(entry);}
    return pending;
}
void release_owned_completion(Completion_Callback& value) noexcept{
    if(value.Function!=reinterpret_cast<void*>(Invoke))return;
    auto* entry=static_cast<Owned_Completion*>(value.Context);value={};
    entry->Cancelled=true;if(entry->Running || entry->Holds)entry->Detached=true;else Free(entry);
}
}
