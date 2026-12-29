#pragma once
#include "rigid_snapshot.hpp"
#include "motion_samples.hpp"
#include "renderable.hpp"
#include <cstdio>

namespace engine::graphics::rigid {
// History is owner-only. A hash collision forgets the pair. Creation at an
// address invalidates both the object and any attachment using it.
struct History {
    struct Entry {
        std::uintptr_t address, parent, scene;
        unsigned birth, parent_birth, scene_birth, tick;
        Id id, serial;
        Matrix from, to;
        unsigned index;
    };
    Entry entries[motion::slots]{};
    Id next_id=0, serial=0;
    struct View { std::uintptr_t scene; unsigned birth; Matrix camera; unsigned cut; };
    View views[16]{};
};
inline thread_local std::unique_ptr<History> history;
inline thread_local Id epoch=1;
inline thread_local float fraction=-1;
inline thread_local unsigned tick=0;
inline thread_local std::uintptr_t mode_key=0;
inline thread_local unsigned sequence=0;
class Scene;
inline thread_local Scene* active=nullptr;
inline thread_local bool in_world=false;
class World {
    bool previous=in_world;
public:
    World() noexcept { in_world=true; }
    World(const World&)=delete;
    ~World() { in_world=previous; }
};
inline void Reset() noexcept {
    ++epoch;
    history.reset();
    Queue().Reset();
    mode_key=0;
    fraction=-1;
}

// ACT supplies a single time for all passes. End the history at every
// unsupported mode, discontinuity or load. No camera or simulation writes.
class Frame {
    float old_fraction=fraction;
    unsigned old_tick=tick;
    Id initial=epoch;
public:
    Frame(bool enabled, const void* mode, unsigned frame, float alpha) noexcept {
        fraction=-1;
        if (!enabled) return;
        auto key=reinterpret_cast<std::uintptr_t>(mode);
        if (mode_key && (key!=mode_key || frame-sequence>1)) Reset();
        mode_key=key;
        if (!mode) return;
        sequence=tick=frame;
        fraction=alpha;
    }
    Frame(const Frame&)=delete;
    ~Frame() {
        fraction=initial==epoch ? old_fraction : -1;
        tick=old_tick;
    }
};

class Scene {
    Scene* outer=active;
    const void* context;
    const std::uintptr_t scene;
    const Id generation=epoch;
    Jobs::Lease lease;
    Packet* input=nullptr;
    const Packet* published=nullptr;
    const Packet* ready=nullptr;
    unsigned used=0, late=0, rejected=0, captured=0;
    bool submitted=false;
    unsigned draws=0, matched=0, owner_draws=0;
    static unsigned Birth(const void* address) noexcept {
        return address ? motion::generations[motion::Index(address)].load(std::memory_order_relaxed) : 0;
    }
public:
    Scene(const void* owner,const void* source) noexcept
        : context(owner),scene(reinterpret_cast<std::uintptr_t>(source)) {
        active=nullptr;
        if (outer || !in_world || !(fraction>=0)) return;
        if (!history) history.reset(new(std::nothrow) History);
        if (!history) { ++rejected; return; }
        motion::tracking.store(true,std::memory_order_relaxed);
        ++history->serial;
        auto* packet=lease.Acquire(Queue());
        if (!packet || !packet->Open(generation,tick,fraction)) { ++rejected; return; }
        input=packet;
        active=this;
    }
    Scene(const Scene&)=delete;
    ~Scene() {
        active=outer;
        if (!captured && !rejected) return;
        auto ns=[](Clock::duration t) {
            return static_cast<long long>(std::chrono::duration_cast<std::chrono::nanoseconds>(t).count());
        };
        const bool valid=generation==epoch && ready;
        std::fprintf(stderr,"Fork rigid sync=%u poses=%u submitted=%u ready=%u used=%u late=%u rejected=%u worker=%lld age=%lld changed=%u draws=%u matched=%u owner=%u\n",
            tick,captured,unsigned(submitted),unsigned(valid),used,late,rejected,
            valid ? ns(ready->end-ready->start) : 0LL, valid ? ns(Clock::now()-ready->start) : 0LL,
            valid ? ready->changed : 0u,draws,matched,owner_draws);
    }
    void Capture(const void* owner,const void* object,const void* matrix) noexcept {
        if (!input || generation!=epoch || owner!=context || !object || !matrix) return;
        const auto* renderable=static_cast<const Renderable*>(object);
        if (matrix!=renderable->Transform) return;
        auto& h=*history;
        auto& e=h.entries[motion::Index(matrix)];
        const auto address=reinterpret_cast<std::uintptr_t>(matrix);
        const auto parent=reinterpret_cast<std::uintptr_t>(renderable->Parent);
        const auto birth=Birth(matrix);
        const auto pb=Birth(parent ? reinterpret_cast<const void*>(parent+0x38) : nullptr);
        const auto sb=Birth(reinterpret_cast<const void*>(scene+0x38));
        Matrix now;
        std::memcpy(&now,matrix,sizeof now);
        if (e.address!=address || e.birth!=birth || e.scene!=scene || e.scene_birth!=sb ||
            e.parent!=parent || e.parent_birth!=pb || tick-e.tick>1) {
            e={address,parent,scene,birth,pb,sb,tick,++h.next_id,0,now,now,0};
        } else if (tick!=e.tick) {
            e.from=e.to;
            e.to=now;
            e.tick=tick;
        } else if (!(e.to==now)) {
            e.from=e.to=now;
            e.serial=0;
        }
        if (e.serial==h.serial || e.from==e.to || !(fraction<1)) return;
        if (input->count==Packet::limit) {
            input=nullptr;
            ++rejected;
            return;
        }
        e.serial=h.serial;
        e.index=input->count++;
        input->data->poses[e.index]={e.id,e.from,e.to};
        captured=input->count;
    }
    void Submit(const void* owner,const float* camera) noexcept {
        if (!input || owner!=context || generation!=epoch) return;
        auto* pending=input;
        input=nullptr;
        auto& view=history->views[motion::Index(reinterpret_cast<const void*>(scene))%16];
        const auto birth=Birth(reinterpret_cast<const void*>(scene+0x38));
        bool cut=view.scene!=scene || view.birth!=birth;
        for (unsigned i=0; i<12; ++i) {
            const float delta=std::fabs(view.camera.row[i]-camera[i]);
            if (!(delta <= (i%4==3 ? 128.f : .1f))) cut=true;
        }
        if (cut) view.cut=tick;
        view.scene=scene;
        view.birth=birth;
        std::memcpy(&view.camera,camera,sizeof(Matrix));
        if (view.cut==tick) { ++rejected; return; }
        if (pending->count && pending->alpha<1) {
            published=pending;
            submitted=lease.Submit();
            if (!submitted) ++rejected;
        }
    }
    bool Sample(const void* matrix,void* out) noexcept {
        if (!published || generation!=epoch || !matrix ||
            published->epoch!=epoch || published->tick!=tick) return false;
        ++draws;
        const auto& e=history->entries[motion::Index(matrix)];
        if (e.serial!=history->serial || e.address!=reinterpret_cast<std::uintptr_t>(matrix) ||
            e.birth!=Birth(matrix) || e.index>=published->count) return false;
        // No dereference of the task's owner after a material callback.
        if (e.parent_birth!=Birth(e.parent ? reinterpret_cast<const void*>(e.parent+0x38) : nullptr) ||
            e.scene_birth!=Birth(reinterpret_cast<const void*>(scene+0x38))) return false;
        // Inputs are frozen at Submit. The worker writes disjoint outputs.
        // Do not read those until the acquire in Poll succeeds. Until then,
        // use the same pure calculation instead of snapping to the new tick.
        const auto& pose=published->data->poses[e.index];
        if (pose.id!=e.id || std::memcmp(&pose.current,matrix,sizeof(Matrix))) return false;
        ++matched;
        if (!ready && submitted) ready=lease.Poll();
        if (ready) {
            const auto& result=ready->data->output[e.index];
            if (!result.changed) return false;
            std::memcpy(out,&result.world,sizeof(Matrix));
        } else {
            late=unsigned(submitted);
            Matrix sample;
            if (!pose.Interpolate(published->alpha,sample)) return false;
            std::memcpy(out,&sample,sizeof(Matrix));
            ++owner_draws;
        }
        ++used;
        return true;
    }
};
}
