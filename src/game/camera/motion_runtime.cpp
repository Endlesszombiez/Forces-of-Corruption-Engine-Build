#include "motion_runtime.hpp"
#include "game/foundation/memory.hpp"
#include "game/leaf/leaf_pd/leaf_api_pd.hpp"
#include "game/leaf/leaf_pu/leaf_api_pu.hpp"
#include "game/leaf/leaf_lt/leaf_api_lt.hpp"
#include "game/leaf/leaf_ach/leaf_api_ach.hpp"
#include "core/hook.hpp"
#include <cstdlib>
#include <initializer_list>
#include <stdexcept>
#include <windows.h>
namespace engine::camera {
namespace {
alignas(8) unsigned char storage[kMotionBytes]{};
alignas(4) unsigned char curve[0x258]{};
bool live=false;
using Delete=void*(*)(void*,std::uint32_t);
struct Vector {const Delete* Table;void* Data;std::int32_t Count;std::uint32_t Capacity;};
static_assert(sizeof(Vector)==0x18);
template<unsigned Kind>void* Delete_Vector(void* p,std::uint32_t flags){Destroy_Motion_Vector(p,Kind);if(flags&1)foundation::Deallocate_Sized(p,0x18);return p;}
constinit const Delete tables[][1]={{Delete_Vector<0>},{Delete_Vector<1>},{Delete_Vector<2>},{Delete_Vector<3>},{Delete_Vector<4>}};
template<class T>T& At(void* p,std::size_t offset){return *reinterpret_cast<T*>(static_cast<unsigned char*>(p)+offset);}
}
void Install_Motion_Vector(void* p,unsigned kind) noexcept{static_cast<Vector*>(p)->Table=tables[kind];}
void Destroy_Motion_Vector(void* p,unsigned kind) noexcept{
 Install_Motion_Vector(p,kind);auto& v=*static_cast<Vector*>(p);if(!v.Data)return;
 if(v.Capacity&0x80000000u)HeapFree(GetProcessHeap(),0,v.Data);else foundation::Deallocate(v.Data);
 v.Data=nullptr;v.Count=0;v.Capacity&=0x80000000u;
}
void Destroy_Motion_Curve(void* p){
 auto* bytes=static_cast<unsigned char*>(p);leaf::Reset_Camera_Track_PU(p);leaf::Destroy_Camera_LT(bytes+0x2c8);
 if(auto* ref=At<void*>(p,0x2a0))(*static_cast<void(***)(void*)>(ref))[1](ref);
 leaf::Tidy_Parameter_References_ACH(bytes+0x278);
 for(unsigned offset:{0x258u,0x240u,0x228u,0x210u,0x1f8u,0x1e0u,0x78u,0x60u,0x48u,0x30u,0x18u,0u}){
  const unsigned kind=offset>=0x240?4:offset>=0x1e0?3:offset==0x60?2:(offset==0x30||offset==0x48)?1:0;
  Destroy_Motion_Vector(bytes+offset,kind);
 }
}
REIMPL_REPLACE(0x140499940,Destroy_Motion_Curve);
void* Motion_Curve_Table() noexcept{return curve;}
float Motion_Curve_Value(std::uint32_t index) noexcept{return index<=0x95?reinterpret_cast<const float*>(curve)[index]:0.0f;}
int Initialize_Motion_System(){
 if(live)return 0;
 static const bool registered=[] {if(std::atexit(Shutdown_Motion_System))throw std::runtime_error("Motion system exit registration failed");return true;}();(void)registered;
 leaf::Construct_Motion_Curve_PD(storage);
 // Complete tail of the original static initializer, relative to owner+0x348.
 auto* tail=storage+0x348;
 At<std::uint32_t>(tail,0)=0;for(auto offset:{0x10u,0x18u,0x28u,0x30u,0x40u,0x48u,0x50u})At<std::uint64_t>(tail,offset)=0;
 At<std::uint32_t>(tail,0x20)=0;At<unsigned char>(tail,0x60)=0;At<std::uint32_t>(tail,4)=0x10101;At<unsigned char>(tail,8)=0;
 At<std::uint32_t>(tail,0xc)=1;At<std::int32_t>(tail,0x38)=-1;At<std::int32_t>(tail,0x58)=-1000;At<std::int32_t>(tail,0x5c)=-1000;
 live=true;return 0;
}
void* Motion_Storage() noexcept{return storage;}
void* Peek_Motion_System() noexcept{return live?storage:nullptr;}
void* Motion_System(){Initialize_Motion_System();return storage;}
void Shutdown_Motion_System() noexcept{if(live){live=false;At<std::uint64_t>(storage,0x388)=0;Destroy_Motion_Curve(storage);}}
}
