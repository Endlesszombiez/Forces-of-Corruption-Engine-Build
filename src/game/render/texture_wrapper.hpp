#pragma once
#include "game/render/ref_count.hpp"
class alD3dTexture;
// PGRender texture handle, distinct from its retained GPU texture. The four
// inherited virtual slots retain the recovered RefCountClass order.
class TextureClass : public RefCountClass {
public:
    explicit TextureClass(alD3dTexture* resource);
    ~TextureClass() override;
    void Destroy() override;
    static void* operator new(std::size_t bytes);
    static void operator delete(void* block) noexcept;
    // Used by both Destroy and the recovered deleting-destructor entry. If
    // worker enqueue fails, keep the last resource reference for a later retry.
    void Release_Resource();
    alD3dTexture* Resource; //+10
    std::int32_t Width; //+18
    std::int32_t Height; //+1c
};
static_assert(sizeof(TextureClass)==0x20);
static_assert(offsetof(TextureClass,Resource)==0x10);
static_assert(offsetof(TextureClass,Width)==0x18);
static_assert(offsetof(TextureClass,Height)==0x1c);
