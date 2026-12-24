#include "named_control.hpp"
#include "game/leaf/leaf_wm/leaf_api_wm.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_wn/leaf_api_wn.hpp"
#include "game/leaf/leaf_wt/leaf_api_wt.hpp"
#include "game/leaf/leaf_cu/leaf_api_cu.hpp"
#include "game/leaf/leaf_vx/leaf_api_vx.hpp"
#include "game/leaf/leaf_wo/leaf_api_wo.hpp"
#include "game/leaf/leaf_wd/leaf_api_wd.hpp"
#include <bit>
#include "game/leaf/leaf_vk/leaf_api_vk.hpp"
#include "game/leaf/leaf_ou/leaf_api_ou.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_od/leaf_api_od.hpp"
#include "core/hook.hpp"
#include <cstddef>
#include <cstring>
namespace engine::ui {
namespace {
struct Node {Node* Next;Node* Previous;unsigned char* Dialog;};
struct Manager {unsigned char Padding[0x90];Node* Head;std::uint64_t Count;};
static_assert(offsetof(Manager,Head)==0x90 && offsetof(Manager,Count)==0x98);
}
void* Find_Named_Control(void* raw,std::int32_t id,const std::string* name){
 auto& manager=*static_cast<Manager*>(raw);if(!manager.Count)return nullptr;
 for(auto* node=manager.Head->Next;node!=manager.Head;node=node->Next){
  std::int32_t candidate;std::memcpy(&candidate,node->Dialog,sizeof(candidate));
  if(node->Dialog[0xe0]==0 && candidate==id)return leaf::Find_Entry_By_Name(node->Dialog,name);
 }
 return nullptr;
}
void Set_Named_Control_Active(void* manager,std::int32_t id,const std::string* name,bool active){
 if(auto* control=Find_Named_Control(manager,id,name))leaf::Set_Control_Active_OD(control,static_cast<std::uint8_t>(active));
}
}
namespace leaf {
void Set_Control_Active_OD(void* raw,std::uint8_t active){
 auto* control=static_cast<unsigned char*>(raw);control[0xc8]=active;control[0xc1]=active;
 auto* rectangle=control+0x108;float color[4];std::memcpy(color,rectangle+8,sizeof(color));color[3]=active?1.0f:0.0f;
 // Preserve virtual dispatch for specialized rectangles and the renderer's
 // active-pass mutation guard. The recovered color getter is simply this+8.
 auto** table=*reinterpret_cast<void***>(rectangle);
 reinterpret_cast<void(*)(void*,const float*)>(table[5])(rectangle,color);
}
}
REIMPL_REPLACE(0x1401d11d0,leaf::Set_Control_Active_OD);

namespace engine::ui {
void Clear_Named_Listbox_Rows(void* manager,std::uint32_t id,const void* name,std::uint8_t refresh) {
    if(auto* control=Find_Named_Control(manager,std::bit_cast<std::int32_t>(id),static_cast<const std::string*>(name)))leaf::Clear_Listbox_Rows_VK(control,refresh);
}
void Refresh_Named_Listbox(void* manager,std::uint32_t id,const void* name) {
    if(auto* control=Find_Named_Control(manager,std::bit_cast<std::int32_t>(id),static_cast<const std::string*>(name)))leaf::Refresh_Listbox_Frame_OU(control);
}
void Set_Named_Control_Active_By_Id(void* manager,std::uint32_t id,const void* name,bool active) {
    Set_Named_Control_Active(manager,std::bit_cast<std::int32_t>(id),static_cast<const std::string*>(name),active);
}
}

