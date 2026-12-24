#include "gadget_border.hpp"
#include "frame_control.hpp"
#include "ui_scenes.hpp"
#include "layout.hpp"
#include "game/gui/texture_configuration.hpp"
#include "game/foundation/array_storage.hpp"
#include "game/foundation/owned_trivial_vector.hpp"
#include "game/render/draw_queue.hpp"
#include "game/render/render_thread.hpp"
#include "game/render/texture_wrapper.hpp"
#include "game/leaf/leaf_ll/leaf_api_ll.hpp"
#include "game/leaf/leaf_lt/leaf_api_lt.hpp"
#include "game/leaf/leaf_kj/leaf_api_kj.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstring>
#include <limits>
#include <memory>
#include <stdexcept>
namespace engine::ui
{
namespace
{
namespace g = graphics;
template <class F> F Slot(void *p, unsigned n)
{
    return reinterpret_cast<F>((*static_cast<void ***>(p))[n]);
}
bool False(void *) { return false; }
std::uint32_t Type(void *) { return 14; }
// This decorative control's original event slot is empty (not base purecall).
void Event(void *, void *) {}
void Activate(void *p) { Slot<void (*)(void *, std::uint8_t)>(p, 10)(p, 1); }
void Deactivate(void *p) { Slot<void (*)(void *, std::uint8_t)>(p, 10)(p, 0); }
const std::array<void *, 25> &Table()
{
    static const auto table = []
    {
        std::array<void *, 25> t;
        std::copy_n(Gadget_Base_Table(), 25, t.begin());
#define E(n, f) t[n] = reinterpret_cast<void *>(&f)
        E(0, Delete_Frame_Control);
        E(3, False);
        E(4, Set_Frame_Control_Opacity);
        E(7, Type);
        E(8, Clone_Frame_Control);
        E(9, Rebuild_Frame_Control);
        E(10, Set_Frame_Control_Visible);
        E(11, Activate);
        E(12, Deactivate);
        E(14, Event);
        E(24, Clear_Frame_Control);
#undef E
        return t;
    }();
    return table;
}
std::size_t Count(const Frame_Control &p)
{
    return p.Rectangles.First ? static_cast<std::size_t>(p.Rectangles.Last - p.Rectangles.First)
                              : 0;
}
void Require(const Frame_Control &p)
{
    g::Require_Draw_Queue_Mutation();
    if (Count(p) && !g::Is_Render_Thread())
        throw std::logic_error("Frame resources require renderer thread");
}
void Clear_Rects(Frame_Control &p)
{
    // Destroy_Draw_Primitive detaches both scene membership and queued aliases.
    while (p.Rectangles.Last != p.Rectangles.First)
    {
        g::Destroy_Texture_Rect(p.Rectangles.Last - 1);
        --p.Rectangles.Last;
    }
}
} // namespace
void **Frame_Control_Table() { return const_cast<void **>(Table().data()); }
void *Construct_Frame_Control(void *raw)
{
    std::memset(raw, 0, sizeof(Frame_Control));
    leaf::Construct_GUI_Gadget_LL(raw);
    static_cast<Frame_Control *>(raw)->Base.Vtable = Frame_Control_Table();
    return raw;
}
void *Clear_Frame_Control(void *raw)
{
    auto &p = *static_cast<Frame_Control *>(raw);
    Require(p);
    Clear_Rects(p);
    return leaf::Reset_File_State_LT(raw);
}
void Destroy_Frame_Control(void *raw)
{
    auto &p = *static_cast<Frame_Control *>(raw);
    Require(p);
    Clear_Rects(p);
    if (p.Rectangles.First)
        game_stl::Deallocate_Bytes(p.Rectangles.First,
                                   static_cast<std::size_t>(p.Rectangles.End - p.Rectangles.First) *
                                       sizeof(g::Texture_Rect));
    p.Rectangles = {};
    leaf::Destroy_Gui_Gadget_KJ(raw);
}
void *Delete_Frame_Control(void *raw, std::uint32_t flags)
{
    Destroy_Frame_Control(raw);
    if (flags & 1)
        game_stl::Game_Delete(raw, sizeof(Frame_Control));
    return raw;
}
void *Clone_Frame_Control(void *raw)
{
    g::Require_Draw_Queue_Mutation();
    auto *p = static_cast<Frame_Control *>(game_stl::Game_New(sizeof(Frame_Control)));
    Construct_Frame_Control(p);
    try
    {
        Copy_Gadget_Fields(p, raw);
        return p;
    }
    catch (...)
    {
        Delete_Frame_Control(p, 1);
        throw;
    }
}
void Set_Frame_Control_Opacity(void *raw, float opacity)
{
    auto &p = *static_cast<Frame_Control *>(raw);
    Require(p);
    for (auto *it = p.Rectangles.First; it != p.Rectangles.Last; ++it)
        Slot<void (*)(void *, float)>(it, 8)(it, opacity);
}
void Set_Frame_Control_Visible(void *raw, std::uint8_t visible)
{
    auto &p = *static_cast<Frame_Control *>(raw);
    Require(p);
    p.Base.Active = visible;
    const float white[] = {1, 1, 1, visible ? 1.f : 0.f};
    for (auto *it = p.Rectangles.First; it != p.Rectangles.Last; ++it)
        Slot<void (*)(void *, const void *)>(it, 5)(it, white);
}
void Rebuild_Frame_Control(void *raw)
{
    auto &p = *static_cast<Frame_Control *>(raw);
    Require(p);
    if (!g::Is_Render_Thread())
        throw std::logic_error("Frame rebuild requires renderer thread");
    if (!p.Base.Parent)
        throw std::logic_error("Frame requires parent dialog");
    const auto &dialog = *static_cast<const Dialog *>(p.Base.Parent);
    const auto *owner = static_cast<const unsigned char *>(dialog.Owner);
    auto *scene = static_cast<g::Scene2D *>(Primary_UI_Scene_Pointer());
    if (!owner || !scene)
        throw std::logic_error("Frame requires GUI owner and UI scene");
    Gadget_Border_Stage staged;
    Build_Gadget_Border(staged,dialog,p.Base);
    // Stage every resource and both storage reservations before replacing old
    // rectangles. No scene can observe a pointer that later vector growth moves.
    const auto capacity =
        p.Rectangles.First ? static_cast<std::size_t>(p.Rectangles.End - p.Rectangles.First) : 0;
    std::unique_ptr<void, decltype(&foundation::Deallocate)> memory(nullptr,
                                                                    foundation::Deallocate);
    if (capacity < 8)
        memory.reset(game_stl::Game_New(8 * sizeof(g::Texture_Rect)));
    auto &layer = scene->Layers[4];
    const auto needed = static_cast<std::uint64_t>(layer.ActiveCount) + 8;
    if (needed > 0x3fffffff)
        throw std::length_error("UI scene capacity exceeded");
    if (needed > static_cast<std::uint32_t>(layer.VectorMax))
        foundation::resize_trivial_vector(&layer, static_cast<std::uint32_t>(needed), false, true);
    Clear_Rects(p);
    if (memory)
    {
        if (p.Rectangles.First)
            game_stl::Deallocate_Bytes(p.Rectangles.First, capacity * sizeof(g::Texture_Rect));
        p.Rectangles.First = static_cast<g::Texture_Rect *>(memory.release());
        p.Rectangles.End = p.Rectangles.First + 8;
    }
    std::memcpy(p.Rectangles.First, staged.Values, 8 * sizeof(g::Texture_Rect));
    staged.Count = 0;
    p.Rectangles.Last = p.Rectangles.First + 8;
    for (auto *it = p.Rectangles.First; it != p.Rectangles.Last; ++it)
        Insert_UI_Primitive_After(scene, it, nullptr);
}
void Parse_Frame_Control(Dialog &parent, engine::gui::script::Token_Node *&cursor,
                         engine::gui::script::Token_Node *end)
{
    g::Require_Draw_Queue_Mutation();
    auto *current = cursor;
    auto next = [&]() -> const engine::gui::script::Token &
    {
        if (!current || current == end)
            throw std::invalid_argument("Truncated GROUPBOX declaration");
        const auto &value = current->Value;
        current = current->Next;
        return value;
    };
    if (next().Kind != 32)
        throw std::invalid_argument("Expected GROUPBOX");
    (void)next(); // Caption is consumed but not rendered by the recovered control.
    const auto &id = next();
    auto *value = static_cast<Frame_Control *>(game_stl::Game_New(sizeof(Frame_Control)));
    Construct_Frame_Control(value);
    struct Delete
    {
        void operator()(Frame_Control *p) const { Delete_Frame_Control(p, 1); }
    };
    std::unique_ptr<Frame_Control, Delete> owned(value);
    value->Base.Style = 3;
    value->Base.Id = static_cast<std::int32_t>(id.Number);
    leaf::Assign_String_TA(&value->Base.Name, id.Text.c_str(), id.Text.Size);
    for (unsigned i = 0; i < 4; ++i)
    {
        const auto &coordinate = next();
        if (coordinate.Kind != 2 && coordinate.Kind != 10 && coordinate.Kind != 24)
            throw std::invalid_argument("Invalid GROUPBOX coordinate");
        value->Base.Pixels[i] = static_cast<std::int32_t>(coordinate.Number);
    }
    for (unsigned i = 0; i < 4; ++i)
        value->Base.Geometry[i] =
            static_cast<float>(value->Base.Pixels[i]) / ((i & 1) ? 768.f : 1024.f);
    if (parent.Children.Size == 0xaaaaaaaaaaaaaaaULL)
        throw std::length_error("Dialog child list too long");
    struct Child
    {
        game_stl::ListNode Links;
        void *Value;
    };
    auto *node = static_cast<Child *>(game_stl::Game_New(sizeof(Child)));
    auto *head = parent.Children.Head;
    node->Value = value;
    node->Links.Next = head;
    node->Links.Prev = head->Prev;
    head->Prev->Next = &node->Links;
    head->Prev = &node->Links;
    ++parent.Children.Size;
    owned.release();
    cursor = current;
}
} // namespace engine::ui
