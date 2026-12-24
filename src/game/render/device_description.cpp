#include "game/render/device_description.hpp"
#include "game/render/application_state.hpp"
#include "game/foundation/ansi_buffer.hpp"
#include <cstring>
namespace engine::graphics {
void Update_Device_Description(D3DDEVTYPE type,DWORD flags,const D3DADAPTER_IDENTIFIER9& adapter) noexcept {
    auto& info=Application().Information;auto* description=info.Device_Description;
    const char* label=type==D3DDEVTYPE_REF?"REF":type==D3DDEVTYPE_HAL?"HAL":type==D3DDEVTYPE_SW?"SW":nullptr;
    if(label)std::strcpy(description,label);
    auto append=[&](const char* text){const auto length=std::strlen(description);if(length<sizeof info.Device_Description-1)std::strncat(description,text,sizeof info.Device_Description-1-length);};
    if(flags&D3DCREATE_HARDWARE_VERTEXPROCESSING)append(type==D3DDEVTYPE_HAL?" (hw vp)":" (simulated hw vp)");
    else if(flags&D3DCREATE_MIXED_VERTEXPROCESSING)append(type==D3DDEVTYPE_HAL?" (mixed vp)":" (simulated mixed vp)");
    else if(flags&D3DCREATE_SOFTWARE_VERTEXPROCESSING)append(" (sw vp)");
    if(type==D3DDEVTYPE_HAL){
        append(": ");char copied[512];foundation::Copy_Ansi(copied,adapter.Description,sizeof copied);append(copied);
        // Valid SDK descriptions are terminated within512 bytes. Bound malformed driver
        // records to the actual field too, never reading DeviceName or following members.
        std::size_t length=0;while(length<sizeof adapter.Description && adapter.Description[length])++length;
        std::memcpy(info.Adapter_Name,adapter.Description,length);std::memset(info.Adapter_Name+length,0,sizeof info.Adapter_Name-1-length);
        // Recovered raw copy writes1023 bytes; the final byte is intentionally untouched.
    }
}
}
