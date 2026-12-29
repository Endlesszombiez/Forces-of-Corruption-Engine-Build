#include "game/render/frame_handoff.hpp"
#include "device_shutdown.hpp"
#include "game/application/development_session.hpp"
#include "effect_object.hpp"
#include "game/model/vertex_declarations.hpp"
#include "device.hpp"
#include "device_cache.hpp"
#include "render_thread.hpp"
#include "window_collection.hpp"
#include "window_state.hpp"
#include "application_state.hpp"
#include "frame_completion.hpp"
#include "render_references.hpp"
#include "postprocess_resources.hpp"
#include "effect_globals.hpp"
#include "resource_registry.hpp"
#include "resource_report.hpp"
#include "game/leaf/leaf_ox/leaf_api_ox.hpp"
#include "game/leaf/leaf_py/leaf_api_py.hpp"
#include "game/leaf/leaf_ya/leaf_api_ya.hpp"
#include "core/hook.hpp"
#include <stdexcept>
#include <system_error>
namespace engine::graphics {
namespace {
void Require_Shutdown(std::FILE* report) {
    if(!report)throw std::invalid_argument("Renderer shutdown requires a report stream");
    if(Device()&&!Is_Render_Thread())throw std::logic_error("Renderer shutdown requires the render thread");
}
void Prepare_Shutdown() {
    frames::Drain("shutdown");
    const auto status=Prepare_Window_Reset();
    if(FAILED(status))throw std::system_error(static_cast<int>(status),std::system_category(),"Renderer shutdown windows");
}
// The registry is intrusive and owns no references. Identify live effects
// before the final device release without changing their lifetime or the
// original report stream used by renderer callers.
void Describe_Remaining_Resources() noexcept {
    for(auto* node=*Resource_Head_Storage();node;node=node->Next) {
        if(node->Methods==&Effect_Resource_Methods) {
            const auto* effect=reinterpret_cast<const alD3dEffect*>(
                reinterpret_cast<const std::byte*>(node)-offsetof(alD3dEffect,Resource));
            std::fprintf(stderr,"Fork graphics resource: node=%p kind=effect refs=%u compiled=%u name=%s\n",
                static_cast<void*>(node),effect->RefCount,unsigned(effect->Effect!=nullptr),effect->Name.c_str());
        } else {
            std::fprintf(stderr,"Fork graphics resource: node=%p kind=other methods=%p\n",
                static_cast<void*>(node),static_cast<const void*>(node->Methods));
        }
    }
}
std::uint32_t Release_Owned_Resources(std::FILE* report) {
    if(*Display_Field<std::uint8_t,0x97>()) {
        *Display_Field<std::uint8_t,0x97>()=0;
        leaf::Destroy_Primitive_Renderer_Resources_OX();
        leaf::Check_All_D3d_Resources_MM();Clear_Render_References();
    }
    if(*Display_Field<std::uint8_t,0x96>()) {
        *Display_Field<std::uint8_t,0x96>()=0;
        Release_Postprocess_Resources();Shutdown_Engine_Effects();
    }
    // Vertex declarations have their own native owner, outside the resource list.
    // Release that owner before the device so a later renderer can create fresh
    // declarations instead of keeping the old device alive until static exit.
    model::Clear_Vertex_Declarations();
    // The reviewed original186320 body contains only RET0.
    // Reporting errors must not retain a device whose resources were released.
    const bool observe=engine::development::Background();
    if(observe)Describe_Remaining_Resources();
    std::uint32_t count=0;
    try {count=Report_Render_Resources(report);}catch(...){Release_Device();throw;}
    const auto remaining=Release_Device();
    if(observe)std::fprintf(stderr,"Fork graphics shutdown: registered=%u device_refs=%lu\n",count,remaining);
    return remaining;
}
}
std::uint32_t Release_Render_Device(std::FILE* report) {
    Require_Shutdown(report);if(!Device())return 0;
    Prepare_Shutdown();return Release_Owned_Resources(report);
}
void Shutdown_Renderer(std::FILE* report) {
    Require_Shutdown(report);Application().Setup_Active=0;
    Prepare_Shutdown();Windows().Current=nullptr;
    for(unsigned stage=0;stage<8;++stage) {
        auto& texture=Device_Cache_Field<void*,0x20>()[stage];
        if(texture) {
            ++*Device_Cache_Field<std::uint32_t,0x1cd8>();texture=nullptr;
            if(Device())Device()->SetTexture(stage,nullptr);
        } else ++*Device_Cache_Field<std::uint32_t,0x1cdc>();
    }
    Clear_Deferred_Frame_Resource();
    try {if(Device())Release_Owned_Resources(report);}catch(...){Release_Api();throw;}
    Release_Api();
}
}
namespace leaf {
std::uint32_t Shutdown_Render_Device_PY(){return engine::graphics::Release_Render_Device();}
void Shutdown_Render_Device_YA(){engine::graphics::Shutdown_Renderer();}
}
REIMPL_REPLACE(0x140179d40,leaf::Shutdown_Render_Device_PY);
REIMPL_REPLACE(0x140176430,leaf::Shutdown_Render_Device_YA);
