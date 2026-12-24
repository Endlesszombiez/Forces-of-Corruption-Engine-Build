#include "auto_resolve.hpp"
#include "game/foundation/memory.hpp"
#include "game/leaf/leaf_ks/leaf_api_ks.hpp"
#include "game/leaf/leaf_ul/leaf_api_ul.hpp"
#include "core/hook.hpp"
#include <array>
#include <cstdlib>
#include <stdexcept>
namespace engine::simulation {
namespace {
[[noreturn]]void Pure(){std::abort();}
void* Native(std::uintptr_t id){for(auto* r=reimpl::replacements();r;r=r->next)if(r->va==id)return r->target;throw std::logic_error("Unregistered native AutoResolve method");}
auto& Table(){static auto table=[] {std::array<void*,31> t{};constexpr std::uintptr_t ids[]{0x140491300,0x14060d040,0x14060cf30,0x140608080,0x14060c9e0,0x14060cf00,0x14060b930,0x14060b570,0x140609270,0x14060cdb0,0x140562060,0x14060c560,0x14060c5b0,0x14060c8b0,0x14060c900,0x14060c660,0x14060dcc0,0x14060dcf0,0x14060dd20,0x14018ced0,0x14060c600,0x140047840,0x14060dd50,0x14060dd70,0x14060c6d0,0x14060c6f0,0x14060c6c0,0x14060c6e0,0x14060c650,0x140491390,0x140491370};for(unsigned i=0;i<31;++i)t[i]=Native(ids[i]);return t;}();return table;}
auto& Base(){static auto t=[] {std::array<void*,29> t{};t.fill(reinterpret_cast<void*>(Pure));t[0]=reinterpret_cast<void*>(Delete_Auto_Resolve_Base);return t;}();return t;}
}
void Install_Auto_Resolve_Table(void* p,bool base){*static_cast<void***>(p)=base?Base().data():Table().data();}
void* New_Auto_Resolve(){void* p=foundation::Allocate(0x2f8);try{return leaf::Construct_Auto_Resolve_KS(p);}catch(...){foundation::Deallocate_Sized(p,0x2f8);throw;}}
void* Delete_Auto_Resolve(void* p,unsigned flags){leaf::Destroy_AutoResolve_UL(p);if(flags&1)foundation::Deallocate_Sized(p,0x2f8);return p;}
void* Delete_Auto_Resolve_Base(void* p,unsigned flags){Install_Auto_Resolve_Table(p,true);if(flags&1)foundation::Deallocate_Sized(p,8);return p;}
void Install_Auto_Resolve(std::uintptr_t first,std::uintptr_t second,std::uintptr_t third,std::uintptr_t fourth){void* p=New_Auto_Resolve();auto* old=Auto_Resolve_State().Resolver;Auto_Resolve_State()={p,fourth,first,second,third};if(old)Delete_Auto_Resolve(old,1);}
void Install_Default_Auto_Resolve(){auto first=reinterpret_cast<std::uintptr_t>(Native(0x14004a220));auto second=reinterpret_cast<std::uintptr_t>(Native(0x140038150));auto third=reinterpret_cast<std::uintptr_t>(Native(0x1400381e0));auto fourth=reinterpret_cast<std::uintptr_t>(Native(0x140072170));Install_Auto_Resolve(first,second,third,fourth);}
void Shutdown_Auto_Resolve(){auto* old=Auto_Resolve_State().Resolver;Auto_Resolve_State()={};if(old)Delete_Auto_Resolve(old,1);}
}
