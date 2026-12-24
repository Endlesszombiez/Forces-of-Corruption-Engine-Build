#include "galactic_camera.hpp"
#include "ref_count.hpp"
#include "game/foundation/memory.hpp"
#include "game/modes/manager.hpp"
#include "game/config/game_constants.hpp"
#include "game/leaf/leaf_qe/leaf_api_qe.hpp"
#include "game/leaf/leaf_rc/leaf_api_rc.hpp"
#include <cstdlib>
#include <stdexcept>
#include <memory>
namespace engine::graphics {
namespace {
constinit void* current=nullptr;
constinit std::uint64_t generation=0;
void* table[]={reinterpret_cast<void*>(&leaf::GalacticCameraClass_Delete_RC)};
void Register_Exit(){
 // GameConstants may be lazily constructed by the real transform path.
 (void)engine::config::Game_Constants_Field<void,0>();
 static const bool registered=[] {if(std::atexit(Shutdown_Galactic_Camera))throw std::runtime_error("Galactic camera exit registration failed");return true;}();(void)registered;
}
}
void** Galactic_Camera_Table() noexcept{return table;}
void* Peek_Galactic_Camera() noexcept{return current;}
std::uint32_t Replace_Galactic_Camera_Reference(void*& slot,void* replacement){
 if(slot==replacement)return 0;
 std::uint32_t result=0;auto* incoming=static_cast<RefCountClass*>(replacement);if(incoming)result=incoming->AddRef();
 try{if(slot){auto released=Release_Owned_Render_Reference(static_cast<RefCountClass*>(slot));if(!incoming)result=released;}}
 catch(...){if(incoming)Release_Owned_Render_Reference(incoming);throw;}
 slot=replacement;return result;
}
Galactic_Camera_Acquisition Acquire_Galactic_Camera(){
 if(current)return {};
 Register_Exit();
 auto free_storage=[](void* p){game_stl::Game_Delete(p,0x68);};
 std::unique_ptr<void,decltype(free_storage)> storage(game_stl::Game_New(0x68),free_storage);
 leaf::GalacticCamera_Construct_QE(storage.get());current=storage.release();++generation;
 return {current,generation};
}
void Shutdown_Galactic_Camera(){if(current){leaf::GalacticCameraClass_Delete_RC(current,1);current=nullptr;}}
void Release_Galactic_Camera_If(Galactic_Camera_Acquisition acquired){if(acquired.Object&&acquired.Object==current&&acquired.Generation==generation)Shutdown_Galactic_Camera();}
}
