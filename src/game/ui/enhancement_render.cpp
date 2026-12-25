#include "enhancements.hpp"
#include "enhancement_panel.hpp"
#include "game/render/device.hpp"
#include "game/render/vulkan_display.hpp"
#include "game/render/device_cache.hpp"
#include <wrl/client.h>
#include <objidl.h>
#include <cmath>
#include <cstdio>
using std::min;
using std::max;
#include <gdiplus.h>
#pragma comment(lib, "gdiplus.lib")

namespace engine::ui::enhancements {
namespace {
using namespace Gdiplus;
using Microsoft::WRL::ComPtr;
ComPtr<IDirect3DTexture9> sheet, counter;
constexpr ARGB White = 0xffecf6ff, Blue = 0xff8ce4ff, Gold = 0xffffce79,
    Subtle = 0xffa1b7cc, Rule = 0xff26435b, Muted = 0xff7894aa, Surface = 0xff081421;

struct Drawing {
    Graphics& g;
    void Fill(Box b, ARGB color) {
        SolidBrush brush(color);
        g.FillRectangle(&brush, b.X, b.Y, b.W, b.H);
    }
    void Stroke(Box b, ARGB color) {
        Pen p(color);
        g.DrawRectangle(&p, b.X, b.Y, b.W, b.H);
    }
    void Line(int x, int y, int x2, int y2, ARGB color, float weight = 1) {
        Pen p(color, weight);
        g.DrawLine(&p, x, y, x2, y2);
    }
    void Text(const wchar_t* value, Box b, float size, ARGB ink, bool bold = false,
              StringAlignment align = StringAlignmentNear) {
        Font font(L"Segoe UI", size, bold ? FontStyleBold : FontStyleRegular, UnitPixel);
        SolidBrush brush(ink);
        StringFormat format;
        format.SetLineAlignment(StringAlignmentCenter);
        format.SetAlignment(align);
        format.SetFormatFlags(StringFormatFlagsNoWrap);
        format.SetTrimming(StringTrimmingEllipsisCharacter);
        g.DrawString(value, -1, &font, RectF(float(b.X), float(b.Y), float(b.W), float(b.H)), &format, &brush);
    }
    void Toggle(Box b, bool checked, bool enabled) {
        int x = b.X + b.W - 80, y = b.Y + b.H / 2 - 12;
        ARGB accent = enabled ? (checked ? Blue : Subtle) : Muted;
        Text(checked ? L"ON" : L"OFF", {x - 60, y, 49, 24}, 13, accent, true, StringAlignmentFar);
        Fill({x, y, 56, 24}, checked && enabled ? 0xff18526e : Surface);
        Stroke({x, y, 56, 24}, accent);
        Fill({x + (checked ? 32 : 4), y + 4, 20, 16}, accent);
    }
    void Button(int id, Box b, const wchar_t* label) {
        const bool focus = id == panel.Focus;
        const bool primary = id == Apply;
        Fill(b, primary ? (focus ? 0xffffe0a5 : Gold) : (focus ? 0xff183b51 : 0xff0e2031));
        Stroke(b, focus ? White : primary ? Gold : 0xff42637a);
        Text(label, b, 16, primary ? Surface : White, true, StringAlignmentCenter);
    }
    void Icon(settings::Feature id, int x, int y, ARGB ink) {
        Pen pen(ink, 1.6f);
        switch (id) {
        case settings::Feature::Frame_Rate:
            Line(x-12,y+7,x-12,y-1,ink,3); Line(x-5,y+7,x-5,y-7,ink,3);
            Line(x+2,y+7,x+2,y+1,ink,3); Line(x+9,y+7,x+9,y-11,ink,3);
            Line(x-15,y+11,x+13,y+11,ink); break;
        case settings::Feature::Vulkan:
            Line(x-14,y-10,x,y+11,ink,3); Line(x,y+11,x+14,y-10,ink,3);
            Line(x-6,y-10,x,y-1,ink,2); Line(x,y-1,x+6,y-10,ink,2); break;
        case settings::Feature::Native_4K:
            g.DrawRectangle(&pen,x-14,y-10,28,18);
            Line(x,y+8,x,y+12,ink); Line(x-8,y+12,x+8,y+12,ink,2); break;
        case settings::Feature::UI_Scaling:
            g.DrawRectangle(&pen,x-12,y-1,13,12);
            Line(x-2,y+1,x+11,y-12,ink,2); Line(x+11,y-12,x+11,y-4,ink,2);
            Line(x+11,y-12,x+3,y-12,ink,2); break;
        case settings::Feature::Model_Viewer: {
            Point points[] = {{x,y-14},{x+12,y-7},{x+12,y+7},{x,y+14},{x-12,y+7},{x-12,y-7}};
            g.DrawPolygon(&pen,points,6);
            for (int i : {1,3,5}) g.DrawLine(&pen,x,y,points[i].X,points[i].Y);
            break;
        }
        case settings::Feature::Model_Import:
            g.DrawLine(&pen,x,y-13,x,y+4); g.DrawLine(&pen,x-7,y-3,x,y+4); g.DrawLine(&pen,x+7,y-3,x,y+4);
            g.DrawLine(&pen,x-12,y+4,x-12,y+11); g.DrawLine(&pen,x+12,y+4,x+12,y+11);
            g.DrawLine(&pen,x-12,y+11,x+12,y+11); break;
        default:
            for (int offset : {-6,0,6}) {
                g.DrawLine(&pen,x-13,y+offset,x,y+offset+6);
                g.DrawLine(&pen,x,y+offset+6,x+13,y+offset);
            }
            g.DrawLine(&pen,x-13,y-6,x,y-12); g.DrawLine(&pen,x,y-12,x+13,y-6);
        }
    }
    void Header() {
        LinearGradientBrush wash(Point(0,0), Point(Width,92), Color(0xff153954), Color(0xff091726));
        g.FillRectangle(&wash, 0, 0, Width, 90);
        g.SetClip(Rect(430, 1, Width-432, 88));
        for (int x=455; x<Width; x+=33) Line(x,0,x,90,0x243277a3);
        for (int y=12; y<90; y+=33) Line(440,y,Width,y,0x243277a3);
        for (int r : {39,64,92,128,199}) {
            Pen orbit(0x805695b4);
            g.DrawEllipse(&orbit, 744-r, 85-r, 2*r, 2*r);
        }
        for (int i=0; i<84; ++i) Fill({455+i*173%443, i*31%89, 1+i%2, 1+i%2}, 0x9988bad1);
        Line(518,81,648,35,0xff4e94b6); Line(648,35,787,59,0xff4e94b6);
        Line(787,59,862,22,0xff4e94b6);
        for (Point p : {Point(518,81),Point(648,35),Point(787,59),Point(862,22)}) {
            SolidBrush star(p.X==787 ? Gold : Blue);
            g.FillEllipse(&star,p.X-3,p.Y-3,6,6);
        }
        Pen marker(Gold,1.5f);
        g.DrawEllipse(&marker,777,49,20,20);
        g.ResetClip();
        Text(L"OPTIONS    /    ENGINE", {30,10,390,24}, 13, Gold, true);
        Text(L"Enhancements", {27,29,450,53}, 36, White, true);
    }
    void Paint() {
        g.Clear(Color(Surface));
        Header();
        Fill(MasterBox, panel.Focus == Master ? 0xff1a4054 : 0xff112d41);
        Stroke(MasterBox, panel.Focus == Master ? Gold : 0xff315c78);
        Fill({30,96,4,74}, panel.Draft.Master ? Blue : Muted);
        Text(L"Enable enhancements", {48,104,600,29}, 21, White, true);
        Text(L"Switch everything off without losing your choices.", {49,132,640,25}, 16, Subtle);
        Toggle(MasterBox,panel.Draft.Master,true);
        for (int i=0; i<Rows && panel.Scroll+i<Count; ++i) {
            const int index = panel.Scroll+i;
            auto& entry = settings::Catalog[index];
            Box b = Row(i);
            bool active = panel.Selectable(First+index);
            if (panel.Focus == First+index) {
                Fill(b,0xff143047);
                Stroke(b,0xff4188a9);
            }
            Icon(entry.Id, b.X+30, b.Y+30, active ? Blue : Muted);
            Text(entry.Label, {b.X+61,b.Y+3,547,28}, 18, active ? White : 0xffc0d1e3, true);
            const bool scaling = First + index == ScalingRow && panel.Draft.Enabled(entry.Id);
            Text(entry.Description, {b.X+62,b.Y+29,scaling ? 458 : 592,25}, 15, Subtle);
            if (scaling) {
                auto left = ScaleButton(b,Smaller);
                for (int id : {Smaller, Larger}) {
                    auto box = ScaleButton(b,id);
                    Stroke(box, panel.Focus == id ? Gold : Rule);
                    Text(id == Smaller ? L"−" : L"+", box, 21, panel.Selectable(id) ? Blue : Muted, true, StringAlignmentCenter);
                }
                wchar_t percent[12];
                swprintf_s(percent,L"%d%%",panel.Draft.ScalePercent);
                Text(percent, {left.X+32,left.Y,56,34}, 15, White, true, StringAlignmentCenter);
            }
            if (entry.Available && panel.Draft.Master && !active)
                Text(L"NEEDS VULKAN",{b.X+b.W-150,b.Y,125,b.H},13,Muted,true,StringAlignmentFar);
            else if (entry.Available) Toggle(b,panel.Draft.Selected[index],active);
            else Text(L"PLANNED",{b.X+b.W-150,b.Y,125,b.H},13,Muted,true,StringAlignmentFar);
            if (i+1<Rows) Line(b.X,b.Y+b.H,b.X+b.W,b.Y+b.H,Rule);
        }
        if (Count > Rows) {
            Button(Up, UpBox, L"▲");
            Button(Down, DownBox, L"▼");
        }
        Line(1,566,Width-2,566,Rule);
        Button(Defaults,ResetBox,L"Restore defaults");
        Button(Cancel,CancelBox,L"Cancel");
        Button(Apply,ApplyBox,L"Apply");
        if (panel.Failed) Text(L"Could not save. Check profile access.",{227,579,352,40},16,0xffff987d);
        else {
            const bool restart = panel.Draft.Enabled(settings::Feature::Vulkan) != graphics::Vulkan_Active()
                || panel.Draft.Enabled(settings::Feature::Native_4K) != graphics::Native_4K_Active()
                || (panel.Draft.Enabled(settings::Feature::UI_Scaling) ? panel.Draft.ScalePercent : 100)
                    != int(graphics::Interface_Scale() * 100 + .5f);
            if (panel.Draft != settings::Applied())
                Text(restart ? L"Apply and restart to use display changes" : L"Unsaved changes",{227,579,346,40},15,Gold);
            else if (restart)
                Text(L"Display settings pending or unsupported",{227,579,346,40},15,Gold);
        }
        Stroke({1,1,Width-2,Height-2},0xff598ba4);
        for (int x : {1,Width-33}) for (int y : {1,Height-2}) Line(x,y,x+31,y,Blue,2);
    }
};

// Rasterize only on a change. Managed textures survive a D3D9 reset and are
// explicitly dropped on device destruction. No game files supply this panel.
bool Drawing_Available() {
    struct Library {
        ULONG_PTR Token = 0;
        Library() { GdiplusStartupInput input; GdiplusStartup(&Token, &input, nullptr); }
        ~Library() { if (Token) GdiplusShutdown(Token); }
    };
    static Library library;
    return library.Token != 0;
}

template<class Paint>
bool Rasterize(ComPtr<IDirect3DTexture9>& texture, int width, int height, Paint paint) {
    if (!Drawing_Available()) return false;
    if (!texture && FAILED(graphics::Device()->CreateTexture(width*2,height*2,1,0,
            D3DFMT_A8R8G8B8,D3DPOOL_MANAGED,&texture,nullptr))) return false;
    D3DLOCKED_RECT pixels{};
    if (FAILED(texture->LockRect(0,&pixels,nullptr,0))) return false;
    bool ok = false;
    {
        Bitmap bitmap(width*2,height*2,pixels.Pitch,PixelFormat32bppARGB,static_cast<BYTE*>(pixels.pBits));
        Graphics canvas(&bitmap);
        if (canvas.GetLastStatus() == Ok) {
            canvas.SetSmoothingMode(SmoothingModeAntiAlias);
            canvas.SetTextRenderingHint(TextRenderingHintAntiAliasGridFit);
            canvas.ScaleTransform(2,2);
            Drawing drawing{canvas};
            paint(drawing);
            ok = canvas.GetLastStatus() == Ok;
        }
    }
    return SUCCEEDED(texture->UnlockRect(0)) && ok;
}

void Quad(IDirect3DDevice9* d, IDirect3DTexture9* image, float x, float y, float w, float h,
          DWORD color = 0xffffffff) {
    struct Vertex { float X,Y,Z,RHW; DWORD Color; float U,V; };
    x -= .5f; y -= .5f;
    const Vertex v[] = {{x,y,0,1,color,0,0},{x+w,y,0,1,color,1,0},
                        {x,y+h,0,1,color,0,1},{x+w,y+h,0,1,color,1,1}};
    d->SetTexture(0,image);
    d->SetTextureStageState(0,D3DTSS_COLORARG1,image ? D3DTA_TEXTURE : D3DTA_DIFFUSE);
    d->SetTextureStageState(0,D3DTSS_ALPHAARG1,image ? D3DTA_TEXTURE : D3DTA_DIFFUSE);
    d->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP,2,v,sizeof(Vertex));
}

bool Update_Counter() {
    static ULONGLONG start = 0;
    static unsigned frames = 0;
    const auto now = GetTickCount64();
    if (!counter) { start = now; frames = 0; }
    ++frames;
    if (counter && now-start < 500) return true;
    wchar_t label[32] = L"— FPS";
    if (now > start) swprintf_s(label,L"%u FPS",unsigned(1000ull*frames/(now-start)));
    start = now;
    frames = 0;
    return Rasterize(counter,100,30,[&](Drawing& d) {
        d.g.Clear(Color(0xda081421));
        d.Text(label,{0,0,100,30},16,Blue,true,StringAlignmentCenter);
    });
}
}

