// Standalone C++20 test. No device, game state or worker pool required.
#include "game/render/quad_snapshot.hpp"
#include "game/render/upload_sequence.hpp"
#include <array>
#include <cstdio>
#include <cstdlib>
#include <limits>

using namespace engine::graphics::effects;

namespace {
void Check(bool ok, int line) {
    if (ok) return;
    std::fprintf(stderr,"Quad snapshot check failed at line %d\n",line);
    std::abort();
}
#define CHECK(condition) Check((condition),__LINE__)
constexpr unsigned stride=sizeof(Quad);

Quad Moving() {
    return {0x100000000ULL,{{-8,4,10}},{{8,-4,14}},
            {{-2,-3,.25f},{-1,3,.5f},{2,4,-.25f},{3,-2,-.5f}},
            0x81fa03c7u,2.f/7.f,5.f/7.f,1.f/7.f};
}

// Reproduce Emit_Particle_Vertices_SP's direct vertex layout and UV order.
// Expected centers are supplied independently of Point::Blend.
void Legacy(void* dst,const Quad& q,Point center) {
    struct LegacyVertex { float xyz[3]; std::uint32_t color; float u,v; };
    LegacyVertex out[4];
    static_assert(sizeof(out)==96);
    for (unsigned j=0;j<4;++j) {
        for (unsigned k=0;k<3;++k) out[j].xyz[k]=center.xyz[k]+q.corners[j][k];
        out[j].color=q.color;
    }
    out[0].u=out[1].u=q.u;
    out[2].u=out[3].u=q.u+q.scale;
    out[0].v=out[3].v=q.v+q.scale;
    out[1].v=out[2].v=q.v;
    std::memcpy(dst,out,sizeof out);
}

void Sample(const Quad& q,float alpha,bool moved,Point expected) {
    std::array<std::byte,stride> result{},reference{};
    Legacy(reference.data(),q,expected);
    CHECK(q.Expand(alpha,result.data())==moved);
    CHECK(result==reference);
}

void Motion() {
    auto q=Moving();
    Sample(q,0,true,q.previous);
    Sample(q,.25f,true,{{-4,2,11}});
    Sample(q,.75f,true,{{4,-2,13}});
    Sample(q,1,false,q.current);
    Sample(q,-.25f,false,q.current);
    Sample(q,std::numeric_limits<float>::quiet_NaN(),false,q.current);
    q.identity=0;
    Sample(q,.5f,false,q.current);
    q=Moving();
    // On a camera cut or a history reset the producer leaves previous=current.
    q.previous=q.current;
    Sample(q,.5f,false,q.current);
    q.previous.xyz[0]-=64;
    Sample(q,.5f,true,{{-24,-4,14}});
    q.previous.xyz[1]+=1;
    Sample(q,.5f,false,q.current);
    q.previous.xyz[0]=std::numeric_limits<float>::quiet_NaN();
    Sample(q,.5f,false,q.current);
}

void Mixed_Upload() {
    constexpr unsigned prefix=3*24, gap=3*24, second=prefix+2*stride+gap;
    constexpr unsigned bytes=second+3*stride+24;
    std::array<std::byte,bytes> staging;
    for (unsigned i=0;i<bytes;++i) staging[i]=std::byte((i*31+19)&255u);
    auto expected=staging;
    Ranges ranges{};
    auto add=[&](unsigned offset,const Quad& q,float alpha,Id epoch,Point center) {
        CHECK(ranges.Add(offset,1,bytes,alpha,epoch));
        std::memcpy(staging.data()+offset,&q,stride);
        Legacy(expected.data()+offset,q,center);
    };
    auto q=Moving();
    add(prefix,q,.25f,7,{{-4,2,11}});
    q.color=0x03ab57ffu;
    q.identity=0;
    add(prefix+stride,q,.25f,7,q.current);
    CHECK(ranges.count==1 && ranges.runs[0].begin==prefix && ranges.runs[0].end==prefix+2*stride);
    q=Moving();
    add(second,q,.25f,7,{{-4,2,11}});
    add(second+stride,q,.75f,7,{{4,-2,13}});
    q.previous=q.current;
    add(second+2*stride,q,.75f,8,q.current);
    CHECK(ranges.count==4 && ranges.runs[3].epoch==8);

    // Simulate publication, followed by immediate reuse of the source mapping.
    const auto frozen=staging;
    const auto runs=ranges;
    staging.fill(std::byte{0xdd});
    ranges={};
    std::array<std::byte,bytes+2> result;
    result.fill(std::byte{0xcc});
    const auto stats=Expand(result.data()+1,frozen.data(),bytes,runs.View());
    CHECK(stats.quads==5 && stats.moved==3 && !stats.retimed);
    CHECK(std::memcmp(result.data()+1,expected.data(),bytes)==0);
    CHECK(result.front()==std::byte{0xcc} && result.back()==std::byte{0xcc});
    // Sample again after the owner's mapping was overwritten. Preserve gaps,
    // already-matching centers, history cuts and records without identities.
    Legacy(expected.data()+prefix,Moving(),{{4,-2,13}});
    Legacy(expected.data()+second,Moving(),{{4,-2,13}});
    const auto later=Expand(result.data()+1,frozen.data(),bytes,runs.View(),.75f);
    CHECK(later.quads==5 && later.moved==3 && later.retimed==2);
    CHECK(std::memcmp(result.data()+1,expected.data(),bytes)==0);
    CHECK(result.front()==std::byte{0xcc} && result.back()==std::byte{0xcc});
    const auto plain=Expand(result.data()+1,frozen.data(),bytes,{});
    CHECK(!plain.quads && !plain.moved);
    CHECK(std::memcmp(result.data()+1,frozen.data(),bytes)==0);
}

void Resample() {
    auto q=Moving();
    Ranges r{};
    CHECK(r.Add(0,1,stride,.25f,1));
    std::array<std::byte,stride> output{},reference{};
    auto sample=[&](float alpha,Point expected,unsigned retimed) {
        const auto stats=Expand(output.data(),&q,stride,r.View(),alpha);
        Legacy(reference.data(),q,expected);
        CHECK(output==reference && stats.retimed==retimed);
    };
    sample(-1,{{-4,2,11}},0);
    sample(.25f,{{-4,2,11}},0);
    sample(std::numeric_limits<float>::quiet_NaN(),{{-4,2,11}},0);
    sample(1.25f,{{-4,2,11}},0);
    sample(1,q.current,1);
    sample(0,q.previous,1);
    r.runs[0].alpha=-1;
    sample(.5f,q.current,0);
    r.runs[0].alpha=.25f;
    q.previous.xyz[0]=-1000;
    sample(.75f,q.current,0);
    q.previous.xyz[0]=std::numeric_limits<float>::quiet_NaN();
    sample(.75f,q.current,0);
    q.previous={{16777216.f,0,0}};
    q.current={{16777218.f,0,0}};
    sample(.375f,q.previous,0); // distinct fractions round to one center

    r.Reset();
    Style style{};
    style.columns=1;
    CHECK(r.Add(0,1,stride,.25f,1,&style));
    Billboard billboard{};
    billboard.identity=1;
    billboard.previous=Moving().previous;
    billboard.current=Moving().current;
    const auto stats=Expand(output.data(),&billboard,stride,r.View(),.75f);
    CHECK(stats.billboards==1 && stats.retimed==1 && stats.moved==1);
    Legacy(reference.data(),billboard.Sample(style),{{4,-2,13}});
    CHECK(output==reference);
}

void Uploads() {
    using Sequence=engine::graphics::frames::Upload_Sequence;
    using Action=Sequence::Action;
    Sequence sequence;
    int vb=0,ib=0;
    CHECK(sequence.Commit(1,&vb,0,96,false)==Action::Reject);
    CHECK(sequence.Commit(1,&vb,96,96,true)==Action::Reject);
    CHECK(sequence.Commit(2,&vb,0,96,true)==Action::Discard);
    CHECK(sequence.Commit(2,&ib,0,12,true)==Action::Discard);
    CHECK(sequence.Commit(2,&vb,96,96,false)==Action::Append);
    CHECK(sequence.Commit(2,&ib,24,12,false)==Action::Append);
    CHECK(sequence.Commit(2,&vb,191,96,false)==Action::Reject);
    CHECK(sequence.Commit(2,&ib,0,12,false)==Action::Reject);
    CHECK(sequence.Commit(2,&ib,0,12,true)==Action::Discard);
    CHECK(sequence.Commit(2,&ib,12,12,false)==Action::Append);
    CHECK(sequence.Commit(2,&vb,~0u-1,2,false)==Action::Reject);
    CHECK(sequence.Commit(2,&vb,192,0,false)==Action::Reject);
    CHECK(sequence.Commit(3,&ib,24,12,false)==Action::Reject);
    sequence.Created(3,&vb);
    CHECK(sequence.Commit(3,&vb,0,96,false)==Action::Discard);
    CHECK(sequence.Commit(3,&vb,0,96,false)==Action::Reject);
    sequence.Created(3,&ib);
    CHECK(sequence.Commit(4,&ib,0,12,false)==Action::Reject);
    int buffers[Sequence::capacity+1]{};
    for (unsigned i=0;i<Sequence::capacity;++i)
        CHECK(sequence.Commit(5,buffers+i,0,12,true)==Action::Discard);
    CHECK(sequence.Commit(5,buffers+Sequence::capacity,0,12,true)==Action::Reject);
    CHECK(sequence.Commit(6,buffers+Sequence::capacity,0,12,true)==Action::Discard);
}

void Bounds() {
    Ranges r{};
    constexpr unsigned max=std::numeric_limits<unsigned>::max();
    CHECK(!r.Add(0,0,stride,.5f,1));
    CHECK(!r.Add(0,1,stride,.5f,0));
    CHECK(!r.Add(0,1,stride-1,.5f,1));
    CHECK(!r.Add(stride+1,1,stride,.5f,1));
    CHECK(!r.Add(max-1,1,max,.5f,1));
    CHECK(!r.Add(0,max,max,.5f,1));
    CHECK(!r.count);
    CHECK(r.Add(stride,2,3*stride,.5f,1));
    CHECK(!r.Add(0,1,3*stride,.5f,1));
    CHECK(!r.Add(3*stride-1,1,4*stride,.5f,1));
    CHECK(r.count==1 && r.runs[0].begin==stride && r.runs[0].end==3*stride);

    r={};
    constexpr unsigned bytes=(Ranges::limit+2)*stride;
    for (unsigned i=0;i<Ranges::limit;++i) CHECK(r.Add(i*stride,1,bytes,.5f,i+1));
    CHECK(r.count==Ranges::limit);
    CHECK(!r.Add(Ranges::limit*stride,1,bytes,.5f,Ranges::limit+1));
    // A full table still permits extension of its last compatible range.
    CHECK(r.Add(Ranges::limit*stride,2,bytes,.5f,Ranges::limit));
    CHECK(r.count==Ranges::limit && r.runs[r.count-1].end==bytes);
}
}

int main() {
    Motion();
    Mixed_Upload();
    Resample();
    Uploads();
    Bounds();
    std::puts("Quad snapshots passed motion, resampling, byte parity, frozen mapping and upload order checks");
}
