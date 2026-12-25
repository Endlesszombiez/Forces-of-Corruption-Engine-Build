#include "layout.hpp"
#include "game/render/vulkan_display.hpp"
#include "gadget.hpp"
#include "game/leaf/leaf_ll/leaf_api_ll.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
namespace engine::ui {
float Reference_Width() noexcept { return 1024.f / graphics::Interface_Scale(); }
float Reference_Height() noexcept { return 768.f / graphics::Interface_Scale(); }
float Layout_Width() { return Layout_Mode() ? float(Layout_Render_Width()) : Reference_Width(); }
float Layout_Height() { return Layout_Mode() ? float(Layout_Render_Height()) : Reference_Height(); }
std::uint8_t& Layout_Mode() noexcept {static std::uint8_t mode=0;return mode;}
std::int32_t Layout_Render_Width(){std::uint32_t width=0;leaf::Get_Render_Dimensions_LL(&width,nullptr,nullptr);return static_cast<std::int32_t>(width);}
std::int32_t Layout_Render_Height(){std::uint32_t height=0;leaf::Get_Render_Dimensions_LL(nullptr,&height,nullptr);return static_cast<std::int32_t>(height);}
}
namespace leaf {
std::uintptr_t GUIGadget_Refresh_Rectangle_NF(void* self,std::uint8_t notify){
 auto& g=*static_cast<engine::ui::Gadget*>(self);std::uintptr_t result=0;
 for(unsigned axis=0;axis<4;++axis){
  float divisor=(axis&1)?engine::ui::Reference_Height():engine::ui::Reference_Width();
  if(engine::ui::Layout_Mode()){
   const auto value=(axis&1)?engine::ui::Layout_Render_Height():engine::ui::Layout_Render_Width();
   result=static_cast<std::uint32_t>(value);divisor=static_cast<float>(value);
  }
  // Preserve signed pixels, independent axes and recovered IEEE zero division.
  g.Geometry[axis]=static_cast<float>(g.Pixels[axis])/divisor;
 }
 // Slot9 is logically void. Existing callers ignore the legacy return value.
 if(notify)reinterpret_cast<void(*)(void*)>(g.Vtable[9])(self);
 return result;
}
}
REIMPL_REPLACE(0x1401e3f40,leaf::GUIGadget_Refresh_Rectangle_NF);
