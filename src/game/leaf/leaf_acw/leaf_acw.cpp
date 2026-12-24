#include <string_view>
#include "game/leaf/leaf_aca/leaf_api_aca.hpp"
#include "game/saves/dialog_state.hpp"
#include "game/lua/script/string_value.hpp"
#include "game/leaf/leaf_abn/leaf_api_abn.hpp"
#include "game/ui/ingame_options_state.hpp"
#include "game/leaf/leaf_ex/minimap_refresh.hpp"
#include "game/ui/dialog_storage.hpp"
#include "game/ui/deferred_dialog.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/saves/metadata_storage.hpp"
#include "game/players/index_lookup.hpp"
#include "game/players/ship_names.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/camera/motion_runtime.hpp"
#include "game/render/radar_database.hpp"
#include "game/ui/ime_editbox.hpp"
#include "game/input/imm_runtime.hpp"
#include <cwctype>
#include "game/ui/control_notification.hpp"
#include "game/ui/editbox.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/ui/main_options.hpp"
#include "game/ui/input_suspension.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/singleton_registry.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/ui/ui_scenes.hpp"
#include "game/input/ime_state.hpp"
#include "game/input/ime_reading.hpp"
#include "game/input/ime_dispatch.hpp"
#include "game/render/player_palette.hpp"
#include "game/render/render_target_state.hpp"
#include "game/localization/database.hpp"
#include "game/net/upnp_discovery.hpp"
// Original names unknown unless a class is named in the layout comment.
#include "game/timing/clock.hpp"
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/ui/named_control.hpp"
#include "game/leaf/leaf_acw/leaf_api_acw.hpp"
#include "game/leaf/leaf_held/held_api.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_aae/leaf_api_aae.hpp"
#include "game/leaf/leaf_aao/leaf_api_aao.hpp"
#include "game/leaf/leaf_ace/leaf_api_ace.hpp"
#include "game/leaf/leaf_abs/leaf_api_abs.hpp"
#include "game/leaf/leaf_ap/leaf_api_ap.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_bm/leaf_api_bm.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_cu/leaf_api_cu.hpp"
#include "game/leaf/leaf_im/leaf_api_im.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_iv/leaf_api_iv.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_jj/leaf_api_jj.hpp"
#include "game/leaf/leaf_kf/leaf_api_kf.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_kw/leaf_api_kw.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_lu/leaf_api_lu.hpp"
#include "game/leaf/leaf_lw/leaf_api_lw.hpp"
#include "game/leaf/leaf_mg/leaf_api_mg.hpp"
#include "game/leaf/leaf_nk/leaf_api_nk.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include "game/leaf/leaf_pe/leaf_api_pe.hpp"
#include "game/leaf/leaf_pn/leaf_api_pn.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include "game/leaf/leaf_sa/leaf_api_sa.hpp"
#include "game/leaf/leaf_st/leaf_api_st.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_ui/leaf_api_ui.hpp"
#include "game/leaf/leaf_ul/leaf_api_ul.hpp"
#include "game/leaf/leaf_um/leaf_api_um.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_ut/leaf_api_ut.hpp"
#include "game/leaf/leaf_uz/leaf_api_uz.hpp"
#include "game/leaf/leaf_vb/leaf_api_vb.hpp"
#include "game/leaf/leaf_vc/leaf_api_vc.hpp"
#include "game/leaf/leaf_vg/leaf_api_vg.hpp"
#include "game/leaf/leaf_vm/leaf_api_vm.hpp"
#include "game/leaf/leaf_vp/leaf_api_vp.hpp"
#include "game/leaf/leaf_ww/leaf_api_ww.hpp"
#include "game/leaf/leaf_xk/leaf_api_xk.hpp"
#include "game/leaf/leaf_xq/leaf_api_xq.hpp"
#include "game/leaf/leaf_xt/leaf_api_xt.hpp"
#include "game/leaf/leaf_yn/leaf_api_yn.hpp"
#include "game/leaf/leaf_zu/leaf_api_zu.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_f/leaf_f.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/statics/singletons.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include <windows.h>
#include <algorithm>
#include <cstddef>
#include <cstring>
#include <cwchar>

namespace {
using I32 = std::int32_t;
using U32 = std::uint32_t;
using U64 = std::uint64_t;
using U8 = std::uint8_t;
using String = game_stl::String;
using WString = game_stl::WString;
template<class F> F Slot(void* p, std::size_t index) { return reinterpret_cast<F>((*static_cast<void***>(p))[index]); }
// Ref-count slots, signature from call sites 1400da0f4/1400da109 and
// 140739008/14073901d: only RCX is defined (RDX is vtable scratch).
void Release(void* p) { Slot<void(*)(void*)>(p,1)(p); }
void AddRef(void* p) { Slot<void(*)(void*)>(p,0)(p); }
void Replace_Ref(void*& dst, void* src) {
    if(dst==src) return;
    if(dst) Release(dst);
    dst=src;
    if(src) AddRef(src);
}
WString Empty_Wide() { WString s; s.Buffer[0]=0; s.Size=0; s.Capacity=7; return s; }
String Inline_Name(std::uintptr_t va, U64 length) {
    String s; std::memcpy(s.Buffer,(engine::saves::Dialog_Text(va)?engine::saves::Dialog_Text(va):reimpl::at<const char>(va)),static_cast<std::size_t>(length));
    s.Buffer[length]=0; s.Size=length; s.Capacity=15; return s;
}
String Heap_Name(std::uintptr_t va, U64 length) {
    String s; s.Pointer=static_cast<char*>(game_stl::Game_New(32));
    std::memcpy(s.Pointer,(engine::saves::Dialog_Text(va)?engine::saves::Dialog_Text(va):reimpl::at<const char>(va)),static_cast<std::size_t>(length));
    s.Pointer[length]=0; s.Size=length; s.Capacity=31; return s;
}
void Copy_Wide(WString& out,const WString& in) { if(&out!=&in) leaf::Assign_Wide_Text_TC(&out,in.c_str(),in.Size); }
const std::string* Name_Arg(const String& s) { return reinterpret_cast<const std::string*>(&s); }
void Set_Summary_Text(String& name, WString& value) {
    WString copy=Empty_Wide(); leaf::Assign_Wide_Text_TC(&copy,value.c_str(),std::wcslen(value.c_str()));
    leaf::Set_Gadget_Text_NY(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<I32>(0x140a11bbc),Name_Arg(name),&copy);
    game_stl::Tidy(&name); game_stl::Tidy(&copy);
}
WString* Localized(std::uintptr_t key) { return static_cast<WString*>(leaf::Find_Localized_Text_UP(localization::Master_As<void>(),reimpl::at<const char>(key))); }

// Planet-summary globals and records, from 1400d6820/1400d9d00.
struct Faction { String Name; U8 Pad20[0x48]; WString Display_Name; U8 Pad88[0x2020]; U8 Playable; };
static_assert(offsetof(Faction,Display_Name)==0x68); static_assert(offsetof(Faction,Playable)==0x20a8);
static_assert(offsetof(Faction,Name)==0);
struct Player { U8 Pad00[0x4c]; I32 Id; U8 Pad50[0x18]; Faction* Side; float Credits; U8 Pad74[0x10]; U32 Tech; };
static_assert(offsetof(Player,Id)==0x4c); static_assert(offsetof(Player,Side)==0x68); static_assert(offsetof(Player,Credits)==0x70); static_assert(offsetof(Player,Tech)==0x84);
struct Planet { U8 Pad00[0x58]; I32 Owner; };
static_assert(offsetof(Planet,Owner)==0x58);
struct Filtered { U8 Pad00[8]; Planet** Items; I32 Count; };
static_assert(offsetof(Filtered,Items)==8); static_assert(offsetof(Filtered,Count)==0x10);
struct Summary_Context { void** Vtable; U8 Pad08[0x10]; void* Objects; U8 Pad20[0x7c]; U32 Era; };
static_assert(offsetof(Summary_Context,Objects)==0x18); static_assert(offsetof(Summary_Context,Era)==0x9c);
struct Count_Node { Count_Node* Left; Count_Node* Parent; Count_Node* Right; U8 Color; U8 Nil; U8 Pad1a[6]; Faction* Side; I32 Count; U8 Pad2c[4]; };
static_assert(offsetof(Count_Node,Nil)==0x19); static_assert(offsetof(Count_Node,Side)==0x20); static_assert(offsetof(Count_Node,Count)==0x28); static_assert(sizeof(Count_Node)==0x30);
static_assert(offsetof(Count_Node,Left)==0);static_assert(offsetof(Count_Node,Parent)==8);
static_assert(offsetof(Count_Node,Right)==0x10);static_assert(offsetof(Count_Node,Color)==0x18);
template<class N> N* Next_Node(N* n) {
    if(!n->Right->Nil) { n=n->Right; while(!n->Left->Nil) n=n->Left; return n; }
    auto* parent=n->Parent; while(!parent->Nil && n==parent->Right) {n=parent;parent=parent->Parent;} return parent;
}
struct Count_Tree { Count_Node* Head; U64 Size; };
struct Tree_Location { Count_Node* Parent; I32 Left; U32 Padding; };
static_assert(offsetof(Count_Tree,Head)==0);static_assert(offsetof(Count_Tree,Size)==8);
static_assert(offsetof(Tree_Location,Parent)==0);static_assert(offsetof(Tree_Location,Left)==8);
struct Player_List { Player** First; Player** Last; };
static_assert(offsetof(Player_List,First)==0);static_assert(offsetof(Player_List,Last)==8);
I32 Player_Count() { auto* p=::players::Primary_Field<Player_List>(); return static_cast<I32>(p->Last-p->First); }
Player* Find_Player(I32 id) { return ::players::Native_Index_Lookup<Player*(*)(void*,I32)>()(::players::Primary_Field<void>(),id); }
auto& Planets() { return *reimpl::at<game_stl::Vector<void*>>(0x140a620e0); }
void Close_Summary() { leaf::Close_Data_Chart_Dialog(); }
void Refresh_Edit_Caret(void* self) { held::Refresh_Edit_Caret_HELD(self); }
// The former held caret body now uses the bounded native editbox owner.
}

