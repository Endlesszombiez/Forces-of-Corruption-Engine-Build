#include "gadget.hpp"
#include "game/leaf/leaf_ll/leaf_api_ll.hpp"
#include "game/leaf/leaf_kj/leaf_api_kj.hpp"
#include "game/leaf/leaf_le/leaf_api_le.hpp"
#include "game/leaf/leaf_lt/leaf_api_lt.hpp"
#include "game/leaf/leaf_sg/leaf_api_sg.hpp"
#include "game/leaf/leaf_sd/leaf_api_sd.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/foundation/wide_strings.hpp"
#include "game/statics/tiny_templates.hpp"
#include <algorithm>
#include <array>
#include <cstdlib>
#include <cstring>
namespace engine::ui {
namespace {
// These are the recovered empty/constant base virtual methods, not defaults for
// unimplemented concrete controls. Do not reuse this table for a derived type.
void Empty(){}
bool False(){return false;}
bool True(){return true;}
std::uint64_t Zero(){return 0;}
[[noreturn]] void* Abstract_Clone(void*){_purecall();std::abort();}
[[noreturn]] void Abstract_Event(void*,void*){_purecall();std::abort();}
#define ENTRY(fn) reinterpret_cast<void*>(&fn)
void* table[]={
 ENTRY(leaf::GUIGadgetClass_Deleting_Destroy),ENTRY(Empty),ENTRY(False),ENTRY(True),ENTRY(Empty),
 ENTRY(tiny::Get_Dword_Field<0x30>),ENTRY(leaf::Reset_Owner_Span_SG),ENTRY(Zero),ENTRY(Abstract_Clone),ENTRY(Empty),
 ENTRY(Set_Gadget_Enabled),ENTRY(Empty),ENTRY(Empty),ENTRY(tiny::Get_Byte_Field<0x79>),ENTRY(Abstract_Event),
 ENTRY(leaf::Save_Current_Dword_SD),ENTRY(True),ENTRY(False),ENTRY(Empty),ENTRY(Empty),ENTRY(Empty),ENTRY(Empty),
 ENTRY(Zero),ENTRY(Empty),ENTRY(leaf::Reset_File_State_LT)};
static_assert(std::size(table)==25);
#undef ENTRY
}
void** Gadget_Base_Table() noexcept{return table;}
void Set_Gadget_Enabled(void* self,std::uint8_t value){auto& g=*static_cast<Gadget*>(self);g.Enabled=value;if(!value)g.Active=0;}
void Copy_Gadget_Fields(void* destination,const void* source){
 auto& d=*static_cast<Gadget*>(destination);const auto& s=*static_cast<const Gadget*>(source);
 d.Id=s.Id;if(&d.Name!=&s.Name)leaf::Assign_String_TA(&d.Name,s.Name.c_str(),s.Name.Size);
 d.Style=s.Style;std::memmove(d.Pixels,s.Pixels,sizeof d.Pixels);std::memmove(d.Geometry,s.Geometry,sizeof d.Geometry);
 if(&d.Text!=&s.Text)foundation::Assign_Wide_String(&d.Text,s.Text.c_str(),s.Text.Size);
}
}
namespace leaf {
void* Construct_GUI_Gadget_LL(void* self){
 auto& g=*static_cast<engine::ui::Gadget*>(self);g.Vtable=engine::ui::Gadget_Base_Table();
 g.Name.Pointer=nullptr;g.Name.Size=0;g.Name.Capacity=15;
 g.Text.Pointer=nullptr;g.Text.Size=0;g.Text.Capacity=7;
 g.Id=g.Style=-1;std::fill_n(g.Geometry,4,0.f);g.Active=g.Enabled=1;
 g.Parent=nullptr;g.Link=0;g.State=0;g.Flag92=0;return self;
}
void* Reset_File_State_LT(void* self){
 auto& g=*static_cast<engine::ui::Gadget*>(self);g.Id=g.Style=-1;g.Name.Size=g.Text.Size=0;
 (g.Name.Capacity>=16?g.Name.Pointer:g.Name.Buffer)[0]=0;
 auto* wide=g.Text.Capacity>=8?g.Text.Pointer:g.Text.Buffer;wide[0]=0;
 g.Active=g.Enabled=1;g.Parent=nullptr;g.Link=0;g.State=0;g.Flag92=0;return wide;
}
void Destroy_Gui_Gadget_KJ(void* self){
 auto& g=*static_cast<engine::ui::Gadget*>(self);g.Vtable=engine::ui::Gadget_Base_Table();Reset_File_State_LT(self);
 game_stl::Tidy(&g.Text);game_stl::Tidy(&g.Name);
}
void* GUIGadgetClass_Deleting_Destroy(void* self,std::uint32_t flags){Destroy_Gui_Gadget_KJ(self);if(flags&1)game_stl::Game_Delete(self,0x98);return self;}
std::uint32_t Reset_Owner_Span_SG(void* self,void* parent){auto& g=*static_cast<engine::ui::Gadget*>(self);g.Parent=parent;g.Link=0;return 0;}
std::uint32_t Save_Current_Dword_SD(void* self){auto* bytes=static_cast<std::uint8_t*>(self);std::uint32_t value;std::memcpy(&value,bytes+0x88,4);std::memcpy(bytes+0x8c,&value,4);return value;}
}
REIMPL_REPLACE(0x1401e3c30,leaf::Construct_GUI_Gadget_LL);
REIMPL_REPLACE(0x1401e3cb0,leaf::Destroy_Gui_Gadget_KJ);
REIMPL_REPLACE(0x1401e3d90,leaf::GUIGadgetClass_Deleting_Destroy);
REIMPL_REPLACE(0x1401e3ed0,leaf::Reset_File_State_LT);
REIMPL_REPLACE(0x1401e3eb0,leaf::Reset_Owner_Span_SG);
REIMPL_REPLACE(0x1401e4030,leaf::Save_Current_Dword_SD);
REIMPL_REPLACE(0x1401e3f30,engine::ui::Set_Gadget_Enabled);
