#include "game/modes/terrain_grid.hpp"
#include "game/foundation/movement_classes.hpp"
#include "game/leaf/leaf_cm/leaf_api_cm.hpp"
#include "game/statics/static_templates.hpp"
#include "core/hook.hpp"
#include <cstddef>
#include <bit>
#include <immintrin.h>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_jl/leaf_api_jl.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
namespace {
struct RegionGridCM {
    std::uint32_t** Regions;
    std::uint8_t Pad8[0x68-8];
    std::int32_t Columns,Rows;
    std::uint8_t Pad70[0xa0-0x70];
    std::int32_t Left,Top,Width,Height;
};
static_assert(offsetof(RegionGridCM, Columns)==0x68);
static_assert(offsetof(RegionGridCM, Rows)==0x6c);
static_assert(offsetof(RegionGridCM, Left)==0xa0);
static_assert(offsetof(RegionGridCM, Top)==0xa4);
static_assert(offsetof(RegionGridCM, Width)==0xa8);
static_assert(offsetof(RegionGridCM, Height)==0xac);
std::int32_t Wrap_Add_CM(std::int32_t a,std::int32_t b) {
    return std::bit_cast<std::int32_t>(static_cast<std::uint32_t>(a)+static_cast<std::uint32_t>(b));
}
}
namespace leaf {
// Original name unknown. Region -1 and out-of-grid cells use all mask bits.
bool Region_Cell_Is_Passable_CM(void* object, const float* position, std::int32_t passability, std::int32_t region) {
    auto* self=static_cast<RegionGridCM*>(object);
    leaf::Rebuild_Collision_Grid_UB(object);
    auto* classes=foundation::Get_Movement_Class_Manager();
    const auto mask=static_cast<std::uint32_t>(leaf::Find_I32_Value_By_Key_JL(classes,passability));
    const auto x=_mm_cvttss_si32(_mm_set_ss((engine::modes::Terrain_Grid().Offset_X+position[0]) / engine::modes::Terrain_Grid().Cell_Width));
    const auto y=_mm_cvttss_si32(_mm_set_ss((engine::modes::Terrain_Grid().Offset_Y+position[1]) / engine::modes::Terrain_Grid().Cell_Height));
    leaf::Rebuild_Collision_Grid_UB(object);
    std::uint32_t required=0xffffffffu;
    if (region!=-1) {
        leaf::Rebuild_Collision_Grid_UB(object);
        if (x>=self->Left && x<Wrap_Add_CM(self->Width,self->Left) &&
            y>=self->Top && y<Wrap_Add_CM(self->Top,self->Height)) {
            const auto index=(static_cast<std::uint32_t>(y)-static_cast<std::uint32_t>(self->Top))*static_cast<std::uint32_t>(self->Columns)
                -static_cast<std::uint32_t>(self->Left)+static_cast<std::uint32_t>(x);
            const auto count=static_cast<std::uint32_t>(self->Columns)*static_cast<std::uint32_t>(self->Rows);
            if (index<count) required=self->Regions[region][index];
        }
    }
    return (required&mask)==required;
}
REIMPL_REPLACE(0x14050e180, Region_Cell_Is_Passable_CM);
}
