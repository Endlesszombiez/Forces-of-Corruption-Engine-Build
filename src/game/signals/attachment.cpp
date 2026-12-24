#include "attachment.hpp"
#include "map_resources.hpp"
#include "registry.hpp"
#include "runtime.hpp"
namespace engine::signals {
bool Attach_Registered_Listener(void* generator,std::int32_t signal,void* listener){
    const auto trace=Capture_Attachment(generator,static_cast<std::uint32_t>(signal));
    Record_Attachment(trace,"attach-entry",listener);
    const bool attached=Attach_Listener(generator,signal,listener,[](void* object){
        Register_Generator(Get_Dispatcher(),reinterpret_cast<std::uintptr_t>(object));
    });
    Record_Attachment(trace,"attach-return",listener,static_cast<std::uintptr_t>(attached));return attached;
}
}
