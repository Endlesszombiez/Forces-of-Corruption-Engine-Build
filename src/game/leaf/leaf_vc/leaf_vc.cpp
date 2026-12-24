#include "game/ui/campaign_menu.hpp"
#include "game/leaf/leaf_act/leaf_api_act.hpp"
#include "game/leaf/leaf_vd/leaf_api_vd.hpp"
#include "game/ui/menu_dialogs.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/ui/deferred_dialog.hpp"
#include "game/ui/chat_dialog.hpp"
#include "game/leaf/leaf_ye/leaf_api_ye.hpp"
#include <bit>
#include "game/leaf/leaf_e/leaf_e.hpp"
#include "game/leaf/leaf_qy/leaf_api_qy.hpp"
#include "game/foundation/scalar_one.hpp"
#include "game/ui/dialog_activity.hpp"
#include "game/camera/motion_runtime.hpp"
#include "game/audio/speech_database.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/lua/script/string_value.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/ui/named_control.hpp"
#include "game/render/player_palette.hpp"
#include "game/render/color_components.hpp"
#include "game/profile/player_profile.hpp"
#include "game/render/hardware_capture.hpp"
#include "game/render/texture_policy.hpp"
#include "game/render/multisample_quality.hpp"
#include "game/localization/database.hpp"
// Original names unknown: dialog initialization and hardware-profile capture.
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "core/hook.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_vc/leaf_api_vc.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_uz/leaf_api_uz.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
#include "game/leaf/leaf_uc/leaf_api_uc.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_bi/leaf_api_bi.hpp"
#include "game/leaf/leaf_rd/leaf_api_rd.hpp"
#include "game/leaf/leaf_ra/leaf_api_ra.hpp"
#include "game/leaf/leaf_uu/leaf_api_uu.hpp"
#include "game/leaf/leaf_ui/leaf_api_ui.hpp"
#include "game/leaf/leaf_va/leaf_api_va.hpp"
#include "game/leaf/leaf_uw/leaf_api_uw.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_cl/leaf_api_cl.hpp"
#include "game/leaf/leaf_sd/leaf_api_sd.hpp"
#include "game/leaf/leaf_uy/leaf_api_uy.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_kw/leaf_api_kw.hpp"
#include "game/leaf/leaf_ku/leaf_api_ku.hpp"
#include "game/leaf/leaf_gz/leaf_api_gz.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_lo/leaf_api_lo.hpp"
#include "game/leaf/leaf_sg/leaf_api_sg.hpp"
#include "game/leaf/leaf_rv/leaf_api_rv.hpp"
#include "game/leaf/leaf_sx/leaf_api_sx.hpp"
#include "game/leaf/leaf_uv/leaf_api_uv.hpp"
#include "game/leaf/leaf_fv/leaf_api_fv.hpp"
#include "game/lua/script/lua_script.hpp"
#include <cstring>
#include <cwchar>
#include <algorithm>

