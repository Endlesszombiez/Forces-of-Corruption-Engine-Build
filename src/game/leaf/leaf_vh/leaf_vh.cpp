#include "game/foundation/byte_compare.hpp"
#include "game/saves/path_storage.hpp"
#include "game/ui/listbox.hpp"
#include "game/leaf/leaf_pb/leaf_api_pb.hpp"
#include "game/ui/rc_control_parser.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/ui/layout.hpp"
#include "game/ui/dialog_storage.hpp"
#include "game/render/teletype_text.hpp"
// Original names unknown; field layouts and operations recovered from disassembly.
#include "core/hook.hpp"
#include "game/ui/named_control.hpp"
#include "game/leaf/leaf_vh/leaf_api_vh.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_vc/leaf_api_vc.hpp"
#include "game/leaf/leaf_vb/leaf_api_vb.hpp"
#include "game/leaf/leaf_ve/leaf_api_ve.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_kp/leaf_api_kp.hpp"
#include "game/leaf/leaf_tx/leaf_api_tx.hpp"
#include "game/leaf/leaf_tq/leaf_api_tq.hpp"
#include "game/leaf/leaf_tr/leaf_api_tr.hpp"
#include "game/leaf/leaf_tu/leaf_api_tu.hpp"
#include "game/leaf/leaf_vf/leaf_api_vf.hpp"
#include "game/leaf/leaf_jk/leaf_api_jk.hpp"
#include "game/leaf/leaf_kw/leaf_api_kw.hpp"
#include "game/leaf/leaf_lj/leaf_api_lj.hpp"
#include "game/leaf/leaf_kq/leaf_api_kq.hpp"
#include "game/leaf/leaf_im/leaf_api_im.hpp"
#include "game/leaf/leaf_is/leaf_api_is.hpp"
#include "game/leaf/leaf_ow/leaf_api_ow.hpp"
#include "game/leaf/leaf_od/leaf_api_od.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_uj/leaf_api_uj.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_ug/leaf_api_ug.hpp"
#include "game/leaf/leaf_ou/leaf_api_ou.hpp"
#include "game/leaf/leaf_vd/leaf_api_vd.hpp"
#include "game/leaf/leaf_f/leaf_f.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_uc/leaf_api_uc.hpp"
#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
#include <windows.h>
#include <cstddef>
#include <cstring>

