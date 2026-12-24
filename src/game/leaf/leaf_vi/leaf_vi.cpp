#include "game/ui/staging_menu.hpp"
#include "game/ui/staging_options.hpp"
#include "game/config/game_constants.hpp"
#include "game/ui/dialog_storage.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_ra/leaf_api_ra.hpp"
#include <algorithm>
#include "game/factions/database_runtime.hpp"
#include "game/audio/speech_database.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/foundation/path.hpp"
#include "game/platform/steam_lobby.hpp"
#include "game/profile/player_profile.hpp"
#include "game/localization/database.hpp"
// Leaf VI: original names unknown except the text builder's debug name.
#include "core/hook.hpp"
#include "game/ui/named_control.hpp"
#include "game/core/debug.hpp"
#include "game/io/file_class.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_vi/leaf_api_vi.hpp"
#include "game/leaf/leaf_io/leaf_api_io.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_vf/leaf_api_vf.hpp"
#include "game/leaf/leaf_vg/leaf_api_vg.hpp"
#include "game/leaf/leaf_ve/leaf_api_ve.hpp"
#include "game/leaf/leaf_uz/leaf_api_uz.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_kw/leaf_api_kw.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include "game/leaf/leaf_rd/leaf_api_rd.hpp"
#include "game/leaf/leaf_us/leaf_api_us.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_jj/leaf_api_jj.hpp"
#include "game/leaf/leaf_kp/leaf_api_kp.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_ml/leaf_api_ml.hpp"
#include "game/leaf/leaf_ms/leaf_api_ms.hpp"
#include "game/leaf/leaf_kc/leaf_api_kc.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_cn/leaf_api_cn.hpp"
#include "game/leaf/leaf_uu/leaf_api_uu.hpp"
#include "game/leaf/leaf_vd/leaf_api_vd.hpp"
#include "game/leaf/leaf_ts/leaf_api_ts.hpp"
#include "game/leaf/leaf_py/leaf_api_py.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/statics/msvc_stl.hpp"
#include <windows.h>
#include <cstddef>
#include <cstring>
#include <limits>

