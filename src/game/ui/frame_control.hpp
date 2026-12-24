#pragma once
#include "gadget.hpp"
#include "dialog_storage.hpp"
#include "game/gui/resource_script.hpp"
namespace engine::ui
{
struct Frame_Control
{
    Gadget Base;
    game_stl::Vector<graphics::Texture_Rect> Rectangles;
};
static_assert(sizeof(Frame_Control) == 0xb0 && offsetof(Frame_Control, Rectangles) == 0x98);
void **Frame_Control_Table();
void *Construct_Frame_Control(void *);
void Destroy_Frame_Control(void *);
void *Delete_Frame_Control(void *, std::uint32_t);
void *Clone_Frame_Control(void *);
void *Clear_Frame_Control(void *);
void Rebuild_Frame_Control(void *);
void Set_Frame_Control_Opacity(void *, float);
void Set_Frame_Control_Visible(void *, std::uint8_t);
// The optional end is supplied by bounded native parsers; legacy leaf callers
// retain their valid-token-sequence contract. Failed parsing publishes nothing.
void Parse_Frame_Control(Dialog &, engine::gui::script::Token_Node *&,
                         engine::gui::script::Token_Node *end = nullptr);
} // namespace engine::ui
