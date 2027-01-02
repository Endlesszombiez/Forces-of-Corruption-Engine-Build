#include "game/events/imperial_unrest.hpp"
#include "game/application/development_session.hpp"
#include "enhancements.hpp"
#include "update_notice.hpp"
#include "dialog_storage.hpp"
#include "gui_manager_runtime.hpp"
#include "menu_state.hpp"
#include "ingame_options_state.hpp"
#include "game/application/runtime.hpp"
#include "game/application/update_check.hpp"
#include "model_viewer.hpp"
#include "game/render/device.hpp"
#include "game/render/texture_budget.hpp"
#include "game/render/vulkan_display.hpp"
#include "game/render/device_cache.hpp"
#include <wrl/client.h>
#include <objidl.h>
#include "game/render/window_collection.hpp"
#include <chrono>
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
ComPtr<IDirect3DTexture9> sheet, counter, notice, unrestCard;
constexpr int NoticeWidth = 308, NoticeHeight = 92;
constexpr Box DownloadBox{14,44,158,34}, LaterBox{182,44,112,34};
bool dismissed = false, shown = false;
enum class Choice { None, Release, Later };
Choice pressed = Choice::None;

bool Menu_Ready() {
    if (panel.Open || !Main_Menu_Active() || Main_Menu_Dialog_Id() < 0 ||
        !application::Current().Input_Enabled || application::Current().Quit) return false;
    auto* gui = Peek_Primary_GUI_Manager();
    // A confirmation or another dialog above the menu also hides the notice.
    if (!gui || *Primary_GUI_Field<std::uint64_t,0x98>() != 1) return false;
    const auto* menu = static_cast<const Dialog*>(Find_Visible_Dialog_By_Id(gui, Main_Menu_Dialog_Id()));
    return menu && menu->Enabled && !menu->Closed && menu->Fade == 1.f;
}

