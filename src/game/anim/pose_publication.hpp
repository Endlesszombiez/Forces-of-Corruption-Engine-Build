#pragma once
#include "pose_batch.hpp"
#include "skeleton.hpp"
#include "game/render/tick_attachments.hpp"
#include "game/render/tick_transforms.hpp"
#include <optional>
#include <stdexcept>

namespace engine::animation::poses {
// ACT owns the two directories and all ABI accesses. A worker gets no
// identities or addresses, only a lease on numeric rig and instance arrays.
using Batch=Pose_Batch<Bone_Matrix>;
using Id=graphics::tick_transforms::Id;
struct Packet {
    std::unique_ptr<Batch> data;
    long long elapsed=0;
    void Prepare() noexcept {
        const auto start=std::chrono::steady_clock::now();
        data->Prepare();
        elapsed=std::chrono::duration_cast<std::chrono::nanoseconds>(
            std::chrono::steady_clock::now()-start).count();
    }
};
struct Directory {
    struct Model { Id id; std::uintptr_t skeleton,constants; unsigned rig,next; };
    struct Rig { std::uintptr_t address; unsigned index; };
    unsigned heads[8192];
    Model models[Batch::model_limit];
    Rig rigs[2048];
    void Clear() noexcept {
        std::memset(heads,0,sizeof heads);
        std::memset(rigs,0,sizeof rigs);
    }
    static unsigned Bucket(Id id) noexcept { return unsigned((id*0x9e3779b97f4a7c15ull)>>51); }
    unsigned Find(Id id) const noexcept {
        for (unsigned i=heads[Bucket(id)];i;i=models[i-1].next)
            if (models[i-1].id==id) return i-1;
        return Batch::model_limit;
    }
};
struct Result {
    const Bone_Matrix* world=nullptr;
    const Bone_Matrix* palette=nullptr;
    bool verify=false;
    explicit operator bool() const noexcept { return world!=nullptr; }
    // The evaluator installs these rows before invoking any attachment
    // callbacks. Preserve the root palette row and all nonvisibility bits.
    void Commit(Skeleton& s) const {
        const unsigned n=unsigned(s.Count);
        if (verify) {
            if (std::memcmp(world,s.Matrices[0].First,n*sizeof(Bone_Matrix)) ||
                std::memcmp(palette+1,s.Matrices[1].First+1,(n-1)*sizeof(Bone_Matrix)))
                throw std::runtime_error("Static hierarchy worker mismatch");
            for (unsigned i=1;i<n;++i) {
                const auto f=s.Flags.First[i];
                if ((f&4)!=((f&1)<<2)) throw std::runtime_error("Static hierarchy visibility mismatch");
            }
        }
        std::memcpy(s.Matrices[0].First,world,n*sizeof(Bone_Matrix));
        std::memcpy(s.Matrices[1].First+1,palette+1,(n-1)*sizeof(Bone_Matrix));
        for (unsigned i=1;i<n;++i) {
            auto& f=s.Flags.First[i];
            f=static_cast<std::uint8_t>((f&~4u)|((f&1u)<<2));
        }
    }
};
class Publication {
    using Queue=jobs::Snapshot_Queue<Packet,2>;
    Queue queue;
    std::optional<Queue::Lease> lease;
    std::unique_ptr<Directory> directory;
    Batch* input=nullptr;
    Id serial=0;
    unsigned sync=0,controls=0;
    bool verify=false,submitted=false;
    struct Counts {
        unsigned count,bones,rigs,unsupported,capacity,late,missing,changed,invalid,used,products;
    } stats{};
    static bool Supported(const Skeleton& s) noexcept {
        using graphics::tick_attachments::Count;
        if (!s.Constants || s.Animation || s.Count<2 || s.Count>256) return false;
        const auto& c=*s.Constants;
        const auto n=unsigned(s.Count);
        if (Count(s.Flags)<n || Count(c.Parents)<n || Count(c.Local)<n || Count(c.Inverse_Bind)<n ||
            Count(s.Matrices[0])<n || Count(s.Matrices[1])<n) return false;
        for (unsigned i=1;i<n;++i) if (s.Flags.First[i]&2) return false;
        return true;
    }
public:
    void Invalidate() noexcept {
        if (lease) {
            const auto* end=submitted ? lease->Poll() : nullptr;
            std::fprintf(stderr,"Fork skeleton batch sync=%u models=%u bones=%u rigs=%u sent=%u used=%u products=%u checked=%u unsupported=%u capacity=%u late=%u missing=%u changed=%u invalid=%u worker_ns=%lld\n",
                sync,stats.count,stats.bones,stats.rigs,unsigned(submitted),stats.used,stats.products,
                verify ? stats.products : 0,stats.unsupported,stats.capacity,stats.late,stats.missing,
                stats.changed,stats.invalid,end ? end->elapsed : 0LL);
        }
        input=nullptr;
        submitted=false;
        lease.reset();
        stats={};
    }
    void Reset() noexcept {
        Invalidate();
        queue.Reset();
        directory.reset();
    }
    void Begin(unsigned frame,bool check) noexcept {
        Invalidate();
        sync=frame;
        controls=_mm_getcsr() & ~63u;
        verify=check;
        auto* packet=lease.emplace().Acquire(queue);
        if (!directory) directory.reset(new(std::nothrow) Directory);
        if (packet && !packet->data) packet->data.reset(new(std::nothrow) Batch);
        if (!packet || !directory || !packet->data) {
            std::fprintf(stderr,"Fork skeleton fallback sync=%u reason=%s\n",sync,packet ? "allocation" : "busy");
            lease.reset();
            return;
        }
        input=packet->data.get();
        input->Clear();
        directory->Clear();
    }
    void Capture(Id id,const Skeleton* s,const float* root) noexcept {
        if (!input || !id) return;
        if (!s || !Supported(*s)) { ++stats.unsupported; return; }
        const auto& c=*s->Constants;
        const auto ptr=reinterpret_cast<std::uintptr_t>(&c);
        unsigned slot=unsigned(((ptr>>4)^(ptr>>15))&2047);
        // At most 1024 distinct rigs in 2048 slots. Collisions must not
        // cause repeated copies of one rig to evict other models.
        while (directory->rigs[slot].address && directory->rigs[slot].address!=ptr)
            slot=(slot+1)&2047;
        auto& rig=directory->rigs[slot];
        // No callbacks or mutations during the paid root walk. Revalidate
        // every source byte at adoption even when several models share it.
        if (rig.address!=ptr) {
            const auto i=input->Add_Rig(unsigned(s->Count),c.Parents.First,c.Local.First,c.Inverse_Bind.First);
            if (i==Batch::rig_limit) { ++stats.capacity; return; }
            rig={ptr,i};
        }
        const auto i=input->Add(rig.index,root);
        if (i==Batch::model_limit) { ++stats.capacity; return; }
        auto& head=directory->heads[Directory::Bucket(id)];
        directory->models[i]={id,reinterpret_cast<std::uintptr_t>(s),ptr,rig.index,head};
        head=i+1;
    }
    void Publish() noexcept {
        if (!input) return;
        stats.count=input->count;
        stats.bones=input->bones;
        stats.rigs=input->rigs;
        input=nullptr;
        if (!stats.count) return;
        serial=graphics::tick_transforms::publication_serial;
        submitted=lease->Submit();
        if (!submitted) std::fprintf(stderr,"Fork skeleton fallback sync=%u reason=submit\n",sync);
    }
    // Only valid synchronously until the first ABI callback. The native
    // static path has no such callback without an animation or override.
    Result Lookup(const Skeleton& s,const float* root) noexcept {
        if (!submitted || serial!=graphics::tick_transforms::publication_serial) return {};
        const auto id=graphics::tick_transforms::Evaluation::Selected(root);
        if (!id) return {};
        const auto i=directory->Find(id);
        if (i==Batch::model_limit) { ++stats.missing; return {}; }
        const auto* packet=lease->Poll();
        if (!packet) { ++stats.late; return {}; }
        const auto& model=directory->models[i];
        const auto& batch=*packet->data;
        const auto* world=batch.World(i);
        if (!world) { ++stats.invalid; return {}; }
        if (model.skeleton!=reinterpret_cast<std::uintptr_t>(&s) ||
            model.constants!=reinterpret_cast<std::uintptr_t>(s.Constants) ||
            controls!=(_mm_getcsr() & ~63u) || !Supported(s) ||
            std::memcmp(world,root,sizeof(Bone_Matrix)) ||
            !batch.Matches(model.rig,unsigned(s.Count),s.Constants->Parents.First,
                           s.Constants->Local.First,s.Constants->Inverse_Bind.First)) {
            ++stats.changed;
            return {};
        }
        ++stats.used;
        stats.products+=2u*(unsigned(s.Count)-1);
        return {world,batch.Palette(i),verify};
    }
};
inline thread_local Publication publication;
}
