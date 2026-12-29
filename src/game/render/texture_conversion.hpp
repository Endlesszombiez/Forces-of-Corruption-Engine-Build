#pragma once
#include <d3d9.h>
#include <array>
#include <filesystem>

namespace engine::graphics {
// Only synchronous command bar initialization opts in. No device, input
// bytes or texture objects are retained across loads.
class CommandTextureScope final {
    friend class TextureConversion;
    inline static thread_local CommandTextureScope* current = nullptr;
    CommandTextureScope* previous = current;
    const std::filesystem::path& root;
    unsigned hits = 0, writes = 0;
public:
    explicit CommandTextureScope(const std::filesystem::path& profile) noexcept : root(profile) { current = this; }
    CommandTextureScope(std::filesystem::path&&) = delete;
    CommandTextureScope(const CommandTextureScope&) = delete;
    CommandTextureScope& operator=(const CommandTextureScope&) = delete;
    ~CommandTextureScope() { current = previous; }
    unsigned Hits() const noexcept { return hits; }
    unsigned Writes() const noexcept { return writes; }
};

// Drain pending copies before releasing the exclusive profile lease.
void Finish_Texture_Cache_Writes() noexcept;

class TextureConversion final {
    bool generated = false;
    std::filesystem::path file;
    std::array<BYTE, 32> source{};
    UINT width = 0, height = 0, levels = 0, bytes = 0;
    D3DFORMAT format = D3DFMT_UNKNOWN;
    bool Transfer(IDirect3DTexture9* texture, BYTE* pixels, bool upload) const noexcept;
public:
    IDirect3DTexture9* Try_Load(IDirect3DDevice9* device, const void* data, UINT length,
                                UINT w, UINT h, D3DFORMAT type,
                                const std::filesystem::path* generated_root = nullptr) noexcept;
    void Store(IDirect3DTexture9* texture) const noexcept;
};
}
