#include "game/leaf/leaf_xc/leaf_api_xc.hpp"
#include "game/leaf/leaf_vf/leaf_api_vf.hpp"
#include "game/gui/component_registry.hpp"
#include "game/foundation/memory.hpp"
#include "core/hook.hpp"
#include <memory>
#include <new>
namespace gui {
namespace {
constexpr bool space(char c) noexcept {return c==' '||c=='\t'||c=='\r'||c=='\n';}
constexpr char upper(char c) noexcept {return c>='a'&&c<='z'?static_cast<char>(c-'a'+'A'):c;}
struct Deleter {void operator()(ComponentRegistry* p)const noexcept{Destroy_Components(p);}};
std::unique_ptr<ComponentRegistry,Deleter> components;
struct GadgetDeleter {void operator()(GadgetRegistry* p)const noexcept{Destroy_Gadgets(p);}};
std::unique_ptr<GadgetRegistry,GadgetDeleter> gadgets;
}
ComponentRegistry::ComponentRegistry() noexcept : names_{{
    "Button_Left",
    "Button_Middle",
    "Button_Right",
    "Button_Left_Mouse_Over",
    "Button_Middle_Mouse_Over",
    "Button_Right_Mouse_Over",
    "Button_Left_Pressed",
    "Button_Middle_Pressed",
    "Button_Right_Pressed",
    "Button_Left_Disabled",
    "Button_Middle_Disabled",
    "Button_Right_Disabled",
    "Check_Off",
    "Check_On",
    "Dial_Left",
    "Dial_Middle",
    "Dial_Right",
    "Dial_Plus",
    "Dial_Plus_Mouse_Over",
    "Dial_Plus_Pressed",
    "Dial_Minus",
    "Dial_Minus_Mouse_Over",
    "Dial_Minus_Pressed",
    "Dial_Tab",
    "Frame_Bottom",
    "Frame_Bottom_Left",
    "Frame_Bottom_Right",
    "Frame_Background",
    "Frame_Left",
    "Frame_Right",
    "Frame_Top",
    "Frame_Top_Left",
    "Frame_Top_Right",
    "Frame_Top_Transition_Left",
    "Frame_Top_Transition_Right",
    "Frame_Bottom_Transition_Left",
    "Frame_Bottom_Transition_Right",
    "Frame_Left_Transition_Top",
    "Frame_Left_Transition_Bottom",
    "Frame_Right_Transition_Top",
    "Frame_Right_Transition_Bottom",
    "Radio_Off",
    "Radio_On",
    "Radio_Disabled",
    "Radio_Mouse_Over",
    "Scroll_Down_Button",
    "Scroll_Down_Button_Pressed",
    "Scroll_Down_Button_Mouse_Over",
    "Scroll_Middle",
    "Scroll_Tab",
    "Scroll_Up_Button",
    "Scroll_Up_Button_Pressed",
    "Scroll_Up_Button_Mouse_Over",
    "Scroll_Up_Button_Disabled",
    "Scroll_Down_Button_Disabled",
    "Scroll_Middle_Disabled",
    "Scroll_Tab_Disabled",
    "Trackbar_Scroll_Down_Button",
    "Trackbar_Scroll_Down_Button_Pressed",
    "Trackbar_Scroll_Down_Button_Mouse_Over",
    "Trackbar_Scroll_Middle",
    "Trackbar_Scroll_Tab",
    "Trackbar_Scroll_Up_Button",
    "Trackbar_Scroll_Up_Button_Pressed",
    "Trackbar_Scroll_Up_Button_Mouse_Over",
    "Trackbar_Scroll_Up_Button_Disabled",
    "Trackbar_Scroll_Down_Button_Disabled",
    "Trackbar_Scroll_Middle_Disabled",
    "Trackbar_Scroll_Tab_Disabled",
    "Small_Frame_Bottom",
    "Small_Frame_Bottom_Left",
    "Small_Frame_Bottom_Right",
    "Small_Frame_Left",
    "Small_Frame_Right",
    "Small_Frame_Top",
    "Small_Frame_Top_Left",
    "Small_Frame_Top_Right",
    "Small_Frame_Background",
    "Combo_Box_Popdown_Button",
    "Combo_Box_Popdown_Button_Mouse_Over",
    "Combo_Box_Popdown_Button_Pressed",
    "Combo_Box_Text_Box",
    "Combo_Box_Left_Cap",
    "Progress_Bar_Left",
    "Progress_Bar_Middle_Off",
    "Progress_Bar_Middle_On",
    "Progress_Bar_Right",
    "Scanlines",
}} {}
namespace {
template<std::size_t N>
bool find(const std::array<std::string_view,N>& names,std::string_view name,std::int32_t* id) noexcept {
    if(!id)return false;
    // Recovered enum lookup accepts a C string: embedded NUL terminates it.
    if(const auto end=name.find('\0');end!=name.npos)name=name.substr(0,end);
    while(!name.empty()&&space(name.front()))name.remove_prefix(1);
    while(!name.empty()&&space(name.back()))name.remove_suffix(1);
    for(std::uint32_t i=0;i<N;++i){
        const auto candidate=names[i];if(candidate.empty()||candidate.size()!=name.size())continue;
        bool equal=true;
        for(std::size_t j=0;j<name.size();++j)if(upper(name[j])!=upper(candidate[j])){equal=false;break;}
        if(equal){*id=static_cast<std::int32_t>(i);return true;}
    }
    return false;
}
}
bool ComponentRegistry::Find(std::string_view name,std::int32_t* id) const noexcept {return find(names_,name,id);}
std::string_view ComponentRegistry::Name(std::uint32_t id) const noexcept {return id<Count?names_[id]:std::string_view{};}
ComponentRegistry* Create_Components(){return new(foundation::Allocate(sizeof(ComponentRegistry)))ComponentRegistry;}
void Destroy_Components(ComponentRegistry* p) noexcept {if(p){p->~ComponentRegistry();foundation::Deallocate(p);}}
void Initialize_Registries(){
    std::unique_ptr<ComponentRegistry,Deleter> staged_components(Create_Components());
    std::unique_ptr<GadgetRegistry,GadgetDeleter> staged_gadgets(Create_Gadgets());
    components.swap(staged_components);gadgets.swap(staged_gadgets);
}
void Shutdown_Registries() noexcept {gadgets.reset();components.reset();}
GadgetRegistry::GadgetRegistry() noexcept : names_{{
    "L_Text",
    "R_Text",
    "C_Text",
    "Push_Button",
    "Radio_Button",
    "Check_Box",
    "Slider",
    "V_Slider",
    "Progress_Bar",
    "Edit_Box",
    "IME_Edit_Box",
    "List_Box",
    "Combo_Box",
    "H_Scroll_Bar",
    "V_Scroll_Bar",
    "Image",
    "",
    "Overlay_Caption_Text",
}} {}
bool GadgetRegistry::Find(std::string_view name,std::int32_t* id) const noexcept {return find(names_,name,id);}
std::string_view GadgetRegistry::Name(std::uint32_t id) const noexcept {return id<Count?names_[id]:std::string_view{};}
GadgetRegistry* Create_Gadgets(){return new(foundation::Allocate(sizeof(GadgetRegistry)))GadgetRegistry;}
void Destroy_Gadgets(GadgetRegistry* p) noexcept {if(p){p->~GadgetRegistry();foundation::Deallocate(p);}}
const GadgetRegistry* Gadgets() noexcept {return gadgets.get();}
bool Find_Gadget(std::string_view name,std::int32_t* id) noexcept {return gadgets&&gadgets->Find(name,id);}
const ComponentRegistry* Components() noexcept {return components.get();}
bool Find_Component(std::string_view name,std::int32_t* id) noexcept {return components&&components->Find(name,id);}
}
namespace leaf {
void* Create_Gadget_Component_Conversion_XC(){return gui::Create_Components();}
REIMPL_REPLACE(0x1401d98b0,leaf::Create_Gadget_Component_Conversion_XC);
void* Create_Gui_Gadget_Conversion_VF(){return gui::Create_Gadgets();}
REIMPL_REPLACE(0x1401db6f0,leaf::Create_Gui_Gadget_Conversion_VF);
}