namespace {
using String = game_stl::String;
using WString = game_stl::WString;
const std::string* Key_VC(const String* s) { return reinterpret_cast<const std::string*>(s); }
void* GUI_VC() { return engine::ui::Primary_GUI_Field<void,0>(); }
// Keep the ID live across name allocation/localization, including reentrant changes.
struct Dialog_Source_VC {
    std::uintptr_t Original;
    const std::int32_t* Native;
    Dialog_Source_VC(std::uintptr_t va):Original(va),Native(nullptr){}
    Dialog_Source_VC(const std::int32_t* id):Original(0),Native(id){}
};
std::int32_t Dialog_VC(Dialog_Source_VC source) { return source.Native?*source.Native:*reimpl::at<std::int32_t>(source.Original); }
String Literal_VC(const char* text, std::uint64_t length) {
    String s;
    s.Size = length;
    s.Capacity = length < 16 ? 15 : (length | 15);
    char* dest = s.Buffer;
    if (length >= 16) dest = s.Pointer = static_cast<char*>(game_stl::Game_New(s.Capacity + 1));
    std::memcpy(dest, text, static_cast<std::size_t>(length));
    dest[length] = 0;
    return s;
}
String Assigned_VC(const char* text, std::uint64_t length) {
    String s{}; s.Capacity = 15;
    leaf::Assign_String_TA(&s,text,length);
    return s;
}
void Create_VC(std::uintptr_t id, const char* text, std::uint64_t length, std::uintptr_t callback, std::uint32_t position=0, std::uint8_t flag=1) {
    String name=Literal_VC(text,length);
    *reimpl::at<std::uint32_t>(id)=leaf::Create_Named_Dialog_UZ(GUI_VC(),&name,reimpl::at<void>(callback),position,flag,::engine::constants::Scalar_One,1);
    game_stl::Tidy(&name);
}
void Close_Button_VC(Dialog_Source_VC id) {
    String name=Literal_VC("IDC_DIALOG_CLOSE_BUTTON",23);
    leaf::Set_Gadget_Visible_NY(GUI_VC(),Dialog_VC(id),Key_VC(&name),0);
    game_stl::Tidy(&name);
}
void Select_VC(Dialog_Source_VC id,const char* text,std::uint64_t length) {
    String name=Literal_VC(text,length);
    leaf::Select_Named_Gadget_PC(GUI_VC(),Dialog_VC(id),&name,1);
    game_stl::Tidy(&name);
}
void* Find_Dialog_VC(Dialog_Source_VC id) {
    return leaf_e::ObjectList_Find_By_Key(static_cast<leaf_e::ObjectListOwner*>(GUI_VC()),Dialog_VC(id));
}
void Text_VC(Dialog_Source_VC id,String* name,void* text) {
    leaf::Set_Gadget_Text_NY(GUI_VC(),Dialog_VC(id),Key_VC(name),text);
}
void Label_VC(Dialog_Source_VC id,const char* key,std::uint64_t length,const void* text,bool localized,bool assigned=false) {
    // The name exists before localization, as in the original.
    String name=assigned?Assigned_VC(key,length):Literal_VC(key,length);
    void* value=const_cast<void*>(text);
    if(localized) value=leaf::Find_Or_Add_Wide_Text_UU(localization::Master_As<void>(),text);
    Text_VC(id,&name,value);
    game_stl::Tidy(&name);
}
void Empty_Label_VC(Dialog_Source_VC id,const char* key,std::uint64_t length,bool assigned=false) {
    WString empty{};empty.Capacity=7;
    leaf::Assign_Wide_Text_TC(&empty,L"",0);
    Label_VC(id,key,length,&empty,false,assigned);
    game_stl::Tidy(&empty);
}
void Button_VC(Dialog_Source_VC id,const char* key,std::uint64_t length,const WString* text) {
    String name=Assigned_VC(key,length);
    if(text->Size) {
        void* value=leaf::Find_Or_Add_Wide_Text_UU(localization::Master_As<void>(),text);
        Text_VC(id,&name,value);
    } else leaf::Invoke_Named_Control_Slot12_RD(GUI_VC(),Dialog_VC(id),Key_VC(&name));
    game_stl::Tidy(&name);
}
} // namespace