namespace leaf {
// Rule 15: all return paths carry residual call/loop temporaries.
void Refresh_Planet_Summary_Page_ACW() {
    auto& page=*reimpl::at<I32>(0x140a620d8);
    if(page==-1) return;
    auto& pages=*reimpl::at<I32>(0x140a620d4);
    WString text=Empty_Wide();
    Format_Wide_String_TZ(&text,reimpl::at<const wchar_t>(0x1408165e0),page+1,pages);
    WString copy=Empty_Wide(); Assign_Wide_Text_TC(&copy,text.c_str(),std::wcslen(text.c_str()));
    String name=Inline_Name(0x1408165f0,15);
    void* color=engine::graphics::Palette_Color(1);
    Set_Gadget_Text_Color_By_Name_BS(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<I32>(0x140a11bbc),Name_Arg(name),reinterpret_cast<const std::wstring*>(&copy),static_cast<float*>(color));
    game_stl::Tidy(&name); game_stl::Tidy(&copy);
    const bool multiple=pages>1;
    name=Inline_Name(0x1408165f0,15);
    Set_Gadget_Visible_NY(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<I32>(0x140a11bbc),Name_Arg(name),multiple);
    game_stl::Tidy(&name);
    name=Inline_Name(0x140816600,15);
    Set_Gadget_Visible_NY(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<I32>(0x140a11bbc),Name_Arg(name),multiple&&page>0);
    game_stl::Tidy(&name);
    name=Inline_Name(0x140816610,15);
    Set_Gadget_Visible_NY(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<I32>(0x140a11bbc),Name_Arg(name),multiple&&page<pages-1);
    game_stl::Tidy(&name);
    const I32 start=page*7;
    const I32 limit=start+7<0?0:std::min(start+7,static_cast<I32>(Planets().Last-Planets().First));
    for(I32 i=0;i<7;++i) Set_Planet_Summary_Visible_UM(i,0);
    Replace_Ref(*reimpl::at<void*>(0x140a62100),engine::graphics::Create_Render_Target(128,128));
    Replace_Ref(*reimpl::at<void*>(0x140a620f8),engine::graphics::Create_Depth_Buffer(128,128));
    I32 row=0;
    for(std::int64_t i=start;i<limit;++i,++row) {
        Set_Planet_Summary_Visible_UM(row,1);
        held::Populate_Planet_Summary_Row_HELD(static_cast<GameObjectClass*>(Planets().First[i]),row);
    }
    auto& target=*reimpl::at<void*>(0x140a62100); if(target) {Release(target);target=nullptr;}
    auto& depth=*reimpl::at<void*>(0x140a620f8); if(depth) {Release(depth);depth=nullptr;}
    game_stl::Tidy(&text);
}
REIMPL_REPLACE(0x1400d9d00, leaf::Refresh_Planet_Summary_Page_ACW);

void Rebuild_Planet_Summary_ACW(void* raw) {
    if(!raw) return;
    auto* context=static_cast<Summary_Context*>(raw);
    float point[3]={0,0,0};
    auto* filtered=static_cast<Filtered*>(Filter_Objects_KX(context->Objects,3,-1,-1,point,0.0f,0x7fffffff,-1));
    auto* current=static_cast<Player*>(Current_Pointer(::players::Primary_Field<void>()));
    const I32 player=current->Id;
    Planets().Last=Planets().First;
    Count_Tree tree; tree.Size=0; tree.Head=static_cast<Count_Node*>(game_stl::Game_New(0x30));
    tree.Head->Left=tree.Head;tree.Head->Parent=tree.Head;tree.Head->Right=tree.Head;tree.Head->Color=1;tree.Head->Nil=1;
    for(I32 i=0;i<filtered->Count;++i) {
        auto* planet=filtered->Items[i];
        auto* owner=Find_Player(planet->Owner);
        auto* faction=owner?owner->Side:nullptr;
        if(faction->Playable) {
            auto* node=tree.Head->Parent;auto* bound=tree.Head;Tree_Location location{node,0,0};
            const U64 length=faction->Name.Size;
            while(!node->Nil) {
                location.Parent=node;
                const U64 keylength=node->Side->Name.Size;
                const int cmp=std::memcmp(node->Side->Name.c_str(),faction->Name.c_str(),static_cast<std::size_t>(std::min(keylength,length)));
                if(cmp>0 || (cmp==0&&keylength>=length)) {bound=node;location.Left=1;node=node->Left;}
                else {location.Left=0;node=node->Right;}
            }
            if(!bound->Nil&&!String_Less_IY(faction,bound->Side)) ++bound->Count;
            else {
                if(tree.Size==0x555555555555555ULL) Throw_Vector_Too_Long_RZ();
                auto* fresh=static_cast<Count_Node*>(game_stl::Game_New(0x30));
                fresh->Side=faction;fresh->Count=1;fresh->Left=tree.Head;fresh->Parent=tree.Head;fresh->Right=tree.Head;fresh->Color=0;fresh->Nil=0;
                Insert_Tree_Node_QI(&tree,&location,fresh);
            }
        }
        if(planet->Owner==player) {
            if(Planets().Last==Planets().End) {void* value=planet;Insert_Qword_Vector_TB(&Planets(),Planets().Last,reinterpret_cast<const U64*>(&value));}
            else *Planets().Last++=planet;
        }
    }
    WString text=Empty_Wide(); Assign_Wide_Text_TC(&text,L"",0);
    const float credits=current->Credits;
    const U32 era=tiny::Get_Dword_Field<0>(&context->Era);
    auto* label=Localized(0x140816500);
    Format_Wide_String_TZ(&text,reimpl::at<const wchar_t>(0x140816518),label->c_str(),era);
    auto name=Heap_Name(0x140816528,19);Set_Summary_Text(name,text);
    label=Localized(0x140816540);
    Format_Wide_String_TZ(&text,reimpl::at<const wchar_t>(0x140816560),label->c_str(),static_cast<double>(credits));
    name=Heap_Name(0x140816570,19);Set_Summary_Text(name,text);
    I32 row=0;
    for(auto* n=tree.Head->Left;n!=tree.Head&&row<2;n=Next_Node(n),++row) {
        U32 tech=0;
        for(I32 i=0;i<Player_Count();++i) {auto* p=Find_Player(i);if(p->Side==n->Side) {tech=p->Tech;break;}}
        auto* techlabel=Localized(0x140816588);const wchar_t* techtext=techlabel->c_str();
        auto* planetlabel=Localized(0x140816598);
        Format_Wide_String_TZ(&text,reimpl::at<const wchar_t>(0x1408165a8),n->Side->Display_Name.c_str(),planetlabel->c_str(),n->Count,techtext,tech);
        char buffer[280];Format_Narrow_Unbounded_Flagged_IY(buffer,"IDC_STATIC_SUMMARY%d",row);
        game_stl::Construct_Empty(&name);Assign_String_TA(&name,buffer,std::strlen(buffer));Set_Summary_Text(name,text);
    }
    Sort_Wide_Name_Pointers_VP(Planets().First,Planets().Last,Planets().Last-Planets().First,static_cast<U8>(reinterpret_cast<std::uintptr_t>(raw)));
    const U64 count=static_cast<U64>(Planets().Last-Planets().First);
    const I32 pages=static_cast<I32>(count/7+(count%7!=0));*reimpl::at<I32>(0x140a620d4)=pages;
    if(*reimpl::at<I32>(0x140a620d8)>=pages) *reimpl::at<I32>(0x140a620d8)=pages-1;
    Refresh_Planet_Summary_Page_ACW(); game_stl::Tidy(&text);
    auto* node=tree.Head->Parent;
    while(!node->Nil) {reimpl::original<void(*)(void*,void*,void*)>(0x14006c2e0)(&tree,&tree,node->Right);auto* left=node->Left;game_stl::Game_Delete(node,0x30);node=left;}
    game_stl::Game_Delete(tree.Head,0x30);
}
REIMPL_REPLACE(0x1400d6820, leaf::Rebuild_Planet_Summary_ACW);

void Update_Planet_Summary_ACW(void* context,I32 frame) {
    if(!*reimpl::at<U8>(0x140a620d0)||!context) return;
    // Signature from call site 1400d67d0: RCX=context, EDX=entry frame.
    if(Slot<I32(*)(void*,I32)>(context,28)(context,frame)) {Close_Summary();return;}
    const I32 elapsed=static_cast<I32>(static_cast<U32>(frame)-*reimpl::at<U32>(0x140a620dc));
    if(elapsed>=*engine::simulation::Synchronizer_Field<I32,0x20>()) {*reimpl::at<I32>(0x140a620dc)=frame;Rebuild_Planet_Summary_ACW(context);}
}
REIMPL_REPLACE(0x1400d67b0, leaf::Update_Planet_Summary_ACW);
}

