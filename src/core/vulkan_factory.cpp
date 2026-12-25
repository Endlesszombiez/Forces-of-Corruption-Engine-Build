// Private entry point for the statically linked DXVK backend.
#include "d3d9/d3d9_interface.h"
#include "d3d9/d3d9_annotation.h"
#include <cstdio>

namespace dxvk {
Logger Logger::s_instance("vulkan.log");
D3D9GlobalAnnotationList D3D9GlobalAnnotationList::s_instance;
}

namespace engine::graphics {
IDirect3D9* Create_Vulkan_Api() noexcept {
    try {
        auto* api = dxvk::ref(new dxvk::D3D9InterfaceEx(false, nullptr, 0));
        if (api->GetAdapterCount()) return api;
        api->Release();
    } catch (const dxvk::DxvkError& error) {
        std::fprintf(stderr, "Vulkan initialization failed: %s\n", error.message().c_str());
    } catch (...) {
        std::fputs("Vulkan initialization failed.\n", stderr);
    }
    return nullptr;
}
}
