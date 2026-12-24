#include "game/ui/land_auto_resolve.hpp"
#include "game/ui/dialog_activity.hpp"
#include "game/saves/path_storage.hpp"
#include "game/ui/dialog_storage.hpp"
#include "game/ui/listbox.hpp"
#include "game/render/draw_primitive.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/ui/layout.hpp"
#include "game/render/teletype_text.hpp"
#include "game/leaf/leaf_a/float4_access.hpp"
#include "core/hook.hpp"
#include "game/ui/named_control.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_im/leaf_api_im.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_vj/leaf_api_vj.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_vf/leaf_api_vf.hpp"
#include "game/leaf/leaf_vg/leaf_api_vg.hpp"
#include "game/leaf/leaf_vc/leaf_api_vc.hpp"
#include "game/leaf/leaf_vd/leaf_api_vd.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include "game/leaf/leaf_ur/leaf_api_ur.hpp"
#include "game/leaf/leaf_mt/leaf_api_mt.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <string>

namespace {
using String = game_stl::String;
using WString = game_stl::WString;
template<class F> F Slot_VJ(void* object, std::size_t slot) { return reinterpret_cast<F>((*static_cast<void***>(object))[slot]); }
void Empty_VJ(WString& s) { s.Buffer[0]=0; s.Size=0; s.Capacity=7; }
void Assign_Wide_VJ(WString& s, const wchar_t* text, std::uint64_t size) { leaf::Assign_Wide_Text_TC(&s,text,size); }

// Original names unknown: force records expose their type id at +0x50.
struct Force_VJ { std::uint8_t Pad00[0x50]; std::uint32_t Type; };
struct Force_Vector_VJ { void* Vtable; Force_VJ** Items; std::int32_t Count; std::uint32_t Capacity; };
struct Id_Vector_VJ { void* Vtable; std::uint32_t* Items; std::int32_t Count; std::uint32_t Capacity; };
static_assert(offsetof(Force_VJ,Type)==0x50);
static_assert(offsetof(Force_Vector_VJ,Items)==8);
static_assert(offsetof(Force_Vector_VJ,Count)==0x10);
static_assert(offsetof(Id_Vector_VJ,Items)==8);
static_assert(offsetof(Id_Vector_VJ,Count)==0x10);
static_assert(offsetof(Id_Vector_VJ,Capacity)==0x14);
void Copy_Force_Ids_VJ(Force_Vector_VJ* source, Id_Vector_VJ* output) {
    output->Count=0; std::int32_t index=0;
    for(std::int32_t i=0;i<source->Count;++i) {
        const auto id=source->Items[i]->Type;
        const auto capacity=static_cast<std::int32_t>(output->Capacity<<1)>>1;
        if(index>=capacity) {
            const auto grow=capacity/10;
            foundation::set_dword_vector_capacity(output,static_cast<std::uint32_t>(capacity+(grow<10?10:grow)),0,1);
            index=output->Count;
        }
        output->Items[index]=id; index=++output->Count;
    }
}
}
namespace leaf {
// Callback registered by 1400a9800; callee returns void.
void Set_Auto_Resolve_Context_VJ(std::uint32_t context) {
    if(engine::ui::Space_Auto_Resolve().Active==1) return;
    engine::ui::Space_Auto_Resolve().Context=context;
    Show_Auto_Resolve_Dialog_VF(0);
}
REIMPL_REPLACE(0x1400a7f50,leaf::Set_Auto_Resolve_Context_VJ);
// Callback registered by 140084a70.
void Set_Auto_Resolve_Forces_VJ(void* first,void* second) {
    if(engine::ui::Land_Auto_Resolve().Active==1) return;
    Copy_Force_Ids_VJ(static_cast<Force_Vector_VJ*>(first),reimpl::at<Id_Vector_VJ>(0x140a11018));
    Copy_Force_Ids_VJ(static_cast<Force_Vector_VJ*>(second),reimpl::at<Id_Vector_VJ>(0x140a11000));
    Show_Auto_Resolve_Dialog_VG(0);
}
REIMPL_REPLACE(0x140082e60,leaf::Set_Auto_Resolve_Forces_VJ);
void Search_Text_Id_VJ() {
    WString search{},resolved{}; Empty_VJ(search); Empty_VJ(resolved);
    String key{}; key.Capacity=15; key.Size=15; std::memcpy(key.Buffer,"IDC_SEARCH_EDIT\000",16);
    Get_Gadget_Wide_Name_TY(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a12238),reinterpret_cast<const std::string*>(&key),&search);
    game_stl::Tidy(&key);
    if(search.Size && (Find_Or_Add_Wide_Localization_UR(*reimpl::at<void*>(0x140a625f8),&search,&resolved)&0xff)!=0) {
        key.Size=15; key.Capacity=15; std::memcpy(key.Buffer,"IDC_TEXTID_LIST\000",16);
        engine::ui::Select_Named_Listbox_Text(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a12238),&key,&search);
        game_stl::Tidy(&key); Refresh_Text_Selection_VC();
    }
    game_stl::Tidy(&resolved); game_stl::Tidy(&search);
}
REIMPL_REPLACE(0x1401227a0,leaf::Search_Text_Id_VJ);
}

