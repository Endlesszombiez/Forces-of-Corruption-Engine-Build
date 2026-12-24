#pragma once

namespace engine::graphics {
// Existing265d10 owner: publish owned renderable and backlink, then refresh bounds.
// Null renderable is supported; callbacks retain existing lifetime/error semantics.
void Set_Model_Renderable(void* model, void* renderable);
}