namespace {
using String=game_stl::String;
using WString=game_stl::WString;
template<class F> F Slot_VH(void* object,std::size_t slot) {return (*reinterpret_cast<F* const*>(object))[slot];}
const std::string* Key_VH(const String& s) {return reinterpret_cast<const std::string*>(&s);}
void* Gui_VH() {return engine::ui::Primary_GUI_Field<void,0>();}
String Literal_VH(const char* text,std::uint64_t size,std::uint64_t capacity) {
    String s{};s.Size=size;s.Capacity=capacity;
    char* out=s.Buffer;if(capacity>=16) {s.Pointer=static_cast<char*>(game_stl::Game_New(capacity+1));out=s.Pointer;}
    std::memcpy(out,text,static_cast<std::size_t>(size));out[size]=0;return s;
}
WString Wide_VH(std::uintptr_t address,std::uint64_t size) {
    WString s{};s.Capacity=7;leaf::Assign_Wide_Text_TC(&s,reimpl::at<const wchar_t>(address),size);return s;
}
// GUI token ring, as read by 1401dc440 and the parser helpers.
struct Token_VH {Token_VH* Next;Token_VH* Prev;std::int32_t Kind;std::uint32_t Pad14;String Text;std::uint32_t Line;std::uint8_t Flag;};
static_assert(offsetof(Token_VH,Next)==0);
static_assert(offsetof(Token_VH,Kind)==0x10);
static_assert(offsetof(Token_VH,Text)==0x18);
static_assert(offsetof(Token_VH,Line)==0x38);
static_assert(offsetof(Token_VH,Flag)==0x3c);
struct Text_Group_VH {
    std::uint32_t Line;std::uint8_t Pad04[4];String Name;std::uint8_t Pad28[0x20];
    std::int32_t Pixels[4];std::uint8_t Pad58[0x60];float Normalized[4];std::uint8_t Tail[0x78];
};
static_assert(offsetof(Text_Group_VH,Line)==0);
static_assert(offsetof(Text_Group_VH,Name)==8);
static_assert(offsetof(Text_Group_VH,Pixels)==0x48);
static_assert(offsetof(Text_Group_VH,Normalized)==0xb8);
static_assert(sizeof(Text_Group_VH)==0x140);
struct Group_Node_VH {Group_Node_VH* Next;Group_Node_VH* Prev;void* Value;};
static_assert(offsetof(Group_Node_VH,Next)==0);
static_assert(offsetof(Group_Node_VH,Prev)==8);
static_assert(offsetof(Group_Node_VH,Value)==0x10);
struct Group_List_VH {Group_Node_VH* Head;std::uint64_t Size;};
static_assert(offsetof(Group_List_VH,Head)==0);
static_assert(offsetof(Group_List_VH,Size)==8);
struct Detail_Names_VH {std::uint8_t Pad[0x28];game_stl::Vector<String> Names;};
static_assert(offsetof(Detail_Names_VH,Names)==0x28);
struct Detail_Node_VH {
    Detail_Node_VH* Left;Detail_Node_VH* Parent;Detail_Node_VH* Right;
    std::uint8_t Color,Nil;std::uint8_t Pad1a[2];std::uint32_t Key;std::uint64_t Values[6];
};
static_assert(offsetof(Detail_Node_VH,Left)==0);
static_assert(offsetof(Detail_Node_VH,Parent)==8);
static_assert(offsetof(Detail_Node_VH,Right)==0x10);
static_assert(offsetof(Detail_Node_VH,Nil)==0x19);
static_assert(offsetof(Detail_Node_VH,Key)==0x1c);
static_assert(offsetof(Detail_Node_VH,Values)==0x20);
// Hardware-profile local occupies a0 bytes, as confirmed by callee's +88 vector.
struct Profile_VH {String Name;std::uint8_t Pad20[8];game_stl::Vector<String> Names;std::uint8_t Scalars[0x48];game_stl::Vector<std::uint32_t> Devices;};
static_assert(offsetof(Profile_VH,Name)==0);
static_assert(offsetof(Profile_VH,Names)==0x28);
static_assert(offsetof(Profile_VH,Devices)==0x88);
static_assert(sizeof(Profile_VH)==0xa0);
struct Category_Metadata_VH {std::uint8_t Pad[0x48];std::int32_t Category;std::uint8_t Enabled,Visible;};
static_assert(offsetof(Category_Metadata_VH,Category)==0x48);
static_assert(offsetof(Category_Metadata_VH,Enabled)==0x4c);
static_assert(offsetof(Category_Metadata_VH,Visible)==0x4d);
struct Category_Item_VH {std::uint8_t Pad[0x20];Category_Metadata_VH* Type;};
static_assert(offsetof(Category_Item_VH,Type)==0x20);
struct Count_VH {std::uint8_t Pad[0x10];std::int32_t Count;};
static_assert(offsetof(Count_VH,Count)==0x10);
struct Category_Object_VH {std::uint8_t Pad[0x2d0];Count_VH* Items;};
static_assert(offsetof(Category_Object_VH,Items)==0x2d0);
// SpaceShipPerceptualEvaluatorClass layout, confirmed by 1406d3220.
struct Categories_VH {std::uint8_t Pad[0x98];Category_Object_VH* Object;std::uint8_t PadA0[0x18];game_stl::Vector<void*> Categories[13];};
static_assert(offsetof(Categories_VH,Object)==0x98);
static_assert(offsetof(Categories_VH,Categories)==0xb8);
}
namespace leaf {
// Password callback installed by 1400b3b30 at 1400b4255.
void Show_Stored_Password_VH() {Show_Enter_Password_VC(0,reimpl::at<void>(0x140a11730));}
REIMPL_REPLACE(0x1400b4ab0,leaf::Show_Stored_Password_VH);

void Search_Sound_List_VH() {
    WString text{};text.Capacity=7;
    auto key=Literal_VH(reimpl::at<const char>(0x140816e58),15,15);
    Get_Gadget_Wide_Name_TY(Gui_VH(),*reimpl::at<std::int32_t>(0x140a11c88),Key_VH(key),&text);game_stl::Tidy(&key);
    if(text.Size) {
        String narrow;Construct_Utf8_From_Wide_BV(&narrow,text.c_str());
        void* found=Find_Name_Value_Sentinel18_Pointer_Entry(audio::Primary_Sound_Manager_Field<void,0x0>(),&narrow);game_stl::Tidy(&narrow);
        if(found) {
            key=Literal_VH(reimpl::at<const char>(0x140816dd0),14,15);
            engine::ui::Select_Named_Listbox_Text(Gui_VH(),*reimpl::at<std::int32_t>(0x140a11c88),&key,&text);
            game_stl::Tidy(&key);Update_Sound_Selection_VE();
        }
    }
    game_stl::Tidy(&text);
}
REIMPL_REPLACE(0x1400e82e0,leaf::Search_Sound_List_VH);

// SpaceShipPerceptualEvaluatorClass (RTTI 1408c09f0), slot 9 at 1408c0a38.
// Entry rdx is forwarded to the base setter; the category vectors begin at b8.
void Refresh_Evaluator_Categories_VH(void* self,void* object) {
    Set_Linked_Evaluator_Object_VB(self,object);auto* s=static_cast<Categories_VH*>(self);
    for(auto& v:s->Categories) if((reinterpret_cast<std::intptr_t>(v.Last)-reinterpret_cast<std::intptr_t>(v.First))>>3) v.Last=v.First;
    if(!s->Object)return;
    for(std::int32_t i=0;;++i) {
        auto* count=s->Object->Items;if(i>=(count?count->Count:0))break;
        auto* item=static_cast<Category_Item_VH*>(Vector_Element_Or_Null(s->Object,i));auto* type=item->Type;
        if(type->Enabled && type->Visible) {
            auto& v=s->Categories[type->Category];void* value=item;
            if(v.Last==v.End)Insert_Qword_SV(&v,v.Last,&value);else {*v.Last=value;++v.Last;}
        }
    }
}
REIMPL_REPLACE(0x1406d3220,leaf::Refresh_Evaluator_Categories_VH);

std::uint32_t Parse_Text_Group_VH(void* parser,void** iterator,void* end,void* list) {
    auto* token=static_cast<Token_VH*>(*iterator);
    while(token!=end) {
        const auto kind=token->Kind;
        const auto line=token->Line;
        if(kind==0x2b) return 0;
        if(kind!=10) {*iterator=token->Next;token=static_cast<Token_VH*>(*iterator);continue;}
        auto owned=engine::ui::Create_Dialog(parser);
        auto* group=reinterpret_cast<Text_Group_VH*>(owned.get());
        group->Line=line;
        Assign_String_TA(&group->Name,token->Text.c_str(),token->Text.Size);
        *iterator=token->Next->Next;
        Parse_Rectangle_TX(parser,group->Pixels,group->Normalized,iterator,1);
        Advance_Token_Cursor_TQ(parser,group,iterator);Read_Next_Wide_Text_TR(parser,group,iterator);
        Parse_Gadget_Value_And_Text_TU(parser,group,iterator);
        leaf::Bind_Gadget_Production_Sound_PB();
        engine::ui::Parse_RC_Group(parser,*owned,*reinterpret_cast<engine::gui::script::Token_Node**>(iterator),static_cast<engine::gui::script::Token_Node*>(end));
        auto* target=static_cast<Group_List_VH*>(list);auto* head=target->Head;
        if(target->Size==0xaaaaaaaaaaaaaaaULL) {reimpl::original<void(*)(const char*)>(0x1407408dc)(reimpl::at<const char>(0x1408182b0));__assume(0);}
        auto* node=static_cast<Group_Node_VH*>(game_stl::Game_New(0x18));node->Value=group;++target->Size;
        auto* prev=head->Prev;node->Next=head;node->Prev=prev;head->Prev=node;prev->Next=node;owned.release();
        return 1;
    }
    return 0;
}
REIMPL_REPLACE(0x1401dc440,leaf::Parse_Text_Group_VH);


}

