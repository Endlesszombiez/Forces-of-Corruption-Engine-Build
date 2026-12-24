#include "core/hook.hpp"
#include "game/render/window_state.hpp"
#include <cstdint>
#include <cstddef>
namespace {
struct FormatResource { std::uint8_t Unknown00[0xc]; std::uint32_t Format; };
static_assert(offsetof(FormatResource,Format)==0xc);
struct PresentationSource {
    FormatResource* Resource; std::uint32_t Width, Height;
    std::uint8_t Unknown10[8]; std::uint32_t DepthFormat, WidthMode, HeightMode;
    std::uint8_t Unknown24[4]; std::uint32_t SwapMode;
};
static_assert(offsetof(PresentationSource,Resource)==0); static_assert(offsetof(PresentationSource,Width)==8);
static_assert(offsetof(PresentationSource,Height)==0xc); static_assert(offsetof(PresentationSource,DepthFormat)==0x18);
static_assert(offsetof(PresentationSource,WidthMode)==0x1c); static_assert(offsetof(PresentationSource,HeightMode)==0x20);
static_assert(offsetof(PresentationSource,SwapMode)==0x28);
struct PresentationParameters {
    std::uint32_t Width, Height, Format, BackBufferCount, WidthMode, HeightMode, SwapEffect;
    std::uint8_t Padding1C[4]; void* Window;
    std::uint32_t Windowed, EnableDepth, DepthFormat, Flags, RefreshRate, Interval;
};
static_assert(offsetof(PresentationParameters,Width)==0); static_assert(offsetof(PresentationParameters,Height)==4);
static_assert(offsetof(PresentationParameters,Format)==8); static_assert(offsetof(PresentationParameters,BackBufferCount)==0xc);
static_assert(offsetof(PresentationParameters,WidthMode)==0x10); static_assert(offsetof(PresentationParameters,HeightMode)==0x14);
static_assert(offsetof(PresentationParameters,SwapEffect)==0x18); static_assert(offsetof(PresentationParameters,Window)==0x20);
static_assert(offsetof(PresentationParameters,Windowed)==0x28); static_assert(offsetof(PresentationParameters,EnableDepth)==0x2c);
static_assert(offsetof(PresentationParameters,DepthFormat)==0x30); static_assert(offsetof(PresentationParameters,Flags)==0x34);
static_assert(offsetof(PresentationParameters,RefreshRate)==0x38); static_assert(offsetof(PresentationParameters,Interval)==0x3c);
struct PresentationGlobals {
    std::uint8_t Windowed; std::uint8_t Unknown01[0x17];
    PresentationSource WindowedSource; std::uint8_t Unknown48[0x18];
    PresentationSource FullscreenSource; std::uint8_t OverrideSize;
    std::uint8_t Unknown91[0xf]; PresentationParameters Output;
};
static_assert(offsetof(PresentationGlobals,Windowed)==0); static_assert(offsetof(PresentationGlobals,WindowedSource)==0x18);
static_assert(offsetof(PresentationGlobals,FullscreenSource)==0x60); static_assert(offsetof(PresentationGlobals,OverrideSize)==0x90);
static_assert(offsetof(PresentationGlobals,Output)==0xa0);
struct PresentationRectangle { std::uint32_t Left, Top, Right, Bottom; };
static_assert(offsetof(PresentationRectangle,Left)==0); static_assert(offsetof(PresentationRectangle,Top)==4); static_assert(offsetof(PresentationRectangle,Right)==8); static_assert(offsetof(PresentationRectangle,Bottom)==0xc);
}
namespace leaf {
std::uint32_t Set_Presentation_Parameters_KO(void* window, const void* rectangle) {
    auto* g = engine::graphics::Display_Field<PresentationGlobals,0x0>();
    auto& out = g->Output;
    out.BackBufferCount = 1;
    if (!window) window = *engine::graphics::Window_Main_Field<void*,0x0>();
    const auto* area = rectangle ? static_cast<const PresentationRectangle*>(rectangle) : engine::graphics::Window_Main_Field<PresentationRectangle,0x20>();
    const auto windowed = g->Windowed;
    out.Windowed = windowed;
    out.WidthMode = windowed ? g->WindowedSource.WidthMode : g->FullscreenSource.WidthMode;
    out.HeightMode = windowed ? g->WindowedSource.HeightMode : g->FullscreenSource.HeightMode;
    out.Window = window; out.SwapEffect = 1;
    const auto depth = *engine::graphics::Depth_Enabled_Field<std::uint8_t>();
    out.EnableDepth = depth;
    if (depth) { out.Flags = 2; out.DepthFormat = windowed ? g->WindowedSource.DepthFormat : g->FullscreenSource.DepthFormat; }
    else out.Flags = 0;
    if (g->OverrideSize) {
        out.Width = area->Right - area->Left; out.Height = area->Bottom - area->Top;
        out.Format = (windowed ? g->WindowedSource.Resource : g->FullscreenSource.Resource)->Format;
        const auto interval = windowed ? g->WindowedSource.SwapMode : g->FullscreenSource.SwapMode;
        out.Interval = interval; out.RefreshRate = 0; return interval;
    }
    out.Width = windowed ? g->WindowedSource.Width : g->FullscreenSource.Width;
    out.Height = windowed ? g->WindowedSource.Height : g->FullscreenSource.Height;
    out.Format = (windowed ? g->WindowedSource.Resource : g->FullscreenSource.Resource)->Format;
    out.RefreshRate = *engine::graphics::Fullscreen_Field<std::uint32_t,0x8>();
    const auto interval = windowed ? g->WindowedSource.SwapMode : g->FullscreenSource.SwapMode;
    out.Interval = interval; return interval;
}
REIMPL_REPLACE(0x14017a010, leaf::Set_Presentation_Parameters_KO);
}