namespace engine::ui {
void Select_Named_Listbox_Text(void* manager,std::uint32_t id,const void* name,const void* text) {
    if(auto* control=Find_Named_Control(manager,std::bit_cast<std::int32_t>(id),static_cast<const std::string*>(name)))leaf::Select_Listbox_Text_VX(control,text);
}
void Select_Named_Listbox_Id(void* manager,std::uint32_t id,const void* name,std::uint32_t value) {
    if(auto* control=Find_Named_Control(manager,std::bit_cast<std::int32_t>(id),static_cast<const std::string*>(name)))leaf::Select_List_Item_By_ID_CU(control,std::bit_cast<std::int32_t>(value));
}
void Select_Named_Listbox_Row(void* manager,std::uint32_t id,const void* name,std::uint32_t value) {
    if(auto* control=Find_Named_Control(manager,std::bit_cast<std::int32_t>(id),static_cast<const std::string*>(name)))leaf::Select_Listbox_Row_WO(control,std::bit_cast<std::int32_t>(value));
}
void Reset_Named_Listbox_Scroll(void* manager,std::uint32_t id,const void* name) {
    if(auto* control=Find_Named_Control(manager,std::bit_cast<std::int32_t>(id),static_cast<const std::string*>(name)))leaf::Reset_List_Scroll_CU(control);
}
void Set_Named_Listbox_First_Row(void* manager,std::uint32_t id,const void* name,std::uint32_t value) {
    if(auto* control=Find_Named_Control(manager,std::bit_cast<std::int32_t>(id),static_cast<const std::string*>(name)))leaf::Set_Listbox_First_Row_WD(control,std::bit_cast<std::int32_t>(value));
}
}

namespace engine::ui {
void Add_Named_Combobox_Item(void* manager,std::uint32_t id,const void* name,const void* text,std::uint32_t value,const void* foreground,const void* background,std::uint32_t data,std::uint8_t save) {
    if(auto* control=Find_Named_Control(manager,std::bit_cast<std::int32_t>(id),static_cast<const std::string*>(name)))leaf::Set_Label_Content_WN(control,const_cast<void*>(text),value,const_cast<void*>(foreground),const_cast<void*>(background),data,save);
}
void Select_Named_Combobox_Item(void* manager,std::uint32_t id,const void* name,std::uint32_t value) {
    if(auto* control=Find_Named_Control(manager,std::bit_cast<std::int32_t>(id),static_cast<const std::string*>(name)))leaf::Set_Label_Id_Colors_WT(control,value);
}
}

namespace engine::ui {
void Set_Named_Slider_Progress(void* manager,std::uint32_t id,const void* name,float progress) {
    leaf::Dispatch_Gadget_Float23_BS(manager,std::bit_cast<std::int32_t>(id),static_cast<const std::string*>(name),progress);
}
void Set_Named_Checkbox_State(void* manager,std::uint32_t id,const void* name,std::uint8_t state) {
    leaf::Dispatch_Gadget_Flag22_BS(manager,std::bit_cast<std::int32_t>(id),static_cast<const std::string*>(name),state);
}
}

namespace engine::ui {
void Set_Named_Control_Text_Limit(void* manager,std::uint32_t id,const void* name,std::uint32_t limit) {
    if(auto* control=Find_Named_Control(manager,std::bit_cast<std::int32_t>(id),static_cast<const std::string*>(name)))
        leaf::GUIGadget_Set_Text_Mode_NF(control,std::bit_cast<std::int32_t>(limit));
}
}

namespace engine::ui {
void Set_Named_Editbox_Scrolling(void* manager,std::uint32_t id,const void* name,std::uint8_t value) {
    if(auto* control=Find_Named_Control(manager,std::bit_cast<std::int32_t>(id),static_cast<const std::string*>(name)))
        tiny::Set_Byte_Field<0x12b>(control,value);
}
}

namespace engine::ui {
void Select_Named_Combobox_Text(void* manager,std::uint32_t id,const void* name,const void* text) {
    if(auto* control=Find_Named_Control(manager,std::bit_cast<std::int32_t>(id),static_cast<const std::string*>(name)))
        leaf::Set_Label_Named_Colors_WM(control,text);
}
void Set_Named_Editbox_Filename(void* manager,std::uint32_t id,const void* name,std::uint8_t value) {
    if(auto* control=Find_Named_Control(manager,std::bit_cast<std::int32_t>(id),static_cast<const std::string*>(name)))
        tiny::Set_Byte_Field<0x12c>(control,value);
}
}