namespace {
// GUIGadgetListboxClass (vtable contains 1401d1790); TextureRectClass is 0x90 bytes.
struct Rect_VJ { void* Vtable; std::uint8_t State[0x88]; };
struct Cell_VJ { WString Text; float Foreground[4]; float Background[4]; float Offset; std::uint32_t Pad44; void* RenderText; };
struct Row_VJ { std::uint32_t Id; std::uint32_t Data; Rect_VJ Icon; game_stl::Vector<Cell_VJ> Cells; };
struct Window_VJ { std::int32_t Id; std::uint8_t Pad04[0xb4]; float X; std::uint8_t PadBC[0x7c]; float Scale; };
struct Name_Owner_VJ { std::uint8_t Pad00[0x10]; String Name; };
struct Hash_Node_VJ { Hash_Node_VJ* Next; Hash_Node_VJ* Prev; std::int32_t Id; std::uint32_t Pad14; Row_VJ* Row; };
// Insert result occupies the original 0x20-byte temporary at rbp+0x50; callee writes +0 and +8.
struct Insert_Result_VJ { Hash_Node_VJ* Node; std::uint8_t Inserted; std::uint8_t Pad09[0x17]; };
static_assert(offsetof(Insert_Result_VJ,Node)==0);
static_assert(offsetof(Insert_Result_VJ,Inserted)==8);
static_assert(sizeof(Insert_Result_VJ)==0x20);
struct Hash_Bucket_VJ { Hash_Node_VJ* First; Hash_Node_VJ* Last; };
struct List_VJ {
    std::uint8_t Pad00[0x10]; String Name; std::uint8_t Pad30[0x14]; float X;
    std::uint8_t Pad48[4]; float Width; std::uint8_t Pad50[0x30]; Window_VJ* Window;
    std::uint8_t Pad88[0x10]; std::int32_t FirstVisible; std::int32_t VisibleCount; float RowHeight;
    std::uint8_t PadA4[4]; game_stl::Vector<Row_VJ*> Rows;
    std::uint8_t Active; std::uint8_t SelectionEnabled; std::uint8_t PadC2[2]; std::int32_t Selected;
    std::uint8_t AutoSelect; std::uint8_t HoverEnabled; std::uint8_t PadCA[6]; Name_Owner_VJ* NameOwner;
    void* Scrollbar; std::uint8_t InScrollbar; std::uint8_t PadE1[3]; float Inset;
    std::uint8_t PadE8[8]; Rect_VJ* RectFirst; Rect_VJ* RectLast; std::uint8_t Pad100[8];
    std::uint8_t SelectionRect[0x40]; std::uint8_t HoverRect[0x40]; std::uint8_t Teletype; std::uint8_t Pad189[3];
    float Rate; std::uint8_t Deferred; std::uint8_t Pad191[7]; std::int32_t Count;
    std::uint8_t Pad19C[0xc]; std::uint64_t HashProxy; Hash_Node_VJ* HashHead; std::uint64_t HashSize;
    Hash_Bucket_VJ* Buckets; std::uint8_t Pad1C8[0x10]; std::uint64_t HashMask;
};
static_assert(sizeof(Rect_VJ)==0x90);
static_assert(offsetof(Rect_VJ,Vtable)==0);
static_assert(offsetof(Cell_VJ,Text)==0);
static_assert(offsetof(Cell_VJ,Foreground)==0x20);
static_assert(offsetof(Cell_VJ,Background)==0x30);
static_assert(offsetof(Cell_VJ,Offset)==0x40);
static_assert(offsetof(Cell_VJ,RenderText)==0x48);
static_assert(sizeof(Cell_VJ)==0x50);
static_assert(offsetof(Row_VJ,Id)==0);
static_assert(offsetof(Row_VJ,Data)==4);
static_assert(offsetof(Row_VJ,Icon)==8);
static_assert(offsetof(Row_VJ,Cells)==0x98);
static_assert(sizeof(Row_VJ)==0xb0);
static_assert(offsetof(Window_VJ,Id)==0);
static_assert(offsetof(Window_VJ,X)==0xb8);
static_assert(offsetof(Window_VJ,Scale)==0x138);
static_assert(offsetof(Name_Owner_VJ,Name)==0x10);
static_assert(offsetof(Hash_Node_VJ,Prev)==8);
static_assert(offsetof(Hash_Node_VJ,Id)==0x10);
static_assert(offsetof(Hash_Node_VJ,Row)==0x18);
#define VJ_OFFSET(field, offset) static_assert(offsetof(List_VJ,field)==offset)
VJ_OFFSET(Name,0x10); VJ_OFFSET(X,0x44); VJ_OFFSET(Width,0x4c); VJ_OFFSET(Window,0x80);
VJ_OFFSET(FirstVisible,0x98); VJ_OFFSET(VisibleCount,0x9c); VJ_OFFSET(RowHeight,0xa0); VJ_OFFSET(Rows,0xa8);
VJ_OFFSET(Active,0xc0); VJ_OFFSET(SelectionEnabled,0xc1); VJ_OFFSET(Selected,0xc4); VJ_OFFSET(AutoSelect,0xc8); VJ_OFFSET(HoverEnabled,0xc9);
VJ_OFFSET(NameOwner,0xd0); VJ_OFFSET(Scrollbar,0xd8); VJ_OFFSET(InScrollbar,0xe0); VJ_OFFSET(Inset,0xe4);
VJ_OFFSET(RectFirst,0xf0); VJ_OFFSET(RectLast,0xf8); VJ_OFFSET(SelectionRect,0x108); VJ_OFFSET(HoverRect,0x148);
VJ_OFFSET(Teletype,0x188); VJ_OFFSET(Rate,0x18c); VJ_OFFSET(Deferred,0x190); VJ_OFFSET(Count,0x198);
VJ_OFFSET(HashProxy,0x1a8); VJ_OFFSET(HashHead,0x1b0); VJ_OFFSET(Buckets,0x1c0); VJ_OFFSET(HashMask,0x1d8);
#undef VJ_OFFSET
void Rect_Alpha_VJ(void* rect,float* color,float alpha) {
    float temporary[4];
    // Signature from call sites 1401d18a4/1964/1b17/1b7f: RCX=rect, RDX=color.
    auto set=Slot_VJ<void(*)(void*,float*)>(rect,5);
    auto* value=::Float4_Set(temporary,color[0],color[1],color[2],alpha);
    set(rect,value);
}
const float* Rect_Color_VJ(void* rect) { return static_cast<engine::graphics::Draw_Primitive*>(rect)->Color; }
}
namespace leaf {
void Set_List_Active_VJ(void* self,std::uint8_t active) {
    auto* list=static_cast<List_VJ*>(self);
    // Signature from call site 1401d17d6: RCX=scrollbar, DL=incoming active.
    if(list->Scrollbar) Slot_VJ<void(*)(void*,std::uint8_t)>(list->Scrollbar,10)(list->Scrollbar,active);
    const auto previous=list->Active; list->Active=active;
    const float alpha=active?1.0f:0.0f; // 1407ffaf8 = 1.0f.
    for(std::int32_t i=0;i<static_cast<std::int32_t>(list->RectLast-list->RectFirst);++i) {
        float color[4]; Copy_Float4(color,Rect_Color_VJ(list->RectFirst+i));
        Rect_Alpha_VJ(list->RectFirst+i,color,alpha);
    }
    for(std::int32_t i=0;i<list->Count;++i) {
        float iconColor[4]; Copy_Float4(iconColor,Rect_Color_VJ(&list->Rows.First[i]->Icon));
        Rect_Alpha_VJ(&list->Rows.First[i]->Icon,iconColor,alpha);
        std::uint32_t j=0;
        if(list->Rows.First[i]->Cells.Last-list->Rows.First[i]->Cells.First!=0) do {
            float color[4]; Copy_Float4(color,list->Rows.First[i]->Cells.First[j].Foreground);
            if(!list->Active) color[3]=0;
            auto* object=list->Rows.First[i]->Cells.First[j].RenderText;
            // Signature from call site 1401d1a01: RCX=text, RDX=color.
            Slot_VJ<void(*)(void*,float*)>(object,24)(object,color);
            const bool enabled=list->Active!=0;
            std::memcpy(color,list->Rows.First[i]->Cells.First[j].Background,16);
            if(!enabled) color[3]=0;
            object=list->Rows.First[i]->Cells.First[j].RenderText;
            // Signature from call site 1401d1a49: RCX=text, RDX=color.
            Slot_VJ<void(*)(void*,float*)>(object,25)(object,color);
             ++j;
        } while(static_cast<std::uint64_t>(j)<static_cast<std::uint64_t>(list->Rows.First[i]->Cells.Last-list->Rows.First[i]->Cells.First));

    }
    const float selectionAlpha=list->Active && list->SelectionEnabled?1.0f:0.0f;
    float color[4]; Copy_Float4(color,Rect_Color_VJ(list->SelectionRect));
    Rect_Alpha_VJ(list->SelectionRect,color,selectionAlpha);
    const float hoverAlpha=list->Active && list->HoverEnabled?1.0f:0.0f;
    std::memcpy(color,Rect_Color_VJ(list->HoverRect),16);
    Rect_Alpha_VJ(list->HoverRect,color,hoverAlpha);
    if(active==1) { if(!previous) list->FirstVisible=0; Update_List_Row_Rendering_VD(self); }
    if(list->Scrollbar && list->Active) {
        // Signature from call site 1401d1bca: RCX=scrollbar, DL=1.
        Slot_VJ<void(*)(void*,std::uint8_t)>(list->Scrollbar,10)(list->Scrollbar,1);
        // Signature from call sites 1401d1be5/1bea: RCX only; RDX is vtable scratch.
        Slot_VJ<void(*)(void*)>(list->Scrollbar,list->VisibleCount<list->Count?11:12)(list->Scrollbar);
        float position=0;
        if(list->FirstVisible && list->Count) {
            const auto available=static_cast<std::int32_t>(static_cast<std::uint32_t>(list->Count)-static_cast<std::uint32_t>(list->VisibleCount));
            if(list->FirstVisible<available) {
                position=static_cast<float>(list->FirstVisible)/static_cast<float>(available);
                if(!(position>0)) position=0;
                else if(!(position<1)) position=1;
            } else position=1;
        }
        list->InScrollbar=1; GUIGadgetVScrollbarClass_Set_Position_MT(list->Scrollbar,position); list->InScrollbar=0;
    }

}
REIMPL_REPLACE(0x1401d1790,leaf::Set_List_Active_VJ);
}

