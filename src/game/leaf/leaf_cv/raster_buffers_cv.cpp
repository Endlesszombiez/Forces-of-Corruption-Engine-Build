#include "game/text/raster_font.hpp"
#include "leaf_api_cv.hpp"
#include "core/hook.hpp"
namespace leaf {
void Release_Raster_Buffers_CV(void* self) {
 engine::text::Release_Raster_Font(self);
}
REIMPL_REPLACE(0x140270280,Release_Raster_Buffers_CV);
}
