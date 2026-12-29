// Build with src/game/anim/matrix_math.cpp. No real device or game objects.
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include "game/render/mesh_world.hpp"
#include <cstdio>
#include <cstdlib>
#include <limits>

namespace {
namespace gfx=engine::graphics;
namespace mw=gfx::mesh_world;
using gfx::frames::Mesh;
using gfx::frames::Tape;
using gfx::rigid::Matrix;
void Check(bool ok,int line) {
    if (ok) return;
    std::fprintf(stderr,"Mesh pose check failed at line %d\n",line);
    std::abort();
}
#define CHECK(x) Check((x),__LINE__)

struct Device {
    const Mesh* mesh;
    bool rebuilt;
    unsigned calls=0;
    HRESULT status=S_OK;
    HRESULT SetIndices(IDirect3DIndexBuffer9*) { std::abort(); }
    HRESULT SetStreamSource(UINT,IDirect3DVertexBuffer9*,UINT,UINT) { std::abort(); }
    HRESULT SetVertexDeclaration(IDirect3DVertexDeclaration9*) { CHECK(!calls++); return S_OK; }
    HRESULT SetVertexShaderConstantF(UINT first,const float* data,UINT count) {
        const unsigned offset=first ? mesh->low : 0;
        CHECK(first==(calls==1 ? 0u : mesh->high_first));
        CHECK(count==(first ? mesh->high_count : mesh->low));
        CHECK((data!=mesh->constants+offset*4)==rebuilt);
        CHECK(!std::memcmp(data,mesh->constants+offset*4,16*count));
        ++calls;
        return S_OK;
    }
    HRESULT DrawIndexedPrimitive(D3DPRIMITIVETYPE,INT,UINT,UINT,UINT,UINT) {
        CHECK(calls++==3);
        return status;
    }
};

void Check_Draw(mw::Draw& draw,bool rebuilt,HRESULT hr=S_OK) {
    auto& stats=*draw.pose->result;
    stats={};
    Device device{&draw.mesh,rebuilt,0,hr};
    CHECK(draw.Submit(&device)==hr);
    CHECK(device.calls==4);
    CHECK(!stats.retimed_worlds);
    CHECK(stats.world_rejected==unsigned(!rebuilt));
    CHECK(stats.world_draws==unsigned(rebuilt && SUCCEEDED(hr)));
    CHECK(stats.tick_worlds==unsigned(rebuilt && SUCCEEDED(hr) && (draw.pose->endpoints.id>>63)));
}

void Cases() {
    Tape::Result result{};
    mw::Snapshot pose{};
    pose.result=&result;
    pose.endpoints.id=(1ull<<63)|3;
    pose.endpoints.previous={{1,0,0,2,0,1,0,4,0,0,1,6}};
    pose.endpoints.current={{1,0,0,6,0,1,0,8,0,0,1,10}};
    pose.sampled={{1,0,0,3,0,1,0,5,0,0,1,7}};
    pose.alpha=.25f;
    engine::math::Matrix_Translation(pose.view,-8,3,6);
    engine::math::Matrix_Perspective_Fov_RH(pose.projection,1.1f,1.65f,1,1000);
    float world[16],wv[16],clip[16],packed[4*12];
    engine::math::Matrix_Translation(world,3,5,7);
    engine::math::Matrix_Multiply(wv,world,pose.view);
    engine::math::Matrix_Multiply(clip,wv,pose.projection);
    mw::Draw draw{{},&pose};
    auto& mesh=draw.mesh;
    mesh.constants=packed;
    mesh.low=6;
    mesh.high_first=249;
    mesh.high_count=6;
    for (unsigned semantic : {mw::World,mw::World_View,mw::Clip}) {
        const auto* source=semantic==mw::World ? world : semantic==mw::World_View ? wv : clip;
        for (unsigned offset : {0u,2u,6u,8u}) {
            for (bool transpose : {false,true}) {
                for (auto& value:packed) value=21.f;
                if (transpose) engine::math::Matrix_Transpose(packed+4*offset,source);
                else std::memcpy(packed+4*offset,source,64);
                pose.semantics=semantic;
                Check_Draw(draw,true);
                Check_Draw(draw,true,D3DERR_DEVICELOST);
                pose.sampled.row[3]+=1;
                Check_Draw(draw,false);
                pose.sampled.row[3]-=1;
                packed[4*offset+1]+=5;
                Check_Draw(draw,false);
            }
        }
    }
    pose.semantics=mw::World;
    for (auto& value:packed) value=0;
    std::memcpy(packed+4*4,world,64); // straddles two separately uploaded spans
    Check_Draw(draw,false);
    std::memcpy(packed,world,64);
    std::memcpy(packed+6*4,world,64); // ambiguous register mapping
    Check_Draw(draw,false);
    pose.endpoints.id=42;
    pose.alpha=1;
    pose.sampled=pose.endpoints.current;
    engine::math::Matrix_Translation(packed,6,8,10);
    Check_Draw(draw,true);
    pose.alpha=std::numeric_limits<float>::infinity();
    Check_Draw(draw,false);
    pose.alpha=1;
    pose.semantics=0;
    Check_Draw(draw,false);
    pose.semantics=mw::World;
    packed[1]=-0.f; // numeric equality is insufficient
    Check_Draw(draw,false);
}

// Simulate the physical register file, including the gap between uploads.
// A following pass can inherit the original constants without rebinding.
struct Sample_Device {
    const Mesh& mesh;
    const float* expected;
    HRESULT draw_status,restore_status;
    float registers[256*4]{};
    unsigned uploads=0,draws=0;
    HRESULT SetIndices(IDirect3DIndexBuffer9*) { std::abort(); }
    HRESULT SetStreamSource(UINT,IDirect3DVertexBuffer9*,UINT,UINT) { std::abort(); }
    HRESULT SetVertexDeclaration(IDirect3DVertexDeclaration9*) { return S_OK; }
    HRESULT SetVertexShaderConstantF(UINT first,const float* data,UINT count) {
        CHECK(first+count<=256);
        CHECK(first+count<=mesh.low || (first>=mesh.high_first && first+count<=mesh.high_first+mesh.high_count));
        ++uploads;
        if (draws && uploads==3 && FAILED(restore_status)) return restore_status;
        std::memcpy(registers+4*first,data,16*count);
        return S_OK;
    }
    void Verify(const float* packed) const {
        CHECK(!std::memcmp(registers,packed,16*mesh.low));
        CHECK(!std::memcmp(registers+4*mesh.high_first,packed+4*mesh.low,16*mesh.high_count));
    }
    HRESULT DrawIndexedPrimitive(D3DPRIMITIVETYPE,INT,UINT,UINT,UINT,UINT) {
        CHECK(uploads==2 && !draws++);
        Verify(expected);
        return draw_status;
    }
};

void Retime_Cases() {
    Tape::Result source{};
    mw::Snapshot pose{};
    pose.result=&source;
    pose.endpoints.id=(1ull<<63)|3;
    pose.endpoints.previous={{1,0,0,2,0,1,0,4,0,0,1,6}};
    pose.endpoints.current={{1,0,0,6,0,1,0,8,0,0,1,10}};
    pose.sampled={{1,0,0,3,0,1,0,5,0,0,1,7}};
    pose.alpha=.25f;
    pose.semantics=mw::Supported;
    engine::math::Matrix_Translation(pose.view,-8,3,6);
    engine::math::Matrix_Perspective_Fov_RH(pose.projection,1.1f,1.65f,1,1000);
    float packed[48],later[48],endpoint[48];
    auto encode=[&](float* output,float x,float y,float z) {
        float wv[16];
        engine::math::Matrix_Translation(output,x,y,z);
        engine::math::Matrix_Multiply(wv,output,pose.view);
        engine::math::Matrix_Transpose(output+16,wv);
        engine::math::Matrix_Multiply(output+32,wv,pose.projection);
    };
    encode(packed,3,5,7);
    encode(later,5,7,9);
    encode(endpoint,6,8,10);
    mw::Draw draw{{},&pose};
    auto& mesh=draw.mesh;
    mesh.constants=packed;
    mesh.low=8;
    mesh.high_first=241;
    mesh.high_count=4;
    unsigned patches=3;
    auto run=[&](float fraction,const float* expected,HRESULT hr=S_OK,HRESULT restore=S_OK) {
        float original[48];
        std::memcpy(original,packed,sizeof original);
        Tape::Result target{};
        gfx::frames::sample_result=&target;
        gfx::frames::sample_alpha=fraction;
        Sample_Device device{mesh,expected,hr,restore};
        const auto result=draw.Submit(&device);
        gfx::frames::sample_alpha=-1;
        gfx::frames::sample_result=nullptr;
        CHECK(result==(FAILED(restore) ? restore : hr));
        CHECK(!std::memcmp(original,packed,sizeof original));
        CHECK(!source.world_draws && !source.retimed_worlds && !source.world_rejected);
        CHECK(!target.world_rejected && target.world_draws==unsigned(SUCCEEDED(result)));
        CHECK(target.tick_worlds==target.world_draws);
        CHECK(target.retimed_worlds==unsigned(expected!=packed && SUCCEEDED(result)));
        CHECK(device.draws==1 && device.uploads==(expected==packed ? 2u : 2u+patches));
        if (SUCCEEDED(restore)) device.Verify(original);
    };
    run(.75f,later);
    run(1,endpoint);
    run(.75f,later,E_FAIL);
    run(.75f,later,E_FAIL,D3DERR_DEVICELOST);
    run(.75f,later,S_OK,E_FAIL);
    for (float invalid : {.25f,.1f,1.1f,std::numeric_limits<float>::quiet_NaN()}) run(invalid,packed);
    pose.semantics|=mw::Fixed_Pose;
    run(.75f,packed);
    pose.semantics=mw::Supported;
    packed[32]+=1; // clip missing despite verified world and world-view
    run(.75f,packed);
    std::memcpy(packed+32,packed,64); // world duplicated across spans
    run(.75f,packed);
    // The stock mesh layout uses four clip columns, three world columns,
    // then a float4 eye position and a float3 object-space light.
    pose.semantics=mw::World|mw::Clip|mw::Eye|mw::Light;
    pose.inputs={{13,19,31,1},{13,17,23,1},3};
    auto object=[&](float* out,float x,float y,float z) {
        float world[16],wv[16],clip[16];
        engine::math::Matrix_Translation(world,x,y,z);
        engine::math::Matrix_Multiply(wv,world,pose.view);
        engine::math::Matrix_Multiply(clip,wv,pose.projection);
        engine::math::Matrix_Transpose(out,clip);
        const Matrix rows={{1,0,0,x,0,1,0,y,0,0,1,z}};
        std::memcpy(out+16,rows.row,48);
        out[28]=13-x; out[29]=19-y; out[30]=31-z; out[31]=1;
        const float a=13-x,b=17-y,c=23-z;
        const float length=std::sqrt(((a*a+b*b)+c*c)+1);
        out[32]=a/length; out[33]=b/length; out[34]=c/length;
        out[35]=pose.inputs.light_lanes==4 ? 1/length : 371.f;
        for (unsigned i=36;i<48;++i) out[i]=53;
    };
    patches=4;
    for (unsigned lanes : {3u,4u}) {
        pose.inputs.light_lanes=lanes;
        object(packed,3,5,7);
        object(later,5,7,9);
        Check_Draw(draw,true);
        source={}; // Drop the first submission's receipts before testing stats isolation.
        run(.75f,later);
        run(.75f,later,E_FAIL);
        packed[28]+=1; // stale object-space eye
        run(.75f,packed);
        packed[28]-=1;
        std::memcpy(packed+36,packed+32,16);
        run(.75f,packed); // ambiguous light
        packed[36]=53;
        packed[32]+=1; // missing light
        run(.75f,packed);
    }
    pose.semantics=mw::World|mw::Clip;
    patches=2;
    object(packed,3,5,7);
    object(later,5,7,9);
    std::memcpy(later+28,packed+28,20*sizeof(float));
    run(.75f,later);
    std::memcpy(packed+36,packed+16,48); // duplicate affine world across spans
    run(.75f,packed);
    packed[36]+=1;
    packed[27]+=1; // the last translation component must also match
    run(.75f,packed);
    object(packed,3,5,7);
    std::memmove(packed+24,packed+16,48); // affine world cannot straddle the gap
    run(.75f,packed);
    pose.semantics=mw::World|mw::World_View;
    engine::math::Matrix_Translation(pose.view,0,0,0);
    encode(packed,3,5,7);
    for (unsigned i=16;i<32;++i) packed[i]=2; // both semantics resolve to one register range
    run(.75f,packed);
    pose.semantics=mw::World;
    pose.endpoints.previous={{1,0,0,-2,0,1,0,-2,0,0,1,-2}};
    pose.endpoints.current={{1,0,0,6,0,1,0,6,0,0,1,6}};
    pose.sampled={{1,0,0,0,0,1,0,0,0,0,1,0}};
    engine::math::Matrix_Translation(packed,0,0,0); // orientation cannot be determined
    run(.75f,packed);
}

void Storage() {
    Tape tape;
    CHECK(tape.Init(4096));
    tape.serial=3;
    gfx::frames::capturing=&tape;
    gfx::rigid::Pose pair{};
    pair.id=17;
    const Matrix rows{};
    mw::Capture capture(&pair,pair,&rows,1);
    CHECK(mw::active==&capture);
    {
        mw::Capture nested(nullptr,pair,&rows,1);
        CHECK(!mw::active);
    }
    CHECK(mw::active==&capture);
    capture.semantics=mw::World;
    float data[16]{};
    Mesh mesh{};
    mesh.low=4;
    mesh.constants=data;
    tape.optional_used=1024*1024;
    CHECK(!mw::Record(mesh,capture,&rows,data,data));
    CHECK(tape.used==0 && tape.result.world_rejected==1 && mesh.constants==data);
    tape.optional_used=0;
    tape.used=4096;
    CHECK(!mw::Record(mesh,capture,&rows,data,data));
    CHECK(tape.used==4096 && tape.result.world_rejected==2 && mesh.constants==data);
    tape.used=0;
    CHECK(mw::Record(mesh,capture,&rows,data,data));
    CHECK(tape.meshes==1 && tape.optional_used>=sizeof(mw::Snapshot));
    gfx::frames::capturing=nullptr;
    tape.Clear();
    CHECK(!tape.optional_used);
}
}
int main() {
    Cases();
    Retime_Cases();
    Storage();
    std::puts("Mesh pose reconstruction, resampling, register restoration and arena fallback passed");
}
