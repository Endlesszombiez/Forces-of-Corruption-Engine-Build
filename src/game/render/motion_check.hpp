#pragma once
#include "laser_snapshot.hpp"
#include <cstdint>
#include <utility>

namespace engine::graphics::motion_check {
// Diagnostic only. A match is evidence near a projected rigid mesh origin,
// not proof that the indicated mesh alone caused those pixels to change.
struct Point {
    std::uint64_t id,epoch,view;
    float xyz[3],u,v;
    bool Project(const lasers::View& camera) noexcept {
        if (!camera.perspective) return false;
        const float depth=-lasers::View::Row(camera.inverse+8,xyz);
        if (!(depth>=camera.near_z && depth<=camera.far_z && depth>0)) return false;
        float screen[2];
        camera.Project(xyz,screen);
        u=.5f+.5f*screen[0];
        v=.5f-.5f*screen[1];
        return u>=.25f && u<.75f && v>=.25f && v<.625f;
    }
};
struct Observations {
    unsigned tracked=0, moved=0, nearby=0, lost=0;
    std::uint64_t witness=0;
    long long at=0;
};
class History {
    struct Entry { Point point; unsigned frame; float du,dv; long long inside; };
    static constexpr unsigned size=8192;
    Entry sets[2][size]{};
    unsigned front=0, current=0, previous=0, lost=0;
public:
    void Begin(unsigned frame) noexcept {
        if (frame<=current) {
            previous=0;
            for (auto& set:sets) for (auto& item:set) item.frame=0;
        }
        current=frame;
        lost=0;
    }
    // Before readback, discard predictions from earlier layers of a
    // dependent display. Keep the preceding successful display untouched.
    void Receipts_Only() noexcept {
        for (auto& item:sets[front]) item.frame=0;
        lost=0;
    }
    void Draw(Point point,const lasers::View& camera,long long inside=0) noexcept {
        if (!point.id || !point.view || !point.Project(camera)) return;
        const unsigned slot=unsigned(point.id)&(size-1);
        auto& target=sets[front][slot];
        if (target.frame==current) {
            if (target.point.id!=point.id || target.point.view!=point.view) ++lost;
            else if (inside && !target.inside && target.point.epoch==point.epoch &&
                     !std::memcmp(target.point.xyz,point.xyz,sizeof point.xyz)) target.inside=inside;
            return;
        }
        target={point,current,0,0,inside};
        const auto& old=sets[1-front][slot];
        if (!previous || current-previous!=1 || old.frame!=previous ||
            old.point.id!=point.id || old.point.epoch!=point.epoch || old.point.view!=point.view) return;
        auto last=old.point;
        if (!last.Project(camera)) return;
        // Project both world positions through today's camera to remove
        // camera-only displacement. Also require motion between actual views.
        target.du=point.u-last.u;
        target.dv=point.v-last.v;
    }
    template<class Changed>
    Observations Compare(unsigned width,unsigned height,Changed changed) const noexcept {
        Observations result{};
        result.lost=lost;
        for (unsigned i=0;i<size;++i) {
            const auto& item=sets[front][i];
            if (item.frame!=current) continue;
            ++result.tracked;
            auto moved=[=](float du,float dv) {
                const float x=du*width,y=dv*height;
                return x*x+y*y>=.25f;
            };
            const auto& p=item.point;
            const auto& old=sets[1-front][i].point;
            if (!moved(item.du,item.dv) || !moved(p.u-old.u,p.v-old.v)) continue;
            ++result.moved;
            const int x=int(p.u*width),y=int(p.v*height);
            unsigned hits=0;
            for (int j=y-8;j<=y+8 && hits<4;++j)
                for (int k=x-8;k<=x+8 && hits<4;++k)
                    if (changed(k,j)) ++hits;
            result.nearby+=hits>=4;
            if (hits>=4 && item.inside && !result.at) {
                result.at=item.inside;
                result.witness=p.id;
            }
        }
        return result;
    }
    void Commit() noexcept {
        previous=current;
        front=1-front;
    }
};
inline thread_local History* active=nullptr;
}
