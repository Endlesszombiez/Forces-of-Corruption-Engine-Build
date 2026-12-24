#include "runtime.hpp"
#include "core/hook.hpp"
#include "singleton.hpp"
#include "game/leaf/leaf_to/leaf_api_to.hpp"
namespace engine::signals {
void Dispatch_Destruction_Signal(void* self){leaf::Dispatch_Signal_To_Listeners_TO(self,0,0);}
}
