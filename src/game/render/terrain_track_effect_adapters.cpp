#include "terrain_track_effect.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_zg/leaf_api_zg.hpp"
#include "game/leaf/leaf_yd/leaf_api_yd.hpp"
#include "game/leaf/leaf_yw/leaf_api_yw.hpp"
namespace leaf {
void* Copy_Terrain_Track_Descriptor_ZG(void* self,const void* source) {
 return engine::graphics::Construct_Terrain_Track_Effect(self,*static_cast<const engine::graphics::Terrain_Track_Effect*>(source));
}
REIMPL_REPLACE(0x1405eb1e0,leaf::Copy_Terrain_Track_Descriptor_ZG);
void Append_Holder_Ribbon_Point_YD(void* self,const float* position) {
 engine::graphics::Emit_Terrain_Track_Effect_Point(*static_cast<engine::graphics::Terrain_Track_Effect*>(self),position);
}
REIMPL_REPLACE(0x1405ebc90,leaf::Append_Holder_Ribbon_Point_YD);
void Set_Texture_Name_YW(void* object,const void* source) {
 engine::graphics::Load_Dynamic_Track_Texture(*static_cast<engine::graphics::Terrain_Ribbon*>(object),*static_cast<const game_stl::String*>(source));
}
REIMPL_REPLACE(0x140159820,Set_Texture_Name_YW);
}