namespace {
// GUIGadgetEditboxClass / GUIGadgetIMEEditboxClass. Fields evidenced by
// 1401e5e90, 1401e7640, 1401e6c90 and the IME destructor (RTTI 140850bb8).
struct Style {
    U8 Pad00[0xb8]; float X; float Y; U8 Padc0[0x28]; void (*Notify)(void*);
    U8 Padf0[0x48]; float Scale;
};
static_assert(offsetof(Style,X)==0xb8);static_assert(offsetof(Style,Y)==0xbc);
static_assert(offsetof(Style,Notify)==0xe8);static_assert(offsetof(Style,Scale)==0x138);
struct Renderer { void** Vtable; U8 Pad08[0xc0]; };
static_assert(sizeof(Renderer)==0xc8);
struct Caret { void** Vtable; U8 Pad08[0x38]; };
static_assert(sizeof(Caret)==0x40);
struct Draw_Record { U8 Data[0x90]; };
struct Edit {
    void** Vtable; U8 Pad08[8]; String Name;
    U8 Pad30[0x14]; float X; float Y; float Width; float Height;
    U8 Pad54[0x24]; U8 Enabled; U8 Pad79[7]; Style* Owner;
    U8 Pad88[0xa]; U8 Focus; U8 Pad93[0x25]; void* Font;
    U8 Padc0[4]; float Color[4]; float Shadow[4]; U8 Image; U8 Font_Flag; U8 Pade6[0xa];
    WString Text; U8 Pad110[4]; I32 Cursor; U8 Blink; U8 Pad119[3]; I32 Blink_Frame;
    I32 Maximum; U8 Pad124[4]; U8 Undefined_Key; U8 Flag129; U8 Flag12a; U8 Allow_Scroll; U8 Filename; U8 Pad12d[3];
    I32 First_Visible; I32 Last_Visible; U8 Password; U8 Pad139[7]; WString Display;
    game_stl::Vector<Draw_Record> Draws; Renderer Text_Renderer; Caret Cursor_Renderer;
    float Margin; U8 Pad284[4]; I32 Alignment; U8 Pad28c[4]; U8 IME_Active; U8 Pad291[7];
    U8 Script_String[0x2c]; U32 Hook_Origin; U8 Pad2c8[8]; U32 Composition_Offset; U8 Pad2d4[4];
    U8 Draw2d8[0x40]; U8 Draw318[0x40]; U8 Draw358[0x40]; U8 Draw398[0x40];
    U8 Vector3d8[0x18]; U8 Vector3f0[0x18]; U8 Vector408[0x18];
};
#define CHECK_EDIT(field,offset) static_assert(offsetof(Edit,field)==offset)
CHECK_EDIT(Name,0x10);CHECK_EDIT(X,0x44);CHECK_EDIT(Y,0x48);CHECK_EDIT(Width,0x4c);CHECK_EDIT(Height,0x50);
CHECK_EDIT(Enabled,0x78);CHECK_EDIT(Owner,0x80);CHECK_EDIT(Focus,0x92);CHECK_EDIT(Font,0xb8);
CHECK_EDIT(Color,0xc4);CHECK_EDIT(Shadow,0xd4);CHECK_EDIT(Image,0xe4);CHECK_EDIT(Font_Flag,0xe5);
CHECK_EDIT(Text,0xf0);CHECK_EDIT(Cursor,0x114);CHECK_EDIT(Blink,0x118);CHECK_EDIT(Blink_Frame,0x11c);
CHECK_EDIT(Maximum,0x120);CHECK_EDIT(Undefined_Key,0x128);CHECK_EDIT(Flag129,0x129);CHECK_EDIT(Flag12a,0x12a);
CHECK_EDIT(Allow_Scroll,0x12b);CHECK_EDIT(Filename,0x12c);CHECK_EDIT(First_Visible,0x130);CHECK_EDIT(Last_Visible,0x134);
CHECK_EDIT(Password,0x138);CHECK_EDIT(Display,0x140);CHECK_EDIT(Draws,0x160);CHECK_EDIT(Text_Renderer,0x178);
CHECK_EDIT(Cursor_Renderer,0x240);CHECK_EDIT(Margin,0x280);CHECK_EDIT(Alignment,0x288);CHECK_EDIT(IME_Active,0x290);
CHECK_EDIT(Script_String,0x298);CHECK_EDIT(Hook_Origin,0x2c4);CHECK_EDIT(Composition_Offset,0x2d0);
CHECK_EDIT(Draw2d8,0x2d8);CHECK_EDIT(Draw318,0x318);CHECK_EDIT(Draw358,0x358);CHECK_EDIT(Draw398,0x398);
CHECK_EDIT(Vector3d8,0x3d8);CHECK_EDIT(Vector3f0,0x3f0);CHECK_EDIT(Vector408,0x408);
#undef CHECK_EDIT
#pragma pack(push,1)
struct GUI_Event {
    I32 Type; U32 Padding04; String Name; U8 Flag; U8 Pad29[3]; U64 Value2c; U64 Value34; U32 Pad3c;
    WString Text; U64 Extra[2];
};
struct Input_Message {
    I32 Type; U64 Value04; U8 Flag; U8 Pad0d[3]; U32 Code; U32 Value14; U32 Value18; U32 Pad1c; WString Text;
};
#pragma pack(pop)
static_assert(offsetof(GUI_Event,Name)==8);static_assert(offsetof(GUI_Event,Flag)==0x28);
static_assert(offsetof(GUI_Event,Type)==0);static_assert(offsetof(Input_Message,Type)==0);
static_assert(offsetof(Input_Message,Value04)==4);static_assert(offsetof(Input_Message,Value14)==0x14);static_assert(offsetof(Input_Message,Value18)==0x18);
static_assert(offsetof(GUI_Event,Value2c)==0x2c);static_assert(offsetof(GUI_Event,Value34)==0x34);
static_assert(offsetof(GUI_Event,Text)==0x40);static_assert(offsetof(GUI_Event,Extra)==0x60);static_assert(sizeof(GUI_Event)==0x70);
static_assert(offsetof(Input_Message,Flag)==0xc);static_assert(offsetof(Input_Message,Code)==0x10);
static_assert(offsetof(Input_Message,Text)==0x20);static_assert(sizeof(Input_Message)==0x40);
float Measure(Edit* edit,WString* text) {return leaf_f::Measure_Text_Width_Ratio(reinterpret_cast<std::wstring*>(text),edit->Font,edit->Font_Flag);}
// GUIGadgetEditboxClass / GUIGadgetIMEEditboxClass slot 27:
// implementations 1401e6c90 / 1401f69c0 read only RCX and return void
// (rule 15). This also covers 1401e7786 paths without a preceding call.
void Refresh_Edit(Edit* e) {Slot<void(*)(void*)>(e,27)(e);}
// Slot 25: 1401e5150 / 1401f42d0 read only RCX; rule 15 returns.
void Edit_Changed(Edit* e) {Slot<void(*)(void*)>(e,25)(e);}
void Notify_Edit(Edit* e,I32 kind) {
    GUI_Event event{};engine::ui::Control_Message_Guard owned(event.Name,event.Text);event.Type=kind;
    leaf::Assign_String_TA(&event.Name,e->Name.c_str(),e->Name.Size);Copy_Wide(event.Text,e->Text);
    engine::ui::Notify_Control(e->Owner,&event);
}
void* Window() {return *engine::ime::State_Alias<void*>(engine::ime::Shared_State().Window);}
// IME callback table initialized by the game's IME setup. Signatures from
// 1401f450f/1401f4547 (RCX window, RDX context), 1401f4562 (RCX window)
// and 1401f458b (RCX window, RDX returned context); returns unused except RAX at 4562.
void Associate_IME(void* window,void* context) {
    engine::ime::Associate_Context(window,context);
}
void* Query_IME(void* window) {
    return engine::ime::Get_Context(window);
}
void Release_IME(void* window,void* context) {
    engine::ime::Release_Context(window,context);
}
}

