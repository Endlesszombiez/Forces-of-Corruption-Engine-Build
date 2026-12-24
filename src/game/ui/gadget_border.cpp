#include "gadget_border.hpp"
#include "layout.hpp"
#include "game/gui/texture_configuration.hpp"
#include "game/render/texture_wrapper.hpp"
#include <cmath>
namespace engine::ui
{
namespace g = graphics;
namespace
{
float Snap_End(float position, float pixels)
{
    return (std::floor(pixels * position + .5f) - .5f) / pixels;
}
} // namespace
Gadget_Border_Stage::~Gadget_Border_Stage()
{
    while (Count)
    {
        g::Destroy_Texture_Rect(&Values[Count - 1]);
        --Count;
    }
}
void Build_Gadget_Border(Gadget_Border_Stage &staged, const Dialog &dialog, const Gadget &gadget)
{
    const auto *owner = static_cast<const unsigned char *>(dialog.Owner);
    const auto &textures = ::gui::Texture_Storage(owner);
    const auto &atlas = *reinterpret_cast<const atlas::Index *>(owner + 0xa0);
    auto *texture = *reinterpret_cast<TextureClass *const *>(owner + 0xb0);
    const std::string_view name(gadget.Name.c_str(), gadget.Name.Size);
    const float iw = 1.f / (Layout_Mode() ? static_cast<float>(Layout_Render_Width()) : 1024.f);
    const float ih = 1.f / (Layout_Mode() ? static_cast<float>(Layout_Render_Height()) : 768.f);
    const float left = dialog.X + gadget.Geometry[0], top = dialog.Y + gadget.Geometry[1];
    const float right = left + gadget.Geometry[2], bottom = top + gadget.Geometry[3];
    std::uint32_t uv[4]{};
    auto lookup = [&](int id) { ::gui::Read_Texture_Rect(textures, atlas, name, id, uv); };
    auto append = [&](float x, float y, float w, float h)
    {
        auto *r = &staged.Values[staged.Count];
        g::Construct_Texture_Rect_Resource(r, x, y, w, h, texture);
        ++staged.Count;
        g::Set_Texture_Rect_Pixels(r, uv[0], uv[1], uv[2], uv[3]);
    };
    auto alignRight = [&](float end)
    {
        auto &r = staged.Values[staged.Count - 1].Base;
        g::Set_Draw_Extent(&r, Snap_End(end, static_cast<float>(Layout_Render_Width())) - r.X,
                           r.Height);
    };
    auto alignBottom = [&](float end)
    {
        auto &r = staged.Values[staged.Count - 1].Base;
        g::Set_Draw_Extent(&r, r.Width,
                           Snap_End(end, static_cast<float>(Layout_Render_Height())) - r.Y);
    };
    lookup(0x4b);
    append(left, top, static_cast<float>(uv[2]) * iw, static_cast<float>(uv[3]) * ih);
    const float tlRight = static_cast<float>(uv[2]) * iw + left,
                tlBottom = static_cast<float>(uv[3]) * ih + top;
    lookup(0x46);
    float h = static_cast<float>(uv[3]) * ih;
    append(left, bottom - h, static_cast<float>(uv[2]) * iw, h);
    const float blRight = static_cast<float>(uv[2]) * iw + left,
                blTop = bottom - static_cast<float>(uv[3]) * ih;
    lookup(0x47);
    h = static_cast<float>(uv[3]) * ih;
    float w = static_cast<float>(uv[2]) * iw;
    append(right - w, bottom - h, w, h);
    const float brLeft = right - static_cast<float>(uv[2]) * iw,
                brTop = bottom - static_cast<float>(uv[3]) * ih;
    lookup(0x4c);
    w = static_cast<float>(uv[2]) * iw;
    append(right - w, top, w, static_cast<float>(uv[3]) * ih);
    const float trLeft = right - static_cast<float>(uv[2]) * iw,
                trBottom = static_cast<float>(uv[3]) * ih + top;
    lookup(0x4a);
    append(tlRight, top, trLeft - tlRight, static_cast<float>(uv[3]) * ih);
    alignRight(trLeft);
    const float centerY = top + static_cast<float>(uv[3]) * ih;
    float centerHeight = gadget.Geometry[3] - static_cast<float>(uv[3]) * ih;
    lookup(0x45);
    h = static_cast<float>(uv[3]) * ih;
    append(blRight, bottom - h, brLeft - blRight, h);
    alignRight(brLeft);
    centerHeight -= static_cast<float>(uv[3]) * ih;
    lookup(0x48);
    append(left, tlBottom, static_cast<float>(uv[2]) * iw, blTop - tlBottom);
    alignBottom(blTop);
    const float centerX = left + static_cast<float>(uv[2]) * iw;
    float centerWidth = gadget.Geometry[2] - static_cast<float>(uv[2]) * iw;
    lookup(0x49);
    w = static_cast<float>(uv[2]) * iw;
    append(right - w, trBottom, w, brTop - trBottom);
    alignBottom(brTop);
    centerWidth -= static_cast<float>(uv[2]) * iw;
    staged.Center[0] = centerX;
    staged.Center[1] = centerY;
    staged.Center[2] = centerWidth;
    staged.Center[3] = centerHeight;
}
} // namespace engine::ui
