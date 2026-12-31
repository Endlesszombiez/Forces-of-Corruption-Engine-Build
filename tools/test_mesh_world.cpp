// Build with src/game/anim/matrix_math.cpp. No real device or game objects.
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include "game/render/view_mesh.hpp"
#include "game/render/pose_command.hpp"
#include <cstdio>
#include <cstdlib>
#include <limits>
#include <thread>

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
    unsigned binds=0;
    HRESULT SetIndices(IDirect3DIndexBuffer9* ib) {
        CHECK((mesh->sky || (mesh->paid && mesh->shared)) && rebuilt && ib==mesh->Resources().indices.Get() && !binds++);
        return S_OK;
    }
    HRESULT SetStreamSource(UINT stream,IDirect3DVertexBuffer9* vb,UINT offset,UINT stride) {
        CHECK((mesh->sky || (mesh->paid && mesh->shared)) && rebuilt && !stream && !offset && vb==mesh->Resources().stream.Get());
        CHECK(stride==mesh->stride && binds++==1);
        return S_OK;
    }
    HRESULT SetVertexDeclaration(IDirect3DVertexDeclaration9*) {
        CHECK(!calls++ && (!mesh->sky || binds==(rebuilt ? 2u : 0u)));
        return S_OK;
    }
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

void Check_Draw(mw::Draw& draw,bool rebuilt,HRESULT hr=S_OK,Tape::Result* output=nullptr) {
    Tape::Result fresh{};
    auto& stats=output ? *output : fresh;
    stats={};
    Device device{&draw.mesh,rebuilt,0,hr};
    CHECK(draw.Submit(&device,stats)==hr);
    CHECK(device.calls==4);
    CHECK(!stats.retimed_worlds);
    CHECK(stats.world_rejected==unsigned(!rebuilt));
    CHECK(stats.world_draws==unsigned(rebuilt && SUCCEEDED(hr)));
    CHECK(stats.tick_worlds==unsigned(rebuilt && SUCCEEDED(hr) && (draw.pose->endpoints.id>>63)));
}

void Worker_Layout() {
    const auto old_share=std::exchange(gfx::frames::share_assets,true);
    const auto old_independent=std::exchange(gfx::frames::independent_registers,true);
    for (unsigned i=0;i<6;++i) {
        Tape tape;
        CHECK(tape.Init(4096));
        tape.serial=71;
        tape.controls=_mm_getcsr();
        tape.tick_material=std::make_shared<unsigned>(5);
        tape.tick_geometry=std::make_shared<unsigned>(6);
        tape.Start_World(.25f);
        mw::Snapshot pose{};
        pose.endpoints.id=3;
        pose.endpoints.previous={{1,0,0,2,0,1,0,4,0,0,1,6}};
        pose.endpoints.current={{1,0,0,6,0,1,0,8,0,0,1,10}};
        pose.alpha=.25f;
        CHECK(pose.endpoints.Interpolate(pose.alpha,pose.sampled));
        pose.semantics=mw::Clip;
        engine::math::Matrix_Translation(pose.view,-8,3,6);
        engine::math::Matrix_Perspective_Fov_RH(pose.projection,1.1f,1.65f,1,1000);
        float matrices[3][16];
        pose.Matrices(pose.sampled,matrices);
        auto* data=static_cast<float*>(tape.Space(192));
        std::memset(data,0,192);
        std::memcpy(data+32,matrices[2],64);
        if (i==1) std::memcpy(data,matrices[2],64); // ambiguous
        if (i==2) ++pose.sampled.row[3]; // stale
        if (i==3) tape.optional_used=1024*1024;
        if (i==4) tape.tick_material.reset();
        mw::Draw draw{{},&pose};
        auto& mesh=draw.mesh;
        mesh.low=8; mesh.high_first=247; mesh.high_count=4;
        mesh.constants=data;
        mesh.paid=true;
        mw::Capture capture(&pose,pose.endpoints,&pose.sampled,.25f);
        capture.grouped=true;
        capture.semantics=pose.semantics;
        pose.Compile_Source(tape,mesh,capture,data);
        auto& s=tape.result.rigid_layouts;
        if (i==3 || i==4) {
            CHECK(!pose.rigid_layout && !s.planned && s.capacity==unsigned(i==3));
            CHECK(pose.output.registers==data+32);
            continue;
        }
        CHECK(pose.rigid_layout && !pose.rigid_layout->valid && !pose.output.registers && s.planned==1);
        CHECK(!s.Complete() && !std::memcmp(data+32,matrices[2],64));
        Device device{&mesh,i==0 || i==5,0,i==5 ? HRESULT(D3DERR_DEVICELOST) : HRESULT(S_OK)};
        CHECK(draw.Submit(&device,tape.result)==device.status && device.calls==4);
        CHECK(pose.rigid_layout->valid==(i==0) && s.exact==unsigned(i==0));
        CHECK(s.fallback==unsigned(i==1 || i==2) && s.Complete()==(i!=5));
        CHECK(!std::memcmp(data+32,matrices[2],64));
    }
    gfx::frames::share_assets=old_share;
    gfx::frames::independent_registers=old_independent;
}

