// Standalone x64 C++20. Link src/game/anim/matrix_math.cpp.
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include "game/render/view_mesh.hpp"
#include <array>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <memory>

namespace {
namespace gfx=engine::graphics;
namespace mw=gfx::mesh_world;
using gfx::frames::Mesh;
using gfx::frames::Tape;
using gfx::rigid::Matrix;
using Upload=std::array<float,80>;

void Check(bool ok,int line) {
    if (ok) return;
    std::fprintf(stderr,"Variable channels check failed at line %d\n",line);
    std::abort();
}
#define CHECK(x) Check(bool(x),__LINE__)

// Low c0..7 and high c243..254. Both the inherited high tail and the
// unrelated fourth component sharing a float3 light must survive a retime.
struct Device {
    const Upload& expected;
    HRESULT status=S_OK;
    unsigned draws=0,restores=0;
    float physical[256*4]{};
    HRESULT SetIndices(IDirect3DIndexBuffer9*) { std::abort(); }
    HRESULT SetStreamSource(UINT,IDirect3DVertexBuffer9*,UINT,UINT) { std::abort(); }
    HRESULT SetVertexDeclaration(IDirect3DVertexDeclaration9*) { return S_OK; }
    HRESULT SetVertexShaderConstantF(UINT first,const float* values,UINT count) {
        CHECK(count && ((first<8 && count<=8-first) || (first>=243 && first<255 && count<=255-first)));
        std::memcpy(physical+first*4,values,count*16);
        restores+=draws!=0;
        return S_OK;
    }
    void Verify(const Upload& data) const {
        CHECK(!std::memcmp(physical,data.data(),8*16));
        CHECK(!std::memcmp(physical+4*243,data.data()+32,12*16));
    }
    HRESULT DrawIndexedPrimitive(D3DPRIMITIVETYPE,INT,UINT,UINT,UINT,UINT) {
        CHECK(!draws++);
        Verify(expected);
        return status;
    }
};

// Exercise Tape::Execute, including the real closed block and inline
// partial paths, using only the D3D9 slots this draw is allowed to reach.
struct Shim {
    void** vptr=slots;
    void* slots[119]{};
    Device* device=nullptr;
    UINT vertices=0,triangles=0;
    Shim() {
        slots[104]=reinterpret_cast<void*>(&Indices);
        slots[100]=reinterpret_cast<void*>(&Stream);
        slots[87]=reinterpret_cast<void*>(&Declare);
        slots[94]=reinterpret_cast<void*>(&Constants);
        slots[82]=reinterpret_cast<void*>(&Draw);
    }
    static HRESULT STDMETHODCALLTYPE Indices(Shim*,IDirect3DIndexBuffer9*) { return S_OK; }
    static HRESULT STDMETHODCALLTYPE Stream(Shim*,UINT,IDirect3DVertexBuffer9*,UINT,UINT) { return S_OK; }
    static HRESULT STDMETHODCALLTYPE Declare(Shim*,IDirect3DVertexDeclaration9*) { return S_OK; }
    static HRESULT STDMETHODCALLTYPE Constants(Shim* d,UINT first,const float* data,UINT count) {
        return d->device->SetVertexShaderConstantF(first,data,count);
    }
    static HRESULT STDMETHODCALLTYPE Draw(Shim* d,D3DPRIMITIVETYPE mode,INT a,UINT b,UINT c,UINT e,UINT f) {
        d->vertices=c;
        d->triangles=f;
        return d->device->DrawIndexedPrimitive(mode,a,b,c,e,f);
    }
};

// Independent native reference for a rigid translation. The source and
// translated view use different eye inputs and different static constants.
Upload Reference(const mw::Snapshot& p,const Matrix& rows,bool transpose) {
    Upload data{};
    for (unsigned i=0;i<data.size();++i) data[i]=float(300+i);
    const float x=rows.row[3],y=rows.row[7],z=rows.row[11];
    float world[16],wv[16],clip[16];
    engine::math::Matrix_Translation(world,x,y,z);
    engine::math::Matrix_Multiply(wv,world,p.view);
    engine::math::Matrix_Multiply(clip,wv,p.projection);
    auto store=[&](unsigned at,const float* matrix,bool flip) {
        if (flip) engine::math::Matrix_Transpose(data.data()+4*at,matrix);
        else std::memcpy(data.data()+4*at,matrix,64);
    };
    if (p.semantics&mw::World) {
        if (transpose) std::memcpy(data.data(),rows.row,48);
        else store(0,world,false);
    }
    if (p.semantics&mw::World_View) store(4,wv,!transpose);
    if (p.semantics&mw::Clip) store(10,clip,transpose);
    if (p.semantics&mw::Eye) {
        data[56]=p.inputs.eye[0]-x;
        data[57]=p.inputs.eye[1]-y;
        data[58]=p.inputs.eye[2]-z;
        data[59]=1;
    }
    if (p.semantics&mw::Light) {
        const float a=p.inputs.light[0]-x,b=p.inputs.light[1]-y,c=p.inputs.light[2]-z;
        const float length=std::sqrt(((a*a+b*b)+c*c)+1);
        data[60]=a/length;
        data[61]=b/length;
        data[62]=c/length;
        data[63]=p.inputs.light_lanes==4 ? 1/length : -0.f;
    }
    return data;
}

void Projected(const mw::Draw& source,bool transpose,bool corrupt,bool changed=true) {
    auto destination=std::make_unique<Tape>();
    destination->serial=52;
    destination->controls=_mm_getcsr();
    auto fresh=*source.pose;
    fresh.view[12]-=3;
    fresh.inputs.eye[0]+=3;
    CHECK(fresh.endpoints.Interpolate(.75f,fresh.sampled));
    auto expected=Reference(fresh,fresh.sampled,transpose);
    if (changed) {
        expected[79]=-53.f;
        if (fresh.inputs.light_lanes==3) expected[63]=31.f;
    }
    if (corrupt) {
        // The eye still exists and is unique, but moved to another register.
        std::memcpy(expected.data()+72,expected.data()+56,16);
        expected[56]+=1.f;
    }
    Upload delta{};
    mw::Projected_View view{{&source,delta.data(),{},false,false}};
    {
        mw::Capture capture(&fresh,fresh.endpoints,&fresh.sampled,.75f);
        capture.serial=destination->serial;
        capture.observe=capture.grouped=true;
        capture.semantics=fresh.semantics;
        capture.inputs=fresh.inputs;
        CHECK(view.Capture_View(*destination,capture,&fresh.sampled,fresh.view,fresh.projection));
        auto input=expected;
        CHECK(view.Pack_Channels(*destination,input.data()) && view.compact);
        CHECK(bool(view.statics)==changed);
        CHECK(view.native.Pack(input.data(),delta.data())>0);
        std::memset(input.data(),0xff,sizeof input);
        auto* oracle=view.native.delta;
        view.native.delta=nullptr;
        Upload generated;
        std::memset(generated.data(),0xff,sizeof generated);
        CHECK(view.Reconstruct(generated.data()));
        CHECK(bool(std::memcmp(generated.data(),expected.data(),sizeof generated))==corrupt);
        view.native.delta=oracle;
        if (changed) {
            auto full=view;
            full.compact=false;
            full.statics=nullptr;
            const auto prior=destination->optional_used;
            destination->optional_used=1024*1024;
            CHECK(!full.Pack_Channels(*destination,expected.data()) && !full.compact);
            destination->optional_used=prior;
        }
    }
    Device d{expected};
    CHECK(view.Submit(&d,destination->Commands())==S_OK && d.draws==1);
    const auto& stats=destination->result;
    CHECK(stats.compact.failed==unsigned(corrupt) && stats.compact.submitted==unsigned(!corrupt));
    CHECK(stats.compact.moved==unsigned(!corrupt) && bool(stats.compact.first)==!corrupt);
    CHECK(stats.projected_submitted==1 && stats.projected_exact==unsigned(!corrupt));
    CHECK(stats.channels.translated==unsigned(!corrupt) && stats.channels.moved==unsigned(!corrupt));
    CHECK(stats.projected_fallback==unsigned(corrupt) && stats.projected_moved==unsigned(!corrupt));
}

// Force each admission boundary with a real source and destination tape.
// A compact command can fail while the smaller delta draw still fits.
void Admission(Tape& source,const mw::Draw& draw) {
    const auto& pose=*draw.pose;
    auto next=pose;
    next.view[12]-=3;
    CHECK(next.endpoints.Interpolate(.75f,next.sampled));
    auto expected=Reference(next,next.sampled,false);
    for (unsigned i=0;i<expected.size();++i)
        if (i<40 || i>=56) expected[i]+=100.f;
    mw::Library index{};
    index.entries[mw::Library::Key(draw.mesh,pose.endpoints.id)]=&draw;
    source.mesh_index=&index;
    source.tick_geometry=std::make_shared<int>(42);
    const bool share=std::exchange(gfx::frames::share_assets,true);
    const bool independent=std::exchange(gfx::frames::independent_registers,true);
    for (unsigned fault=0;fault<4;++fault) {
        auto dest=std::make_unique<Tape>();
        dest->controls=_mm_getcsr();
        dest->serial=source.serial+1;
        dest->view_open=true;
        dest->view_source=&source;
        dest->tick_geometry=source.tick_geometry;
        // Case 1 has no camera storage. Case 2 can store only the camera.
        // Case 3 can store the entire delta, but not the projected closure.
        if (fault==1) dest->optional_used=1024*1024;
        if (fault==2) dest->optional_used=1024*1024-80;
        CHECK(dest->Init(fault==3 ? sizeof expected+sizeof(mw::View_Draw)+48 : 4096));
        dest->begins=1;
        auto* data=static_cast<float*>(dest->Space(sizeof expected));
        CHECK(data);
        std::memcpy(data,expected.data(),sizeof expected);
        auto mesh=draw.mesh;
        mesh.constants=data;
        mw::Capture capture(&next,next.endpoints,&next.sampled,.75f);
        capture.serial=dest->serial;
        capture.semantics=next.semantics;
        capture.inputs=next.inputs;
        CHECK(mw::Share(*dest,mesh,&capture,&next.sampled,next.view,next.projection,data,sizeof expected));
        CHECK(dest->meshes==1 && dest->draws==1 && !dest->malformed);
        CHECK(dest->result.compact.planned==unsigned(fault==0));
        CHECK(dest->result.compact.capacity==unsigned(fault!=0));
        CHECK(dest->result.projected_planned==unsigned(fault==0 || fault==2));
    }
    gfx::frames::share_assets=share;
    gfx::frames::independent_registers=independent;
    source.mesh_index=nullptr;
    source.tick_geometry.reset();
}

void Slots(const mw::Draw& draw,bool fixed) {
    const bool share=std::exchange(gfx::frames::share_assets,true);
    const bool independent=std::exchange(gfx::frames::independent_registers,true);
    Shim d;
    auto src=std::make_unique<Tape>();
    CHECK(src->Init(4096));
    src->serial=1;
    src->controls=_mm_getcsr();
    src->device=reinterpret_cast<IDirect3DDevice9*>(&d);
    src->tick_geometry=std::make_shared<int>(1);
    src->tick_material=std::make_shared<int>(2);
    auto source=*draw.pose;
    source.result=&src->result;
    auto channels=*source.channels;
    source.channels=&channels;
    const auto begin=[](IDirect3DDevice9*) noexcept {return S_OK;};
    gfx::frames::capturing=src.get();
    CHECK(src->Push("BeginScene",begin));
    src->Start_World(.25f);
    Tape::Phase start(src.get(),1,5);
    CHECK(src->Push("DrawMesh",mw::Draw{draw.mesh,fixed ? nullptr : &source}));
    CHECK(start.Close());
    src->Close_World();
    gfx::frames::capturing=nullptr;
    Upload original{};
    std::memcpy(original.data(),draw.mesh.constants,sizeof original);
    Device initial{original};
    d.device=&initial;
    src->Execute();
    CHECK(!src->result.errors && initial.draws==1 && src->result.blocks.submitted==1);
    enum Variant { Good, Same, Partial, Lost, Changed, WrongMesh, WrongPose, WrongPass, Full, Stale };
    for (int fault=Good;fault<=Stale;++fault) {
        auto dst=std::make_unique<Tape>();
        CHECK(dst->Init(fault==Full ? sizeof original : 4096));
        dst->serial=2;
        dst->controls=src->controls;
        dst->device=src->device;
        dst->tick_geometry=src->tick_geometry;
        dst->tick_material=src->tick_material;
        dst->view_open=true;
        dst->view_source=src.get();
        dst->begins=1;
        auto next=source;
        next.view[12]-=3;
        if (fault==WrongPose) ++next.endpoints.id;
        CHECK(next.endpoints.Interpolate(.75f,next.sampled));
        auto expected=fixed ? original : Reference(next,next.sampled,false);
        if (fault!=Same) expected.back()=-53;
        if (fault==Changed && !fixed) expected[40]+=1; // native fallback
        auto* data=static_cast<float*>(dst->Space(sizeof original));
        CHECK(data);
        std::memcpy(data,expected.data(),sizeof expected);
        auto mesh=draw.mesh;
        mesh.constants=data;
        if (fault==WrongMesh) ++mesh.stride;
        if (fault==Stale) ++dst->generation;
        gfx::frames::capturing=dst.get();
        Tape::Phase phase(dst.get(),fault==Partial ? 2 : 1,fault==WrongPass ? 4 : 5);
        mw::Capture capture(&next,next.endpoints,&next.sampled,.75f);
        capture.semantics=next.semantics;
        capture.inputs=next.inputs;
        const auto used=dst->used;
        const bool accepted=mw::Bind_Slot(*dst,mesh,fixed ? nullptr : &capture,
                                          &next.sampled,next.view,next.projection,sizeof original);
        CHECK(accepted==(fault<WrongMesh || (fault==WrongPose && fixed)));
        if (!accepted) {
            CHECK(dst->used==used && !dst->draws && !dst->result.slots.planned && !dst->optional_used);
            CHECK(!std::memcmp(data,expected.data(),sizeof expected));
            gfx::frames::capturing=nullptr;
            continue;
        }
        CHECK(phase.Close()==(fault!=Partial));
        gfx::frames::capturing=nullptr;
        dst->view_open=false;
        Device device{expected,fault==Lost ? HRESULT(D3DERR_DEVICELOST) : HRESULT(S_OK)};
        d.device=&device;
        dst->Execute();
        const auto& s=dst->result.slots;
        CHECK(s.planned==1 && s.submitted==unsigned(fault!=Lost) && s.first==s.last);
        CHECK(s.bytes==((fixed && fault==Same) ? 0 : sizeof original));
        CHECK(s.fixed==unsigned(fixed && fault!=Lost) && s.projected==unsigned(!fixed && fault!=Lost));
        CHECK(s.failed==unsigned(!fixed && fault==Changed) && dst->result.errors==unsigned(fault==Lost));
        CHECK(device.draws==1 && src->result.samples==1 && !src->result.slots.submitted);
        CHECK(!std::memcmp(draw.mesh.constants,original.data(),sizeof original));
    }
    gfx::frames::share_assets=share;
    gfx::frames::independent_registers=independent;
}

// Publish a real ordered child and library entry. Both upload spans and
// the trailing LOD table live in the source tape, not the caller's mesh.
void Shared_Slots(const mw::Draw& draw,bool fixed,bool ordinary=false) {
    const bool share=std::exchange(gfx::frames::share_assets,true);
    const bool independent=std::exchange(gfx::frames::independent_registers,true);
    using Levels=std::array<Mesh::Level,2>;
    constexpr Levels levels{{{15,5},{57,19}}};
    constexpr auto bytes=sizeof(Upload)+sizeof(Levels);
    auto reserve=[&](Tape& tape,const Upload& data,const Levels& lods) {
        auto mesh=draw.mesh;
        auto* storage=static_cast<float*>(tape.Space(bytes));
        CHECK(storage);
        std::memcpy(storage,data.data(),sizeof data);
        auto* table=reinterpret_cast<Mesh::Level*>(storage+data.size());
        std::memcpy(table,lods.data(),sizeof lods);
        mesh.constants=storage;
        mesh.table=table;
        mesh.levels=2;
        mesh.count=2;
        mesh.selected=1;
        return mesh;
    };
    Shim shim;
    auto src=std::make_unique<Tape>();
    CHECK(src->Init(4096));
    src->serial=71;
    src->controls=_mm_getcsr();
    src->device=reinterpret_cast<IDirect3DDevice9*>(&shim);
    src->tick_geometry=std::make_shared<int>(1);
    src->tick_material=std::make_shared<int>(2);
    const auto& pose=*draw.pose;
    const auto original=Reference(pose,pose.sampled,false);
    const mw::Draw* stored=nullptr;
    gfx::frames::capturing=src.get();
    CHECK(src->Push("BeginScene",[](IDirect3DDevice9*) noexcept {return S_OK;}));
    src->Start_World(pose.alpha);
    {
        Tape::Phase phase(src.get(),1,5);
        auto mesh=reserve(*src,original,levels);
        if (fixed) {
            stored=src->Store("DrawMesh",mw::Draw{std::move(mesh),nullptr});
            mw::Library::Publish(*src,stored);
        } else {
            mw::Capture capture(&pose,pose.endpoints,&pose.sampled,pose.alpha);
            capture.grouped=true;
            capture.channels=!ordinary;
            capture.semantics=pose.semantics;
            capture.inputs=pose.inputs;
            CHECK(mw::Record(mesh,capture,&pose.sampled,pose.view,pose.projection,const_cast<float*>(mesh.constants)));
            stored=capture.placed;
        }
        CHECK(stored && src->mesh_index && phase.Close());
    }
    src->Close_World();
    gfx::frames::capturing=nullptr;
    Device initial{original};
    shim.device=&initial;
    src->Execute();
    CHECK(initial.draws==1 && !src->result.errors && src->result.blocks.submitted==1);
    CHECK(shim.vertices==57 && shim.triangles==19);
    if (ordinary) {
        CHECK(!fixed && !stored->pose->channels && !stored->pose->output.registers);
        CHECK(stored->pose->rigid_layout && stored->pose->rigid_layout->valid);
        CHECK(src->result.rigid_layouts.exact==1 && src->result.rigid_layouts.Complete());
        CHECK(!src->result.channels.planned && !src->result.deferred_sources);
    } else if (!fixed) CHECK(stored->pose->channels && stored->pose->channels->valid);

    enum Variant { Equal, Changed, Tight, DifferentLevel };
    for (int variant=Equal;variant<=DifferentLevel;++variant) {
        auto dst=std::make_unique<Tape>();
        // No room for a slot after its complete 320-byte upload. An
        // ordinary delta and its closure still fit after reclaiming it.
        CHECK(dst->Init(variant==Tight ? bytes : 4096));
        dst->serial=src->serial+1;
        dst->controls=src->controls;
        dst->device=src->device;
        dst->tick_geometry=src->tick_geometry;
        dst->tick_material=src->tick_material;
        dst->view_open=true;
        dst->view_source=src.get();
        dst->begins=1;
        auto next=pose;
        next.view[12]-=3;
        CHECK(next.endpoints.Interpolate(.75f,next.sampled));
        auto expected=fixed ? original : Reference(next,next.sampled,false);
        if (variant!=Equal) expected.back()=-53.f;
        auto lods=levels;
        if (variant==DifferentLevel) lods[1]={69,23};
        gfx::frames::capturing=dst.get();
        Tape::Phase phase(dst.get(),1,5);
        CHECK(Tape::Phase::World_Draw(*dst)==stored);
        auto mesh=reserve(*dst,expected,lods);
        mw::Capture capture(&next,next.endpoints,&next.sampled,.75f);
        capture.semantics=next.semantics;
        capture.inputs=next.inputs;
        capture.grouped=capture.observe=true;
        const bool accepted=mw::Share(*dst,mesh,fixed ? nullptr : &capture,&next.sampled,
                                      next.view,next.projection,const_cast<float*>(mesh.constants),bytes);
        CHECK(accepted==(variant!=DifferentLevel));
        if (!accepted) {
            CHECK(dst->used==bytes && !dst->optional_used && !dst->draws);
            CHECK(!std::memcmp(mesh.constants,expected.data(),sizeof expected));
            CHECK(!std::memcmp(mesh.table,lods.data(),sizeof lods));
            CHECK(dst->Push("DrawMesh",mw::Draw{mesh,nullptr}));
        }
        const bool typed=variant==Equal || variant==Changed;
        CHECK(dst->result.slots.planned==unsigned(typed) && dst->draws==1 && dst->meshes==1);
        CHECK(dst->result.slots.bytes==((typed && (!fixed || variant==Changed)) ? sizeof original : 0));
        if (variant==Tight) CHECK(dst->used<=bytes && !dst->malformed);
        CHECK(phase.Close());
        dst->view_open=false;
        gfx::frames::capturing=nullptr;
        Device device{expected};
        shim.device=&device;
        shim.vertices=shim.triangles=0;
        dst->Execute();
        const auto& r=dst->result;
        CHECK(device.draws==1 && r.samples==1 && !r.errors && r.blocks.submitted==1);
        CHECK(shim.vertices==UINT(lods[1].vertices) && shim.triangles==UINT(lods[1].triangles));
        CHECK(r.view_meshes==unsigned(accepted) && !r.slots.failed && r.slots.submitted==unsigned(typed));
        CHECK(r.slots.fixed==unsigned(typed && fixed) && r.slots.projected==unsigned(typed && !fixed));
        CHECK(r.slots.first==r.slots.last && r.slots.first==(typed ? dst->completed[0] : 0));
        const auto projected_at=typed && !fixed ? dst->completed[0] : 0;
        CHECK(!r.slots.pending && r.slots.moved==unsigned(typed && !fixed));
        CHECK(r.rigid_layouts.bound==unsigned(typed && ordinary) && r.rigid_layouts.Complete());
        CHECK(!r.rigid_layouts.failed && (ordinary ? !r.compact.planned : !r.rigid_layouts.submitted));
        CHECK(r.slots.projected_first==projected_at && r.slots.projected_last==projected_at);
        CHECK(r.slots.moving_first==projected_at && r.slots.moving_last==projected_at);
        CHECK(!std::memcmp(stored->mesh.constants,original.data(),sizeof original));
        CHECK(!std::memcmp(stored->mesh.table,levels.data(),sizeof levels));
        CHECK(src->result.samples==1 && !src->result.slots.submitted);
    }
    gfx::frames::share_assets=share;
    gfx::frames::independent_registers=independent;
}

enum class Fault { None, Absent, Duplicate, Overlap, Gap, Ambiguous, Fixed };
void Run(unsigned mask,bool transpose,unsigned lanes,Fault fault=Fault::None) {
    auto tape=std::make_unique<Tape>();
    CHECK(tape->Init(4096));
    tape->serial=51;
    tape->offer=true;
    tape->controls=_mm_getcsr();
    mw::Snapshot pose{};
    pose.result=&tape->result;
    pose.endpoints.id=(1ull<<63)|9;
    pose.endpoints.previous={{1,0,0,2,0,1,0,4,0,0,1,6}};
    pose.endpoints.current={{1,0,0,6,0,1,0,8,0,0,1,10}};
    pose.alpha=.25f;
    CHECK(pose.endpoints.Interpolate(pose.alpha,pose.sampled));
    pose.inputs={{13,19,31,1},{13,17,23,1},lanes};
    pose.semantics=mask;
    engine::math::Matrix_Translation(pose.view,-8,3,6);
    engine::math::Matrix_Perspective_Fov_RH(pose.projection,1.1f,1.65f,1,1000);
    if (fault==Fault::Overlap) engine::math::Matrix_Translation(pose.view,0,0,0);
    if (fault==Fault::Ambiguous) engine::math::Matrix_Translation(pose.view,-3,-5,-7);
    auto expected=Reference(pose,pose.sampled,transpose);
    switch (fault) {
    case Fault::Absent: expected[56]+=1.f; break;
    case Fault::Duplicate: std::memcpy(expected.data()+64,expected.data()+40,64); break;
    case Fault::Overlap:
        // World and World_View can each find a unique range, but it is the same one.
        for (unsigned i=0;i<16;++i) expected[i]=79.f;
        break;
    case Fault::Gap:
        std::memmove(expected.data()+24,expected.data()+40,64);
        for (unsigned i=40;i<56;++i) expected[i]=79.f;
        break;
    case Fault::Fixed: pose.semantics|=mw::Fixed_Pose; break;
    default: break;
    }
    auto* storage=static_cast<float*>(tape->Space(sizeof expected));
    CHECK(storage);
    std::memcpy(storage,expected.data(),sizeof expected);
    mw::Draw draw{{},&pose};
    auto& mesh=draw.mesh;
    mesh.low=8;
    mesh.high_first=243;
    mesh.high_count=12;
    mesh.constants=storage;
    mesh.paid=true;
    gfx::frames::capturing=tape.get();
    {
        auto pair=pose.endpoints;
        auto sampled=pose.sampled;
        mw::Capture capture(&mesh,pair,&sampled,pose.alpha);
        capture.grouped=capture.channels=true;
        capture.semantics=pose.semantics;
        capture.inputs=pose.inputs;
        pose.Compile_Source(*tape,mesh,capture,storage);
    }
    gfx::frames::capturing=nullptr;
    tape->offer=false;
    const bool valid=fault==Fault::None;
    CHECK(bool(pose.channels)==(fault!=Fault::Fixed));
    if (pose.channels) {
        CHECK(!pose.channels->valid && tape->result.channels.planned==1);
        CHECK(!std::memcmp(storage,expected.data(),sizeof expected));
        Device failed{expected,D3DERR_DEVICELOST};
        CHECK(mw::Draw::Execute(&failed,mesh,&pose)==D3DERR_DEVICELOST);
        CHECK(!pose.channels->valid && !tape->result.channels.Complete());
        CHECK(!std::memcmp(storage,expected.data(),sizeof expected));
    }
    Device device{expected};
    CHECK(mw::Draw::Execute(&device,mesh,&pose)==S_OK && device.draws==1);
    CHECK(bool(pose.channels && pose.channels->valid)==valid);
    CHECK(!std::memcmp(storage,expected.data(),sizeof expected));
    const auto& stats=tape->result.channels;
    CHECK(stats.Complete() && stats.exact==unsigned(valid));
    CHECK(stats.fallback==unsigned(!valid && fault!=Fault::Fixed));
    if (!valid) return;
    CHECK(stats.eyes==unsigned(bool(mask&mw::Eye)) && stats.lights==unsigned(bool(mask&mw::Light)));
    CHECK(stats.matrices==unsigned(bool(mask&mw::World))+unsigned(bool(mask&mw::Clip))+
                          unsigned(bool(mask&mw::World_View)));

    for (float alpha : {.75f,1.f}) {
        auto target=pose.endpoints.current;
        if (alpha<1.f) CHECK(pose.endpoints.Interpolate(alpha,target));
        const auto later=Reference(pose,target,transpose);
        for (HRESULT status : {HRESULT(S_OK),HRESULT(D3DERR_DEVICELOST)}) {
            Tape::Result sample{};
            gfx::frames::sample_alpha=alpha;
            gfx::frames::sample_result=&sample;
            Device repeat{later,status};
            const auto hr=mw::Draw::Execute(&repeat,mesh,&pose);
            gfx::frames::sample_result=nullptr;
            gfx::frames::sample_alpha=-1.f;
            CHECK(hr==status && repeat.draws==1 && repeat.restores>0);
            CHECK(sample.retimed_worlds==unsigned(SUCCEEDED(hr)));
            CHECK(sample.channels.retimed==unsigned(SUCCEEDED(hr)));
            repeat.Verify(expected);
            CHECK(!std::memcmp(storage,expected.data(),sizeof expected));
        }
    }
    CHECK(!tape->result.retimed_worlds);
    unsigned omitted=0;
    for (const auto& slot:pose.channels->slots) omitted+=slot.lanes;
    CHECK(pose.channels->static_lanes+omitted==expected.size());
    if (mask==mw::Clip && !transpose) {
        Admission(*tape,draw);
        Slots(draw,false);
        Slots(draw,true);
        Shared_Slots(draw,false);
        Shared_Slots(draw,false,true);
        Shared_Slots(draw,true);
    }
    Projected(draw,transpose,false,false);
    Projected(draw,transpose,false);
    if (mask&mw::Eye) Projected(draw,transpose,true);
}
}

