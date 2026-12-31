#pragma once
#include "pose_batch.hpp"
#include "pose_session.hpp"
#include "clip_inputs.hpp"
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
using Playback=graphics::tick_transforms::Playback;

// Numeric key pairs only. The simulation owner interns shared clips before
// publication and keeps the identity directory off the worker queue.
struct Samples {
    static constexpr unsigned limit=16384;
    clip_inputs::Track keys[limit];
    Bone_Matrix locals[limit];
    std::uint8_t visibility[limit];
    unsigned used=0;
    void Prepare() noexcept {
        for (unsigned i=0;i<used;++i)
            clip_inputs::Sample(keys[i],locals[i].Row[0],visibility[i]);
    }
};
struct Packet {
    std::unique_ptr<Samples> samples;
    unsigned first[Batch::model_limit];
    std::unique_ptr<Batch> data;
    long long elapsed=0;
    void Prepare() noexcept {
        const auto start=std::chrono::steady_clock::now();
        if (samples && samples->used) {
            samples->Prepare();
            data->Prepare([this](unsigned i) noexcept {
                return first[i]==Samples::limit ? nullptr : samples->locals+first[i];
            });
        } else data->Prepare();
        elapsed=std::chrono::duration_cast<std::chrono::nanoseconds>(
            std::chrono::steady_clock::now()-start).count();
    }
};
struct Directory {
    struct Model {
        Id id;
        std::uintptr_t skeleton,constants;
        unsigned rig,next;
        unsigned first=0,count=0;
        Playback playback{};
        bool quantized=false,mixed=false,sky=false;
        std::uintptr_t backing=0;
        Bone_Matrix zero{};
    };
    struct Child {
        graphics::tick_transforms::Key key;
        unsigned ordinal;
    };
    static constexpr unsigned limit=graphics::tick_transforms::Table::limit;
    Child children[limit];
    unsigned used=0;
    struct Rig { std::uintptr_t address; unsigned index,bones; };
    struct Clip { Playback playback; unsigned tracks,first; };
    Clip clips[2048];
    unsigned heads[8192];
    // Direct-mapped ACT receipts. A collision simply loses eligibility.
    Id committed[8192];
    // An evaluated static hierarchy may miss the pose queue at the first
    // lookup. This is a hint to check completed results, never a commit.
    Id pending[8192];
    Id& Pending(const void* skeleton) noexcept {
        return pending[Bucket(reinterpret_cast<std::uintptr_t>(skeleton)>>4)];
    }
    Id& Receipt(const void* skeleton) noexcept {
        return committed[Bucket(reinterpret_cast<std::uintptr_t>(skeleton)>>4)];
    }
    Model models[Batch::model_limit];
    Rig rigs[2048];
    void Clear() noexcept {
        used=0;
        std::memset(committed,0,sizeof committed);
        std::memset(pending,0,sizeof pending);
        std::memset(heads,0,sizeof heads);
        std::memset(rigs,0,sizeof rigs);
        std::memset(clips,0,sizeof clips);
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
    const std::uint8_t* visibility=nullptr;
    Id* receipt=nullptr;
    Id root=0;
    explicit operator bool() const noexcept { return world!=nullptr; }
    // The evaluator installs these rows before invoking any attachment
    // callbacks. Preserve the root palette row and all nonvisibility bits.
    void Commit(Skeleton& s) const {
        const unsigned n=unsigned(s.Count);
        if (verify) {
            if (std::memcmp(world,s.Matrices[0].First,n*sizeof(Bone_Matrix)) ||
                std::memcmp(palette+1,s.Matrices[1].First+1,(n-1)*sizeof(Bone_Matrix)))
                throw std::runtime_error("Hierarchy worker mismatch");
            for (unsigned i=1;i<n;++i) {
                const auto f=s.Flags.First[i];
                if ((f&4)!=((visibility ? visibility[i-1] : f&1)<<2)) throw std::runtime_error("Hierarchy visibility mismatch");
            }
        }
        std::memcpy(s.Matrices[0].First,world,n*sizeof(Bone_Matrix));
        std::memcpy(s.Matrices[1].First+1,palette+1,(n-1)*sizeof(Bone_Matrix));
        for (unsigned i=1;i<n;++i) {
            auto& f=s.Flags.First[i];
            f=static_cast<std::uint8_t>((f&~4u)|((visibility ? unsigned(visibility[i-1]) : f&1u)<<2));
        }
        if (receipt) *receipt=root;
    }
};
class Publication {
    using Queue=jobs::Snapshot_Queue<Packet,2>;
    Queue queue;
    std::optional<Queue::Lease> lease;
    std::unique_ptr<Directory> directory;
    // Already evaluated hierarchies have no dirty pose for the pose worker.
    // Capture their exact authored palette at the same tick boundary. Only
    // ACT sees these identity tokens. The opaque worker receives numbers.
    struct Sealed {
        static constexpr unsigned limit=16384;
        struct Entry {
            Id root;
            const Skeleton* skeleton;
            const void* constants;
            const void* backing;
            const void* clip;
            Id generation;
            unsigned time,first,count,next;
        };
        Entry entries[2048];
        unsigned heads[2048];
        Bone_Matrix rows[limit];
        unsigned used=0,count=0,dropped=0,accepted=0;
        void Clear() noexcept {
            used=count=dropped=accepted=0;
            std::memset(heads,0,sizeof heads);
        }
        static unsigned Key(const void* s) noexcept {
            return Directory::Bucket(reinterpret_cast<std::uintptr_t>(s)>>4)&2047u;
        }
        void Revoke(const void* s) noexcept {
            for (unsigned i=heads[Key(s)];i;i=entries[i-1].next)
                if (entries[i-1].skeleton==s) entries[i-1].root=0;
        }
        template<class Model>
        void Capture(Id id,const Model& model) noexcept {
            const auto* s=model.Skeleton;
            if (!s || !s->Constants || !id || model.Flags[0]&0x20 || model.Mode>1 || model.ClipB ||
                unsigned(model.Mode)!=unsigned(bool(model.ClipA)) || s->Count<1 || s->Count>256 ||
                graphics::tick_attachments::Count(s->Matrices[1])<unsigned(s->Count)) return;
            const auto n=unsigned(s->Count);
            if (count==2048 || n>limit-used) { ++dropped; return; }
            auto& head=heads[Key(s)];
            entries[count]={id,s,s->Constants,s->Matrices[1].First,model.ClipA,Pose_Session::Generation(),
                            std::bit_cast<unsigned>(model.FrameA),used,n,head};
            head=++count;
            std::memcpy(rows+used,s->Matrices[1].First,n*sizeof(Bone_Matrix));
            used+=n;
        }
        template<class Model>
        bool Copy(Id root,const Model& model,void* destination) noexcept {
            const auto* s=model.Skeleton;
            if (!root || !s || model.Flags[0]&0x20 || model.ClipB ||
                unsigned(model.Mode)!=unsigned(bool(model.ClipA))) return false;
            for (auto i=heads[Key(s)];i;i=entries[i-1].next) {
                const auto& e=entries[i-1];
                if (e.root!=root || e.skeleton!=s) continue;
                if (s->Constants!=e.constants || s->Matrices[1].First!=e.backing ||
                    unsigned(s->Count)!=e.count || graphics::tick_attachments::Count(s->Matrices[1])<e.count ||
                    e.clip!=model.ClipA || e.generation!=Pose_Session::Generation() ||
                    e.time!=std::bit_cast<unsigned>(model.FrameA)) return false;
                const auto bytes=e.count*sizeof(Bone_Matrix);
                if (std::memcmp(rows+e.first,s->Matrices[1].First,bytes)) return false;
                std::memcpy(destination,rows+e.first,bytes);
                ++accepted;
                return true;
            }
            return false;
        }
    };
    // This layer is consumed before the bulk scene. Its small numeric
    // snapshot stays on ACT, disjoint from the two asynchronous leases.
    // A late bulk job cannot prevent attachment publication here.
    struct Sky_Page {
        using Data=Pose_Batch<Bone_Matrix,32,512,32,512>;
        Data data;
        Directory::Model models[Data::model_limit];
        unsigned first[Data::model_limit];
        clip_inputs::Track keys[Data::bone_limit];
        Bone_Matrix locals[Data::bone_limit];
        std::uint8_t visibility[Data::bone_limit];
        unsigned tracks=0,adopted=0,products=0;
        long long elapsed=0;
        void Clear() noexcept {
            data.Clear();
            tracks=adopted=products=0;
            elapsed=0;
        }
        unsigned Find(Id id) const noexcept {
            for (unsigned j=data.count;j;--j) if (models[j-1].id==id) return j-1;
            return Data::model_limit;
        }
        template<class Model>
        Directory::Model* Capture(Id id,const Model& model,Playback playback,bool quantized) noexcept {
            const auto& s=*model.Skeleton;
            const unsigned n=unsigned(s.Count);
            const auto& c=*s.Constants;
            if (data.count==Data::model_limit || n>Data::bone_limit-data.bones) return nullptr;
            if (playback.clip && !clip_inputs::Capture(model.ClipA,quantized,model.FrameA,n-1,keys+tracks))
                return nullptr;
            const auto rig=data.Add_Rig(n,c.Parents.First,c.Local.First,c.Inverse_Bind.First);
            if (rig==Data::rig_limit) return nullptr;
            const auto i=data.Add(rig,model.Transform);
            if (i==Data::model_limit) return nullptr;
            auto& m=models[i];
            m={id,reinterpret_cast<std::uintptr_t>(&s),reinterpret_cast<std::uintptr_t>(&c),rig,0};
            m.sky=true;
            m.playback=playback;
            m.quantized=quantized;
            m.backing=reinterpret_cast<std::uintptr_t>(s.Matrices[1].First);
            std::memcpy(&m.zero,s.Matrices[1].First,sizeof m.zero);
            if (playback.clip) {
                m.mixed=true;
                data.Capture_Kinds(i,s.Flags.First);
                first[i]=tracks;
                tracks+=n-1;
            }
            return &m;
        }
        void Prepare() noexcept {
            const auto start=std::chrono::steady_clock::now();
            for (unsigned i=0;i<tracks;++i) clip_inputs::Sample(keys[i],locals[i].Row[0],visibility[i]);
            data.Prepare([this](unsigned i) noexcept { return models[i].mixed ? locals+first[i] : nullptr; });
            elapsed=std::chrono::duration_cast<std::chrono::nanoseconds>(
                std::chrono::steady_clock::now()-start).count();
        }
    };
    std::unique_ptr<Sky_Page> early;
    bool early_ready=false,collecting=false;
    unsigned spill=0;
    std::unique_ptr<Sealed> sealed;
    bool sealed_ready=false;
    Batch* input=nullptr;
    Packet* building=nullptr;
    Id serial=0;
    unsigned sync=0,controls=0;
    bool verify=false,submitted=false;
    struct Counts {
        unsigned count,bones,rigs,unsupported,capacity,late,missing,changed,invalid,used,products;
        unsigned candidates,staged,rejected,overflow,callbacks,clipped,relative,active,custom,detached,offset;
        unsigned requested,format,layout,flags,full,raw,quantized,shared,tracks,adopted,rows,stale,time,waiting,sampled,blended;
    } stats{};
    static bool Passive(const Skeleton& s,unsigned bone) noexcept {
        if (bone>=unsigned(s.Count)) return false;
        for (;;) {
            if (s.Flags.First[bone]&~5u) return false;
            if (!bone) return true;
            const unsigned parent=s.Constants->Parents.First[bone];
            if (parent>=bone) return false;
            bone=parent;
        }
    }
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
    static bool Simple_Clip(const Skeleton& s,bool sky=false) noexcept {
        for (int i=0;i<s.Count;++i) {
            const unsigned kind=s.Flags.First[i]&~5u;
            if (kind && (!sky || !i || (kind!=0x30 && kind!=0x38))) return false;
        }
        return true;
    }
    unsigned Sample(const void* clip,bool quantized,Playback playback,unsigned n,float time) noexcept {
        if (!building->samples) building->samples.reset(new(std::nothrow) Samples);
        if (!building->samples) { ++stats.full; return Samples::limit; }
        auto& samples=*building->samples;
        const unsigned hash=unsigned((playback.clip>>4)^playback.frame^(playback.frame>>16));
        auto& slot=directory->clips[hash&2047];
        if (slot.playback==playback && slot.tracks==n) {
            ++stats.shared;
            return slot.first;
        }
        if (n>Samples::limit-samples.used) { ++stats.full; return Samples::limit; }
        if (!clip_inputs::Capture(clip,quantized,time,n,samples.keys+samples.used)) {
            ++stats.layout;
            return Samples::limit;
        }
        slot={playback,n,samples.used};
        samples.used+=n;
        stats.tracks+=n;
        return slot.first;
    }
public:
    unsigned Sky_Count() const noexcept { return early_ready ? early->data.count : 0; }
    void Invalidate() noexcept {
        if (early_ready || spill)
            std::fprintf(stderr,"Fork paid sky poses sync=%u models=%u bones=%u tracks=%u used=%u products=%u checked=%u spill=%u owner_ns=%lld\n",
                sync,Sky_Count(),early_ready ? early->data.bones : 0,early_ready ? early->tracks : 0,
                early_ready ? early->adopted : 0,early_ready ? early->products : 0,
                early_ready && verify ? early->products : 0,spill,early_ready ? early->elapsed : 0LL);
        early_ready=collecting=false;
        spill=0;
        if (sealed_ready)
            std::fprintf(stderr,"Fork sealed palettes sync=%u models=%u rows=%u accepted=%u dropped=%u\n",
                         sync,sealed->count,sealed->used,sealed->accepted,sealed->dropped);
        sealed_ready=false;
        if (lease) {
            if (stats.requested || stats.blended)
                std::fprintf(stderr,"Fork clip batch sync=%u requested=%u format=%u layout=%u flags=%u full=%u raw=%u quantized=%u shared=%u tracks=%u adopted=%u rows=%u checked=%u stale=%u time=%u waiting=%u staged=%u blended=%u\n",
                    sync,stats.requested,stats.format,stats.layout,stats.flags,stats.full,stats.raw,stats.quantized,
                    stats.shared,stats.tracks,stats.adopted,stats.rows,verify ? stats.rows : 0,stats.stale,
                    stats.time,stats.waiting,stats.sampled,stats.blended);
            if (stats.count)
                std::fprintf(stderr,"Fork static attachments sync=%u candidates=%u staged=%u rejected=%u overflow=%u callbacks=%u clipped=%u relative=%u active=%u custom=%u detached=%u offset=%u\n",
                    sync,stats.candidates,stats.staged,stats.rejected,stats.overflow,stats.callbacks,
                    stats.clipped,stats.relative,stats.active,stats.custom,stats.detached,stats.offset);
            const auto* end=submitted ? lease->Poll() : nullptr;
            std::fprintf(stderr,"Fork skeleton batch sync=%u models=%u bones=%u rigs=%u sent=%u used=%u products=%u checked=%u unsupported=%u capacity=%u late=%u missing=%u changed=%u invalid=%u worker_ns=%lld\n",
                sync,stats.count,stats.bones,stats.rigs,unsigned(submitted),stats.used,stats.products,
                verify ? stats.products : 0,stats.unsupported,stats.capacity,stats.late,stats.missing,
                stats.changed,stats.invalid,end ? end->elapsed : 0LL);
        }
        input=nullptr;
        building=nullptr;
        submitted=false;
        lease.reset();
        stats={};
    }
    void Reset() noexcept {
        Invalidate();
        queue.Reset();
        directory.reset();
        sealed.reset();
        early.reset();
    }
    void Begin(unsigned frame,bool check) noexcept {
        Invalidate();
        sync=frame;
        controls=_mm_getcsr() & ~63u;
        verify=check;
        auto* packet=lease.emplace().Acquire(queue);
        if (!directory) directory.reset(new(std::nothrow) Directory);
        if (packet && !packet->data) packet->data.reset(new(std::nothrow) Batch);
        if (directory) {
            directory->Clear();
            if (early) early->Clear();
            if (sealed) sealed->Clear();
            collecting=true;
        }
        if (!packet || !directory || !packet->data) {
            std::fprintf(stderr,"Fork skeleton fallback sync=%u reason=%s\n",sync,packet ? "allocation" : "busy");
            lease.reset();
            return;
        }
        building=packet;
        if (packet->samples) packet->samples->used=0;
        input=packet->data.get();
        input->Clear();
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
            rig={ptr,i,unsigned(s->Count)};
        } else if (rig.bones!=unsigned(s->Count)) {
            ++stats.unsupported;
            return;
        }
        const auto i=input->Add(rig.index,root);
        if (i==Batch::model_limit) { ++stats.capacity; return; }
        auto& head=directory->heads[Directory::Bucket(id)];
        directory->models[i]={id,reinterpret_cast<std::uintptr_t>(s),ptr,rig.index,head};
        auto& entry=directory->models[i];
        entry.backing=reinterpret_cast<std::uintptr_t>(s->Matrices[1].First);
        // Row zero is authored storage. The worker never computes it.
        std::memcpy(&entry.zero,s->Matrices[1].First,sizeof entry.zero);
        building->first[i]=Samples::limit;
        head=i+1;
    }
    // Bind the paid hierarchy to numeric worker output. No raw scene
    // pointer, ABI callback or task address is sent to the pose worker.
    template<class Model>
    void Capture_Model(Id id,const Model& model,bool sky=false) noexcept {
        if (!id || !collecting || (!input && !sky)) return;
        if (model.Mode>1) { ++stats.blended; return; }
        Playback playback{};
        unsigned span=Samples::limit;
        bool quantized=false;
        if (model.Mode==1) {
            if (!sky) ++stats.requested;
            const auto* s=model.Skeleton;
            if (model.ClipB || !Pose_Session::Native_Format(model.ClipA,quantized)) {
                ++stats.format;
                return;
            }
            if (!s || !Supported(*s) || !Simple_Clip(*s,sky)) { ++stats.flags; return; }
            playback={graphics::tick_transforms::Token(reinterpret_cast<std::uintptr_t>(model.ClipA)),
                Pose_Session::Generation(),std::bit_cast<unsigned>(model.FrameA)};
            if (!playback.clip || !std::isfinite(model.FrameA)) { ++stats.layout; return; }
        }
        if (sky && model.Skeleton && Supported(*model.Skeleton) && !model.ClipB &&
            (playback.clip || !model.ClipA)) {
            if (!early) {
                early.reset(new(std::nothrow) Sky_Page);
                if (early) early->Clear();
            }
            if (early) {
                if (auto* m=early->Capture(id,model,playback,quantized)) {
                    Children(*m,id,model);
                    return;
                }
            }
            ++spill;
        }
        if (!input) return;
        const unsigned index=input->count;
        if (playback.clip) {
            if (sky) ++stats.requested;
            span=Sample(model.ClipA,quantized,playback,unsigned(model.Skeleton->Count)-1,model.FrameA);
            if (span==Samples::limit) return;
        }
        Capture(id,model.Skeleton,model.Transform);
        if (input->count==index) return;
        directory->models[index].sky=sky;
        if (playback.clip) {
            directory->models[index].playback=playback;
            directory->models[index].quantized=quantized;
            if (sky) {
                input->Capture_Kinds(index,model.Skeleton->Flags.First);
                directory->models[index].mixed=true;
            }
            building->first[index]=span;
            quantized ? ++stats.quantized : ++stats.raw;
        } else if (model.ClipA || model.ClipB) { ++stats.clipped; return; }
        Children(directory->models[index],id,model);
    }
private:
    template<class Model>
    void Children(Directory::Model& entry,Id id,const Model& model) noexcept {
        if (model.Flags[1]&2u) { ++stats.relative; return; }
        // Before_Render still runs synchronously on ACT. It may change
        // the model, so only propose endpoints here. At each mesh task
        // recheck the actual parent, slot, bone, generation and matrix.
        stats.callbacks+=model.Before_Render!=nullptr;
        const auto n=graphics::tick_attachments::Count(model.Children);
        const auto mesh=graphics::collision_children::mesh_table.load(std::memory_order_relaxed);
        if (!mesh || !n || n>graphics::tick_attachments::child_limit) return;
        entry.first=directory->used;
        for (unsigned ordinal=0;ordinal<n;++ordinal) {
            const auto& link=model.Children.First[ordinal];
            const auto* child=link.Object;
            if (!child || !Passive(*model.Skeleton,unsigned(link.Bone))) { ++stats.active; continue; }
            void** table;
            std::memcpy(&table,static_cast<const void*>(child),sizeof table);
            if (table!=mesh) { ++stats.custom; continue; }
            if (child->Parent!=&model) { ++stats.detached; continue; }
            if (child->Flags[1]&(2u|8u)) { ++stats.offset; continue; }
            if (directory->used==Directory::limit) { ++stats.overflow; break; }
            auto key=graphics::tick_transforms::Key::Read(child->Transform,&model);
            if (!key.matrix) continue;
            key.root=id;
            key.bone=link.Bone;
            directory->children[directory->used++]={key,ordinal};
            ++entry.count;
            ++stats.candidates;
        }
    }
public:
    template<class Model>
    void Capture_Clean(Id id,const Model& model) noexcept {
        if (!input) return;
        if (!sealed) {
            sealed.reset(new(std::nothrow) Sealed);
            if (!sealed) return;
            sealed->Clear();
        }
        sealed->Capture(id,model);
    }
    void Publish() noexcept {
        if (!collecting) return;
        collecting=false;
        sealed_ready=sealed && sealed->count!=0;
        serial=graphics::tick_transforms::publication_serial;
        if (input) {
            stats.count=input->count;
            stats.bones=input->bones;
            stats.rigs=input->rigs;
            input=nullptr;
            building=nullptr;
            if (stats.count) {
                submitted=lease->Submit();
                if (!submitted) std::fprintf(stderr,"Fork skeleton fallback sync=%u reason=submit\n",sync);
            }
        }
        // The bulk job may start immediately. No early output or sample
        // span aliases its packet, even when clips or rigs are shared.
        if (early && early->data.count && controls==(_mm_getcsr() & ~63u) &&
            (controls & _MM_MASK_MASK)==_MM_MASK_MASK) {
            early->Prepare();
            early_ready=true;
        }
    }
    void Revoke(const void* skeleton) noexcept {
        if (sealed && (sealed_ready || input)) sealed->Revoke(skeleton);
        if (submitted || early_ready) {
            directory->Receipt(skeleton)=0;
            directory->Pending(skeleton)=0;
        }
    }
    // After both collections, before any effect dispatch. Copy directly
    // into the frame arena. Neither directory nor lease survives in a task.
    // Called only on a static queue miss, after the ordinary evaluator
    // returned. Neither world staging nor ABI callbacks are repeated.
    void Late_Static(const Skeleton& s,const float* root) noexcept {
        using namespace graphics::tick_transforms;
        if (!submitted || serial!=publication_serial || !root || !Supported(s) ||
            controls!=(_mm_getcsr() & ~63u)) return;
        const auto id=Evaluation::Selected(root);
        if (!id) return;
        const auto i=directory->Find(id);
        if (i==Batch::model_limit) return;
        const auto& model=directory->models[i];
        if (!model.playback.clip && model.skeleton==reinterpret_cast<std::uintptr_t>(&s) &&
            model.constants==reinterpret_cast<std::uintptr_t>(s.Constants) &&
            model.backing==reinterpret_cast<std::uintptr_t>(s.Matrices[1].First))
            directory->Pending(&s)=id;
    }
    enum class Skin { Ready, Inactive, Unpaid, Changed, Playback, Rows, Sealed, Late };
    template<class Model>
    Skin Copy_Palette(const Model& model,void* destination) noexcept {
        using namespace graphics::tick_transforms;
        const auto* s=model.Skeleton;
        if ((!submitted && !early_ready && !sealed_ready) || serial!=publication_serial || !rendering || !s || !destination)
            return Skin::Inactive;
        const auto* table=rendering->Current();
        if (!table) return Skin::Unpaid;
        const auto* root=table->Find(Key::Read(model.Transform,model.Parent));
        if (sealed_ready && root && !std::memcmp(model.Transform,root->current,48) &&
            sealed->Copy(root->id,model,destination)) return Skin::Sealed;
        const auto committed=(submitted || early_ready) ? directory->Receipt(s) : 0;
        const auto id=committed || !submitted ? committed : directory->Pending(s);
        if (!id) return Skin::Unpaid;
        if (!root || id!=root->id || std::memcmp(model.Transform,root->current,48)) return Skin::Changed;
        const auto index=early_ready ? early->Find(id) : Sky_Page::Data::model_limit;
        const bool priority=index!=Sky_Page::Data::model_limit;
        const auto i=priority ? index : directory->Find(id);
        if (!priority && (!submitted || i==Batch::model_limit)) return Skin::Unpaid;
        const auto& m=priority ? early->models[i] : directory->models[i];
        if ((model.Flags[0]&0x20) || m.skeleton!=reinterpret_cast<std::uintptr_t>(s) ||
            m.constants!=reinterpret_cast<std::uintptr_t>(s->Constants) ||
            m.backing!=reinterpret_cast<std::uintptr_t>(s->Matrices[1].First) ||
            !Supported(*s)) return Skin::Changed;
        if (model.ClipB || model.Mode!=unsigned(bool(m.playback.clip)) ||
            bool(model.ClipA)!=bool(m.playback.clip) ||
            m.playback.clip!=Token(reinterpret_cast<std::uintptr_t>(model.ClipA)) ||
            (m.playback.clip && (m.playback.generation!=Pose_Session::Generation() ||
                m.playback.frame!=std::bit_cast<unsigned>(model.FrameA)))) return Skin::Playback;
        const auto copy=[&](const auto& batch) noexcept -> Skin {
            const auto* rows=batch.Palette(i);
            const auto* c=s->Constants;
            if (!rows || (m.mixed && !batch.Matches_Kinds(i,unsigned(s->Count),s->Flags.First)) ||
                !batch.Matches(m.rig,unsigned(s->Count),c->Parents.First,c->Local.First,c->Inverse_Bind.First) ||
                std::memcmp(batch.World(i),root->current,48)) return Skin::Changed;
            if (!committed && (m.playback.clip || controls!=(_mm_getcsr() & ~63u) ||
                std::memcmp(batch.World(i),s->Matrices[0].First,s->Count*sizeof(Bone_Matrix)))) return Skin::Changed;
            const auto bytes=(s->Count-1)*sizeof(Bone_Matrix);
            const auto* live=s->Matrices[1].First;
            if (std::memcmp(&m.zero,live,sizeof m.zero) || std::memcmp(rows+1,live+1,bytes)) return Skin::Rows;
            std::memcpy(destination,&m.zero,sizeof m.zero);
            std::memcpy(static_cast<std::byte*>(destination)+sizeof m.zero,rows+1,bytes);
            return committed ? Skin::Ready : Skin::Late;
        };
        if (priority) return copy(early->data);
        const auto* packet=lease->Poll();
        return packet ? copy(*packet->data) : Skin::Unpaid;
    }
    bool Checking() const noexcept { return verify && (submitted || early_ready); }
    // Consume the result synchronously before any further ABI callback.
    Result Lookup(const Skeleton& s,const float* root,const void* clip=nullptr,float time=0,
                  bool* deferred=nullptr) noexcept {
        if (deferred) *deferred=false;
        if ((!submitted && !early_ready) || serial!=graphics::tick_transforms::publication_serial) return {};
        const auto id=graphics::tick_transforms::Evaluation::Selected(root);
        if (!id) return {};
        const auto index=early_ready ? early->Find(id) : Sky_Page::Data::model_limit;
        const bool priority=index!=Sky_Page::Data::model_limit;
        const auto i=priority ? index : directory->Find(id);
        if (!priority && (!submitted || i==Batch::model_limit)) { ++stats.missing; return {}; }
        const auto& model=priority ? early->models[i] : directory->models[i];
        if (clip || model.playback.clip) {
            bool quantized=false;
            if (!Pose_Session::Native_Format(clip,quantized) || model.quantized!=quantized ||
                !model.playback.clip || model.playback.generation!=Pose_Session::Generation() ||
                model.playback.clip!=graphics::tick_transforms::Token(reinterpret_cast<std::uintptr_t>(clip))) {
                ++stats.stale;
                return {};
            }
            if (model.playback.frame!=std::bit_cast<unsigned>(time)) { ++stats.time; return {}; }
        }
        const auto adopt=[&](const auto& batch,const std::uint8_t* visibility) noexcept -> Result {
            const auto* world=batch.World(i);
            if (!world) { ++stats.invalid; return {}; }
            if (model.skeleton!=reinterpret_cast<std::uintptr_t>(&s) ||
                model.constants!=reinterpret_cast<std::uintptr_t>(s.Constants) ||
                controls!=(_mm_getcsr() & ~63u) || !Supported(s) ||
                (clip && (model.mixed ? !batch.Matches_Kinds(i,unsigned(s.Count),s.Flags.First) : !Simple_Clip(s))) ||
                std::memcmp(world,root,sizeof(Bone_Matrix)) ||
                !batch.Matches(model.rig,unsigned(s.Count),s.Constants->Parents.First,
                               s.Constants->Local.First,s.Constants->Inverse_Bind.First)) {
                ++stats.changed;
                return {};
            }
            if (model.sky)
                graphics::tick_transforms::journal->facing.Complete(id,model.playback,world,unsigned(s.Count));
            // The world rows belong to the simulation's sealed rig batch.
            // Stage them before Commit writes to ABI storage and callbacks
            // can mutate the hierarchy. Only exact matching binds admit them.
            for (unsigned k=0;k<model.count;++k) {
                const auto& child=directory->children[model.first+k];
                const auto bone=unsigned(child.key.bone);
                if (Passive(s,bone) && graphics::tick_transforms::Evaluation::Stage(
                        child.key,child.ordinal,world[bone].Row[0],model.playback)) {
                    if (clip) ++stats.sampled;
                    else ++stats.staged;
                }
                else ++stats.rejected;
            }
            if (priority) {
                ++early->adopted;
                early->products+=2u*(unsigned(s.Count)-1);
                return {world,batch.Palette(i),verify,visibility,&directory->Receipt(&s),id};
            }
            ++stats.used;
            stats.products+=2u*(unsigned(s.Count)-1);
            if (clip) {
                ++stats.adopted;
                stats.rows+=2u*(unsigned(s.Count)-1);
                return {world,batch.Palette(i),verify,visibility,&directory->Receipt(&s),id};
            }
            return {world,batch.Palette(i),verify,nullptr,&directory->Receipt(&s),id};
        };
        if (priority) return adopt(early->data,clip ? early->visibility+early->first[i] : nullptr);
        const auto* packet=lease->Poll();
        if (!packet) {
            ++stats.late;
            stats.waiting+=clip!=nullptr;
            if (deferred && !clip) *deferred=true;
            return {};
        }
        return adopt(*packet->data,clip ? packet->samples->visibility+packet->first[i] : nullptr);
    }
};
inline thread_local Publication publication;
}
