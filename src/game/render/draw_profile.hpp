#pragma once

#include "game/application/development_session.hpp"
#include "projected_coverage.hpp"
#include <bit>
#include <chrono>
#include <cstdio>
#include <cstdint>
#include <optional>
#include <stdexcept>

namespace engine::graphics {
// Only the ACQ active mode owns this profile. Scene and phase timings
// include their children. All device access stays on the calling thread.
class Draw_Profile {
    using Clock=std::chrono::steady_clock;
public:
    enum Kind : unsigned { Mode, Scene, Collect, Shadow, Geometry, Opaque, Sorted, Compose,
                           Lock, Fill, Unlock, Limits, DepthSort, DepthDraw, Count };
    // Diagnostic only. Keep callback RVAs in the current draw, never live
    // tasks or vtables. Repeated draws of one tick have distinct ordinals.
    class Depth_Owners {
        struct Entry { std::uintptr_t rva; unsigned long long calls; long long ns; };
        static constexpr unsigned capacity=64;
        Entry entries[capacity]{};
        unsigned long long calls=0, missed=0;
        std::uintptr_t base=reinterpret_cast<std::uintptr_t>(GetModuleHandleW(nullptr));
        unsigned size=0;
        Entry* Record(const void* callback) noexcept {
            ++calls;
            const auto rva=reinterpret_cast<std::uintptr_t>(callback)-base;
            if (rva<size) {
                const auto hash=unsigned((rva>>4)^(rva>>13));
                for (unsigned i=0;i<capacity;++i) {
                    auto& item=entries[(hash+i)%capacity];
                    if (!item.calls || item.rva==rva) {
                        item.rva=rva;
                        ++item.calls;
                        return &item;
                    }
                }
            }
            // Count every unattributed call, even after the table fills.
            ++missed;
            return nullptr;
        }
    public:
        Depth_Owners() noexcept {
            if (base) {
                const auto* dos=reinterpret_cast<const IMAGE_DOS_HEADER*>(base);
                const auto* nt=reinterpret_cast<const IMAGE_NT_HEADERS*>(base+dos->e_lfanew);
                size=nt->OptionalHeader.SizeOfImage;
            }
        }
        class Span {
            Entry* entry;
            Clock::time_point start;
        public:
            Span(Depth_Owners& owners,const void* callback) noexcept : entry(owners.Record(callback)) {
                if (entry) start=Clock::now();
            }
            Span(const Span&)=delete;
            ~Span() {
                if (entry) entry->ns+=std::chrono::duration_cast<std::chrono::nanoseconds>(Clock::now()-start).count();
            }
        };
        void Report(unsigned sync) const noexcept {
            static thread_local unsigned long long sequence=0;
            const auto draw=++sequence;
            for (const auto& item:entries) {
                if (!item.calls) continue;
                std::fprintf(stderr,"Fork depth owner sync=%u draw=%llu rva=%llx calls=%llu ns=%lld\n",
                             sync,draw,static_cast<unsigned long long>(item.rva),item.calls,item.ns);
            }
            std::fprintf(stderr,"Fork depth owners sync=%u draw=%llu calls=%llu missed=%llu\n",
                         sync,draw,calls,missed);
        }
    };
private:
    std::optional<Depth_Owners> owners;
    struct Total { long long ns=0; unsigned calls=0; };
    inline static thread_local Draw_Profile* current=nullptr;
    Draw_Profile* previous=current;
    unsigned sync, hierarchy=0, projected=0;
    Total totals[Count]{};
    unsigned long long primitive_bytes=0, listeners=0, batches=0;
public:
    explicit Draw_Profile(unsigned frame) : sync(frame) {
        static const bool enabled=development::Background() &&
            development::Environment("EAW_FORK_WORK_PROFILE")=="1";
        if (enabled) {
            static const bool callbacks=development::Environment("EAW_FORK_BEHAVIORS")=="1";
            if (callbacks) owners.emplace();
        }
        current=enabled ? this : nullptr;
    }
    Draw_Profile(const Draw_Profile&)=delete;
    static void Project(bool pd) noexcept {
        if (current) ++(pd ? current->projected : current->hierarchy);
    }
    // Requested bytes in completed locks. The callback may fill fewer,
    // and the consumer can adopt some of the storage without copying.
    static void Batch(unsigned long long count,int narrow,int wide,int indices) noexcept {
        if (!current) return;
        ++current->batches;
        current->listeners+=count;
        if (narrow>0) current->primitive_bytes+=24ull*narrow;
        if (wide>0) current->primitive_bytes+=36ull*wide;
        if (indices>0) current->primitive_bytes+=2ull*indices;
    }
    class Span {
        Draw_Profile* profile=current;
        Kind kind;
        Clock::time_point start;
    public:
        Depth_Owners* Owners() const noexcept { return profile && profile->owners ? &*profile->owners : nullptr; }
        explicit Span(Kind k) noexcept : kind(k) { if (profile) start=Clock::now(); }
        Span(const Span&)=delete;
        ~Span() {
            if (!profile) return;
            auto& item=profile->totals[kind];
            item.ns+=std::chrono::duration_cast<std::chrono::nanoseconds>(Clock::now()-start).count();
            ++item.calls;
        }
    };
    ~Draw_Profile() {
        if (current==this) {
            if (owners) owners->Report(sync);
            char line[1536];
            auto n=std::snprintf(line,sizeof line,"Fork draw work sync=%u hierarchy=%u projected=%u",sync,hierarchy,projected);
            constexpr const char* names[]={"mode","scene","collect","shadow","geometry","opaque","sorted","compose",
                                           "lock","fill","unlock","limits","depth_sort","depth_draw"};
            static_assert(sizeof names/sizeof *names==Count);
            for (unsigned i=0;i<Count && n>0 && n<sizeof line;++i) {
                const auto& total=totals[i];
                const auto count=std::snprintf(line+n,sizeof line-n," %s=%lld %s_calls=%u",
                    names[i],total.ns,names[i],total.calls);
                if (count<=0) { n=0; break; }
                n+=count;
            }
            if (n>0 && n<sizeof line)
                std::fprintf(stderr,"%s prim_batches=%llu prim_listeners=%llu prim_bytes=%llu\n",
                             line,batches,listeners,primitive_bytes);
        }
        current=previous;
    }
};

enum class Projection_Mode { Native, Packed, Verify };
inline Projection_Mode Projection_Choice() {
    static const auto choice=[] {
        const auto option=development::Background() ? development::Environment("EAW_FORK_PROJECTION") : "";
        return option=="verify" ? Projection_Mode::Verify :
               option=="packed" ? Projection_Mode::Packed : Projection_Mode::Native;
    }();
    return choice;
}

template<class Reference>
inline float Choose_Coverage(bool pd,const void* view,float x,float y,float z,float dx,float dy,float dz,
                             float scale,Reference reference) {
    Draw_Profile::Project(pd);
    const auto mode=Projection_Choice();
    if (mode==Projection_Mode::Native) return reference();
    const auto packed=Projected_Coverage(*static_cast<const Camera_Geometry*>(view),x,y,z,dx,dy,dz,scale,pd);
    if (mode==Projection_Mode::Verify) {
        if (std::bit_cast<unsigned>(packed)!=std::bit_cast<unsigned>(reference()))
            throw std::logic_error("Projected coverage mismatch");
        static thread_local unsigned long long checked=0;
        ++checked;
        if (!(checked&(checked-1))) std::fprintf(stderr,"Fork projection pd=%d verified=%llu\n",int(pd),checked);
    }
    return packed;
}
}
