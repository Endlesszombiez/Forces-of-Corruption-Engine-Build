// Standalone MSVC x64 /std:c++20 /O2 /EHsc /Isrc /DNOMINMAX /DWIN32_LEAN_AND_MEAN.
// Link d3d9.lib and user32.lib. Add WINDOWED with EAW_DEV_BACKGROUND=1
// to compare overlapping translucent test geometry on a private target.
#include "game/render/mesh_submission.hpp"
#include "game/render/frame_mesh.hpp"
#include "game/render/frame_consumer.hpp"
#include "game/render/frame_state.hpp"
#include "game/render/rigid_snapshot.hpp"
#include <d3dcompiler.h>
#include <thread>
#pragma comment(lib,"d3dcompiler.lib")
#include <array>
#ifdef NDEBUG
#error Compile this test with assertions enabled
#endif
#include <cassert>
#include <cstdlib>
#include <cstdio>
#include <vector>
using namespace engine::graphics::submission;

namespace {
// No engine/device globals available to the consumer. The owner overwrites
// its inputs immediately after enqueue and can retire part way through a run.
struct Sink {
    DWORD owner=GetCurrentThreadId();
    std::vector<unsigned> events;
    unsigned worker_calls=0;
    unsigned fail_at=0;
    HRESULT SetIndices(IDirect3DIndexBuffer9* p) {
        assert(!p);
        events.push_back(1);
        return S_OK;
    }
    HRESULT SetStreamSource(UINT stream,IDirect3DVertexBuffer9* p,UINT offset,UINT stride) {
        assert(!stream && !p && !offset);
        events.push_back(2);
        events.push_back(stride);
        return S_OK;
    }
    HRESULT SetVertexDeclaration(IDirect3DVertexDeclaration9* p) {
        assert(!p);
        events.push_back(3);
        return S_OK;
    }
    HRESULT SetVertexShaderConstantF(UINT first,const float* data,UINT count) {
        events.push_back(4);
        events.push_back(first);
        events.push_back(count);
        for (unsigned i=0;i<count*4;++i) events.push_back(static_cast<unsigned>(data[i]));
        return S_OK;
    }
    HRESULT DrawIndexedPrimitive(D3DPRIMITIVETYPE type,INT base,UINT minimum,UINT n,UINT index,UINT triangles) {
        assert(type==D3DPT_TRIANGLELIST && !base && !minimum && !index);
        if (owner!=GetCurrentThreadId()) ++worker_calls;
        events.push_back(5);
        events.push_back(n);
        events.push_back(triangles);
        return fail_at==n ? E_FAIL : S_OK;
    }
};

template<bool reclaim=false>
void Test(Mode run,unsigned fail) {
    Sink expected,actual;
    expected.fail_at=actual.fail_at=fail;
    mode=run;
    metrics={};
    auto stream=std::make_unique<Stream<Sink,8,reclaim>>();
    std::array<float,1020> values;
    for (unsigned n=1;n<=1025;++n) {
        auto& draw=stream->Begin(&actual);
        if (n%3) {
            expected.SetIndices(nullptr);
            draw.change_indices=true;
        }
        if (n%7) {
            expected.SetStreamSource(0,nullptr,0,n);
            draw.change_stream=true;
            draw.stride=n;
        }
        expected.SetVertexDeclaration(nullptr);
        for (unsigned j=0;j<values.size();++j) values[j]=float(n*1024+j);
        unsigned low=n%73,high=n%184;
        if (low) {
            expected.SetVertexShaderConstantF(0,values.data(),low);
            draw.Upload(0,values.data(),low);
        }
        if (high) {
            expected.SetVertexShaderConstantF(72,values.data()+288,high);
            draw.Upload(72,values.data()+288,high);
        }
        values.fill(0);
        expected.DrawIndexedPrimitive(D3DPT_TRIANGLELIST,0,0,n,0,n*2);
        draw.vertices=n;
        draw.triangles=n*2;
        stream->Commit();
        if (!(n%47)) {
            stream->Fence();
            actual.events.push_back(6);
            expected.events.push_back(6);
        }
        if (n==512) stream->Close();
    }
    stream.reset();
    assert(actual.events==expected.events);
    assert(metrics.errors==unsigned(fail!=0) && metrics.draws==1025);
    assert(actual.worker_calls==metrics.worker_draws);
    if (run==Mode::Worker) assert(actual.worker_calls || metrics.reclaimed);
    else assert(!actual.worker_calls && !metrics.reclaimed);
    assert(!fail || actual.worker_calls<=16);
}
}
// The frozen range is deliberately output-independent. It contains only a
// typed mesh with its own geometry and a numeric translation. No captured
// target switches, shared buffer writes, sky or HUD are redirected here.
static void Check_Isolation(IDirect3DDevice9* device,IDirect3DSurface9* cpu,
                            engine::graphics::frames::Mesh mesh,D3DMULTISAMPLE_TYPE multisample,
                            void (*check)(HRESULT)) {
    using namespace engine::graphics::frames;
    using namespace engine::graphics::frames::frame_state_detail;
    using Microsoft::WRL::ComPtr;
    Starting_State initial;
    check(initial.Acquire(device));
    struct Target {
        ComPtr<IDirect3DSurface9> color,depth;
        ComPtr<IDirect3DQuery9> done;
    } primary,secondary;
    const unsigned samples=multisample==D3DMULTISAMPLE_NONE ? 1u : unsigned(multisample);
    for (auto* target:{&primary,&secondary}) {
        check(device->CreateRenderTarget(128,128,D3DFMT_A8R8G8B8,multisample,0,FALSE,&target->color,nullptr));
        // Nondiscardable depth must survive the other target's bind.
        check(device->CreateDepthStencilSurface(128,128,D3DFMT_D24S8,multisample,0,FALSE,&target->depth,nullptr));
        check(device->CreateQuery(D3DQUERYTYPE_EVENT,&target->done));
        for (auto* surface:{target->color.Get(),target->depth.Get()}) {
            D3DSURFACE_DESC desc{};
            check(surface->GetDesc(&desc));
            assert(desc.Width==128 && desc.Height==128 && desc.MultiSampleType==multisample);
        }
    }
    auto verify_output=[&](const Output_State& expected) {
        Output_State current;
        check(current.Read_Output(device,expected.targets));
        assert(expected.Same_Output(current));
    };
    auto pixels=[&](IDirect3DSurface9* color) {
        // Read back only after EndScene. The fixture's original 128x128
        // A8R8G8B8 target is single-sampled and unbound during both passes.
        if (samples>1) {
            auto* resolved=initial.colors[0].Get();
            check(device->StretchRect(color,nullptr,resolved,nullptr,D3DTEXF_NONE));
            color=resolved;
        }
        check(device->GetRenderTargetData(color,cpu));
        D3DLOCKED_RECT lock{};
        check(cpu->LockRect(&lock,nullptr,D3DLOCK_READONLY));
        std::vector<DWORD> image(128*128);
        for (unsigned y=0;y<128;++y)
            std::memcpy(image.data()+128*y,static_cast<char*>(lock.pBits)+y*lock.Pitch,512);
        check(cpu->UnlockRect());
        return image;
    };
    check(device->SetRenderTarget(0,primary.color.Get()));
    check(device->SetDepthStencilSurface(primary.depth.Get()));
    check(device->SetRenderState(D3DRS_MULTISAMPLEANTIALIAS,TRUE));
    check(device->SetRenderState(D3DRS_MULTISAMPLEMASK,0xffffffffu));
    check(device->SetRenderState(D3DRS_ZENABLE,D3DZB_TRUE));
    check(device->SetRenderState(D3DRS_ZWRITEENABLE,TRUE));
    check(device->SetRenderState(D3DRS_ZFUNC,D3DCMP_LESS));
    check(device->SetRenderState(D3DRS_ALPHABLENDENABLE,FALSE));
    check(device->SetIndices(mesh.indices.Get()));
    check(device->SetStreamSource(0,mesh.stream.Get(),0,mesh.stride));
    check(device->SetVertexDeclaration(mesh.declaration.Get()));
    const float white[]={1,1,1,1};
    check(device->SetVertexShaderConstantF(73,white,1));
    auto draw=[&](float x,float z) {
        const float offset[]={x,0,z,0};
        check(device->SetVertexShaderConstantF(1,offset,1));
        check(device->DrawIndexedPrimitive(D3DPT_TRIANGLELIST,0,0,3,0,1));
    };
    // Measure a serial reference for each target at its actual sample rate.
    // Probe behind the original triangle, behind the disjoint triangle and
    // in front of the original. Neither probe color nor depth may be stored.
    struct Probes { ComPtr<IDirect3DQuery9> query[3]; };
    Probes reference[2],actual[2];
    auto probe=[&](Probes& set,float x) {
        for (auto& q:set.query) check(device->CreateQuery(D3DQUERYTYPE_OCCLUSION,&q));
        check(device->SetRenderState(D3DRS_COLORWRITEENABLE,0));
        check(device->SetRenderState(D3DRS_ZWRITEENABLE,FALSE));
        check(device->BeginScene());
        for (unsigned i=0;i<3;++i) {
            check(set.query[i]->Issue(D3DISSUE_BEGIN));
            draw(i==1 ? 1.f-x : x,i==2 ? -.25f : .25f);
            check(set.query[i]->Issue(D3DISSUE_END));
        }
        check(device->EndScene());
        check(device->SetRenderState(D3DRS_ZWRITEENABLE,TRUE));
        check(device->SetRenderState(D3DRS_COLORWRITEENABLE,0xf));
    };
    auto serial=[&](float x) {
        check(device->Clear(0,nullptr,D3DCLEAR_TARGET|D3DCLEAR_ZBUFFER,0xff000000,1,0));
        check(device->BeginScene());
        draw(x,0);
        check(device->EndScene());
        probe(reference[unsigned(x)],x);
        return pixels(primary.color.Get());
    };
    const auto left=serial(0),right=serial(1);
    assert(left!=right);
    check(device->Clear(0,nullptr,D3DCLEAR_TARGET|D3DCLEAR_ZBUFFER,0xff000000,1,0));

    auto packet=[&](unsigned serial) {
        auto t=std::make_unique<Tape>();
        assert(t->Init(4096));
        t->device=device;
        t->serial=serial;
        t->generation=3;
        t->frame=7;
        t->controls=_mm_getcsr();
        assert(t->Push("BeginScene",[](IDirect3DDevice9* d) noexcept { return d->BeginScene(); }));
        return t;
    };
    Consumer worker;
    assert(worker.Start());
    const auto submit=[&](Tape& t,Target& target) {
        assert(t.Push("EndScene",[](IDirect3DDevice9* d) noexcept { return d->EndScene(); }));
        worker.Submit(t.Commands());
        worker.Join_Frame();
        assert(t.result.thread!=GetCurrentThreadId() && !t.result.errors && t.result.samples==1);
        check(target.done->Issue(D3DISSUE_END));
    };
    auto src=packet(1);
    src->Start_World(.25f);
    engine::graphics::rigid::Pose pose{1,{{1,0,0,-.5f,0,1,0,0,0,0,1,0}},{{1,0,0,1.5f,0,1,0,0,0,0,1,0}}};
    mesh.low=2;
    mesh.high_first=73;
    mesh.high_count=1;
    assert(src->Push("DrawMesh",[mesh,pose](IDirect3DDevice9* d) noexcept {
        engine::graphics::rigid::Matrix world;
        if (!pose.Interpolate(sample_alpha<0 ? .25f : sample_alpha,world)) return D3DERR_INVALIDCALL;
        const float constants[]={0,0,0,0,world.row[3],0,0,0,1,1,1,1};
        return mesh.Submit(d,constants);
    }));
    src->Close_World();
    submit(*src,primary);
    const auto slice=src->Freeze(false);
    assert(slice.first && slice.first==slice.last && slice.draws==1 && slice.original==.25f);
    // A target switch resets the viewport. Use an inset to catch a missing
    // restore even if both surface dimensions happen to agree.
    const D3DVIEWPORT9 inset{4,6,110,108,0,1};
    check(device->SetViewport(&inset));
    const RECT clip{8,10,100,106};
    check(device->SetScissorRect(&clip));
    Starting_State saved;
    check(saved.Acquire(device));
    auto dst=packet(2);
    dst->source=src.get();
    assert(dst->Push("SampleScene",[saved,slice,color=secondary.color,depth=secondary.depth]
            (Tape::Playback& out,IDirect3DDevice9* d) noexcept {
        HRESULT hr=d->SetRenderTarget(0,color.Get());
        if (SUCCEEDED(hr)) hr=d->SetDepthStencilSurface(depth.Get());
        const RECT extent{0,0,128,128};
        if (SUCCEEDED(hr)) hr=d->SetScissorRect(&extent);
        if (SUCCEEDED(hr)) hr=d->Clear(0,nullptr,D3DCLEAR_TARGET|D3DCLEAR_ZBUFFER,0xff000000,1,0);
        if (SUCCEEDED(hr)) hr=out.Resample(slice,.75f);
        const HRESULT restored=saved.Apply(d);
        return FAILED(restored) ? restored : hr;
    }));
    submit(*dst,secondary);
    assert(dst->result.thread==src->result.thread && src->result.samples==1);
    verify_output(saved);
    const D3DVIEWPORT9 full{0,0,128,128,0,1};
    check(device->SetViewport(&full));

    probe(actual[0],0);
    check(device->SetRenderTarget(0,secondary.color.Get()));
    check(device->SetDepthStencilSurface(secondary.depth.Get()));
    probe(actual[1],1);
    assert(pixels(primary.color.Get())==left && pixels(secondary.color.Get())==right);
    // The synchronous fixture readback follows both event markers and all
    // probes. Keep both tapes and both pairs of surfaces until retirement.
    const auto deadline=std::chrono::steady_clock::now()+std::chrono::seconds(2);
    auto retire=[&](IDirect3DQuery9* query,DWORD* result) {
        for (;;) {
            const HRESULT hr=query->GetData(result,result ? sizeof(DWORD) : 0,0);
            if (hr==S_OK) return;
            check(hr);
            assert(hr==S_FALSE && std::chrono::steady_clock::now()<deadline);
            std::this_thread::yield();
        }
    };
    for (auto* target:{&primary,&secondary}) retire(target->done.Get(),nullptr);
    DWORD visible[3]{};
    for (unsigned side=0;side<2;++side) {
        for (unsigned i=0;i<3;++i) {
            DWORD expected=0;
            retire(reference[side].query[i].Get(),&expected);
            retire(actual[side].query[i].Get(),&visible[i]);
            assert(visible[i]==expected);
        }
        // Occlusion counts here do not scale linearly. Require exact agreement
        // with both independent controls instead of scaling the 1x result.
        assert(!visible[0] && visible[1]>1000 && visible[1]==visible[2]);
    }
    worker.Stop();
    check(device->SetDepthStencilSurface(nullptr));
    check(initial.Apply(device));
    verify_output(initial);
    std::printf("PASS D3D9 isolated resample %ux, 2 fenced targets, 32768 matched pixels, depth %lu/%lu/%lu\n",
                samples,visible[0],visible[1],visible[2]);
}

