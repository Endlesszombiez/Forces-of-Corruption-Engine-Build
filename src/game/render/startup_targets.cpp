#include "startup_targets.hpp"
#include "render_target.hpp"
#include "callback_queue.hpp"
#include "ref_count.hpp"
#include "core/hook.hpp"
#include <cstdlib>
#include <memory>
#include <stdexcept>
namespace engine::graphics {
namespace {
constinit void* targets[5]{};
constinit std::uint32_t generation=0;
constinit bool registered=false;
void Exit_Targets(){Release_Startup_Targets();registered=false;}
template<Startup_Target Slot> void Exit_Target(){Release_Startup_Target(Slot);}
}
void** Startup_Target_Storage(Startup_Target slot) noexcept{return &targets[static_cast<unsigned>(slot)];}
std::uint32_t& Startup_Cube_Generation() noexcept{return generation;}
std::uint32_t Render_Target_Generation(void* target) noexcept{return target?static_cast<alD3dRenderTarget*>(target)->Generation:0;}
int Register_Startup_Target_Cleanup(){
 if(registered)return 0;
 // Cleanup must run while binding stacks and the callback queue still live.
 Prime_Target_Bindings();(void)Pending_Render_Callbacks(Callback_Phase::After);
 const auto result=std::atexit(Exit_Targets);if(!result)registered=true;return result;
}
std::uintptr_t Replace_Startup_Target(Startup_Target slot,void* value){
 auto& stored=*Startup_Target_Storage(slot);auto result=reinterpret_cast<std::uintptr_t>(value);
 if(stored==value)return result;
 // Factories return zero-reference, unpublished objects. Keep deletion guarded
 // until the old reference has been released and the new owner is published.
 std::unique_ptr<RefCountClass> incoming(static_cast<RefCountClass*>(value));
 if(value&&Register_Startup_Target_Cleanup()!=0)throw std::runtime_error("Cannot register render target cleanup");
 if(stored)result=Release_Owned_Render_Reference(static_cast<RefCountClass*>(stored));
 stored=value;if(value)result=static_cast<RefCountClass*>(value)->AddRef();incoming.release();return result;
}
void Release_Startup_Target(Startup_Target slot){auto& target=*Startup_Target_Storage(slot);if(target){Release_Owned_Render_Reference(static_cast<RefCountClass*>(target));target=nullptr;}}
void Release_Startup_Targets(){for(unsigned i=0;i<5;++i)Release_Startup_Target(static_cast<Startup_Target>(i));}
}
REIMPL_REPLACE(0x14013d2a0,engine::graphics::Render_Target_Generation);
REIMPL_REPLACE(0x1407efea0,(engine::graphics::Exit_Target<engine::graphics::Startup_Target::Depth>));
REIMPL_REPLACE(0x1407efec0,(engine::graphics::Exit_Target<engine::graphics::Startup_Target::Reflection>));
REIMPL_REPLACE(0x1407efee0,(engine::graphics::Exit_Target<engine::graphics::Startup_Target::Refraction>));
REIMPL_REPLACE(0x1407eff00,(engine::graphics::Exit_Target<engine::graphics::Startup_Target::Cube>));
REIMPL_REPLACE(0x1407eff20,(engine::graphics::Exit_Target<engine::graphics::Startup_Target::Cube_Depth>));
