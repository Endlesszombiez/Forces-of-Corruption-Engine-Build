#include "execution_system.hpp"
#include "core/hook.hpp"
#include <array>
#include <stdexcept>
namespace engine::ai {
void Install_Execution_Table(void* p) {
 static const auto table=[] {
  const std::uintptr_t ids[]{0x140524da0,0x140525080,0x140526590,0x140526110,0x140526470,0x140526280,0x140526120,0x140526730};
  std::array<void*,8> result{};
  for(unsigned i=0;i<8;++i){for(auto* entry=reimpl::replacements();entry;entry=entry->next)if(entry->va==ids[i]){result[i]=entry->target;break;}if(!result[i])throw std::logic_error("Unregistered native ExecutionSystem virtual method");}
  return result;
 }();
 *static_cast<void* const**>(p)=table.data();
}
}
