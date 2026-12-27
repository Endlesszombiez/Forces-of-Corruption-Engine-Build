#include "game/render/texture_conversion.hpp"
#include <algorithm>
#include <bit>
#include <bcrypt.h>
#include <cstring>
#include <vector>
#include <wrl/client.h>
#pragma comment(lib, "bcrypt.lib")

namespace engine::graphics {
namespace {
using Digest = std::array<BYTE, 32>;
bool Hash(const void* data, UINT length, Digest& out) noexcept {
    BCRYPT_ALG_HANDLE algorithm = nullptr;
    if (!BCRYPT_SUCCESS(BCryptOpenAlgorithmProvider(&algorithm, BCRYPT_SHA256_ALGORITHM, nullptr, 0))) return false;
    BCRYPT_HASH_HANDLE hash = nullptr;
    bool ok = BCRYPT_SUCCESS(BCryptCreateHash(algorithm, &hash, nullptr, 0, nullptr, 0, 0));
    if (ok) {
        ok = BCRYPT_SUCCESS(BCryptHashData(hash, static_cast<PUCHAR>(const_cast<void*>(data)), length, 0)) &&
             BCRYPT_SUCCESS(BCryptFinishHash(hash, out.data(), static_cast<ULONG>(out.size()), 0));
        BCryptDestroyHash(hash);
    }
    BCryptCloseAlgorithmProvider(algorithm, 0);
    return ok;
}

struct File {
    HANDLE handle;
    ~File() { if (handle != INVALID_HANDLE_VALUE) CloseHandle(handle); }
    bool Read(void* data, DWORD length) const {
        DWORD got = 0;
        return ReadFile(handle, data, length, &got, nullptr) && got == length;
    }
    bool Write(const void* data, DWORD length) const {
        DWORD sent = 0;
        return WriteFile(handle, data, length, &sent, nullptr) && sent == length;
    }
};
}

// Keep only the tightly packed DXT blocks from the original D3DX result.
// Row pitch belongs to the current driver and may differ between launches.
bool TextureConversion::Transfer(IDirect3DTexture9* texture, BYTE* pixels, bool upload) const noexcept {
    if (texture->GetLevelCount() != levels) return false;
    for (UINT i = 0; i < levels; ++i) {
        D3DSURFACE_DESC desc{};
        if (FAILED(texture->GetLevelDesc(i, &desc)) || desc.Format != format ||
            desc.Width != std::max(1u, width >> i) || desc.Height != std::max(1u, height >> i) ||
            desc.Pool != D3DPOOL_MANAGED || desc.Usage != 0) return false;
        D3DLOCKED_RECT lock{};
        if (FAILED(texture->LockRect(i, &lock, nullptr, upload ? 0 : D3DLOCK_READONLY))) return false;
        const UINT stride = ((desc.Width + 3) / 4) * 16;
        const bool valid = lock.pBits && lock.Pitch >= static_cast<int>(stride);
        if (valid) {
            for (UINT y = 0; y < (desc.Height + 3) / 4; ++y) {
                auto* row = static_cast<BYTE*>(lock.pBits) + size_t(y) * lock.Pitch;
                if (upload) std::memcpy(row, pixels, stride);
                else std::memcpy(pixels, row, stride);
                pixels += stride;
            }
        }
        if (FAILED(texture->UnlockRect(i)) || !valid) return false;
    }
    return true;
}

IDirect3DTexture9* TextureConversion::Try_Load(IDirect3DDevice9* device, const void* data, UINT length,
                                              UINT w, UINT h, D3DFORMAT type) noexcept {
    file.clear();
    bytes = 0;
    auto* scope = CommandTextureScope::current;
    if (!scope || scope->root.empty() || (type != D3DFMT_DXT3 && type != D3DFMT_DXT5) ||
        !w || !h || w >= 4096 || h >= 4096 || w * h < 1024 * 1024 ||
        (std::has_single_bit(w) && std::has_single_bit(h))) return nullptr;

    // D3DX_DEFAULT rounds up to powers of two. Derive every allocation and
    // copy bound from the resolved asset, never from the on-disk cache.
    width = std::bit_ceil(w);
    height = std::bit_ceil(h);
    if (width * height > 4096 * 2048) return nullptr;
    levels = std::bit_width(std::max(width, height));
    format = type;
    D3DCAPS9 caps{};
    if (FAILED(device->GetDeviceCaps(&caps)) || width > caps.MaxTextureWidth ||
        height > caps.MaxTextureHeight || (caps.TextureCaps & D3DPTEXTURECAPS_SQUAREONLY) ||
        !Hash(data, length, source)) return nullptr;
    for (UINT i = 0; i < levels; ++i)
        bytes += std::max(1u, width >> (i + 2)) * std::max(1u, height >> (i + 2)) * 16;

    try {
        // Sixteen replaceable slots bound disk use even across mod changes.
        // Collisions cost a normal decode. Only a full source digest can hit.
        file = scope->root / "cache" / "command-textures" / ("v1-" + std::to_string(source[0] % 16) + ".bin");
        File input{CreateFileW(file.c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING,
                               FILE_FLAG_SEQUENTIAL_SCAN, nullptr)};
        LARGE_INTEGER size{};
        Digest key{}, checksum{}, actual{};
        if (input.handle == INVALID_HANDLE_VALUE || !GetFileSizeEx(input.handle, &size) ||
            size.QuadPart != static_cast<LONGLONG>(bytes + 2 * sizeof(Digest)) ||
            !input.Read(key.data(), sizeof(key)) || key != source ||
            !input.Read(checksum.data(), sizeof(checksum))) return nullptr;
        std::vector<BYTE> pixels(bytes);
        if (!input.Read(pixels.data(), bytes) || !Hash(pixels.data(), bytes, actual) || actual != checksum)
            return nullptr;
        Microsoft::WRL::ComPtr<IDirect3DTexture9> texture;
        if (FAILED(device->CreateTexture(width, height, levels, 0, format, D3DPOOL_MANAGED,
                                         &texture, nullptr)) || !texture || !Transfer(texture.Get(), pixels.data(), true))
            return nullptr;
        ++scope->hits;
        return texture.Detach();
    } catch (...) { return nullptr; }
}

void TextureConversion::Store(IDirect3DTexture9* texture) const noexcept {
    if (file.empty() || !CommandTextureScope::current) return;
    try {
        std::vector<BYTE> pixels(bytes);
        Digest checksum{};
        if (!Transfer(texture, pixels.data(), false) || !Hash(pixels.data(), bytes, checksum)) return;
        std::filesystem::create_directories(file.parent_path());
        auto temp = file;
        temp += L".tmp";
        // Profiles are exclusively leased. Recover a partial write left by a crash.
        DeleteFileW(temp.c_str());
        bool complete = false;
        {
            File output{CreateFileW(temp.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_NEW,
                                    FILE_ATTRIBUTE_NORMAL, nullptr)};
            if (output.handle == INVALID_HANDLE_VALUE) return;
            complete = output.Write(source.data(), sizeof(source)) &&
                       output.Write(checksum.data(), sizeof(checksum)) && output.Write(pixels.data(), bytes);
        }
        if (complete && MoveFileExW(temp.c_str(), file.c_str(), MOVEFILE_REPLACE_EXISTING))
            ++CommandTextureScope::current->writes;
        else
            DeleteFileW(temp.c_str());
    } catch (...) { /* A working texture never depends on cache I/O. */ }
}
}
