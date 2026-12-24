#include "game/render/texture_policy.hpp"
#include "game/render/effect_serialization.hpp"
#include "game/render/effect_cache.hpp"
#include "core/hook.hpp"
#include <cstring>
namespace engine::graphics {
namespace {std::uint8_t low_memory=0;constexpr char flat_bump[]="Generic_Flat_B.tga";}
std::uint32_t Low_Memory_Mode() noexcept{return low_memory;}
void Set_Low_Memory_Mode(std::uint8_t value) noexcept{low_memory=value;}
bool Is_Low_Memory_Option(const char* token) noexcept{return token&&std::strncmp(token,"LOWRAM",6)==0;}
const char* Flat_Bump_Texture_Name() noexcept{return flat_bump;}
void Apply_Instance_Texture_Policy(Effect_Instance_Load_Options& options) noexcept{options.Low_Detail_Textures=Low_Memory_Mode()!=0;options.Low_Detail_Texture=Flat_Bump_Texture_Name();}
}
namespace leaf {
std::uint8_t Check_Byte_Or_Forward(){if(engine::graphics::Low_Memory_Mode()!=0)return 0;return engine::graphics::Effect_Cache_Ready();}
}
REIMPL_REPLACE(0x14013ed00,engine::graphics::Set_Low_Memory_Mode);
REIMPL_REPLACE(0x14013ed10,engine::graphics::Low_Memory_Mode);
REIMPL_REPLACE(0x14025de50,leaf::Check_Byte_Or_Forward);