namespace leaf {
// Rule 15: event handlers return only residual values.
void Handle_Edit_Character_ACW(void* raw,void* message) {
    auto* e=static_cast<Edit*>(raw);auto* m=static_cast<Input_Message*>(message);
    if(!(e->Maximum==-1||(e->Maximum>0&&static_cast<I32>(e->Text.Size)<e->Maximum))) return;
    if(!std::iswctype(static_cast<wint_t>(static_cast<std::uint16_t>(m->Code)),0x117)&&m->Code!=32) return;
    if(e->Filename) {
        // Byte/table pairs at 1401e6820/1401e6818 decoded from the image.
        switch(static_cast<std::int8_t>(m->Code)) {
        case 0x22:case 0x25:case 0x2a:case 0x2e:case 0x2f:case 0x3a:case 0x3c:case 0x3e:case 0x3f:case 0x5c:case 0x7c:return;
        default:break;
        }
    }
    if(Insert_Edit_Control_Character_UI(e,static_cast<char>(m->Code))) {Refresh_Edit(e);Refresh_Edit_Caret(e);Edit_Changed(e);}
}
REIMPL_REPLACE(0x1401e6770, leaf::Handle_Edit_Character_ACW);

void Set_Edit_Text_ACW(void* raw,void* source) {engine::ui::Set_Editbox_Text(raw,source);}
REIMPL_REPLACE(0x1401e7640, leaf::Set_Edit_Text_ACW);

void Handle_Edit_Event_ACW(void* raw,void* message) {
    auto* e=static_cast<Edit*>(raw);auto* m=static_cast<Input_Message*>(message);
    switch(m->Type) {
    case 0x19:
        // Signature from 1401e5ebb: RCX=self, RDX=&message.Text.
        Slot<void(*)(void*,void*)>(e,20)(e,&m->Text);
        e->Blink=1;e->Blink_Frame=15;if(!e->Undefined_Key)e->Undefined_Key=m->Flag;return;
    case 0: {
        if(e->Enabled!=1)return;
        // Signature from 1401e5f03: RCX=self, incoming RDX=message.
        Slot<void(*)(void*,void*)>(e,25)(e,m);
        engine::ui::Play_Control_Sound("GUI_Common_Dialog_Button_Press");return;
    }
    case 0x12:
        if(e->Enabled==1) {
            // Signature from 1401e5fc7: RCX=self, incoming RDX=message.
            Slot<void(*)(void*,void*)>(e,26)(e,m);
        } return;
    case 0x11:
        if(e->Enabled!=1)return;
        // Signature from 1401e5fe8: RCX=self, incoming RDX=message.
        Slot<void(*)(void*,void*)>(e,25)(e,m);
        e->Cursor=static_cast<I32>(e->Text.Size);Refresh_Edit(e);Refresh_Edit_Caret(e);Notify_Edit(e,0x10);return;
    case 0xe:
        // Signature from 1401e620a: RCX=self, incoming RDX=message.
        Slot<void(*)(void*,void*)>(e,27)(e,m);Refresh_Edit_Caret(e);return;
    case 0xd:
        if(e->Focus!=1||e->Enabled!=1)return;
        // Signature from 1401e61b5/1401e61bd: RCX=self, RDX=message.
        Slot<void(*)(void*,void*)>(e,e->Undefined_Key?30:29)(e,m);return;
    case 0xc:
        if(e->Focus!=1||e->Enabled!=1||e->Undefined_Key)return;
        // Signature from 1401e61e5: RCX=self, RDX=message.
        Slot<void(*)(void*,void*)>(e,28)(e,m);return;
    case 0x1c:e->Undefined_Key=m->Flag;e->Flag129=1;e->Flag12a=1;return;
    default:return;
    }
}
REIMPL_REPLACE(0x1401e5e90, leaf::Handle_Edit_Event_ACW);

void Handle_Edit_Key_ACW(void* raw,void* message) {
    auto* e=static_cast<Edit*>(raw);auto* m=static_cast<Input_Message*>(message);
    const I32 length=static_cast<I32>(e->Text.Size);
    // Jump table 1401e653c, byte selectors 1401e6560.
    switch(m->Code) {
    case 9:Focus_Next_Edit_Gadget_NK(e->Owner,e);return;
    case 13:
        e->Focus=0;
        // Signature from 1401e639e: RCX=self, RDX is jump-target scratch.
        Slot<void(*)(void*)>(e,26)(e);Notify_Edit(e,6);return;
    case 0x25:if(length<=0||e->Cursor<=0)return;--e->Cursor;break;
    case 0x27:if(length<=0||e->Cursor>=length)return;++e->Cursor;break;
    case 0x24:if(length<=0)return;e->Cursor=0;break;
    case 0x23:if(length<=0)return;e->Cursor=length;break;
    case 8:case 0x2e: {
        if(length<=0)return;
        bool erase=false;
        if(m->Code==8) {if(e->Cursor!=0){--e->Cursor;erase=true;}}
        else erase=e->Cursor!=length;
        if(erase) {
            void* next; Erase_One_WChar_At(&e->Text,&next,const_cast<wchar_t*>(e->Text.c_str())+e->Cursor);
            if(e->Text.Size==0)e->Cursor=0;
        }
        break;
    }
    default:return;
    }
    Refresh_Edit(e);Refresh_Edit_Caret(e);Edit_Changed(e);
}
REIMPL_REPLACE(0x1401e6240, leaf::Handle_Edit_Key_ACW);

void Handle_IME_Edit_Event_ACW(void* raw,void* message) {
    auto* e=static_cast<Edit*>(raw);auto* m=static_cast<Input_Message*>(message);void* window=Window();
    if(m->Type==0x12) {
        e->IME_Active=0;Complete_IME_Composition_ACE(e,window,0);Layout_Edit_Renderers_ABS(e);Associate_IME(window,nullptr);
        Handle_Edit_Event_ACW(e,m);return;
    }
    if(m->Type!=0x11) {if(m->Type!=0&&m->Type!=0xd)Handle_Edit_Event_ACW(e,m);return;}
    if(e->Enabled!=1){Handle_Edit_Event_ACW(e,m);return;}
    e->IME_Active=1;
    if(*engine::ime::State_Alias<U8>(engine::ime::Shared_State().Enabled)) {Associate_IME(window,*engine::ime::State_Alias<void*>(engine::ime::Shared_State().Borrowed_Context));Update_IME_Status_PN(window);}
    else Associate_IME(window,nullptr);
    void* context=Query_IME(window);
    if(context) {if(!*engine::ime::State_Alias<U8>(engine::ime::Shared_State().Enabled))*engine::ime::State_Alias<U32>(engine::ime::Shared_State().Status)=0;Release_IME(window,context);Update_IME_Status_PN(window);}
    Update_Hook_Origin_KW(e,e->Hook_Origin,0);Layout_Edit_Renderers_ABS(e);e->Blink_Frame=15;
    // Signature from 1401f45c2: RCX=self; remaining volatile arguments undefined.
    Edit_Changed(e);Notify_Edit(e,0x10);
}
REIMPL_REPLACE(0x1401f44c0, leaf::Handle_IME_Edit_Event_ACW);

void Destroy_IME_Edit_ACW(void* raw) {
    auto* e=static_cast<Edit*>(raw);e->Vtable=engine::ui::IME_Editbox_Table();
    struct Unregister {void* Object;~Unregister(){engine::ime::Remove(Object);}} unregister{raw};
    Input_Message event{};event.Type=0x12;event.Text=Empty_Wide();
    struct Text_Guard {WString& Text;~Text_Guard(){game_stl::Tidy(&Text);}} guard{event.Text};
    try {
        void* window=Window();e->IME_Active=0;Complete_IME_Composition_ACE(e,window,0);Layout_Edit_Renderers_ABS(e);Associate_IME(window,nullptr);
        Handle_Edit_Event_ACW(e,&event);
        engine::ui::Release_IME_Editbox_Members(raw);
    } catch(...) {e->Vtable=engine::ui::IME_Editbox_Table();throw;}
}

REIMPL_REPLACE(0x1401f3280, leaf::Destroy_IME_Edit_ACW);

void Layout_Edit_Text_ACW(void* raw) {engine::ui::Layout_Editbox_Text(raw);}
REIMPL_REPLACE(0x1401e6c90, leaf::Layout_Edit_Text_ACW);

void Refresh_IME_Edit_Text_ACW(void* raw) {
    auto* e=static_cast<Edit*>(raw);
    void* context=Query_IME(Window());engine::ime::Owned_Context_Lease lease(Window(),context);
    const auto* composition=*reinterpret_cast<const wchar_t* const*>(e->Script_String);
    if(!context) {Assign_Wide_Text_TC(&e->Text,composition,std::wcslen(composition));Layout_Edit_Text_ACW(e);return;}
    WString text=Empty_Wide();struct Text_Guard{WString& Text;~Text_Guard(){game_stl::Tidy(&Text);}} guard{text};Assign_Wide_Text_TC(&text,composition,std::wcslen(composition));
    e->Text.Size=0;const_cast<wchar_t*>(e->Text.c_str())[0]=0;
    Update_Hook_Origin_KW(e,e->Hook_Origin,0);
    const float pixels=static_cast<float>(Read_First_Of_Zeroed_Pair());Read_Second_Of_Zeroed_Pair();
    U32 origin;Forward_To_Global_Hook_KW_Entry(e->Script_String,e->Composition_Offset,0,&origin);
    const float width=(e->Width-(e->Margin+e->Margin))*pixels;
    U32 index=e->Composition_Offset;
    while(static_cast<U64>(index)<text.Size) {
        U32 right;Forward_To_Global_Hook_KW_Entry(e->Script_String,index,1,&right);
        if(static_cast<float>(static_cast<I32>(right))>(static_cast<float>(static_cast<I32>(origin))+width)-3.0f)break; // 1408007d8
        const wchar_t c=text.c_str()[index];
        const U64 old_size=e->Text.Size,capacity=e->Text.Capacity;
        if(old_size<capacity) {e->Text.Size=old_size+1;auto* data=const_cast<wchar_t*>(e->Text.c_str());data[old_size+1]=0;data[old_size]=c;}
        else {
            constexpr U64 maximum=0x7ffffffffffffffeULL;
            if(maximum-old_size<1)Throw_Vector_Too_Long_RW();
            U64 grown=(old_size+1)|7;
            if(grown>maximum||capacity>maximum-(capacity>>1))grown=maximum;
            else grown=std::max(grown,capacity+(capacity>>1));
            auto* data=static_cast<wchar_t*>(Allocate_Count_Wchars_IY(&e->Text,grown+1));
            const auto* old=e->Text.c_str();e->Text.Size=old_size+1;e->Text.Capacity=grown;
            std::memmove(data,old,static_cast<std::size_t>(old_size*2));data[old_size]=c;data[old_size+1]=0;
            if(capacity>=8)game_stl::Deallocate_Bytes(const_cast<wchar_t*>(old),(capacity+1)*2);
            e->Text.Pointer=data;
        }
        ++index;
    }
    Layout_Edit_Text_ACW(e);
}
REIMPL_REPLACE(0x1401f69c0, leaf::Refresh_IME_Edit_Text_ACW);
}

