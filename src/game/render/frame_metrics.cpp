#include "frame_metrics.hpp"
#include "motion_check.hpp"
#include "device.hpp"
#include "render_thread.hpp"
#include "game/application/development_session.hpp"
#include <wrl/client.h>
#include <chrono>
#include <memory>
#include <cstring>
#include <cstdio>

namespace engine::graphics::frame_metrics {
namespace {
using Microsoft::WRL::ComPtr;
using Clock = std::chrono::steady_clock;
using Nanoseconds = std::chrono::nanoseconds;

enum class Mode { Off, Timing, GPU, Pixels, Regions };
Mode Requested() noexcept {
    try {
        if (development::Background()) {
            const auto request = development::Environment("EAW_FORK_FRAME_METRICS");
            if (request == "1") return Mode::Timing;
            if (request == "gpu") return Mode::GPU;
            if (request == "pixels") return Mode::Pixels;
            if (request == "regions") return Mode::Regions;
        }
    } catch (...) {}
    return Mode::Off;
}

// Read just the fixture's own backbuffer. Ignore alpha and screen edges
// containing the command bar and timing counters. No surface survives a frame.
// Compare against the previous successful presentation only. A tile requires
// multiple changed pixels above a channel threshold. This is a continuity
// diagnostic, not a test for correct gameplay or camera motion by itself.
struct Region_History {
    std::unique_ptr<std::uint32_t[]> previous, pending;
    unsigned width=0, height=0, changed=0, tiles=0;
    bool valid=false, sampled=false;

    bool Begin(unsigned w, unsigned h) noexcept {
        sampled=false;
        if (w<4 || h<3 || w>8192 || h>8192) return false;
        if (w!=width || h!=height || !previous || !pending) {
            valid=false;
            width=w;
            height=h;
            previous.reset(new(std::nothrow) std::uint32_t[w*h]);
            pending.reset(new(std::nothrow) std::uint32_t[w*h]);
        }
        return previous && pending;
    }
    void Finish(unsigned id, bool success) noexcept {
        if (!success) return;
        if (sampled && valid)
            std::fprintf(stderr,"Fork region id=%u tiles=%u changed=%u area=%u\n",id,tiles,changed,width*height);
        valid=sampled;
        if (sampled) previous.swap(pending);
    }
};
Region_History regions;
std::unique_ptr<motion_check::History> motion;
motion_check::Observations observations;
bool Changed(std::uint32_t before,std::uint32_t after) noexcept {
    if (before==after) return false;
    for (unsigned shift=0;shift<24;shift+=8) {
        const auto delta=int((before>>shift)&255)-int((after>>shift)&255);
        if (delta<=-12 || delta>=12) return true;
    }
    return false;
}
std::uint64_t Pixel_Signature(bool measure_regions) noexcept {
    regions.sampled=false;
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
    const unsigned left=d.Width/4, top=d.Height/4;
    const unsigned w=d.Width*3/4-left, h=d.Height*5/8-top;
    if (measure_regions && regions.Begin(w,h)) {
        unsigned counts[12]{};
        regions.changed=regions.tiles=0;
        for (unsigned y=0; y<h; ++y) {
            auto* row=static_cast<const char*>(lock.pBits)+std::ptrdiff_t(y+top)*lock.Pitch;
            auto* source=reinterpret_cast<const std::uint32_t*>(row)+left;
            std::memcpy(regions.pending.get()+y*w,source,w*sizeof(*source));
            if (!regions.valid) continue;
            for (unsigned x=0; x<w; ++x) {
                const auto before=regions.previous[y*w+x], after=source[x];
                if (Changed(before,after)) {
                    ++counts[(y*3/h)*4+x*4/w];
                    ++regions.changed;
                }
            }
        }
        for (unsigned count:counts) if (count*12000ull>=w*h) ++regions.tiles;
        if (motion_check::active && regions.valid) {
            observations=motion_check::active->Compare(d.Width,d.Height,[=](int px,int py) {
                const unsigned x=unsigned(px)-left, y=unsigned(py)-top;
                if (x>=w || y>=h) return false;
                const auto index=y*w+x;
                return Changed(regions.previous[index],regions.pending[index]);
            });
        }
        regions.sampled=true;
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
    motion_check::active=nullptr;
    if (mode==Mode::Regions && current.id) {
        observations={};
        if (!motion) motion.reset(new(std::nothrow) motion_check::History);
        motion_check::active=motion.get();
        if (motion) motion->Begin(current.id);
    }
    if (mode == Mode::GPU && !unsupported) {
        auto& slot = ring[current.id % 12];
        if (slot.id && !slot.Poll()) Disable_GPU();
        if (!slot.id && !unsupported) {
            if (slot.Start()) current.active = &slot;
            else Disable_GPU();
        }
    }
}
std::uint32_t Current_Id() noexcept { return mode==Mode::Off ? 0 : current.id; }
void Before_Present() noexcept {
    if (mode == Mode::Off || current.present != Clock::time_point{}) return;
    if (current.active && !current.active->Stop(current.id)) Disable_GPU();
    current.active = nullptr;
    if (mode == Mode::Pixels || mode == Mode::Regions) current.signature = Pixel_Signature(mode==Mode::Regions);
    current.present = Clock::now();
}
void Presented(std::int32_t status) noexcept {
    if (mode == Mode::Off || current.done != Clock::time_point{}) return;
    current.done = Clock::now();
    current.status = status;
    if (mode==Mode::Regions) {
        if (motion_check::active && status==S_OK && regions.sampled) {
            if (regions.valid)
                std::fprintf(stderr,"Fork object motion id=%u tracked=%u moved=%u nearby=%u lost=%u\n",
                    current.id,observations.tracked,observations.moved,observations.nearby,observations.lost);
            if (regions.valid && observations.at)
                std::fprintf(stderr,"Fork mesh witness id=%u track=%llu at=%lld\n",
                    current.id,observations.witness,observations.at);
            motion_check::active->Commit();
        }
        motion_check::active=nullptr;
        regions.Finish(current.id,status==S_OK);
    }
}
void Finish() noexcept {
    motion_check::active=nullptr;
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
    regions={};
    motion_check::active=nullptr;
    motion.reset();
    for (auto& slot : ring) slot = {};
    unsupported = false;
}
}