namespace {
using String = game_stl::String;
using WString = game_stl::WString;
#define FIELD_VI(T, F, O) static_assert(offsetof(T, F) == O)
// GameTextClass row, from 1401fb750 and 1401fb6d0 (stride 1b0).
struct Text_Row_VI {
    std::uint32_t Checksum; std::uint32_t Padding04;
    String Key; String Comment; std::uint32_t Flags; std::uint32_t Index;
    WString Translations[11];
};
FIELD_VI(Text_Row_VI,Checksum,0); FIELD_VI(Text_Row_VI,Key,8);
FIELD_VI(Text_Row_VI,Comment,0x28); FIELD_VI(Text_Row_VI,Flags,0x48);
FIELD_VI(Text_Row_VI,Index,0x4c); FIELD_VI(Text_Row_VI,Translations,0x50);
static_assert(sizeof(Text_Row_VI)==0x1b0);
// GUI override record, copied by 1400eabc8..1400eac1e.
struct Control_Style_VI {
    WString Text; std::uint64_t Value; std::uint32_t Flags;
    float Primary[4]; float Secondary[4]; std::uint8_t Enabled,Selected;
    std::uint8_t Padding4e[2]; float Scale; std::uint32_t Tail;
};
FIELD_VI(Control_Style_VI,Text,0); FIELD_VI(Control_Style_VI,Value,0x20);
FIELD_VI(Control_Style_VI,Flags,0x28); FIELD_VI(Control_Style_VI,Primary,0x2c);
FIELD_VI(Control_Style_VI,Secondary,0x3c); FIELD_VI(Control_Style_VI,Enabled,0x4c);
FIELD_VI(Control_Style_VI,Selected,0x4d); FIELD_VI(Control_Style_VI,Scale,0x50);
FIELD_VI(Control_Style_VI,Tail,0x54); static_assert(sizeof(Control_Style_VI)==0x58);
// Internet player: constructor 14002c1f0 writes through 1d7. Local frame
// rbp-80..rbp+158 holds the complete 1d8-byte object.
struct Player_VI {
    WString Name; std::uint8_t Padding20[0x40]; std::uint32_t Status;
    std::uint8_t Padding64[0x2c]; std::int32_t Color; std::uint32_t Faction;
    std::int32_t Team; std::uint32_t Padding9c; std::int32_t Slot;
    std::uint8_t Paddinga4[0x1c]; std::uint16_t FlagsC0; std::uint8_t Paddingc2;
    std::uint8_t FlagsC3[2]; std::uint8_t Paddingc5[0x93]; std::int32_t Difficulty;
    std::uint8_t Padding15c[0x7c];
};
// The unaligned word at c3 is stored as bytes to avoid changing its offset.
FIELD_VI(Player_VI,Name,0); FIELD_VI(Player_VI,Status,0x60);
FIELD_VI(Player_VI,Color,0x90); FIELD_VI(Player_VI,Faction,0x94);
FIELD_VI(Player_VI,Team,0x98); FIELD_VI(Player_VI,Slot,0xa0);
FIELD_VI(Player_VI,FlagsC0,0xc0); FIELD_VI(Player_VI,FlagsC3,0xc3);
FIELD_VI(Player_VI,Difficulty,0x158); static_assert(sizeof(Player_VI)==0x1d8);
// Planet table in the command bar, 1403cd03e..1403cd04e.
struct Planet_Record_VI { void* Object; std::uint8_t Padding08[0x180]; };
static_assert(sizeof(Planet_Record_VI)==0x188); FIELD_VI(Planet_Record_VI,Object,0);
struct Command_Bar_VI { std::uint8_t Padding00[0xde0]; Planet_Record_VI* Planets; std::int32_t Count; };
FIELD_VI(Command_Bar_VI,Count,0xde8);
FIELD_VI(Command_Bar_VI,Planets,0xde0);
// RTTI 14085ca10: DynamicVectorClass<CorruptionChoiceProperties>.
struct Choice_VI { std::uint8_t Storage[0x68]; };
struct Choice_Vector_VI { void* Vtable; Choice_VI* Data; std::uint32_t Count,CapacityFlags; };
FIELD_VI(Choice_Vector_VI,Vtable,0); FIELD_VI(Choice_Vector_VI,Data,8);
FIELD_VI(Choice_Vector_VI,Count,0x10); FIELD_VI(Choice_Vector_VI,CapacityFlags,0x14);
static_assert(sizeof(Choice_Vector_VI)==0x18);
#undef FIELD_VI

void* GUI_VI() { return engine::ui::Primary_GUI_Field<void,0>(); }
const std::string* Key_VI(const String& s) { return reinterpret_cast<const std::string*>(&s); }
String Literal_VI(std::uintptr_t address,std::uint64_t size,std::uint64_t capacity) {
    String s; s.Size=size;s.Capacity=capacity;
    char* data=s.Buffer;
    if(capacity>=16) {s.Pointer=static_cast<char*>(game_stl::Game_New(capacity+1));data=s.Pointer;}
    std::memcpy(data,reimpl::at<const char>(address),static_cast<std::size_t>(size));data[size]=0;return s;
}
String Assigned_Key_VI(const char* text,std::uint64_t size) {
    String s; s.Pointer=nullptr;s.Size=0;s.Capacity=15;
    leaf::Assign_String_TA(&s,text,size);return s;
}

void Copy_Style_VI(Control_Style_VI& dest,const Control_Style_VI& source) {
    leaf::Copy_Construct_WString(&dest.Text,&source.Text);
    dest.Value=source.Value;dest.Flags=source.Flags;
    leaf::Copy_Float4(dest.Primary,source.Primary);leaf::Copy_Float4(dest.Secondary,source.Secondary);
    dest.Enabled=source.Enabled;dest.Selected=source.Selected;dest.Scale=source.Scale;dest.Tail=source.Tail;
}
void Add_Option_VI(const String& name,const char* label,std::int32_t index,Control_Style_VI& style,std::int32_t order) {
    void* text=leaf::Find_Localized_Text_UP(localization::Master_As<void>(),label);
    // Private recovered Dispatch_To_Found_Entry (leaf_i), exact declared type.
    engine::ui::Add_Named_Combobox_Item(
        GUI_VI(),*reimpl::at<std::int32_t>(0x140a11d60),Key_VI(name),text,index,style.Primary,style.Secondary,order,1);
}
void Append_Text_VI(String& dest,const char* source,std::uint64_t size) {
    if(size<=dest.Capacity-dest.Size) {
        char* data=const_cast<char*>(dest.c_str())+dest.Size;dest.Size+=size;
        std::memmove(data,source,static_cast<std::size_t>(size));data[size]=0;
    } else {
        leaf::Grow_String_Append_SW(&dest,size,0,source,size);
    }
}
// The array iterator ignores the callback result in this caller.
std::uintptr_t Destroy_Wide_Element_VI(void* text) {
    leaf::Tidy_WString_Member_Entry(text);return 0;
}
void Clear_Rows_VI(game_stl::Vector<Text_Row_VI>& rows) {
    if(rows.First) {
        for(auto* row=rows.First;row!=rows.Last;++row)leaf::Destroy_Text_Record_KP(row);
        game_stl::Deallocate_Bytes(rows.First,static_cast<std::uint64_t>(rows.End-rows.First)*sizeof(Text_Row_VI));
    }
}
}