namespace {
// Movement status / Lua target records; original names unknown. Layouts
// follow 140738f80. The target type descriptor is a linked base-type chain.
struct Type_Link { void* Name; Type_Link* Base; };
static_assert(offsetof(Type_Link,Base)==8);
struct Movement_Target { U8 Pad00[0x38]; U8 Signal; };
static_assert(offsetof(Movement_Target,Signal)==0x38);
struct Movement_Status {
    U8 Pad00[0x30]; U8 Listener[0x10]; U8 Failed; U8 Flag; U8 Option;
    U8 Pad43[0xd]; Movement_Target* Target; U8 Pad58[8]; float X; U32 Y; U32 Z;
};
static_assert(offsetof(Movement_Status,Listener)==0x30);static_assert(offsetof(Movement_Status,Failed)==0x40);
static_assert(offsetof(Movement_Status,Flag)==0x41);static_assert(offsetof(Movement_Status,Option)==0x42);
static_assert(offsetof(Movement_Status,Target)==0x50);static_assert(offsetof(Movement_Status,X)==0x60);
static_assert(offsetof(Movement_Status,Y)==0x64);static_assert(offsetof(Movement_Status,Z)==0x68);
struct Movement_Task { U8 Pad00[0x38]; void* Object; };
static_assert(offsetof(Movement_Task,Object)==0x38);
// Mode overlay list/tree, from 140365a80. Linked payloads point at the
// embedded member at GameObject+0x18, rather than at the complete object.
struct Overlay_Link { void* Previous; Overlay_Link* Next; U8 Pad10[8]; void* Object_Member; };
static_assert(offsetof(Overlay_Link,Next)==8);static_assert(offsetof(Overlay_Link,Object_Member)==0x18);
struct Overlay_Object { U8 Pad00[0x18]; U8 Member; };
static_assert(offsetof(Overlay_Object,Member)==0x18);
struct Overlay_Registry { U8 Pad00[0x260]; Overlay_Link Sentinel; };
static_assert(offsetof(Overlay_Registry,Sentinel)==0x260);
struct Overlay_Record { void* Render; U8 Pad08[0x20]; GameObjectTypeClass* Type; I32 Player; U8 Enabled; };
static_assert(offsetof(Overlay_Record,Render)==0);static_assert(offsetof(Overlay_Record,Type)==0x28);
static_assert(offsetof(Overlay_Record,Player)==0x30);static_assert(offsetof(Overlay_Record,Enabled)==0x34);
struct Overlay_Node { Overlay_Node* Left; Overlay_Node* Parent; Overlay_Node* Right; U8 Color; U8 Nil; U8 Pad1a[0xe]; Overlay_Record* Record; };
static_assert(offsetof(Overlay_Node,Left)==0);static_assert(offsetof(Overlay_Node,Parent)==8);
static_assert(offsetof(Overlay_Node,Right)==0x10);static_assert(offsetof(Overlay_Node,Nil)==0x19);static_assert(offsetof(Overlay_Node,Record)==0x28);
struct Overlay_Tree { Overlay_Node* Head; };
static_assert(offsetof(Overlay_Tree,Head)==0);
struct Overlay_Mode { void** Vtable; U8 Pad08[0x10]; Overlay_Registry* Registry; U8 Pad20[0x70]; void* Corners;
    U8 Pad98[0x100]; void** Grids; U8 Pad1a0[0x100]; Overlay_Tree* Overlays; };
static_assert(offsetof(Overlay_Mode,Registry)==0x18);static_assert(offsetof(Overlay_Mode,Corners)==0x90);
static_assert(offsetof(Overlay_Mode,Grids)==0x198);static_assert(offsetof(Overlay_Mode,Overlays)==0x2a0);
// Ship history / name storage, from 1403c2440 (GameObjectClass fields).
struct Ship_Data { U8 Pad00[0x40]; WString Name; };
static_assert(offsetof(Ship_Data,Name)==0x40);
struct Ship_History { U8 Pad00[0x20]; void* Previous; };
static_assert(offsetof(Ship_History,Previous)==0x20);
struct Ship_Object { U8 Pad00[0x54]; U32 Id; U8 Pad58[0x58]; Ship_Data* Data;
    U8 Padb8[0x1e0]; GameObjectTypeClass* Type; U8 Pad2a0[0x18]; Ship_History* History; };
static_assert(offsetof(Ship_Object,Id)==0x54);static_assert(offsetof(Ship_Object,Data)==0xb0);
static_assert(offsetof(Ship_Object,Type)==0x298);static_assert(offsetof(Ship_Object,History)==0x2b8);
struct Ship_Mode { U8 Pad00[0x18]; void* Registry; };
static_assert(offsetof(Ship_Mode,Registry)==0x18);
}

