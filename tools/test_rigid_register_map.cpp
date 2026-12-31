// Link with src/game/anim/matrix_math.cpp. No graphics device is needed.
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include "game/render/rigid_register_map.hpp"
#include "game/render/view_mesh.hpp"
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
    data[12]=pose.inputs.eye[0]-x; data[13]=pose.inputs.eye[1]-y;
    data[14]=pose.inputs.eye[2]-z; data[15]=1;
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

void Translated(const mw::Mapped_Draw& draw,bool transpose,float alpha) {
    using Tape=gfx::frames::Tape;
    auto owned=std::make_unique<Tape>();
    auto& destination=*owned;
    CHECK(destination.Init(4096));
    destination.serial=75;
    destination.controls=_mm_getcsr();
    auto pair=draw.pair;
    Snapshot camera;
    CHECK(draw.Base(camera));
    const auto projection=camera.projection[0];
    camera.view[12]-=3;
    camera.view[13]+=1;
    camera.inputs.eye[0]+=3;
    camera.inputs.eye[1]-=1;
    if (alpha==1) camera.sampled=pair.current;
    else CHECK(pair.Interpolate(alpha,camera.sampled));
    const auto target=camera.sampled;
    Mesh fresh=draw.mesh;
    Upload expected,producer;
    Snapshot prior;
    CHECK(draw.Build(prior,expected));
    expected[16]=-21; expected[43]=-0.f;
    if (camera.inputs.light_lanes==3) expected[39]=47;
    Encode(expected,camera,transpose);
    auto* upload=static_cast<float*>(destination.Space(sizeof(Upload)));
    CHECK(upload);
    std::memcpy(producer,expected,sizeof producer);
    std::memcpy(upload,producer,sizeof producer);
    fresh.constants=upload;
    mw::Capture capture(&fresh,pair,&camera.sampled,alpha);
    capture.serial=destination.serial;
    capture.grouped=capture.observe=true;
    capture.semantics=camera.semantics;
    capture.inputs=camera.inputs;
    auto rows=target;
    auto bind=[&](mw::Mapped_View& cmd) {
        cmd.source=&draw;
        return cmd.Capture_View(destination,fresh,capture,&rows,camera.view,camera.projection);
    };
    auto reject=[&] {
        mw::Mapped_View bad{};
        CHECK(!bind(bad));
    };
    // Only the consumer verifies dynamic registers. It must submit the
    // original bytes on mismatch and never claim a reconstructed pose.
    auto fallback=[&] {
        mw::Mapped_View cmd{};
        CHECK(bind(cmd));
        Upload native;
        std::memcpy(native,upload,sizeof native);
        rows=camera.sampled=target;
        for (HRESULT status:{D3DERR_DEVICELOST,S_OK}) {
            Device device{native,status};
            CHECK(cmd.Submit(&device,destination.Commands())==status && device.draws==1);
            const auto& stats=destination.result;
            const unsigned success=unsigned(SUCCEEDED(status));
            CHECK(stats.view_meshes==success && stats.world_rejected==success &&
                  stats.mapped_view_fallback==success);
            CHECK(!stats.mapped_view_draws && !stats.mapped_view_moved &&
                  !stats.view_poses && !stats.view_moved && !stats.world_draws &&
                  !stats.tick_worlds && !stats.derived_worlds && !stats.independent_views &&
                  !stats.independent_moved && !stats.independent_at && !destination.points);
            CHECK(!std::memcmp(native,upload,sizeof native));
        }
        destination.result={};
    };
    for (unsigned at:{3u,12u,20u,36u,35u,39u}) {
        if (at==39 && camera.inputs.light_lanes==3) continue;
        upload[at]+=1;
        fallback();
        upload[at]=expected[at];
    }
    upload[1]=-0.f; fallback(); upload[1]=expected[1];
    rows.row[3]+=1;
    reject();
    camera.sampled=rows;
    fallback();
    fresh.constants=nullptr; reject();
    fresh.constants=producer; reject();
    fresh.constants=upload;
    const auto retained=destination.used;
    CHECK(destination.Space(16));
    reject();
    destination.used=retained;
    capture.inputs.light_lanes=7-camera.inputs.light_lanes; reject(); capture.inputs=camera.inputs;
    ++pair.laser; reject(); pair=draw.pair;
    ++pair.id; reject(); pair=draw.pair;
    pair.previous.row[3]+=1; reject(); pair=draw.pair;
    pair.current.row[7]+=1; reject(); pair=draw.pair;
    ++fresh.stride; reject(); --fresh.stride;
    --capture.serial; reject(); ++capture.serial;
    capture.semantics|=mw::Fixed_Pose; reject(); capture.semantics=camera.semantics;
    camera.projection[0]+=1; reject(); camera.projection[0]=projection;
    for (float invalid:{draw.alpha,.25f,1.1f,std::numeric_limits<float>::quiet_NaN()}) {
        capture.alpha=invalid;
        reject();
    }
    capture.alpha=alpha;
    mw::Mapped_View cmd{};
    CHECK(bind(cmd));
    CHECK(!std::memcmp(upload,expected,sizeof(Upload)));

    // Exercise publication and rollback through the actual two-tape path.
    // The compact entry is the only candidate, so on admission failure
    // the caller must still be able to submit the original upload.
    auto prior_tape=std::make_unique<Tape>();
    auto& src=*prior_tape;
    CHECK(src.Init(4096));
    src.serial=destination.serial-1;
    src.controls=destination.controls;
    src.offer=true;
    src.mesh_index=src.Optional<mw::Library>();
    auto* stored=src.Store("DrawMesh",draw);
    CHECK(stored);
    mw::Mapped_Index::Publish(src,*stored);
    src.offer=false;
    for (unsigned capacity:{unsigned(sizeof(Upload)),4096u}) {
        auto next=std::make_unique<Tape>();
        auto& dst=*next;
        CHECK(dst.Init(capacity));
        dst.serial=destination.serial;
        dst.controls=destination.controls;
        dst.view_source=&src;
        dst.view_open=true;
        auto* storage=static_cast<float*>(dst.Space(sizeof(Upload)));
        CHECK(storage);
        std::memcpy(storage,producer,sizeof producer);
        fresh.constants=storage;
        auto share=[&](std::size_t reserved=sizeof(Upload)) {
            return mw::Share(dst,fresh,&capture,&camera.sampled,camera.view,camera.projection,storage,reserved);
        };
        auto intact=[&] {
            CHECK(!dst.count && !dst.view_camera && !dst.result.mapped_view_expected);
            CHECK(dst.Last_Reservation(storage,sizeof(Upload)) && !std::memcmp(storage,expected,sizeof expected));
        };
        src.result.mapped_expected=src.result.mapped_draws=0;
        CHECK(!share());
        src.result.mapped_expected=1;
        CHECK(!share());
        src.result.mapped_draws=1;
        CHECK(!share(sizeof(Upload)-16));
        fresh.constants=upload; CHECK(!share()); fresh.constants=storage;
        ++src.generation; CHECK(!share()); --src.generation;
        intact();
        dst.optional_used=1024*1024;
        CHECK(!share() && dst.optional_used==1024*1024);
        intact();
        dst.optional_used=0;
        if (capacity==sizeof(Upload)) {
            CHECK(!share() && !dst.optional_used && dst.result.mapped_capacity==1);
            intact();
            continue;
        }
        const auto used=dst.used;
        CHECK(dst.Space(16) && !share() && dst.used==used+16 && !dst.optional_used);
        dst.used=used;
        intact();
        CHECK(share() && dst.result.mapped_view_expected==1 && dst.draws==1 && dst.meshes==1);
        CHECK(dst.used>sizeof(Upload) && !std::memcmp(storage,expected,sizeof expected));
    }
    src.Clear();

    // Leave the earlier tape intact but invalidate every fresh input.
    pair={}; camera={}; fresh={}; capture.inputs={}; capture.alpha=0;
    rows={}; std::memset(producer,0xcd,sizeof producer);
    for (HRESULT status:{D3DERR_DEVICELOST,S_OK}) {
        Device device{expected,status};
        CHECK(cmd.Submit(&device,destination.Commands())==status && device.draws==1);
        const unsigned success=unsigned(SUCCEEDED(status));
        CHECK(!destination.result.mapped_view_fallback && !destination.result.world_rejected);
        CHECK(destination.result.view_meshes==success && destination.result.view_poses==success &&
              destination.result.world_draws==success && destination.result.view_moved==success);
        CHECK(!std::memcmp(upload,expected,sizeof expected));
        CHECK(destination.result.mapped_view_draws==success);
        CHECK(destination.result.mapped_view_moved==success);
        CHECK(destination.result.independent_views==(draw.own ? success : 0));
        CHECK(destination.result.independent_moved==destination.result.independent_views);
        CHECK(destination.points==success);
        if (success) {
            const auto& receipt=destination.receipts[0];
            CHECK(receipt.id==draw.pair.id && receipt.at>0);
            for (unsigned i=0;i<3;++i) CHECK(receipt.xyz[i]==target.row[4*i+3]);
        }
    }
}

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
    CHECK(built.alpha==draw.alpha && built.observe);
    CHECK(!built.output.payload && !built.output.registers);
    Device first{source,S_OK};
    gfx::frames::Tape::Result stats{};
    CHECK(draw.Submit(&first,stats)==S_OK && first.draws==1 && first.uploads==2);
    CHECK(stats.mapped_draws==1 && stats.source_draws==1 &&
          stats.tick_worlds==1 && stats.object_draws==1);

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
        CHECK(draw.Submit(&device,target)==hr);
        gfx::frames::sample_result=nullptr;
        gfx::frames::sample_alpha=-1.f;
        CHECK(device.draws==1 && device.uploads==6 && !std::memcmp(device.values,source,sizeof source));
        CHECK(!target.world_rejected && target.retimed_worlds==unsigned(SUCCEEDED(hr)));
        CHECK(target.mapped_samples==target.retimed_worlds && target.mapped_retimed==target.retimed_worlds);
    }
    Translated(draw,transpose,.75f);
    Translated(draw,transpose,1.f);
    Device untouched{source,S_OK};
    draw.alpha=1;
    CHECK(!draw.Build(built,packed) && draw.Submit(&untouched,stats)==D3DERR_INVALIDCALL);
    draw.alpha=.5f;
    draw.map={};
    CHECK(!draw.Build(built,packed) && draw.Submit(&untouched,stats)==D3DERR_INVALIDCALL);
    CHECK(!untouched.uploads && !untouched.draws && stats.mapped_draws==1 &&
          stats.world_draws==1 && !std::memcmp(mesh.constants,original,sizeof original));
}

