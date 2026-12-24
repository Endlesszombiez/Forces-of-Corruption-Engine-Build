#pragma once
#include <windows.h>
namespace engine::graphics {
// Reads top-level D3DX string parameters. Commits metadata only on success;
// phase defaults3, while absent processing/layout preserve the owner's values.
HRESULT Read_Effect_Annotations(void* owner) noexcept;
}
