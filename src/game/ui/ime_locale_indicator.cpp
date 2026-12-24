#include "ime_locale_indicator.hpp"
#include "game/input/ime_dispatch.hpp"
#include "game/input/ime_locale.hpp"
#include "game/foundation/wide_strings.hpp"
#include "game/leaf/leaf_sg/leaf_api_sg.hpp"
#include "core/hook.hpp"
#include <algorithm>
#include <array>
#include <cwchar>
#include <stdexcept>
namespace engine::ui {
namespace {
std::uint32_t Type(void*){return 13;}
struct Label {
 game_stl::WString Value{};
 Label(){Value.Capacity=7;auto* label=static_cast<const wchar_t*>(ime::Shared_Locale_Label());foundation::Assign_Wide_String(&Value,label,std::wcslen(label));}
 ~Label(){game_stl::Tidy(&Value);}
};
void Require_Parent(void* raw){if(!static_cast<Text_Gadget*>(raw)->Base.Parent)throw std::logic_error("IME locale indicator requires attached dialog for text styling");}
}
void** IME_Locale_Indicator_Table(){static const auto table=[] {std::array<void*,25> t;std::copy_n(Text_Gadget_Table(),25,t.begin());
#define E(n,f) t[n]=reinterpret_cast<void*>(&f)
 E(0,Delete_IME_Locale_Indicator);E(1,Set_IME_Locale_Text);E(6,Attach_IME_Locale_Indicator);E(7,Type);E(8,Clone_IME_Locale_Indicator);E(18,Rebuild_IME_Locale_Text);E(20,Set_IME_Locale_Text);E(24,Refresh_IME_Locale_Text);
#undef E
 return t;}();return const_cast<void**>(table.data());}
void* Construct_IME_Locale_Indicator(void* raw){Construct_Text_Gadget(raw);static_cast<Text_Gadget*>(raw)->Base.Vtable=IME_Locale_Indicator_Table();return raw;}
void* Clone_IME_Locale_Indicator(void* raw){auto* clone=static_cast<Text_Gadget*>(Clone_Text_Gadget(raw));clone->Base.Vtable=IME_Locale_Indicator_Table();return clone;}
void* Delete_IME_Locale_Indicator(void* raw,std::uint32_t flags){auto& p=*static_cast<Text_Gadget*>(raw);p.Base.Vtable=IME_Locale_Indicator_Table();ime::Remove(raw);try{Delete_Text_Gadget(raw,flags);}catch(...){p.Base.Vtable=IME_Locale_Indicator_Table();throw;}return raw;}
std::uint32_t Attach_IME_Locale_Indicator(void* raw,void* parent){ime::Register(raw);return leaf::Reset_Owner_Span_SG(raw,parent);}
void Set_IME_Locale_Text(void* raw){Require_Parent(raw);Label label;Set_Text_Gadget_Text(raw,&label.Value);}
void Rebuild_IME_Locale_Text(void* raw,std::uintptr_t,const float* primary,const float* secondary){Label label;if(static_cast<Text_Gadget*>(raw)->RenderEnabled && label.Value.Size)Require_Parent(raw);Rebuild_Text_Gadget(raw,&label.Value,primary,secondary);}
void Refresh_IME_Locale_Text(void* raw){
 // Native1401f8500 clears base gadget state before its text update. That also
 // clears Parent. Preserve that state transition and reject its invalid style
 // lookup explicitly; do not fabricate a dialog attachment or successful reset.
 Clear_Text_Gadget(raw);Set_IME_Locale_Text(raw);
}
REIMPL_REPLACE(0x1401f82e0,Construct_IME_Locale_Indicator);
REIMPL_REPLACE(0x1401f8310,Delete_IME_Locale_Indicator);
REIMPL_REPLACE(0x1401f84d0,Attach_IME_Locale_Indicator);
}
