#pragma once
namespace engine::modes {
// Original 362580, shared GameModeClass slot 87. Requires initialized mode,
// camera and minimap; each selected render callback must write six floats.
void Update_Tactical_Display(void* self);
}
