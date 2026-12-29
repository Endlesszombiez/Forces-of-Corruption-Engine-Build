#include "frame_metrics.hpp"
#include "device.hpp"
#include "render_thread.hpp"
#include "game/application/development_session.hpp"
#include <wrl/client.h>
#include <chrono>
#include <cstdio>

namespace engine::graphics::frame_metrics {
namespace {
using Microsoft::WRL::ComPtr;
using Clock = std::chrono::steady_clock;
using Nanoseconds = std::chrono::nanoseconds;

enum class Mode { Off, Timing, GPU, Pixels };
Mode Requested() noexcept {
    try {
        if (development::Background()) {
            const auto request = development::Environment("EAW_FORK_FRAME_METRICS");
            if (request == "1") return Mode::Timing;
            if (request == "gpu") return Mode::GPU;
            if (request == "pixels") return Mode::Pixels;
        }
    } catch (...) {}
    return Mode::Off;
}

// Read just the fixture's own backbuffer. Ignore alpha and screen edges
// containing the command bar and timing counters. No surface survives a frame.
std::uint64_t Pixel_Signature() noexcept {
    auto* device = Device();
    ComPtr<IDirect3DSurface9> back, resolved, cpu;
    D3DSURFACE_DESC d{};
    if (FAILED(device->GetBackBuffer(0, 0, D3DBACKBUFFER_TYPE_MONO, &back)) ||
        FAILED(back->GetDesc(&d)) ||
        (d.Format != D3DFMT_X8R8G8B8 && d.Format != D3DFMT_A8R8G8B8) ||
        FAILED(device->CreateRenderTarget(d.Width, d.Height, d.Format, D3DMULTISAMPLE_NONE,
                                           0, FALSE, &resolved, nullptr)) ||
        FAILED(device->StretchRect(back.Get(), nullptr, resolved.Get(), nullptr, D3DTEXF_NONE)) ||
        FAILED(device->CreateOffscreenPlainSurface(d.Width, d.Height, d.Format, D3DPOOL_SYSTEMMEM,
                                                   &cpu, nullptr)) ||
        FAILED(device->GetRenderTargetData(resolved.Get(), cpu.Get()))) return 0;
    D3DLOCKED_RECT lock{};
    if (FAILED(cpu->LockRect(&lock, nullptr, D3DLOCK_READONLY))) return 0;
    std::uint64_t hash = 14695981039346656037ull;
    for (UINT y = d.Height / 4; y < d.Height * 5 / 8; ++y) {
        auto* row = static_cast<const char*>(lock.pBits) + std::ptrdiff_t(y) * lock.Pitch;
        const auto* rgb = reinterpret_cast<const std::uint32_t*>(row);
        for (UINT x = d.Width / 4; x < d.Width * 3 / 4; ++x)
            hash = (hash ^ (rgb[x] & 0xffffffu)) * 1099511628211ull;
    }
    cpu->UnlockRect();
    return hash;
}

// Reuse pending markers only after all results are available. A busy slot
// loses one measurement rather than forcing GPU completion or queue flushes.
struct Markers {
    ComPtr<IDirect3DQuery9> disjoint, first, last, frequency;
    unsigned id = 0;
    bool Start() noexcept {
        if (!frequency) {
            if (FAILED(Device()->CreateQuery(D3DQUERYTYPE_TIMESTAMPDISJOINT, &disjoint)) ||
                FAILED(Device()->CreateQuery(D3DQUERYTYPE_TIMESTAMP, &first)) ||
                FAILED(Device()->CreateQuery(D3DQUERYTYPE_TIMESTAMP, &last)) ||
                FAILED(Device()->CreateQuery(D3DQUERYTYPE_TIMESTAMPFREQ, &frequency))) return false;
        }
        if (FAILED(disjoint->Issue(D3DISSUE_BEGIN))) return false;
        if (SUCCEEDED(first->Issue(D3DISSUE_END))) return true;
        disjoint->Issue(D3DISSUE_END);
        return false;
    }
    bool Stop(unsigned frame) noexcept {
        const auto a = last->Issue(D3DISSUE_END);
        const auto b = frequency->Issue(D3DISSUE_END);
        const auto c = disjoint->Issue(D3DISSUE_END);
        if (FAILED(a) || FAILED(b) || FAILED(c)) return false;
        id = frame;
        return true;
    }
    bool Poll() noexcept {
        BOOL invalid = TRUE;
        UINT64 a = 0, b = 0, hz = 0;
        const HRESULT results[] = {disjoint->GetData(&invalid, sizeof invalid, 0),
            first->GetData(&a, sizeof a, 0), last->GetData(&b, sizeof b, 0),
            frequency->GetData(&hz, sizeof hz, 0)};
        for (auto status : results) if (FAILED(status)) return false;
        for (auto status : results) if (status != S_OK) return true;
        if (!invalid && hz && b >= a)
            std::fprintf(stderr, "Fork GPU id=%u ns=%.0f\n", id, double(b-a)*1.e9/double(hz));
        id = 0;
        return true;
    }
};
struct Record {
    unsigned id, sync;
    Clock::time_point begin, present, done;
    std::uint64_t signature;
    std::int32_t status;
    Markers* active;
};
Record current{};
Markers ring[12];
bool unsupported = false;
Mode mode = Mode::Off;
unsigned sequence = 0;

void Disable_GPU() noexcept {
    unsupported = true;
    std::fputs("Fork GPU timestamps unavailable\n", stderr);
}
}

void Begin(std::uint32_t sync) noexcept {
    static const Mode requested = Requested();
    if (requested == Mode::Off || !Device() || !Is_Render_Thread()) return;
    mode = requested;
    current = {};
    current.sync = sync;
    current.id = ++sequence;
    current.begin = Clock::now();
    if (mode == Mode::GPU && !unsupported) {
        auto& slot = ring[current.id % 12];
        if (slot.id && !slot.Poll()) Disable_GPU();
        if (!slot.id && !unsupported) {
            if (slot.Start()) current.active = &slot;
            else Disable_GPU();
        }
    }
}
void Before_Present() noexcept {
    if (mode == Mode::Off || current.present != Clock::time_point{}) return;
    if (current.active && !current.active->Stop(current.id)) Disable_GPU();
    current.active = nullptr;
    if (mode == Mode::Pixels) current.signature = Pixel_Signature();
    current.present = Clock::now();
}
void Presented(std::int32_t status) noexcept {
    if (mode == Mode::Off || current.done != Clock::time_point{}) return;
    current.done = Clock::now();
    current.status = status;
}
void Finish() noexcept {
    if (mode == Mode::Off) return;
    const auto end = Clock::now();
    mode = Mode::Off;
    if (current.active) current.active->Stop(current.id);
    if (current.done == Clock::time_point{}) return;
    auto ns = [](Clock::duration t) { return std::chrono::duration_cast<Nanoseconds>(t).count(); };
    std::fprintf(stderr, "Fork present id=%u sync=%u status=%d at=%lld draw=%lld present=%lld after=%lld rgb=%llu\n",
        current.id, current.sync, current.status, ns(current.done.time_since_epoch()),
        ns(current.present-current.begin), ns(current.done-current.present), ns(end-current.done), current.signature);
}
void Reset() noexcept {
    mode = Mode::Off;
    current = {};
    for (auto& slot : ring) slot = {};
    unsupported = false;
}
}