namespace leaf {
void Show_Dialog_Box_VC(std::uintptr_t context,const void* caption_arg,const void* left_arg,const void* center_arg,const void* right_arg,const void* text1_arg,const void* text2_arg,const void* text3_arg,const void* custom_arg,std::uint8_t centered) {
    if(engine::ui::Deferred_Dialog().Active==1 && Find_Dialog_VC(&engine::ui::Deferred_Dialog().Id))return;
    const auto* caption=static_cast<const WString*>(caption_arg);
    const auto* left=static_cast<const WString*>(left_arg);
    const auto* center=static_cast<const WString*>(center_arg);
    const auto* right=static_cast<const WString*>(right_arg);
    String name{};name.Capacity=15;
    if(custom_arg) {
        const auto* custom=static_cast<const String*>(custom_arg);
        Assign_String_TA(&name,custom->c_str(),std::strlen(custom->c_str()));
    } else {
        const char* layout=center->Size?"IDD_DIALOG_BOX":right->Size?"IDD_DIALOG_BOX2":left->Size?"IDD_DIALOG_BOX1":"IDD_DIALOG_BOX0";
        Assign_String_TA(&name,layout,std::strlen(layout));
        if(centered) {
            if(name.Capacity-name.Size<9) {
                leaf::Grow_String_Append_SW(&name,9,0,"_CENTERED",9);
            } else {
                char* data=name.Capacity>=16?name.Pointer:name.Buffer;
                const auto old=name.Size;name.Size+=9;
                std::memmove(data+old,"_CENTERED",9);data[old+9]=0;
            }
        }
    }
    engine::ui::Deferred_Dialog().Id=std::bit_cast<std::int32_t>(Create_Named_Dialog_UZ(GUI_VC(),&name,reinterpret_cast<void*>(&leaf::Dialog_Button_Event_QY),0,1,::engine::constants::Scalar_One,1));
    game_stl::Tidy(&name);
    Close_Button_VC(&engine::ui::Deferred_Dialog().Id);
    if(caption->Size) Label_VC(&engine::ui::Deferred_Dialog().Id,"IDC_CAPTION",11,caption,true);
    else Empty_Label_VC(&engine::ui::Deferred_Dialog().Id,"IDC_CAPTION",11);
    const auto* text1=static_cast<const WString*>(text1_arg);
    const auto* text2=static_cast<const WString*>(text2_arg);
    const auto* text3=static_cast<const WString*>(text3_arg);
    if(text1 && text1->Size)Label_VC(&engine::ui::Deferred_Dialog().Id,"IDC_USER_TEXT_STRING_1",22,text1,false);
    else Empty_Label_VC(&engine::ui::Deferred_Dialog().Id,"IDC_USER_TEXT_STRING_1",22);
    if(text2 && text2->Size)Label_VC(&engine::ui::Deferred_Dialog().Id,"IDC_USER_TEXT_STRING_2",22,text2,false);
    else Empty_Label_VC(&engine::ui::Deferred_Dialog().Id,"IDC_USER_TEXT_STRING_2",22,true);
    if(text3 && text3->Size)Label_VC(&engine::ui::Deferred_Dialog().Id,"IDC_USER_TEXT_STRING_3",22,text3,false,true);
    else Empty_Label_VC(&engine::ui::Deferred_Dialog().Id,"IDC_USER_TEXT_STRING_3",22,true);
    Button_VC(&engine::ui::Deferred_Dialog().Id,"IDC_DIALOG_BOX_BUTTON_LEFT",26,left);
    Button_VC(&engine::ui::Deferred_Dialog().Id,"IDC_DIALOG_BOX_BUTTON_CENTER",28,center);
    Button_VC(&engine::ui::Deferred_Dialog().Id,"IDC_DIALOG_BOX_BUTTON_RIGHT",27,right);
    engine::ui::Deferred_Dialog().Result=0;
    engine::ui::Deferred_Dialog().Callback=context;
    engine::ui::Deferred_Dialog().Active=1;
}
REIMPL_REPLACE(0x140099d90,leaf::Show_Dialog_Box_VC);

void Show_Enter_Password_VC(std::uintptr_t context,const void* password_arg) {
    if(*reimpl::at<std::uint8_t>(0x140a61ec0)==1)return;
    Create_VC(0x140a11428,"IDD_ENTER_GAME_PASSWORD_DIALOG",30,0x1400a4130);
    *reimpl::at<std::uintptr_t>(0x140a61ec8)=context;
    const auto* password=static_cast<const WString*>(password_arg);
    auto* saved=reimpl::at<WString>(0x140a11430);
    if(password!=saved)Assign_Wide_Text_TC(saved,password->c_str(),password->Size);
    Close_Button_VC(0x140a11428);
    String name=Literal_VC("IDC_INTERNET_GAME_PASSWORD_EDIT",31);
    Set_Named_Control_Flag_138(GUI_VC(),Dialog_VC(0x140a11428),&name,1);
    game_stl::Tidy(&name);
    Select_VC(0x140a11428,"IDC_INTERNET_GAME_PASSWORD_EDIT",31);
    *reimpl::at<std::uint8_t>(0x140a61ec0)=1;
}
REIMPL_REPLACE(0x1400a3db0,leaf::Show_Enter_Password_VC);

void Show_Ingame_Chat_VC() {
    if(engine::ui::Chat_Dialog().Active==1 && Find_Dialog_VC(&engine::ui::Chat_Dialog().Id))return;
    if(engine::ui::Dialog_Activity().Disconnect)return;
    String layout=Literal_VC("IDD_INGAME_CHAT_DIALOG",22);
    engine::ui::Chat_Dialog().Id=std::bit_cast<std::int32_t>(leaf::Create_Named_Dialog_UZ(GUI_VC(),&layout,reinterpret_cast<void*>(&leaf::Handle_In_Game_Chat_YE),1,0,::engine::constants::Scalar_One,1));
    game_stl::Tidy(&layout);
    Select_VC(&engine::ui::Chat_Dialog().Id,"IDC_IME_EDITBOX",15);
    WString text{};text.Capacity=7;
    Assign_Wide_Text_TC(&text,L"...",3);
    String name=Literal_VC("IDC_IME_EDITBOX",15);
    Set_Named_Control_Text_UC(GUI_VC(),Dialog_VC(&engine::ui::Chat_Dialog().Id),&name,&text);
    game_stl::Tidy(&name);game_stl::Tidy(&text);
    name=Literal_VC("IDC_IME_EDITBOX",15);
    engine::ui::Set_Named_Control_Text_Limit(GUI_VC(),Dialog_VC(&engine::ui::Chat_Dialog().Id),Key_VC(&name),160);
    game_stl::Tidy(&name);
    text={};text.Capacity=7;Assign_Wide_Text_TC(&text,L"",0);
    name=Literal_VC("IDC_IME_EDITBOX",15);
    Set_Named_Control_Text_UC(GUI_VC(),Dialog_VC(&engine::ui::Chat_Dialog().Id),&name,&text);
    game_stl::Tidy(&name);game_stl::Tidy(&text);
    name=Literal_VC("IDC_TEAM_MEMBERS_ONLY",21);
    Dispatch_Gadget_Flag22_BS(GUI_VC(),Dialog_VC(&engine::ui::Chat_Dialog().Id),Key_VC(&name),engine::ui::Chat_Dialog().Team_Only);
    game_stl::Tidy(&name);
    engine::ui::Chat_Dialog().Active=1;
}
REIMPL_REPLACE(0x1400a4730,leaf::Show_Ingame_Chat_VC);

void Show_Main_Campaign_VC() {
    if(engine::ui::Menu_Dialogs().Main_Campaign)return;
    auto& menu = engine::ui::Campaign_Menu();
    menu = {};
    auto name = Literal_VC("IDD_MAIN_CAMPAIGN_DIALOG", 24);
    menu.Dialog = static_cast<std::int32_t>(Create_Named_Dialog_UZ(
        GUI_VC(), &name, reinterpret_cast<void*>(&Process_Campaign_Menu_Event_ACT), 9, 1, 1.0f, 1));
    game_stl::Tidy(&name);
    if (menu.Dialog == -1) {
        Initialize_Single_Player_Menu_VD();
        return;
    }
    engine::ui::Menu_Dialogs().Main_Campaign = 1;
    Close_Button_VC(&menu.Dialog);
    // The shared +0x9c control field is the group id for a radio button.
    for (const char* radio : {"IDC_RADIO_EASY", "IDC_RADIO_MEDIUM", "IDC_RADIO_HARD"}) {
        name = Literal_VC(radio, std::strlen(radio));
        engine::ui::Set_Named_Listbox_Visible_Count(GUI_VC(), menu.Dialog, Key_VC(&name), 1);
        game_stl::Tidy(&name);
    }
    name = Literal_VC("IDC_RADIO_MEDIUM", 16);
    Dispatch_Gadget_Flag21_BS(GUI_VC(), menu.Dialog, Key_VC(&name), 1);
    game_stl::Tidy(&name);
    name = Literal_VC("IDC_LOAD_FACTION_A_PROGRESS", 27);
    Set_Gadget_Visible_NY(GUI_VC(), menu.Dialog, Key_VC(&name), 0);
    game_stl::Tidy(&name);
}
REIMPL_REPLACE(0x1400c4d90,leaf::Show_Main_Campaign_VC);

void Show_Auto_Resolve_Results_VC(void* input) {
    if(*reimpl::at<std::uint8_t>(0x140a61c28)==1)return;
    Create_VC(0x140a11030,"IDD_AUTO_RESOLVE_RESULT_DIALOG",30,0x140085240);
    Close_Button_VC(0x140a11030);
    Populate_Battle_Loss_Lists_UI(input);
    *reimpl::at<std::uint8_t>(0x140a61c28)=1;
}
REIMPL_REPLACE(0x140085050,leaf::Show_Auto_Resolve_Results_VC);

void Show_IME_Test_VC() {
    if(*reimpl::at<std::uint8_t>(0x140a62648)==1)return;
    Create_VC(0x140a12368,"IDD_IME_TEST_DIALOG",19,0x14012b030);
    Select_VC(0x140a12368,"IDC_IME_TEST_EDITBOX",20);
    *reimpl::at<std::uint8_t>(0x140a62648)=1;
}
REIMPL_REPLACE(0x14012ae70,leaf::Show_IME_Test_VC);

bool Find_Normalized_Value_VC(void* self,const void* name,void** output) {
    return Find_Normalized_Named_Value_VA(self,name,output);
}
REIMPL_REPLACE(0x14046e900,leaf::Find_Normalized_Value_VC);

luascript::LuaTable* Return_Thread_Callstacks_VC(void*,void* script) {
    auto* value=static_cast<luascript::LuaString*>(game_stl::Game_New(0x30));
    if(!value)return nullptr;
    void* text=Build_Thread_Callstacks_UW(script);
    value->RefCount=0;
    engine::lua::Initialize_String_Header(value);
    Copy_String_Construct(&value->Value,text);
    auto* table=luascript::Alloc_Lua_Table();
    // LuaValue<string,6> slots 0/1: RefCountClass AddRef/Release,
    // implementations 0x1401f92b0 / 0x1401f92c0; all return uint32.
    luascript::Push(table,value);
    return table;
}
REIMPL_REPLACE(0x140254cb0,leaf::Return_Thread_Callstacks_VC);
} // namespace leaf

