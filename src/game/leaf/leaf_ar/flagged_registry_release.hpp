#pragma once

namespace leaf {
// Reuses the private AR owner: remove flagged items from both registries, then clear references.
void Release_Flagged_Registry_Items_AR(void* self);
}