#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
namespace {
void Append_Path_VJ(String& text,const char* suffix,std::uint64_t length) {
    if(text.Capacity-text.Size<length) { leaf::Grow_String_Append_SW(&text,length,0,suffix,length); return; }
    const auto old=text.Size; text.Size+=length;
    auto* buffer=text.Capacity>=16?text.Pointer:text.Buffer;
    reimpl::original<void*(*)(void*,const void*,std::uint64_t)>(0x14076bd80)(buffer+old,suffix,length);
    buffer[old+length]=0;
}
String Take_String_VJ(String& from) { const auto result=from; from.Size=0; from.Capacity=15; from.Buffer[0]=0; return result; }
}
namespace leaf {
// Recording save callback registered in 1400e1d30.
void Save_Recording_VJ(std::int32_t action) {
    if(action!=1) return;
    String base; Build_User_Data_Path_UA(&base,engine::saves::Recordings_Name);
    Append_Path_VJ(base,reimpl::at<const char>(0x140815b90),13);
    String source=Take_String_VJ(base); game_stl::Tidy(&base);
    const auto* name=reimpl::at<WString>(0x140a11c10)->c_str();
    String slash{}; slash.Buffer[0]='\\'; slash.Size=1; slash.Capacity=15;
    Build_User_Data_Path_UA(&base,engine::saves::Recordings_Name);
    String directory,utf8,joined;
    // 140058010 ignores RDX (the original passes an uninitialized home byte).
    Concatenate_Moved_Strings_SV(&directory,0,&base,&slash);
    Construct_Utf8_From_Wide_BV(&utf8,name);
    Concatenate_Moved_Strings_SV(&joined,0,&directory,&utf8);
    Append_Path_VJ(joined,reimpl::at<const char>(0x140816aa8),4);
    String destination=Take_String_VJ(joined);
    game_stl::Tidy(&joined); game_stl::Tidy(&directory); game_stl::Tidy(&base); game_stl::Tidy(&slash); game_stl::Tidy(&utf8);
    if(*reimpl::at<std::uint8_t>(0x140a62158)) {
        Disable_Entry_By_Id_BP(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a11c00),1);
        *reimpl::at<std::int32_t>(0x140a11c00)=-1; *reimpl::at<std::uint8_t>(0x140a62158)=0;
    }
    // IAT slot 1407fd1e0: CopyFileA, RCX=source, RDX=destination, R8D=0.
    using Copy_File=std::int32_t(*)(const char*,const char*,std::int32_t);
    const bool saved=(*reimpl::at<Copy_File>(reimpl::Import::KERNEL32_CopyFileA))(source.c_str(),destination.c_str(),0)!=0;
    WString right{},center{},left{},caption{};
    Empty_VJ(right); Assign_Wide_VJ(right,reimpl::at<const wchar_t>(0x1407ff7e8),0);
    Empty_VJ(center); Assign_Wide_VJ(center,reimpl::at<const wchar_t>(0x1407ff7e8),0);
    Empty_VJ(left); Assign_Wide_VJ(left,reimpl::at<const wchar_t>(0x1407fff88),14);
    Empty_VJ(caption); Assign_Wide_VJ(caption,reimpl::at<const wchar_t>(saved?0x140802768:0x140816a00),saved?13:16);
    Show_Dialog_Box_VC(reinterpret_cast<std::uintptr_t>(reimpl::at<void>(0x1400e42f0)),&caption,&left,&center,&right,nullptr,nullptr,nullptr,nullptr,0);
    game_stl::Tidy(&caption); game_stl::Tidy(&left); game_stl::Tidy(&center); game_stl::Tidy(&right);
    game_stl::Tidy(&destination); game_stl::Tidy(&source);
}
REIMPL_REPLACE(0x1400e14d0,leaf::Save_Recording_VJ);
}

