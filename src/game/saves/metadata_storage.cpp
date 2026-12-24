#include "metadata_storage.hpp"
#include "game/foundation/dynamic_vector_destructors.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_ho/leaf_api_ho.hpp"
#include <cstdlib>
#include <stdexcept>
namespace engine::saves {
namespace {
void* const vector_table[]={reinterpret_cast<void*>(&Delete_Metadata_Vector)};
// Trivial process-stable storage avoids destroyed function-local Holder access.
constinit Metadata_State state{{const_cast<void**>(vector_table),nullptr,0,0,0},0,{},nullptr,0,{}};
enum class Phase:unsigned char {Cold,Ready,Closing,Terminal};
constinit std::uint8_t invasion_notification_flag{};
constinit Phase phase{};constinit bool module_released=false;
void Exit_Fallback() noexcept {
 // First-access registration can precede ADD at exit: never free before its module.
 // If ADD is never reached, fallback intentionally cannot promise final cleanup.
 if(module_released)Shutdown_Metadata();
}
}
std::uint8_t& Invasion_Notification_Flag() noexcept{return invasion_notification_flag;}
Metadata_State& Metadata(){
 if(phase==Phase::Terminal||phase==Phase::Closing)throw std::logic_error("Metadata accessed during or after final shutdown");
 if(phase==Phase::Cold){if(std::atexit(Exit_Fallback))throw std::runtime_error("Metadata exit registration failed");phase=Phase::Ready;}
 return state;
}
const Metadata_State* Peek_Metadata() noexcept{return phase==Phase::Ready?&state:nullptr;}
void Clear_Metadata_Vector(void* self){
 auto* vector=static_cast<foundation::AnyDynamicVector*>(self);
 vector->VTable=const_cast<void**>(vector_table);
 foundation::Free_Dynamic_Vector_Storage(vector,[](void* p){leaf::Destroy_Record70_Vector(p,3);});
}
void* Delete_Metadata_Vector(void* self,std::uint32_t flags){
 Clear_Metadata_Vector(self);
 if(flags&1)foundation::Deallocate_Sized(self,0x18);
 return self;
}
void Shutdown_Metadata() noexcept {
 if(phase!=Phase::Ready)return;
 phase=Phase::Closing;
 Clear_Metadata_Vector(&state.Records);
 leaf::Free_Metadata_Capture_HO(&state);
 state={{const_cast<void**>(vector_table),nullptr,0,0,0},0,{},nullptr,0,{}};
 phase=Phase::Cold;
}
void Finalize_Metadata_After_Module_Release() noexcept {
 module_released=true;Shutdown_Metadata();phase=Phase::Terminal;
}
}
REIMPL_REPLACE(0x1400581c0,engine::saves::Clear_Metadata_Vector);
REIMPL_REPLACE(0x1400584d0,engine::saves::Delete_Metadata_Vector);
