#include "user_factories.hpp"
#include "game/application/development_session.hpp"
#include "core/hook.hpp"
#include <unordered_map>
#include <cstdio>
namespace engine::lua {
namespace {
using Factory=void*(*)(std::uint32_t);
struct Entry {std::uint32_t Key;std::uintptr_t Function;};
// Baseline43 b09e08 pairs plus4 Register_Evaluator_RJ startup entries.
constexpr Entry entries[]={
 {0x41,0x140254b30},
 {0x42,0x140258400},
 {0x43,0x140259340},
 {0x3d,0x14025a050},
 {0x80a,0x1405118d0},
 {0x807,0x140512010},
 {0x82a,0x140540650},
 {0x802,0x1405761a0},
 {0x801,0x1405fc1d0},
 {0x803,0x140602020},
 {0x804,0x1406052e0},
 {0x810,0x14060e240},
 {0x820,0x14060ebd0},
 {0x813,0x14068da30},
 {0x80d,0x140698f30},
 {0x811,0x140699a40},
 {0x812,0x14069a680},
 {0x81b,0x14069d0a0},
 {0x81a,0x14069fbb0},
 {0x823,0x1406a3a50},
 {0x828,0x1406a5480},
 {0x829,0x1406a5f50},
 {0x824,0x1405761e0},
 {0x825,0x1406ae620},
 {0x826,0x1406aea90},
 {0x808,0x1406aed50},
 {0x827,0x1406afd90},
 {0x82b,0x1406b0250},
 {0x80b,0x1406c66a0},
 {0x815,0x1406cd3c0},
 {0x816,0x1406e67f0},
 {0x818,0x1406eacf0},
 {0x814,0x14071f900},
 {0x81f,0x140723520},
 {0x821,0x140724440},
 {0x80c,0x1406cd400},
 {0x817,0x1406e67b0},
 {0x81d,0x14073a0b0},
 {0x81e,0x1406e6830},
 {0x819,0x1406eacb0},
 {0x81c,0x14073db20},
 {0x822,0x14073e950},
 {0x40,0x1407d8e60},
 {0x806,0x1406967c0},
 {0x805,0x140696830},
 {0x80f,0x1406bcd50},
 {0x80e,0x1406bcdb0},
};
static_assert(std::size(entries)==47);
auto& Overrides(){static std::unordered_map<std::uint32_t,void*> values;return values;}
}
void Register_User_Value_Factory(std::uint32_t key,void* function){Overrides().insert_or_assign(key,function);}
void* Create_Registered_User_Value(std::uint32_t key){
 if(engine::development::Background()&&engine::development::Environment("EAW_FORK_BYSS_ASSAULT")=="1")
  std::fprintf(stderr,"Fork assault factory: type=%u\n",key);
 if(auto i=Overrides().find(key);i!=Overrides().end())return i->second?reinterpret_cast<Factory>(i->second)(key):nullptr;
 for(auto entry:entries)if(entry.Key==key){
  if(engine::development::Background()&&engine::development::Environment("EAW_FORK_LOAD_GAME")=="1"){std::fprintf(stderr,"Fork Lua user factory: type=%u native_entry=%llx\n",key,static_cast<unsigned long long>(entry.Function));std::fflush(stderr);}
  return reimpl::original<Factory>(entry.Function)(key);
 }
 if(engine::development::Background()&&engine::development::Environment("EAW_FORK_LOAD_GAME")=="1"){std::fprintf(stderr,"Fork Lua missing user factory: type=%u\n",key);std::fflush(stderr);}
 return nullptr;
}
}
