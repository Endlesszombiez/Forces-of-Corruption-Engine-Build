// Offscreen ps_1_3 regression. From build/native in an x64 VS tools prompt:
// cl /nologo /std:c++17 /EHsc /MT ..\..\tools\test_vulkan_depth.cpp foc_vulkan.lib foc_display.lib setupapi.lib user32.lib gdi32.lib ole32.lib advapi32.lib shell32.lib version.lib
// test_vulkan_depth.exe
#include <Windows.h>
#include <d3d9.h>
#include <wrl/client.h>
#include <cstdio>
#include <cstdlib>
#include <initializer_list>

namespace engine::graphics {
IDirect3D9* Create_Vulkan_Api() noexcept;
}

using Microsoft::WRL::ComPtr;

static void check(HRESULT result) {
    if (FAILED(result)) {
        std::fprintf(stderr, "Vulkan depth test failed with HRESULT 0x%08lx\n", result);
        std::exit(1);
    }
}

struct Vector { float x, y, z; };
struct Vertex {
    float x, y, z, rhw;
    Vector tex[4];
};

static void test(IDirect3DDevice9* device, unsigned last, unsigned source) {
    // Initialize a texture register, transform it with two consecutive
    // coordinate rows, then write white if the computed depth passes.
    constexpr DWORD dst = 0xb00f0000;
    const DWORD src = 0xb0e40000 + source;
    const DWORD shader[] = {
        D3DPS_VERSION(1, 3), D3DSIO_TEXCOORD, dst + source,
        D3DSIO_TEXM3x2PAD, dst + last - 1, src,
        D3DSIO_TEXM3x2DEPTH, dst + last, src,
        D3DSIO_MOV, 0x800f0000, 0xa0e40000, D3DSIO_END
    };
    ComPtr<IDirect3DPixelShader9> pixel;
    check(device->CreatePixelShader(shader, &pixel));
    check(device->SetPixelShader(pixel.Get()));
    const float white[] = {1, 1, 1, 1};
    check(device->SetPixelShaderConstantF(0, white, 1));
    check(device->SetFVF(D3DFVF_XYZRHW | D3DFVF_TEX4 | D3DFVF_TEXCOORDSIZE3(0) |
        D3DFVF_TEXCOORDSIZE3(1) | D3DFVF_TEXCOORDSIZE3(2) | D3DFVF_TEXCOORDSIZE3(3)));
    check(device->SetRenderState(D3DRS_CULLMODE, D3DCULL_NONE));
    check(device->SetRenderState(D3DRS_ZENABLE, D3DZB_TRUE));
    check(device->SetRenderState(D3DRS_ZFUNC, D3DCMP_LESSEQUAL));

    ComPtr<IDirect3DSurface9> target, readback;
    check(device->GetRenderTarget(0, &target));
    check(device->CreateOffscreenPlainSurface(16, 16, D3DFMT_A8R8G8B8, D3DPOOL_SYSTEMMEM, &readback, nullptr));

    // Source RGB is (.25, .5, 1). The input vertex depth stays .875 so
    // falling back to rasterized depth fails the comparison.
    struct Sample { Vector pad, depth; float expected; };
    const Sample samples[] = {
        {{ 1, 0, 0}, {0, 1, 0}, .5f},
        {{ 1, 1, 0}, {0, 0, 1}, .75f},
        {{ 0, 1, 0}, {0, 2, 1}, .25f},
        {{ 0, 0, 0}, {0, 0, 0}, 1},
        {{-1, 0, 0}, {0, 0, 0}, 1},
        {{-1, 0, 0}, {0, 0, 1}, 0},
        {{ 0, 0, 1}, {1, 0, 0}, 1}
    };
    for (const auto& sample : samples) {
        Vertex vertices[] = {{0, 0, .875f, 1}, {48, 0, .875f, 1}, {0, 48, .875f, 1}};
        for (auto& vertex : vertices) {
            vertex.tex[source] = {.25f, .5f, 1};
            vertex.tex[last - 1] = sample.pad;
            vertex.tex[last] = sample.depth;
        }
        for (float limit : {0.f, .249f, .251f, .499f, .501f, .749f, .751f, .999f, 1.f}) {
            check(device->Clear(0, nullptr, D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER, 0xff000000, limit, 0));
            check(device->BeginScene());
            check(device->DrawPrimitiveUP(D3DPT_TRIANGLELIST, 1, vertices, sizeof(Vertex)));
            check(device->EndScene());
            check(device->GetRenderTargetData(target.Get(), readback.Get()));
            D3DLOCKED_RECT lock{};
            check(readback->LockRect(&lock, nullptr, D3DLOCK_READONLY));
            auto row = static_cast<const BYTE*>(lock.pBits) + 8 * lock.Pitch;
            const bool visible = (reinterpret_cast<const DWORD*>(row)[8] & 0xffffff) == 0xffffff;
            check(readback->UnlockRect());
            if (visible != (sample.expected <= limit)) {
                std::fprintf(stderr, "t%u, t%u depth %.3f limit %.3f visible %d\n", last, source, sample.expected, limit, visible);
                std::exit(1);
            }
        }
    }
    std::printf("PASS texm3x2depth t%u, t%u (7 cases, 63 depth comparisons)\n", last, source);
}

int main() {
    auto window = CreateWindowExW(WS_EX_NOACTIVATE | WS_EX_TOOLWINDOW, L"STATIC", L"",
        WS_POPUP, 0, 0, 16, 16, nullptr, nullptr, GetModuleHandleW(nullptr), nullptr);
    if (!window || IsWindowVisible(window)) return 1;
    ComPtr<IDirect3D9> api;
    api.Attach(engine::graphics::Create_Vulkan_Api());
    if (!api) return 1;
    D3DPRESENT_PARAMETERS params{};
    params.Windowed = TRUE;
    params.hDeviceWindow = window;
    params.BackBufferWidth = params.BackBufferHeight = 16;
    params.BackBufferFormat = D3DFMT_A8R8G8B8;
    params.SwapEffect = D3DSWAPEFFECT_DISCARD;
    params.EnableAutoDepthStencil = TRUE;
    params.AutoDepthStencilFormat = D3DFMT_D24S8;
    ComPtr<IDirect3DDevice9> device;
    check(api->CreateDevice(0, D3DDEVTYPE_HAL, window, D3DCREATE_HARDWARE_VERTEXPROCESSING, &params, &device));
    test(device.Get(), 3, 1); // Both affected stock shaders use t2/t3 with t1.
    test(device.Get(), 2, 0);
    test(device.Get(), 3, 0);
    device.Reset();
    api.Reset();
    DestroyWindow(window);
}
