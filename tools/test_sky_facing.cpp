// Standalone C++20. Fixtures have the native transform offset and no
// callable hierarchy, mesh, clip or renderer methods.
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include "game/render/sky_links.hpp"
#include <array>
#include <cstdlib>
#include <limits>

namespace {
using namespace engine::graphics;
namespace tt=tick_transforms;

void Check(bool pass,int line) {
    if (pass) return;
    std::fprintf(stderr,"Sky facing test failed at line %d\n",line);
    std::abort();
}
#define CHECK(expr) Check(bool(expr),__LINE__)

struct Matrix { float Row[3][4]; };
constexpr Matrix unit{{{1,0,0,0},{0,1,0,0},{0,0,1,0}}};

void Equations() {
    // The unmodified basis has a third column of length five. Looking
    // along +Z with +Y up gives columns +X,+Z,+Y in this convention.
    Matrix base{{{0,0,3,70},{0,0,4,80},{0,0,0,90}}};
    Matrix parent{{{1,0,0,10},{0,1,0,20},{0,0,1,30}}};
    const float view[12]={1,0,0,10,0,1,0,20,0,0,1,32};
    sky_facing::Recipe r{};
    r.kind=6;
    r.offset=2;
    r.Base(base.Row[0],parent.Row[0]);
    std::memcpy(r.view,view,sizeof view);
    r.light[0]=3;
    r.light[2]=4;
    float actual[12]{};
    const auto check=[&](float x,float y,float z) {
        const float expected[12]={5,0,0,x,0,0,5,y,0,5,0,z};
        CHECK(r.Expand(actual));
        for (unsigned i=0;i<12;++i) CHECK(std::fabs(actual[i]-expected[i])<1e-5f);
    };
    // Remove the light component parallel to the line of sight. The
    // projected unit light translates by (3/5)*5*2 along +X.
    check(16,20,30);
    r.light[0]=0;
    check(10,20,30);
    r.kind=7;
    r.offset=3;
    r.Base(base.Row[0],parent.Row[0]);
    CHECK(!r.origin[0] && !r.origin[1] && !r.origin[2]);
    r.light[2]=-2;
    base=parent={};
    check(10,20,26);
    r.view[3]+=40;
    check(50,20,26);
    for (unsigned invalid:{0u,1u,5u,8u,15u}) {
        r.kind=invalid;
        CHECK(!r.Expand(actual));
    }
    r.kind=7;
    r.offset=std::numeric_limits<float>::infinity();
    CHECK(!r.Expand(actual));
    r.offset=1;
    r.axis[1]=std::numeric_limits<float>::quiet_NaN();
    CHECK(!r.Expand(actual));

    // A repeat starts with the previously computed axis. Find a camera
    // direction whose normalization changed its low bits on this CPU.
    bool repeated=false;
    for (unsigned i=1;i<=64 && !repeated;++i) {
        r={};
        r.kind=6;
        r.axis[2]=1;
        r.view[5]=1;
        r.view[3]=float(i);
        r.view[7]=5;
        r.view[11]=11;
        CHECK(r.Expand(actual));
        sky_facing::Continuation history;
        CHECK(history.Resolve(r,actual)==sky_facing::Continuation::Original);
        auto next=r;
        next.view[3]+=3;
        auto reference=next;
        for (unsigned j=0;j<3;++j) reference.axis[j]=actual[j*4+2];
        CHECK(reference.Expand(actual));
        const auto match=history.Resolve(next,actual);
        CHECK(match!=sky_facing::Continuation::Different);
        repeated=match==sky_facing::Continuation::Repeated;
        actual[11]+=4;
        CHECK(history.Resolve(next,actual)==sky_facing::Continuation::Different);
    }
    CHECK(repeated);
}

template<class T> struct Array { T *First,*Last,*End; };
template<class T,std::size_t N> Array<T> View(T (&a)[N]) { return {a,a+N,a+N}; }
struct Rig {
    Array<unsigned short> Parents;
    Array<float> Lengths;
    unsigned Animated=1;
};
struct SkeletonStub {
    Rig* Constants;
    Array<unsigned char> Flags;
    Array<Matrix> Matrices[1];
    int Count=3;
    void* Animation=nullptr;
};
struct Mesh {
    void** Table;
    const void* Parent;
    unsigned char Flags[3]{};
    std::byte pad[0x25]{};
    float Transform[12]{};
};
struct Link { int Bone; Mesh* Object; };
struct Model {
    std::byte pad[0x35]{};
    unsigned char Flags[3]{};
    float Transform[12]{};
    SkeletonStub* Skeleton=nullptr;
    Array<Link> Children{};
    unsigned Mode=0;
    void *ClipA=nullptr,*ClipB=nullptr;
    float FrameA=.25f;
};
static_assert(offsetof(Mesh,Transform)==0x38 && offsetof(Model,Transform)==0x38);
struct Fixture {
    void* table[1]{};
    unsigned short parents[3]{0,0,1};
    float offsets[3]{0,0,4};
    unsigned char flags[3]{5,5,0x35};
    Matrix rows[3]{unit,unit,unit};
    Rig rig{View(parents),View(offsets)};
    SkeletonStub skeleton{&rig,View(flags),{View(rows)}};
    Model model{};
    Mesh child{table,&model};
    Link links[1]{{2,&child}};
    std::byte scene[128]{};
    int mode=0,clip=0;
    Fixture() {
        collision_children::mesh_table.store(table);
        rows[1].Row[0][3]=12;
        rows[2].Row[2][2]=3;
        std::memcpy(model.Transform,rows,sizeof model.Transform);
        model.Skeleton=&skeleton;
        model.Children=View(links);
    }
    ~Fixture() {
        tt::Drain();
        collision_children::mesh_table.store(nullptr);
    }
};

void Invalid() {
    Fixture f;
    tt::Sky_Bones::Entry e{};
    auto valid=[&] { return sky_links::Describe(f.model,0,42,e); };
    CHECK(valid());
    CHECK(!sky_links::Describe(f.model,1,42,e) && !sky_links::Describe(f.model,0,0,e));
    for (unsigned i=0;i<256;++i) {
        f.flags[2]=static_cast<unsigned char>(i);
        CHECK(valid()==((i&~5u)==0x30 || (i&~5u)==0x38));
    }
    f.flags[2]=0x35;
    f.flags[1]=0x3d; CHECK(!valid()); f.flags[1]=5;
    f.parents[2]=2; CHECK(!valid()); f.parents[2]=1;
    f.child.Parent=nullptr; CHECK(!valid()); f.child.Parent=&f.model;
    f.child.Table=nullptr; CHECK(!valid()); f.child.Table=f.table;
    f.child.Flags[1]=8; CHECK(!valid()); f.child.Flags[1]=2; CHECK(!valid()); f.child.Flags[1]=0;
    f.model.Flags[1]=2; CHECK(!valid()); f.model.Flags[1]=0;
    f.links[0].Bone=-1; CHECK(!valid()); f.links[0].Bone=3; CHECK(!valid()); f.links[0].Bone=2;
    f.rig.Animated=0; CHECK(!valid()); f.rig.Animated=1;
    --f.rig.Lengths.Last; CHECK(!valid()); ++f.rig.Lengths.Last;
    --f.skeleton.Matrices[0].End; CHECK(!valid()); ++f.skeleton.Matrices[0].End;
    f.skeleton.Animation=&f.clip; CHECK(!valid()); f.skeleton.Animation=nullptr;
    f.model.Mode=1; CHECK(!valid()); f.model.ClipA=&f.clip; CHECK(valid());
    f.model.ClipB=&f.clip; CHECK(!valid()); f.model.ClipB=nullptr;
    f.model.Mode=2; CHECK(!valid()); f.model.Mode=1;
    f.offsets[2]=std::numeric_limits<float>::quiet_NaN(); CHECK(!valid());
}

void Publication() {
    Fixture f;
    auto& m=f.model;
    {
        tt::Tick tick(&f.mode,7,10,9,true);
        CHECK(tick.Begin_Sky(f.scene,motion::Scene_Birth(f.scene+0x38),2));
        const auto id=tick.Root(m.Transform,f.scene);
        CHECK(id);
        auto& page=tt::journal->facing;
        ++m.Transform[3];
        sky_links::Publish(m,id);
        CHECK(!page.count);
        --m.Transform[3];
        sky_links::Publish(m,id);
        CHECK(page.count==1 && !page.entries[0].dirty);
        const auto key=page.entries[0].key;
        f.rows[1].Row[0][3]=25;
        f.rows[2].Row[2][2]=7;
        page.Complete(id,{},f.rows,3);
        const auto* e=page.Find(key,0);
        CHECK(e && e->source.axis[2]==3 && e->source.origin[0]==12 && e->source.offset==4);
        CHECK(!page.Find(key,1));
        CHECK(tick.Publish(&f.mode,7,10,10));
        tt::Render render(&f.mode,7,10);
        tt::Binding bind(&f.mode,&m,f.scene,&f.child,2,0);
        CHECK(bind.Facing()==e);
        {
            tt::Binding nested(&f.mode,&m,f.scene,&f.child,2,1);
            CHECK(!bind.Facing() && !nested.Facing());
        }
        CHECK(bind.Facing()==e);
        ++m.Transform[3]; CHECK(!bind.Facing()); --m.Transform[3];
        motion::Invalidate(f.child.Transform);
        tt::Binding recycled(&f.mode,&m,f.scene,&f.child,2,0);
        CHECK(!recycled.Facing());
    }
    {
        tt::Tick tick(&f.mode,7,11,10,true);
        auto& page=tt::journal->facing;
        CHECK(!page.count && tick.Begin_Sky(f.scene,motion::Scene_Birth(f.scene+0x38),2));
        const auto id=tick.Root(m.Transform,f.scene);
        m.Mode=1;
        m.ClipA=&f.clip;
        m.Flags[0]=0x20;
        sky_links::Publish(m,id);
        CHECK(page.count==1 && page.entries[0].dirty);
        const auto key=page.entries[0].key;
        const tt::Playback clip{tt::Token(reinterpret_cast<std::uintptr_t>(&f.clip)),
            engine::animation::Pose_Session::Generation(),std::bit_cast<unsigned>(m.FrameA)};
        CHECK(!page.Find(key,0) && page.entries[0].playback==clip);
        for (auto field:{&tt::Playback::clip,&tt::Playback::generation}) {
            auto other=clip;
            ++(other.*field);
            page.Complete(id,other,f.rows,3);
            CHECK(!page.Find(key,0));
        }
        auto later=clip;
        ++later.frame;
        page.Complete(id,later,f.rows,3);
        page.Complete(id+1,clip,f.rows,3);
        page.Complete(id,clip,f.rows,2);
        CHECK(!page.Find(key,0));
        page.Complete(id,clip,f.rows,3);
        const auto* entry=page.Find(key,0);
        CHECK(entry && entry->source.axis[2]==7 && entry->source.origin[0]==25);
        auto wrong=key;
        ++wrong.parent_birth;
        CHECK(!page.Find(wrong,0));
        wrong=key;
        --wrong.bone;
        CHECK(!page.Find(wrong,0));
        for (unsigned i=0;i<tt::Sky_Bones::limit+4;++i) sky_links::Publish(m,id+i+1);
        CHECK(page.count==tt::Sky_Bones::limit && page.overflow==5 && page.Find(key,0)==entry);
        CHECK(tick.Publish(&f.mode,7,11,11));
    }
    tt::Reset();
    CHECK(!tt::journal && !tt::directory);
}
}

int main() {
    Equations();
    Invalid();
    Publication();
    std::puts("Verified sky facing, binding lifetime and clip provenance");
}
