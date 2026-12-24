#pragma once
#include <cstdint>
class alD3dTexture2D;
namespace engine::graphics {
// Synchronous renderer-thread operation; four-byte source pixels. Format0 is A8R8G8B8; format1 is R8G8B8.
// Returned object has count0, matching recovered texture factories.
alD3dTexture2D* Copy_Pixel_Texture(void* source,std::uint32_t format);
alD3dTexture2D* Create_Pixel_Texture(std::int32_t width,std::uint32_t height,const void* pixels,std::uint32_t format);
}
