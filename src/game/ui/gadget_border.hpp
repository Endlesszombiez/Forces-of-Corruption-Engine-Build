#pragma once
#include "dialog_storage.hpp"
#include "gadget.hpp"
namespace engine::ui
{
struct Gadget_Border_Stage
{
    graphics::Texture_Rect Values[8];
    unsigned Count = 0;
    float Center[4]{};
    Gadget_Border_Stage() = default;
    Gadget_Border_Stage(const Gadget_Border_Stage &) = delete;
    Gadget_Border_Stage &operator=(const Gadget_Border_Stage &) = delete;
    ~Gadget_Border_Stage();
};
// Constructs staged owned pieces without publishing scene memberships.
void Build_Gadget_Border(Gadget_Border_Stage &, const Dialog &, const Gadget &);
} // namespace engine::ui
