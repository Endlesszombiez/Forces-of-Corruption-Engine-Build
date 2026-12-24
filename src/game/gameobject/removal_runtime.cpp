#include "removal_runtime.hpp"
#include "game/foundation/memory.hpp"
#include "game/leaf/leaf_pz/leaf_api_pz.hpp"
#include "core/hook.hpp"
#include <windows.h>
namespace gameobject {
namespace {
using Delete=void*(*)(void*,std::uint32_t);
constinit const Delete methods[]={Delete_Removal_Callback_Vector};
struct Owner {
 Removal_Callback_State Value{const_cast<Delete*>(methods),nullptr,0,0};
 ~Owner(){Destroy_Removal_Callback_Vector(&Value);}
};
void Gameplay_UI_Callback(void* object){(void)leaf::Remove_Global_Mode_Object_PZ(object);}
}
Removal_Callback_State& Removal_Callbacks(){static Owner owner;return owner.Value;}
void Destroy_Removal_Callback_Vector(void* object){
 auto& v=*static_cast<Removal_Callback_State*>(object);v.Table=const_cast<Delete*>(methods);
 if(!v.Data)return;
 if(v.Capacity&0x80000000u)HeapFree(GetProcessHeap(),0,v.Data);else foundation::Deallocate(v.Data);
 v.Data=nullptr;v.Count=0;v.Capacity&=0x80000000u;
}
void* Delete_Removal_Callback_Vector(void* object,std::uint32_t flags){Destroy_Removal_Callback_Vector(object);if(flags&1)foundation::Deallocate_Sized(object,0x18);return object;}
void Shutdown_Removal_Callbacks() noexcept{Destroy_Removal_Callback_Vector(&Removal_Callbacks());}
void Dispatch_Removal_Callbacks(void* object){
 auto& state=Removal_Callbacks();auto count=state.Count;
 for(std::int32_t i=0;i<count;++i){auto callback=state.Data[i];if(callback){callback(object);count=state.Count;}}
}
int Initialize_Removal_Callbacks(){(void)Removal_Callbacks();return 0;}
REIMPL_REPLACE(0x1400171b0,Initialize_Removal_Callbacks);
Removal_Callback Gameplay_UI_Removal_Callback() noexcept{return Gameplay_UI_Callback;}
REIMPL_REPLACE(0x14029a7a0,Destroy_Removal_Callback_Vector);
REIMPL_REPLACE(0x1402981c0,Delete_Removal_Callback_Vector);
REIMPL_REPLACE(0x1407eef00,Shutdown_Removal_Callbacks);
}
