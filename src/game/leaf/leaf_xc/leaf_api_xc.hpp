#pragma once
namespace leaf {
// First twelve native publications, shared with the full XC registration path.
void Register_Core_Game_Lua_Commands_XC(void* self);
void Register_Game_Lua_Commands_XC(void* self); // 0x140546c70
void Populate_Map_Markers_XC(void* self); // 0x1403d9ea0
void* Create_Gadget_Component_Conversion_XC(); // 0x1401d98b0
}
