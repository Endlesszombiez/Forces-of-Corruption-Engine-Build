#include "game/modes/terrain_grid.hpp"
#include "game/leaf/leaf_ci/leaf_api_ci.hpp"
#include <bit>
#include <cstddef>
#include "core/hook.hpp"
#include "game/io/dynamic_vector.hpp"

namespace {
// Original names unknown. The command stores at most 127 unique object IDs.
struct CommandObjectCI {
    std::uint8_t Pad0[0x50];
    std::int32_t Id;
};
static_assert(offsetof(CommandObjectCI, Id) == 0x50);
struct ObjectCommandCI {
    std::uint8_t Pad0[0x48];
    std::int32_t Player;
    std::int32_t Kind;
    std::uint8_t Flag0;
    std::uint8_t Flag1;
    std::uint8_t Flag2;
    std::uint8_t Pad53;
    std::int32_t ObjectIds[127];
    std::int32_t ObjectCount;
};
static_assert(offsetof(ObjectCommandCI, Player) == 0x48);
static_assert(offsetof(ObjectCommandCI, Kind) == 0x4c);
static_assert(offsetof(ObjectCommandCI, Flag0) == 0x50);
static_assert(offsetof(ObjectCommandCI, Flag1) == 0x51);
static_assert(offsetof(ObjectCommandCI, Flag2) == 0x52);
static_assert(offsetof(ObjectCommandCI, ObjectIds) == 0x54);
static_assert(offsetof(ObjectCommandCI, ObjectCount) == 0x250);
struct TerrainCellCI {
    std::uint8_t Pad0[0x14];
    std::uint32_t Flags;
    std::uint16_t X;
    std::uint16_t Y;
};
static_assert(offsetof(TerrainCellCI, Flags) == 0x14);
static_assert(sizeof(TerrainCellCI) == 0x1c);
}
namespace leaf {
void Set_Command_Objects_CI(void* command, std::int32_t player, std::int32_t kind,
    std::uint8_t flag0, std::uint8_t flag1, void* objects, std::uint8_t flag2) {
    auto* self = static_cast<ObjectCommandCI*>(command);
    self->Flag1 = flag1;
    self->Flag2 = flag2;
    self->Player = player;
    self->Kind = kind;
    self->Flag0 = flag0;
    if (!objects) { self->ObjectCount = 0; return; }
    auto* source = static_cast<DynamicVectorClass<CommandObjectCI*>*>(objects);
    self->ObjectCount = source->ActiveCount < 127 ? source->ActiveCount : 127;
    std::int32_t unique_count = 0;
    for (std::int32_t i = 0; i < self->ObjectCount; ++i) {
        const auto id = source->Vector[i]->Id;
        bool duplicate = false;
        for (std::int32_t j = 0; j < unique_count; ++j) {
            if (self->ObjectIds[j] == id) { duplicate = true; break; }
        }
        if (!duplicate) self->ObjectIds[unique_count++] = id;
    }
    self->ObjectCount = unique_count;
}
REIMPL_REPLACE(0x1403afd90, Set_Command_Objects_CI);

std::uint32_t Terrain_Cell_Color_CI(void*, std::int32_t x, std::int32_t y) {
    const auto width = static_cast<std::uint32_t>(engine::modes::Terrain_Grid().Width);
    const auto index = std::bit_cast<std::int32_t>(static_cast<std::uint32_t>(x) +
        static_cast<std::uint32_t>(y) * width);
    const auto flags = reinterpret_cast<const TerrainCellCI*>(engine::modes::Terrain_Grid().Cells)[index].Flags;
    std::uint32_t color = (flags & 1) ? 0xff00ff00u : 0;
    if (flags & 2) color |= 0xffff0000u;
    else if (flags & 4) color |= 0xffff00ffu;
    else if (flags & 8) color = 0xff00ffffu;
    else if (flags & 0x10) color |= 0x0000ffffu;
    else if (flags & 0x80) color |= 0xff008000u;
    else if (flags & 0x100) color = 0xffffffffu;
    if (flags & 0x20) color |= 0xff0000ffu;
    return color;
}
REIMPL_REPLACE(0x1403b8090, Terrain_Cell_Color_CI);
}
