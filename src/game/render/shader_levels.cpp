#include "shader_levels.hpp"
#include "core/hook.hpp"
#include <cstring>
namespace engine::graphics {
std::int32_t Renderer_Name_Level(const char* name) noexcept {
    if(!name)return 3;
    if(_stricmp(name,"FIXEDFUNCTION")==0)return 0;
    if(_stricmp(name,"DX8")==0)return 1;
    if(_stricmp(name,"DX8ATI")==0)return 2;
    return 3;
}
}
REIMPL_REPLACE(0x14013f120,engine::graphics::Renderer_Name_Level);
