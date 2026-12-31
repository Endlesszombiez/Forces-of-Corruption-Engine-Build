// Standalone MSVC x64 /std:c++20 /O2 /EHsc /Isrc /DNOMINMAX /DWIN32_LEAN_AND_MEAN.
// Link d3d9.lib and user32.lib. Add WINDOWED with EAW_DEV_BACKGROUND=1
// to compare overlapping translucent test geometry on a private target.
#include "game/render/mesh_submission.hpp"
#include "game/render/frame_mesh.hpp"
#include "game/render/frame_consumer.hpp"
#include "game/render/frame_state.hpp"
#include "game/render/private_output.hpp"
#include "game/render/rigid_snapshot.hpp"
#include <d3dcompiler.h>
#ifdef TEST_STATIC_DXVK
// Link the current build's foc_vulkan.lib, foc_display.lib and their system libraries.
namespace engine::graphics { IDirect3D9* Create_Vulkan_Api() noexcept; }
#endif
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
static void Check_Isolation(IDirect3DDevice9* device,IDirect3DDevice9* foreign,IDirect3DSurface9* cpu,
                            engine::graphics::frames::Mesh mesh,D3DMULTISAMPLE_TYPE multisample,
                            void (*check)(HRESULT)) {
    using namespace engine::graphics::frames;
    using namespace engine::graphics::frames::frame_state_detail;
    using Microsoft::WRL::ComPtr;
    using private_output::Reason;
    static_assert(private_output::Combine(S_OK,S_OK)==S_OK);
    static_assert(private_output::Combine(E_FAIL,S_OK)==E_FAIL);
    static_assert(private_output::Combine(S_OK,E_FAIL)==E_FAIL);
    static_assert(private_output::Combine(E_FAIL,D3DERR_INVALIDCALL)==D3DERR_INVALIDCALL);
    static_assert(private_output::Combine(D3DERR_DEVICELOST,E_FAIL)==D3DERR_DEVICELOST);
    static_assert(private_output::Combine(E_FAIL,D3DERR_DEVICENOTRESET)==D3DERR_DEVICENOTRESET);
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
    using namespace isolated_sample;
    Isolated_World_Recorder recorder;
    Isolated_Sample_Token token;
    assert(Eligible(recorder.Begin(*src,.25f)));
    engine::graphics::rigid::Pose pose{1,{{1,0,0,-.5f,0,1,0,0,0,0,1,0}},{{1,0,0,1.5f,0,1,0,0,0,0,1,0}}};
    mesh.low=2;
    mesh.high_first=73;
    mesh.high_count=1;
    Isolated_Mesh_Draw typed{};
    typed.mesh=mesh;
    typed.pose=pose;
    typed.base_alpha=.25f;
    for (int i=8;i<12;++i) typed.constants[i]=1;
    assert(Eligible(recorder.Record(*src,std::move(typed))));
    assert(Eligible(recorder.Close(*src,token)));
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
    // Read the restored device independently of the production verifier.
    // The state block owns most of these values.
    struct Native {
        DWORD states[6]{};
        float constants[2][4]{};
        D3DMATRIX world{};
        ComPtr<IDirect3DVertexBuffer9> stream;
        UINT offset=0,stride=0;
        ComPtr<IDirect3DIndexBuffer9> indices;
        ComPtr<IDirect3DVertexDeclaration9> declaration;
        ComPtr<IDirect3DVertexShader9> vertex;
        ComPtr<IDirect3DPixelShader9> pixel;
    };
    auto native=[&] {
        Native n;
        const D3DRENDERSTATETYPE names[]={D3DRS_ZENABLE,D3DRS_ZWRITEENABLE,D3DRS_ZFUNC,
            D3DRS_ALPHABLENDENABLE,D3DRS_CULLMODE,D3DRS_COLORWRITEENABLE};
        for (unsigned i=0;i<6;++i) check(device->GetRenderState(names[i],&n.states[i]));
        check(device->GetVertexShaderConstantF(1,n.constants[0],1));
        check(device->GetVertexShaderConstantF(73,n.constants[1],1));
        check(device->GetTransform(D3DTS_WORLD,&n.world));
        check(device->GetStreamSource(0,&n.stream,&n.offset,&n.stride));
        check(device->GetIndices(&n.indices));
        check(device->GetVertexDeclaration(&n.declaration));
        check(device->GetVertexShader(&n.vertex));
        check(device->GetPixelShader(&n.pixel));
        return n;
    };
    const auto before=native();
    auto verify_state=[&] {
        verify_output(saved);
        const auto now=native();
        assert(!std::memcmp(before.states,now.states,sizeof now.states));
        assert(!std::memcmp(before.constants,now.constants,sizeof now.constants));
        assert(!std::memcmp(&before.world,&now.world,sizeof now.world));
        assert(before.stream==now.stream && before.offset==now.offset && before.stride==now.stride);
        assert(before.indices==now.indices && before.declaration==now.declaration);
        assert(before.vertex==now.vertex && before.pixel==now.pixel);
    };

    auto color_surface=[&](IDirect3DDevice9* owner,unsigned size,D3DFORMAT format,D3DMULTISAMPLE_TYPE rate) {
        ComPtr<IDirect3DSurface9> out;
        check(owner->CreateRenderTarget(size,size,format,rate,0,FALSE,&out,nullptr));
        return out;
    };
    auto depth_surface=[&](IDirect3DDevice9* owner,unsigned size,D3DFORMAT format,D3DMULTISAMPLE_TYPE rate) {
        ComPtr<IDirect3DSurface9> out;
        check(owner->CreateDepthStencilSurface(size,size,format,rate,0,FALSE,&out,nullptr));
        return out;
    };
    auto pair=[&](IDirect3DSurface9* color,IDirect3DSurface9* depth) {
        private_output::Pair out;
        assert(out.Adopt(device,color,depth)==Reason::Accepted);
        return out;
    };
    const auto isolated=pair(secondary.color.Get(),secondary.depth.Get());
    const auto other_rate=samples==1 ? D3DMULTISAMPLE_4_SAMPLES : D3DMULTISAMPLE_NONE;
    const auto small_color=color_surface(device,64,D3DFMT_A8R8G8B8,multisample);
    const auto small_depth=depth_surface(device,64,D3DFMT_D24S8,multisample);
    const auto rate_color=color_surface(device,128,D3DFMT_A8R8G8B8,other_rate);
    const auto rate_depth=depth_surface(device,128,D3DFMT_D24S8,other_rate);
    unsigned adoptions=0;
    auto deny=[&](Reason why,IDirect3DSurface9* color,IDirect3DSurface9* depth) {
        // A failed adoption must also discard an earlier valid pair.
        auto out=isolated;
        assert(out.Adopt(device,color,depth)==why);
        assert(out.Replaces(device,saved)==Reason::Incomplete);
        ++adoptions;
    };
    {
        auto* color=secondary.color.Get();
        auto* depth=secondary.depth.Get();
        deny(Reason::Incomplete,nullptr,depth);
        deny(Reason::Incomplete,color,nullptr);
        deny(Reason::Alias,color,color);
        deny(Reason::Surface,depth,color);
        deny(Reason::Device,color_surface(foreign,128,D3DFMT_A8R8G8B8,multisample).Get(),depth);
        deny(Reason::Device,color,depth_surface(foreign,128,D3DFMT_D24S8,multisample).Get());
        deny(Reason::Extent,small_color.Get(),depth);
        deny(Reason::Extent,color,small_depth.Get());
        deny(Reason::Samples,rate_color.Get(),depth);
        deny(Reason::Samples,color,rate_depth.Get());
        ComPtr<IDirect3DTexture9> texture;
        ComPtr<IDirect3DSurface9> level,back;
        check(device->CreateTexture(128,128,1,D3DUSAGE_RENDERTARGET,D3DFMT_A8R8G8B8,D3DPOOL_DEFAULT,&texture,nullptr));
        check(texture->GetSurfaceLevel(0,&level));
        deny(Reason::Container,level.Get(),depth);
        check(device->GetBackBuffer(0,0,D3DBACKBUFFER_TYPE_MONO,&back));
        deny(Reason::Container,back.Get(),depth);
        assert(isolated.Replaces(foreign,saved)==Reason::Device);
    }

    // Retain every attempted packet through the fences checked below.
    std::vector<std::unique_ptr<Tape>> retained;
    auto execute=[&](Tape& t) {
        assert(t.Push("EndScene",[](IDirect3DDevice9* d) noexcept { return d->EndScene(); }));
        worker.Submit(t.Commands());
        worker.Join_Frame();
        assert(t.result.thread!=GetCurrentThreadId());
    };
    struct Attempt { private_output::Receipt receipt; HRESULT failure,lost; unsigned samples; };
    auto dst=packet(2);
    dst->source=src.get();
    Isolated_Sample_Plan plan;
    assert(Eligible(Prepare_Isolated_Sample(*src,*dst,slice,token,.75f,plan)));
    auto attempt=[&](Tape& source,const Tape::Slice& range,const private_output::Pair& output,
                     const Output_State& expected,float alpha,unsigned serial) {
        auto t=packet(2);
        t->source=&source;
        // Tamper with an approved plan to exercise independent worker checks.
        Isolated_Sample_Plan candidate;
        assert(Eligible(Prepare_Isolated_Sample(source,*t,slice,token,.75f,candidate)));
        t->serial=serial;
        candidate.slice=range;
        candidate.alpha=alpha;
        const auto* command=t->Store("SampleScene",private_output::Sample{output,expected,candidate});
        assert(command);
        execute(*t);
        assert(t->result.errors==1);
        Attempt out{command->receipt,t->result.failure,t->result.lost,t->result.samples};
        retained.push_back(std::move(t));
        return out;
    };
    // A refusal must leave both the bindings and the private pixels alone.
    constexpr DWORD marker=0xff204060;
    check(device->SetRenderTarget(0,secondary.color.Get()));
    check(device->SetDepthStencilSurface(secondary.depth.Get()));
    check(device->Clear(0,nullptr,D3DCLEAR_TARGET|D3DCLEAR_ZBUFFER,marker,1,0));
    check(saved.Apply(device));
    verify_state();
    unsigned refusals=0;
    auto refuse=[&](Reason why,const private_output::Pair& output,const Output_State& expected,
                    const Tape::Slice& range,float alpha=.75f,unsigned serial=2) {
        const auto result=attempt(*src,range,output,expected,alpha,serial);
        assert(result.receipt.reason==why && !result.receipt.entered);
        assert(result.failure==D3DERR_INVALIDCALL && result.receipt.work==result.failure);
        assert(!result.samples && result.lost==S_OK);
        ++refusals;
    };
    refuse(Reason::Incomplete,{},saved,slice);
    refuse(Reason::Alias,pair(primary.color.Get(),secondary.depth.Get()),saved,slice);
    refuse(Reason::Alias,pair(secondary.color.Get(),primary.depth.Get()),saved,slice);
    refuse(Reason::Alias,pair(primary.color.Get(),primary.depth.Get()),saved,slice);
    refuse(Reason::Extent,pair(small_color.Get(),small_depth.Get()),saved,slice);
    refuse(Reason::Samples,pair(rate_color.Get(),rate_depth.Get()),saved,slice);
    refuse(Reason::Format,pair(color_surface(device,128,D3DFMT_X8R8G8B8,multisample).Get(),
                               secondary.depth.Get()),saved,slice);
    refuse(Reason::Format,pair(secondary.color.Get(),
                               depth_surface(device,128,D3DFMT_D24X8,multisample).Get()),saved,slice);
    Output_State stale=saved;
    ++stale.viewport.X;
    refuse(Reason::Baseline,isolated,stale,slice);
    stale=saved;
    stale.colors[0]=secondary.color;
    refuse(Reason::Baseline,isolated,stale,slice);
    refuse(Reason::Source,isolated,saved,slice,.25f);
    refuse(Reason::Source,isolated,saved,slice,1.5f);
    refuse(Reason::Source,isolated,saved,slice,.75f,3);
    refuse(Reason::Source,isolated,saved,slice,1.f);
    refuse(Reason::Commands,isolated,saved,{});
    auto range=slice;
    range.device=foreign;
    refuse(Reason::Source,isolated,saved,range);
    range=slice;
    ++range.generation;
    refuse(Reason::Source,isolated,saved,range);
    range=slice;
    ++range.frame;
    refuse(Reason::Source,isolated,saved,range);
    range=slice;
    range.controls^=_MM_FLUSH_ZERO_MASK;
    refuse(Reason::Source,isolated,saved,range);
    range=slice;
    range.serial=~0ull;
    refuse(Reason::Source,isolated,saved,range,.75f,0);
    range=slice;
    range.whole=true;
    refuse(Reason::Commands,isolated,saved,range);
    range=slice;
    range.draws=0;
    refuse(Reason::Commands,isolated,saved,range);
    range=slice;
    range.draws=2;
    refuse(Reason::Commands,isolated,saved,range);
    {
        // The same mesh behind a recorded state change is not admissible.
        auto mixed=packet(1);
        mixed->Start_World(.25f);
        assert(mixed->Push("SetRenderState",[](IDirect3DDevice9*) noexcept -> HRESULT { return S_OK; }));
        assert(mixed->Push("DrawMesh",[](IDirect3DDevice9*) noexcept -> HRESULT { return S_OK; }));
        mixed->Close_World();
        execute(*mixed);
        assert(!mixed->result.errors);
        refuse(Reason::Commands,isolated,saved,mixed->Freeze(false));
        retained.push_back(std::move(mixed));
    }
    {
        // An identically labelled, successful single draw has no typed token.
        auto impostor=packet(1);
        impostor->Start_World(.25f);
        assert(impostor->Push("DrawMesh",[](IDirect3DDevice9*) noexcept {
            assert(sample_alpha<0);
            return S_OK;
        }));
        impostor->Close_World();
        execute(*impostor);
        assert(!impostor->result.errors && impostor->result.samples==1);
        refuse(Reason::Commands,isolated,saved,impostor->Freeze(false));
        retained.push_back(std::move(impostor));
    }
    verify_state();
    D3DCAPS9 caps{};
    check(device->GetDeviceCaps(&caps));
    const bool mrt=caps.NumSimultaneousRTs>1;
    if (mrt) {
        const auto extra=color_surface(device,128,D3DFMT_A8R8G8B8,multisample);
        check(device->SetRenderTarget(1,extra.Get()));
        Output_State multiple;
        check(multiple.Read_Output(device,saved.targets));
        assert(multiple.colors[1]==extra);
        refuse(Reason::Mrt,isolated,multiple,slice);
        verify_output(multiple);
        check(device->SetRenderTarget(1,nullptr));
        verify_state();
    }
    const auto untouched=pixels(secondary.color.Get());
    for (const auto pixel:untouched) assert(pixel==marker);

    // Inject faults into the output scope itself. Do not admit an arbitrary
    // callback into the replay range just to exercise failure restoration.
    auto fail=[&](auto action) {
        auto t=packet(2);
        auto receipt=std::make_shared<private_output::Receipt>();
        assert(t->Push("FaultOutput",[action,isolated,saved,receipt](IDirect3DDevice9* d) noexcept {
            private_output::Scope scope(isolated,*receipt);
            const auto hr=scope.Begin(d,saved);
            return FAILED(hr) ? hr : scope.Finish(action(d));
        }));
        execute(*t);
        assert(t->result.errors==1);
        Attempt result{*receipt,t->result.failure,t->result.lost,t->result.samples};
        assert(result.receipt.entered && result.receipt.restoration==S_OK);
        assert(result.failure==result.receipt.work);
        verify_state();
        retained.push_back(std::move(t));
        return result;
    };
    // Draw, disturb state of every kind restored by the transaction, then fail.
    auto disturb=[mesh](IDirect3DDevice9* d) noexcept -> HRESULT {
        const float constants[]={0,0,0,0,.5f,0,0,0,.25f,.5f,.75f,1};
        const D3DVIEWPORT9 viewport{1,2,30,40,0,1};
        const RECT scissor{3,4,50,60};
        D3DMATRIX world{};
        world._11=world._22=world._33=world._44=3;
        HRESULT hr=mesh.Submit(d,constants);
        if (SUCCEEDED(hr)) hr=d->SetRenderState(D3DRS_ZFUNC,D3DCMP_ALWAYS);
        if (SUCCEEDED(hr)) hr=d->SetRenderState(D3DRS_ALPHABLENDENABLE,TRUE);
        if (SUCCEEDED(hr)) hr=d->SetTransform(D3DTS_WORLD,&world);
        if (SUCCEEDED(hr)) hr=d->SetStreamSource(0,nullptr,0,0);
        if (SUCCEEDED(hr)) hr=d->SetIndices(nullptr);
        if (SUCCEEDED(hr)) hr=d->SetPixelShader(nullptr);
        if (SUCCEEDED(hr)) hr=d->SetViewport(&viewport);
        if (SUCCEEDED(hr)) hr=d->SetScissorRect(&scissor);
        // A distinct status proves that every setter above succeeded.
        return SUCCEEDED(hr) ? E_ABORT : hr;
    };
    auto failed=fail(disturb);
    assert(failed.failure==E_ABORT && failed.receipt.reason==Reason::Replay);
    assert(!failed.samples && failed.lost==S_OK);
    // This only injects the status. It does not simulate actual device loss.
    failed=fail([](IDirect3DDevice9*) noexcept -> HRESULT { return D3DERR_DEVICELOST; });
    assert(failed.failure==D3DERR_DEVICELOST && failed.lost==D3DERR_DEVICELOST);
    assert(failed.receipt.reason==Reason::Replay);
    // A draw callback that switches outputs reports success but cannot pass.
    failed=fail([color=primary.color,depth=primary.depth](IDirect3DDevice9* d) noexcept -> HRESULT {
        const HRESULT hr=d->SetRenderTarget(0,color.Get());
        return FAILED(hr) ? hr : d->SetDepthStencilSurface(depth.Get());
    });
    assert(failed.failure==D3DERR_INVALIDCALL && failed.receipt.reason==Reason::Escaped);
    failed=fail([](IDirect3DDevice9* d) noexcept -> HRESULT {
        const D3DVIEWPORT9 viewport{1,2,30,40,0,1};
        return d->SetViewport(&viewport);
    });
    assert(failed.failure==D3DERR_INVALIDCALL && failed.receipt.reason==Reason::Escaped);
    // An early return before Finish must still restore the primary.
    private_output::Receipt abandoned;
    {
        private_output::Scope scope(isolated,abandoned);
        check(scope.Begin(device,saved));
    }
    assert(abandoned.entered && abandoned.work==E_ABORT && abandoned.restoration==S_OK);
    verify_state();
    // Detect a mismatch after native setters succeed, then repair it.
    assert(private_output::Verify(saved,device)==S_OK);
    assert(private_output::Restore(saved,foreign)==D3DERR_INVALIDCALL);
    D3DMATRIX moved=saved.world;
    moved._41+=1;
    check(device->SetTransform(D3DTS_WORLD,&moved));
    assert(private_output::Verify(saved,device)==D3DERR_INVALIDCALL);
    assert(private_output::Restore(saved,device)==S_OK);
    check(device->SetStreamSource(0,nullptr,0,0));
    assert(private_output::Verify(saved,device)==D3DERR_INVALIDCALL);
    assert(private_output::Restore(saved,device)==S_OK);
    verify_state();
    // No refused or failed sample may have reached the original output.
    assert(pixels(primary.color.Get())==left);

    // The positive case reuses the same pair after every failure above.
    const auto* sampled=dst->Store("SampleScene",private_output::Sample{isolated,saved,plan});
    assert(sampled);
    submit(*dst,secondary);
    assert(dst->result.thread==src->result.thread && src->result.samples==1);
    assert(sampled->receipt.reason==Reason::Accepted && sampled->receipt.entered);
    assert(sampled->receipt.work==S_OK && sampled->receipt.restoration==S_OK);
    verify_state();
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
    std::printf("PASS D3D9 private output %ux, %u adoptions and %u samples refused, 4 output faults restored, MRT %s\n",
                samples,adoptions,refusals,mrt ? "refused" : "not exercised");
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
#ifdef TEST_STATIC_DXVK
        api.Attach(engine::graphics::Create_Vulkan_Api());
#else
        api.Attach(Direct3DCreate9(D3D_SDK_VERSION));
#endif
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
            // A second hidden device owns only surfaces used to prove refusal.
            auto other=CreateWindowExW(WS_EX_NOACTIVATE|WS_EX_TOOLWINDOW,L"STATIC",L"",WS_POPUP,
                                       0,0,128,128,nullptr,nullptr,GetModuleHandleW(nullptr),nullptr);
            assert(other && !IsWindowVisible(other));
            {
                auto parameters=pp;
                parameters.hDeviceWindow=other;
                ComPtr<IDirect3DDevice9> foreign;
                check(api->CreateDevice(0,D3DDEVTYPE_HAL,other,D3DCREATE_MULTITHREADED |
                    D3DCREATE_HARDWARE_VERTEXPROCESSING | D3DCREATE_NOWINDOWCHANGES,&parameters,&foreign));
                for (auto rate:{D3DMULTISAMPLE_NONE,D3DMULTISAMPLE_4_SAMPLES})
                    Check_Isolation(device.Get(),foreign.Get(),cpu.Get(),fixture,rate,check);
            }
            DestroyWindow(other);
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
