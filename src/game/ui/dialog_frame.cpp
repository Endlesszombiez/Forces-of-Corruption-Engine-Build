#include "dialog_frame.hpp"
#include "pushbutton.hpp"
#include "layout.hpp"
#include "ui_scenes.hpp"
#include "game/gui/texture_configuration.hpp"
#include "game/render/draw_queue.hpp"
#include "game/render/render_thread.hpp"
#include "game/foundation/trivial_vector_storage.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_bt/leaf_api_bt.hpp"
#include <algorithm>
#include <cmath>
#include <string_view>
#include <cstring>
#include <memory>
#include <stdexcept>
namespace engine::ui
{
namespace
{
namespace g = graphics;
struct Child
{
    game_stl::ListNode Links;
    Gadget *Value;
};
template <class F> F Slot(void *p, unsigned n)
{
    return reinterpret_cast<F>((*static_cast<void ***>(p))[n]);
}
struct Stage
{
    g::Texture_Rect Values[17];
    unsigned Count = 0;
    ~Stage()
    {
        while (Count)
        {
            g::Destroy_Texture_Rect(&Values[Count - 1]);
            --Count;
        }
    }
};
struct Button_Delete
{
    void operator()(Pushbutton *p) const
    {
        if (p)
            Delete_Pushbutton(p, 1);
    }
};
void Clear_Rects(Dialog &d)
{
    while (d.RectLast != d.RectFirst)
    {
        g::Destroy_Texture_Rect(d.RectLast - 1);
        --d.RectLast;
    }
}
void Remove_Close(Dialog &d)
{
    auto *head = d.Children.Head;
    auto *node = reinterpret_cast<Child *>(d.Cursor);
    if (&node->Links == head)
        return;
    if (node->Value)
        Slot<void *(*)(void *, std::uint32_t)>(node->Value, 0)(node->Value, 1);
    node->Links.Prev->Next = node->Links.Next;
    node->Links.Next->Prev = node->Links.Prev;
    --d.Children.Size;
    game_stl::Game_Delete(node, sizeof(Child));
    d.Cursor = head;
}
void Set_Bounds(Dialog &d, const float *bounds)
{
    std::memcpy(&d.BoundsA, bounds, 4 * sizeof(float));
}
float Snap(float end, float pixels) { return (std::floor(end * pixels + .5f) - .5f) / pixels; }
} // namespace
// Loading screens share a 1024x768 backdrop with fixed panel cutouts. Keep
// the frame, text, hit targets and square preview textures in the same space.
bool Fit_Loading_Dialog(Dialog &d)
{
    if (d.Position != 9 || Layout_Mode())
        return false;
    const std::string_view name(d.Name.c_str(), d.Name.Size);
    if (name != "IDD_SPACE_BATTLE_LOAD_DIALOG" && name != "IDD_LAND_BATTLE_LOAD_DIALOG" &&
        name != "IDD_SKIRMISH_BATTLE_LOAD_DIALOG" && name != "IDD_SPACE_MISSION_LOAD_DIALOG" &&
        name != "IDD_LAND_MISSION_LOAD_DIALOG")
        return false;
    const float w = static_cast<float>(Layout_Render_Width());
    const float h = static_cast<float>(Layout_Render_Height());
    if (w <= 0 || h <= 0)
        return false;
    const float scale = (std::min)(w / 1024.f, h / 768.f);
    d.Width = 1024.f * scale / w;
    d.Height = 768.f * scale / h;
    d.X = (1.f - d.Width) * .5f;
    d.Y = (1.f - d.Height) * .5f;
    return true;
}
void Refresh_Dialog_Child(Dialog &d, void *child, bool fitted, std::uint8_t notify)
{
    // Always recompute from the resource pixels, including on repeated resizes.
    leaf::GUIGadget_Refresh_Rectangle_NF(child, fitted ? 0 : notify);
    if (!fitted)
        return;
    auto &gadget = *static_cast<Gadget *>(child);
    gadget.Geometry[0] *= d.Width;
    gadget.Geometry[1] *= d.Height;
    gadget.Geometry[2] *= d.Width;
    gadget.Geometry[3] *= d.Height;
    if (notify)
        Slot<void (*)(void *)>(child, 9)(child);
}
void Rebuild_Dialog_Frame(void *raw)
{
    g::Require_Draw_Queue_Mutation();
    auto &d = *static_cast<Dialog *>(raw);
    if (!g::Is_Render_Thread())
        throw std::logic_error("Dialog frame requires renderer thread");
    if (!(d.Flags & 0xff))
    {
        Clear_Rects(d);
        Remove_Close(d);
        return;
    }
    auto *owner = static_cast<unsigned char *>(d.Owner);
    auto *scene = static_cast<g::Scene2D *>(Primary_UI_Scene_Pointer());
    if (!owner || !scene)
        throw std::logic_error("Dialog frame requires GUI owner and UI scene");
    const auto &textures = ::gui::Texture_Storage(owner);
    const auto &atlas = *reinterpret_cast<const atlas::Index *>(owner + 0xa0);
    auto *texture = *reinterpret_cast<TextureClass *const *>(owner + 0xb0);
    const std::string_view name(d.Name.c_str(), d.Name.Size);
    const float rw = 1.f / (Layout_Mode() ? static_cast<float>(Layout_Render_Width()) : 1024.f);
    const float rh = 1.f / (Layout_Mode() ? static_cast<float>(Layout_Render_Height()) : 768.f);
    float left = d.X, top = d.Y, right = left + d.Width, bottom = top + d.Height;
    std::uint32_t pixels[4]{};
    Stage staged;
    auto read = [&](int id) { ::gui::Read_Texture_Rect(textures, atlas, name, id, pixels); };
    auto append = [&](float x, float y, float w, float h, int align = 0, float edge = 0,
                      TextureClass *image = nullptr)
    {
        auto *value = &staged.Values[staged.Count];
        g::Construct_Texture_Rect_Resource(value, x, y, w, h, image ? image : texture);
        ++staged.Count;
        if (align == 1)
            g::Set_Draw_Extent(
                value, Snap(edge, static_cast<float>(Layout_Render_Width())) - value->Base.X,
                value->Base.Height);
        if (align == 2)
            g::Set_Draw_Extent(value, value->Base.Width,
                               Snap(edge, static_cast<float>(Layout_Render_Height())) -
                                   value->Base.Y);
        g::Set_Texture_Rect_Pixels(value, pixels[0], pixels[1], pixels[2], pixels[3]);
    };
    read(0x1b);
    if (pixels[2] || pixels[3])
        append(left, top, d.Width, d.Height);
    else if (const auto *path = ::gui::Select_Texture(textures, name, 0x1b);
             path && !::gui::Is_No_Texture(*path))
    {
        auto *loaded =
            static_cast<TextureClass *>(leaf::Load_Texture_Wrapper_BT(path->c_str(), 0, 0));
        if (loaded)
        {
            auto *value = &staged.Values[staged.Count];
            g::Construct_Texture_Rect_Resource(value, left, top, d.Width, d.Height, loaded);
            ++staged.Count;
        }
    }
    float bounds[4];
    std::memcpy(bounds, &d.BoundsA, sizeof bounds);
    std::unique_ptr<Pushbutton, Button_Delete> button;
    std::unique_ptr<void, decltype(&foundation::Deallocate)> child(nullptr, foundation::Deallocate);
    if (d.Flags & 0xff00)
    {
        read(0x1c);
        bounds[1] = pixels[2] * rw;
        left -= bounds[1];
        read(0x1d);
        bounds[2] = pixels[2] * rw;
        right += bounds[2];
        read(0x1e);
        bounds[0] = pixels[3] * rh;
        top -= bounds[0];
        read(0x18);
        bounds[3] = pixels[3] * rh;
        bottom += bounds[3];
        read(0x1f);
        append(left, top, pixels[2] * rw, pixels[3] * rh);
        float ts = left + pixels[2] * rw, ls = top + pixels[3] * rh;
        read(0x20);
        append(right - pixels[2] * rw, top, pixels[2] * rw, pixels[3] * rh);
        float te = right - pixels[2] * rw, rs = top + pixels[3] * rh;
        read(0x19);
        append(left, bottom - pixels[3] * rh, pixels[2] * rw, pixels[3] * rh);
        float bs = left + pixels[2] * rw, le = bottom - pixels[3] * rh;
        read(0x1a);
        append(right - pixels[2] * rw, bottom - pixels[3] * rh, pixels[2] * rw, pixels[3] * rh);
        float be = right - pixels[2] * rw, re = bottom - pixels[3] * rh;
        read(0x21);
        if (pixels[2] || pixels[3])
        {
            append(ts, top, pixels[2] * rw, pixels[3] * rh);
            ts += pixels[2] * rw;
        }
        read(0x22);
        if (pixels[2] || pixels[3])
        {
            append(te - pixels[2] * rw, top, pixels[2] * rw, pixels[3] * rh, 1, te);
            te -= pixels[2] * rw;
        }
        read(0x23);
        if (pixels[2] || pixels[3])
        {
            append(bs, bottom - pixels[3] * rh, pixels[2] * rw, pixels[3] * rh);
            bs += pixels[2] * rw;
        }
        read(0x24);
        if (pixels[2] || pixels[3])
        {
            append(be - pixels[2] * rw, bottom - pixels[3] * rh, pixels[2] * rw, pixels[3] * rh, 1,
                   be);
            be -= pixels[2] * rw;
        }
        read(0x25);
        if (pixels[2] || pixels[3])
        {
            append(left, ls, pixels[2] * rw, pixels[3] * rh);
            ls += pixels[3] * rh;
        }
        read(0x26);
        if (pixels[2] || pixels[3])
        {
            append(left, le - pixels[3] * rh, pixels[2] * rw, pixels[3] * rh, 2, le);
            le -= pixels[3] * rh;
        }
        read(0x27);
        if (pixels[2] || pixels[3])
        {
            append(right - pixels[2] * rw, rs, pixels[2] * rw, pixels[3] * rh);
            rs += pixels[3] * rh;
        }
        read(0x28);
        if (pixels[2] || pixels[3])
        {
            append(right - pixels[2] * rw, re - pixels[3] * rh, pixels[2] * rw, pixels[3] * rh, 2,
                   re);
            re -= pixels[3] * rh;
        }
        read(0x1e);
        append(ts, top, te - ts, pixels[3] * rh, 1, te);
        read(0x18);
        bottom -= pixels[3] * rh;
        append(bs, bottom, be - bs, pixels[3] * rh, 1, be);
        read(0x1c);
        append(left, ls, pixels[2] * rw, le - ls, 2, le);
        read(0x1d);
        right -= pixels[2] * rw;
        append(right, rs, pixels[2] * rw, re - rs, 2, re);
        auto *memory = static_cast<Pushbutton *>(game_stl::Game_New(sizeof(Pushbutton)));
        try
        {
            Construct_Pushbutton(memory);
        }
        catch (...)
        {
            game_stl::Game_Delete(memory, sizeof(Pushbutton));
            throw;
        }
        button.reset(memory);
        auto &base = button->Base;
        base.Id = 0;
        base.Style = 3;
        leaf::Assign_String_TA(&base.Name, "IDC_DIALOG_CLOSE_BUTTON", 23);
        ::gui::Read_Texture_Rect(textures, atlas, {base.Name.c_str(), base.Name.Size}, 1, pixels);
        base.Geometry[2] = pixels[2] * rw;
        base.Geometry[3] = pixels[3] * rh;
        base.Geometry[0] = d.Width - base.Geometry[2];
        base.Geometry[1] = 0;
        base.Pixels[0] = static_cast<std::int32_t>(base.Geometry[0] * 1024.f);
        base.Pixels[1] = 0;
        base.Pixels[2] = pixels[2];
        base.Pixels[3] = pixels[3];
        leaf::GUIGadget_Refresh_Rectangle_NF(button.get(), 0);
        base.Parent = &d;
        if (d.Cursor != d.Children.Head)
        {
            auto *previous = reinterpret_cast<Child *>(d.Cursor)->Value;
            Set_Pushbutton_Render_Enabled(
                button.get(), previous && previous->Active && previous->Enabled ? 1 : 0);
        }
        if (d.Children.Size == 0xaaaaaaaaaaaaaaaULL)
            throw std::length_error("Dialog child list too long");
        child.reset(game_stl::Game_New(sizeof(Child)));
    }
    const auto capacity = d.RectFirst ? static_cast<std::size_t>(d.RectEnd - d.RectFirst) : 0;
    std::unique_ptr<void, decltype(&foundation::Deallocate)> storage(nullptr,
                                                                     foundation::Deallocate);
    if (capacity < staged.Count)
        storage.reset(game_stl::Game_New(staged.Count * sizeof(g::Texture_Rect)));
    // Dialog frames and their controls draw in creation order above the
    // transition fade on layer 2. Only scene backgrounds belong beneath it.
    auto &layer = scene->Layers[4];
    const auto needed = static_cast<std::uint64_t>(layer.ActiveCount) + staged.Count;
    if (needed > 0x3fffffff)
        throw std::length_error("UI scene capacity exceeded");
    if (needed > static_cast<unsigned>(layer.VectorMax))
        foundation::resize_trivial_vector(&layer, static_cast<unsigned>(needed), false, true);
    // All resource construction and storage reservations finish before replacing live rows.
    Clear_Rects(d);
    Remove_Close(d);
    if (storage)
    {
        if (d.RectFirst)
            game_stl::Deallocate_Bytes(d.RectFirst, capacity * sizeof(g::Texture_Rect));
        d.RectFirst = static_cast<g::Texture_Rect *>(storage.release());
        d.RectEnd = d.RectFirst + staged.Count;
    }
    // Texture_Rect records are transferred without scene aliases; the stage relinquishes
    // references.
    if (staged.Count)
        std::memcpy(d.RectFirst, staged.Values, staged.Count * sizeof(g::Texture_Rect));
    d.RectLast = d.RectFirst ? d.RectFirst + staged.Count : nullptr;
    staged.Count = 0;
    for (auto *it = d.RectFirst; it != d.RectLast; ++it)
        Insert_UI_Primitive_After(scene, it, nullptr);
    if (button)
    {
        auto *node = static_cast<Child *>(child.release());
        node->Value = &button.release()->Base;
        auto *head = d.Children.Head;
        node->Links.Next = head->Next;
        node->Links.Prev = head;
        head->Next->Prev = &node->Links;
        head->Next = &node->Links;
        ++d.Children.Size;
        d.Cursor = &node->Links;
    }
    Set_Bounds(d, bounds);
}
void Resize_Dialog_Layout(void *raw, std::uint8_t notify)
{
    g::Require_Draw_Queue_Mutation();
    if (!g::Is_Render_Thread())
        throw std::logic_error("Dialog layout requires renderer thread");
    auto &d = *static_cast<Dialog *>(raw);
    auto *owner = static_cast<unsigned char *>(d.Owner);
    if (!owner)
        throw std::logic_error("Dialog layout requires GUI owner");
    const float oldGeometry[] = {d.X, d.Y, d.Width, d.Height};
    float oldBounds[4];
    std::memcpy(oldBounds, &d.BoundsA, sizeof oldBounds);
    const float x = d.X + d.Width * .5f, y = d.Y + d.Height * .5f;
    const float width = Layout_Mode() ? static_cast<float>(Layout_Render_Width()) : 1024.f;
    const float height = Layout_Mode() ? static_cast<float>(Layout_Render_Height()) : 768.f;
    d.Width = static_cast<float>(static_cast<std::int32_t>(d.Rectangle[2])) / width;
    d.Height = static_cast<float>(static_cast<std::int32_t>(d.Rectangle[3])) / height;
    d.X = x - d.Width * .5f;
    d.Y = y - d.Height * .5f;
    const bool fitted = notify && Fit_Loading_Dialog(d);
    const auto &textures = ::gui::Texture_Storage(owner);
    const auto &atlas = *reinterpret_cast<const atlas::Index *>(owner + 0xa0);
    const std::string_view name(d.Name.c_str(), d.Name.Size);
    std::uint32_t pixels[4]{};
    float bounds[4];
    const int ids[] = {0x1e, 0x1c, 0x1d, 0x18};
    for (unsigned i = 0; i < 4; ++i)
    {
        ::gui::Read_Texture_Rect(textures, atlas, name, ids[i], pixels);
        bounds[i] = pixels[(i == 0 || i == 3) ? 3 : 2] / ((i == 0 || i == 3) ? height : width);
    }
    Set_Bounds(d, bounds);
    if (notify)
        try
        {
            Rebuild_Dialog_Frame(&d);
        }
        catch (...)
        {
            d.X = oldGeometry[0];
            d.Y = oldGeometry[1];
            d.Width = oldGeometry[2];
            d.Height = oldGeometry[3];
            Set_Bounds(d, oldBounds);
            throw;
        }
    for (auto *node = d.Children.Head->Next; node != d.Children.Head; node = node->Next)
    {
        auto *c = reinterpret_cast<Child *>(node)->Value;
        const bool active = Slot<bool (*)(void *)>(c, 13)(c);
        c = reinterpret_cast<Child *>(node)->Value;
        const bool show = active && c->Active && c->Enabled;
        Refresh_Dialog_Child(d, c, fitted, notify);
        c = reinterpret_cast<Child *>(node)->Value;
        if (show)
            Slot<void (*)(void *)>(c, 11)(c);
        else if (active)
            Slot<void (*)(void *)>(c, 12)(c);
        else
            Slot<void (*)(void *, std::uint8_t)>(c, 10)(c, 0);
    }
}
} // namespace engine::ui