void Independent(const Snapshot& pose,const Mesh& layout,const Upload& original,bool transpose) {
    using Tape=gfx::frames::Tape;
    const auto saved=std::exchange(gfx::frames::share_assets,true);
    constexpr unsigned exact=44,wrong_pose=45;
    auto run=[&](unsigned capacity,unsigned mismatch,HRESULT status) {
        auto owner=std::make_unique<Tape>();
        auto& tape=*owner;
        CHECK(tape.Init(capacity));
        tape.serial=74;
        tape.controls=_mm_getcsr();
        tape.Start_World(pose.alpha);
        auto pins=std::make_shared<gfx::mesh_inputs::Pins>();
        std::weak_ptr<gfx::mesh_inputs::Pins> lifetime=pins;
        tape.geometry_page=pins;
        Mesh mesh=layout;
        mesh.shared=pins.get();
        Upload native;
        std::memcpy(native,original,sizeof native);
        if (mismatch<exact) native[mismatch]+=1;
        auto* storage=static_cast<float*>(tape.Space(sizeof native));
        CHECK(storage);
        std::memcpy(storage,native,sizeof native);
        mesh.constants=storage;
        Snapshot input=pose;
        if (mismatch==wrong_pose) input.sampled.row[3]+=1;
        mw::Capture capture(&mesh,input.endpoints,&input.sampled,input.alpha);
        capture.serial=tape.serial;
        capture.semantics=input.semantics;
        capture.inputs=input.inputs;
        capture.grouped=capture.observe=true;
        const auto record=[&] {
            return mw::Record_Independent(tape,mesh,capture,&input.sampled,input.view,input.projection,storage);
        };
        const auto& stats=tape.result;
        const auto& resolution=stats.source_resolution;
        auto reasons=[&] {
            return resolution.pose+resolution.clip+resolution.object+resolution.registers;
        };
        auto intact=[&] {
            CHECK(!tape.pose_camera && !tape.count && !tape.mesh_index);
            CHECK(!stats.independent_expected && !stats.mapped_expected);
            CHECK(!resolution.native && !resolution.packed && !reasons());
            CHECK(tape.Last_Reservation(storage,sizeof native) && !std::memcmp(storage,native,sizeof native));
        };
        ++capture.serial; CHECK(!record()); --capture.serial;
        mesh.constants=native; CHECK(!record()); mesh.constants=storage;
        intact();
        tape.optional_used=1024*1024;
        CHECK(!record() && tape.optional_used==1024*1024);
        tape.optional_used=0;
        intact();
        if (capacity<=sizeof native+32) {
            CHECK(!record() && !tape.optional_used);
            intact();
            return;
        }
        const auto used=tape.used;
        CHECK(tape.Space(16) && !record() && tape.used==used+16 && !tape.optional_used);
        tape.used=used;
        intact();

        auto* source=record();
        CHECK(source && tape.count==1 && tape.meshes==1 && stats.independent_expected==1 &&
              stats.mapped_expected==1 && !stats.independent_draws && !stats.mapped_draws);
        CHECK(resolution.native==sizeof native && !resolution.packed && !reasons());
        CHECK(!std::memcmp(storage,native,sizeof native));
        auto* library=static_cast<mw::Library*>(tape.mesh_index);
        CHECK(library && library->mapped);
        auto find=[&] { return library->mapped->Find(layout,pose.endpoints.id); };
        CHECK(!find());
        tape.Close_World();

        // The queued command can only rely on tape-owned copies and pins.
        input={}; mesh={}; capture.inputs={}; capture.alpha=0; pins.reset();
        CHECK(!lifetime.expired());
        Device first{native,status};
        CHECK(source->Submit(&first,tape.result)==status && first.draws==1 && first.uploads==2);
        Device retry{native,S_OK};
        CHECK(source->Submit(&retry,tape.result)==D3DERR_INVALIDCALL && !retry.draws && !retry.uploads);
        CHECK(!std::memcmp(storage,native,sizeof native) && resolution.native==sizeof native);
        const unsigned ready=unsigned(mismatch==exact && SUCCEEDED(status));
        CHECK(stats.independent_draws==ready && stats.mapped_draws==ready &&
              stats.source_draws==ready && stats.object_draws==ready && stats.world_draws==ready);
        CHECK(resolution.packed==32*ready);
        CHECK(reasons()==unsigned(mismatch!=exact));
        if (mismatch==wrong_pose) CHECK(resolution.pose==1);
        if (mismatch==20) CHECK(resolution.clip==1);

        const auto* cmd=find();
        if (!ready) {
            CHECK(!cmd);
            if (FAILED(status)) {
                Tape::Result sample{};
                gfx::frames::sample_result=&sample;
                gfx::frames::sample_alpha=.75f;
                Device untouched{native,S_OK};
                CHECK(FAILED(source->Submit(&untouched,sample)));
                gfx::frames::sample_result=nullptr;
                gfx::frames::sample_alpha=-1.f;
                CHECK(!untouched.uploads && !untouched.draws && !sample.mapped_samples && !find());
            }
        } else {
            CHECK(cmd && cmd->own && !cmd->base && cmd->mesh.constants && cmd->mesh.constants!=storage);
            CHECK(!std::memcmp(cmd->mesh.constants,original+16,16) &&
                  !std::memcmp(cmd->mesh.constants+4,original+40,16));
            // Reuse reads the resolved source and restores the original
            // registers even after device loss during a later sample.
            Snapshot next=pose;
            CHECK(next.endpoints.Interpolate(.75f,next.sampled));
            Upload later;
            std::memcpy(later,original,sizeof later);
            Encode(later,next,transpose);
            for (HRESULT hr:{D3DERR_DEVICELOST,S_OK}) {
                Tape::Result sample{};
                gfx::frames::sample_result=&sample;
                gfx::frames::sample_alpha=.75f;
                Device device{later,hr};
                CHECK(source->Submit(&device,sample)==hr);
                gfx::frames::sample_result=nullptr;
                gfx::frames::sample_alpha=-1.f;
                CHECK(device.draws==1 && device.uploads==6 && !std::memcmp(device.values,original,sizeof original));
                CHECK(sample.mapped_samples==unsigned(SUCCEEDED(hr)) &&
                      sample.mapped_retimed==sample.mapped_samples && sample.retimed_worlds==sample.mapped_samples);
                CHECK(find()==cmd && stats.independent_draws==1 && stats.mapped_draws==1);
                CHECK(!reasons() && resolution.packed==32 && !std::memcmp(storage,native,sizeof native));
            }
            Translated(*cmd,transpose,.75f);
            Translated(*cmd,transpose,1.f);
        }
        tape.Clear();
        CHECK(lifetime.expired() && !tape.mesh_index && !tape.pose_camera && !tape.count);
    };
    run(sizeof(Upload),exact,S_OK);
    run(sizeof(Upload)+32,exact,S_OK); // The output fits but its command does not.
    run(4096,20,D3DERR_DEVICELOST);
    run(4096,exact,D3DERR_DEVICELOST);
    for (unsigned mismatch:{3u,12u,20u,36u,wrong_pose,exact}) run(4096,mismatch,S_OK);
    gfx::frames::share_assets=saved;
}