// Exercise the actual D3D9 command boundary on an invisible window. Use
// private render targets only. No desktop readback or calls to Present.
void Test_Device() {
    using Microsoft::WRL::ComPtr;
    auto window=CreateWindowExW(WS_EX_NOACTIVATE|WS_EX_TOOLWINDOW,L"STATIC",L"",WS_POPUP,
                                0,0,128,128,nullptr,nullptr,GetModuleHandleW(nullptr),nullptr);
    assert(window && !IsWindowVisible(window));
    {
        ComPtr<IDirect3D9> api;
        api.Attach(Direct3DCreate9(D3D_SDK_VERSION));
        assert(api);
        D3DPRESENT_PARAMETERS pp{};
        pp.BackBufferWidth=pp.BackBufferHeight=128;
        pp.BackBufferFormat=D3DFMT_X8R8G8B8;
        pp.SwapEffect=D3DSWAPEFFECT_DISCARD;
        pp.Windowed=TRUE;
        pp.hDeviceWindow=window;
        ComPtr<IDirect3DDevice9> device;
        auto check=[](HRESULT hr){if (FAILED(hr)) { std::fprintf(stderr,"D3D9 error %08x\n",unsigned(hr)); std::abort(); }};
        check(api->CreateDevice(0,D3DDEVTYPE_HAL,window,D3DCREATE_MULTITHREADED |
            D3DCREATE_HARDWARE_VERTEXPROCESSING | D3DCREATE_NOWINDOWCHANGES,&pp,&device));
        ComPtr<IDirect3DSurface9> rt,cpu;
        check(device->CreateRenderTarget(128,128,D3DFMT_A8R8G8B8,D3DMULTISAMPLE_NONE,0,FALSE,&rt,nullptr));
        check(device->CreateOffscreenPlainSurface(128,128,D3DFMT_A8R8G8B8,D3DPOOL_SYSTEMMEM,&cpu,nullptr));
        check(device->SetRenderTarget(0,rt.Get()));
        check(device->SetRenderState(D3DRS_CULLMODE,D3DCULL_NONE));
        check(device->SetRenderState(D3DRS_LIGHTING,FALSE));
        check(device->SetRenderState(D3DRS_ZENABLE,FALSE));
        check(device->SetRenderState(D3DRS_ALPHABLENDENABLE,TRUE));
        check(device->SetRenderState(D3DRS_SRCBLEND,D3DBLEND_SRCALPHA));
        check(device->SetRenderState(D3DRS_DESTBLEND,D3DBLEND_INVSRCALPHA));
        D3DVERTEXELEMENT9 format[]={{0,0,D3DDECLTYPE_FLOAT4,0,D3DDECLUSAGE_POSITIONT,0},
            {0,16,D3DDECLTYPE_D3DCOLOR,0,D3DDECLUSAGE_COLOR,0},D3DDECL_END()};
        ComPtr<IDirect3DVertexDeclaration9> decl;
        check(device->CreateVertexDeclaration(format,&decl));
        ComPtr<IDirect3DIndexBuffer9> ib;
        check(device->CreateIndexBuffer(6,D3DUSAGE_WRITEONLY,D3DFMT_INDEX16,D3DPOOL_DEFAULT,&ib,nullptr));
        void* data;
        check(ib->Lock(0,0,&data,0));
        const WORD indices[]={0,1,2};
        std::memcpy(data,indices,sizeof indices);
        check(ib->Unlock());
        struct Vertex {float x,y,z,w; DWORD color;};
        std::array<ComPtr<IDirect3DVertexBuffer9>,35> buffers;
        for (unsigned i=0;i<buffers.size();++i) {
            DWORD c=0x71000000u|((i*707071u)&0xffffffu);
            float x=float((i*7)%72),y=float((i*11)%72);
            Vertex triangle[]={{x,y,.5f,1,c},{x+55,y,.5f,1,c},{x,y+55,.5f,1,c}};
            check(device->CreateVertexBuffer(sizeof triangle,D3DUSAGE_WRITEONLY,0,D3DPOOL_DEFAULT,&buffers[i],nullptr));
            check(buffers[i]->Lock(0,0,&data,0));
            std::memcpy(data,triangle,sizeof triangle);
            check(buffers[i]->Unlock());
        }
        // Verify physical register deltas with a real shader. Each pair
        // repeats both ranges, only the middle register of each range
        // varies across pairs. A frozen-input render is the negative control.
        {
            using namespace engine::graphics::frames;
            const char program[]=R"(
                float4 offset : register(c1);
                float4 tint : register(c73);
                void main(float4 p : POSITION0, float4 c : COLOR0,
                          out float4 pos : POSITION0, out float4 color : COLOR0) {
                    pos=float4(p.x/64-1,1-p.y/64,p.z,1)+offset;
                    color=c*tint;
                })";
            ComPtr<ID3DBlob> bytes,errors;
            check(D3DCompile(program,sizeof(program)-1,nullptr,nullptr,nullptr,"main","vs_3_0",0,0,&bytes,&errors));
            ComPtr<IDirect3DVertexShader9> shader;
            check(device->CreateVertexShader(static_cast<const DWORD*>(bytes->GetBufferPointer()),&shader));
            const char fragment[]="float4 main(float4 c : COLOR0) : COLOR0 { return c; }";
            bytes.Reset();
            errors.Reset();
            check(D3DCompile(fragment,sizeof(fragment)-1,nullptr,nullptr,nullptr,"main","ps_3_0",0,0,&bytes,&errors));
            ComPtr<IDirect3DPixelShader9> pixel;
            check(device->CreatePixelShader(static_cast<const DWORD*>(bytes->GetBufferPointer()),&pixel));
            check(device->SetPixelShader(pixel.Get()));
            format[0].Usage=D3DDECLUSAGE_POSITION;
            ComPtr<IDirect3DVertexDeclaration9> positions;
            check(device->CreateVertexDeclaration(format,&positions));
            check(device->SetVertexShader(shader.Get()));
            auto render=[&](bool compact,bool freeze) {
                check(device->Clear(0,nullptr,D3DCLEAR_TARGET,0xff000000u,1,0));
                auto tape=std::make_unique<Tape>();
                assert(tape->Init(65536));
                tape->device=device.Get();
                tape->controls=_mm_getcsr();
                tape->tick_geometry=std::make_shared<int>(1);
                independent_registers=compact;
                assert(tape->Push("BeginScene",[](IDirect3DDevice9* d) noexcept {return d->BeginScene();}));
                for (unsigned i=0;i<buffers.size();++i) {
                    auto* data=tape->Optional<float>(24);
                    assert(data);
                    const float step=freeze ? 0.f : float(i/2)/32.f;
                    data[4]=step;
                    data[16]=1.f-step;
                    data[17]=step;
                    data[18]=.5f;
                    data[19]=1.f;
                    Mesh mesh{};
                    mesh.indices=ib;
                    mesh.stream=buffers[i];
                    mesh.declaration=positions;
                    mesh.change_indices=mesh.change_stream=true;
                    mesh.stride=sizeof(Vertex);
                    mesh.base={3,1};
                    mesh.low=mesh.high_count=3;
                    mesh.high_first=72;
                    mesh.constants=data;
                    assert(tape->Push("DrawMesh",std::move(mesh)));
                }
                assert(tape->Push("EndScene",[](IDirect3DDevice9* d) noexcept {return d->EndScene();}));
                independent_registers=false;
                std::thread worker([&]{ tape->Execute(); });
                worker.join();
                assert(!tape->result.errors && tape->result.samples==35 && tape->result.thread!=GetCurrentThreadId());
                const auto& file=tape->result.vs;
                if (compact) {
                    assert(file.requested==70 && file.skipped==34 && file.trimmed==34);
                    assert(file.registers==210 && file.written==40);
                } else assert(!file.requested);
                check(device->GetRenderTargetData(rt.Get(),cpu.Get()));
                D3DLOCKED_RECT lock{};
                check(cpu->LockRect(&lock,nullptr,D3DLOCK_READONLY));
                std::vector<DWORD> pixels(128*128);
                for (unsigned y=0;y<128;++y)
                    std::memcpy(pixels.data()+128*y,static_cast<char*>(lock.pBits)+y*lock.Pitch,512);
                check(cpu->UnlockRect());
                return pixels;
            };
            auto reference=render(false,false);
            auto frozen=render(false,true);
            auto compact=render(true,false);
            assert(reference==compact);
            unsigned varying=0;
            for (unsigned i=0;i<reference.size();++i) varying+=reference[i]!=frozen[i];
            unsigned colored=0;
            for (auto x:reference) colored+=(x&0xffffff)!=0;
            std::fprintf(stderr,"Shader diagnostic colored=%u varying=%u\n",colored,varying);
            assert(varying>2000);
            std::printf("PASS D3D9 shader tape, 16384 identical pixels, %u changed by c1/c73, 40/210 float4s uploaded\n",
                        varying);
            Mesh fixture{};
            fixture.indices=ib;
            fixture.stream=buffers[1];
            fixture.declaration=positions;
            fixture.change_indices=fixture.change_stream=true;
            fixture.stride=sizeof(Vertex);
            fixture.base={3,1};
            for (auto rate:{D3DMULTISAMPLE_NONE,D3DMULTISAMPLE_4_SAMPLES})
                Check_Isolation(device.Get(),cpu.Get(),fixture,rate,check);
            check(device->SetVertexShader(nullptr));
            check(device->SetPixelShader(nullptr));
        }
        auto paint=[&](bool queued) {
            check(device->Clear(0,nullptr,D3DCLEAR_TARGET,0xff000000u,1,0));
            check(device->BeginScene());
            auto stream=std::make_unique<Stream<IDirect3DDevice9,8,false>>();
            mode=Mode::Worker;
            metrics={};
            for (unsigned i=0;i<buffers.size();++i) {
                float constants[]={float(i),2,3,4};
                if (queued) {
                    auto& draw=stream->Begin(device.Get());
                    draw.change_indices=draw.change_stream=true;
                    draw.indices=ib;
                    draw.stream=buffers[i];
                    draw.declaration=decl;
                    draw.stride=sizeof(Vertex);
                    draw.Upload(0,constants,1);
                    draw.vertices=3;
                    draw.triangles=1;
                    buffers[i].Reset();
                    stream->Commit();
                } else {
                    check(device->SetIndices(ib.Get()));
                    check(device->SetStreamSource(0,buffers[i].Get(),0,sizeof(Vertex)));
                    check(device->SetVertexDeclaration(decl.Get()));
                    check(device->SetVertexShaderConstantF(0,constants,1));
                    check(device->DrawIndexedPrimitive(D3DPT_TRIANGLELIST,0,0,3,0,1));
                }
            }
            stream->Close();
            if (queued) assert(!metrics.errors && metrics.worker_draws==32 && metrics.draws==35);
            check(device->EndScene());
            check(device->GetRenderTargetData(rt.Get(),cpu.Get()));
            D3DLOCKED_RECT lock{};
            check(cpu->LockRect(&lock,nullptr,D3DLOCK_READONLY));
            std::vector<DWORD> rgb(128*128);
            for (unsigned y=0;y<128;++y)
                std::memcpy(rgb.data()+128*y,static_cast<char*>(lock.pBits)+y*lock.Pitch,512);
            check(cpu->UnlockRect());
            return rgb;
        };
        auto serial=paint(false);
        auto queued=paint(true);
        assert(serial==queued);
        unsigned colored=0;
        for (auto p:serial) colored+=(p&0xffffff)!=0;
        assert(colored>2000);
        std::printf("PASS D3D9 offscreen, 16384 identical pixels, %u colored\n",colored);
    }
    DestroyWindow(window);
}

