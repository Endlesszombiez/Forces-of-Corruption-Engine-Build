#include "resource_report.hpp"
#include "resource_registry.hpp"
#include "game/leaf/leaf_ct/leaf_api_ct.hpp"
#include "core/hook.hpp"
#include <stdexcept>
namespace engine::graphics {
std::uint32_t Report_Render_Resources(std::FILE* output) {
    if(!output)throw std::invalid_argument("Render resource report requires a stream");
    std::uint32_t count=0;
    for(auto* node=*Resource_Head_Storage();node;node=node->Next) {
        ++count;
        if(std::fprintf(output," alD3dResource still allocated: %p\r\n",static_cast<void*>(node))<0)
            throw std::runtime_error("Cannot write render resource report");
    }
    return count;
}
}
namespace leaf {
std::uint32_t Report_Allocated_Render_Resources_CT(){return engine::graphics::Report_Render_Resources();}
}
REIMPL_REPLACE(0x1401abb60,leaf::Report_Allocated_Render_Resources_CT);