namespace leaf {
// Rule 15: no deliberate return value, including the failure path.
void Initialize_Target_Movement_ACW(void* raw,void* target,void* task,U8 flag,U8 option,U32 category,float x,U32 y,U32 z) {
    auto* self=static_cast<Movement_Status*>(raw);auto* owner=static_cast<Movement_Task*>(task);
    Type_Link* type=nullptr;
    // Signature from call site 140738fad: RCX=target, entry RDX=target,
    // R8=task and R9B=flag remain defined before the first call.
    if(target)type=Slot<Type_Link*(*)(void*,void*,void*,U8)>(target,4)(target,target,task,flag);
    while(type&&!engine::lua::Type_Matches(type,0x140a441e0))type=type->Base;
    if(!type){self->Failed=1;return;}
    Set_Ref_Field_28(self,target);
    // Signature from 140738fee: only RCX=task.Object is defined.
    auto* object=Slot<Movement_Target*(*)(void*)>(owner->Object,6)(owner->Object);
    if(self->Target!=object) {
        if(self->Target)Release(self->Target);
        self->Target=object;if(object)AddRef(object);
    }
    self->Option=option;self->Y=y;self->Z=z;self->X=x;
    if(self->Target) {
        self->Flag=flag;
        auto* first_target=self->Target;
        void* generator=statics::Signal_Generator();
        Attach_Signal_If_Present_QP(generator,&first_target->Signal,self->Listener,0x1a);
        auto* signal=self->Target?&self->Target->Signal:nullptr;
        Attach_Signal_If_Present_QP(statics::Signal_Generator(),signal,self->Listener,0x10);
        Move_Selected_Behaviors_AAE(self,self->Target,1,category);
    } else {
        // Signature from 1407390c9: only RCX=task.Object is defined.
        const void* point=Slot<const void*(*)(void*)>(owner->Object,13)(owner->Object);
        Move_Selected_Objects_ZU(self,point,1);
    }
}
REIMPL_REPLACE(0x140738f80, leaf::Initialize_Target_Movement_ACW);

void Queue_Mode_Overlays_ACW(void* raw) {
    if(*engine::ui::Input_Disable_Count_Field<I32>())return;
    auto* self=static_cast<Overlay_Mode*>(raw);void* grid=nullptr;
    if(self->Grids)grid=self->Grids[Current_Pointer_Field_4C(::players::Primary_Field<void>())];
    // Signature from 140365acd: RCX=self; remaining arguments volatile.
    Slot<void(*)(void*)>(self,61)(self);
    if(Set_Minimap_Visible_Corners_WW(engine::graphics::Radar_Field<void,0x0>(),self->Corners,grid,1)) {
        auto* sentinel=&self->Registry->Sentinel;
        for(auto* n=sentinel->Next;n!=sentinel;n=n->Next) {
            auto* object=n->Object_Member?reinterpret_cast<GameObjectClass*>(static_cast<U8*>(n->Object_Member)-offsetof(Overlay_Object,Member)):nullptr;
            if(object)held::Queue_Game_Object_Overlay_HELD(object);
        }
        if(auto* tree=self->Overlays) {
            for(auto* n=tree->Head->Left;n!=tree->Head;n=Next_Node(n)) {
                auto* record=n->Record;
                if(record&&record->Enabled&&record->Render) {
                    void* render=record->Render;
                    // Signature from 140365b70: RCX=render only.
                    AddRef(render);held::Queue_Object_Type_Overlay_HELD(record->Type,record->Player,&render);
                }
            }
        }
    }
    leaf_ex::Forward_First_Pointer_If_Enabled(engine::graphics::Radar_Field<void,0x0>());
}
REIMPL_REPLACE(0x140365a80, leaf::Queue_Mode_Overlays_ACW);

// Native implementation in game/net/nat_utility.cpp.

void Assign_Object_Ship_Name_ACW(std::uintptr_t,void* raw) {
    auto* object=static_cast<Ship_Object*>(raw);auto* destination=object->Data;WString* source=nullptr;
    if(object->Id!=0x3fffff) {
        auto* mode=static_cast<Ship_Mode*>(leaf_c::Item_After_Match(engine::modes::Manager_Field<leaf_c::PointerArrayOwner,0x0>(),object->History->Previous));
        if(mode) {
            auto* previous=static_cast<Ship_Object*>(collision::Find_Object_By_Id(mode->Registry,object->Id));
            if(previous&&previous->Data&&previous->Data->Name.Size)source=&previous->Data->Name;
        }
    }
    if(!source) {
        auto* type=object->Type;auto* manager=::players::ship_names::Get();
        source=static_cast<WString*>(held::Get_Next_Ship_Name_HELD(manager,type));if(!source)return;
    }
    auto& name=destination->Name;if(&name==source)return;
    const wchar_t* data=source->c_str();const U64 size=source->Size,capacity=name.Capacity;
    if(size<=capacity) {name.Size=size;auto* out=const_cast<wchar_t*>(name.c_str());std::memmove(out,data,static_cast<std::size_t>(size*2));out[size]=0;}
    else {
        constexpr U64 maximum=0x7ffffffffffffffeULL;if(size>maximum)Throw_Vector_Too_Long_RW();
        U64 grown=size|7;
        if(grown>maximum||capacity>maximum-(capacity>>1))grown=maximum;
        else grown=std::max(grown,capacity+(capacity>>1));
        auto* out=static_cast<wchar_t*>(Allocate_Count_Wchars_IY(&name,grown+1));
        name.Capacity=grown;name.Size=size;std::memmove(out,data,static_cast<std::size_t>(size*2));out[size]=0;
        if(capacity>=8)game_stl::Deallocate_Bytes(name.Pointer,(capacity+1)*2);name.Pointer=out;
    }
}
REIMPL_REPLACE(0x1403c2440, leaf::Assign_Object_Ship_Name_ACW);
}