namespace {
// Listbox column record (50 bytes), style (58 bytes), row (b0 bytes).
struct Column_VH {WString Text;float Foreground[4];float Background[4];float Position;std::uint8_t Pad44[4];void* Draw;};
static_assert(offsetof(Column_VH,Text)==0);
static_assert(offsetof(Column_VH,Foreground)==0x20);
static_assert(offsetof(Column_VH,Background)==0x30);
static_assert(offsetof(Column_VH,Position)==0x40);
static_assert(offsetof(Column_VH,Draw)==0x48);
static_assert(sizeof(Column_VH)==0x50);
struct Style_VH {WString Name;void* Font;std::uint32_t Value28;float Foreground[4];float Background[4];std::uint8_t Image,Flag;std::uint8_t Pad4e[2];float Scale;std::uint32_t Value54;};
static_assert(offsetof(Style_VH,Name)==0);
static_assert(offsetof(Style_VH,Font)==0x20);
static_assert(offsetof(Style_VH,Value28)==0x28);
static_assert(offsetof(Style_VH,Foreground)==0x2c);
static_assert(offsetof(Style_VH,Background)==0x3c);
static_assert(offsetof(Style_VH,Image)==0x4c);
static_assert(offsetof(Style_VH,Flag)==0x4d);
static_assert(offsetof(Style_VH,Scale)==0x50);
static_assert(offsetof(Style_VH,Value54)==0x54);
static_assert(sizeof(Style_VH)==0x58);
// TextureRectClass, RTTI vtable 14084ec88; constructor writes through +8c.
struct Texture_VH {void* Vtable;std::uint8_t Data[0x88];};
static_assert(sizeof(Texture_VH)==0x90);
struct Row_VH {std::uint32_t Id,Data;Texture_VH Texture;game_stl::Vector<Column_VH> Columns;};
static_assert(offsetof(Row_VH,Id)==0);
static_assert(offsetof(Row_VH,Data)==4);
static_assert(offsetof(Row_VH,Texture)==8);
static_assert(offsetof(Row_VH,Columns)==0x98);
static_assert(sizeof(Row_VH)==0xb0);
struct Window_VH {std::uint32_t Id;std::uint8_t Pad04[0xb4];float Y;std::uint8_t PadBC[0x7c];float Opacity;};
static_assert(offsetof(Window_VH,Id)==0);
static_assert(offsetof(Window_VH,Y)==0xb8);
static_assert(offsetof(Window_VH,Opacity)==0x138);
struct Row_Map_Node_VH {std::uint8_t Pad[0x18];Row_VH* Row;};
static_assert(offsetof(Row_Map_Node_VH,Row)==0x18);
struct Row_Map_VH {std::uint64_t Prefix;void* Sentinel;std::uint8_t Tail[0x30];};
static_assert(offsetof(Row_Map_VH,Sentinel)==8);
static_assert(sizeof(Row_Map_VH)==0x40);
struct Listbox_VH {
    std::uint8_t Pad00[0x10];String Name;std::uint8_t Pad30[0x14];float Y;std::uint8_t Pad48[4];float ColumnScale;
    std::uint8_t Pad50[0x30];Window_VH* Window;std::uint8_t Pad88[0x10];std::int32_t VisibleCount,FirstVisible;float MaxWidth;
    std::uint8_t PadA4[4];game_stl::Vector<Row_VH*> Rows;std::uint8_t PadC0;std::uint8_t Dirty;std::uint8_t PadC2[2];std::int32_t Selected;
    std::uint8_t Selectable;std::uint8_t PadC9[7];Listbox_VH* StyleOwner;std::uint8_t PadD8[0xc];float Offset;
    std::uint8_t PadE8[0xa0];std::uint8_t Teletype;std::uint8_t Pad189[3];float Rate;std::uint8_t SuppressCount;
    std::uint8_t Pad191[7];std::int32_t Count;std::uint8_t Pad19c[0xc];Row_Map_VH Map;
};
static_assert(offsetof(Listbox_VH,Name)==0x10);
static_assert(offsetof(Listbox_VH,Y)==0x44);
static_assert(offsetof(Listbox_VH,ColumnScale)==0x4c);
static_assert(offsetof(Listbox_VH,Window)==0x80);
static_assert(offsetof(Listbox_VH,VisibleCount)==0x98);
static_assert(offsetof(Listbox_VH,FirstVisible)==0x9c);
static_assert(offsetof(Listbox_VH,MaxWidth)==0xa0);
static_assert(offsetof(Listbox_VH,Rows)==0xa8);
static_assert(offsetof(Listbox_VH,Dirty)==0xc1);
static_assert(offsetof(Listbox_VH,Selected)==0xc4);
static_assert(offsetof(Listbox_VH,Selectable)==0xc8);
static_assert(offsetof(Listbox_VH,StyleOwner)==0xd0);
static_assert(offsetof(Listbox_VH,Offset)==0xe4);
static_assert(offsetof(Listbox_VH,Teletype)==0x188);
static_assert(offsetof(Listbox_VH,Rate)==0x18c);
static_assert(offsetof(Listbox_VH,SuppressCount)==0x190);
static_assert(offsetof(Listbox_VH,Count)==0x198);
static_assert(offsetof(Listbox_VH,Map)==0x1a8);
}
namespace leaf {
void Add_List_Row_VH(void* self,void* columns,std::uint32_t id,std::uint32_t data,std::uint8_t select,std::uint8_t update,const char* image) {
 engine::ui::Add_Listbox_Row(self,*static_cast<game_stl::Vector<engine::ui::Listbox_Column>*>(columns),id,data,select,update,image,false);
}
REIMPL_REPLACE(0x1401cc020,leaf::Add_List_Row_VH);
}

