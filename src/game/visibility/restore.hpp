#pragma once
namespace leaf {
// Rebuild current reveal footprints on the newly allocated space grids.
// Do not consume a scheduled simulation update.
void Rebuild_Space_Visibility_XV(void* mode);
}