namespace {
bool Event_Name(const GUI_Event* event,std::uintptr_t va,U64 size) {
    return event->Name.Size==size&&!std::memcmp(event->Name.c_str(),(engine::saves::Dialog_Text(va)?engine::saves::Dialog_Text(va):reimpl::at<const char>(va)),static_cast<std::size_t>(size));
}
// These comparisons were immediate qword/dword/word byte constants in the
// original, rather than references to image strings.
bool Immediate_Name(const GUI_Event* event,const char* text,U64 size) {
    return event->Name.Size==size&&!std::memcmp(event->Name.c_str(),text,static_cast<std::size_t>(size));
}
U32 Pause_State() {return tiny::Get_Byte_Field<0x34a>(engine::camera::Motion_Field<void,0x0>());}
}
namespace leaf {
// Rule 15: all callback return paths leave residual RAX.
void Handle_Planet_Summary_Event_ACW(void* raw) {
    auto* event=static_cast<GUI_Event*>(raw);
    if(!Back_Entry_Has_Id(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<I32>(0x140a11bbc)))return;
    if(!event->Type){Close_Summary();return;}
    if(event->Type==1) {
        if(Event_Name(event,0x140816880,15))Close_Summary();
        if(Event_Name(event,0x140816610,15)) {
            const I32 next=static_cast<I32>(*reimpl::at<U32>(0x140a620d8)+1);
            *reimpl::at<I32>(0x140a620d8)=next<0?0:std::min(next,*reimpl::at<I32>(0x140a620d4)-1);
            Refresh_Planet_Summary_Page_ACW();
        }
        if(Event_Name(event,0x140816600,15)) {
            const I32 previous=static_cast<I32>(*reimpl::at<U32>(0x140a620d8)-1);
            *reimpl::at<I32>(0x140a620d8)=previous<0?0:std::min(previous,*reimpl::at<I32>(0x140a620d4)-1);
            Refresh_Planet_Summary_Page_ACW();
        }
        return;
    }
    if(event->Type!=2&&event->Type!=0x11)return;
    if(event->Type==0x11&&std::strstr(event->Name.c_str(),"IDC_PLANET_ICON")) {
        const I32 index=static_cast<I32>(static_cast<U32>(static_cast<std::int8_t>(event->Name.c_str()[event->Name.Size-1]))+*reimpl::at<U32>(0x140a620d8)*7-48);
        if(index>=0&&index<static_cast<I32>(Planets().Last-Planets().First)) {
            Select_Campaign_Planet_AAO(engine::ui::Command_Bar_At<void,0x140b27f60>(),Planets().First[index],0);Close_Summary();
        }
    }
    if(!event->Flag)return;
    if(Event_Name(event,0x1408056e0,19)){Close_Summary();Show_Droid_Log_Dialog_VG();}
    else if(Immediate_Name(event,"IDC_DATA_CHART_RADIO",20)){Close_Summary();Show_Campaign_Chart_XK();}
    else if(Event_Name(event,0x140805710,19)){Close_Summary();Initialize_Tech_Tree_Dialog_VB();}
}
REIMPL_REPLACE(0x1400d6490, leaf::Handle_Planet_Summary_Event_ACW);

void Open_Save_Game_Dialog_ACW() {
    void* gui=engine::ui::Primary_GUI_Field<void,0>();
    if(engine::saves::Save_Dialog().Active==1&&engine::ui::Find_Visible_Dialog_By_Id(gui,engine::saves::Save_Dialog().Dialog))return;
    if(leaf_c::Kind_Is_1_2_Or_4(engine::modes::Manager_Field<leaf_c::Kind18Object,0x0>())) {
        void* mode=*engine::modes::Manager_Field<void*,0x38>();if(!mode)return;
        // Signature from call site 1400dd025: only RCX=mode defined;
        // return consumed as EAX. This is GameModeClass slot 28.
        if(Slot<I32(*)(void*)>(mode,28)(mode))return;
    }
    String name=Heap_Name(0x1408168f0,20);
    engine::saves::Save_Dialog().Dialog=Create_Named_Dialog_UZ(gui,&name,reinterpret_cast<void*>(&leaf::Save_Dialog_Event_ABN),0,1,1.0f,1);
    game_stl::Tidy(&name);
    engine::ui::Set_Dialog_Dirty(gui,engine::saves::Save_Dialog().Dialog,1);
    // Original lengths include an embedded terminator in these 23-byte names.
    name=Heap_Name(0x140816908,23);
    engine::ui::Set_Named_Control_Text_Limit(gui,engine::saves::Save_Dialog().Dialog,&name,0x3f);game_stl::Tidy(&name);
    name=Heap_Name(0x140816908,23);
    engine::ui::Set_Named_Editbox_Scrolling(gui,engine::saves::Save_Dialog().Dialog,&name,0);game_stl::Tidy(&name);
    name=Heap_Name(0x140816908,23);
    engine::ui::Set_Named_Editbox_Filename(gui,engine::saves::Save_Dialog().Dialog,&name,1);game_stl::Tidy(&name);
    name=Heap_Name(0x1407ffb28,23);Set_Gadget_Visible_NY(gui,engine::saves::Save_Dialog().Dialog,Name_Arg(name),0);game_stl::Tidy(&name);
    Enumerate_Save_Metadata_XQ(&engine::saves::Metadata());held::Refresh_Save_Game_List_HELD();engine::saves::Save_Dialog().Active=1;
    if(!Return_False_SA())return;
    WString right=Empty_Wide();Assign_Wide_Text_TC(&right,L"",0);
    WString center=Empty_Wide();Assign_Wide_Text_TC(&center,L"",0);
    WString left=Empty_Wide();Assign_Wide_Text_TC(&left,L"TEXT_BUTTON_OK",14);
    WString caption=Empty_Wide();Assign_Wide_Text_TC(&caption,L"TEXT_SAVELOAD_MAX_SAVES_MSG",27);
    Show_Dialog_Box_VC(reinterpret_cast<std::uintptr_t>(reinterpret_cast<void*>(reimpl::original<void(*)(std::int32_t)>(0x1400e0aa0))),&caption,&left,&center,&right,nullptr,nullptr,nullptr,nullptr,0);
    game_stl::Tidy(&caption);game_stl::Tidy(&left);game_stl::Tidy(&center);game_stl::Tidy(&right);
    name=Heap_Name(0x1408054b8,17);Play_Named_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),&name,0.0f,0,0);game_stl::Tidy(&name);
    const DWORD now=engine::timing::Clock_Ticks();
    Update_SFX_Events_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),now-engine::timing::Clock_Origin(),*engine::simulation::Synchronizer_Field<U32,0x0>(),3);
}
REIMPL_REPLACE(0x1400dcfd0, leaf::Open_Save_Game_Dialog_ACW);

