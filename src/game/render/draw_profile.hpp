#pragma once

#include "game/application/development_session.hpp"
#include "projected_coverage.hpp"
#include <bit>
#include <chrono>
#include <cstdio>
#include <stdexcept>

namespace engine::graphics {
// Only the ACQ active mode owns this profile. Scene and phase timings
// include their children. All device access stays on the calling thread.
class Draw_Profile {
    using Clock=std::chrono::steady_clock;
public:
    enum Kind : unsigned { Mode, Scene, Collect, Shadow, Geometry, Opaque, Sorted, Compose,
                           Lock, Fill, Unlock, Limits, DepthSort, DepthDraw, Count };
private:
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
