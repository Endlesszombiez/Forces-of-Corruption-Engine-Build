#include "game/simulation/projectile_grid.hpp"
#include "game/render/segment_box.hpp"
#include <bit>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <limits>
#include <random>

using engine::graphics::Segment_Box_Test;
using engine::simulation::Projectile_Grid;

struct Entry {
    unsigned slot;
    float bounds[6];
};

int main() {
    Projectile_Grid grid;
    Entry rows[96]{};
    unsigned count=0;
    unsigned long long tested=0,hits=0;
    auto add=[&](Entry entry) {
        rows[count++]=entry;
        grid.Add(entry.slot,entry.bounds);
    };
    auto check=[&](const float* ray) {
        const auto mask=grid.Mask(ray);
        const Segment_Box_Test test(ray);
        for (unsigned i=0;i<count;++i) {
            ++tested;
            const auto& row=rows[i];
            if (!test.Intersects(row.bounds)) continue;
            ++hits;
            if (mask&(std::uint32_t{1}<<row.slot)) continue;
            const auto* b=row.bounds;
            std::fprintf(stderr,"Miss at %llu slot %u mask %08x box (%a %a %a +/- %a %a %a) ray (%a %a %a + %a %a %a)\n",
                tested,row.slot,unsigned(mask),b[0],b[1],b[2],b[3],b[4],b[5],ray[0],ray[1],ray[2],ray[6],ray[7],ray[8]);
            return false;
        }
        return true;
    };
    const float origin[9]{};
    auto reset=[&] {
        grid.Clear();
        count=0;
        return grid.Mask(origin)==0;
    };
    if (grid.Mask(origin)) return 1;
    for (unsigned slot=0;slot<32;++slot) add({slot,{}});
    if (!check(origin) || !reset()) return 1;

    // Square edges, corners, signed zero, adjacent floats and crossings in both directions.
    constexpr auto inf=std::numeric_limits<float>::infinity();
    constexpr auto nan=std::numeric_limits<float>::quiet_NaN();
    for (float x:{-4096.f,-1024.f,-256.f,-64.f,-1.f,0.f,1.f,64.f,256.f,1024.f,4096.f}) {
        for (float y:{std::nextafter(x,-inf),x,std::nextafter(x,inf)}) {
            add({31,{x,y,0,0,0,0}});
            add({17,{x-4,y+4,0,4,4,0}});
            add({0,{x+4,y-4,0,4,4,0}});
            for (float d:{-48.f,-0.f,48.f}) {
                const float point[]={x,y,0,0,0,0,d,-d,0};
                const float cross[]={x-d,y+d,0,0,0,0,2*d,-2*d,0};
                const float end[]={x-d,y,0,0,0,0,std::nextafter(d,d<0 ? -inf : inf),0,0};
                if (!check(point) || !check(cross) || !check(end)) return 1;
            }
            if (!reset()) return 1;
        }
    }

    // Distinct slots at wrapped locations must coexist, even after a move
    // across the origin. A large extent must cover hits far from its center.
    add({31,{-1,-1,0,1,1,1}});
    add({0,{16383,16383,0,1,1,1}});
    add({31,{8192,8192,0,1,1,1}});
    add({13,{0,0,0,4096,4096,1}});
    for (float p:{-1.f,16383.f,8192.f,-4096.f,4096.f}) {
        const float ray[]={p,p,0,0,0,0,0,0,0};
        if (!check(ray)) return 1;
    }
    if (!reset()) return 1;

    // Malformed boxes and rays are allowed extra candidates. Keep valid rows in
    // the same batch so a nonfinite ray still has to preserve ordinary hits.
    for (float v:{nan,inf,-inf,1.e35f,-1.e35f,-8.f,std::numeric_limits<float>::denorm_min()}) {
        for (unsigned axis=0;axis<3;++axis) {
            Entry center{31,{0,0,0,2,2,2}},extent{16,{0,0,0,2,2,2}};
            center.bounds[axis]=extent.bounds[axis+3]=v;
            add(center);
            add(extent);
            add({1,{0,0,0,2,2,2}});
            float ray[9]{};
            ray[axis]=v;
            if (!check(origin) || !check(ray)) return 1;
            ray[axis]=-1024;
            ray[axis+6]=v;
            if (!check(ray) || !reset()) return 1;
        }
    }

    std::mt19937 random(729);
    auto coord=[&] { return (int(random()%200001)-100000)*.0625f; };
    auto bits=[&] { return std::bit_cast<float>(std::uint32_t(random())); };
    for (unsigned batch=0;batch<2048;++batch) {
        // Adding a moved slot must leave every prior position covered until Clear.
        for (unsigned move=0;move<3;++move) {
            for (unsigned slot=0;slot<32;++slot) {
                Entry row{slot,{}};
                for (unsigned j=0;j<6;++j)
                    row.bounds[j]=batch%13 ? (j<3 ? coord() : float(random()%513)*.125f) : bits();
                add(row);
            }
            for (unsigned i=0;i<count;++i) {
                const auto* b=rows[i].bounds;
                float ray[]={b[0],b[1],b[2],1,0,0,0,0,0};
                if (!check(ray)) return 1;
                for (unsigned j=0;j<3;++j) {
                    ray[j]=i%2 ? coord() : b[j]-b[j+3]-128.f;
                    ray[j+6]=i%7 ? (i%2 ? coord() : 256.f) : bits();
                }
                if (i%3==0) ray[6+i%2]=0.f;
                if (!check(ray)) return 1;
            }
        }
        if (!reset()) return 1;
    }

    // A mask returning all slots passes the coverage tests but saves no work.
    for (unsigned i=0;i<32;++i)
        add({i,{(int(i%8)-4)*311.f+31.f,(int(i/8)-2)*379.f+43.f,0,5,5,5}});
    unsigned rejected=0;
    for (unsigned i=0;i<count;++i) {
        const auto* b=rows[i].bounds;
        const float ray[]={b[0]-32,b[1],0,1,0,0,64,0,0};
        if (!check(ray)) return 1;
        rejected+=32-std::popcount(grid.Mask(ray));
    }
    std::printf("Checked %llu boxes, %llu hits, rejected %u of 1024 sparse candidates\n",tested,hits,rejected);
    return rejected<512 || !reset();
}
