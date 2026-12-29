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
    Storage();
    std::puts("Mesh pose reconstruction, guarded register uploads and arena fallback passed");
}
