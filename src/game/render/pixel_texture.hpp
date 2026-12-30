#pragma once
#include <cstdint>
class alD3dTexture2D;
namespace engine::graphics {
// A short-lived permission for one managed allocation initialized from
// CPU pixels. Never inherit this across a nested allocation or a copy.
class Pixel_Allocation {
    inline static thread_local Pixel_Allocation* active=nullptr;
    Pixel_Allocation* previous=active;
    bool pending;
public:
    explicit Pixel_Allocation(bool cpu_pixels) noexcept : pending(cpu_pixels) { active=this; }
    ~Pixel_Allocation() { active=previous; }
    Pixel_Allocation(const Pixel_Allocation&)=delete;
    Pixel_Allocation& operator=(const Pixel_Allocation&)=delete;
    static bool Claim() noexcept {
        if (!active || !active->pending) return false;
        active->pending=false;
        return true;
    }
};
// Synchronous renderer-thread operation; four-byte source pixels. Format0 is A8R8G8B8; format1 is R8G8B8.
// Returned object has count0, matching recovered texture factories.
alD3dTexture2D* Copy_Pixel_Texture(void* source,std::uint32_t format);
alD3dTexture2D* Create_Pixel_Texture(std::int32_t width,std::uint32_t height,const void* pixels,std::uint32_t format);
}
