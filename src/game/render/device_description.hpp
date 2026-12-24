#pragma once
#include <d3d9.h>
namespace engine::graphics {
void Update_Device_Description(D3DDEVTYPE type,DWORD flags,const D3DADAPTER_IDENTIFIER9& adapter) noexcept;
}
