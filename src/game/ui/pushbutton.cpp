#include "pushbutton.hpp"
#include "enhancements.hpp"
#include "menu_control_names.hpp"
#include "game/render/vulkan_display.hpp"
#include "dialog_styles.hpp"
#include "ui_scenes.hpp"
#include "layout.hpp"
#include "game/gui/texture_configuration.hpp"
#include "game/foundation/memory.hpp"
#include "game/render/texture_wrapper.hpp"
#include "game/render/global_colors.hpp"
#include "game/render/draw_queue.hpp"
#include "game/render/render_thread.hpp"
#include "game/leaf/leaf_ll/leaf_api_ll.hpp"
#include "game/leaf/leaf_kj/leaf_api_kj.hpp"
#include "game/leaf/leaf_lt/leaf_api_lt.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_bt/leaf_api_bt.hpp"
#include "game/leaf/leaf_kw/leaf_api_kw.hpp"
#include <algorithm>
#include <array>
#include <cstring>
#include <limits>
#include <memory>
#include <stdexcept>
#include <string_view>
#include <xmmintrin.h>
namespace engine::ui
{
namespace
{
namespace g = graphics;
std::uint32_t Type(void *) { return 2; }
const std::array<void *, 25> &Table()
{
    static const auto table = []
    {
        std::array<void *, 25> t;
        std::copy_n(Gadget_Base_Table(), 25, t.begin());
#define E(n, f) t[n] = reinterpret_cast<void *>(&f)
        E(0, Delete_Pushbutton);
        E(4, Set_Pushbutton_Opacity);
        E(7, Type);
        E(8, Clone_Pushbutton);
        E(9, Rebuild_Pushbutton);
        E(10, Set_Pushbutton_Render_Enabled);
        E(11, Activate_Pushbutton);
        E(12, Deactivate_Pushbutton);
        E(14, Handle_Pushbutton_Event);
        E(20, Set_Pushbutton_Caption);
        E(24, Clear_Pushbutton);
#undef E
        return t;
    }();
    return table;
}
void Detach(g::Draw_Primitive &p) noexcept
{
    if (!p.Owner)
        return;
    auto &scene = *static_cast<g::Scene2D *>(p.Owner);
    for (auto &list : scene.Layers)
    {
        int out = 0;
        for (int i = 0; i < list.ActiveCount; ++i)
            if (list.Vector[i] != &p)
                list.Vector[out++] = list.Vector[i];
        list.ActiveCount = out;
    }
    p.Owner = nullptr;
}
void Require_Mutation(const Pushbutton &p)
{
    text::Require_Text_Record_Observer_Mutation();
    if (g::Is_Render_Thread())
        return;
    if (p.Caption.Shadow || p.Caption.Record.Texture || p.Caption.Record.Shadow ||
        p.Caption.Base.Owner)
        throw std::logic_error("Pushbutton resources require renderer thread");
    for (const auto &strip : p.Strips)
        if (strip.Texture || strip.Base.Owner)
            throw std::logic_error("Pushbutton resources require renderer thread");
    for (const auto *image : p.Images)
        if (image)
            throw std::logic_error("Pushbutton resources require renderer thread");
}
void Image(Pushbutton &p, unsigned state)
{
    if (p.Images[0])
        g::Set_Texture_Rect_Resource(&p.Strips[1], p.Images[state]);
    else
        for (unsigned i = 0; i < 3; ++i)
        {
            const auto *r = p.Rectangles[i][state];
            g::Set_Texture_Rect_Pixels(&p.Strips[i], r[0], r[1], r[2], r[3]);
        }
}
void Colors(Pushbutton &p, unsigned mode)
{
    if (!mode)
    {
        g::Set_Draw_Text_Top_Color(&p.Caption, p.Foreground);
        g::Set_Draw_Text_Bottom_Color(&p.Caption, p.Background);
        g::Set_Draw_Text_Position(&p.Caption, p.TextX, p.TextY);
        return;
    }
    float color[4];
    std::memcpy(color, p.Foreground, sizeof color);
    if (mode == 1)
        for (unsigned i = 0; i < 3; ++i)
            color[i] *= .5f;
    else
        _mm_storeu_ps(color, _mm_min_ps(_mm_mul_ps(_mm_loadu_ps(color), _mm_set1_ps(1.5f)),
                                        _mm_set1_ps(1.f)));
    g::Set_Draw_Text_Top_Color(&p.Caption, color);
    std::memcpy(color, p.Background, sizeof color);
    if (mode == 1)
        for (unsigned i = 0; i < 3; ++i)
            color[i] *= .5f;
    else
        for (float &c : color)
        {
            const float scaled = c * 1.5f;
            c = scaled < 1.f ? scaled : 1.f;
        }
    g::Set_Draw_Text_Bottom_Color(&p.Caption, color);
    float x = p.TextX, y = p.TextY;
    if (mode == 1)
    {
        x = Button_Press_X + x;
        y = Button_Press_Y + y;
    }
    g::Set_Draw_Text_Position(&p.Caption, x, y);
}
#pragma pack(push, 4)
struct Notification
{
    std::int32_t Code;
    std::uint32_t Padding;
    game_stl::String Name;
    std::uint8_t Flag, Padding2[3];
    std::uint64_t First, Second;
    std::uint32_t Padding3;
    game_stl::WString Text;
    std::uint64_t Third, Fourth;
    explicit Notification(std::int32_t code)
        : Code(code), Flag(0), First(0), Second(0), Third(0), Fourth(0)
    {
        game_stl::Construct_Empty(&Name);
        Text.Pointer = nullptr;
        Text.Size = 0;
        Text.Capacity = 7;
    }
    ~Notification()
    {
        game_stl::Tidy(&Text);
        game_stl::Tidy(&Name);
    }
};
#pragma pack(pop)
static_assert(sizeof(Notification) == 0x70 && offsetof(Notification, Name) == 8);
static_assert(offsetof(Notification, First) == 0x2c && offsetof(Notification, Second) == 0x34);
static_assert(offsetof(Notification, Text) == 0x40 && offsetof(Notification, Fourth) == 0x68);
void Notify(Pushbutton &p, std::int32_t code)
{
    Notification event(code);
    leaf::Assign_String_TA(&event.Name, p.Base.Name.c_str(), p.Base.Name.Size);
    reinterpret_cast<void (*)(void *)>(static_cast<Dialog *>(p.Base.Parent)->Callback)(&event);
}
void Sound(const char *name, std::uint32_t flags)
{
    const auto play = Pushbutton_Sound_Service();
    if (!play)
        throw std::logic_error("Pushbutton sound service is not bound");
    game_stl::String text;
    game_stl::Construct_Empty(&text);
    struct Cleanup
    {
        game_stl::String &Text;
        ~Cleanup() { game_stl::Tidy(&Text); }
    } cleanup{text};
    leaf::Assign_String_TA(&text, name, std::strlen(name));
    play(text, flags);
}
struct Button_Delete
{
    void operator()(Pushbutton *p) const
    {
        if (p)
            Delete_Pushbutton(p, 1);
    }
};
struct Rect_Temporary
{
    g::Texture_Rect Value;
    Rect_Temporary(float x, float y, float w, float h, TextureClass *texture)
    {
        g::Construct_Texture_Rect_Resource(&Value, x, y, w, h, texture);
    }
    ~Rect_Temporary() { g::Destroy_Texture_Rect(&Value); }
};
float Pixel_Floor(float x)
{
    const auto truncated = _mm_cvtt_ss2si(_mm_set_ss(x));
    if (truncated == std::numeric_limits<int>::min() || static_cast<float>(truncated) == x)
        return x;
    return static_cast<float>(truncated -
                              static_cast<int>((_mm_movemask_ps(_mm_set_ss(x)) & 1) != 0));
}
} // namespace
Button_Sound_Service &Pushbutton_Sound_Service() noexcept
{
    static Button_Sound_Service service = nullptr;
    return service;
}
void **Pushbutton_Table() { return const_cast<void **>(Table().data()); }
void *Construct_Pushbutton(void *raw)
{
    auto &p = *static_cast<Pushbutton *>(raw);
    leaf::Construct_GUI_Gadget_LL(raw);
    p.Base.Vtable = Pushbutton_Table();
    unsigned constructed = 0;
    bool caption = false;
    try
    {
        for (auto &strip : p.Strips)
        {
            g::Construct_Texture_Rect(&strip);
            ++constructed;
        }
        std::memset(p.Rectangles, 0, sizeof p.Rectangles);
        std::fill_n(p.Images, 4, nullptr);
        g::Construct_Draw_Text(&p.Caption);
        caption = true;
        std::fill_n(p.Foreground, 4, 1.f);
        std::fill_n(p.Background, 4, 1.f);
        p.Alignment = 2;
        Clear_Pushbutton(raw);
    }
    catch (...)
    {
        if (caption)
            g::Destroy_Draw_Text(&p.Caption);
        while (constructed)
            g::Destroy_Texture_Rect(&p.Strips[--constructed]);
        leaf::Destroy_Gui_Gadget_KJ(raw);
        throw;
    }
    return raw;
}
void *Clear_Pushbutton(void *raw)
{
    auto &p = *static_cast<Pushbutton *>(raw);
    Require_Mutation(p);
    for (auto &strip : p.Strips)
        Detach(strip.Base);
    Detach(p.Caption.Base);
    for (unsigned i = 0; i < 3; ++i)
        if (auto *texture = p.Images[i])
        {
            texture->Release();
            p.Images[i] = nullptr;
        }
    // Disabled resource is retained through clear, just as in the recovered owner.
    leaf::Reset_File_State_LT(raw);
    p.TextX = p.TextY = 0;
    return raw;
}
void Destroy_Pushbutton(void *raw)
{
    auto &p = *static_cast<Pushbutton *>(raw);
    Require_Mutation(p);
    p.Base.Vtable = Pushbutton_Table();
    Clear_Pushbutton(raw);
    g::Destroy_Draw_Text(&p.Caption);
    for (int i = 3; i >= 0; --i)
        if (auto *texture = p.Images[i])
        {
            texture->Release();
            p.Images[i] = nullptr;
        }
    for (int i = 2; i >= 0; --i)
        g::Destroy_Texture_Rect(&p.Strips[i]);
    leaf::Destroy_Gui_Gadget_KJ(raw);
}
void *Delete_Pushbutton(void *raw, std::uint32_t flags)
{
    Destroy_Pushbutton(raw);
    if (flags & 1)
        game_stl::Game_Delete(raw, sizeof(Pushbutton));
    return raw;
}
void *Clone_Pushbutton(void *raw)
{
    std::unique_ptr<void, decltype(&foundation::Deallocate)> storage(
        game_stl::Game_New(sizeof(Pushbutton)), foundation::Deallocate);
    Construct_Pushbutton(storage.get());
    std::unique_ptr<Pushbutton, Button_Delete> p(static_cast<Pushbutton *>(storage.release()));
    Copy_Gadget_Fields(p.get(), raw);
    p->Alignment = static_cast<Pushbutton *>(raw)->Alignment;
    return p.release();
}
void Set_Pushbutton_Opacity(void *raw, float value)
{
    auto &p = *static_cast<Pushbutton *>(raw);
    for (auto &strip : p.Strips)
        strip.Base.Opacity = value;
    g::Set_Draw_Text_Opacity(&p.Caption, value);
}
void Set_Pushbutton_Render_Enabled(void *raw, std::uint8_t enabled)
{
    auto &p = *static_cast<Pushbutton *>(raw);
    p.Base.Enabled = enabled;
    if (!enabled)
        p.Base.Active = 0;
    const float white[] = {1, 1, 1, enabled ? 1.f : 0.f};
    for (auto &strip : p.Strips)
        g::Set_Draw_Color(&strip, white);
    float color[4];
    std::memcpy(color, p.Foreground, sizeof color);
    if (!enabled)
        color[3] = 0;
    g::Set_Draw_Text_Top_Color(&p.Caption, color);
    std::memcpy(color, p.Background, sizeof color);
    if (!enabled)
        color[3] = 0;
    g::Set_Draw_Text_Bottom_Color(&p.Caption, color);
}
void Activate_Pushbutton(void *raw)
{
    auto &p = *static_cast<Pushbutton *>(raw);
    Image(p, 0);
    Colors(p, 0);
    p.Base.Active = 1;
}
void Deactivate_Pushbutton(void *raw)
{
    auto &p = *static_cast<Pushbutton *>(raw);
    Image(p, 3);
    g::Set_Draw_Text_Color(&p.Caption, g::Global_Color_Data(g::Global_Color::Gadget_Shade));
    g::Set_Draw_Text_Position(&p.Caption, p.TextX, p.TextY);
    p.Base.Active = 0;
}
void Rebuild_Pushbutton(void *raw)
{
    auto &p = *static_cast<Pushbutton *>(raw);
    Require_Mutation(p);
    auto &dialog = *static_cast<Dialog *>(p.Base.Parent);
    auto *owner = static_cast<unsigned char *>(dialog.Owner);
    auto *scene = Primary_UI_Scene_Pointer();
    if (!scene)
        throw std::logic_error("Pushbutton requires primary UI scene");
    for (auto &strip : p.Strips)
        Detach(strip.Base);
    const std::string_view name(p.Base.Name.c_str(), p.Base.Name.Size);
    // This clickable image sits over matching artwork in the full-screen
    // backdrop. Keep the resource position and hit rectangle on that canvas.
    const float scale = graphics::Interface_Scale();
    const bool fixed = scale != 1.f && dialog.Position == 2 && name == main_menu::Petroglyph_Logo;
    if (fixed) {
        p.Base.Geometry[0] = 1.f - dialog.X + (p.Base.Pixels[0] - float(dialog.Rectangle[2])) / 1024.f;
        p.Base.Geometry[1] = (dialog.Y - 1.f + scale) / scale - dialog.Y + p.Base.Pixels[1] / 768.f;
    }
    const float screenWidth = fixed ? 1024.f : Layout_Width();
    const float screenHeight = fixed ? 768.f : Layout_Height();
    const float y = dialog.Y + p.Base.Geometry[1];
    float x = dialog.X + p.Base.Geometry[0];
    auto &textures = gui::Texture_Storage(owner);
    auto update = [&](unsigned index, int id)
    {
        const auto *path = gui::Select_Texture(textures, name, id);
        auto *next =
            path && !gui::Is_No_Texture(*path)
                ? static_cast<TextureClass *>(leaf::Load_Texture_Wrapper_BT(path->c_str(), 0, 0))
                : nullptr;
        auto *&current = p.Images[index];
        if (current != next)
        {
            if (next)
                next->AddRef();
            try
            {
                if (current)
                    current->Release();
            }
            catch (...)
            {
                if (next)
                    next->Release();
                throw;
            }
            current = next;
        }
    };
    auto assign = [&](unsigned index, float px, float py, float w, float h, TextureClass *texture)
    {
        Rect_Temporary temporary(px, py, w, h, texture);
        g::Assign_Texture_Rect(&p.Strips[index], &temporary.Value);
    };
    auto add = [&](unsigned i) { Insert_UI_Primitive_After(scene, &p.Strips[i], nullptr); };
    update(0, 1);
    if (p.Images[0])
    {
        update(1, 4);
        update(2, 7);
        update(3, 10);
        p.Base.Geometry[2] = static_cast<float>(p.Images[0]->Width) / screenWidth;
        p.Base.Geometry[3] = static_cast<float>(p.Images[0]->Height) / screenHeight;
        p.Base.Pixels[2] = _mm_cvtt_ss2si(_mm_set_ss(p.Base.Geometry[2] * (fixed ? 1024.f : Reference_Width())));
        p.Base.Pixels[3] = _mm_cvtt_ss2si(_mm_set_ss(p.Base.Geometry[3] * (fixed ? 768.f : Reference_Height())));
        assign(1, x, y, p.Base.Geometry[2], p.Base.Geometry[3], p.Images[0]);
        add(1);
        return;
    }
    auto *texture = *reinterpret_cast<TextureClass **>(owner + 0xb0);
    const auto &atlas = *reinterpret_cast<const atlas::Index *>(owner + 0xa0);
    auto rect = [&](int id, unsigned strip, unsigned state)
    { gui::Read_Texture_Rect(textures, atlas, name, id, p.Rectangles[strip][state]); };
    auto pixels = [&](unsigned i)
    {
        const auto *r = p.Rectangles[i][0];
        g::Set_Texture_Rect_Pixels(&p.Strips[i], r[0], r[1], r[2], r[3]);
    };
    const float iw = 1.f / screenWidth, ih = 1.f / screenHeight;
    rect(0, 0, 0);
    assign(0, x, y, static_cast<float>(p.Rectangles[0][0][2]) * iw,
           static_cast<float>(p.Rectangles[0][0][3]) * ih, texture);
    pixels(0);
    const float middleX = static_cast<float>(p.Rectangles[0][0][2]) * iw + x;
    rect(2, 2, 0);
    const float rightWidth = static_cast<float>(p.Rectangles[2][0][2]) * iw;
    x = x + (p.Base.Geometry[2] - rightWidth);
    assign(2, x, y, rightWidth, static_cast<float>(p.Rectangles[2][0][3]) * ih, texture);
    pixels(2);
    rect(1, 1, 0);
    assign(1, middleX, y, x - middleX, static_cast<float>(p.Rectangles[1][0][3]) * ih, texture);
    const float renderWidth = static_cast<float>(Layout_Render_Width());
    const float extent =
        (Pixel_Floor(renderWidth * x + .5f) - .5f) / renderWidth - p.Strips[1].Base.X;
    g::Set_Draw_Extent(&p.Strips[1], extent, p.Strips[1].Base.Height);
    pixels(1);
    add(0);
    add(2);
    add(1);
    rect(3, 0, 1);
    rect(6, 0, 2);
    rect(4, 1, 1);
    rect(7, 1, 2);
    rect(5, 2, 1);
    rect(8, 2, 2);
    rect(9, 0, 3);
    rect(10, 1, 3);
    rect(11, 2, 3);
    p.Base.Geometry[3] = static_cast<float>(p.Rectangles[1][0][3]) * ih;
    p.Base.Pixels[3] = _mm_cvtt_ss2si(_mm_set_ss(p.Base.Geometry[3] * (fixed ? 768.f : Reference_Height())));
}
void Set_Pushbutton_Caption(void *raw, const void *words)
{
    auto &p = *static_cast<Pushbutton *>(raw);
    Require_Mutation(p);
    auto &dialog = *static_cast<Dialog *>(p.Base.Parent);
    // The new Options row shares Back's typeface, including mod overrides.
    const void *styleName = &p.Base.Name;
    if (std::string_view(p.Base.Name.c_str(), p.Base.Name.Size) == enhancements::ButtonName)
    {
        static const std::string mainBack("IDC_OK_MAIN"), gameBack("IDC_OK_IN_GAME");
        styleName = dialog.Position == 2 ? &mainBack : &gameBack;
    }
    auto &style = *static_cast<Dialog_Style *>(
        leaf::Find_Override_Record_KW(dialog.Owner, dialog.Id, styleName, p.Base.Style));
    auto *scene = Primary_UI_Scene_Pointer();
    if (!scene)
        throw std::logic_error("Pushbutton requires primary UI scene");
    Detach(p.Caption.Base);
    g::Draw_Text temporary;
    g::Construct_Draw_Text_Positioned(&temporary, words, 0, 0, style.Foreground, style.Font,
                                      style.Flag4c, style.Flag4d);
    struct Cleanup
    {
        g::Draw_Text &Text;
        ~Cleanup() { g::Destroy_Draw_Text(&Text); }
    } cleanup{temporary};
    g::Assign_Draw_Text(&p.Caption, &temporary);
    const auto enabled = p.Base.Enabled;
    float color[4];
    std::memcpy(color, style.Foreground, sizeof color);
    if (!enabled)
        color[3] = 0;
    g::Set_Draw_Text_Top_Color(&p.Caption, color);
    std::memcpy(color, style.Background, sizeof color);
    if (!enabled)
        color[3] = 0;
    g::Set_Draw_Text_Bottom_Color(&p.Caption, color);
    Insert_UI_Primitive_After(scene, &p.Caption, nullptr);
    std::memcpy(p.Foreground, style.Foreground, sizeof p.Foreground);
    std::memcpy(p.Background, style.Background, sizeof p.Background);
    p.TextX = dialog.X + p.Base.Geometry[0];
    p.TextY = dialog.Y + p.Base.Geometry[1];
    if (p.Alignment == 0)
        p.TextX += Button_Caption_Margin;
    else if (p.Alignment == 1)
    {
        p.TextX = (p.TextX + p.Base.Geometry[2]) - Button_Caption_Margin;
        p.TextX -= g::Draw_Text_Width(&p.Caption);
    }
    else
    {
        const float right = p.Strips[2].Base.Width * .5f, left = p.Strips[0].Base.Width * .5f,
                    middle = p.Strips[1].Base.Width * .5f;
        p.TextX = (left + right) + (middle + p.TextX);
        p.TextX -= g::Draw_Text_Width(&p.Caption) * .5f;
    }
    p.TextY = p.Strips[1].Base.Height * .5f + p.TextY;
    p.TextY -= g::Draw_Text_Height(&p.Caption) * .5f;
    g::Set_Draw_Text_Position(&p.Caption, p.TextX, p.TextY);
}
void Handle_Pushbutton_Event(void *raw, const std::int32_t *event)
{
    auto &p = *static_cast<Pushbutton *>(raw);
    switch (*event)
    {
    case 0:
        if (p.Base.Active == 1)
        {
            const auto &dialog = *static_cast<Dialog *>(p.Base.Parent);
            if (*(static_cast<const std::uint8_t *>(dialog.Owner) + 0x12f1) == 1)
                Sound("GUI_Common_Dialog_Button_Press", 3);
            Image(p, 2);
            Colors(p, 1);
            return;
        }
        break;
    case 1:
        if (p.Base.Active == 1)
        {
            Image(p, 1);
            Colors(p, 0);
            if (static_cast<std::uint8_t>(p.Base.State) == 1)
                Notify(p, 1);
            return;
        }
        break;
    case 19:
        if (p.Base.Active == 1)
        {
            if (static_cast<std::uint8_t>(p.Base.State) == 1)
            {
                Image(p, 2);
                Colors(p, 1);
                return;
            }
            bool update = true;
            if (p.Base.Enabled)
            {
                Sound("GUI_Common_Dialog_Button_Hilight", 0);
                update = p.Base.Active != 0;
            }
            if (update)
            {
                Image(p, 1);
                Colors(p, 2);
            }
            Notify(p, 13);
            return;
        }
        break;
    case 15:
    case 17:
        return;
    default:
        break;
    }
    if (p.Base.Active)
    {
        Image(p, 0);
        Colors(p, 0);
    }
}
} // namespace engine::ui
