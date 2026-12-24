#include "occlusion_cache.hpp"
#include "game/foundation/memory.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_rj/leaf_api_rj.hpp"
#include <cstdlib>
#include <stdexcept>
namespace engine::graphics {
namespace {
void* Delete_Vector(void* p,std::uint32_t flags){Install_Occlusion_Vector(p);leaf::Destroy_Pass_Record_Array_OV(p);if(flags&1)foundation::Deallocate_Sized(p,0x18);return p;}
using Delete=void*(*)(void*,std::uint32_t);
constinit const Delete table[]={Delete_Vector};
struct Cache {Occlusion_Vector Vector{table,nullptr,0,0};std::uint8_t Enabled=1;};
static_assert(offsetof(Cache,Enabled)==0x18);
Cache cache;
}
void* Occlusion_Pass::operator new(std::size_t bytes){return foundation::Allocate(bytes);}
void Occlusion_Pass::operator delete(void* p) noexcept{foundation::Deallocate_Sized(p,0x38);}
Occlusion_Pass::~Occlusion_Pass(){if(Effect){Effect->Release();Effect=nullptr;}}
bool Occlusion_Pass::Test(const std::uint64_t* target,void* candidate){return leaf::Test_Model_Target_RJ(this,target,candidate);}
void* Delete_Occlusion_Pass(void* p,std::uint32_t flags){auto* pass=static_cast<Occlusion_Pass*>(p);pass->~Occlusion_Pass();if(flags&1)Occlusion_Pass::operator delete(p);return p;}
void Install_Occlusion_Vector(void* p) noexcept{static_cast<Occlusion_Vector*>(p)->Table=table;}
void* Occlusion_Cache(){static const bool registered=[] {if(std::atexit(Shutdown_Occlusion_Cache))throw std::runtime_error("Occlusion cache exit registration failed");return true;}();(void)registered;return &cache;}
std::uint8_t Occlusion_Enabled(){return cache.Enabled;}
void Set_Occlusion_Enabled(std::uint8_t value){cache.Enabled=value;for(std::int32_t i=0;i<cache.Vector.Count;++i)cache.Vector.Data[i].Pass->Enabled=value;}
void Shutdown_Occlusion_Cache() noexcept{Install_Occlusion_Vector(&cache.Vector);leaf::Destroy_Pass_Record_Array_OV(&cache.Vector);}
REIMPL_REPLACE(0x14048a200,Delete_Vector);
}
