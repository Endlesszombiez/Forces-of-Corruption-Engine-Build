#include "game/render/texture_conversion.hpp"
#include <algorithm>
#include <bit>
#include <bcrypt.h>
#include <cstring>
#include <vector>
#include <mutex>
#include <memory>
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

constexpr unsigned generated_probes = 4;
std::filesystem::path Slot_Path(const std::filesystem::path& directory, const Digest& source,
                                bool generated, unsigned probe) {
    const unsigned stride = source[1] | 1u;
    const auto slot = (source[0] + probe * stride) % (generated ? 32 : 16);
    return directory / ("v1-" + std::to_string(slot) + ".bin");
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
                                              UINT w, UINT h, D3DFORMAT type,
                                              const std::filesystem::path* generated_root) noexcept {
    file.clear();
    bytes = 0;
    auto* scope = CommandTextureScope::current;
    if ((type != D3DFMT_DXT3 && type != D3DFMT_DXT5) || !w || !h ||
        w >= 4096 || h >= 4096 || w * h < 1024 * 1024) return nullptr;
    generated = std::has_single_bit(w) && std::has_single_bit(h);
    if (generated ? (!generated_root || generated_root->empty()) : (!scope || scope->root.empty()))
        return nullptr;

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
        // Use separate bounded slot sets. A collision costs a normal decode.
        // Only a full digest of the resolved source can hit.
        const auto& root = generated ? *generated_root : scope->root;
        const auto directory = generated ? "generated-mips" : "command-textures";
        // A mod can load several large single-level textures in the same
        // tick. Give colliding keys different probe sequences, keeping the
        // old primary slot and disk budget. Stop only on an exact match.
        const unsigned probes = generated ? generated_probes : 1;
        std::filesystem::path primary;
        for (unsigned i = 0; i < probes; ++i) {
            auto path = Slot_Path(root / "cache" / directory, source, generated, i);
            if (!i) primary = path;
            File input{CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING,
                                   FILE_FLAG_SEQUENTIAL_SCAN, nullptr)};
            LARGE_INTEGER size{};
            Digest key{}, checksum{}, actual{};
            if (input.handle == INVALID_HANDLE_VALUE || !GetFileSizeEx(input.handle, &size) ||
                !input.Read(key.data(), sizeof(key))) {
                if (file.empty()) file = path;
                continue;
            }
            if (key != source) continue;
            file = path; // A corrupt matching entry is repaired in place.
            if (size.QuadPart != static_cast<LONGLONG>(bytes + 2 * sizeof(Digest)) ||
                !input.Read(checksum.data(), sizeof(checksum))) return nullptr;
            auto pixels = std::make_unique_for_overwrite<BYTE[]>(bytes);
            if (!input.Read(pixels.get(), bytes) || !Hash(pixels.get(), bytes, actual) || actual != checksum)
                return nullptr;
            Microsoft::WRL::ComPtr<IDirect3DTexture9> texture;
            if (FAILED(device->CreateTexture(width, height, levels, 0, format, D3DPOOL_MANAGED,
                                             &texture, nullptr)) || !texture || !Transfer(texture.Get(), pixels.get(), true))
                return nullptr;
            if (!generated) ++scope->hits;
            return texture.Detach();
        }
        if (file.empty()) file = std::move(primary);
        return nullptr;
    } catch (...) { return nullptr; }
}

namespace {
struct Cache_Copy {
    std::filesystem::path file;
    Digest source;
    std::vector<BYTE> pixels;

    // Two simultaneous misses can both have observed the same empty slot.
    // Only the serial writer sees the slots occupied by earlier queued jobs.
    void Check_Slot() {
        auto directory = file.parent_path();
        std::filesystem::path available;
        for (unsigned i = 0; i < generated_probes; ++i) {
            auto path = Slot_Path(directory, source, true, i);
            File input{CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr,
                                   OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr)};
            Digest key{};
            if (input.handle == INVALID_HANDLE_VALUE || !input.Read(key.data(), sizeof(key))) {
                if (available.empty()) available = path;
            } else if (key == source) {
                file = std::move(path);
                return;
            }
        }
        if (!available.empty()) file = std::move(available);
    }

    bool Write(bool generated = false) noexcept {
        try {
            if (generated) Check_Slot();
            Digest checksum{};
            const auto bytes = static_cast<UINT>(pixels.size());
            if (!Hash(pixels.data(), bytes, checksum)) return false;
            std::filesystem::create_directories(file.parent_path());
            auto temp = file;
            temp += L".tmp";
            // The profile is exclusively leased. Recover incomplete writes.
            DeleteFileW(temp.c_str());
            bool complete;
            {
                File out{CreateFileW(temp.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_NEW,
                                     FILE_ATTRIBUTE_NORMAL, nullptr)};
                if (out.handle == INVALID_HANDLE_VALUE) return false;
                complete = out.Write(source.data(), sizeof(source)) &&
                           out.Write(checksum.data(), sizeof(checksum)) && out.Write(pixels.data(), bytes);
            }
            if (complete && MoveFileExW(temp.c_str(), file.c_str(), MOVEFILE_REPLACE_EXISTING)) return true;
            DeleteFileW(temp.c_str());
        } catch (...) {}
        return false;
    }
};

// A single consumer orders colliding slots. Only owned bytes and paths
// cross threads. Never block the renderer on a full queue or disk access.
class Cache_Writer {
    std::mutex lock;
    // Eight queued chains plus the active write are bounded by 49 MiB.
    std::array<std::unique_ptr<Cache_Copy>, 8> queue;
    std::size_t head = 0, count = 0;
    bool running = false;
    PTP_WORK work = nullptr;

    static void CALLBACK Run(PTP_CALLBACK_INSTANCE, void* data, PTP_WORK) noexcept {
        auto& self = *static_cast<Cache_Writer*>(data);
        for (;;) {
            std::unique_ptr<Cache_Copy> copy;
            {
                std::lock_guard guard(self.lock);
                if (!self.count) {
                    self.running = false;
                    return;
                }
                copy = std::move(self.queue[self.head]);
                self.head = (self.head + 1) % self.queue.size();
                --self.count;
            }
            copy->Write(true);
        }
    }
public:
    void Submit(std::unique_ptr<Cache_Copy> copy) {
        std::lock_guard guard(lock);
        if (!work) work = CreateThreadpoolWork(Run, this, nullptr);
        if (!work) return;
        if (count == queue.size()) return;
        queue[(head + count++) % queue.size()] = std::move(copy);
        if (!running) {
            running = true;
            SubmitThreadpoolWork(work);
        }
    }
    void Finish() noexcept {
        PTP_WORK pending;
        {
            std::lock_guard guard(lock);
            pending = work;
        }
        if (pending) WaitForThreadpoolWorkCallbacks(pending, FALSE);
    }
    ~Cache_Writer() {
        Finish();
        if (work) CloseThreadpoolWork(work);
    }
};
Cache_Writer& Writer() {
    static Cache_Writer instance;
    return instance;
}
}

void Finish_Texture_Cache_Writes() noexcept { Writer().Finish(); }

void TextureConversion::Store(IDirect3DTexture9* texture) const noexcept {
    if (file.empty() || (!generated && !CommandTextureScope::current)) return;
    try {
        auto copy = std::make_unique<Cache_Copy>();
        copy->file = file;
        copy->source = source;
        copy->pixels.resize(bytes);
        if (!Transfer(texture, copy->pixels.data(), false)) return;
        if (generated) Writer().Submit(std::move(copy));
        else if (copy->Write()) ++CommandTextureScope::current->writes;
    } catch (...) { /* A working texture never depends on cache I/O. */ }
}
}