void Cases() {
    mw::Snapshot pose{};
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
        const auto prior=source.world_draws;
        float original[48];
        std::memcpy(original,packed,sizeof original);
        Tape::Result target{};
        gfx::frames::sample_result=&target;
        gfx::frames::sample_alpha=fraction;
        Sample_Device device{mesh,expected,hr,restore};
        const auto result=draw.Submit(&device,target);
        gfx::frames::sample_alpha=-1;
        gfx::frames::sample_result=nullptr;
        CHECK(result==(FAILED(restore) ? restore : hr));
        CHECK(!std::memcmp(original,packed,sizeof original));
        CHECK(source.world_draws==prior && !source.retimed_worlds && !source.world_rejected);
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
        for (unsigned variant=0;variant<5;++variant) {
            Tape tape;
            CHECK(tape.Init(4096));
            tape.offer=true;
            tape.serial=11;
            tape.controls=_mm_getcsr();
            gfx::frames::capturing=&tape;
            auto pair=pose.endpoints;
            auto rows=pose.sampled;
            mw::Capture capture(&pair,pair,&rows,.25f);
            capture.grouped=variant!=1;
            capture.semantics=pose.semantics;
            capture.inputs=pose.inputs;
            float expected[48];
            std::memcpy(expected,packed,sizeof expected);
            if (variant==2) std::memcpy(expected+36,expected+32,16);
            if (variant==3) expected[28]+=1;
            if (variant==4) capture.semantics|=mw::Fixed_Pose;
            auto* data=static_cast<float*>(tape.Space(sizeof expected));
            std::memcpy(data,expected,sizeof expected);
            auto input=mesh;
            input.constants=data;
            CHECK(mw::Record(input,capture,&rows,pose.view,pose.projection,data));
            auto* cmd=static_cast<mw::Library*>(tape.mesh_index)->Find(mesh,&capture);
            CHECK(cmd && cmd->pose->output.registers==data);
            CHECK(tape.result.object_outputs==unsigned(!variant));
            if (!variant) {
                CHECK(cmd->pose->output.payload==data);
                if (lanes==3) CHECK(data[35]==371.f);
                std::memset(data,0xcc,(32+lanes)*sizeof(float));
            } else CHECK(!std::memcmp(data+16,expected+16,128));
            pair={}; rows={}; capture.inputs={};
            gfx::frames::capturing=nullptr;
            tape.offer=false;
            Sample_Device gpu{cmd->mesh,expected,S_OK,S_OK};
            CHECK(cmd->Submit(&gpu,tape.result)==S_OK && !std::memcmp(data,expected,sizeof expected));
            CHECK(tape.result.object_draws==unsigned(!variant));
            if (!variant) {
                Tape::Result target{};
                gfx::frames::sample_result=&target;
                gfx::frames::sample_alpha=.75f;
                Sample_Device second{cmd->mesh,later,S_OK,S_OK};
                CHECK(cmd->Submit(&second,target)==S_OK && target.retimed_worlds==1);
                second.Verify(expected);
                gfx::frames::sample_result=nullptr;
                gfx::frames::sample_alpha=-1.f;
            }
        }
        Check_Draw(draw,true,S_OK,&source);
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

void View_Cases() {
    Tape source,target;
    source.frame=target.frame=501;
    source.serial=100;
    target.serial=101;
    source.offer=true;
    target.view_open=true;
    target.view_source=&source;
    mw::Snapshot pose{};
    pose.endpoints.id=(1ull<<62)|65;
    pose.endpoints.previous={{1,0,0,2,0,1,0,4,0,0,1,6}};
    pose.endpoints.current={{1,0,0,6,0,1,0,8,0,0,1,10}};
    pose.alpha=.25f;
    CHECK(pose.endpoints.Interpolate(.25f,pose.sampled));
    engine::math::Matrix_Translation(pose.view,-8,3,6);
    mw::Draw original{{},&pose};
    auto& mesh=original.mesh;
    float old[48]{},fresh[48]{};
    mesh.constants=old;
    mesh.low=8; mesh.high_first=247; mesh.high_count=4;
    mw::Library::Publish(source,&original);
    auto* lib=static_cast<mw::Library*>(source.mesh_index);
    CHECK(lib);
    gfx::frames::capturing=&target;
    target.controls=_mm_getcsr();
    struct { Matrix expected; float view[16],projection[16],alpha; unsigned semantics; bool observe; } camera{};
    camera.observe=true;
    camera.alpha=.75f;
    camera.semantics=mw::Clip;
    CHECK(pose.endpoints.Interpolate(.75f,camera.expected));
    engine::math::Matrix_Translation(camera.view,-12,5,6);
    engine::math::Matrix_Perspective_Fov_RH(camera.projection,1.1f,1.65f,1,1000);
    mw::Snapshot test{};
    std::memcpy(test.view,camera.view,64);
    std::memcpy(test.projection,camera.projection,64);
    test.semantics=camera.semantics;
    float matrices[3][16];
    test.Matrices(camera.expected,matrices);
    engine::math::Matrix_Transpose(fresh+32,matrices[2]);
    fresh[11]=-0.f;
    fresh[24]=8;
    old[16]=99;
    float delta[48];
    pose.semantics=mw::Clip;
    std::memcpy(pose.projection,camera.projection,64);
    pose.Matrices(pose.sampled,matrices);
    engine::math::Matrix_Transpose(old+32,matrices[2]);
    auto pair=pose.endpoints;
    mw::Capture capture(&pair,pair,&camera.expected,.75f);
    capture.semantics=mw::Clip;
    capture.observe=true;
    mw::View_Draw command{};
    auto prepare=[&](bool expected) {
        Mesh submitted=mesh;
        submitted.constants=fresh;
        command={&original,delta,{},false,false};
        command.Compile(target,submitted,capture,&camera.expected,camera.view,camera.projection);
        CHECK(bool(command.camera)==expected);
        CHECK(command.Pack(fresh,delta)==(expected ? 3u : 7u));
        CHECK(command.moving==expected);
        if (expected) CHECK(command.offset==8 && !(command.mask[0]&0xf00));
    };
    prepare(true);
    auto run=[&](bool projected,HRESULT status=S_OK) {
        target.points=0;
        target.result={};
        Sample_Device device{mesh,fresh,status,S_OK};
        CHECK(command.Submit(&device,target.Commands())==status);
        CHECK(device.draws==1);
        CHECK(target.result.view_meshes==unsigned(SUCCEEDED(status)));
        CHECK(target.result.view_poses==unsigned(projected && SUCCEEDED(status)));
        CHECK(target.points==target.result.view_poses && target.result.view_moved==target.points);
        if (target.points) CHECK(target.receipts[0].xyz[0]==5 && target.receipts[0].at);
    };
    run(true);
    run(true,D3DERR_DEVICELOST);
    camera.expected.row[3]+=1;
    prepare(false);
    run(false);
    camera.expected.row[3]-=1;
    camera.view[12]+=1;
    prepare(false);
    run(false);
    camera.view[12]-=1;
    prepare(true);
    run(true);
    CHECK(target.optional_used==sizeof(mw::View_Draw::Camera));
    capture.alpha=1;
    camera.expected=pair.current;
    test.Matrices(camera.expected,matrices);
    engine::math::Matrix_Transpose(fresh+32,matrices[2]);
    prepare(true);
    CHECK(command.camera->alpha==1.f);
    Sample_Device endpoint{mesh,fresh,S_OK,S_OK};
    target.points=0;
    CHECK(command.Submit(&endpoint,target.Commands())==S_OK && target.points==1 && target.receipts[0].xyz[0]==6.f);
    CHECK(target.optional_used>=2*sizeof(mw::View_Draw::Camera));
    target.optional_used=0;
    target.view_camera=nullptr;
    CHECK(lib->Find(mesh,&capture)==&original && !lib->Find(mesh,nullptr));
    ++pair.id;
    CHECK(!lib->Find(mesh,&capture));
    pair=pose.endpoints;
    ++pair.previous.row[3];
    CHECK(!lib->Find(mesh,&capture));
    pair=pose.endpoints;
    Mesh other=mesh;
    other.selected=1;
    CHECK(!lib->Find(other,&capture));
    other.selected=0;
    // Give the actual two-tape path a paid source and a read lease.
    // Publication must not record any draw or motion before execution.
    {
        Tape paired;
        CHECK(paired.Init(4096));
        paired.frame=source.frame;
        paired.serial=target.serial;
        paired.controls=_mm_getcsr();
        paired.view_open=true;
        paired.view_source=&source;
        source.offer=false;
        paired.tick_geometry=source.tick_geometry=std::make_shared<int>(42);
        mesh.paid=other.paid=true;
        const bool sharing=std::exchange(gfx::frames::share_assets,true);
        const bool independent=std::exchange(gfx::frames::independent_registers,true);
        auto* data=static_cast<float*>(paired.Space(sizeof fresh));
        std::memcpy(data,fresh,sizeof fresh);
        other.constants=data;
        CHECK(mw::Share(paired,other,&capture,&camera.expected,camera.view,camera.projection,data,sizeof fresh));
        CHECK(paired.result.projected_planned==1 && !paired.result.projected_submitted);
        CHECK(!paired.points && paired.meshes==1);
        source.tick_geometry.reset();
        mesh.paid=other.paid=false;
        gfx::frames::share_assets=sharing;
        gfx::frames::independent_registers=independent;
        source.offer=true;
    }
    // A failed compact push must restore the uncompressed data and cursors.
    CHECK(target.Init(sizeof fresh));
    float* bytes=static_cast<float*>(target.Space(sizeof fresh));
    for (int i=0;i<32;++i) fresh[i]=float(i+1);
    std::memcpy(bytes,fresh,sizeof fresh);
    CHECK(target.Last_Reservation(bytes,sizeof fresh) && !target.Last_Reservation(fresh,sizeof fresh));
    CHECK(!target.Last_Reservation(bytes,sizeof fresh-16));
    other.constants=bytes;
    CHECK(!mw::Share(target,other,&capture,&camera.expected,camera.view,camera.projection,bytes,sizeof fresh));
    CHECK(!std::memcmp(bytes,fresh,sizeof fresh) && !target.optional_used && target.used==sizeof fresh);
    CHECK(!source.result.view_meshes && !source.points);
    target.Clear();
    source.Clear();
    CHECK(!target.view_source && !target.view_open && !source.mesh_index);
    gfx::frames::capturing=nullptr;
    // All eight mask words, including both sides of each bit boundary.
    float a[1020]{},b[1020]{},out[1020]{};
    mesh.low=255;
    mesh.high_count=0;
    mesh.constants=a;
    for (unsigned i=0;i<255;++i) if (i%3) b[4*i]=float(i);
    float expected[1020];
    std::memcpy(expected,b,sizeof b);
    mw::View_Draw large{&original,b};
    CHECK(large.Pack(b,b)==170);
    large.Expand(out);
    CHECK(!std::memcmp(out,expected,sizeof out));
}

void Source_Cases() {
    for (unsigned variant=0;variant<8;++variant) {
        Tape tape;
        CHECK(tape.Init(variant==7 ? 192 : 4096));
        tape.serial=45;
        tape.controls=_mm_getcsr();
        tape.offer=true;
        gfx::frames::capturing=&tape;
        gfx::rigid::Pose pair{};
        pair.id=(1ull<<63)|5;
        pair.previous={{1,0,0,2,0,1,0,4,0,0,1,6}};
        pair.current={{1,0,0,6,0,1,0,8,0,0,1,10}};
        Matrix rows{};
        CHECK(pair.Interpolate(.25f,rows));
        mw::Capture capture(&pair,pair,&rows,.25f);
        capture.semantics=mw::Clip;
        float view[16],projection[16],reference[3][16],expected[48]{},next[48]{};
        engine::math::Matrix_Translation(view,-8,3,6);
        engine::math::Matrix_Perspective_Fov_RH(projection,1.1f,1.65f,1,1000);
        mw::Snapshot::Project(rows,view,projection,mw::Clip,reference);
        const bool transposed=variant%2;
        auto encode=[&](float* target) {
            if (transposed) engine::math::Matrix_Transpose(target+32,reference[2]);
            else std::memcpy(target+32,reference[2],64);
        };
        encode(expected);
        auto& input=capture.products;
        input.View(reference[0],view,reference[1]);
        input.Project(reference[1],projection,reference[2]);
        switch (variant) {
        case 1: input.world[12]+=1; break;
        case 2: input.view[12]+=1; break;
        case 3: input.projection[5]+=1; break;
        case 4: input.View(reference[0],view,reference[1]); break;
        case 5: input.controls^=_MM_FLUSH_ZERO_MASK; break;
        case 6: input.Project(reference[0],projection,reference[2]); break;
        }
        mw::Snapshot::Project(pair.current,view,projection,mw::Clip,reference);
        encode(next);
        if (variant==6) std::memcpy(expected,expected+32,64); // two possible bindings
        auto* packed=static_cast<float*>(tape.Space(192));
        std::memcpy(packed,expected,192);
        Mesh mesh{};
        mesh.constants=packed;
        mesh.low=8; mesh.high_first=247; mesh.high_count=4;
        const auto accepted=mw::Record(mesh,capture,&rows,view,projection,packed);
        CHECK(accepted==(variant!=7));
        gfx::frames::capturing=nullptr;
        if (variant>=6) {
            CHECK(!tape.result.deferred_sources && !std::memcmp(packed,expected,192));
            continue;
        }
        CHECK(tape.result.deferred_sources==1 && tape.result.cached_sources==unsigned(variant==0));
        auto* draw=static_cast<mw::Library*>(tape.mesh_index)->Find(mesh,&capture);
        CHECK(draw && draw->pose->output.registers==packed+32);
        float blank[16]{};
        CHECK(!std::memcmp(packed+32,blank,64));
        std::memset(packed+32,0xcc,64);
        std::memset(view,0x55,64);
        std::memset(projection,0x55,64);
        rows={}; pair={}; input.available=0;
        tape.offer=false;
        const auto controls=_mm_getcsr();
        _mm_setcsr(controls^_MM_ROUND_DOWN);
        Sample_Device first{draw->mesh,expected,S_OK,S_OK};
        CHECK(draw->Submit(&first,tape.result)==S_OK);
        CHECK((_mm_getcsr()&~63u)==((controls^_MM_ROUND_DOWN)&~63u));
        _mm_setcsr(controls);
        CHECK(tape.result.source_draws==1 && tape.result.tick_worlds==1);
        CHECK(!std::memcmp(packed,expected,192));
        Tape::Result destination{};
        gfx::frames::sample_result=&destination;
        gfx::frames::sample_alpha=1.f;
        Sample_Device second{draw->mesh,next,S_OK,S_OK};
        CHECK(draw->Submit(&second,destination)==S_OK);
        gfx::frames::sample_result=nullptr;
        gfx::frames::sample_alpha=-1.f;
        second.Verify(expected);
        CHECK(destination.retimed_worlds==1 && !destination.source_draws);
        CHECK(tape.result.source_draws==1 && !std::memcmp(packed,expected,192));
        Tape target;
        mw::View_Draw translated{draw,nullptr};
        float expanded[48];
        translated.Expand(expanded);
        CHECK(!std::memcmp(expanded,expected,192));
        target.controls=tape.controls;
        target.serial=tape.serial+1;
        gfx::frames::capturing=&target;
        const auto& source=*draw->pose;
        mw::Capture endpoint(&source,source.endpoints,&source.endpoints.current,1.f);
        endpoint.semantics=mw::Clip;
        engine::math::Matrix_Translation(view,-12,3,6);
        mw::Snapshot::Project(source.endpoints.current,view,source.projection,mw::Clip,reference);
        endpoint.products.View(reference[0],view,reference[1]);
        endpoint.products.Project(reference[1],source.projection,reference[2]);
        encode(next);
        Mesh fresh=draw->mesh;
        fresh.constants=next;
        translated.Compile(target,fresh,endpoint,&source.endpoints.current,view,source.projection);
        CHECK(translated.camera && translated.moving && translated.offset==8);
        CHECK(!translated.Pack(next,expanded));
        Sample_Device third{fresh,next,S_OK,S_OK};
        CHECK(translated.Submit(&third,target.Commands())==S_OK);
        CHECK(!std::memcmp(packed,expected,192) && tape.result.source_draws==1);
        gfx::frames::capturing=nullptr;
    }
}

void Compact_Cases() {
    for (float alpha:{.25f,1.f}) for (bool transpose:{true,false})
    for (unsigned semantic:{mw::World,mw::World_View,mw::Clip})
    for (unsigned start:{0u,2u,6u,8u}) for (unsigned capacity:{208u,4096u}) {
        Tape tape;
        CHECK(tape.Init(capacity));
        tape.serial=42;
        tape.controls=_mm_getcsr();
        gfx::frames::capturing=&tape;
        gfx::rigid::Pose pair{};
        pair.id=(1ull<<62)|23;
        pair.previous={{1,0,0,2,0,1,0,4,0,0,1,6}};
        pair.current={{1,0,0,6,0,1,0,8,0,0,1,10}};
        auto rows=pair.current;
        if (alpha<1) CHECK(pair.Interpolate(alpha,rows));
        mw::Capture capture(&pair,pair,&rows,alpha);
        capture.semantics=semantic;
        float view[16],projection[16],ref[3][16];
        engine::math::Matrix_Translation(view,-8,3,6);
        engine::math::Matrix_Perspective_Fov_RH(projection,1.1f,1.65f,1,1000);
        mw::Snapshot::Project(rows,view,projection,semantic,ref);
        const auto* matrix=ref[semantic==mw::World ? 0 : semantic==mw::Clip ? 2 : 1];
        float expected[48];
        for (auto& x:expected) x=-12;
        if (transpose) engine::math::Matrix_Transpose(expected+4*start,matrix);
        else std::memcpy(expected+4*start,matrix,64);
        auto* data=static_cast<std::byte*>(tape.Space(208));
        std::memcpy(data,expected,192);
        auto* table=reinterpret_cast<Mesh::Level*>(data+192);
        table[0]={12,6}; table[1]={16,10};
        Mesh mesh{};
        mesh.table=table; mesh.selected=1; mesh.count=mesh.levels=2;
        mesh.constants=reinterpret_cast<float*>(data);
        mesh.low=6; mesh.high_first=249; mesh.high_count=6;
        auto record=[&] { return mw::Record_Pose(tape,mesh,capture,&rows,view,projection,data,208); };
        tape.offer=true;
        CHECK(!record());
        tape.offer=false;
        ++tape.serial;
        CHECK(!record());
        --tape.serial;
        rows.row[0]=5.f;
        CHECK(!record());
        rows.row[0]=1.f;
        auto* command=record();
        if (capacity==208) {
            CHECK(!command && !tape.count && !tape.pose_camera && !tape.optional_used);
            CHECK(tape.used==208 && mesh.table==table && mesh.Geometry().triangles==10);
            CHECK(!std::memcmp(data,expected,192));
        } else {
            CHECK(command && command->offset==start && command->transpose==transpose);
            CHECK(command->mesh.Geometry().triangles==10);
            CHECK(command->mesh.table==reinterpret_cast<Mesh::Level*>(data+128));
            CHECK(tape.meshes==1 && tape.pose_camera==command->camera);
            CHECK(mw::Pose_Camera::Intern(tape,view,projection)==command->camera);
            pair={}; rows={};
            std::memset(view,0x33,64);
            std::memset(projection,0x33,64);
            gfx::frames::capturing=nullptr;
            Mesh original{};
            original.constants=expected; original.low=6; original.high_first=249; original.high_count=6;
            Device out{&original,true};
            gfx::mesh_inputs::Pins pins{};
            if (transpose) command->mesh.shared=&pins;
            command->mesh.paid=start!=0;
            CHECK(command->Submit(&out,tape.result)==S_OK && out.calls==4);
            CHECK(tape.result.derived_worlds==1 && tape.result.pose_draws==1 &&
                  tape.result.pose_endpoints==unsigned(alpha==1));
            tape.Note_Draw(S_OK);
            tape.Note_Draw(S_OK);
            CHECK(tape.endpoint_ids[0]==(alpha==1 ? command->id : 0) && !tape.endpoint_ids[1]);
            CHECK(tape.paid_endpoints[0]==(alpha==1 && transpose && start!=0) && !tape.paid_endpoints[1]);
            Device failed{&original,true,0,E_FAIL};
            CHECK(command->Submit(&failed,tape.result)==E_FAIL && tape.result.pose_draws==1);
            CHECK(!tape.result.paid_endpoint);
            tape.Clear();
            CHECK(!tape.pose_camera && !tape.result.pose_draws);
        }
        gfx::frames::capturing=nullptr;
    }
}

void Sky_Commands() {
    for (unsigned kind:{6u,7u}) {
        Tape tape;
        CHECK(tape.Init(4096));
        tape.serial=27;
        tape.controls=_mm_getcsr();
        gfx::frames::capturing=&tape;
        gfx::sky_facing::Recipe recipe{};
        recipe.kind=kind;
        recipe.axis[2]=1;
        recipe.offset=4;
        recipe.view[0]=recipe.view[5]=recipe.view[10]=1;
        recipe.view[11]=8;
        recipe.light[0]=1;
        gfx::rigid::Pose pair{};
        pair.id=(1ull<<62)|7;
        pair.facing=1;
        CHECK(recipe.Expand(pair.current.row));
        pair.previous=pair.current;
        auto rows=pair.current;
        mw::Capture capture(&pair,pair,&rows,1.f);
        capture.facing=&recipe;
        capture.semantics=mw::Clip;
        float view[16],projection[16],ref[3][16];
        engine::math::Matrix_Translation(view,-8,3,6);
        engine::math::Matrix_Perspective_Fov_RH(projection,1.1f,1.65f,1,1000);
        mw::Snapshot::Project(rows,view,projection,mw::Clip,ref);
        float expected[48]{};
        std::memcpy(expected,ref[2],64);
        auto* data=static_cast<std::byte*>(tape.Space(192));
        std::memcpy(data,expected,192);
        Mesh mesh{};
        mesh.constants=reinterpret_cast<float*>(data);
        mesh.low=6; mesh.high_first=249; mesh.high_count=6;
        auto record=[&] { return mw::Record_Pose(tape,mesh,capture,&rows,view,projection,data,192); };
        CHECK(!record());
        mesh.sky=true;
        CHECK(!record());
        gfx::mesh_inputs::Pins pins{};
        mesh.shared=&pins;
        recipe.offset+=1;
        CHECK(!record());
        recipe.offset-=1;
        tape.optional_used=1024*1024-128;
        CHECK(!record() && !tape.pose_camera && tape.optional_used==1024*1024-128 && tape.used==192);
        tape.optional_used=0;
        auto* command=record();
        CHECK(command && command->facing && command->facing!=&recipe && !command->previous);
        CHECK(command->current==Matrix{} && tape.used>0);
        mw::Sky_Pass::Patch patch{};
        mw::Sky_Pass::Entry entry{{},pair,rows,1.f,mw::Clip,command->camera,command->facing,&patch};
        entry.mesh.low=6;
        entry.mesh.high_first=249;
        entry.mesh.high_count=6;
        entry.mesh.constants=expected;
        pair={}; rows={}; recipe={};
        std::memset(view,0x33,sizeof view);
        std::memset(projection,0x33,sizeof projection);
        gfx::frames::capturing=nullptr;
        Mesh original{};
        original.constants=expected; original.low=6; original.high_first=249; original.high_count=6;
        CHECK(entry.Compile()==mw::Sky_Pass::Ready);
        CHECK(patch.offset==0 && !std::memcmp(patch.matrix,expected,64));
        ++entry.endpoints.current.row[3];
        CHECK(entry.Compile()==mw::Sky_Pass::Pose);
        Device out{&original,true};
        CHECK(command->Submit(&out,tape.result)==S_OK && out.calls==4);
        Device failed{&original,true,0,E_FAIL};
        CHECK(command->Submit(&failed,tape.result)==E_FAIL);
        CHECK(tape.result.derived_worlds==1 && !tape.result.pose_endpoints && !tape.result.tick_worlds);
        CHECK(tape.result.sky_projected==unsigned(kind==6) && tape.result.sky_relative==unsigned(kind==7));
        tape.Clear();
    }
}

struct Sky_Pin {
    void** table=slots;
    void* slots[3]{nullptr,reinterpret_cast<void*>(&Retain),reinterpret_cast<void*>(&Release)};
    ULONG refs=1;
    static ULONG STDMETHODCALLTYPE Retain(Sky_Pin* p) { CHECK(p->refs); return ++p->refs; }
    static ULONG STDMETHODCALLTYPE Release(Sky_Pin* p) { CHECK(p->refs); return --p->refs; }
};

// Run the actual ordered commands against the device ABI. No native
// scene, camera or effect remains reachable by the recording thread.
struct Sky_Device {
    void** table=slots;
    void* slots[105]{};
    IDirect3DVertexBuffer9* vb;
    IDirect3DIndexBuffer9* ib;
    unsigned bindings=0,frequency=1,queries=0;
    HRESULT frequency_status=S_OK;
    bool second_fixed=false;
    Device draw[2]{};
    unsigned next=0,fail=0,sorted=0,transforms=0;
    static HRESULT STDMETHODCALLTYPE Transform(Sky_Device* d,D3DTRANSFORMSTATETYPE state,const D3DMATRIX* m) {
        CHECK(state==D3DTS_WORLD && m->_41==21.f+d->transforms && d->next==d->transforms+1);
        ++d->transforms;
        return d->fail==5 ? D3DERR_DEVICELOST : S_OK;
    }
    static HRESULT STDMETHODCALLTYPE Declaration(Sky_Device* d,IDirect3DVertexDeclaration9* value) {
        CHECK(d->next<2 && value==d->draw[d->next].mesh->Resources().declaration.Get());
        return d->draw[d->next].SetVertexDeclaration(value);
    }
    static HRESULT STDMETHODCALLTYPE Constants(Sky_Device* d,UINT first,const float* data,UINT count) {
        CHECK(d->next<2);
        const auto hr=d->draw[d->next].SetVertexShaderConstantF(first,data,count);
        return first && d->fail==d->next+1 ? D3DERR_DEVICELOST : hr;
    }
    static HRESULT STDMETHODCALLTYPE Draw(Sky_Device* d,D3DPRIMITIVETYPE type,INT base,UINT minimum,
                                          UINT vertices,UINT start,UINT triangles) {
        if (base==42) {
            CHECK(type==D3DPT_TRIANGLELIST && !minimum && vertices==4 && !start && triangles==2);
            CHECK(d->bindings==3);
            d->bindings=0;
            CHECK(d->next==d->sorted+1 && d->transforms==d->next);
            ++d->sorted;
            return d->fail==d->sorted+2 ? D3DERR_DEVICELOST : S_OK;
        }
        CHECK(d->next<2);
        if (d->next==1 && d->second_fixed) {
            CHECK(d->draw[1].calls==1 && d->transforms==1);
            ++d->next;
            return S_OK;
        }
        return d->draw[d->next++].DrawIndexedPrimitive(type,base,minimum,vertices,start,triangles);
    }
    static HRESULT STDMETHODCALLTYPE Frequency(Sky_Device* d,UINT slot,UINT* out) {
        CHECK(!slot && out && !d->next && !d->queries++);
        *out=d->frequency;
        return d->frequency_status;
    }
    static HRESULT STDMETHODCALLTYPE Format(Sky_Device* d,DWORD format) {
        CHECK(format==0x142 && !d->bindings++);
        return S_OK;
    }
    static HRESULT STDMETHODCALLTYPE Stream(Sky_Device* d,UINT slot,IDirect3DVertexBuffer9* data,UINT offset,UINT stride) {
        if (d->next<2 && data!=d->vb) return d->draw[d->next].SetStreamSource(slot,data,offset,stride);
        CHECK(!slot && data==d->vb && !offset && stride==24 && d->bindings++==1);
        return S_OK;
    }
    static HRESULT STDMETHODCALLTYPE Indices(Sky_Device* d,IDirect3DIndexBuffer9* data) {
        if (d->next<2 && data!=d->ib) return d->draw[d->next].SetIndices(data);
        CHECK(data==d->ib && d->bindings++==2);
        return S_OK;
    }
    Sky_Device(IDirect3DVertexBuffer9* vertices,IDirect3DIndexBuffer9* indices) : vb(vertices),ib(indices) {
        slots[89]=reinterpret_cast<void*>(&Format);
        slots[100]=reinterpret_cast<void*>(&Stream);
        slots[103]=reinterpret_cast<void*>(&Frequency);
        slots[104]=reinterpret_cast<void*>(&Indices);
        slots[44]=reinterpret_cast<void*>(&Transform);
        slots[87]=reinterpret_cast<void*>(&Declaration);
        slots[94]=reinterpret_cast<void*>(&Constants);
        slots[82]=reinterpret_cast<void*>(&Draw);
    }
};

std::shared_ptr<gfx::mesh_inputs::Pins> Begin_Endpoint(Tape& tape,Sky_Pin& vb,Sky_Pin& ib) {
    CHECK(tape.Init(8192));
    tape.serial=73;
    tape.frame=42;
    tape.generation=3;
    tape.controls=_mm_getcsr();
    tape.revision=gfx::frames::resource_revision;
    tape.paid_sequence=7;
    tape.endpoint_only=tape.endpoint_open=true;
    auto pins=std::make_shared<gfx::mesh_inputs::Pins>();
    pins->stream=reinterpret_cast<IDirect3DVertexBuffer9*>(&vb);
    pins->indices=reinterpret_cast<IDirect3DIndexBuffer9*>(&ib);
    tape.tick_geometry=pins;
    tape.tick_material=std::make_shared<unsigned>(6);
    gfx::frames::capturing=&tape;
    CHECK(tape.Push("BeginScene",[](IDirect3DDevice9*) noexcept { return S_OK; }));
    CHECK(tape.Endpoint_Assets());
    mw::Endpoint_Pass::Begin(tape);
    CHECK(tape.endpoint_pass);
    return pins;
}

// A stock object upload splits the light from the low registers. Its
// fourth lane belongs to the material, even when all dynamic inputs match.
void Fresh_Objects() {
    using Pass=mw::Endpoint_Pass;
    enum Fault { Normal, OutsidePhase, StaleLight, AliasedLight, RepeatedLight, Unclean, Lost };
    for (auto fault:{Normal,OutsidePhase,StaleLight,AliasedLight,RepeatedLight,Unclean,Lost}) {
        Sky_Pin vb,ib;
        auto packet=std::make_unique<Tape>();
        auto& tape=*packet;
        auto pins=Begin_Endpoint(tape,vb,ib);
        const bool phase=fault!=OutsidePhase;
        const auto id=(1ull<<63)|25;
        Mesh native{};
        native.shared=pins.get();
        native.paid=true;
        native.low=8;
        native.high_first=247;
        native.high_count=4;
        float expected[48];
        {
            gfx::rigid::Pose pair{};
            pair.id=id;
            pair.current={{1,0,0,6,0,1,0,8,0,0,1,10}};
            auto rows=pair.current;
            mw::Capture capture(&pair,pair,&rows,1.f);
            capture.grouped=true;
            capture.clean_commit=fault!=Unclean;
            capture.applications=1;
            capture.technique=1;
            capture.semantics=mw::World|mw::Clip|mw::Eye|mw::Light;
            capture.inputs={{13,19,31,1},{13,17,23,1},3};
            float view[16],projection[16],world[16],wv[16],clip[16];
            engine::math::Matrix_Translation(view,-8,3,6);
            engine::math::Matrix_Perspective_Fov_RH(projection,1.1f,1.65f,1,1000);
            engine::math::Matrix_Translation(world,6,8,10);
            engine::math::Matrix_Multiply(wv,world,view);
            engine::math::Matrix_Multiply(clip,wv,projection);
            engine::math::Matrix_Transpose(expected,clip);
            std::memcpy(expected+16,rows.row,48);
            expected[28]=7; expected[29]=11; expected[30]=21; expected[31]=1;
            const float length=std::sqrt(7.f*7+9.f*9+13.f*13+1);
            expected[32]=7/length; expected[33]=9/length; expected[34]=13/length;
            expected[35]=371.f;
            for (unsigned i=36;i<48;++i) expected[i]=53.f;
            if (fault==StaleLight) ++expected[32];
            // The only match for this direction aliases the first affine row.
            if (fault==AliasedLight) capture.inputs={{13,19,31,1},{1,0,0,0},3};
            if (fault==RepeatedLight) std::memcpy(expected+36,expected+32,12);
            auto* bytes=static_cast<std::byte*>(tape.Space(sizeof expected));
            CHECK(bytes);
            std::memcpy(bytes,expected,sizeof expected);
            native.constants=reinterpret_cast<const float*>(bytes);
            auto mesh=native;
            Tape::Phase scope(phase ? &tape : nullptr,1);
            CHECK(Pass::Record(tape,mesh,capture,&rows,view,projection,bytes,sizeof expected));
            if (phase) CHECK(scope.Close());
            pair={}; rows={}; capture.inputs={}; capture.semantics=0;
            std::memset(view,0,sizeof view);
            std::memset(projection,0,sizeof projection);
        }
        Pass::Seal(tape);
        tape.Close_Endpoint(tape.serial);
        CHECK(tape.Push("EndScene",[](IDirect3DDevice9*) noexcept { return S_OK; }));
        gfx::frames::capturing=nullptr;
        pins.reset();
        CHECK(!tape.malformed && tape.meshes==1 && !tape.result.fresh.compiled);
        Sky_Device device(nullptr,nullptr);
        device.draw[0]={&native,true};
        if (fault==Lost) device.draw[0].status=D3DERR_DEVICELOST;
        tape.device=reinterpret_cast<IDirect3DDevice9*>(&device);
        auto playback=tape.Commands();
        std::thread worker([playback]() mutable { playback.Execute(); });
        worker.join();
        const auto& r=tape.result;
        const auto& f=r.fresh;
        const auto& o=f.objects;
        const unsigned complete=fault==Normal || fault==OutsidePhase;
        CHECK(device.next==1 && device.draw[0].calls==4 && device.draw[0].binds==2);
        CHECK(!std::memcmp(native.constants,expected,sizeof expected));
        CHECK(f.planned==1 && f.compiled==1 && !f.layout && !f.identity && !f.capacity);
        CHECK(f.submitted==unsigned(fault!=Lost) && r.pose_endpoints==f.submitted && r.samples==f.submitted);
        CHECK(r.errors==unsigned(fault==Lost) && (!r.errors || r.lost==D3DERR_DEVICELOST));
        if (r.samples) CHECK(tape.endpoint_ids[0]==id && tape.paid_endpoints[0]==(phase ? 2u : 1u));
        CHECK(o.complete==complete && o.phase==unsigned(fault==Normal));
        CHECK(o.matrices==2*complete && o.affine==complete && o.eyes==complete);
        CHECK(o.lights==complete && o.triples==complete && o.dynamic==35*complete && o.retained==13*complete);
        CHECK(o.unresolved==unsigned(fault==StaleLight || fault==AliasedLight || fault==RepeatedLight));
        CHECK(o.unsupported==unsigned(fault==Unclean));
        if (complete) CHECK(o.first>=f.end && o.last==o.first && o.last<=r.end);
        else CHECK(!o.first && !o.last);
        tape.Clear();
        CHECK(vb.refs==1 && ib.refs==1);
    }
}

// A fresh endpoint owns both complete register spans until retirement.
// An ambiguous first mesh must not disable compilation of its neighbor.
void Fresh_Endpoints() {
    using Pass=mw::Endpoint_Pass;
    const auto old_share=std::exchange(gfx::frames::share_assets,true);
    const auto old_independent=std::exchange(gfx::frames::independent_registers,true);
    enum Fault { Normal, Unsealed, Stale, FailedDraw };
    for (auto fault:{Normal,Unsealed,Stale,FailedDraw}) {
        const bool ready=fault!=Unsealed && fault!=Stale;
        Sky_Pin vb,ib;
        auto packet=std::make_unique<Tape>();
        auto& tape=*packet;
        auto pins=Begin_Endpoint(tape,vb,ib);
        const auto id=(1ull<<63)|5;
        float expected[2][48];
        Mesh native[2]{};
        for (unsigned j=0;j<2;++j) {
            gfx::rigid::Pose pair{};
            pair.id=id+j;
            pair.current={{1,0,0,6.f+j,0,1,0,8,0,0,1,10}};
            auto rows=pair.current;
            mw::Capture capture(&pair,pair,&rows,1.f);
            capture.semantics=mw::Clip;
            float view[16],projection[16],ref[3][16];
            engine::math::Matrix_Translation(view,-8,3,6);
            engine::math::Matrix_Perspective_Fov_RH(projection,1.1f,1.65f,1,1000);
            mw::Snapshot::Project(rows,view,projection,mw::Clip,ref);
            for (auto& x:expected[j]) x=-12.f-j;
            if (j) engine::math::Matrix_Transpose(expected[j]+8,ref[2]);
            else {
                std::memcpy(expected[j],ref[2],64);
                std::memcpy(expected[j]+32,ref[2],64);
            }
            auto* bytes=static_cast<std::byte*>(tape.Space(192));
            CHECK(bytes);
            std::memcpy(bytes,expected[j],192);
            Mesh mesh{};
            mesh.shared=pins.get();
            mesh.paid=true;
            mesh.low=8;
            mesh.high_first=247;
            mesh.high_count=4;
            mesh.constants=reinterpret_cast<const float*>(bytes);
            native[j]=mesh;
            auto record=[&] { return Pass::Record(tape,mesh,capture,&rows,view,projection,bytes,192); };
            mesh.paid=false;
            CHECK(!record());
            mesh.paid=true;
            rows.row[3]+=1;
            CHECK(!record());
            rows=pair.current;
            if (!j && fault==Normal) {
                const auto saved=std::exchange(tape.optional_used,1024u*1024u);
                CHECK(!record() && !tape.pose_camera && !tape.meshes);
                CHECK(tape.Last_Reservation(bytes,192) && !std::memcmp(bytes,expected[j],192));
                tape.optional_used=saved;
            }
            Tape::Phase phase(j && fault==Normal ? &tape : nullptr,1);
            CHECK(record());
            if (j && fault==Normal) CHECK(phase.Close());
            CHECK(!std::memcmp(bytes,expected[j],192));
            pair={};
            rows={};
            std::memset(view,0,sizeof view);
            std::memset(projection,0,sizeof projection);
        }
        if (fault!=Unsealed) Pass::Seal(tape);
        tape.Close_Endpoint(tape.serial);
        CHECK(tape.Push("EndScene",[](IDirect3DDevice9*) noexcept { return S_OK; }));
        gfx::frames::capturing=nullptr;
        pins.reset();
        CHECK(vb.refs==2 && ib.refs==2);
        CHECK(!tape.malformed && tape.meshes==2 && !tape.result.fresh.compiled);
        Sky_Device device(nullptr,nullptr);
        device.draw[0]={&native[0],false};
        device.draw[1]={&native[1],ready};
        if (fault==FailedDraw) device.draw[1].status=D3DERR_DEVICELOST;
        tape.device=reinterpret_cast<IDirect3DDevice9*>(&device);
        auto playback=tape.Commands();
        if (fault==Stale) ++playback.generation;
        std::thread worker([playback]() mutable { playback.Execute(); });
        worker.join();
        const auto& r=tape.result;
        const auto& f=r.fresh;
        CHECK(device.next==2 && device.draw[0].calls==4 && device.draw[1].calls==4);
        for (unsigned j=0;j<2;++j) CHECK(!std::memcmp(native[j].constants,expected[j],192));
        CHECK(!device.draw[0].binds && device.draw[1].binds==(ready ? 2u : 0u));
        CHECK(f.planned==2 && f.capacity==unsigned(fault==Normal) && f.compiled==unsigned(ready));
        CHECK(f.layout==unsigned(ready) && f.identity==(ready ? 0u : 2u));
        CHECK(f.submitted==unsigned(fault==Normal) && r.pose_endpoints==f.submitted);
        CHECK(r.pose_draws==f.submitted && r.tick_worlds==f.submitted);
        CHECK(r.errors==unsigned(fault==FailedDraw) && (!r.errors || r.lost==D3DERR_DEVICELOST));
        CHECK(r.samples==(fault==FailedDraw ? 1u : 2u) && !r.endpoint_id && !r.paid_endpoint);
        CHECK(!tape.endpoint_ids[0] && !tape.paid_endpoints[0]);
        if (r.samples==2) {
            CHECK(tape.endpoint_ids[1]==(fault==Normal ? id+1 : 0));
            CHECK(tape.paid_endpoints[1]==(fault==Normal ? 2u : 0u));
            if (fault==Normal)
                CHECK(r.phase.first_use==2 && r.phase.geometry==3 && !r.phase.conflicts && r.phase.ended==1);
        }
        tape.Clear();
        CHECK(vb.refs==1 && ib.refs==1);
        CHECK(!tape.endpoint_pass && !tape.result.fresh.planned);
    }
    Fresh_Objects();
    gfx::frames::share_assets=old_share;
    gfx::frames::independent_registers=old_independent;
}

struct Sky_Upload {
    static constexpr auto sky_command=Tape::Sky_Kind::Upload;
    const unsigned char* source;
    unsigned bytes,ordinal;
    HRESULT operator()(Tape::Playback& out,IDirect3DDevice9*) const noexcept {
        auto& stream=out.result.sky_sorted;
        CHECK(*source==ordinal && source[bytes-1]==ordinal);
        if (stream.ready) CHECK(++stream.completed==ordinal);
        return S_OK;
    }
};

// No transparent primitives here. The programmable and fixed meshes still
// require ordinary stream frequency, a complete group and ordered cleanup.
void Sky_Block_Guards() {
    using Pass=mw::Sky_Pass;
    using Cursor=gfx::frames::sky_fetch::Cursor;
    enum Fault { Normal, Instanced, Lost, InvalidUpload, NoSpace, FailedTransform };
    for (auto fault:{Normal,Instanced,Lost,InvalidUpload,NoSpace,FailedTransform}) {
        Sky_Pin vb,ib,layout;
        auto pins=std::make_shared<gfx::mesh_inputs::Pins>();
        pins->stream=reinterpret_cast<IDirect3DVertexBuffer9*>(&vb);
        pins->indices=reinterpret_cast<IDirect3DIndexBuffer9*>(&ib);
        pins->declaration=reinterpret_cast<IDirect3DVertexDeclaration9*>(&layout);
        auto packet=std::make_unique<Tape>();
        auto& tape=*packet;
        CHECK(tape.Init(8192));
        tape.controls=_mm_getcsr();
        tape.serial=74;
        tape.generation=3;
        tape.sky_geometry=pins;
        gfx::frames::capturing=&tape;
        unsigned begin=0,suffix=0,end=0;
        CHECK(tape.Push("BeginScene",[&](IDirect3DDevice9*) noexcept {
            CHECK(!begin++ && !suffix && !end);
            return S_OK;
        }));
        mw::Sky_Collection scope;
        scope.Begin(tape);
        auto* plan=tape.sky_pass;
        CHECK(plan);
        gfx::rigid::Pose pose{};
        pose.id=(9ull<<60)+5;
        pose.current={{1,0,0,6,0,1,0,8,0,0,1,10}};
        {
            mw::Capture capture(&pose,pose,&pose.current,1.f);
            capture.semantics=mw::World;
            float ref[3][16],identity[16];
            engine::math::Matrix_Translation(identity,0,0,0);
            mw::Snapshot::Project(pose.current,identity,identity,mw::World,ref);
            auto* data=static_cast<float*>(tape.Space(192));
            CHECK(data);
            std::memset(data,0,192);
            std::memcpy(data,ref[0],64);
            Mesh mesh{};
            mesh.sky=true;
            mesh.shared=pins.get();
            mesh.stride=24;
            mesh.low=8;
            mesh.high_first=247;
            mesh.high_count=4;
            mesh.constants=data;
            CHECK(plan->Record(tape,mesh,capture,&pose.current,identity,identity,
                               reinterpret_cast<std::byte*>(data),192));
            ++tape.result.sky_bindings;
        }
        Mesh fixed{};
        fixed.sky=true;
        fixed.shared=pins.get();
        fixed.stride=24;
        {
            ++pose.id;
            pose.current.row[3]=21.f;
            mw::Capture capture(&pose,pose,&pose.current,1.f);
            capture.applications=capture.world_flushes=1;
            capture.technique=0;
            D3DMATRIX world{};
            CHECK((gfx::sky_world::Upload{pose,1.f}.Expand(world)));
            gfx::sky_world::Flush flush(&pose,&pose.current,1.f,&capture.fixed,tape.serial);
            CHECK(gfx::sky_world::Flush::Record(tape,world));
            tape.fixed_vertex=true;
            Mesh mesh=fixed;
            CHECK(mw::Record_Fixed(tape,mesh,capture,&pose.current,false));
            ++plan->fixed;
            ++tape.result.sky_bindings;
        }
        if (fault==InvalidUpload) {
            // A rejected append still has a real fallback upload command.
            // The catalogue only admitted the first write.
            for (unsigned i=0;i<2;++i) {
                auto* bytes=static_cast<unsigned char*>(tape.Space(24));
                CHECK(bytes);
                const auto ordinal=tape.sky_uploads->Add(&vb,bytes,tape.count+1,0,24,
                    i ? D3DLOCK_NOOVERWRITE : D3DLOCK_DISCARD,false);
                CHECK(ordinal==1-i);
                std::memset(bytes,int(ordinal),24);
                CHECK(tape.Push("Upload",Sky_Upload{bytes,24,ordinal}));
            }
            CHECK(tape.sky_uploads->invalid && tape.sky_uploads->count==1);
        }
        // Fit the block header exactly but leave no space for its step array.
        if (fault==NoSpace) tape.optional_used=1024*1024-((sizeof(Tape::Sky_Block)+15u)&~std::size_t(15));
        const auto saved=tape.optional_used;
        scope.Close(true);
        auto* prepare=tape.Commands().head->next;
        CHECK(prepare && prepare->primary_only && prepare->next);
        if (fault==NoSpace) CHECK(tape.optional_used==saved && prepare->next->next);
        else if (fault!=InvalidUpload) CHECK(!prepare->next->next);
        CHECK(tape.Push("Suffix",[&,pin=pins->stream](IDirect3DDevice9*) noexcept {
            CHECK(pin.Get() && begin==1 && !end && !suffix++);
            return S_OK;
        }));
        CHECK(tape.Push("EndScene",[&](IDirect3DDevice9*) noexcept {
            CHECK(begin==1 && !end++);
            return S_OK;
        }));
        gfx::frames::capturing=nullptr;
        pins.reset();
        pose={};
        CHECK(!tape.malformed && vb.refs==3 && ib.refs==2 && layout.refs==2);
        const bool ready=fault==Normal || fault==FailedTransform;
        const bool failed=fault==Lost || fault==FailedTransform;
        Sky_Device device(nullptr,nullptr);
        device.second_fixed=true;
        device.frequency=fault==Instanced ? D3DSTREAMSOURCE_INDEXEDDATA|2u : 1u;
        device.frequency_status=fault==Lost ? D3DERR_DEVICELOST : S_OK;
        device.fail=fault==FailedTransform ? 5u : 0u;
        device.draw[0]={&plan->entries[0]->mesh,ready};
        device.draw[1]={&fixed,ready};
        tape.device=reinterpret_cast<IDirect3DDevice9*>(&device);
        auto playback=tape.Commands();
        std::thread worker([playback]() mutable { playback.Execute(); });
        worker.join();
        const auto& r=tape.result;
        const auto& stream=r.sky_sorted;
        CHECK(begin==1 && end==1 && suffix==unsigned(!failed));
        CHECK(r.errors==unsigned(failed) && (!failed || r.lost==D3DERR_DEVICELOST));
        CHECK(device.queries==unsigned(fault!=InvalidUpload && fault!=NoSpace));
        CHECK(device.transforms==unsigned(fault!=Lost));
        CHECK(device.next==(fault==Lost ? 0u : failed ? 1u : 2u));
        CHECK(r.sky_submitted==device.next && r.samples==device.next);
        CHECK(r.sky_fixed==unsigned(!failed) && r.sky_compiled==unsigned(ready));
        CHECK(r.sky_status==(ready ? Pass::Ready : fault==NoSpace ? Pass::Capacity : Pass::Fetch));
        CHECK(stream.fetch_error==(fault==InvalidUpload ? Cursor::Uploads :
              fault==Instanced || fault==Lost ? Cursor::Binding : Cursor::None));
        CHECK(stream.ready==ready && !stream.draws && !stream.runs && !stream.uploads && !stream.completed);
        CHECK(stream.transforms==unsigned(ready) && stream.steps==(ready ? 3u : 0u));
        CHECK(stream.executed==(fault==Normal ? 3u : fault==FailedTransform ? 1u : 0u));
        tape.Clear();
        CHECK(vb.refs==1 && ib.refs==1 && layout.refs==1);
    }
}

void Sky_Programs() {
    using Pass=mw::Sky_Pass;
    const auto old=std::exchange(gfx::frames::independent_registers,true);
    using Sorted=gfx::frames::Transparent_Pass;
    const bool was_enabled=std::exchange(Sorted::enabled,true);
    for (unsigned bad=0;bad<20;++bad) {
        Sky_Pin vertices,indices;
        auto* vb=reinterpret_cast<IDirect3DVertexBuffer9*>(&vertices);
        auto* ib=reinterpret_cast<IDirect3DIndexBuffer9*>(&indices);
        Tape tape;
        CHECK(tape.Init(8192));
        tape.begins=1;
        tape.serial=71;
        tape.generation=3;
        tape.controls=_mm_getcsr();
        tape.sky_geometry=std::make_shared<unsigned>(1);
        gfx::frames::capturing=&tape;
        if (bad==9) tape.optional_used=1024*1024;
        mw::Sky_Collection scope;
        scope.Begin(tape);
        auto* plan=tape.sky_pass;
        if (bad==9) {
            CHECK(!plan && tape.result.sky_status==Pass::Capacity && !tape.Commands().head);
            CHECK(tape.sky_collecting);
            scope.Close(true);
            CHECK(!tape.sky_collecting);
            gfx::frames::capturing=nullptr;
            continue;
        }
        CHECK(plan && tape.Commands().head && tape.Commands().head->primary_only);
        CHECK(tape.sky_uploads==&plan->sorted.uploads);
        tape.sky_uploads->managed.quad=ib;
        gfx::mesh_inputs::Pins pins{};
        for (unsigned j=0;j<2;++j) {
            gfx::rigid::Pose pair{};
            pair.id=(9ull<<60)+j;
            pair.previous={{1,0,0,2,0,1,0,4,0,0,1,6}};
            pair.current={{1,0,0,6,0,1,0,8,0,0,1,10}};
            float view[16],projection[16],ref[3][16];
            engine::math::Matrix_Translation(view,-8,3,6);
            engine::math::Matrix_Perspective_Fov_RH(projection,1.1f,1.65f,1,1000);
            Matrix rows;
            CHECK(pair.Interpolate(.25f,rows));
            mw::Capture capture(&pair,pair,&rows,.25f);
            capture.semantics=mw::Clip;
            mw::Snapshot::Project(rows,view,projection,mw::Clip,ref);
            auto* data=static_cast<float*>(tape.Space(192));
            std::memset(data,0,192);
            if (j) engine::math::Matrix_Transpose(data+32,ref[2]);
            else std::memcpy(data,ref[2],64);
            if (j && bad==1) std::memcpy(data,ref[2],64);
            if (j && bad==2) ++rows.row[3];
            Mesh mesh{};
            mesh.shared=&pins;
            mesh.sky=true;
            mesh.constants=data;
            mesh.low=8;
            mesh.high_first=247;
            mesh.high_count=4;
            ++tape.result.sky_bindings;
            if (j && bad==7) tape.optional_used=1024*1024;
            CHECK(plan->Record(tape,mesh,capture,&rows,view,projection,
                               reinterpret_cast<std::byte*>(data),192)==!(j && bad==7));
            if (bad<=2 || bad>=12) {
                // The second discard must invalidate the first range, even
                // when only the last vertex of the new allocation is missing.
                const unsigned bytes=24*(bad==17 && j ? 3u : 4u);
                auto* source=static_cast<unsigned char*>(tape.Space(bytes));
                CHECK(source);
                std::memset(source,int(j+1),bytes);
                const unsigned ordinal=tape.sky_uploads->Add(vb,source,tape.count+1,42*24,bytes,D3DLOCK_DISCARD,false);
                CHECK(ordinal==j+1);
                CHECK(tape.Push("Upload",Sky_Upload{source,bytes,ordinal}));
                // A valid-looking label must never admit an untyped closure.
                if (j && bad==19) CHECK(tape.Push("Upload",[](IDirect3DDevice9*) noexcept { return S_OK; }));
                Sorted sorted(8);
                D3DMATRIX matrix{};
                matrix._41=21.f+j;
                CHECK(Sorted::Transform(D3DTS_WORLD,&matrix));
                CHECK(Sorted::Fvf(0x142));
                CHECK(Sorted::Stream(0,vb,0,24));
                CHECK(Sorted::Indices(ib));
                CHECK(Sorted::Indexed(D3DPT_TRIANGLELIST,42,0,4,0,2));
                matrix._41=-100;
            }
            pair={};
            rows={};
            std::memset(view,0,sizeof view);
            std::memset(projection,0,sizeof projection);
        }
        if (bad==12) ++tape.draws; // Unclassified callback draw outside the typed stream.
        if (bad==13) tape.optional_used=1024*1024;
        if (bad==14) Pass::Interrupt(tape);
        if (bad==15) tape.endpoint_only=true;
        if (bad==16) Pass::Reject_Mesh(tape);
        if (bad==3) ++tape.result.sky_bindings;
        if (bad==8) ++tape.legacy_meshes;
        { mw::Sky_Collection nested; nested.Begin(tape); }
        CHECK(tape.sky_collecting && tape.sky_pass==plan);
        if (bad==10) ++gfx::frames::resource_revision;
        if (bad!=4) scope.Close(bad!=11);
        if (bad==10) --gfx::frames::resource_revision;
        if (bad!=4) {
            mw::Sky_Collection duplicate;
            duplicate.Begin(tape);
            CHECK(!tape.sky_pass && !tape.sky_collecting && tape.sky_claimed);
        }
        gfx::frames::capturing=nullptr;
        auto out=tape.Commands();
        if (bad==5) ++out.generation;
        if (bad==6) out.controls^=0x2000;
        Sky_Device initial(vb,ib);
        initial.frequency=bad==18 ? D3DSTREAMSOURCE_INDEXEDDATA|2u : 1u;
        CHECK(out.head->run(out,out.head,reinterpret_cast<IDirect3DDevice9*>(&initial))==S_OK);
        constexpr unsigned expected[]={Pass::Ready,Pass::Layout,Pass::Pose,Pass::Incomplete,
            Pass::Open,Pass::Identity,Pass::Identity,Pass::Capacity,Pass::Incomplete,
            Pass::Capacity,Pass::Identity,Pass::Identity,Pass::Untyped,Pass::Capacity,Pass::Nested,Pass::Identity,
            Pass::Incomplete,Pass::Fetch,Pass::Fetch,Pass::Untyped};
        CHECK(tape.result.sky_status==expected[bad]);
        if (!bad || bad==17 || bad==18) CHECK(out.head->next && !out.head->next->next);
        if (bad==19) CHECK(out.head->next && out.head->next->next);
        // A failure on the second entry must also leave the first upload native.
        for (unsigned j=0;j<plan->used;++j) {
            const auto& draw=*plan->entries[j];
            Device device{&draw.mesh,!bad};
            CHECK(draw.Submit(&device,tape.result)==S_OK && device.calls==4);
            Device failure{&draw.mesh,!bad,0,E_FAIL};
            CHECK(draw.Submit(&failure,tape.result)==E_FAIL);
        }
        CHECK(tape.result.sky_planned==plan->used && tape.result.sky_compiled==(bad ? 0u : 2u));
        CHECK(tape.result.sky_draws==tape.result.sky_compiled);
        if (bad<=2 || bad>=12) {
            for (unsigned fail:{0u,1u,2u,3u,4u}) {
                Sky_Device device(vb,ib);
                device.frequency=initial.frequency;
                device.fail=fail;
                for (unsigned j=0;j<2;++j) device.draw[j]={&plan->entries[j]->mesh,!bad};
                tape.result={};
                tape.device=reinterpret_cast<IDirect3DDevice9*>(&device);
                auto playback=tape.Commands();
                std::thread worker([playback]() mutable { playback.Execute(); });
                worker.join();
                const unsigned success=fail==1 ? 0u : fail==2 || fail==3 ? 1u : 2u;
                const auto& stream=tape.result.sky_sorted;
                CHECK(device.sorted==success && device.transforms==success);
                CHECK(stream.ready==!bad && stream.runs==(bad ? 0u : 2u) && stream.ops==(bad ? 0u : 10u));
                using Cursor=gfx::frames::sky_fetch::Cursor;
                CHECK(stream.fetch_error==(bad==17 ? Cursor::VertexRange : bad==18 ? Cursor::Binding : Cursor::None));
                CHECK(stream.completed==(bad ? 0u : success) && stream.uploads==(bad ? 0u : 2u));
                constexpr unsigned executed[]={6,0,3,2,5};
                CHECK(stream.steps==(bad ? 0u : 6u) && stream.executed==(bad ? 0u : executed[fail]));
                CHECK(stream.dynamic==stream.uploads && stream.quads==stream.dynamic && !stream.indexed && !stream.screen);
                CHECK(stream.draws==(bad ? 0u : 2u));
                CHECK(stream.issued==(bad ? 0u : success-unsigned(fail>=3)) && stream.issued==stream.submitted);
                CHECK(bool(stream.first)==bool(stream.issued) && stream.last>=stream.first);
                CHECK(tape.result.thread!=GetCurrentThreadId() && tape.result.sky_status==expected[bad]);
                CHECK(device.next==success && tape.result.sky_submitted==success);
                CHECK(tape.result.sky_compiled==(bad ? 0u : success));
                CHECK(fail ? tape.result.errors==1 && tape.result.lost==D3DERR_DEVICELOST : !tape.result.errors);
            }
        }
        tape.Clear();
        CHECK(!tape.sky_pass && !tape.sky_collecting && !tape.sky_claimed && !tape.result.sky_status);
        CHECK(!tape.sky_uploads && vertices.refs==1 && indices.refs==1);
    }
    Sky_Block_Guards();
    Sorted::enabled=was_enabled;
    {
        Tape tape;
        CHECK(tape.Init(4096));
        gfx::frames::capturing=&tape;
        auto start=[&](unsigned id) {
            tape.serial=id;
            tape.sky_geometry=std::make_shared<unsigned>(id);
        };
        start(82);
        mw::Sky_Collection prior;
        prior.Begin(tape);
        CHECK(tape.sky_collecting && tape.sky_pass);
        // Prefix consumed during a callback. The same tape address is
        // already recording a different scene when that callback returns.
        tape.Clear();
        start(83);
        {
            mw::Sky_Collection next;
            next.Begin(tape);
            auto* plan=tape.sky_pass;
            prior.Close(true);
            CHECK(plan && tape.sky_collecting && tape.sky_pass==plan && plan->status==Pass::Open);
        }
        CHECK(!tape.sky_collecting && !tape.sky_pass);
        auto out=tape.Commands();
        CHECK(out.head->run(out,out.head,nullptr)==S_OK && out.result.sky_status==Pass::Identity);
        gfx::frames::capturing=nullptr;
    }
    gfx::frames::independent_registers=old;
}

void Entire_Upload() {
    Tape tape;
    CHECK(tape.Init(1024));
    tape.serial=8;
    tape.controls=_mm_getcsr();
    gfx::frames::capturing=&tape;
    gfx::rigid::Pose pair{};
    pair.id=7;
    pair.current={{1,0,0,6,0,1,0,8,0,0,1,10}};
    mw::Capture capture(&pair,pair,&pair.current,1);
    capture.semantics=mw::World;
    float expected[16];
    engine::math::Matrix_Translation(expected,6,8,10);
    auto* data=static_cast<std::byte*>(tape.Space(64));
    std::memcpy(data,expected,64);
    Mesh mesh{};
    mesh.constants=reinterpret_cast<const float*>(data);
    mesh.low=4;
    auto* cmd=mw::Record_Pose(tape,mesh,capture,&pair.current,expected,expected,data,64);
    CHECK(cmd && !cmd->mesh.constants && !cmd->mesh.table && !cmd->previous);
    gfx::frames::capturing=nullptr;
    float output[16];
    CHECK(cmd->Expand(output) && !std::memcmp(output,expected,64));
}
void Fixed_Sky() {
    namespace sw=gfx::sky_world;
    struct Transform_Device {
        D3DMATRIX expected;
        HRESULT status;
        HRESULT SetTransform(D3DTRANSFORMSTATETYPE kind,const D3DMATRIX* actual) {
            CHECK(kind==D3DTS_WORLD && !std::memcmp(&expected,actual,sizeof expected));
            return status;
        }
    };
    for (float alpha:{0.f,.25f,1.f}) {
        Tape tape;
        CHECK(tape.Init(4096));
        tape.serial=141;
        tape.controls=_mm_getcsr();
        auto ok=[](IDirect3DDevice9*) noexcept { return S_OK; };
        CHECK(tape.Push("BeginScene",ok));
        tape.sky_geometry=std::make_shared<unsigned>(1);
        gfx::frames::capturing=&tape;
        gfx::rigid::Pose pose{};
        pose.id=(9ull<<60)|27;
        pose.previous={{1,0,0,2,0,1,0,4,0,0,1,6}};
        pose.current={{1,0,0,6,0,1,0,8,0,0,1,10}};
        Matrix sample=pose.current;
        if (alpha!=1.f) CHECK(pose.Interpolate(alpha,sample));
        mw::Capture capture(&pose,pose,&sample,alpha);
        capture.applications=capture.world_flushes=1;
        capture.technique=0;
        float ref[3][16];
        mw::Snapshot::Project(sample,nullptr,nullptr,mw::World,ref);
        D3DMATRIX matrix;
        std::memcpy(&matrix,ref[0],64);
        auto record=[&](unsigned serial) {
            sw::Flush flush(&pose,&sample,alpha,&capture.fixed,serial);
            return sw::Flush::Record(tape,matrix);
        };
        CHECK(!record(142));
        matrix.m[0][3]=1;
        CHECK(!record(141));
        matrix.m[0][3]=0;
        const auto used=tape.used;
        tape.used=4096;
        CHECK(!record(141) && !capture.fixed);
        tape.used=used;
        CHECK(record(141) && capture.fixed);
        Mesh mesh{};
        gfx::mesh_inputs::Pins pins;
        mesh.sky=true;
        mesh.shared=&pins;
        CHECK(!mw::Record_Fixed(tape,mesh,capture,&sample,false));
        tape.fixed_vertex=true;
        CHECK(!mw::Record_Fixed(tape,mesh,capture,&sample,true));
        CHECK(!sw::Flush::Record(tape,matrix));
        CHECK(!mw::Record_Fixed(tape,mesh,capture,&sample,false));
        CHECK(record(141));
        CHECK(mw::Record_Fixed(tape,mesh,capture,&sample,false));
        Transform_Device device{matrix,S_OK};
        pose={};
        sample={};
        CHECK(capture.fixed->Submit(&device)==S_OK);
        device.status=D3DERR_DEVICELOST;
        CHECK(capture.fixed->Submit(&device)==D3DERR_DEVICELOST);
        CHECK(tape.Push("EndScene",ok) && !tape.malformed);
        gfx::frames::capturing=nullptr;
        // Two ordered uploads precede this draw. Failing either must
        // suppress it and preserve the device-loss result through EndScene.
        struct Playback_Device {
            void** table=slots;
            void* slots[88]{};
            D3DMATRIX expected;
            unsigned writes=0,fail=0,draws=0;
            static HRESULT STDMETHODCALLTYPE World(Playback_Device* d,D3DTRANSFORMSTATETYPE state,
                                                    const D3DMATRIX* rows) {
                CHECK(state==D3DTS_WORLD && !std::memcmp(rows,&d->expected,sizeof *rows));
                return ++d->writes==d->fail ? D3DERR_DEVICELOST : S_OK;
            }
            static HRESULT STDMETHODCALLTYPE Declaration(Playback_Device* d,IDirect3DVertexDeclaration9*) {
                CHECK(d->writes==2 && !d->fail);
                return S_OK;
            }
            static HRESULT STDMETHODCALLTYPE Draw(Playback_Device* d,D3DPRIMITIVETYPE,INT,UINT,UINT,UINT,UINT) {
                ++d->draws;
                return S_OK;
            }
        } real;
        real.expected=matrix;
        real.fail=alpha==1.f ? 0 : alpha==0.f ? 1 : 2;
        real.slots[44]=reinterpret_cast<void*>(&Playback_Device::World);
        real.slots[87]=reinterpret_cast<void*>(&Playback_Device::Declaration);
        real.slots[82]=reinterpret_cast<void*>(&Playback_Device::Draw);
        tape.device=reinterpret_cast<IDirect3DDevice9*>(&real);
        tape.Execute();
        CHECK(real.writes==(real.fail ? real.fail : 2));
        CHECK(real.draws==unsigned(!real.fail) && tape.result.sky_fixed==real.draws &&
              tape.result.sky_submitted==real.draws && tape.result.sky_draws==real.draws);
        CHECK(real.fail ? tape.result.errors==1 && tape.result.failure==D3DERR_DEVICELOST &&
              tape.result.lost==D3DERR_DEVICELOST : !tape.result.errors);
        tape.Clear();
        CHECK(!tape.fixed_vertex && !tape.sky_transform);
    }
    mw::Sky_Fixed_Draw draw{};
    draw.id=9ull<<60;
    draw.mesh.low=4;
    draw.mesh.high_first=72;
    draw.mesh.high_count=24;
    float upload[112]{};
    draw.mesh.constants=upload;
    Tape::Result stats{};
    Device device{&draw.mesh,false,0,D3DERR_DEVICELOST};
    CHECK(FAILED(draw.Submit(&device,stats)) && !stats.sky_fixed && !stats.sky_draws);
    device.calls=0;
    device.status=S_OK;
    CHECK(SUCCEEDED(draw.Submit(&device,stats)) && stats.sky_fixed==1 && stats.sky_draws==1);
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
    Worker_Layout();
    Retime_Cases();
    View_Cases();
    Source_Cases();
    Compact_Cases();
    Fresh_Endpoints();
    Sky_Commands();
    Sky_Programs();
    Fixed_Sky();
    Entire_Upload();
    Storage();
    std::puts("Mesh pose reconstruction, resampling, register restoration and arena fallback passed");
}