static void Test_Frame_Bindings() {
    static_assert(sizeof(Frame_Bindings)<128);
    std::array<float,1020> cache;
    std::array<float,2044> packed;
    assert(!Recording() && !Capture_Upload(0,nullptr,0));
    for (unsigned low:{0u,1u,72u,73u,254u,255u}) for (unsigned first:{72u,111u,254u,255u}) {
        const unsigned high=255-first;
        for (unsigned i=0;i<cache.size();++i) cache[i]=float(i+10);
        packed.fill(-2.f);
        Frame_Bindings full;
        frame=&full;
        assert(Recording()==&full);
        if (low) assert(Capture_Upload(0,cache.data(),low));
        assert(Capture_Upload(first,cache.data()+4*first,high));
        frame=nullptr;
        full.Pack(reinterpret_cast<std::byte*>(packed.data()),low,high);
        cache.fill(-1.f);
        for (unsigned i=0;i<packed.size();++i)
            assert(packed[i]==(i<4*low ? float(i+10) :
                i<4*(low+high) ? float(4*first+i-4*low+10) : -2.f));
    }
    Draw queued;
    queued.Begin();
    recording=&queued;
    assert(Recording()==&queued && Capture_Upload(73,cache.data()+292,1));
    recording=nullptr;
    cache.fill(20.f);
    assert(queued.high_first==73 && queued.high_count==1 && queued.constants[292]==-1.f);
}