#include "game/leaf/leaf_kw/leaf_api_kw.hpp"
#include "game/leaf/leaf_kq/leaf_api_kq.hpp"
#include "game/leaf/leaf_is/leaf_api_is.hpp"
#include "game/leaf/leaf_ow/leaf_api_ow.hpp"
#include "game/leaf/leaf_od/leaf_api_od.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_ug/leaf_api_ug.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_su/leaf_api_su.hpp"
#include "game/leaf/leaf_lj/leaf_api_lj.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_ou/leaf_api_ou.hpp"
#include "game/leaf/leaf_f/leaf_f.hpp"
namespace {
// GUI override record returned by 1401c3140, copied through +0x57.
struct Style_VJ { WString Text; void* Font; std::uint32_t Unknown28; float Foreground[4]; float Background[4]; std::uint8_t Image; std::uint8_t Flag; std::uint8_t Pad4E[2]; float Scale; std::uint32_t Unknown54; };
static_assert(offsetof(Style_VJ,Text)==0);
static_assert(offsetof(Style_VJ,Font)==0x20);
static_assert(offsetof(Style_VJ,Unknown28)==0x28);
static_assert(offsetof(Style_VJ,Foreground)==0x2c);
static_assert(offsetof(Style_VJ,Background)==0x3c);
static_assert(offsetof(Style_VJ,Image)==0x4c);
static_assert(offsetof(Style_VJ,Flag)==0x4d);
static_assert(offsetof(Style_VJ,Scale)==0x50);
static_assert(offsetof(Style_VJ,Unknown54)==0x54);
static_assert(sizeof(Style_VJ)==0x58);
float Measure_VJ(WString& text,void* font,std::uint8_t flag) { return leaf_f::Measure_Text_Width_Ratio(reinterpret_cast<const std::wstring*>(&text),font,flag); }
}
namespace leaf {
void Add_List_Image_Row_VJ(void* self,const void* input,std::uint32_t id,const float* foreground,const float* background,std::uint32_t data,std::uint8_t select,std::uint8_t refresh,const char* image) {
 engine::ui::Listbox_Column column{};column.Text=*static_cast<const WString*>(input);
 auto* list=static_cast<engine::ui::Listbox*>(self);auto* dialog=static_cast<engine::ui::Dialog*>(list->Base.Parent);
 auto* style=static_cast<engine::ui::Dialog_Style*>(Find_Override_Record_KW(dialog->Owner,dialog->Id,list->Combo?&static_cast<engine::ui::Listbox*>(list->Combo)->Base.Name:&list->Base.Name,11));
 const float white[4]={1,1,1,1};std::memcpy(column.Foreground,foreground?foreground:white,16);std::memcpy(column.Background,background?background:white,16);
 game_stl::Vector<engine::ui::Listbox_Column> columns{&column,&column+1,&column+1};engine::ui::Add_Listbox_Row(self,columns,id,data,select,refresh,image,true,foreground?foreground:style->Foreground,background?background:style->Background);
}
REIMPL_REPLACE(0x1401cb500,leaf::Add_List_Image_Row_VJ);
}