int main() {
    mw::Snapshot::Channels layout{};
    layout.mask=mw::Clip|mw::World;
    layout.low=8;
    layout.high=4;
    layout.first=251;
    layout.slots[2]={8,4,16,false,false};
    layout.slots[0]={0,3,12,true,false};
    CHECK(layout.Compile() && layout.static_lanes==20 && layout.gap_count==1);
    layout.slots[0].offset=6;
    CHECK(!layout.Compile()); // Crosses the physical gap.
    layout.slots[0].offset=8;
    CHECK(!layout.Compile()); // Overlaps clip.
    layout.slots[0].offset=0;
    layout.slots[0].transpose=false;
    CHECK(!layout.Compile());
    layout.slots[0].transpose=true;
    layout.slots[2].ambiguous=true;
    CHECK(!layout.Compile());
    for (unsigned camera : {unsigned(mw::Clip),unsigned(mw::World_View),unsigned(mw::Clip|mw::World_View)}) {
        for (unsigned extras=0;extras<8;++extras) {
            const unsigned mask=camera | ((extras&1) ? mw::World : 0u) |
                ((extras&2) ? mw::Eye : 0u) | ((extras&4) ? mw::Light : 0u);
            if (mask==(mw::World|mw::Clip|mw::Eye|mw::Light)) continue;
            for (bool transpose : {false,true}) {
                Run(mask,transpose,(mask&mw::Light) ? 3u : 0u);
                if (mask&mw::Light) Run(mask,transpose,4);
            }
        }
    }
    Run(mw::Clip|mw::Eye,true,0,Fault::Absent);
    Run(mw::Clip,true,0,Fault::Duplicate);
    Run(mw::World|mw::World_View,true,0,Fault::Overlap);
    Run(mw::Clip,false,0,Fault::Gap);
    Run(mw::World_View,false,0,Fault::Ambiguous);
    Run(mw::Clip,true,0,Fault::Fixed);
    std::puts("Variable channel layouts, fallback, retime and translated views passed");
    return 0;
}