int main(int argc,char** argv) {
    Test_Frame_Bindings();
    if (argc==2 && !std::strcmp(argv[1],"WINDOWED")) {
        char background[2]{};
        assert(GetEnvironmentVariableA("EAW_DEV_BACKGROUND",background,2)==1 && background[0]=='1');
        Test_Device();
    }
    metrics={};
    Pass_Budget budget;
    for (unsigned i=0;i<4;++i) {
        assert(!budget.Exhausted());
        ++metrics.draws;
        ++metrics.fences;
    }
    assert(budget.Exhausted());
    assert(!Pass_Budget{}.Exhausted());
    Test(Mode::Inline,0);
    Test(Mode::Worker,0);
    Test(Mode::Worker,13);
    Test<true>(Mode::Worker,0);
    Test<true>(Mode::Worker,13);
    // Repeated fences often beat the worker. Stress rapid slot reuse and
    // closure while callbacks are queued, checking every primitive in order.
    {
        metrics={};
        mode=Mode::Worker;
        Sink sink;
        Stream<Sink,1> race;
        constexpr unsigned total=40000;
        for (unsigned i=0;i<total;++i) {
            auto& cmd=race.Begin(&sink);
            cmd.vertices=i+1;
            cmd.triangles=1;
            race.Commit();
            if (i%3) race.Fence();
            if (i%511==0) race.Close();
        }
        race.Close();
        assert(sink.events.size()==4*total && metrics.draws==total);
        assert(metrics.worker_draws+metrics.reclaimed==total);
        for (unsigned i=0;i<total;++i) assert(sink.events[4*i+2]==i+1);
    }
    metrics={};
    mode=Mode::Worker;
    Sink actual;
    Stream<Sink,1> single;
    auto& draw=single.Begin(&actual);
    draw.vertices=3;
    draw.triangles=1;
    single.Commit(false);
    assert(!actual.worker_calls && metrics.draws==1);
    std::puts("PASS ordered mesh commands, copied constants, barriers, reset, failure and shutdown");
}