namespace {
// Text override returned by 0x1401c3140; copied fields match +0..+0x57.
struct Text_Override_VC {
    WString Text;
    std::uint64_t Value;
    std::uint32_t Id;
    float Color[4];
    float Alternate[4];
    std::uint8_t Flag, Other;
    std::uint8_t Pad[2];
    float Scale;
    std::uint32_t Tail;
};
static_assert(offsetof(Text_Override_VC,Text)==0);
static_assert(offsetof(Text_Override_VC,Value)==0x20);
static_assert(offsetof(Text_Override_VC,Id)==0x28);
static_assert(offsetof(Text_Override_VC,Color)==0x2c);
static_assert(offsetof(Text_Override_VC,Alternate)==0x3c);
static_assert(offsetof(Text_Override_VC,Flag)==0x4c);
static_assert(offsetof(Text_Override_VC,Other)==0x4d);
static_assert(offsetof(Text_Override_VC,Scale)==0x50);
static_assert(offsetof(Text_Override_VC,Tail)==0x54);
static_assert(sizeof(Text_Override_VC)==0x58);

void Combo_Item_VC(String* name,void* text,std::int32_t value,Text_Override_VC* style,std::int32_t order) {
    engine::ui::Add_Named_Combobox_Item(GUI_VC(),Dialog_VC(0x140a11880),Key_VC(name),text,value,style->Color,style->Alternate,order,1);
}
}
namespace leaf {
void Show_Lobby_Filter_VC() {
    if(*reimpl::at<std::uint8_t>(0x140a61f9c)==1)return;
    Create_VC(0x140a11880,"IDD_LOBBY_GAME_LIST_FILTER_DIALOG",33,0x1400c47a0);
    *reimpl::at<std::uint32_t>(0x140a61fa0)=*reimpl::at<std::uint32_t>(0x140a61fa8);
    *reimpl::at<std::uint32_t>(0x140a11884)=*reimpl::at<std::uint32_t>(0x140a1188c);
    String name=Literal_VC("IDC_GAME_TYPE_FILTER_COMBO",26);
    const auto* source=static_cast<const Text_Override_VC*>(Find_Override_Record_KW(GUI_VC(),static_cast<std::uint32_t>(Dialog_VC(0x140a11880)),&name,12));
    Text_Override_VC style;
    style.Text.Pointer=nullptr;style.Text.Size=0;style.Text.Capacity=0;
    const auto count=source->Text.Size;
    if(count<8) {std::memcpy(style.Text.Buffer,source->Text.c_str(),16);style.Text.Capacity=7;}
    else {
        const auto capacity=(std::min)(count|7,std::uint64_t{0x7ffffffffffffffe});
        style.Text.Pointer=static_cast<wchar_t*>(Allocate_Count_Wchars_IY(&style.Text,capacity+1));
        std::memmove(style.Text.Pointer,source->Text.c_str(),static_cast<std::size_t>(count*2+2));
        style.Text.Capacity=capacity;
    }
    style.Text.Size=count;style.Value=source->Value;style.Id=source->Id;
    Copy_Float4(style.Color,source->Color);Copy_Float4(style.Alternate,source->Alternate);
    style.Flag=source->Flag;style.Other=source->Other;style.Scale=source->Scale;style.Tail=source->Tail;
    game_stl::Tidy(&name);
    auto** types=reimpl::at<const char*>(0x140a11460);
    for(std::int32_t i=1;i<5;++i) {
        name=Literal_VC("IDC_GAME_TYPE_FILTER_COMBO",26);
        void* text=Find_Localized_Text_UP(localization::Master_As<void>(),types[i-1]);
        Combo_Item_VC(&name,text,i,&style,i);game_stl::Tidy(&name);
    }
    name=Literal_VC("IDC_GAME_TYPE_FILTER_COMBO",26);
    void* text=Find_Localized_Text_UP(localization::Master_As<void>(),reimpl::at<char>(0x140815708));
    Combo_Item_VC(&name,text,0,&style,5);game_stl::Tidy(&name);
    wchar_t number[32];
    auto numeric=[&](const char* key,std::uint64_t length,std::int32_t value,bool assigned) {
        Format_Wide_Counted_IY(number,32,L"%d",value);
        WString wide{};wide.Capacity=7;Assign_Wide_Text_TC(&wide,number,std::wcslen(number));
        name=assigned?Assigned_VC(key,length):Literal_VC(key,length);
        Combo_Item_VC(&name,&wide,value,&style,value);
        game_stl::Tidy(&name);game_stl::Tidy(&wide);
    };
    for(std::int32_t i=2;i<=9;++i)numeric("IDC_MIN_PLAYERS_FILTER_COMBO",28,i,false);
    for(std::int32_t i=2;i<=9;++i)numeric("IDC_MAX_PLAYERS_FILTER_COMBO",28,i,false);
    name=Literal_VC("IDC_MAX_PING_FILTER_COMBO",25);
    text=Find_Localized_Text_UP(localization::Master_As<void>(),reimpl::at<char>(0x140815768));
    Combo_Item_VC(&name,text,0,&style,0);game_stl::Tidy(&name);
    for(std::int32_t i=100;i<=1000;i+=100)numeric("IDC_MAX_PING_FILTER_COMBO",25,i,true);
    Update_Server_Filter_Controls_KU();
    *reimpl::at<std::uint8_t>(0x140a61f9c)=1;
    game_stl::Tidy(&style.Text);
}
REIMPL_REPLACE(0x1400c3d40,leaf::Show_Lobby_Filter_VC);

void Show_Tutorial_VC(const char* text_key,std::uint8_t hide_continue) {
    *reimpl::at<std::uint8_t>(0x140a62619)=hide_continue;
    if(*reimpl::at<std::uint8_t>(0x140a62618)==1)return;
    if(tiny::Get_Byte_Field<0x34a>(engine::camera::Motion_Field<void,0x0>()))Reset_State_Block(engine::camera::Motion_Field<void,0x0>());
    float color[4];Float4_Set_One(color);
    Store_Byte_As_Unit_Float_LO_Entry(color,255);
    engine::graphics::Set_Color_Green(color,255);
    engine::graphics::Set_Color_Blue(color,255);
    engine::graphics::Set_Color_Alpha(color,255);
    Create_VC(0x140a122c8,"IDD_TUTORIAL_DIALOG",19,0x1401243f0);
    String name=Literal_VC("IDC_TUTORIAL_TEXT",17);
    engine::ui::Set_Named_Control_Active(GUI_VC(),Dialog_VC(0x140a122c8),Key_VC(&name),false);game_stl::Tidy(&name);
    if(hide_continue) {
        name=Literal_VC("IDC_CONTINUE",12);
        Invoke_Named_Control_Slot12_RD(GUI_VC(),Dialog_VC(0x140a122c8),Key_VC(&name));game_stl::Tidy(&name);
    }
    if(text_key) {
        Assign_String_TA(reimpl::at<void>(0x140a122d0),text_key,std::strlen(text_key));
        game_stl::Vector<WString> lines{};
        name=Literal_VC("IDC_TUTORIAL_TEXT",17);
        void* text=Find_Localized_Text_UP(localization::Master_As<void>(),text_key);
        Wrap_Gadget_Text_By_Name_BS(GUI_VC(),Dialog_VC(0x140a122c8),Key_VC(&name),static_cast<const std::wstring*>(text),reinterpret_cast<std::vector<std::wstring>*>(&lines));
        game_stl::Tidy(&name);
        if(lines.Last-lines.First!=0) {
            std::uint32_t index=0;
            for(auto* line=lines.First;line!=lines.Last;++line) {
                name=Literal_VC("IDC_TUTORIAL_TEXT",17);
                Dispatch_Named_Dialog_Entry_Thunk(GUI_VC(),Dialog_VC(0x140a122c8),Key_VC(&name),line,index,color,color,0,0,1,0);
                ++index;game_stl::Tidy(&name);
            }
            name=Literal_VC("IDC_TUTORIAL_TEXT",17);
            engine::ui::Reset_Named_Listbox_Scroll(GUI_VC(),Dialog_VC(0x140a122c8),Key_VC(&name));game_stl::Tidy(&name);
            name=Literal_VC("IDC_TUTORIAL_TEXT",17);
            engine::ui::Select_Named_Listbox_Row(GUI_VC(),Dialog_VC(0x140a122c8),Key_VC(&name),0);game_stl::Tidy(&name);
        }
        if(lines.First) {
            for(auto* line=lines.First;line!=lines.Last;++line)game_stl::Tidy(line);
            game_stl::Deallocate_Bytes(lines.First,static_cast<std::uint64_t>(reinterpret_cast<std::uintptr_t>(lines.End)-reinterpret_cast<std::uintptr_t>(lines.First))&~std::uint64_t{31});
        }
    }
    *reimpl::at<std::uint8_t>(0x140a62618)=1;
}
REIMPL_REPLACE(0x140123d70,leaf::Show_Tutorial_VC);
} // namespace leaf
#include "game/leaf/leaf_td/leaf_api_td.hpp"

