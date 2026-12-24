#include "custom_image.hpp"
#include <bit>
#include "game/foundation/utf8.hpp"
#include "gadget_border.hpp"
#include "pushbutton.hpp"
#include "ui_scenes.hpp"
#include "layout.hpp"
#include "game/gui/texture_configuration.hpp"
#include "game/foundation/trivial_vector_storage.hpp"
#include "game/foundation/wide_strings.hpp"
#include "game/render/texture_wrapper.hpp"
#include "game/render/global_colors.hpp"
#include "game/render/render_thread.hpp"
#include "game/render/draw_queue.hpp"
#include "game/leaf/leaf_ll/leaf_api_ll.hpp"
#include "game/leaf/leaf_bt/leaf_api_bt.hpp"
#include "game/leaf/leaf_lt/leaf_api_lt.hpp"
#include "game/leaf/leaf_kj/leaf_api_kj.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_kw/leaf_api_kw.hpp"
#include "game/leaf/leaf_sd/leaf_api_sd.hpp"
#include <algorithm>
#include <array>
#include <cstring>
#include <memory>
#include <stdexcept>
#include <string>
namespace engine::ui
{
namespace
{
namespace g = graphics;
std::uint32_t Type(void *) { return 11; }
const std::array<void *, 25> &Table()
{
    static const auto table = []
    {
        std::array<void *, 25> t;
        std::copy_n(Gadget_Base_Table(), 25, t.begin());
#define E(n, f) t[n] = reinterpret_cast<void *>(&f)
        E(0, Delete_Custom_Image);
        E(4, Set_Custom_Image_Opacity);
        E(7, Type);
        E(8, Clone_Custom_Image);
        E(9, Rebuild_Custom_Image);
        E(10, Set_Custom_Image_Visible);
        E(11, Apply_Custom_Image_Color);
        E(12, Shade_Custom_Image);
        E(14, Handle_Custom_Image_Event);
        E(15, Update_Custom_Image);
        E(24, Clear_Custom_Image);
#undef E
        return t;
    }();
    return table;
}
void Require(const Custom_Image &p)
{
    g::Require_Draw_Queue_Mutation();
    text::Require_Text_Record_Observer_Mutation();
    if (!g::Is_Render_Thread() &&
        (p.Center.Texture || p.Center.Base.Owner || p.Borders.First != p.Borders.Last ||
         p.Background.Texture || p.Background.Base.Owner || p.Caption.Base.Owner ||
         p.Caption.Record.Texture || p.Caption.Shadow))
        throw std::logic_error("Custom image resources require renderer thread");
}
void Detach(g::Draw_Primitive &p)
{
    g::Remove_Queued_Draw_Primitive(&p);
    if (!p.Owner)
        return;
    auto &scene = *static_cast<g::Scene2D *>(p.Owner);
    for (auto &layer : scene.Layers)
    {
        int out = 0;
        for (int i = 0; i < layer.ActiveCount; ++i)
            if (layer.Vector[i] != &p)
                layer.Vector[out++] = layer.Vector[i];
        layer.ActiveCount = out;
    }
    p.Owner = nullptr;
}
g::Scene2D *Scene()
{
    auto *p = static_cast<g::Scene2D *>(Primary_UI_Scene_Pointer());
    if (!p)
        throw std::logic_error("Custom image requires primary UI scene");
    return p;
}
void Reserve(g::Scene2D &scene, unsigned extra)
{
    auto &layer = scene.Layers[4];
    const auto count = static_cast<std::uint64_t>(layer.ActiveCount) + extra;
    if (count > 0x3fffffffu)
        throw std::length_error("Custom image scene too large");
    if (count > static_cast<std::uint32_t>(layer.VectorMax))
        foundation::resize_trivial_vector(&layer, static_cast<unsigned>(count), false, true);
}
void Append(g::Scene2D &scene, g::Draw_Primitive &primitive)
{
    // Original 14025c190 appends scene+70, distinct from base layer0 append14025c080.
    foundation::append_trivial_vector(&scene.Layers[4], static_cast<void *>(&primitive));
    primitive.Owner = &scene;
}
void Clear_Borders(Custom_Image &p)
{
    while (p.Borders.Last != p.Borders.First)
    {
        g::Destroy_Texture_Rect(p.Borders.Last - 1);
        --p.Borders.Last;
    }
}
void Border_Color(Custom_Image &p, const float *color)
{
    for (auto *r = p.Borders.First; r != p.Borders.Last; ++r)
        g::Set_Draw_Color(r, color);
}
void Tint(Custom_Image &p, const float *color, std::uint32_t blend, std::uint8_t borders)
{
    std::memmove(p.Color, color, 16);
    g::Set_Draw_Color(&p.Center, p.Color);
    p.Center.Base.Blend = static_cast<std::int32_t>(blend);
    const float border[] = {borders ? 1.f : 0.f, borders ? 1.f : 0.f, borders ? 1.f : 0.f,
                            borders ? 1.f : 0.f};
    Border_Color(p, border);
}
struct Rect
{
    g::Texture_Rect Value;
    Rect() { g::Construct_Texture_Rect(&Value); }
    explicit Rect(const float *box)
    {
        g::Construct_Texture_Rect_Resource(&Value, box[0], box[1], box[2], box[3], nullptr);
    }
    ~Rect() { g::Destroy_Texture_Rect(&Value); }
    Rect(const Rect &) = delete;
    Rect &operator=(const Rect &) = delete;
};
struct Wide
{
    game_stl::WString Value{};
    explicit Wide(const game_stl::WString &s)
    {
        Value.Capacity = 7;
        foundation::Assign_Wide_String(&Value, s.c_str(), s.Size);
    }
    ~Wide() { game_stl::Tidy(&Value); }
};
#pragma pack(push, 4)
struct Notification
{
    std::int32_t Code = 17;
    std::uint32_t Padding = 0;
    game_stl::String Name;
    std::uint8_t Flag = 0, Padding2[3]{};
    std::uint64_t First = 0, Second = 0;
    std::uint32_t Padding3 = 0;
    game_stl::WString Text{};
    std::uint64_t Third = 0, Fourth = 0;
    Notification()
    {
        game_stl::Construct_Empty(&Name);
        Text.Capacity = 7;
    }
    ~Notification()
    {
        game_stl::Tidy(&Name);
        game_stl::Tidy(&Text);
    }
};
#pragma pack(pop)
static_assert(sizeof(Notification) == 0x70 && offsetof(Notification, Text) == 0x40);
} // namespace
void **Custom_Image_Table() { return const_cast<void **>(Table().data()); }
void *Construct_Custom_Image(void *raw)
{
    text::Require_Text_Record_Observer_Mutation();
    auto &p = *static_cast<Custom_Image *>(raw);
    std::memset(raw, 0, sizeof p);
    leaf::Construct_GUI_Gadget_LL(raw);
    p.Base.Vtable = Custom_Image_Table();
    g::Construct_Texture_Rect(&p.Center);
    g::Construct_Texture_Rect(&p.Background);
    g::Construct_Draw_Text(&p.Caption);
    game_stl::Construct_Empty(&p.ImageName);
    p.ImageText.Capacity = 7;
    std::fill_n(p.Color, 4, 1.f);
    Clear_Custom_Image(raw);
    return raw;
}
void *Clear_Custom_Image(void *raw)
{
    auto &p = *static_cast<Custom_Image *>(raw);
    Require(p);
    Clear_Borders(p);
    Detach(p.Center.Base);
    Detach(p.Caption.Base);
    if (p.Caption.Shadow)
        g::Remove_Queued_Draw_Primitive(p.Caption.Shadow);
    Hide_Custom_Image_Background(raw);
    g::Set_Texture_Rect_Resource(&p.Background, nullptr);
    return leaf::Reset_File_State_LT(raw);
}
void Destroy_Custom_Image(void *raw)
{
    auto &p = *static_cast<Custom_Image *>(raw);
    Require(p);
    Clear_Custom_Image(raw);
    game_stl::Tidy(&p.ImageText);
    game_stl::Tidy(&p.ImageName);
    g::Destroy_Draw_Text(&p.Caption);
    g::Destroy_Texture_Rect(&p.Background);
    if (p.Borders.First)
        game_stl::Deallocate_Bytes(p.Borders.First,
                                   static_cast<std::size_t>(p.Borders.End - p.Borders.First) *
                                       sizeof(g::Texture_Rect));
    p.Borders = {};
    g::Destroy_Texture_Rect(&p.Center);
    leaf::Destroy_Gui_Gadget_KJ(raw);
}
void *Delete_Custom_Image(void *raw, std::uint32_t flags)
{
    Destroy_Custom_Image(raw);
    if (flags & 1)
        game_stl::Game_Delete(raw, sizeof(Custom_Image));
    return raw;
}
void *Clone_Custom_Image(void *raw)
{
    Require(*static_cast<Custom_Image *>(raw));
    auto *p = static_cast<Custom_Image *>(game_stl::Game_New(sizeof(Custom_Image)));
    Construct_Custom_Image(p);
    try
    {
        Copy_Gadget_Fields(p, raw);
        return p;
    }
    catch (...)
    {
        Delete_Custom_Image(p, 1);
        throw;
    }
}
void Rebuild_Custom_Image(void *raw)
{
    auto &p = *static_cast<Custom_Image *>(raw);
    Require(p);
    if (!g::Is_Render_Thread() || !p.Base.Parent)
        throw std::logic_error("Custom image layout requires render thread and dialog");
    auto &dialog = *static_cast<Dialog *>(p.Base.Parent);
    if (!dialog.Owner)
        throw std::logic_error("Custom image requires GUI owner");
    auto *scene = Scene();
    Gadget_Border_Stage stage;
    Build_Gadget_Border(stage, dialog, p.Base);
    Rect center(stage.Center);
    const float transparent[4]{};
    g::Set_Draw_Color(&center.Value, transparent);
    for (unsigned i = 0; i < stage.Count; ++i)
        g::Set_Draw_Color(&stage.Values[i], transparent);
    const auto *name =
        ::gui::Select_Texture(::gui::Texture_Storage(dialog.Owner),
                              std::string_view(p.Base.Name.c_str(), p.Base.Name.Size), 87);
    Rect background;
    bool useBackground = name && !::gui::Is_No_Texture(*name);
    if (useBackground)
    {
        auto *texture = leaf::Load_Texture_Wrapper_BT(name->c_str(), 0, 0);
        useBackground = texture != nullptr;
        if (useBackground)
            g::Set_Texture_Rect_Resource(&background.Value, texture);
        g::Set_Draw_Position(&background.Value, center.Value.Base.X, center.Value.Base.Y);
        g::Set_Draw_Extent(&background.Value, center.Value.Base.Width, center.Value.Base.Height);
        if (useBackground)
            g::Set_Texture_Rect_UV(
                &background.Value, 0,
                background.Value.Base.Width *
                    (Layout_Mode() ? static_cast<float>(Layout_Render_Width()) : 1024.f) /
                    static_cast<float>(background.Value.Texture->Width),
                0,
                background.Value.Base.Height *
                    (Layout_Mode() ? static_cast<float>(Layout_Render_Height()) : 768.f) /
                    static_cast<float>(background.Value.Texture->Height));
        background.Value.Base.Blend = 1;
    }
    const auto cap =
        p.Borders.First ? static_cast<std::size_t>(p.Borders.End - p.Borders.First) : 0;
    std::unique_ptr<void, decltype(&foundation::Deallocate)> storage(
        cap < 8 ? game_stl::Game_New(8 * sizeof(g::Texture_Rect)) : nullptr,
        foundation::Deallocate);
    Reserve(*scene, 9);
    // TextureRect assignment has no allocating name here except background. Its name
    // storage is staged before committing the old border and center resources.
    if (useBackground)
        g::Assign_Texture_Rect(&p.Background, &background.Value);
    Clear_Borders(p);
    Detach(p.Center.Base);
    g::Assign_Texture_Rect(&p.Center, &center.Value);
    if (storage)
    {
        if (p.Borders.First)
            game_stl::Deallocate_Bytes(p.Borders.First, cap * sizeof(g::Texture_Rect));
        p.Borders.First = static_cast<g::Texture_Rect *>(storage.release());
        p.Borders.End = p.Borders.First + 8;
    }
    std::memcpy(p.Borders.First, stage.Values, sizeof stage.Values);
    stage.Count = 0;
    p.Borders.Last = p.Borders.First + 8;
    std::fill_n(p.Color, 4, 0.f);
    for (auto *r = p.Borders.First; r != p.Borders.Last; ++r)
        Append(*scene, r->Base);
    Append(*scene, p.Center.Base);
}
void Set_Custom_Image(void *raw, void *texture, const float *color, std::uint32_t blend,
                      std::uint8_t borders)
{
    auto &p = *static_cast<Custom_Image *>(raw);
    Require(p);
    g::Set_Texture_Rect_Resource(&p.Center, texture);
    Tint(p, color, blend, borders);
}
void Select_Custom_Image(void *raw, const void *input, const float *color, std::uint32_t blend,
                         std::uint8_t borders)
{
    auto &p = *static_cast<Custom_Image *>(raw);
    const auto &name = *static_cast<const game_stl::String *>(input);
    if (!name.Size)
        return;
    Require(p);
    auto *dialog = static_cast<Dialog *>(p.Base.Parent);
    if (!dialog || !dialog->Owner)
        throw std::logic_error("Custom image selection requires GUI owner");
    std::string upper(name.c_str(), name.Size);
    for (auto &c : upper)
        if (c >= 'a' && c <= 'z')
            c = static_cast<char>(c - 'a' + 'A');
    const auto *owner = static_cast<const unsigned char *>(dialog->Owner);
    std::uint32_t rect[4]{};
    if (atlas::Find(reinterpret_cast<const atlas::Index *>(owner + 0xa0), upper.c_str(), rect,
                    rect + 1, rect + 2, rect + 3))
    {
        g::Set_Texture_Rect_Resource(&p.Center,
                                     *reinterpret_cast<TextureClass *const *>(owner + 0xb0));
        g::Set_Texture_Rect_Pixels(&p.Center, rect[0], rect[1], rect[2], rect[3]);
    }
    else
    {
        const auto dot = upper.find('.');
        if (dot != std::string::npos)
            upper.replace(dot, std::string::npos, ".DDS");
        game_stl::String key{};
        game_stl::Construct_Empty(&key);
        try
        {
            leaf::Assign_String_TA(&key, upper.data(), upper.size());
            g::Set_Texture_Rect_Name(&p.Center, &key);
        }
        catch (...)
        {
            game_stl::Tidy(&key);
            throw;
        }
        game_stl::Tidy(&key);
        g::Set_Texture_Rect_UV(&p.Center, 0, 1, 0, 1);
    }
    Tint(p, color, blend, borders);
}
void Set_Custom_Image_Name(void *raw, const void *input)
{
    auto &p = *static_cast<Custom_Image *>(raw);
    const auto &name = *static_cast<const game_stl::String *>(input);
    if (&name != &p.ImageName)
        leaf::Assign_String_TA(&p.ImageName, name.c_str(), name.Size);
}
void Set_Custom_Image_Caption(void *raw, const void *input)
{
    auto &p = *static_cast<Custom_Image *>(raw);
    Require(p);
    Wide words(*static_cast<const game_stl::WString *>(input));
    if (!words.Value.Size)
    {
        Detach(p.Caption.Base);
        if (p.Caption.Shadow)
            g::Remove_Queued_Draw_Primitive(p.Caption.Shadow);
        std::swap(p.ImageText, words.Value);
        return;
    }
    auto *dialog = static_cast<Dialog *>(p.Base.Parent);
    if (!dialog || !dialog->Owner)
        throw std::logic_error("Custom image caption requires GUI owner");
    auto &style = *static_cast<Dialog_Style *>(
        leaf::Find_Override_Record_KW(dialog->Owner, dialog->Id, &p.Base.Name, 17));
    g::Draw_Text stage;
    g::Construct_Draw_Text_Positioned(&stage, &words.Value, 0, 0, style.Foreground, style.Font,
                                      style.Flag4c, style.Flag4d);
    struct Guard
    {
        g::Draw_Text *Value;
        ~Guard() { g::Destroy_Draw_Text(Value); }
    } guard{&stage};
    auto *scene = Scene();
    Reserve(*scene, 1);
    // Assign_Draw_Text may allocate before changing record ownership; retain old
    // membership/base if those preparations fail.
    const auto saved = p.Caption.Base;
    stage.Base.Owner = saved.Owner;
    try
    {
        g::Assign_Draw_Text(&p.Caption, &stage);
    }
    catch (...)
    {
        p.Caption.Base = saved;
        throw;
    }
    std::swap(p.ImageText, words.Value);
    stage.Base.Owner = nullptr;
    Detach(p.Caption.Base);
    Insert_UI_Primitive_After(scene, &p.Caption, &p.Center);
    g::Set_Draw_Text_Position(
        &p.Caption, (p.Center.Base.X + p.Center.Base.Width) - g::Draw_Text_Width(&p.Caption),
        (p.Center.Base.Y + p.Center.Base.Height) - g::Draw_Text_Height(&p.Caption));
}
void Set_Custom_Image_Opacity(void *raw, float opacity)
{
    auto &p = *static_cast<Custom_Image *>(raw);
    Require(p);
    p.Center.Base.Opacity = opacity;
    g::Set_Draw_Text_Opacity(&p.Caption, opacity);
    for (auto *r = p.Borders.First; r != p.Borders.Last; ++r)
        r->Base.Opacity = opacity;
}
void Apply_Custom_Image_Color(void *raw)
{
    auto &p = *static_cast<Custom_Image *>(raw);
    Require(p);
    g::Set_Draw_Color(&p.Center, p.Color);
    g::Set_Draw_Text_Color(&p.Caption, p.Color);
    p.Base.Active = 1;
}
void Shade_Custom_Image(void *raw)
{
    auto &p = *static_cast<Custom_Image *>(raw);
    Require(p);
    const auto *color = g::Global_Color_Data(g::Global_Color::Gadget_Shade);
    g::Set_Draw_Color(&p.Center, color);
    g::Set_Draw_Text_Color(&p.Caption, color);
    p.Base.Active = 0;
}
void Clear_Custom_Image_Border_Color(void *raw)
{
    auto &p = *static_cast<Custom_Image *>(raw);
    Require(p);
    const float color[4]{};
    Border_Color(p, color);
}
void Restore_Custom_Image_Border_Color(void *raw)
{
    auto &p = *static_cast<Custom_Image *>(raw);
    Require(p);
    Border_Color(p, p.Color);
}
void Clear_Custom_Image_Tint(void *raw)
{
    auto &p = *static_cast<Custom_Image *>(raw);
    Require(p);
    g::Set_Texture_Rect_Resource(&p.Center, nullptr);
    std::fill_n(p.Color, 4, 0.f);
    g::Set_Draw_Color(&p.Center, p.Color);
    Border_Color(p, p.Color);
}
void Show_Custom_Image_Background(void *raw)
{
    auto &p = *static_cast<Custom_Image *>(raw);
    Require(p);
    if (!p.BackgroundActive)
    {
        Insert_UI_Primitive_After(Scene(), &p.Background, &p.Center);
        p.BackgroundActive = 1;
    }
}
void Hide_Custom_Image_Background(void *raw)
{
    auto &p = *static_cast<Custom_Image *>(raw);
    Require(p);
    if (p.BackgroundActive)
    {
        Detach(p.Background.Base);
        p.BackgroundActive = 0;
    }
}
void Set_Custom_Image_Visible(void *raw, std::uint8_t visible)
{
    auto &p = *static_cast<Custom_Image *>(raw);
    Require(p);
    if (p.Base.Enabled == visible)
        return;
    if (visible)
    {
        auto *scene = Scene();
        Reserve(*scene,
                static_cast<unsigned>(p.Borders.First ? p.Borders.Last - p.Borders.First : 0) +
                    (p.BackgroundActive ? 1 : 0));
        for (auto *r = p.Borders.First; r != p.Borders.Last; ++r)
        {
            Detach(r->Base);
            Insert_UI_Primitive_After(scene, r, &p.Center);
        }
        if (p.BackgroundActive)
        {
            Detach(p.Background.Base);
            Insert_UI_Primitive_After(scene, &p.Background, &p.Center);
        }
        g::Set_Draw_Color(&p.Center, p.Color);
    }
    else
    {
        p.Base.Active = 0;
        for (auto *r = p.Borders.First; r != p.Borders.Last; ++r)
            Detach(r->Base);
        Detach(p.Background.Base);
        const float color[4]{};
        g::Set_Draw_Color(&p.Center, color);
    }
    p.Base.Enabled = visible;
}
void Update_Custom_Image(void *raw, void *input)
{
    auto &p = *static_cast<Custom_Image *>(raw);
    Require(p);
    leaf::Save_Current_Dword_SD(raw);
    const auto *mouse = static_cast<const float *>(input);
    const bool fits = mouse[1] > 0 && mouse[2] > 0 && p.Center.Base.Width > mouse[1] &&
                      p.Center.Base.Height > mouse[2];
    if (p.ScrollingEnabled)
    {
        if (fits)
            Show_Custom_Image_Background(raw);
        else
            Hide_Custom_Image_Background(raw);
    }
    if (p.BackgroundActive && p.Background.Texture)
    {
        const auto delta = .25f / static_cast<float>(p.Background.Texture->Width);
        float top = p.Background.Top - delta, bottom = p.Background.Bottom - delta;
        if (top < 0)
        {
            top += 1;
            bottom += 1;
        }
        g::Set_Texture_Rect_UV(&p.Background, p.Background.Left, p.Background.Right, top, bottom);
    }
}
void Handle_Custom_Image_Event(void *raw, const void *input)
{
    auto &p = *static_cast<Custom_Image *>(raw);
    const auto kind = *static_cast<const std::int32_t *>(input);
    if (kind == 1)
    {
        if (p.Base.Active != 1 || static_cast<std::uint8_t>(p.Base.State) != 1)
            return;
    }
    else if (kind != 19 || !p.Base.Active)
        return;
    if (kind == 19 && p.ScrollingEnabled)
    {
        auto sound = Pushbutton_Sound_Service();
        if (!sound)
            throw std::logic_error("Custom image sound service is not bound");
        game_stl::String name{};
        game_stl::Construct_Empty(&name);
        try
        {
            constexpr char key[] = "GUI_Common_Dialog_Button_Hilight";
            leaf::Assign_String_TA(&name, key, sizeof key - 1);
            sound(name, 0);
        }
        catch (...)
        {
            game_stl::Tidy(&name);
            throw;
        }
        game_stl::Tidy(&name);
    }
    Notification event;
    leaf::Assign_String_TA(&event.Name, p.Base.Name.c_str(), p.Base.Name.Size);
    event.Flag = kind == 1;
    reinterpret_cast<void (*)(void *)>(static_cast<Dialog *>(p.Base.Parent)->Callback)(&event);
}
} // namespace engine::ui