namespace leaf {
// Callback address installed by 14004c8ad; both targets return void.
void Toggle_Game_Options_VI() {
    if(*reimpl::at<std::uint8_t>(0x140a61eb9)) Restore_Paused_State_QI(1,0);
    else Show_Game_Options_VF();
}
REIMPL_REPLACE(0x1400a3540,leaf::Toggle_Game_Options_VI);

void Find_Speech_From_Search_VI() {
    WString query;query.Pointer=nullptr;query.Size=0;query.Capacity=7;
    auto key=Literal_VI(0x140816e58,15,15);
    Get_Gadget_Wide_Name_TY(GUI_VI(),*reimpl::at<std::int32_t>(0x140a11f28),Key_VI(key),&query);
    game_stl::Tidy(&key);
    if(query.Size) {
        String narrow;Construct_Utf8_From_Wide_BV(&narrow,query.c_str());
        void* match=Find_Name_Value_Sentinel10(audio::Speech_Field<void,0x0>(),&narrow);
        game_stl::Tidy(&narrow);
        if(match) {
            key=Literal_VI(0x140817850,17,31);
            engine::ui::Select_Named_Listbox_Text(
                static_cast<std::uint8_t*>(GUI_VI()),*reimpl::at<std::int32_t>(0x140a11f28),Key_VI(key),&query);
            game_stl::Tidy(&key);Refresh_Selected_Speech_VF();
        }
    }
    game_stl::Tidy(&query);
}
REIMPL_REPLACE(0x1400f9420,leaf::Find_Speech_From_Search_VI);

void Show_Planet_Corruption_Choices_VI(void* self,void* event) {
    auto* bar=static_cast<Command_Bar_VI*>(self);
    auto* node=static_cast<leaf_c::ParentSlotNode*>(event);
    if(!bar || !node || !bar->Planets || static_cast<std::int32_t>(leaf_c::Root_Slot(node,1))!=-1)return;
    const auto index=static_cast<std::int32_t>(leaf_c::Root_Slot(node,0));
    if(index<0 || index>=bar->Count)return;
    void* planet=bar->Planets[index].Object;
    if(!planet)return;
    struct Choices : Choice_Vector_VI {
        Choices() : Choice_Vector_VI{} {
            engine::ui::Install_Command_Vector(this,engine::ui::CommandVector::Corruption);
        }
        ~Choices() { Clear_Type_Selection_Vector_PY(this); }
    } choices;
    Append_Type_Selections_TS(&choices,0,planet);
    Show_Corruption_Dialog_VF(self,&choices,0x3fffff,planet,1);
}
REIMPL_REPLACE(0x1403cd000,leaf::Show_Planet_Corruption_Choices_VI);

void Change_Lobby_Player_Type_VI(std::int32_t type,std::int32_t old_type,std::int32_t slot) {
    const auto difficulty=reimpl::original<std::int32_t(*)(std::int32_t)>(0x140101260)(type);
    if(old_type==type)return;
    WString text;text.Pointer=nullptr;text.Size=0;text.Capacity=7;
    float color[4];Float4_Set_One(color);
    auto read=[&](std::uintptr_t table) {
        const char* name=reimpl::at<const char*>(table)[slot];
        auto key=Assigned_Key_VI(name,std::strlen(name));
        const auto result=static_cast<std::int32_t>(Get_Dialog_Current_Text_US(GUI_VI(),*reimpl::at<std::int32_t>(0x1409cf0b8),Key_VI(key),&text,color,color));
        game_stl::Tidy(&key);return result;
    };
    const auto team=read(0x140a12030);const auto faction=read(0x140a11f90);const auto player_color=read(0x140a11fe0);
    if(old_type==1)Kick_Players_By_Category_CN(static_cast<void*>(engine::steam::Get_Lobby()),slot);
    else if(static_cast<std::uint32_t>(old_type)-2u<3u)Remove_Lobby_Player_UU(static_cast<void*>(engine::steam::Get_Lobby()),slot);
    Player_VI player;Construct_Internet_Player_UB(&player);
    player.Faction=*player_profile::Field<std::uint32_t>(&PlayerProfileClass::Faction)^1u;
    player.Color=slot;player.Status=0;player.FlagsC3[0]=1;player.FlagsC3[1]=0;
    player.FlagsC0=0x101;player.Slot=slot;player.Difficulty=difficulty;player.Team=1;
    if(team!=-1 && player_color!=-1 && faction!=-1) {player.Team=team;player.Faction=static_cast<std::uint32_t>(faction);player.Color=player_color;}
    if(!reimpl::original<void*(*)(void*,std::int32_t)>(0x140331d10)((&engine::factions::Primary()),static_cast<std::int32_t>(player.Faction)))player.Faction=0;
    const auto label=type==2?0x140800318: type==3?0x140800338: type==4?0x140800358:0x140800378;
    auto* name=static_cast<WString*>(Find_Localized_Text_UP(localization::Master_As<void>(),reimpl::at<const char>(label)));
    if(&player.Name!=name)Assign_Wide_Text_TC(&player.Name,name->c_str(),name->Size);
    Add_Internet_Player_VD(static_cast<void*>(engine::steam::Get_Lobby()),&player);
    Destroy_Internet_Player_KO(&player);game_stl::Tidy(&text);
}
REIMPL_REPLACE(0x14002ba70,leaf::Change_Lobby_Player_Type_VI);

void Initialize_Advanced_Options_VI(std::uint8_t flag,void* context,std::int32_t skirmish,std::int32_t position,std::int32_t kind) {
    if(*reimpl::at<std::uint8_t>(0x140a621d0)==1)return;
    *reimpl::at<std::int32_t>(0x140a621d8)=kind;
    *reimpl::at<std::int32_t>(0x140a621d4)=skirmish;
    *reimpl::at<std::uint8_t>(0x140a621d1)=flag;
    *reimpl::at<void*>(0x140a621e0)=context;
    *reimpl::at<std::int32_t>(0x140a11d64)=position;
    auto name=skirmish==0?Literal_VI(0x140816fb8,36,47):Literal_VI(0x140816fe0,53,63);
    *reimpl::at<std::uint32_t>(0x140a11d60)=Create_Named_Dialog_UZ(GUI_VI(),&name,reimpl::at<void>(0x1400eb1c0),0,1,1.0f,1); // 1.0 at 1407ffaf8
    game_stl::Tidy(&name);
    name=Literal_VI(0x1407ffb28,23,31);
    Set_Gadget_Visible_NY(GUI_VI(),*reimpl::at<std::int32_t>(0x140a11d60),Key_VI(name),0);game_stl::Tidy(&name);
    Control_Style_VI style;
    if(skirmish==0) {
        name=Literal_VI(0x140817018,27,31);
        auto* source=static_cast<Control_Style_VI*>(Find_Override_Record_KW(GUI_VI(),*reimpl::at<std::uint32_t>(0x140a11d60),&name,12));
        Copy_Style_VI(style,*source);game_stl::Tidy(&name);
        name=Literal_VI(0x140817018,27,31);Add_Option_VI(name,reimpl::at<const char>(0x140817038),0,style,0);game_stl::Tidy(&name);
        name=Literal_VI(0x140817018,27,31);Add_Option_VI(name,reimpl::at<const char>(0x140817058),2,style,2);game_stl::Tidy(&name);
    } else {
        if(*reimpl::at<std::int32_t>(0x140a621d8)==3) {
            name=Literal_VI(0x140817078,18,31);
            Invoke_Named_Control_Slot12_RD(GUI_VI(),*reimpl::at<std::int32_t>(0x140a11d60),Key_VI(name));game_stl::Tidy(&name);
        }
        name=Assigned_Key_VI(reimpl::at<const char>(0x140817090),23);
        auto* source=static_cast<Control_Style_VI*>(Find_Override_Record_KW(GUI_VI(),*reimpl::at<std::uint32_t>(0x140a11d60),&name,12));
        Copy_Style_VI(style,*source);game_stl::Tidy(&name);
        for(std::int32_t i=0;i<4;++i) {
            if(!reimpl::original<bool(*)(std::int32_t,std::uint32_t)>(0x1404ace40)(i,static_cast<std::uint32_t>(kind)))continue;
            name=Assigned_Key_VI(reimpl::at<const char>(0x140817090),23);
            auto* labels=reimpl::at<const char*>(kind==3?0x140a2ab68:0x140a2ab48);
            Add_Option_VI(name,labels[i],i,style,0);game_stl::Tidy(&name);
        }
    }

    Tidy_WString_Member_Entry(&style.Text);
    Refresh_Skirmish_Options_VE();*reimpl::at<std::uint8_t>(0x140a621d0)=1;
}
REIMPL_REPLACE(0x1400ea8d0,leaf::Initialize_Advanced_Options_VI);

std::uint32_t Build_Runtime_Text_Data_Files_VI(void* self,const char* filename,const void* output_directory,std::uint8_t sort) {
    game_stl::Vector<Text_Row_VI> rows{nullptr,nullptr,nullptr};
    if(!(Load_Localization_Table_VG(self,filename,&rows)&0xffu)) {Clear_Rows_VI(rows);return 0;}
    std::int32_t count=static_cast<std::int32_t>(rows.Last-rows.First);
    const auto array_count=static_cast<std::uint64_t>(static_cast<std::int64_t>(count));
    constexpr auto maximum=std::numeric_limits<std::uint64_t>::max();
    auto bytes=array_count>maximum/sizeof(Text_Row_VI)?maximum:array_count*sizeof(Text_Row_VI);
    bytes=bytes>maximum-8?maximum:bytes+8;
    auto* cookie=reimpl::original<std::uint64_t*(*)(std::uint64_t)>(0x140769c9c)(bytes);
    Text_Row_VI* output=nullptr;
    if(cookie) {
        *cookie=array_count;output=reinterpret_cast<Text_Row_VI*>(cookie+1);
        for(std::uint64_t i=0;i<array_count;++i) {
            auto& row=output[i];row.Checksum=0;
            row.Key.Pointer=nullptr;row.Key.Size=0;row.Key.Capacity=15;
            row.Comment.Pointer=nullptr;row.Comment.Size=0;row.Comment.Capacity=15;
            row.Flags=0;row.Index=0;
            Construct_Array_ML(row.Translations,32,11,&leaf::Construct_Empty_WString_IO);
        }
    }
    std::int32_t index=0;
    for(auto* source=rows.First;source!=rows.Last;++source,++index) {
        Text_Row_VI copy;Copy_Text_Record_KP(&copy,source);
        auto& dest=output[index];
        if(&dest.Key!=&copy.Key)Assign_String_TA(&dest.Key,copy.Key.c_str(),copy.Key.Size);
        dest.Checksum=copy.Checksum;
        if(&dest.Comment!=&copy.Comment)Assign_String_TA(&dest.Comment,copy.Comment.c_str(),copy.Comment.Size);
        dest.Index=copy.Index;dest.Flags=copy.Flags;
        for(int j=0;j<11;++j)if(&dest.Translations[j]!=&copy.Translations[j])Assign_Wide_Text_TC(&dest.Translations[j],copy.Translations[j].c_str(),copy.Translations[j].Size);
        Destroy_Text_Record_KP(&copy);
    }
    if(sort==1)reimpl::call<void>(0x140783c50,output,static_cast<std::int64_t>(count),std::uint64_t{0x1b0},reimpl::at<void>(0x1401fd240));
    // Original frame reserves rbp+140..rbp+278 for _splitpath's basename.
    char basename[0x138];
    foundation::Split_Path(filename,static_cast<char*>(nullptr),static_cast<char*>(nullptr),basename,static_cast<char*>(nullptr));
    auto* directory=static_cast<const String*>(output_directory);
    for(int language=0;language<11;++language) {
        String path;path.Pointer=nullptr;path.Size=0;path.Capacity=15;
        if(directory->Size<=15) {
            path.Size=directory->Size;std::memmove(path.Buffer,directory->c_str(),static_cast<std::size_t>(directory->Size));path.Buffer[path.Size]=0;
        } else leaf::Grow_String_Append_SW(&path,directory->Size,0,directory->c_str(),directory->Size);
        Append_Text_VI(path,basename,std::strlen(basename));
        Append_Text_VI(path,"_",1);
        auto* language_name=localization::Names_As<String>()+language;
        Append_Text_VI(path,language_name->c_str(),language_name->Size);
        const char* extension=*reimpl::at<const char*>(0x140a13b60);
        Append_Text_VI(path,extension,std::strlen(extension));
        alignas(FileClass) std::uint8_t file_storage[sizeof(FileClass)];
        auto& file=*::new(static_cast<void*>(file_storage)) FileClass(*reinterpret_cast<const std::string*>(&path));
        if(!file.FileClass::Open_String(*reinterpret_cast<const std::string*>(&path),1,false,false)) {
            file.FileClass::~FileClass();game_stl::Tidy(&path);
            // Original failure path intentionally leaks the separate output array.
            Clear_Rows_VI(rows);return 0;
        }
        file.FileClass::Write(&count,4);
        for(std::int32_t i=0;i<count;++i) {
            auto text_length=static_cast<std::uint32_t>(output[i].Translations[language].Size);
            auto key_length=static_cast<std::uint32_t>(output[i].Key.Size);
            file.FileClass::Write(&output[i].Checksum,4);
            file.FileClass::Write(&text_length,4);file.FileClass::Write(&key_length,4);
        }
        for(std::int32_t i=0;i<count;++i)file.FileClass::Write(output[i].Translations[language].c_str(),static_cast<std::uint32_t>(output[i].Translations[language].Size)*2u);
        for(std::int32_t i=0;i<count;++i)file.FileClass::Write(output[i].Key.c_str(),static_cast<std::uint32_t>(output[i].Key.Size));
        file.FileClass::Close();
        Debug_Printf("GameTextClass::Build_Runtime_Text_Data_Files - Unicode text data file %s written.\012",path.c_str());
        file.FileClass::~FileClass();game_stl::Tidy(&path);
    }
    if(output) {
        auto n=*cookie;
        while(n) {
            auto& row=output[--n];
            Destroy_Array_Backwards_MS(row.Translations,32,11,&Destroy_Wide_Element_VI);
            game_stl::Tidy(&row.Comment);game_stl::Tidy(&row.Key);
        }
        reimpl::call<void>(0x140769ca4,cookie,*cookie*sizeof(Text_Row_VI)+8);
    }
    for(auto* row=rows.First;row!=rows.Last;++row)Destroy_Text_Record_KP(row);
    rows.Last=rows.First;Clear_Rows_VI(rows);return 1;
}
REIMPL_REPLACE(0x1401fb600,leaf::Build_Runtime_Text_Data_Files_VI);
}

