// Link with src/game/anim/matrix_math.cpp. No graphics device is needed.
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include "game/render/rigid_register_map.hpp"
#include <cstdio>
#include <cstdlib>
#include <limits>

namespace {
namespace gfx=engine::graphics;
namespace mw=gfx::mesh_world;
using mw::Register_Map;
using mw::Snapshot;
using gfx::frames::Mesh;
void Check(bool ok,int line) {
    if (ok) return;
    std::fprintf(stderr,"Rigid register map failed at line %d\n",line);
    std::abort();
}
#define CHECK(x) Check((x),__LINE__)

// Packed order: world 0..2, eye 3, static 4, clip 5..8, light 9, static 10.
// Low ends at 3. High starts at c248, so c254 is the last upload.
using Upload=float[44];
void Encode(Upload& data,const Snapshot& pose,bool transpose) {
    const auto* rows=pose.sampled.row;
    const float x=rows[3],y=rows[7],z=rows[11];
    float world[16],wv[16],clip[16];
    engine::math::Matrix_Translation(world,x,y,z);
    engine::math::Matrix_Multiply(wv,world,pose.view);
    engine::math::Matrix_Multiply(clip,wv,pose.projection);
    if (transpose) engine::math::Matrix_Transpose(data+20,clip);
    else std::memcpy(data+20,clip,64);
    std::memcpy(data,rows,48);
    data[12]=13-x; data[13]=19-y; data[14]=31-z; data[15]=1;
    const float a=13-x,b=17-y,c=23-z;
    const float length=std::sqrt(((a*a+b*b)+c*c)+1);
    data[36]=a/length; data[37]=b/length; data[38]=c/length;
    if (pose.inputs.light_lanes==4) data[39]=1/length;
}

// Observe both the draw and the register state inherited by the next pass.
struct Device {
    const float* expected;
    HRESULT status;
    Upload values{};
    unsigned uploads=0,draws=0;
    HRESULT SetIndices(IDirect3DIndexBuffer9*) { std::abort(); }
    HRESULT SetStreamSource(UINT,IDirect3DVertexBuffer9*,UINT,UINT) { std::abort(); }
    HRESULT SetVertexDeclaration(IDirect3DVertexDeclaration9*) { return S_OK; }
    HRESULT SetVertexShaderConstantF(UINT first,const float* data,UINT count) {
        CHECK((first<4 && count<=4-first) || (first>=248 && first<255 && count<=255-first));
        const unsigned at=first<4 ? first : 4+first-248;
        std::memcpy(values+4*at,data,16*count);
        ++uploads;
        return S_OK;
    }
    HRESULT DrawIndexedPrimitive(D3DPRIMITIVETYPE,INT,UINT,UINT,UINT,UINT) {
        CHECK(!draws && uploads==2 && !std::memcmp(values,expected,sizeof values));
        ++draws;
        return status;
    }
};

void Mapped(const Snapshot& base,const Mesh& mesh,const Register_Map& map,
            const Upload& original,bool transpose) {
    // The template has already been materialized for a different object.
    // Inherit both static spans and the scalar sharing the light register.
    CHECK(!std::memcmp(mesh.constants,original,sizeof original));
    mw::Mapped_Draw draw{mesh,&base,map,{},.5f,true};
    draw.pair.id=(1ull<<63)|91;
    draw.pair.previous={{1,0,0,1,0,1,0,3,0,0,1,5}};
    draw.pair.current={{1,0,0,9,0,1,0,11,0,0,1,13}};
    Snapshot expected=base,built{};
    expected.sampled={{1,0,0,5,0,1,0,7,0,0,1,9}};
    Upload source,packed;
    std::memcpy(source,original,sizeof source);
    Encode(source,expected,transpose);
    std::memset(packed,0xcc,sizeof packed);
    CHECK(draw.Build(built,packed) && !std::memcmp(source,packed,sizeof packed));
    CHECK(built.endpoints.id==draw.pair.id && built.endpoints.previous==draw.pair.previous &&
          built.endpoints.current==draw.pair.current && built.sampled==expected.sampled);
    CHECK(built.alpha==draw.alpha && built.observe && built.result==base.result);
    CHECK(!built.output.payload && !built.output.registers);
    Device first{source,S_OK};
    CHECK(draw.Submit(&first)==S_OK && first.draws==1 && first.uploads==2);
    CHECK(base.result->mapped_draws==1 && base.result->source_draws==1 &&
          base.result->tick_worlds==1 && base.result->object_draws==1);

    // A later sample restores this command's source, even when the draw
    // fails. Restoring the first object's filled template would be wrong.
    Upload later;
    std::memcpy(later,original,sizeof later);
    expected.sampled={{1,0,0,7,0,1,0,9,0,0,1,11}};
    Encode(later,expected,transpose);
    for (HRESULT hr:{S_OK,E_FAIL}) {
        Device device{later,hr};
        gfx::frames::Tape::Result target{};
        gfx::frames::sample_result=&target;
        gfx::frames::sample_alpha=.75f;
        CHECK(draw.Submit(&device)==hr);
        gfx::frames::sample_result=nullptr;
        gfx::frames::sample_alpha=-1.f;
        CHECK(device.draws==1 && device.uploads==6 && !std::memcmp(device.values,source,sizeof source));
        CHECK(!target.world_rejected && target.retimed_worlds==unsigned(SUCCEEDED(hr)));
        CHECK(target.mapped_samples==target.retimed_worlds && target.mapped_retimed==target.retimed_worlds);
    }
    Device untouched{source,S_OK};
    draw.alpha=1;
    CHECK(!draw.Build(built,packed) && draw.Submit(&untouched)==D3DERR_INVALIDCALL);
    draw.alpha=.5f;
    draw.map={};
    CHECK(!draw.Build(built,packed) && draw.Submit(&untouched)==D3DERR_INVALIDCALL);
    CHECK(!untouched.uploads && !untouched.draws && base.result->mapped_draws==1 &&
          base.result->world_draws==1 && !std::memcmp(mesh.constants,original,sizeof original));
}

void Cases(unsigned lanes,bool transpose) {
    Snapshot pose{};
    pose.endpoints.id=5;
    pose.endpoints.previous={{1,0,0,2,0,1,0,4,0,0,1,6}};
    pose.endpoints.current={{1,0,0,6,0,1,0,8,0,0,1,10}};
    pose.alpha=.25f;
    CHECK(pose.endpoints.Interpolate(pose.alpha,pose.sampled));
    pose.semantics=mw::World|mw::Clip|mw::Eye|mw::Light;
    pose.inputs={{13,19,31,1},{13,17,23,1},lanes};
    engine::math::Matrix_Translation(pose.view,-8,3,6);
    engine::math::Matrix_Perspective_Fov_RH(pose.projection,1.1f,1.65f,1,1000);
    Upload expected,storage;
    for (unsigned i=0;i<44;++i) expected[i]=100.f+float(i);
    Encode(expected,pose,transpose);
    std::memcpy(storage,expected,sizeof storage);
    Mesh mesh{};
    mesh.constants=storage;
    mesh.low=4; mesh.high_first=248; mesh.high_count=7;
    gfx::frames::Tape tape;
    pose.result=&tape.result;
    tape.offer=true;
    tape.controls=_mm_getcsr();
    mw::Capture capture(&mesh,pose.endpoints,&pose.sampled,pose.alpha);
    capture.semantics=pose.semantics;
    capture.inputs=pose.inputs;
    capture.grouped=true;
    pose.Compile_Source(tape,mesh,capture,storage);
    CHECK(tape.result.object_outputs==1 && pose.output.registers==storage+20);
    CHECK(pose.output.transpose==transpose);
    Register_Map map,other;
    CHECK(!map.Dynamic(0,0) && !map.Expand(pose,storage));
    CHECK(Register_Map::Read(pose,mesh,map));
    CHECK(Register_Map::Read(pose,mesh,other) && other==map);
    for (unsigned reg=0;reg<=256;++reg) for (unsigned lane=0;lane<=4;++lane) {
        const bool dynamic=lane<4 && (reg<4 || (reg>=249 && reg<=252) ||
                                       (reg==253 && lane<lanes));
        CHECK(map.Dynamic(reg,lane)==dynamic);
    }
    CHECK(!map.Dynamic(~0u,0));
    Upload packed;
    std::memcpy(packed,storage,sizeof packed);
    CHECK(map.Expand(pose,packed) && !std::memcmp(packed,expected,sizeof packed));
    CHECK(pose.Materialize() && !std::memcmp(packed,storage,sizeof packed));
    Mapped(pose,mesh,map,expected,transpose);

    // A later pass has different pose data and inherited scalar values.
    // Discard every original placement pointer before expanding it.
    Snapshot later=pose;
    later.output={};
    later.endpoints={};
    later.sampled={{1,0,0,5,0,1,0,7,0,0,1,9}};
    for (unsigned i=0;i<44;++i) packed[i]=expected[i]=-200.f-float(i);
    expected[39]=packed[39]=-0.f;
    Encode(expected,later,transpose);
    CHECK(map.Expand(later,packed) && !std::memcmp(packed,expected,sizeof packed));
    CHECK(!map.Expand(later,nullptr));
    auto reject_values=[&](Snapshot bad) {
        CHECK(!map.Expand(bad,packed));
        CHECK(!std::memcmp(packed,expected,sizeof packed));
    };
    auto bad=later;
    bad.semantics|=mw::World_View; reject_values(bad);
    bad=later; bad.inputs.light_lanes=7-lanes; reject_values(bad);
    bad=later; bad.sampled.row[0]=0; reject_values(bad);
    bad=later; bad.inputs.eye[0]=std::numeric_limits<float>::infinity(); reject_values(bad);
    bad=later; bad.inputs.light[3]=std::numeric_limits<float>::quiet_NaN(); reject_values(bad);
    bad=later; bad.view[2]=std::numeric_limits<float>::quiet_NaN(); reject_values(bad);
    bad=later; bad.projection[0]=std::numeric_limits<float>::max(); reject_values(bad);

    auto reject_map=[&](const Snapshot& candidate,const Mesh& layout) {
        Register_Map unchanged=map;
        CHECK(!Register_Map::Read(candidate,layout,unchanged) && unchanged==map);
    };
    bad=pose; bad.output.registers=nullptr; reject_map(bad,mesh);
    bad=pose; bad.output.payload=packed; reject_map(bad,mesh);
    bad=pose; bad.output.matrix=1; reject_map(bad,mesh);
    bad=pose; bad.output.registers=storage+21; reject_map(bad,mesh);
    bad=pose; bad.output.registers=storage+32; reject_map(bad,mesh);
    bad=pose; bad.output.registers=storage+44; reject_map(bad,mesh);
    bad=pose; bad.output.light=255; reject_map(bad,mesh);
    bad=pose; bad.output.eye=9; reject_map(bad,mesh);
    bad=pose; bad.output.eye=6; reject_map(bad,mesh);
    bad=pose; bad.output.world=1; reject_map(bad,mesh);
    bad=pose; bad.inputs.light_lanes=2; reject_map(bad,mesh);
    bad=pose; bad.semantics^=mw::Eye; reject_map(bad,mesh);
    bad=pose; bad.semantics|=mw::Fixed_Pose; reject_map(bad,mesh);
    auto layout=mesh;
    layout.low=2; layout.high_first=2; layout.high_count=9; reject_map(pose,layout);
    layout.low=6; layout.high_first=6; layout.high_count=5; reject_map(pose,layout);
    layout=mesh; layout.high_first=3; reject_map(pose,layout);
    layout=mesh; layout.high_first=249; reject_map(pose,layout);
    layout=mesh; layout.high_count=~0u; reject_map(pose,layout);
    layout=mesh; layout.low=~0u; reject_map(pose,layout);
    layout=mesh; layout.high_first=100;
    CHECK(Register_Map::Read(pose,layout,other) && !(other==map));
    CHECK(other.Dynamic(101,3) && !other.Dynamic(249,3));
    layout.low=11; layout.high_count=0;
    CHECK(Register_Map::Read(pose,layout,other) && other.Dynamic(9,0) && !other.Dynamic(253,0));
    bad=pose; bad.output.transpose=!transpose;
    CHECK(Register_Map::Read(bad,mesh,other) && !(other==map));
    bad=pose; bad.inputs.light_lanes=7-lanes;
    CHECK(Register_Map::Read(bad,mesh,other) && !(other==map));
}
}

int main() {
    for (unsigned lanes:{3u,4u}) for (bool transpose:{false,true}) Cases(lanes,transpose);
    std::puts("Rigid register placement, split uploads, mapped draws, retiming, restoration and rejection passed");
}
