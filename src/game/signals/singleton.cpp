#include "game/foundation/singleton_registry.hpp"
#include "singleton.hpp"
#include <cstdlib>
#include <stdexcept>
namespace engine::signals {
namespace {
struct Holder_Table {std::uintptr_t(*Release)(void*);void*(*Delete)(void*,std::uint32_t) noexcept;};
constinit const Holder_Table table{Release_Dispatcher_Holder,Delete_Dispatcher_Holder};
// Constant initialization supplies a valid holder even before the original tiny
// initializer would have run. No original image bytes are read or copied.
constinit Dispatcher_Holder holder{const_cast<Holder_Table*>(&table),nullptr};
constinit bool exit_registered=false;
}
Pointer_Vector& Singleton_Registration_Vector(){return foundation::Singleton_Registry();}
Dispatcher_Holder& Signal_Dispatcher_Holder() noexcept{return holder;}
void* Peek_Dispatcher() noexcept{return holder.Instance;}
void* Get_Dispatcher(){
    if(holder.Instance)return holder.Instance;
    if(!exit_registered && Register_Dispatcher_Holder_Exit()!=0)throw std::runtime_error("Signal dispatcher exit registration failed");
    return Acquire_Dispatcher(holder.Instance,Singleton_Registration_Vector(),&holder);
}
std::uintptr_t Release_Dispatcher_Holder(void* self){
    if(!static_cast<Dispatcher_Holder*>(self)->Instance)return 0;
    return Reset_Dispatcher_Holder(self,Singleton_Registration_Vector());
}
void* Delete_Dispatcher_Holder(void* self,std::uint32_t flags) noexcept{
    // As original,this restores the holder type but does not release its instance.
    static_cast<Dispatcher_Holder*>(self)->VTable=const_cast<Holder_Table*>(&table);
    if(flags&1)foundation::Deallocate_Sized(self,0x10);return self;
}
void Restore_Dispatcher_Holder_Table() noexcept{holder.VTable=const_cast<Holder_Table*>(&table);}
std::int32_t Register_Dispatcher_Holder_Exit(){
    // Keep the original initializer's real atexit result. Explicit repeated calls
    // register repeated table restorations;implicit acquisition arms it once.
    const auto result=std::atexit(Restore_Dispatcher_Holder_Table);if(!result)exit_registered=true;return result;
}
}