namespace engine::ui
{
void Parse_Custom_Image_Control(Dialog &parent, engine::gui::script::Token_Node *&cursor,
                                engine::gui::script::Token_Node *end)
{
    g::Require_Draw_Queue_Mutation();
    auto *current = cursor;
    auto next = [&]() -> const engine::gui::script::Token &
    {
        if (!current || current == end)
            throw std::invalid_argument("Truncated custom-image declaration");
        const auto &t = current->Value;
        current = current->Next;
        return t;
    };
    if (next().Kind != 23)
        throw std::invalid_argument("Expected CONTROL");
    const auto &caption = next();
    if (caption.Kind != 3)
        throw std::invalid_argument("Expected custom-image caption");
    const auto &id = next();
    if (id.Kind != 2 && id.Kind != 10 && id.Kind != 24)
        throw std::invalid_argument("Expected custom-image identifier");
    if (next().Kind != 31)
        throw std::invalid_argument("Expected custom-image class");
    auto *p = static_cast<Custom_Image *>(game_stl::Game_New(sizeof(Custom_Image)));
    Construct_Custom_Image(p);
    struct Delete
    {
        void operator()(Custom_Image *p) const { Delete_Custom_Image(p, 1); }
    };
    std::unique_ptr<Custom_Image, Delete> owned(p);
    p->Base.Style = 15;
    p->Base.Id = static_cast<std::int32_t>(id.Number);
    leaf::Assign_String_TA(&p->Base.Name, id.Text.c_str(), id.Text.Size);
    const auto wide =
        foundation::UTF8_To_Wide(std::string_view(caption.Text.c_str(), caption.Text.Size));
    foundation::Assign_Wide_String(&p->Base.Text, wide.data(), wide.size());
    const engine::gui::script::Token *coordinate = &next();
    while (coordinate->Kind != 2 && coordinate->Kind != 10 && coordinate->Kind != 24)
    {
        if (coordinate->Kind != 0 && coordinate->Kind != 34 && coordinate->Kind != 35 &&
            coordinate->Kind != 36)
            throw std::invalid_argument("Invalid custom-image style");
        coordinate = &next();
    }
    for (unsigned i = 0; i < 4; ++i)
    {
        if (i)
            coordinate = &next();
        if (coordinate->Kind != 2 && coordinate->Kind != 10 && coordinate->Kind != 24)
            throw std::invalid_argument("Invalid custom-image coordinate");
        p->Base.Pixels[i] = static_cast<std::int32_t>(coordinate->Number);
        p->Base.Geometry[i] = static_cast<float>(p->Base.Pixels[i]) / ((i & 1) ? 768.f : 1024.f);
    }
    if (parent.Children.Size == 0xaaaaaaaaaaaaaaaULL)
        throw std::length_error("Dialog child list too long");
    struct Node
    {
        game_stl::ListNode Links;
        void *Value;
    };
    auto *node = static_cast<Node *>(game_stl::Game_New(sizeof(Node)));
    auto *head = parent.Children.Head;
    node->Value = p;
    node->Links.Next = head;
    node->Links.Prev = head->Prev;
    head->Prev->Next = &node->Links;
    head->Prev = &node->Links;
    ++parent.Children.Size;
    owned.release();
    cursor = current;
}
void Clear_Named_Custom_Image_Tint(void* manager,std::uint32_t id,const void* name)
{
    Custom_Image_Action<Clear_Custom_Image_Tint>(manager,std::bit_cast<std::int32_t>(id),static_cast<const std::string*>(name));
}
void Clear_Named_Custom_Image_Border_Color(void* manager,std::uint32_t id,const void* name)
{
    Custom_Image_Action<Clear_Custom_Image_Border_Color>(manager,std::bit_cast<std::int32_t>(id),static_cast<const std::string*>(name));
}
void Hide_Named_Custom_Image_Background(void* manager,std::uint32_t id,const void* name)
{
    Custom_Image_Action<Hide_Custom_Image_Background>(manager,std::bit_cast<std::int32_t>(id),static_cast<const std::string*>(name));
}
void Restore_Named_Custom_Image_Border_Color(void* manager,std::uint32_t id,const void* name)
{
    Custom_Image_Action<Restore_Custom_Image_Border_Color>(manager,std::bit_cast<std::int32_t>(id),static_cast<const std::string*>(name));
}
void Show_Named_Custom_Image_Background(void* manager,std::uint32_t id,const void* name)
{
    Custom_Image_Action<Show_Custom_Image_Background>(manager,std::bit_cast<std::int32_t>(id),static_cast<const std::string*>(name));
}
void Set_Named_Custom_Image_Caption(void* manager,std::uint32_t id,const void* name,void* value)
{
    Custom_Image_Pointer_Action<Set_Custom_Image_Caption>(manager,std::bit_cast<std::int32_t>(id),static_cast<const std::string*>(name),value);
}
void Set_Named_Custom_Image_Name(void* manager,std::uint32_t id,const void* name,void* value)
{
    Custom_Image_Pointer_Action<Set_Custom_Image_Name>(manager,std::bit_cast<std::int32_t>(id),static_cast<const std::string*>(name),value);
}
} // namespace engine::ui