namespace {
void Move_Wide_VC(WString* dest,WString* source) {
    if(dest==source)return;
    game_stl::Tidy(dest);*dest=*source;
    source->Size=0;source->Capacity=7;source->Buffer[0]=0;
}
void Prepend_Wide_VC(WString* dest,const WString* source) {
    const auto count=source->Size;
    const auto old=dest->Size;
    const auto* input=source->c_str();
    if(dest->Capacity-old<count) {
        leaf::Grow_Insert_WString_TD(dest,count,0,0,input,count);return;
    }
    dest->Size=old+count;
    auto* data=dest->Capacity>=8?dest->Pointer:dest->Buffer;
    auto prefix=count;
    const auto address=reinterpret_cast<std::uintptr_t>(data);
    const auto input_address=reinterpret_cast<std::uintptr_t>(input);
    if(address<input_address+count*2 && input_address<=address+old*2) {
        prefix=0;
        if(input_address<address)prefix=(address-input_address)/2;
    }
    std::memmove(data+count,data,static_cast<std::size_t>(old*2+2));
    std::memmove(data,input,static_cast<std::size_t>(prefix*2));
    std::memmove(data+prefix,input+prefix+count,static_cast<std::size_t>((count-prefix)*2));
}
void Colored_Text_VC(String* name,WString* text) {
    auto* color=static_cast<const float*>(engine::graphics::Palette_Color(1));
    leaf::Set_Gadget_Text_Color_By_Name_BS(GUI_VC(),Dialog_VC(0x140a12238),Key_VC(name),reinterpret_cast<const std::wstring*>(text),color);
}
}
namespace leaf {
void Refresh_Text_Selection_VC() {
    WString selected{};selected.Capacity=7;
    WString description{};description.Capacity=7;
    String name=Literal_VC("IDC_TEXTID_LIST",15);
    const auto selection=static_cast<std::int32_t>(Read_Entry_Wide_Text_BP(GUI_VC(),Dialog_VC(0x140a12238),Key_VC(&name),&selected,nullptr,nullptr,nullptr));
    game_stl::Tidy(&name);
    *reimpl::at<std::int32_t>(0x140a1223c)=selection;
    String alias{};alias.Capacity=15;
    if(selection<0)Format_Wide_String_TZ(&description,reimpl::at<wchar_t>(0x140816e20));
    else {
        const auto count=localization::Row_Count(*reimpl::at<void*>(0x140a625f8));
        char buffer[1024];
        Format_Narrow_Unbounded_Flagged_IY(buffer," %d of %d",selection,count);
        Assign_String_TA(&alias,buffer,std::strlen(buffer));
        WString converted;
        auto* result=static_cast<WString*>(Construct_Wide_From_UTF8_BP(&converted,Key_VC(&alias)));
        Prepend_Wide_VC(result,&selected);
        Move_Wide_VC(&description,result);game_stl::Tidy(&converted);
    }
    name=Literal_VC("IDC_CURR_TEXTID_STATIC",22);Colored_Text_VC(&name,&description);game_stl::Tidy(&name);
    Refresh_English_List_UY();Populate_Local_Text_List_VA();
    Assign_Wide_Text_TC(&description,L" ",1);
    bool found=false;
    const auto current=*reimpl::at<std::int32_t>(0x140a1223c);
    if(current>=0) {
        String key{};key.Capacity=15;
        const auto* item=static_cast<const String*>(Get_Record32_SD(*reimpl::at<void*>(0x140a625f8),static_cast<std::uint32_t>(current)));
        if(&key!=item)Assign_String_TA(&key,item->c_str(),item->Size);
        auto* value=static_cast<const String*>(Find_Cinematic_By_Alias_CL(audio::Speech_Field<void,0x0>(),Key_VC(&key)));
        if(!value)value=static_cast<const String*>(Find_SFX_By_Alias_CL(audio::Primary_Sound_Manager_Field<void,0x0>(),Key_VC(&key)));
        if(value) {
            if(&alias!=value)Assign_String_TA(&alias,value->c_str(),value->Size);
            WString converted;
            auto* result=static_cast<WString*>(Construct_Wide_From_UTF8_BP(&converted,Key_VC(&alias)));
            Move_Wide_VC(&description,result);game_stl::Tidy(&converted);found=true;
        }
        game_stl::Tidy(&key);
    }
    name=Literal_VC("IDC_PLAYENG_BUTTON",18);
    if(found)Named_Control_Slot11_RA(GUI_VC(),Dialog_VC(0x140a12238),Key_VC(&name));
    else Invoke_Named_Control_Slot12_RD(GUI_VC(),Dialog_VC(0x140a12238),Key_VC(&name));
    game_stl::Tidy(&name);
    name=found?Assigned_VC("IDC_PLAYLOC_BUTTON",18):Literal_VC("IDC_PLAYLOC_BUTTON",18);
    if(found)Named_Control_Slot11_RA(GUI_VC(),Dialog_VC(0x140a12238),Key_VC(&name));
    else Invoke_Named_Control_Slot12_RD(GUI_VC(),Dialog_VC(0x140a12238),Key_VC(&name));
    game_stl::Tidy(&name);
    name=Assigned_VC("IDC_CURR_SFX_STATIC",19);Colored_Text_VC(&name,&description);game_stl::Tidy(&name);
    game_stl::Tidy(&alias);game_stl::Tidy(&description);game_stl::Tidy(&selected);
}
REIMPL_REPLACE(0x1401229e0,leaf::Refresh_Text_Selection_VC);
} // namespace leaf

namespace leaf {
} // namespace leaf
