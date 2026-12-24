#pragma once
#include "dialog_storage.hpp"
namespace engine::ui
{
bool Fit_Loading_Dialog(Dialog &);
void Refresh_Dialog_Child(Dialog &, void *child, bool fitted, std::uint8_t notify);
void Rebuild_Dialog_Frame(void *);
void Resize_Dialog_Layout(void *, std::uint8_t notify);
} // namespace engine::ui