struct NoticeLayout {
    float Scale, X, Y;
    NoticeLayout(float w, float h) : Scale(std::min(w/1280.f, h/720.f)),
        X(w - (NoticeWidth+14)*Scale), Y(52*Scale) {}
    Choice Hit(float x, float y) const {
        x = (x-X)/Scale;
        y = (y-Y)/Scale;
        return DownloadBox.Contains(x,y) ? Choice::Release :
               LaterBox.Contains(x,y) ? Choice::Later : Choice::None;
    }
};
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
        case settings::Feature::Imperial_Unrest:
            g.DrawEllipse(&pen,x-13,y-13,26,26);
            Line(x,y-8,x,y+3,ink,3);
            Line(x,y+6,x,y+9,ink,3);
            break;
        case settings::Feature::Hyper_Jumping:
            g.DrawEllipse(&pen,x-14,y+4,9,9);
            g.DrawEllipse(&pen,x+5,y-13,9,9);
            g.DrawBezier(&pen,x-11,y+1,x-10,y-8,x-3,y-10,x+2,y-9);
            Line(x-3,y+5,x+5,y-3,ink,2);
            Line(x,y+8,x+7,y+1,ink);
            break;
        case settings::Feature::Model_Viewer: {
            Point points[] = {{x,y-14},{x+12,y-7},{x+12,y+7},{x,y+14},{x-12,y+7},{x-12,y-7}};
            g.DrawPolygon(&pen,points,6);
            for (int i : {1,3,5}) g.DrawLine(&pen,x,y,points[i].X,points[i].Y);
            break;
        }
        default:
            for (int offset : {-6,0,6}) {
                g.DrawLine(&pen,x-13,y+offset,x,y+offset+6);
                g.DrawLine(&pen,x,y+offset+6,x+13,y+offset);
            }
            g.DrawLine(&pen,x-13,y-6,x,y-12); g.DrawLine(&pen,x,y-12,x+13,y-6);
        }
    }
    void Header(UINT width, UINT height) {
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
        wchar_t status[96];
        swprintf_s(status,L"ACTIVE    %ls    •    %u × %u    •    UI %d%%",
                   graphics::Vulkan_Active() ? L"Vulkan" : L"Direct3D 9", width, height,
                   int(graphics::Interface_Scale() * 100 + .5f));
        if (settings::Applied().Requested_Samples()>=0) {
            wchar_t aa[24];
            if (!graphics::Active_Samples()) wcscpy_s(aa,L"    •    AA off");
            else swprintf_s(aa,L"    •    AA %u×",graphics::Active_Samples());
            wcscat_s(status,aa);
        }
        Text(status, {30,10,450,24}, 13, Gold, true);
        Text(panel.Screen==Page::Viewer ? L"Model Viewer" : panel.Screen==Page::Readme ? L"HD units guide" : L"Enhancements", {27,29,450,53}, 36, White, true);
    }
    void GuidePage() {
        Button(Back,BackBox,L"Back   Esc");
        int y=106;
        auto section=[&](const wchar_t* title, const wchar_t* a, const wchar_t* b) {
            Text(title,{36,y,826,30},20,Blue,true);
            Text(a,{36,y+33,826,26},17,White);
            Text(b,{36,y+60,826,26},17,Subtle);
            y+=110;
        };
        section(L"1    Enable HD units and select Apply",
            L"The game creates HD3D beside StarWarsG.exe with one folder per installed model.",
            L"If no folders appear, check write access to the corruption folder. Vulkan is optional.");
        section(L"2    Pick the unit by folder",
            L"Use the model name shown in Model Viewer. For the Tartan, either folder works.",
            L"HD3D\\ev_tartancruiser\\   or   HD3D\\Tartan_cruiser\\");
        section(L"3    Add a compatible .alo file with any filename",
            L"Use 32-bit triangle indices and the original mesh slots, bone palette and materials.",
            L"Keep one replacement per folder. The game checks .alo files in filename order.");
        section(L"4    Restart the game after changing models",
            L"Missing, damaged or incompatible meshes fall back to the original unit.",
            L"Remove the file or turn off HD units to restore the original art. Saves are unchanged.");
        Fill({30,555,840,55},0xff112d41);
        Text(L"Mesh format     ALO  •  0x10004  •  three little-endian uint32 indices per triangle",
             {45,555,812,55},16,Gold,true);
    }
    void ViewerPage() {
        Button(Back,BackBox,L"Back   Esc");
        auto wide=[](const std::string& name){return std::wstring(name.begin(),name.end());};
        Fill({26,110,241,38},0xff143047);
        Stroke({26,110,241,38},Rule);
        Text(viewer.Query.empty() ? L"Type to search…" : wide(viewer.Query).c_str(),{37,110,222,38},16,White);
        for (int i=0; i<Viewer::Rows && viewer.Top+i<int(viewer.Results.size()); ++i) {
            const int item=viewer.Top+i, y=155+i*35;
            const bool chosen=item==viewer.Index;
            if (chosen) { Fill({26,y,241,35},0xff1a4054); Fill({26,y,3,35},Gold); }
            Text(wide(viewer.Results[item]).c_str(),{36,y,224,35},15,chosen ? Gold : Subtle,chosen);
        }
        const auto count=std::to_wstring(viewer.Results.size())+L" models    /    Del clears search";
        Text(count.c_str(),{28,538,245,28},14,Subtle);
        LinearGradientBrush wash(Point(0,110),Point(0,560),Color(0xff193b51),Color(0xff0c1e31));
        g.FillRectangle(&wash,StageBox.X,StageBox.Y,StageBox.W,StageBox.H);
        Stroke(StageBox,Rule);
        if (!viewer.Triangles)
            Text(viewer.Results.empty() ? L"No matching models" : L"No visible mesh in this file",
                StageBox,21,Subtle,true,StringAlignmentCenter);
        else {
            Text(wide(viewer.Results[viewer.Index]).c_str(),{297,118,445,25},17,White,true);
            auto label=std::to_wstring(viewer.Triangles)+L" triangles";
            Text(label.c_str(),{297,143,335,24},14,Subtle);
            Text(viewer.HD ? L"HD  /  32 BIT" : L"ORIGINAL",{734,118,119,25},14,Gold,true,StringAlignmentFar);
        }
        const auto lod=viewer.Highest<0 ? L"Single LOD" : viewer.Level<0 ? std::wstring(L"LOD auto") : L"LOD "+std::to_wstring(viewer.Level);
        const wchar_t* teams[]={L"Neutral",L"Red",L"Blue",L"Green"};
        const wchar_t* labels[]={viewer.AllowHD?L"Prefer HD":L"Stock only",lod.c_str(),
            viewer.Materials?L"Materials":L"Studio",teams[viewer.Team],
            viewer.Animations.empty()?L"No clips":viewer.Playing?L"Next clip":L"Play clip",
            viewer.Assemble?L"Assembled":L"Hull only"};
        for(int i=0;i<6;++i) Button(-2,ViewerControl(i),labels[i]);
        std::wstring info=wide(viewer.Report);
        if(viewer.Playing) info=wide(viewer.Animations[viewer.Clip])+L"   /   F6 cycles to bind pose";
        if(viewer.Assemble) info+=L"   "+std::to_wstring(viewer.Attached)+L" hardpoints";
        if(info.empty()) info=L"Drag to rotate   •   Right-drag to move   •   Wheel to zoom   •   F2–F7 controls";
        Text(info.c_str(),{293,526,568,27},14,Subtle);
        Button(Fit,FitBox,L"Reset view");
    }
    void JumpPage() {
        g.Clear(Color(0x00000000));
        Fill({108,104,684,430},Surface);
        Stroke({108,104,684,430},0xff598ba4);
        Fill({109,105,682,48},0xff143047);
        Text(L"HYPER JUMP   /   EXPERIMENTAL", {145,105,610,48},16,Gold,true);
        Text(L"Risk this fleet on a direct jump?", {143,165,620,44},30,White,true);
        const auto& offer = panel.Jump;
        Text((offer.From + L"  →  " + offer.To).c_str(), {145,210,610,35},21,Blue,true);
        wchar_t odds[120];
        swprintf_s(odds,L"%d%%   Fleet lost",offer.Chances.Loss);
        Text(odds,{145,264,296,44},24,Gold,true);
        swprintf_s(odds,L"%d%%   Safe arrival",offer.Chances.Arrival());
        Text(odds,{453,264,302,44},24,Blue,true);
        Line(145,315,755,315,Rule);
        Text(L"If the jump fails, all regular units are lost permanently.",{145,328,620,32},19,White);
        swprintf_s(odds,L"Each lost hero has a %d%% chance to return on every planet",offer.Chances.Hero);
        Text(odds,{145,361,620,29},19,White);
        Text(L"your faction conquers, until that hero returns.",{145,390,620,29},19,White);
        Button(Cancel,StayBox,L"Cancel   Esc");
        Button(Apply,JumpBox,L"Attempt jump");
    }
    void RestartPage() {
        g.Clear(Color(0x00000000));
        Fill({108,132,684,400},Surface);
        Stroke({108,132,684,400},0xff598ba4);
        Fill({109,133,682,48},0xff143047);
        Text(panel.Mod ? L"MODS" : L"ENHANCEMENTS", {145,133,610,48},16,Gold,true);
        Text(L"Restart now?",{143,202,610,52},32,White,true);
        if (panel.Mod) {
            Text(panel.Mod->Title.c_str(),{145,267,610,38},22,Blue,true);
            Text(L"Choose Later to load this selection on your next launch.",{145,318,610,32},19,White);
            Text(L"Press Esc to return without changing your selection.",{145,354,610,32},18,Subtle);
        } else {
            Text(L"Your settings are saved.",{145,267,610,38},22,Blue,true);
            Text(L"These changes take effect when the game restarts.",{145,318,610,32},19,White);
            Text(Ingame_Options().Audio_Paused ? L"Restarting now will discard any unsaved progress."
                                              : L"Choose Later to keep playing until you restart the game.",
                 {145,354,610,32},18,Ingame_Options().Audio_Paused ? Gold : Subtle);
        }
        if (panel.Failed) Text(L"Could not save this selection. Check the mod and profile folder.",
                              {145,390,610,30},17,0xffff987d);
        Line(145,423,755,423,Rule);
        Button(Cancel,StayBox,L"Later");
        Button(Apply,JumpBox,L"Restart now");
    }
    void Paint(UINT width, UINT height) {
        if (panel.Screen==Page::Restart) { RestartPage(); return; }
        if (panel.Screen==Page::Jump) { JumpPage(); return; }
        g.Clear(Color(Surface));
        Header(width,height);
        if (panel.Screen==Page::Viewer) { ViewerPage(); return; }
        if (panel.Screen==Page::Readme) { GuidePage(); return; }
        Fill(MasterBox, panel.Focus == Master ? 0xff1a4054 : 0xff112d41);
        Stroke(MasterBox, panel.Focus == Master ? Gold : 0xff315c78);
        Fill({30,96,4,74}, panel.Draft.Master ? Blue : Muted);
        Text(L"Enable enhancements", {48,104,600,29}, 21, White, true);
        if (panel.Scroll>=int(settings::Feature::Filtering)-Rows+1) {
            wchar_t memory[110];
            swprintf_s(memory,L"Texture data  %.1f MiB     •     HD mesh buffers  %.1f MiB",
                       graphics::texture_payload.load()/1048576.,graphics::hd_mesh_payload.load()/1048576.);
            Text(memory,{49,132,640,25},16,Subtle);
        } else Text(L"Switch everything off without losing your choices.", {49,132,640,25}, 16, Subtle);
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
            const bool scaling = Adjustable(First+index) && panel.Draft.Enabled(entry.Id);
            Text(entry.Description, {b.X+62,b.Y+29,scaling ? 458 : 592,25}, 15, Subtle);
            if (First+index==ViewerRow && panel.Selectable(View)) Button(View,MoreBox(b),L"Open");
            if (First+index==HDRow) Button(Guide,MoreBox(b),L"Readme");
            if (scaling) {
                auto left = ScaleButton(b,Smaller);
                for (int id : {Smaller, Larger}) {
                    auto box = ScaleButton(b,id);
                    const int button=First+index==ScalingRow ? id : Panel::Adjust(First+index,id);
                    Stroke(box, panel.Focus == button ? Gold : Rule);
                    Text(id == Smaller ? L"−" : L"+", box, 21, panel.Selectable(button) ? Blue : Muted, true, StringAlignmentCenter);
                }
                wchar_t percent[12];
                if (First+index==ScalingRow) swprintf_s(percent,L"%d%%",panel.Draft.ScalePercent);
                else if (First+index==AARow && !panel.Draft.Samples) wcscpy_s(percent,L"Off");
                else swprintf_s(percent,L"%d×",First+index==FilterRow?panel.Draft.Filtering:panel.Draft.Samples);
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
            using graphics::Display_Status;
            const auto state = graphics::Display_State(panel.Draft);
            const wchar_t* message = nullptr;
            if (panel.Draft != settings::Applied())
                message = state == Display_Status::Restart ? L"Apply and restart to use these changes" : L"Unsaved changes";
            else if (state == Display_Status::Restart)
                message = L"Restart to use these changes";
            else if (state == Display_Status::Vulkan_Unavailable)
                message = L"Vulkan unavailable. Using Direct3D 9.";
            else if (state == Display_Status::UHD_Unavailable)
                message = L"Native 4K needs a 3840 × 2160 display.";
            if (message) Text(message,{227,579,346,40},15,Gold);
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
bool Rasterize(ComPtr<IDirect3DTexture9>& texture, int width, int height, Paint paint, float scale=2.f) {
    if (!Drawing_Available()) return false;
    const int w=int(std::ceil(width*scale)), h=int(std::ceil(height*scale));
    D3DSURFACE_DESC desc{};
    if (texture && (FAILED(texture->GetLevelDesc(0,&desc)) || desc.Width!=UINT(w) || desc.Height!=UINT(h))) texture.Reset();
    if (!texture && FAILED(graphics::Device()->CreateTexture(w,h,1,0,
            D3DFMT_A8R8G8B8,D3DPOOL_MANAGED,&texture,nullptr))) return false;
    D3DLOCKED_RECT pixels{};
    if (FAILED(texture->LockRect(0,&pixels,nullptr,0))) return false;
    bool ok = false;
    {
        Bitmap bitmap(w,h,pixels.Pitch,PixelFormat32bppARGB,static_cast<BYTE*>(pixels.pBits));
        Graphics canvas(&bitmap);
        if (canvas.GetLastStatus() == Ok) {
            canvas.SetSmoothingMode(SmoothingModeAntiAlias);
            canvas.SetTextRenderingHint(TextRenderingHintAntiAliasGridFit);
            canvas.ScaleTransform(float(w)/width,float(h)/height);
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

bool Prepare_Notice(std::uint64_t version) {
    if (notice) return true;
    wchar_t label[64];
    swprintf_s(label,L"Engine update   v%u.%u.%u", unsigned(version >> 32),
               unsigned(version >> 16 & 65535), unsigned(version & 65535));
    return Rasterize(notice,NoticeWidth,NoticeHeight,[&](Drawing& d) {
        d.g.Clear(Color(0xf5081421));
        d.Stroke({1,1,NoticeWidth-2,NoticeHeight-2},0xff598ba4);
        d.Text(label,{12,5,284,34},17,White,true);
        d.Fill(DownloadBox,Gold);
        d.Text(L"View on GitHub",DownloadBox,15,Surface,true,StringAlignmentCenter);
        d.Stroke(LaterBox,0xff598ba4);
        d.Text(L"Not now",LaterBox,15,Blue,true,StringAlignmentCenter);
    });
}

constexpr int CardWidth=306, CardHeight=108;
bool Prepare_Unrest(const unrest::Report& r) {
    static unrest::Report last;
    if (unrestCard && last==r) return true;
    const bool ok=Rasterize(unrestCard,CardWidth,CardHeight,[&](Drawing& draw) {
        draw.g.Clear(Color(0xe6081421));
        const ARGB accent=r.Level>=60 ? 0xffff856d : r.Level>=20 ? Gold : 0xff76e5b1;
        draw.Stroke({0,0,CardWidth-1,CardHeight-1},Rule);
        draw.Text(r.Planet.c_str(),{12,5,189,22},16,White,true);
        auto score=L"Unrest  "+std::to_wstring(r.Level);
        draw.Text(score.c_str(),{195,5,99,22},15,accent,true,StringAlignmentFar);
        draw.Fill({12,32,282,4},Rule);
        if (r.Level) draw.Fill({12,32,282*r.Level/100,4},accent);
        draw.Text(r.Status.c_str(),{12,39,282,21},14,accent,true);
        draw.Text(r.Detail.c_str(),{12,60,282,20},14,White);
        draw.Text(r.Forecast.c_str(),{12,80,282,21},14,Subtle);
    });
    if (ok) last=r;
    else unrestCard.Reset();
    return ok;
}

constexpr int CounterWidth=76, CounterHeight=20;
bool Update_Counter() {
    using Clock = std::chrono::steady_clock;
    static Clock::time_point start;
    static std::uint64_t baseline = 0;
    const auto now = Clock::now();
    const auto elapsed = now - start;
    if (counter && elapsed < std::chrono::milliseconds(500)) return true;
    const auto presented = graphics::Main_Window_Presents();
    wchar_t label[32] = L"— FPS";
    if (counter) {
        const double seconds = std::chrono::duration<double>(elapsed).count();
        swprintf_s(label,L"%u FPS",unsigned((presented - baseline) / seconds + 0.5));
    }
    start = now;
    baseline = presented;
    return Rasterize(counter,CounterWidth,CounterHeight,[&](Drawing& d) {
        d.g.Clear(Color(0x00000000));
        d.Text(label,{1,1,CounterWidth-1,CounterHeight-1},13,0xd0000000,true);
        d.Text(label,{0,0,CounterWidth-1,CounterHeight-1},13,0xefffffff,true);
    });
}
}

void Release_Textures() noexcept {
    sheet.Reset(); counter.Reset(); notice.Reset(); unrestCard.Reset(); viewer.Release();
    shown = false;
    pressed = Choice::None;
}

void Draw() {
    const bool fps = settings::Enabled(settings::Feature::Frame_Rate);
    shown = false;
    const auto version = dismissed ? 0 : updates::Available();
    const bool showNotice = version && Menu_Ready();
    if (!showNotice) pressed = Choice::None;
    const auto* report=unrest::Selection();
    if (report && (panel.Open || showNotice || Main_Menu_Active() || !application::Current().Input_Enabled)) report=nullptr;
    if (!panel.Open && !fps && !showNotice && !report) {
        if (sheet || counter || notice || unrestCard) Release_Textures();
        return;
    }
    auto* d = graphics::Device();
    D3DVIEWPORT9 vp{};
    if (!d || FAILED(d->GetViewport(&vp)) || !vp.Width || !vp.Height) return;
    if (panel.Open && panel.Screen==Page::Viewer) viewer.Load();
    static UINT lastWidth=0,lastHeight=0;
    if (panel.Open && (panel.Dirty || !sheet || vp.Width!=lastWidth || vp.Height!=lastHeight)) {
        lastWidth=vp.Width; lastHeight=vp.Height;
        const auto scale=std::clamp(Layout(float(vp.Width),float(vp.Height)).Scale,2.f,4.f);
        if (!Rasterize(sheet,Width,Height,[&](Drawing& draw) { draw.Paint(vp.Width,vp.Height); },scale) &&
            !Rasterize(sheet,Width,Height,[&](Drawing& draw) { draw.Paint(vp.Width,vp.Height); })) {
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
        if (panel.Screen == Page::Jump) panel.JumpShown = true;
        if (panel.Screen == Page::Restart) panel.RestartShown = true;
    }
    if (showNotice && Prepare_Notice(version)) {
        const NoticeLayout box(w,h);
        Quad(d,notice.Get(),vp.X+box.X,vp.Y+box.Y,NoticeWidth*box.Scale,NoticeHeight*box.Scale);
        shown = true;
    }
    if (report && Prepare_Unrest(*report)) {
        static bool logged=false;
        if (!logged && development::Background() && development::Environment("EAW_FORK_UNREST")=="1") {
            std::fprintf(stderr,"Unrest selected planet report rendered\n");
            logged=true;
        }
        const float scale=std::min(w/1280.f,h/720.f);
        Quad(d,unrestCard.Get(),vp.X+w-(CardWidth+14)*scale,vp.Y+64*scale,CardWidth*scale,CardHeight*scale);
    }
    if (showCounter) {
        const float size = std::max(.85f,layout.Scale) * graphics::Interface_Scale();
        Quad(d,counter.Get(),vp.X+6*size,vp.Y+4*size,CounterWidth*size,CounterHeight*size);
    }
    if (panel.Open && panel.Screen==Page::Viewer) viewer.Draw(layout,float(vp.X),float(vp.Y));
    if (FAILED(state->Apply())) graphics::Invalidate_Device_Bindings();
}
}

namespace engine::ui {
bool Handle_Update_Click(HWND window, UINT message, LPARAM point) {
    using namespace enhancements;
    if (message == WM_KILLFOCUS || message == WM_CANCELMODE || message == WM_CAPTURECHANGED)
        pressed = Choice::None;
    if (!shown || (message != WM_LBUTTONDOWN && message != WM_LBUTTONUP && message != WM_LBUTTONDBLCLK))
        return false;
    RECT bounds{};
    if (!Menu_Ready() || !GetClientRect(window,&bounds) || bounds.right <= 0 || bounds.bottom <= 0) {
        pressed = Choice::None;
        return false;
    }
    const NoticeLayout box(float(bounds.right),float(bounds.bottom));
    const Choice hit = box.Hit(short(LOWORD(point)),short(HIWORD(point)));
    if (message != WM_LBUTTONUP) {
        pressed = hit;
        return hit != Choice::None;
    }
    // A result arriving mid-click must never steal the menu's button-up.
    if (pressed == Choice::None) return false;
    if (pressed == hit) {
        dismissed = true;
        shown = false;
        if (hit == Choice::Release) updates::Open_Release();
    }
    pressed = Choice::None;
    return true;
}
}
