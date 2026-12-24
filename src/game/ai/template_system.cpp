#include "template_system.hpp"
#include "core/hook.hpp"
#include <array>
#include <stdexcept>
namespace engine::ai {
void Install_Template_Table(void* p) {
 static const auto table=[] {
  // Pinned AITemplateSystemClass table ends after slot5 at its next COL.
  const std::uintptr_t ids[]{0x1406bba30,0x1406bbe40,0x1406bc5c0,0x14035deb0,0x1406bc490,0x1406bc090};
  std::array<void*,6> result{};
  for(unsigned i=0;i<6;++i){for(auto* e=reimpl::replacements();e;e=e->next)if(e->va==ids[i]){result[i]=e->target;break;}if(!result[i])throw std::logic_error("Unregistered native TemplateSystem virtual method");}
  return result;
 }();
 *static_cast<void* const**>(p)=table.data();
}
}