void Handle_Pause_Dialog_Event_ACW(void* raw) {
    auto* event=static_cast<GUI_Event*>(raw);
    if(!Back_Entry_Has_Id(engine::ui::Primary_GUI_Field<void,0>(),engine::ui::Ingame_Options().Dialog))return;
    if(!event->Type){Restore_Paused_State_QI(1,0);return;}
    if(event->Type!=1) {
        if(event->Type==0xc&&static_cast<U8>(Pause_State())==1)Reset_State_Block(engine::camera::Motion_Field<void,0x0>());
        return;
    }
    // The independent pause menu receives the same control IDs in every mode.
    // Never inspect the event after a transition has closed its owner.
    const std::string_view name(event->Name.c_str(),event->Name.Size);
    if(name=="IDC_GAME_OPTIONS_RESUME") {
        Restore_Paused_State_QI(1,0);
    } else if(name=="IDC_SAVE_GAME") {
        if(static_cast<U8>(Pause_State())==1)Reset_State_Block(engine::camera::Motion_Field<void,0x0>());
        if(!engine::saves::Save_Dialog().Active)Open_Save_Game_Dialog_ACW();
    } else if(name=="IDC_LOAD_GAME" && !engine::saves::Load_Dialog().Active) {
        Restore_Paused_State_QI(0,0);
        Open_Load_Game_Dialog_YN(0);
    } else if(name=="IDC_GAME_OPTIONS_QUIT" && !engine::ui::Deferred_Dialog().Active) {
        Restore_Paused_State_QI(0,0);
        const std::string layout("IDD_DIALOG_BOX_QUIT_CONFIRM");
        const std::wstring caption(L"TEXT_QUIT_SURE"), yes(L"TEXT_BUTTON_YES"), no(L"TEXT_BUTTON_NO"), empty;
        Show_Dialog_Box_VC(reinterpret_cast<std::uintptr_t>(&Handle_Options_Result_ACA),&caption,&yes,&empty,&no,
                           nullptr,nullptr,nullptr,&layout,0);
    } else if(name=="IDC_INGAME_OPTIONS" && !engine::ui::Main_Options().Active) {
        Initialize_Options_Dialog_VB();
        Restore_Paused_State_QI(0,0);
    }
}
REIMPL_REPLACE(0x1400a3680, leaf::Handle_Pause_Dialog_Event_ACW);
}