void Release_Textures() noexcept { sheet.Reset(); counter.Reset(); }

void Draw() {
    const bool fps = settings::Enabled(settings::Feature::Frame_Rate);
    if (!panel.Open && !fps) {
        if (sheet || counter) Release_Textures();
        return;
    }
    auto* d = graphics::Device();
    D3DVIEWPORT9 vp{};
    if (!d || FAILED(d->GetViewport(&vp)) || !vp.Width || !vp.Height) return;
    if (panel.Open && (panel.Dirty || !sheet)) {
        if (!Rasterize(sheet,Width,Height,[](Drawing& draw) { draw.Paint(); })) {
            std::fputs("Enhancements panel could not be rendered.\n",stderr);
            Close();
            return;
        }
        panel.Dirty = false;
    }
    if (!panel.Open) sheet.Reset();
    if (!fps) counter.Reset();
    const bool showCounter = fps && Update_Counter();
    ComPtr<IDirect3DStateBlock9> state;
    if (FAILED(d->CreateStateBlock(D3DSBT_ALL,&state))) { Close(); return; }
    d->SetVertexShader(nullptr);
    d->SetPixelShader(nullptr);
    d->SetFVF(D3DFVF_XYZRHW | D3DFVF_DIFFUSE | D3DFVF_TEX1);
    d->SetRenderState(D3DRS_CULLMODE,D3DCULL_NONE);
    d->SetRenderState(D3DRS_FILLMODE,D3DFILL_SOLID);
    d->SetRenderState(D3DRS_COLORWRITEENABLE,15);
    for (auto mode : {D3DRS_ZENABLE,D3DRS_ZWRITEENABLE,D3DRS_LIGHTING,D3DRS_FOGENABLE,D3DRS_STENCILENABLE,
                      D3DRS_SCISSORTESTENABLE,D3DRS_ALPHATESTENABLE,D3DRS_SEPARATEALPHABLENDENABLE,D3DRS_SRGBWRITEENABLE})
        d->SetRenderState(mode,FALSE);
    d->SetRenderState(D3DRS_ALPHABLENDENABLE,TRUE);
    d->SetRenderState(D3DRS_BLENDOP,D3DBLENDOP_ADD);
    d->SetRenderState(D3DRS_SRCBLEND,D3DBLEND_SRCALPHA);
    d->SetRenderState(D3DRS_DESTBLEND,D3DBLEND_INVSRCALPHA);
    d->SetTextureStageState(0,D3DTSS_TEXCOORDINDEX,0);
    d->SetTextureStageState(0,D3DTSS_TEXTURETRANSFORMFLAGS,D3DTTFF_DISABLE);
    d->SetTextureStageState(0,D3DTSS_COLOROP,D3DTOP_SELECTARG1);
    d->SetTextureStageState(0,D3DTSS_ALPHAOP,D3DTOP_SELECTARG1);
    d->SetTextureStageState(1,D3DTSS_COLOROP,D3DTOP_DISABLE);
    d->SetTextureStageState(1,D3DTSS_ALPHAOP,D3DTOP_DISABLE);
    d->SetSamplerState(0,D3DSAMP_MINFILTER,D3DTEXF_LINEAR);
    d->SetSamplerState(0,D3DSAMP_MAGFILTER,D3DTEXF_LINEAR);
    d->SetSamplerState(0,D3DSAMP_MIPFILTER,D3DTEXF_NONE);
    d->SetSamplerState(0,D3DSAMP_SRGBTEXTURE,0);
    d->SetSamplerState(0,D3DSAMP_ADDRESSU,D3DTADDRESS_CLAMP);
    d->SetSamplerState(0,D3DSAMP_ADDRESSV,D3DTADDRESS_CLAMP);
    const float w = float(vp.Width), h = float(vp.Height);
    const Layout layout(w,h);
    if (panel.Open) {
        Quad(d,nullptr,float(vp.X),float(vp.Y),w,h,0xc0030b14);
        Quad(d,sheet.Get(),vp.X+layout.X,vp.Y+layout.Y,Width*layout.Scale,Height*layout.Scale);
    }
    if (showCounter) {
        const float size = std::max(.85f,layout.Scale) * graphics::Interface_Scale();
        Quad(d,counter.Get(),vp.X+w-112*size,vp.Y+10*size,100*size,30*size);
    }
    if (FAILED(state->Apply())) graphics::Invalidate_Device_Bindings();
}
}
