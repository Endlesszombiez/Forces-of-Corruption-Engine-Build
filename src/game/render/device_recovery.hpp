#pragma once
#include "effect_loading.hpp"
namespace engine::graphics {
// Evaluate current policy during restoration; the legacy host keeps its shared
// quality state, while a native engine host provides its own configuration.
using Effect_Reset_Policy=Effect_Load_Options(*)();
HRESULT Reset_Render_Device(Effect_Reset_Policy);
}