// Local staging options are edited in a draft. Only Accept updates the parent.
namespace engine::ui {
namespace {
struct Staging_Options_Event {
    int Kind, Padding;
    game_stl::String Control;
    std::uint8_t Checked, Pad29[3];
    int Selection;
};
static_assert(offsetof(Staging_Options_Event, Selection) == 0x2c);
struct Staging_Options {
    int Dialog = -1, Mode = 1, TechOffset = 0;
    int MinCredits = 0, MaxCredits = 0, MinTech = 0, MaxTech = 0;
    config::Multiplayer_Options Values{}, Defaults{};
    config::Multiplayer_Options& Parent() const {
        return Mode == 1 ? Custom_Campaign().Options : Skirmish().Options;
    }
};
Staging_Options draft;
constexpr const char* Credits = "IDC_SKIRMISH_CREDITS_SLIDER";
constexpr const char* StartTech = "IDC_SKIRMISH_STARTING_TECH_LEVEL_SLIDER";
constexpr const char* MaxTech = "IDC_SKIRMISH_MAX_TECH_LEVEL_SLIDER";
constexpr const char* Checks[] = {"IDC_ALLOW_HEROES", "IDC_ALLOW_STARTING_UNIT_PURCHASE",
                                  "IDC_ALLOW_SUPER_WEAPONS", "IDC_PRE_BUILT_BASE"};
struct Victory { int Mode, Id; unsigned Code; const char* Label; };
constexpr Victory Victories[] = {
    {2,0,18,"TEXT_WIN_CONDITION_ALL_ENEMY_UNITS_DESTROYED"},
    {2,1,19,"TEXT_WIN_CONDITION_ALL_ENEMY_STRUCTURES_DESTROYED"},
    {2,2,20,"TEXT_WIN_CONDITION_ENEMY_COMMAND_HQ_DESTROYED"},
    {3,0,18,"TEXT_WIN_CONDITION_ALL_ENEMY_UNITS_DESTROYED"},
    {3,1,22,"TEXT_WIN_CONDITION_SPACE_ENEMY_STARBASE_DESTROYED"},
    {4,3,21,"TEXT_WIN_CONDITION_CONTROL_POINT_DOMINATION"}
};
void Options_Combo(const std::string& key, int id, const char* label) {
    auto* gui = Primary_GUI_Manager();
    auto* style = static_cast<Dialog_Style*>(leaf::Find_Override_Record_KW(gui, draft.Dialog, &key, 12));
    auto* text = leaf::Find_Localized_Text_UP(localization::Master_As<void>(), label);
    Add_Named_Combobox_Item(gui, draft.Dialog, &key, text, id, style->Foreground, style->Background, 0, 0);
}
void Refresh_Options() {
    auto* gui = Primary_GUI_Manager();
    auto& v = draft.Values;
    auto slider = [&](const std::string& key, const std::string& label, unsigned& value,
                      int low, int high, int step, int offset = 0) {
        high = std::max(high, low);
        const int clamped = std::clamp(static_cast<int>(value), low, high);
        value = clamped;
        Set_Named_Slider_Steps(gui, draft.Dialog, &key, float((high-low)/step + 1));
        leaf::Dispatch_Gadget_Float23_BS(gui, draft.Dialog, &key, high == low ? 0.f : float(clamped-low)/(high-low));
        auto display = std::to_wstring(clamped + offset);
        leaf::Set_Gadget_Text_NY(gui, draft.Dialog, &label, &display);
    };
    slider(Credits, "IDC_SKIRMISH_CREDITS_VALUE", v.Credits, draft.MinCredits, draft.MaxCredits, 1000);
    if (draft.Mode == 1) {
        slider(StartTech, "IDC_SKIRMISH_STARTING_TECH_LEVEL_VALUE", v.Start_Tech, draft.MinTech, draft.MaxTech, 1, draft.TechOffset);
        slider(MaxTech, "IDC_SKIRMISH_MAX_TECH_LEVEL_VALUE", v.Max_Tech, draft.MinTech, draft.MaxTech, 1, draft.TechOffset);
        const std::string combo("IDC_ALLOW_AUTORESOLVE_COMBO");
        Select_Named_Combobox_Item(gui, draft.Dialog, &combo, v.Auto_Resolve ? 2 : 0);
    } else {
        const std::string combo("IDC_WIN_CONDITION_COMBO"), base("IDC_PRE_BUILT_BASE");
        for (const auto& item : Victories)
            if (item.Mode == draft.Mode && item.Code == v.Win_Condition)
                Select_Named_Combobox_Item(gui, draft.Dialog, &combo, item.Id);
        if (v.Win_Condition == 20) v.Flags |= 8;
        if (draft.Mode == 3) v.Flags &= ~8;
        if (draft.Mode == 3 || v.Win_Condition == 20) leaf::Invoke_Named_Control_Slot12_RD(gui, draft.Dialog, &base);
        else leaf::Named_Control_Slot11_RA(gui, draft.Dialog, &base);
        if (draft.Mode == 3) leaf::Set_Gadget_Visible_NY(gui, draft.Dialog, &base, 0);
    }
    if (draft.Mode == 1) {
        const std::string random("IDC_ALLOW_RANDOM_EVENTS");
        leaf::Dispatch_Gadget_Flag22_BS(gui, draft.Dialog, &random, 0);
        leaf::Invoke_Named_Control_Slot12_RD(gui, draft.Dialog, &random);
        leaf::Set_Gadget_Visible_NY(gui, draft.Dialog, &random, 0);
        return;
    }
    for (int i = 0; i < 4; ++i) {
        const std::string key(Checks[i]);
        leaf::Dispatch_Gadget_Flag22_BS(gui, draft.Dialog, &key, (v.Flags >> i) & 1);
    }
}
void Options_Event(void* argument) {
    auto& e = *static_cast<Staging_Options_Event*>(argument);
    const std::string key(e.Control.c_str(), e.Control.Size);
    auto& v = draft.Values;
    if (e.Kind == 0 || (e.Kind == 1 && (key == "IDC_CANCEL_BUTTON" || key == "IDC_BUTTON_ACCEPT"))) {
        if (e.Kind == 1 && key == "IDC_BUTTON_ACCEPT") draft.Parent() = v;
        leaf::Disable_Entry_By_Id_BP(Primary_GUI_Manager(), draft.Dialog, 1);
        draft.Dialog = -1;
    } else if (e.Kind == 1 && key == "IDC_DEFAULTS_BUTTON") {
        v = draft.Defaults;
        Refresh_Options();
    } else if (e.Kind == 3) {
        for (int i = 0; i < 4; ++i) if (key == Checks[i])
            v.Flags = (v.Flags & ~(1 << i)) | (int(!!e.Checked) << i) | 0x20;
    } else if (e.Kind == 7) {
        if (key == "IDC_ALLOW_AUTORESOLVE_COMBO") v.Auto_Resolve = e.Selection;
        if (key == "IDC_WIN_CONDITION_COMBO") {
            for (const auto& item : Victories)
                if (item.Mode == draft.Mode && item.Id == e.Selection) v.Win_Condition = item.Code;
            Refresh_Options();
        }
        v.Flags |= 0x20;
    } else if (e.Kind == 4 || e.Kind == 5) {
        const auto fraction = leaf::Find_Float_Field_By_Id_And_Key(Primary_GUI_Manager(), draft.Dialog, &key);
        const int tech = draft.MinTech + int((draft.MaxTech - draft.MinTech)*fraction + 0.5f);
        if (key == Credits) v.Credits = draft.MinCredits + int((draft.MaxCredits-draft.MinCredits)*fraction/1000 + 0.5f)*1000;
        else if (key == StartTech) v.Start_Tech = std::min(tech, int(v.Max_Tech));
        else if (key == MaxTech) v.Max_Tech = std::max(tech, int(v.Start_Tech));
        else return;
        v.Flags |= 0x20;
        Refresh_Options();
    }
}
}
int Staging_Options_Dialog() { return draft.Dialog; }
void Open_Staging_Options(int mode) {
    if (draft.Dialog != -1) return;
    auto* gui = Primary_GUI_Manager();
    const std::string name(mode == 1 ? "IDD_CAMPAIGN_ADVANCED_OPTIONS_DIALOG" :
                                      "IDD_INTERNET_STAGING_DIALOG_ADVANCED_SKIRMISH_OPTIONS");
    draft.Mode = mode;
    draft.Dialog = leaf::Create_Named_Dialog_UZ(gui, &name, reinterpret_cast<void*>(&Options_Event), 0, 1, 1.f, 1);
    if (draft.Dialog == -1) return;
    const std::string close("IDC_DIALOG_CLOSE_BUTTON");
    leaf::Set_Gadget_Visible_NY(gui, draft.Dialog, &close, 0);
    auto& defaults = draft.Defaults;
    config::Snapshot_Multiplayer_Options(&defaults);
    config::Apply_Multiplayer_Overrides(&defaults, mode, 0);
    if (mode == 1) {
        auto& menu = Custom_Campaign();
        auto* map = menu.Scenario;
        auto* faction = reinterpret_cast<void**>(factions::Primary().Objects.Vector)[menu.Faction];
        draft.TechOffset = *reinterpret_cast<const int*>(static_cast<const unsigned char*>(faction) + 0x2fb0);
        draft.MinTech = int(map->Mode) - draft.TechOffset;
        draft.MaxTech = int(std::uint32_t(map->Limit)) - draft.TechOffset;
        draft.MinCredits = int(map->Limit >> 32);
        draft.MaxCredits = int(map->Credits);
        using Lookup = std::uint32_t(*)(void*, void*);
        defaults.Credits = reimpl::original<Lookup>(0x1404af380)(map, faction);
        defaults.Start_Tech = reimpl::original<Lookup>(0x1404af410)(map, faction);
        defaults.Max_Tech = reimpl::original<Lookup>(0x1404af2d0)(map, faction);
        defaults.Auto_Resolve = 2;
        defaults.Flags &= ~0x30;
        Options_Combo("IDC_ALLOW_AUTORESOLVE_COMBO", 0, "TEXT_ALLOW_AUTORESOLVE_ALWAYS");
        Options_Combo("IDC_ALLOW_AUTORESOLVE_COMBO", 2, "TEXT_ALLOW_AUTORESOLVE_ASK");
    } else {
        draft.MinCredits = *config::Game_Constants_Field<int,0x1172c>();
        draft.MaxCredits = *config::Game_Constants_Field<int,0x11730>();
        reimpl::original<void(*)(void*, int)>(0x1404ad000)(&defaults, mode);
        for (const auto& item : Victories)
            if (item.Mode == mode) Options_Combo("IDC_WIN_CONDITION_COMBO", item.Id, item.Label);
    }
    draft.Values = mode == 1 && !(draft.Parent().Flags & 0x20) ? defaults : draft.Parent();
    Refresh_Options();
}
}
