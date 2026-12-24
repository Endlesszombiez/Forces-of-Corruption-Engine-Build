#include "game/application/space_restore_trace.hpp"
#include "grid.hpp"
#include "game/leaf/leaf_kl/leaf_api_kl.hpp"
#include "core/hook.hpp"
#include <xmmintrin.h>
namespace leaf {
bool Grid_Point_Is_Clear_KL(void* self, const float* point) {
    auto* grid = static_cast<engine::visibility::Grid*>(self);
    // MINSS chooses its second operand on NaN and equal (including signed zero).
    float x = grid->Left + 0.001f; // .rdata 0x14080350c
    if (!(x > point[0])) { const float max = grid->Right - 0.001f; x = max < point[0] ? max : point[0]; }
    const bool outside_x = point[0] != x;
    float y = grid->Bottom + 0.001f;
    if (!(y > point[1])) { const float max = grid->Top - 0.001f; y = max < point[1] ? max : point[1]; }
    const bool outside_y = point[1] != y;
    const auto column = _mm_cvttss_si32(_mm_set_ss((x - grid->Left) / grid->CellWidth));
    const auto row = _mm_cvttss_si32(_mm_set_ss((grid->Top - y) / grid->CellHeight));
    const auto index = static_cast<std::int32_t>(static_cast<std::uint32_t>(row) * static_cast<std::uint32_t>(grid->Columns) + static_cast<std::uint32_t>(column));
    const auto limit = static_cast<std::int32_t>(static_cast<std::uint32_t>(grid->Count) - 1);
    const auto clamped = index < grid->Count ? index : limit;
    const auto cell = clamped < 0 ? 0 : clamped;
    if (const auto* sample=engine::application::space_trace::query) {
        ++engine::application::space_trace::queries;
        const bool inside=!outside_x && !outside_y;
        std::fprintf(stderr,"Fork ion grid: frame=%u actor=%u target=%u point=%.9g,%.9g cell=%d code=%d uses=%d timestamp=%d\n",
            sample->Frame,sample->Actor,sample->Target,point[0],point[1],cell,
            inside?int(grid->Codes[cell]):-1,inside&&grid->Uses&&cell<grid->Count?int(grid->Uses[cell]):-1,grid->Timestamp);
    }
    if (outside_x || outside_y) return true;
    return grid->Codes[cell] == 0;
}
REIMPL_REPLACE(0x1404c0e00, leaf::Grid_Point_Is_Clear_KL);
}
