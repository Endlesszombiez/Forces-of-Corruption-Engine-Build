#pragma once
#include <cstdint>
class FileClass;
class alD3dTexture2D;
class alD3dTextureCube;
namespace engine::graphics {
// The recovered renderer mip reduction starts at zero and is clamped by the
// existing quality setter. Access and texture ownership follow renderer rules.
std::uint32_t* Texture_Quality_Field() noexcept;
std::uint32_t Texture_Quality() noexcept;
alD3dTexture2D* Fallback_Texture(); // borrowed; one reference owned by renderer
void Release_Fallback_Texture();
alD3dTexture2D* Load_Texture_2D(const char* name,bool fallback,bool mipmaps);
alD3dTextureCube* Load_Texture_Cube(const char* name);
alD3dTexture2D* Load_Texture_Stream(FileClass& stream,bool fallback,bool mipmaps);
}
