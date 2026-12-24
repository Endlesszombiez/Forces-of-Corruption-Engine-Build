#include "game/gui/texture_configuration.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_bt/leaf_api_bt.hpp"
#include "game/core/debug.hpp"
#include "core/hook.hpp"
namespace leaf {
bool Parse_Gui_Texture_Configuration_UA(void* self,void* cursor){
    gui::PreparedTextures staged;
    const auto& atlas=*reinterpret_cast<const atlas::Index*>(static_cast<const unsigned char*>(self)+0xa0);
    if(!gui::Prepare_Textures(gui::Texture_Storage(self),cursor,atlas,staged)){Debug_Printf("Error: invalid GUI texture configuration.\n");return false;}
    // This remains the real renderer resource path. No placeholder resources are
    // created when the atlas does not contain a default texture.
    for(const auto& name:staged.Pending){
        auto* resource=leaf::Load_Texture_Wrapper_BT(name.c_str(),1,1);
        if(!resource){Debug_Printf("Error: texture %s not found in GUI megatexture.\n",name.c_str());return false;}
        const auto table=*static_cast<void***>(resource);
        reinterpret_cast<void(*)(void*)>(table[0])(resource);
        reinterpret_cast<void(*)(void*)>((*static_cast<void***>(resource))[1])(resource);
    }
    staged.Pending.clear();return gui::Publish_Textures(gui::Texture_Storage(self),staged);
}
REIMPL_REPLACE(0x1401c5d20,leaf::Parse_Gui_Texture_Configuration_UA);
}
