#include "object_diagnostics.hpp"
#include "diagnostic_overlays.hpp"
#include "render_pointer_vectors.hpp"
#include "game/leaf/leaf_wb/leaf_api_wb.hpp"
#include "core/hook.hpp"
namespace engine::ui {
namespace {
struct Owner {Diagnostic_Overlay Value{};Owner(){Install_Render_Pointer_Vector(&Value.Lines);}~Owner(){Destroy_Render_Pointer_Vector(&Value.Lines);}};
Owner& State(){static Owner state;return state;}
}
void* Object_Diagnostics(){return &State().Value;}
void Release_Object_Diagnostic_Storage(){Destroy_Render_Pointer_Vector(&State().Value.Lines);}
void Shutdown_Object_Diagnostics(){auto& value=State().Value;leaf::Enable_Font_Items_WB(&value,0);Destroy_Render_Pointer_Vector(&value.Lines);value.Font=nullptr;value.Used=0;value.Rate=0;}
}
REIMPL_REPLACE(0x1407f08c0,engine::ui::Release_Object_Diagnostic_Storage);
