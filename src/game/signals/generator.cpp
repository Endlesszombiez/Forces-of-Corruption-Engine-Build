#include "generator.hpp"
#include "list_resources.hpp"
#include "registry.hpp"
#include "runtime.hpp"
#include "game/foundation/allocator.hpp"
#include "game/net/packet_pool.hpp"
#include <exception>
#include <limits>
#include <stdexcept>
#include <vector>
namespace engine::signals {
namespace {
struct Pending {bool Destroy=false,Delete=false;Owner_Destruction Owner=nullptr;};
struct Frame;
thread_local Frame* active=nullptr;
void Observe_Unlink(void* owner) noexcept;
struct Frame {
    Generator_Layout& Generator;
    Signal_List* List;
    Pending& Action;
    Frame* Previous;
    membership::Unlink_Observer PreviousObserver;
    std::uint8_t Restore;
    bool Stop=false;
    Frame(Generator_Layout& generator,Signal_List* list,Pending& action):Generator(generator),List(list),Action(action),Previous(active),PreviousObserver(membership::Before_Unlink),Restore(generator.Modified){
        List->AddRef();++Generator.Depth;Generator.Modified=0;active=this;membership::Before_Unlink=Observe_Unlink;
    }
    void Modified() noexcept {Restore=1;Generator.Modified=0;}
    ~Frame(){
        if(Generator.Modified)Restore=1;
        --Generator.Depth;Generator.Modified=Restore;active=Previous;membership::Before_Unlink=PreviousObserver;
        List->Release();
    }
};
void Observe_Unlink(void* owner) noexcept {
    Frame* outer=nullptr;
    for(auto* frame=active;frame;frame=frame->Previous){if(frame->List==owner)frame->Generator.Modified=1;outer=frame;}
    if(outer && outer->PreviousObserver && outer->PreviousObserver!=Observe_Unlink)outer->PreviousObserver(owner);
}
void Stop_Delivery(Generator_Layout* generator) noexcept {for(auto* frame=active;frame;frame=frame->Previous)if(&frame->Generator==generator)frame->Stop=true;}
void Release_Map(Generator_Layout* generator) noexcept {
    if(!generator->Map)return;
    if(void* dispatcher=Peek_Dispatcher())Unregister_Generator(dispatcher,reinterpret_cast<std::uintptr_t>(generator));
    auto* map=generator->Map;generator->Map=nullptr;Delete_Signal_Map(map);
}
struct Destruction {
    Generator_Layout* Generator;
    bool Delete;
    Owner_Destruction Upgrade;
    Destruction* Previous;
    static thread_local Destruction* Active;
    Destruction(Generator_Layout* generator,bool free_storage,Owner_Destruction upgrade):Generator(generator),Delete(free_storage),Upgrade(upgrade),Previous(Active){Active=this;}
    ~Destruction(){Release_Map(Generator);Active=Previous;if(Delete){if(Upgrade)Upgrade(Generator,true);else foundation::Deallocate_Sized(Generator,0x18);}}
};
thread_local Destruction* Destruction::Active=nullptr;
struct Table {void*(*Delete)(void*,std::uint32_t);};
const Table table{Delete_Generator};
void Finish(Generator_Layout* generator,bool free_storage,void* owner_table=nullptr,Owner_Destruction upgrade=nullptr){
    for(auto* destroying=Destruction::Active;destroying;destroying=destroying->Previous)if(destroying->Generator==generator){destroying->Delete|=free_storage;return;}
    Frame* outer=nullptr;
    for(auto* frame=active;frame;frame=frame->Previous)if(&frame->Generator==generator)outer=frame;
    if(outer){outer->Action.Destroy=true;outer->Action.Delete|=free_storage;Stop_Delivery(generator);return;}
    generator->VTable=owner_table?owner_table:const_cast<Table*>(&table);
    Destruction destroying(generator,free_storage,upgrade);Dispatch_Destruction_Signal(generator);
}
void Write(const Delivery_Observer& observer,const char* phase,void* listener=nullptr,void* list=nullptr) noexcept {if(observer.Write)observer.Write(observer.Context,phase,listener,list);}
void Deliver(Generator_Layout& generator,std::uint32_t signal,std::uintptr_t data,Delivery_Observer observer,Pending& action){
    Write(observer,"dispatch-entry");
    if(!generator.Map){Write(observer,"dispatch-no-table");return;}
    auto* node=foundation::Find_Int32_Pointer_Map(generator.Map,static_cast<std::int32_t>(signal));
    if(!node){Write(observer,"dispatch-no-signal");return;}
    auto* list=reinterpret_cast<Signal_List*>(node->Value);
    if(!list)throw std::logic_error("Signal map entry has no listener list");
    std::vector<std::uintptr_t,foundation::Allocator<std::uintptr_t>> called;
    if(list->Count>static_cast<std::uint32_t>((std::numeric_limits<std::int32_t>::max)()))throw std::length_error("Signal listener count exceeded");
    called.reserve(list->Count);
    {
        Frame frame(generator,list,action);
        std::size_t checked=0;
        auto* current=list->Sentinel.RingNext;
        while(!frame.Stop && current!=&list->Sentinel){
            void* listener=current->Reserved18;
            // Preserve the original forward-only comparison cursor. It is not
            // an independent search of every previously called listener.
            while(checked<called.size()){
                if(called[checked]==reinterpret_cast<std::uintptr_t>(listener)){
                    current=current->RingNext;if(current==&list->Sentinel)break;listener=current->Reserved18;
                }
                ++checked;
            }
            if(current==&list->Sentinel || frame.Stop)break;
            called.push_back(reinterpret_cast<std::uintptr_t>(listener));
            using Notify=void(*)(void*,void*,std::uint32_t,std::uintptr_t);
            Write(observer,"notify-attempt",listener,list);
            (*static_cast<Notify**>(listener))[1](listener,&generator,signal,data);
            Write(observer,"notify-return",listener,list);
            if(frame.Stop)break;
            if(generator.Modified){frame.Modified();checked=0;current=list->Sentinel.RingNext;}
            else current=current->RingNext;
        }
    }
    Write(observer,"dispatch-return");
}
}
void* Construct_Generator(void* self) noexcept {
    auto& generator=*static_cast<Generator_Layout*>(self);generator.VTable=const_cast<Table*>(&table);generator.Modified=0;generator.Depth=0;generator.Map=nullptr;return self;
}
bool Defer_Owner_Destruction(void* self,Owner_Destruction completion,bool delete_storage) noexcept {
    auto* generator=static_cast<Generator_Layout*>(self);Frame* outer=nullptr;
    for(auto* frame=active;frame;frame=frame->Previous)if(&frame->Generator==generator)outer=frame;
    if(!outer)return false;
    outer->Action.Destroy=true;outer->Action.Delete|=delete_storage;outer->Action.Owner=completion;
    Stop_Delivery(generator);return true;
}
void Destroy_Owner_Generator(void* self,void* destruction_table,Owner_Destruction upgrade){Finish(static_cast<Generator_Layout*>(self),false,destruction_table,upgrade);}
void Destroy_Generator(void* self){Finish(static_cast<Generator_Layout*>(self),false);}
void* Delete_Generator(void* self,std::uint32_t flags){Finish(static_cast<Generator_Layout*>(self),(flags&1)!=0);return self;}
void Clear_Generator(void* self){
    auto& generator=*static_cast<Generator_Layout*>(self);
    if(generator.Map){void* dispatcher=Get_Dispatcher();Unregister_Generator(dispatcher,reinterpret_cast<std::uintptr_t>(self));Stop_Delivery(&generator);auto* map=generator.Map;generator.Map=nullptr;Delete_Signal_Map(map);}
}
bool Detach_Listener(void* self,std::uint32_t signal,void* listener){
    auto& generator=*static_cast<Generator_Layout*>(self);if(!generator.Map)return false;
    auto* node=foundation::Find_Int32_Pointer_Map(generator.Map,static_cast<std::int32_t>(signal));if(!node)return false;
    generator.Modified=1;return net::Detach_Membership(reinterpret_cast<void*>(node->Value),listener)!=nullptr;
}
void Dispatch(void* self,std::uint32_t signal,std::uintptr_t data,Delivery_Observer observer){
    auto& generator=*static_cast<Generator_Layout*>(self);Pending action;
    try{Deliver(generator,signal,data,observer,action);}catch(...){
        // Preserve the first delivery failure if destruction notification also
        // fails. Finish still releases the map/storage through its scope.
        auto failure=std::current_exception();
        if(action.Destroy){try{if(action.Owner)action.Owner(&generator,action.Delete);else Finish(&generator,action.Delete);}catch(...){}}
        std::rethrow_exception(failure);
    }
    if(action.Destroy){if(action.Owner)action.Owner(&generator,action.Delete);else Finish(&generator,action.Delete);}
}
}
