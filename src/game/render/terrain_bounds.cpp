#include "terrain_source.hpp"
#include "terrain_queries.hpp"
#include <cmath>
#include <bit>
namespace engine::graphics {
namespace {
struct Terrain_Bounds_View {std::byte Prefix[0x10];std::int32_t Width,Height;std::byte Gap18[8];Terrain_Query_Cell* Cells;std::byte Gap28[0x58];bool BoundsDirty;std::byte Gap81[3];float Center[3],Extent[3],CellSize,InverseCellSize,HeightScale;};
static_assert(offsetof(Terrain_Bounds_View,Cells)==0x20&&offsetof(Terrain_Bounds_View,BoundsDirty)==0x80&&offsetof(Terrain_Bounds_View,Center)==0x84&&offsetof(Terrain_Bounds_View,HeightScale)==0xa4);
}
void Terrain_Height_Bounds(void* self, float* bounds) {
    auto* map = static_cast<Terrain_Bounds_View*>(self);
    if (map->BoundsDirty) {
        float low = 0.0f, high = 0.0f;
        const float width = static_cast<float>(map->Width) * map->CellSize;
        const float height = static_cast<float>(map->Height) * map->CellSize;
        for (std::int32_t y = 0; y < map->Height; ++y) {
            for (std::int32_t x = 0; x < map->Width; ++x) {
                const float sample = static_cast<float>(map->Cells[std::bit_cast<std::int32_t>(static_cast<std::uint32_t>(map->Width)*static_cast<std::uint32_t>(y)+static_cast<std::uint32_t>(x))].Height) * map->HeightScale;
                // MAXSS/MINSS select the previous value for equal/unordered inputs.
                high = sample > high ? sample : high;
                low = sample < low ? sample : low;
            }
        }
        const float sum = high + low;
        const float span = high - low;
        map->Extent[0] = std::fabs(width);
        map->Center[0] = width * 0.5f;
        map->Extent[1] = std::fabs(height);
        map->Center[1] = height * 0.5f;
        map->BoundsDirty = false;
        map->Center[2] = sum * 0.5f;
        map->Extent[0] *= 0.5f;
        map->Extent[2] = std::fabs(span);
        map->Extent[1] *= 0.5f;
        map->Extent[2] *= 0.5f;
    }
    if (bounds) {
        for (int i = 0; i < 3; ++i) bounds[i] = map->Center[i];
        for (int i = 0; i < 3; ++i) bounds[i + 3] = map->Extent[i];
    }
}
}