namespace {
String* Append_VH(String* text,std::uintptr_t address,std::uint64_t count) {
    const auto size=text->Size;
    if(text->Capacity-size<count)return static_cast<String*>(leaf::Grow_String_Append_SW(text,count,0,reimpl::at<void>(address),count));
    text->Size=size+count;auto* data=text->Capacity>=16?text->Pointer:text->Buffer;
    std::memmove(data+size,reimpl::at<void>(address),static_cast<std::size_t>(count));data[size+count]=0;return text;
}
String Move_String_VH(String* source) {String result=*source;game_stl::Construct_Empty(source);return result;}
void Dialog_VH(std::uintptr_t callback,WString& caption,WString& left,WString& center,WString& right) {
    leaf::Show_Dialog_Box_VC(reinterpret_cast<std::uintptr_t>(reimpl::at<void>(callback)),&caption,&left,&center,&right,nullptr,nullptr,nullptr,nullptr,0);
}
// The confirmation constructions and destructions follow 1400e264d / 1400e2d5c.
void Confirm_Replay_VH() {
    auto right=Wide_VH(0x140803080,14);auto center=Wide_VH(0x1407ff7e8,0);
    auto left=Wide_VH(0x1408030a0,15);auto caption=Wide_VH(0x140816a28,17);
    Dialog_VH(0x1400e14d0,caption,left,center,right);
    game_stl::Tidy(&caption);game_stl::Tidy(&left);game_stl::Tidy(&center);game_stl::Tidy(&right);
}
}
namespace leaf {
void Save_Replay_VH() {
    WString name{};name.Capacity=7;
    auto key=Literal_VH(reimpl::at<const char>(0x140816a80),25,31);
    Get_Gadget_Wide_Name_TY(Gui_VH(),*reimpl::at<std::int32_t>(0x140a11c00),Key_VH(key),&name);game_stl::Tidy(&key);
    auto autoSave=Literal_VH("AutoSave",8,15);WString wideAuto;
    Construct_Wide_From_UTF8_BP(&wideAuto,Key_VH(autoSave));
    bool same=name.Size==wideAuto.Size;
    if(same)for(std::uint64_t i=0;i<name.Size;++i)if(name.c_str()[i]!=wideAuto.c_str()[i]){same=false;break;}
    game_stl::Tidy(&wideAuto);game_stl::Tidy(&autoSave);
    if(same) {
        auto empty=Wide_VH(0x1407ff7e8,0);key=Literal_VH(reimpl::at<const char>(0x140816a80),25,31);
        Set_Named_Control_Text_UC(Gui_VH(),*reimpl::at<std::int32_t>(0x140a11c00),&key,&empty);game_stl::Tidy(&key);game_stl::Tidy(&empty);
    } else if(name.Size==0) {
        key=Literal_VH(reimpl::at<const char>(0x140816a80),25,31);
        Select_Named_Gadget_PC(Gui_VH(),*reimpl::at<std::int32_t>(0x140a11c00),&key,1);game_stl::Tidy(&key);
        auto right=Wide_VH(0x1407ff7e8,0);auto center=Wide_VH(0x1407ff7e8,0);auto left=Wide_VH(0x1407fff88,14);auto caption=Wide_VH(0x1408169d0,20);
        Dialog_VH(0x1400e42f0,caption,left,center,right);
        game_stl::Tidy(&caption);game_stl::Tidy(&left);game_stl::Tidy(&center);game_stl::Tidy(&right);
    } else {
        key=Literal_VH(reimpl::at<const char>(0x140816a68),20,31);
        const auto selected=engine::ui::Selected_Named_Listbox_Row_Id(Gui_VH(),*reimpl::at<std::int32_t>(0x140a11c00),&key);game_stl::Tidy(&key);
        *reimpl::at<std::int32_t>(0x140a11c0c)=selected;
        auto* stored=reimpl::at<WString>(0x140a11c10);Assign_Wide_Text_TC(stored,name.c_str(),name.Size);
        if(*reimpl::at<std::int32_t>(0x140a11c0c)!=*reimpl::at<std::int32_t>(0x140a11c08))Confirm_Replay_VH();
        else {
            String path;Build_User_Data_Path_UA(&path,engine::saves::Recordings_Name);
            auto source=Move_String_VH(Append_VH(&path,0x140815b90,13));game_stl::Tidy(&path);
            // Concatenation's second position is explicitly unused in the recovered callee.
            // The original loads a dead, uninitialized byte for it at 1400e249e/24c3.
            auto slash=Literal_VH("\\",1,15);String directory;
            const auto* storedText=stored->c_str();
            Build_User_Data_Path_UA(&directory,engine::saves::Recordings_Name);String prefix;
            Concatenate_Moved_Strings_SV(&prefix,0,&directory,&slash);String narrow;
            Construct_Utf8_From_Wide_BV(&narrow,storedText);String full;
            Concatenate_Moved_Strings_SV(&full,0,&prefix,&narrow);
            auto destination=Move_String_VH(Append_VH(&full,0x140816aa8,4));
            game_stl::Tidy(&full);game_stl::Tidy(&prefix);game_stl::Tidy(&directory);game_stl::Tidy(&slash);game_stl::Tidy(&narrow);
            auto* first=*reimpl::at<String*>(0x140a62160);auto* last=*reimpl::at<String*>(0x140a62168);auto* cursor=first;
            for(;cursor!=last;++cursor) {
                if(cursor->Size==destination.Size && foundation::Compare_Byte_Spans(cursor->c_str(),destination.c_str(),cursor->Size)==0)break;
            }
            if(cursor!=last)Confirm_Replay_VH();
            else {
                reimpl::original<void(*)()>(0x1400e0ee0)();
                // IAT 1407fd1e0 is CopyFileA; rcx source, rdx destination, r8d false.
                const BOOL copied=(*reimpl::at<BOOL(WINAPI*)(LPCSTR,LPCSTR,BOOL)>(reimpl::Import::KERNEL32_CopyFileA))(source.c_str(),destination.c_str(),FALSE);
                auto right=Wide_VH(0x1407ff7e8,0);auto center=Wide_VH(0x1407ff7e8,0);auto left=Wide_VH(0x1407fff88,14);
                auto caption=Wide_VH(copied?0x140802768:0x140816a00,copied?13:16);
                Dialog_VH(0x1400e42f0,caption,left,center,right);
                game_stl::Tidy(&caption);game_stl::Tidy(&left);game_stl::Tidy(&center);game_stl::Tidy(&right);
            }
            game_stl::Tidy(&destination);game_stl::Tidy(&source);
        }
    }
    game_stl::Tidy(&name);
}
REIMPL_REPLACE(0x1400e1d30,leaf::Save_Replay_VH);
}