void Worker_View(const Snapshot& base,const Mesh& mesh,bool transpose,float alpha) {
    gfx::frames::Tape output;
    output.serial=82;
    output.controls=_mm_getcsr();
    mw::Draw source{mesh,&base};
    Snapshot next=base;
    next.view[12]-=5;
    next.inputs.eye[0]+=5;
    if (alpha==1) next.sampled=base.endpoints.current;
    else CHECK(base.endpoints.Interpolate(alpha,next.sampled));
    Upload fresh,delta,prior;
    std::memcpy(prior,mesh.constants,sizeof prior);
    std::memcpy(fresh,prior,sizeof fresh);
    Encode(fresh,next,transpose);
    if (next.inputs.light_lanes==3) fresh[39]=-0.f;
    fresh[40]=-99.f;
    mw::Capture capture(&mesh,base.endpoints,&next.sampled,alpha);
    capture.serial=output.serial;
    capture.observe=true;
    capture.semantics=base.semantics;
    capture.inputs=next.inputs;
    mw::Projected_View view{{&source,delta}};
    auto bind=[&]{return view.Capture_View(output,capture,&next.sampled,next.view,next.projection);};
    capture.semantics|=mw::Fixed_Pose;
    CHECK(!bind());
    capture.semantics=base.semantics;
    capture.inputs.light_lanes=7-base.inputs.light_lanes;
    CHECK(!bind());
    capture.inputs=next.inputs;
    --capture.serial; CHECK(!bind()); ++capture.serial;
    CHECK(bind());
    // The caller can discard its native inputs before any graphics work.
    next.view[12]=100;
    next.sampled.row[7]=-1;
    capture.inputs.eye[0]=-1;
    auto run=[&](bool exact,HRESULT status=S_OK) {
        output.result={};
        output.points=0;
        std::memset(view.native.mask,0,sizeof view.native.mask);
        view.native.Pack(fresh,delta);
        Device device{fresh,status};
        CHECK(view.Submit(&device,output.Commands())==status && device.draws==1);
        const auto ok=SUCCEEDED(status);
        CHECK(output.result.projected_submitted==unsigned(ok));
        CHECK(output.result.projected_exact==unsigned(ok && exact));
        CHECK(output.result.projected_fallback==unsigned(ok && !exact));
        CHECK(output.result.projected_moved==unsigned(ok && exact));
        CHECK(output.points==unsigned(ok && exact));
        CHECK(bool(output.result.projected_at)==bool(output.points));
        CHECK(!std::memcmp(mesh.constants,prior,sizeof prior));
    };
    run(true);
    run(true,D3DERR_DEVICELOST);
    for (unsigned i:{3u,12u,22u,37u}) {
        const float saved=fresh[i];
        fresh[i]+=1;
        run(false);
        fresh[i]=saved;
    }
    view.expected.row[3]+=1;
    run(false);
    view.expected.row[3]-=1;
    run(true);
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
    Independent(pose,mesh,expected,transpose);
    Worker_View(pose,mesh,transpose,.75f);
    Worker_View(pose,mesh,transpose,1.f);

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
    std::puts("Rigid register placement, split uploads, mapped draws, translated views, retiming, restoration and rejection passed");
}
