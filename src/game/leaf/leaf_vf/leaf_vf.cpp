#include "game/text/line_wrap.hpp"
#include "game/ui/dialog_activity.hpp"
#include "game/ui/ingame_options_state.hpp"
#include "game/gameobject/team_types.hpp"
#include "game/ui/dialog_storage.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"

#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/foundation/scalar_one.hpp"
#include "game/saves/metadata_storage.hpp"
#include "game/ui/named_category_count.hpp"
#include "game/statics/static_templates.hpp"
#include "game/players/index_lookup.hpp"
#include "game/net/broadcaster.hpp"
#include "game/video/playback.hpp"
#include "game/maps/markers.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/maps/catalog.hpp"
#include "game/audio/weather_audio.hpp"
#include "game/camera/motion_runtime.hpp"
#include "game/audio/speech_database.hpp"
#include "game/ui/rc_control_parser.hpp"
#include "game/ui/frame_control.hpp"
#include "game/ui/tooltip.hpp"
#include "game/config/game_constants.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/ui/modal_state.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/modes/manager.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/story/tutorial_state.hpp"
#include "game/input/cursor_manager.hpp"
#include "game/audio/lifecycle.hpp"
#include "game/render/player_palette.hpp"
#include "game/render/render_target_state.hpp"
#include "game/localization/database.hpp"
#include "game/players/registry_access.hpp"
#include "game/leaf/leaf_vf/leaf_api_vf.hpp"
#include "core/hook.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
#include "game/leaf/leaf_uz/leaf_api_uz.hpp"
#include "game/leaf/leaf_uv/leaf_api_uv.hpp"
#include "game/leaf/leaf_ud/leaf_api_ud.hpp"
#include "game/leaf/leaf_ue/leaf_api_ue.hpp"
#include "game/leaf/leaf_uf/leaf_api_uf.hpp"
#include "game/leaf/leaf_ug/leaf_api_ug.hpp"
#include "game/leaf/leaf_ul/leaf_api_ul.hpp"
#include "game/leaf/leaf_uo/leaf_api_uo.hpp"
#include "game/leaf/leaf_va/leaf_api_va.hpp"
#include "game/leaf/leaf_tr/leaf_api_tr.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_ur/leaf_api_ur.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_lk/leaf_api_lk.hpp"
#include "game/leaf/leaf_tw/leaf_api_tw.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_ux/leaf_api_ux.hpp"
#include "game/leaf/leaf_uy/leaf_api_uy.hpp"
#include "game/leaf/leaf_ah/leaf_api_ah.hpp"
#include "game/leaf/leaf_ap/leaf_api_ap.hpp"
#include "game/leaf/leaf_cb/leaf_api_cb.hpp"
#include "game/leaf/leaf_ml/leaf_api_ml.hpp"
#include "game/leaf/leaf_oh/leaf_api_oh.hpp"
#include "game/leaf/leaf_os/leaf_api_os.hpp"
#include "game/leaf/leaf_rd/leaf_api_rd.hpp"
#include "game/leaf/leaf_rv/leaf_api_rv.hpp"
#include "game/leaf/leaf_f/leaf_f.hpp"
#include "game/leaf/leaf_sg/leaf_api_sg.hpp"
#include "game/leaf/leaf_tg/leaf_api_tg.hpp"
#include "game/leaf/leaf_kl/leaf_api_kl.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include "game/leaf/leaf_sk/leaf_api_sk.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_cd/leaf_api_cd.hpp"
#include "game/leaf/leaf_py/leaf_api_py.hpp"
#include "game/leaf/leaf_qh/leaf_api_qh.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_tu/leaf_api_tu.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_uq/leaf_api_uq.hpp"
#include <algorithm>
#include <intrin.h>
#include "game/core/debug.hpp"
#include <cstddef>
#include <cstring>
#include <cwchar>

namespace {
// Original names unknown. Layouts follow the named fields' loads/stores.
struct Object_Component_VF { std::uint8_t Pad[0x20]; void* Grid; };
static_assert(offsetof(Object_Component_VF, Grid)==0x20);
struct Subscribed_Object_VF { std::uint8_t Pad[0x2b8]; Object_Component_VF* Component; };
static_assert(offsetof(Subscribed_Object_VF, Component)==0x2b8);
struct Subscription_VF {
    std::uint8_t Pad[0x10]; std::uint8_t Invalidated; std::uint8_t Pad11[0xf];
    Subscribed_Object_VF* Object; std::int32_t Player;
};
static_assert(offsetof(Subscription_VF, Invalidated)==0x10);
static_assert(offsetof(Subscription_VF, Object)==0x20);
static_assert(offsetof(Subscription_VF, Player)==0x28);
struct Owner28_VF { std::uint8_t Pad[0x28]; void* Object; };
static_assert(offsetof(Owner28_VF, Object)==0x28);
struct Path_Record_VF { std::uint8_t Data[0x34]; };
static_assert(sizeof(Path_Record_VF)==0x34);
// GUI lexer list nodes: token at +0x10, string at +0x18.
struct Token_Node_VF {
    Token_Node_VF* Next; Token_Node_VF* Prev; std::int32_t Kind; std::uint32_t Pad14;
    game_stl::String Text; std::uint32_t Line; std::uint8_t Flag;
};
static_assert(offsetof(Token_Node_VF, Next)==0);
static_assert(offsetof(Token_Node_VF, Kind)==0x10);
static_assert(offsetof(Token_Node_VF, Text)==0x18);
static_assert(offsetof(Token_Node_VF, Line)==0x38);
static_assert(offsetof(Token_Node_VF, Flag)==0x3c);
struct Configuration_VF { std::uint8_t Pad[0xa0]; std::int32_t Player; std::uint8_t Tail[0x134]; };
static_assert(offsetof(Configuration_VF, Player)==0xa0);
static_assert(sizeof(Configuration_VF)==0x1d8);
struct Configuration_Table_VF { void* Vtable; Configuration_VF* Data; std::int32_t Count; std::uint32_t Capacity; };
static_assert(offsetof(Configuration_Table_VF, Data)==8);
static_assert(offsetof(Configuration_Table_VF, Count)==0x10);
static_assert(offsetof(Configuration_Table_VF, Capacity)==0x14);
struct Save_Key_VF { std::int32_t A, B; std::uint64_t Rest; };
static_assert(sizeof(Save_Key_VF)==0x10);
static_assert(offsetof(Save_Key_VF,A)==0);
static_assert(offsetof(Save_Key_VF,B)==4);
struct Lan_Player_VF {
    game_stl::WString Name, Identity; std::uint8_t Pad40[0x84]; std::uint8_t Ready;
    std::uint8_t Padc5[0x7b]; Save_Key_VF* Saves; Save_Key_VF* SavesEnd;
};
static_assert(offsetof(Lan_Player_VF,Name)==0);
static_assert(offsetof(Lan_Player_VF,Identity)==0x20);
static_assert(offsetof(Lan_Player_VF,Ready)==0xc4);
static_assert(offsetof(Lan_Player_VF,Saves)==0x140);
static_assert(offsetof(Lan_Player_VF,SavesEnd)==0x148);
struct Planet_Type_VF { std::uint8_t Pad[0x140]; game_stl::WString Name; };
static_assert(offsetof(Planet_Type_VF,Name)==0x140);
struct Planet_VF { std::uint8_t Pad[0x298]; Planet_Type_VF* Type; };
static_assert(offsetof(Planet_VF,Type)==0x298);
struct Cursor_VF { std::uint8_t Pad[0x10bc]; std::uint8_t Visible; };
static_assert(offsetof(Cursor_VF,Visible)==0x10bc);
struct Mode_VF { void* Vtable; std::uint32_t Pad8; std::int32_t Kind; std::uint8_t Pad10[8]; void* Mode; };
static_assert(offsetof(Mode_VF,Kind)==0xc);
static_assert(offsetof(Mode_VF,Mode)==0x18);
struct Player_VF { std::uint8_t Pad[0x3c0]; std::uint8_t Special; };
static_assert(offsetof(Player_VF,Special)==0x3c0);
struct Faction_VF { std::uint8_t Pad[0x68]; game_stl::WString Name; std::uint8_t Pad88[0xd0]; game_stl::String Icon; };
static_assert(offsetof(Faction_VF,Name)==0x68);
static_assert(offsetof(Faction_VF,Icon)==0x158);
struct Combat_Player_VF { std::uint8_t Pad[0x68]; Faction_VF* Faction; };
static_assert(offsetof(Combat_Player_VF,Faction)==0x68);
struct Combat_VF { std::int32_t Planet, Attacker, Defender; };
static_assert(offsetof(Combat_VF,Planet)==0);
static_assert(offsetof(Combat_VF,Attacker)==4);
static_assert(offsetof(Combat_VF,Defender)==8);
template<class T> struct Dynamic_Vector_VF {
    void* Vtable; T* Data; std::int32_t Count; std::uint32_t Capacity;
};
static_assert(sizeof(Dynamic_Vector_VF<void*>)==0x18);
static_assert(offsetof(Dynamic_Vector_VF<void*>,Data)==8);
static_assert(offsetof(Dynamic_Vector_VF<void*>,Count)==0x10);
static_assert(offsetof(Dynamic_Vector_VF<void*>,Capacity)==0x14);
struct Point_VF { float X,Y; };
static_assert(sizeof(Point_VF)==8);
struct Parsed_Map_VF {
    game_stl::String Filename; game_stl::WString Name,DisplayName,Description,UpperName;
    std::uint32_t Type,Flags,PlayerMask,Players,Version; std::uint8_t HasData,Early;
    std::uint8_t Padb6[6]; float ValueBC,ValueC0; std::uint8_t Padc4[4];
    Dynamic_Vector_VF<Point_VF> Points; void* Data; std::int32_t DataSize;
};
static_assert(sizeof(Parsed_Map_VF)==0xf0);
static_assert(offsetof(Parsed_Map_VF,Filename)==0);
static_assert(offsetof(Parsed_Map_VF,Name)==0x20);
static_assert(offsetof(Parsed_Map_VF,DisplayName)==0x40);
static_assert(offsetof(Parsed_Map_VF,Description)==0x60);
static_assert(offsetof(Parsed_Map_VF,UpperName)==0x80);
static_assert(offsetof(Parsed_Map_VF,Type)==0xa0);
static_assert(offsetof(Parsed_Map_VF,Flags)==0xa4);
static_assert(offsetof(Parsed_Map_VF,PlayerMask)==0xa8);
static_assert(offsetof(Parsed_Map_VF,Players)==0xac);
static_assert(offsetof(Parsed_Map_VF,Version)==0xb0);
static_assert(offsetof(Parsed_Map_VF,HasData)==0xb4);
static_assert(offsetof(Parsed_Map_VF,Early)==0xb5);
static_assert(offsetof(Parsed_Map_VF,ValueBC)==0xbc);
static_assert(offsetof(Parsed_Map_VF,ValueC0)==0xc0);
static_assert(offsetof(Parsed_Map_VF,Points)==0xc8);
static_assert(offsetof(Parsed_Map_VF,Data)==0xe0);
static_assert(offsetof(Parsed_Map_VF,DataSize)==0xe8);
struct Map_Type_VF { std::uint8_t Pad[0x690]; game_stl::String Filename; };
static_assert(offsetof(Map_Type_VF,Filename)==0x690);
struct Marker_Node_VF {
    Marker_Node_VF* Left; Marker_Node_VF* Parent; Marker_Node_VF* Right;
    std::uint8_t Color,Nil; std::uint8_t Pad1a[6]; Map_Type_VF* Key;
    float Width,Height; void* Markers;
};
static_assert(sizeof(Marker_Node_VF)==0x38);
static_assert(offsetof(Marker_Node_VF,Left)==0);
static_assert(offsetof(Marker_Node_VF,Parent)==8);
static_assert(offsetof(Marker_Node_VF,Right)==0x10);
static_assert(offsetof(Marker_Node_VF,Color)==0x18);
static_assert(offsetof(Marker_Node_VF,Nil)==0x19);
static_assert(offsetof(Marker_Node_VF,Key)==0x20);
static_assert(offsetof(Marker_Node_VF,Width)==0x28);
static_assert(offsetof(Marker_Node_VF,Height)==0x2c);
static_assert(offsetof(Marker_Node_VF,Markers)==0x30);
struct Marker_Tree_VF { Marker_Node_VF* Head; std::uint64_t Size; };
static_assert(offsetof(Marker_Tree_VF,Head)==0);
static_assert(offsetof(Marker_Tree_VF,Size)==8);
struct Marker_Owner_VF { std::uint8_t Pad[0x2a40]; Marker_Tree_VF Maps; };
static_assert(offsetof(Marker_Owner_VF,Maps)==0x2a40);
struct Tree_Location_VF { Marker_Node_VF* Parent; std::uint32_t Left; std::uint32_t Pad; };
static_assert(offsetof(Tree_Location_VF,Parent)==0);
static_assert(offsetof(Tree_Location_VF,Left)==8);
struct Corruption_Option_VF {
    std::int32_t Kind; float Cost; std::uint8_t Pad8[0x1c]; std::int32_t Special;
    std::uint8_t Pad28[8]; Dynamic_Vector_VF<void*> Types; std::uint8_t Pad48[0x20];
};
static_assert(sizeof(Corruption_Option_VF)==0x68);
static_assert(offsetof(Corruption_Option_VF,Kind)==0);
static_assert(offsetof(Corruption_Option_VF,Cost)==4);
static_assert(offsetof(Corruption_Option_VF,Special)==0x24);
static_assert(offsetof(Corruption_Option_VF,Types)==0x30);
struct Corruption_Owner_VF {
    std::uint8_t Pad[0x28e0]; void* Dialog28e0; std::uint8_t Pad28e8[0x20]; void* Dialog2908;
    std::uint8_t Pad2910[0x20]; void* Dialog2930; std::uint8_t Pad2938[0xfc]; std::uint8_t Active2a34;
    std::uint8_t Pad2a35[0xd3]; std::uint8_t Active2b08; std::uint8_t Pad2b09[0x1f];
    Dynamic_Vector_VF<Corruption_Option_VF> Options; std::uint32_t Mode; std::uint8_t PlanetaryInfo;
    std::uint8_t Pad2b45[3]; void* Planet; void* Preview; std::uint8_t Active;
    std::uint8_t Pad2b59[7]; void* Target; void* Depth; std::uint8_t Active2b70;
};
static_assert(offsetof(Corruption_Owner_VF,Dialog28e0)==0x28e0);
static_assert(offsetof(Corruption_Owner_VF,Dialog2908)==0x2908);
static_assert(offsetof(Corruption_Owner_VF,Dialog2930)==0x2930);
static_assert(offsetof(Corruption_Owner_VF,Active2a34)==0x2a34);
static_assert(offsetof(Corruption_Owner_VF,Active2b08)==0x2b08);
static_assert(offsetof(Corruption_Owner_VF,Options)==0x2b28);
static_assert(offsetof(Corruption_Owner_VF,Mode)==0x2b40);
static_assert(offsetof(Corruption_Owner_VF,PlanetaryInfo)==0x2b44);
static_assert(offsetof(Corruption_Owner_VF,Planet)==0x2b48);
static_assert(offsetof(Corruption_Owner_VF,Preview)==0x2b50);
static_assert(offsetof(Corruption_Owner_VF,Active)==0x2b58);
static_assert(offsetof(Corruption_Owner_VF,Target)==0x2b60);
static_assert(offsetof(Corruption_Owner_VF,Depth)==0x2b68);
static_assert(offsetof(Corruption_Owner_VF,Active2b70)==0x2b70);
struct Widget_VF { std::uint8_t Pad[0x90]; void* TextLayout; };
static_assert(offsetof(Widget_VF,TextLayout)==0x90);
struct Object_Type_VF { std::uint8_t Pad[0x1820]; game_stl::String Icon; };
static_assert(offsetof(Object_Type_VF,Icon)==0x1820);
struct Event_Mode_VF { std::uint8_t Pad[0xa0]; std::uint8_t Events[1]; };
static_assert(offsetof(Event_Mode_VF,Events)==0xa0);

game_stl::String Copy_String_VF(const game_stl::String& source) {
    game_stl::String result{};
    if(source.Size<16) { std::memcpy(result.Buffer,source.c_str(),16); result.Capacity=15; }
    else {
        result.Capacity=std::min<std::uint64_t>(source.Size|15,0x7fffffffffffffff);
        result.Pointer=static_cast<char*>(game_stl::Allocate_Bytes(result.Capacity+1));
        std::memmove(result.Pointer,source.c_str(),static_cast<std::size_t>(source.Size+1));
    }
    result.Size=source.Size; return result;
}
game_stl::String Prefix_String_VF(std::uintptr_t prefix,std::uint64_t length,const game_stl::String& source) {
    if(0x7fffffffffffffff-source.Size<length) reimpl::original<void(*)()>(0x140022610)();
    game_stl::String result{}; result.Size=source.Size+length; result.Capacity=15;
    if(result.Size>15) {
        result.Capacity=std::min<std::uint64_t>(std::max<std::uint64_t>(result.Size|15,22),0x7fffffffffffffff);
        result.Pointer=static_cast<char*>(game_stl::Allocate_Bytes(result.Capacity+1));
    }
    char* buffer=result.Capacity>15?result.Pointer:result.Buffer;
    std::memcpy(buffer,reimpl::at<const char>(prefix),static_cast<std::size_t>(length));
    std::memmove(buffer+length,source.c_str(),static_cast<std::size_t>(source.Size));
    buffer[result.Size]=0; return result;
}

template<class Fn> Fn Slot_VF(void* object, std::size_t slot) {
    return (*static_cast<Fn**>(object))[slot];
}
// Signatures from call sites in 0x1403c6eb0. Slot 15: rcx, edx=0
// (0x1403c6f80, 0x1403c7364, 0x1403c7979, 0x1403c7ab8,
// 0x1403c7c5f, 0x1403c7e12, 0x1403c7e97, 0x1403c7efc,
// 0x1403c7f99, 0x1403c80f0). Slot 16: rcx, edx=0 (0x1403c6f71,
// 0x1403c7eee, 0x1403c7f8b, 0x1403c80e2). Return ignored.
void Show_Widget_VF(void* object) { Slot_VF<void(*)(void*,std::uint32_t)>(object,15)(object,0); }
void Enable_Widget_VF(void* object) { Slot_VF<void(*)(void*,std::uint32_t)>(object,16)(object,0); }
// Signature from call sites 0x1403c7042/0x1403c7915/0x1403c7a04/
// 0x1403c7ee0/0x1403c7f7c: rcx, rdx=text, r8d=0, return ignored.
void Set_Widget_Image_VF(void* object,const char* image) {
    Slot_VF<void(*)(void*,const char*,std::uint32_t)>(object,20)(object,image,0);
}
// Signature from call sites 0x1403c7057, 0x1403c7355, 0x1403c74f2,
// 0x1403c75c9, 0x1403c7634, 0x1403c76c5, 0x1403c7a68,
// 0x1403c7c50, 0x1403c7e04, 0x1403c7e89: rcx, rdx=wstring,
// r8b=1, r9d=0, return ignored.
void Set_Widget_Text_VF(void* object,const game_stl::WString* text) {
    Slot_VF<void(*)(void*,const game_stl::WString*,std::uint8_t,std::uint32_t)>(object,41)(object,text,1,0);
}
// Signature from call sites 0x1403c71ce / 0x1403c80d4: rcx, rdx=smart
// pointer's address, r8d=0; callee consumes the temporary reference.
void Set_Widget_Preview_VF(void* object,void** preview) {
    Slot_VF<void(*)(void*,void**,std::uint32_t)>(object,21)(object,preview,0);
}
// Signature from call sites 0x1403c7104, 0x1403c7140, 0x1403c71a9,
// 0x1403c71bf, 0x1403c7746, 0x1403c7782, 0x1403c80c5:
// rcx only, return ignored (reference increment). Release slot 1 is
// likewise rcx only at 0x1403c70ee/0x1403c712a/0x1403c7193/
// 0x1403c71f2/0x1403c720d/0x1403c7730/0x1403c776c/
// 0x1403c822a/0x1403c8245; rdx is sometimes only vtable scratch.
void Add_Reference_VF(void* p) { Slot_VF<void(*)(void*)>(p,0)(p); }
void Release_Reference_VF(void* p) { Slot_VF<void(*)(void*)>(p,1)(p); }
void Replace_Reference_VF(void*& target,void* value) {
    if(target!=value) { if(target) Release_Reference_VF(target); target=value; if(value) Add_Reference_VF(value); }
}
void* Widget_By_Id_VF(std::int32_t id) { return reinterpret_cast<void*>(leaf_c::Global_Table72_Value(id)); }
game_stl::WString Copy_Wide_VF(const game_stl::WString& source) {
    game_stl::WString result{};
    if(source.Size<8) { std::memcpy(result.Buffer,source.c_str(),16); result.Capacity=7; }
    else {
        result.Capacity=std::min<std::uint64_t>(source.Size|7,0x7ffffffffffffffe);
        result.Pointer=static_cast<wchar_t*>(leaf::Allocate_Count_Wchars_IY(&result,result.Capacity+1));
        std::memmove(result.Pointer,source.c_str(),static_cast<std::size_t>(source.Size*2+2));
    }
    result.Size=source.Size; return result;
}
// Signature from call sites 0x1403c7309 / 0x1403c7bc7: rcx,
// rdx=wstring, xmm2=width, r9d=height, [rsp+20]=output vector.
// r8 is volatile scratch, not an integer argument in xmm2's position.
void Wrap_Widget_Text_VF(void* widget,game_stl::WString* text,const float* dimensions,engine::text::Wide_Lines* output) {
    Slot_VF<void(*)(void*,game_stl::WString*,float,std::int32_t,void*)>(widget,57)(
        widget,text,dimensions[0],_mm_cvtt_ss2si(_mm_set_ss(dimensions[1])),output);
}
game_stl::String Inline_Text_VF(const char* text, std::size_t length) {
    game_stl::String result{};
    result.Size=length; result.Capacity=15;
    std::memcpy(result.Buffer,text,length+1);
    return result;
}
game_stl::String Native_Heap_Text_VF(const char* text,std::size_t copied,std::uint64_t size){game_stl::String result{};result.Pointer=static_cast<char*>(game_stl::Game_New(0x20));std::memcpy(result.Pointer,text,copied);result.Pointer[copied]=0;result.Size=size;result.Capacity=31;return result;}
// Inlined fixed 0x20 allocation, including the original trailing NUL and size
// (several original controls deliberately include a NUL in Size).
game_stl::String Heap_Text_VF(std::uintptr_t address, std::size_t copied, std::uint64_t size) {
    game_stl::String result{};
    result.Pointer=static_cast<char*>(game_stl::Game_New(0x20));
    std::memcpy(result.Pointer,reimpl::at<const char>(address),copied);
    result.Pointer[copied]=0; result.Size=size; result.Capacity=31;
    return result;
}
}

namespace leaf {
void Show_Corruption_Dialog_VF(void* self, void* options, std::uint32_t mode, void* planet, std::uint8_t planetary_info) {
    auto* owner=static_cast<Corruption_Owner_VF*>(self);
    if(owner->Active || owner->Dialog2908 || owner->Active2b08 || owner->Dialog28e0 ||
       owner->Dialog2930 || owner->Active2a34 || owner->Active2b70) return;
    auto* source=static_cast<Dynamic_Vector_VF<Corruption_Option_VF>*>(options);
    if(!source || !planet || source->Count<0 || source->Count>3 || (source->Count&&!source->Data))return;
    void* widget=Widget_By_Id_VF(0x381);
    if(!widget||!leaf_c::Has_Flag2_In_Chain(static_cast<leaf_c::FlagNode*>(widget))) return;
    if(&owner->Options!=source) {
        Clear_Type_Selection_Vector_PY(&owner->Options);
        if(source->Count) {
            Resize_Type_Selection_Vector_QH(&owner->Options,source->Count,0,0);
            for(std::int32_t i=0;i<source->Count;++i) Copy_Record_522(owner->Options.Data+i,source->Data+i);
            owner->Options.Count=source->Count;
        }
    }
    Enable_Widget_VF(widget); Show_Widget_VF(widget);
    owner->Mode=mode; owner->PlanetaryInfo=planetary_info; owner->Planet=planet;
    for(std::int32_t id=0x389;id<=0x3b8;++id) {
        widget=Widget_By_Id_VF(id);
        if(widget) {
            Set_Widget_Image_VF(widget,nullptr); Set_Widget_Text_VF(widget,nullptr);
            const float scale=reimpl::original<float(*)(void*)>(0x14034c930)(widget);
            // Signature from call site 0x1403c706f: rcx, xmm1=scale.
            Slot_VF<void(*)(void*,float)>(widget,8)(widget,scale);
            // Signatures from 0x1403c707a/0x1403c7088: rcx, dl=1.
            Slot_VF<void(*)(void*,std::uint8_t)>(widget,16)(widget,1);
            Slot_VF<void(*)(void*,std::uint8_t)>(widget,15)(widget,1);
            Set_Pointer_Slot_RX(widget,nullptr,0); Set_Pointer_Slot_RX(widget,nullptr,1);
        }
    }
    auto create_target=engine::graphics::Create_Render_Target;
    auto create_depth=engine::graphics::Create_Depth_Buffer;
    widget=Widget_By_Id_VF(0x386);
    if(widget) {
        Replace_Reference_VF(owner->Target,create_target(256,256));
        Replace_Reference_VF(owner->Depth,create_depth(256,256));
        const float rgb[]={(0x1.f8p+6f),(0x1.9cp+6f),(0x1.6p+5f)};
        Replace_Reference_VF(owner->Preview,Render_Object_Preview_VA(self,planet,rgb,0.0f));
        void* preview=owner->Preview;
        if(preview) Add_Reference_VF(preview);
        Set_Widget_Preview_VF(widget,&preview);
        Set_Pointer_Slot_RX(widget,planet,0);
        if(owner->Target) { Release_Reference_VF(owner->Target); owner->Target=nullptr; }
        if(owner->Depth) { Release_Reference_VF(owner->Depth); owner->Depth=nullptr; }
    }
    void* localization=localization::Master_As<void>();
    auto find_text=[&](const char* key) { return static_cast<game_stl::WString*>(Find_Localized_Text_UP(localization,key)); };
    if(planetary_info) {
        widget=Widget_By_Id_VF(0x387);
        const auto* dimensions=static_cast<const float*>(statics::Field_Subobject_Or_Null<0x80, 0x2e0>(widget));
        auto text=Copy_Wide_VF(*find_text("TEXT_CORRUPTION_REQUIRED"));
        engine::text::Owned_Wide_Lines lines;
        Wrap_Widget_Text_VF(widget,&text,dimensions,lines.Storage());
        const auto available=static_cast<std::int32_t>(::tiny::Get_Dword_Field<0x8>(static_cast<Widget_VF*>(widget)->TextLayout));
        const auto count=std::min({available,lines.ActiveCount,2});
        for(std::int32_t i=0;i<count;++i) {
            widget=Widget_By_Id_VF(0x387+i); Set_Widget_Text_VF(widget,lines.Vector+i); Show_Widget_VF(widget);
        }
        game_stl::Tidy(&text);
    } else {
        const auto count=Owned_Named_Category_Count(0x387);
        for(std::int32_t i=0;i<count;++i) Set_Widget_Text_VF(Widget_By_Id_VF(0x387+i),nullptr);
    }
    widget=Widget_By_Id_VF(0x382);
    if(widget) {
        game_stl::WString text{}; text.Capacity=7;
        Find_Or_Add_Narrow_Localization_UR(localization,planetary_info?"TEXT_PLANETARY_CORRUPTION_INFO":"TEXT_CORRUPTION_TITLE",&text);
        Set_Widget_Text_VF(widget,&text); game_stl::Tidy(&text);
    }
    widget=Widget_By_Id_VF(0x383);
    if(widget) {
        auto text=Copy_Wide_VF(static_cast<Planet_VF*>(planet)->Type->Name);
        Set_Widget_Text_VF(widget,&text); game_stl::Tidy(&text);
    }
    widget=Widget_By_Id_VF(0x385);
    if(widget) {
        game_stl::WString text{}; text.Capacity=7;
        Find_Or_Add_Narrow_Localization_UR(localization,"TEXT_BUTTON_CANCEL",&text);
        Set_Widget_Text_VF(widget,&text); game_stl::Tidy(&text);
    }
    Replace_Reference_VF(owner->Target,create_target(50,50));
    Replace_Reference_VF(owner->Depth,create_depth(50,50));
    for(std::int32_t i=0;i<owner->Options.Count;++i) {
        auto* option=owner->Options.Data+i;
        const auto kind=option->Kind;
        if(kind==-1) continue;
        std::uint32_t used=0;
        void* table=engine::config::Game_Constants_Field<void,0x0>();
        widget=Widget_By_Id_VF(0x389+i);
        auto* icon=static_cast<game_stl::String*>(statics::Element_Or_Null<0x11f90,0x11f88,32>(table,kind));
        if(planetary_info) {
            if(0x7fffffffffffffff-icon->Size<2) leaf::Throw_Vector_Too_Long_RW();
            game_stl::String image{}; image.Size=icon->Size+2; image.Capacity=15;
            if(image.Size>15) {
                image.Capacity=std::min<std::uint64_t>(std::max<std::uint64_t>(image.Size|15,22),0x7fffffffffffffff);
                image.Pointer=static_cast<char*>(game_stl::Allocate_Bytes(image.Capacity+1));
            }
            char* buffer=image.Capacity>15?image.Pointer:image.Buffer;
            buffer[0]='f'; buffer[1]='_';
            std::memmove(buffer+2,icon->c_str(),static_cast<std::size_t>(icon->Size)); buffer[image.Size]=0;
            Set_Widget_Image_VF(widget,image.c_str()); game_stl::Tidy(&image);
        } else Set_Widget_Image_VF(widget,icon->c_str());
        Set_Pointer_Slot_RX(widget,reinterpret_cast<void*>(static_cast<std::intptr_t>(i)),0);
        Show_Widget_VF(widget);
        widget=Widget_By_Id_VF(0x38f+i);
        auto* key=statics::Element_Or_Null<0x11fa8,0x11fa0,32>(table,kind);
        if(key) {
            auto text=Copy_Wide_VF(*static_cast<game_stl::WString*>(Find_Localized_Name_UQ(localization,key,1)));
            Set_Widget_Text_VF(widget,&text); game_stl::Tidy(&text);
        }
        Show_Widget_VF(widget);
        const auto description_id=i*4+0x392;
        widget=Widget_By_Id_VF(description_id);
        key=statics::Element_Or_Null<0x11fc0,0x11fb8,32>(table,kind);
        if(key) {
            const auto* dimensions=static_cast<const float*>(statics::Field_Subobject_Or_Null<0x80, 0x2e0>(widget));
            auto text=Copy_Wide_VF(*static_cast<game_stl::WString*>(Find_Localized_Name_UQ(localization,key,1)));
            engine::text::Owned_Wide_Lines lines;
            Wrap_Widget_Text_VF(widget,&text,dimensions,lines.Storage());
            const auto count=std::min(lines.ActiveCount,4);
            for(std::int32_t j=0;j<count;++j) {
                widget=Widget_By_Id_VF(description_id+j); Set_Widget_Text_VF(widget,lines.Vector+j); Show_Widget_VF(widget);
            }
            game_stl::Tidy(&text);
        }
        widget=Widget_By_Id_VF(0x39e+i);
        auto requirement=Copy_Wide_VF(*find_text("TEXT_CORRUPTION_REQUIREMENT"));
        Set_Widget_Text_VF(widget,&requirement); Show_Widget_VF(widget);
        widget=Widget_By_Id_VF(0x38c+i);
        const auto credits=Round_Float_To_Int(option->Cost);
        wchar_t buffer[40]; Format_Wide_Counted_IY(buffer,32,L"$ %d",credits);
        game_stl::WString cost{}; cost.Capacity=7;
        Assign_Wide_Text_TC(&cost,buffer,std::wcslen(buffer));
        Set_Widget_Text_VF(widget,&cost); Show_Widget_VF(widget);
        const auto special=option->Special;
        if(special!=-1) {
            widget=Widget_By_Id_VF(i*8+0x3a1);
            icon=static_cast<game_stl::String*>(statics::Element_Or_Null<0x11fd8,0x11fd0,32>(table,special));
            if(icon) {
                Set_Widget_Image_VF(widget,icon->c_str()); Enable_Widget_VF(widget); Show_Widget_VF(widget);
                Set_Pointer_Slot_RX(widget,reinterpret_cast<void*>(std::uintptr_t{2}),0);
                Set_Pointer_Slot_RX(widget,reinterpret_cast<void*>(static_cast<std::intptr_t>(special)),1);
            }
            used=1;
        }
        auto* type=static_cast<Object_Type_VF*>(Select_Type_With_Objects_CD(option));
        if(type) {
            widget=Widget_By_Id_VF(static_cast<std::int32_t>((used+i*2)*4+0x3a1));
            game_stl::String image; Copy_String_Construct(&image,&type->Icon);
            Set_Widget_Image_VF(widget,image.c_str()); Enable_Widget_VF(widget); Show_Widget_VF(widget);
            Set_Pointer_Slot_RX(widget,reinterpret_cast<void*>(std::uintptr_t{1}),0);
            Set_Pointer_Slot_RX(widget,type,1);
            ++used; game_stl::Tidy(&image);
        }
        if(used<2) {
            const auto count=std::min(option->Types.Count,used?3:7);
            auto** data=option->Types.Data;
            if(count>0) {
                const auto first=static_cast<std::int32_t>((used+i*2)*4+0x3a1);
                const float rgb[]={99.0f,80.0f,47.0f};
                for(std::int32_t j=0;j<count;++j) {
                    void* required=data[j];
                    if(required) {
                        auto* current=*engine::modes::Manager_Field<Mode_VF*,0x38>();
                        auto* objects=static_cast<Dynamic_Vector_VF<void*>*>(Collect_Objects_Of_Type_BQ(current->Mode,required,nullptr));
                        if(objects && objects->Count>0 && objects->Data[0]) {
                            widget=Widget_By_Id_VF(first+j);
                            void* preview=Render_Object_Preview_VA(self,objects->Data[0],rgb,(0x1p-2f));
                            if(preview) Add_Reference_VF(preview);
                            Set_Widget_Preview_VF(widget,&preview); Enable_Widget_VF(widget); Show_Widget_VF(widget);
                            Set_Pointer_Slot_RX(widget,reinterpret_cast<void*>(std::uintptr_t{3}),0);
                            Set_Pointer_Slot_RX(widget,required,1);
                        }
                    }
                }
            }
        }
        game_stl::Tidy(&cost); game_stl::Tidy(&requirement);
    }
    if(owner->Target) { Release_Reference_VF(owner->Target); owner->Target=nullptr; }
    if(owner->Depth) { Release_Reference_VF(owner->Depth); owner->Depth=nullptr; }
    owner->Active=1;
    auto* current=*engine::modes::Manager_Field<Event_Mode_VF*,0x38>();
    reimpl::original<void(*)(void*,void*)>(0x140326e80)(current->Events,planet);
    Update_Requirement_Gadgets_TU(self);
}
REIMPL_REPLACE(0x1403c6eb0,leaf::Show_Corruption_Dialog_VF);

void Load_Planet_Map_Markers_VF(void* self) {
 engine::maps::Load_Planet_Markers(self);
}
REIMPL_REPLACE(0x1403d4490,leaf::Load_Planet_Map_Markers_VF);

void Show_Auto_Resolve_Dialog_VF(std::uint8_t keep_running) {
    void* gui=engine::ui::Primary_GUI_Field<void,0>();
    auto* dialog=&engine::ui::Space_Auto_Resolve().Dialog;
    const bool lite=*reimpl::at<std::uint8_t>(0x140a10fec)!=0;
    auto name=Heap_Text_VF(lite?0x1408046d0:0x1408046f0,lite?28:23,lite?28:23);
    *dialog=static_cast<std::int32_t>(Create_Named_Dialog_UZ(gui,&name,reimpl::at<void>(0x1400a8b80),0,1,
        ::engine::constants::Scalar_One,1));
    game_stl::Tidy(&name);
    name=Heap_Text_VF(0x1407ffb28,23,23);
    Set_Gadget_Visible_NY(gui,*dialog,reinterpret_cast<const std::string*>(&name),0);
    game_stl::Tidy(&name);
    name=Heap_Text_VF(0x140804708,25,25);
    Dispatch_Gadget_Flag22_BS(gui,*dialog,reinterpret_cast<const std::string*>(&name),!*reimpl::at<std::uint8_t>(0x140a10fec));
    game_stl::Tidy(&name);
    engine::ui::Space_Auto_Resolve().Force_Count=0; engine::ui::Space_Auto_Resolve().Opposing_Force_Count=0;
    Refresh_Auto_Resolve_Forces_TG();
    auto* mode=*engine::modes::Manager_Field<Mode_VF*,0x38>();
    auto* combat=static_cast<Combat_VF*>(Get_Head_If_Count_Entry(mode->Mode));
    auto body=[&] {
        if(!combat) return;
        void* players=::players::Primary_Field<void>();
        auto find=::players::Native_Index_Lookup<void*(*)(void*,std::int32_t)>();
        auto* defender=static_cast<Combat_Player_VF*>(find(players,combat->Defender));
        auto* attacker=static_cast<Combat_Player_VF*>(find(players,combat->Attacker));
        if(!defender || !attacker) return;
        auto set_text=[&](game_stl::String& key,void* text) {
            Set_Gadget_Text_NY(gui,*dialog,reinterpret_cast<const std::string*>(&key),text);
        };
        if(Current_Pointer(players)!=defender && Current_Pointer(players)!=attacker) {
            const std::uintptr_t labels[]={0x140804728,0x140804758,0x140804790};
            const std::uint64_t lengths[]={22,25,24};
            for(std::size_t i=0;i<3;++i) {
                game_stl::WString empty{}; empty.Capacity=7;
                Assign_Wide_Text_TC(&empty,L"",0);
                game_stl::String key{}; game_stl::Construct_Empty(&key);
                Assign_String_TA(&key,reimpl::at<const char>(labels[i]),lengths[i]);
                set_text(key,&empty); game_stl::Tidy(&key); game_stl::Tidy(&empty);
            }
            game_stl::String key{}; game_stl::Construct_Empty(&key);
            Assign_String_TA(&key,"IDC_WITHDRAW_BUTTON",19);
            Set_Gadget_Visible_NY(gui,*dialog,reinterpret_cast<const std::string*>(&key),0);
            game_stl::Tidy(&key);
            return;
        }
        auto key=Heap_Text_VF(0x140804728,22,22);
        mode=*engine::modes::Manager_Field<Mode_VF*,0x38>();
        auto* planet=static_cast<Planet_VF*>(::collision::Find_Object_By_Id(mode->Mode,static_cast<std::uint32_t>(combat->Planet)));
        set_text(key,&planet->Type->Name); game_stl::Tidy(&key);
        Faction_VF* faction=defender->Faction;
        if(!faction) return;
        float color[4];
        Copy_Float4(color,static_cast<const float*>(Select_Field_By_Current(faction,0)));
        color[3]=1.0f;
        auto set_icon=[&](Faction_VF* side,bool defending) {
            game_stl::String image{}; game_stl::Construct_Empty(&image);
            Assign_String_TA(&image,side->Icon.c_str(),std::strlen(side->Icon.c_str()));
            game_stl::String control;
            if(defending) control=Heap_Text_VF(0x140804740,17,17);
            else { game_stl::Construct_Empty(&control); Assign_String_TA(&control,"IDC_INVADER_ICON",16); }
            Set_Gadget_Image_By_Name_BS(gui,*dialog,reinterpret_cast<const std::string*>(&control),
                reinterpret_cast<const std::string*>(&image),color,2,1);
            game_stl::Tidy(&control); game_stl::Tidy(&image);
            if(defending) control=Heap_Text_VF(0x140804758,25,25);
            else { game_stl::Construct_Empty(&control); Assign_String_TA(&control,"IDC_TEXT_INVADING_FORCES",24); }
            set_text(control,&side->Name); game_stl::Tidy(&control);
        };
        set_icon(faction,true);
        faction=attacker->Faction;
        if(faction) {
            const auto* rgb=static_cast<const float*>(Select_Field_By_Current(faction,0));
            std::memcpy(color,rgb,12); color[3]=1.0f;
            set_icon(faction,false);
        }

    };
    body();
    engine::ui::Space_Auto_Resolve().Active=1;
    if(!keep_running) Activate_State_Six_SG((*engine::modes::Manager_Field<Mode_VF*,0x38>())->Mode);
}
REIMPL_REPLACE(0x1400a7fb0,leaf::Show_Auto_Resolve_Dialog_VF);

void Show_Game_Options_VF() {
    void* gui=engine::ui::Primary_GUI_Field<void,0>();
    auto* dialog=&engine::ui::Ingame_Options().Dialog;
    if(*reimpl::at<std::uint8_t>(0x140a61eb9)==1 &&
       engine::ui::Find_Visible_Dialog_By_Id(gui,*dialog)) return;
    auto demo=[] { return tiny::Get_Byte_Field<0x34a>(engine::camera::Motion_Field<void,0x0>()); };
    if(demo()==1) return;
    reimpl::original<void(*)()>(0x140086370)();
    auto cursor=engine::input::Get_Cursor_Manager;
    if(!static_cast<Cursor_VF*>(cursor())->Visible) Request_Cursor_Visibility_OS(cursor(),1);
    reimpl::original<void(*)()>(0x14007fa80)();
    auto name=Native_Heap_Text_VF("IDD_GAME_OPTIONS_DIALOG",23,23);
    *dialog=static_cast<std::int32_t>(Create_Named_Dialog_UZ(gui,&name,reinterpret_cast<void*>(reimpl::original<void(*)(void*)>(0x1400a3680)),0,1,
        ::engine::constants::Scalar_One,1));
    game_stl::Tidy(&name);
    name=Native_Heap_Text_VF("IDC_DIALOG_CLOSE_BUTTON",23,23);
    Set_Gadget_Visible_NY(gui,*dialog,reinterpret_cast<const std::string*>(&name),0);
    game_stl::Tidy(&name);
    *reimpl::at<std::uint8_t>(0x140a61eb9)=1;
    Set_Movie_Paused_ML(engine::video::Field<void,0x140b306dd>(),1);
    engine::ui::Ingame_Options().Saved_Tutorial=*engine::tutorial::Field<std::uint8_t>(0x42);
    *engine::tutorial::Field<std::uint8_t>(0x42)=1;
    Clear_Tooltip_Drawings_OH(engine::ui::Tooltip_Field<void>());
    auto* mode=*engine::modes::Manager_Field<Mode_VF*,0x38>();
    if(!mode) return;
    void* manager=engine::modes::Manager_Field<void,0x0>();
    auto disable=[&](const char* text) {
        auto control=Inline_Text_VF(text,13);
        Invoke_Named_Control_Slot12_RD(gui,*dialog,reinterpret_cast<const std::string*>(&control));
        game_stl::Tidy(&control);
    };
    if(reimpl::original<bool(*)(void*)>(0x14028af80)(manager) || *engine::ui::Modal_Field<std::uint8_t,0x20>() ||
       demo() || reimpl::original<bool(*)(void*)>(0x14028af00)(manager) ||
       static_cast<Player_VF*>(Current_Pointer(::players::Primary_Field<void>()))->Special) {
        disable("IDC_LOAD_GAME"); disable("IDC_SAVE_GAME");
    }
    if(reimpl::original<bool(*)(void*)>(0x14028af30)(manager)) {
        disable("IDC_LOAD_GAME");
        void* current=*engine::modes::Manager_Field<void*,0x38>();
        // Signature from call site 0x1400a33f4: rcx only, AL tested.
        if(current && Slot_VF<bool(*)(void*)>(current,0xf0/8)(current)) disable("IDC_SAVE_GAME");
    }
    if(mode->Kind==0 || leaf_f::Has_Kind3_Pointer_Not_Kind1(static_cast<leaf_f::KindOwner*>(manager))) {
        if(*engine::ui::Command_Bar_At<std::int32_t,0x140b2a8c8>() && !*engine::simulation::Synchronizer_Field<std::uint8_t,0xb0b0>()) {
            *engine::simulation::Synchronizer_Field<std::uint8_t,0xb0b0>()=1; *engine::simulation::Synchronizer_Field<std::uint8_t,0xb0b5>()=0;
        }
        if(!engine::ui::Ingame_Options().Audio_Paused) {
            Call_Pending_Handles(audio::Primary_Audio_Field<void,0x490>());
            Stop_Finished_Voice_Slots(audio::Primary_Audio_Field<void,0x68>());
            Pause_Streams_Nested_CB(audio::Primary_Audio_Field<void,0xf40>());
            Increment_Enabled_Counter_RV(audio::Speech_Field<void,0x0>());
            Increment_Enabled_Counter_RV(static_cast<void*>(&audio::Weather_Audio()));
            engine::ui::Ingame_Options().Audio_Paused=1;
        }
    }
}
REIMPL_REPLACE(0x1400a2fe0,leaf::Show_Game_Options_VF);



void Refresh_Selected_Speech_VF() {
    game_stl::WString selected{}, caption{}; selected.Capacity=7; caption.Capacity=7;
    auto name=Heap_Text_VF(0x140817850,17,17);
    const auto index=static_cast<std::int32_t>(Read_Entry_Wide_Text_BP(engine::ui::Primary_GUI_Field<void,0>(),
        *reimpl::at<std::int32_t>(0x140a11f28),reinterpret_cast<const std::string*>(&name),&selected,nullptr,nullptr,nullptr));
    game_stl::Tidy(&name);
    *reimpl::at<std::int32_t>(0x140a11f2c)=index;
    Assign_Wide_Text_TC(&caption,L"Nothing Selected",16);
    if(index>=0) {
        void* entry=Pointer_Vector_48_Element_LK_Entry(audio::Speech_Field<void,0x0>(),index);
        if(entry) {
            game_stl::WString wide;
            auto* converted=static_cast<game_stl::WString*>(Construct_Wide_From_UTF8_BP(&wide,static_cast<const std::string*>(entry)));
            const wchar_t* text=converted->c_str();
            const auto count=statics::Vector_Size<0x48,3>(audio::Speech_Field<std::uint8_t,0x0>());
            Format_Wide_String_TZ(&caption,reimpl::at<const wchar_t>(0x140816e68),text,index,static_cast<std::uint32_t>(count));
            game_stl::Tidy(&wide);
        }
    }
    auto set_caption=[&](std::uintptr_t text,std::size_t length) {
        auto control=Heap_Text_VF(text,length,length);
        auto* color=static_cast<const float*>(engine::graphics::Palette_Color(1));
        Set_Gadget_Text_Color_By_Name_BS(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a11f28),
            reinterpret_cast<const std::string*>(&control),reinterpret_cast<const std::wstring*>(&caption),color);
        game_stl::Tidy(&control);
    };
    set_caption(0x140817868,23);
    Assign_Wide_Text_TC(&caption,L"No sample selected",18);
    set_caption(0x140817830,27); set_caption(0x140816d40,22);
    Refresh_English_List_UX(); Refresh_Local_List_UY(); Populate_Sample_List_TW();
    game_stl::Tidy(&caption); game_stl::Tidy(&selected);
}
REIMPL_REPLACE(0x1400f9640,leaf::Refresh_Selected_Speech_VF);

// SignalListener subobject (vtable reference 0x1408bdaf0).
void Notify_Object_Subscription_VF(void* self, void* source, std::uint32_t event) {
    if(event==9) return;
    auto* listener=static_cast<Subscription_VF*>(self);
    void* object=source ? static_cast<std::uint8_t*>(source)-0x38 : nullptr;
    if(event==10) {
        auto* current=listener->Object;
        if(current) {
            if(listener->Player==-1) return;
            if(!Check_Mode_Grid_Points_PC(current->Component->Grid,listener->Player,current,0)) return;
        }
    } else {
        if(event!=11 && event!=16 && event!=26) return;
        if(object==listener->Object) { listener->Object=nullptr; listener->Invalidated=1; return; }
    }
    Remove_Object_Subscriptions_UZ(static_cast<std::uint8_t*>(self)-0x30,object);
}
REIMPL_REPLACE(0x1406addf0,leaf::Notify_Object_Subscription_VF);

std::uintptr_t Set_Team_Filtered_Path_VF(void* self, void* input) {
    const auto result=Set_Filtered_Locomotor_Path_UV(self,input);
    void* object=static_cast<Owner28_VF*>(self)->Object;
    // Signatures from call sites 0x14062f91f / 0x14062f95c:
    // rcx receiver, edx interface id, r8 is only the vtable scratch.
    auto query=[](void* p,std::uint32_t id) { return Slot_VF<void*(*)(void*,std::uint32_t)>(p,2)(p,id); };
    void* team=query(object,0x16);
    if(team) {
        for(std::int32_t i=0;i<collision::Interface_Member_Count(team);++i) {
            void* member=collision::Interface_Member_At(team,i);
            if(member) {
                void* movement=query(member,1);
                // Signature from call site 0x14062f96e: rcx only; AL tested.
                if(movement && Slot_VF<bool(*)(void*)>(movement,0x220/8)(movement)) {
                    // Signature from call site 0x14062f981: rcx, rdx=input.
                    Slot_VF<void(*)(void*,void*)>(movement,0x190/8)(movement,input);
                }
            }
        }
        const auto count=static_cast<std::int32_t>(static_cast<game_stl::Vector<Path_Record_VF>*>(input)->size());
        auto* last=static_cast<const std::uint32_t*>(Get_Entry_Clamped(input,static_cast<std::uint32_t>(count)-1));
        gameobject::Set_Team_Destination(team,last);
        gameobject::Set_Team_Flag_44(team,1);
    }
    return result;
}
REIMPL_REPLACE(0x14062f8f0,leaf::Set_Team_Filtered_Path_VF);

void Parse_Gadget_Group_VF(void* parser, void* owner, void* iterator) {
    engine::ui::Parse_RC_Group(parser,*static_cast<engine::ui::Dialog*>(owner),*static_cast<engine::gui::script::Token_Node**>(iterator));
}
REIMPL_REPLACE(0x1401deff0,leaf::Parse_Gadget_Group_VF);

void Limit_Configuration_Player_Slots_VF() {
    auto* table=reimpl::at<Configuration_Table_VF>(0x140a11ea8);
    const auto configured=*reimpl::at<std::int32_t>(0x140a62294);
    const std::int32_t limit=configured<8 ? configured : 8;
    // The inlined erase always targets the final element, so its relocation
    // count is zero. Preserve its guard and the bounded number of attempts.
    std::uint32_t attempts=static_cast<std::uint32_t>(limit);
    auto count=table->Count;
    if(count>limit) do {
        const auto last=count-1;
        if(table->Data[last].Player!=-1 && last>=0 && last<count) {
            count=table->Count-1; table->Count=count;
        }
        --attempts;
    } while(static_cast<std::int32_t>(attempts)>0 && count>limit);
    if(count>0) for(std::int32_t i=0;i<count;++i) {
        if(table->Data[i].Player>=limit) {
            const auto slot=Find_Unused_Player_Slot_UV(table,nullptr);
            if(slot!=-1) table->Data[i].Player=slot;
            count=table->Count;
        }
    }
}
REIMPL_REPLACE(0x1400f4cc0,leaf::Limit_Configuration_Player_Slots_VF);

void Receive_Lan_Save_Game_VF(void* player, std::int32_t message, void* text) {
    auto* source=static_cast<Lan_Player_VF*>(player);
    auto* value=static_cast<game_stl::WString*>(text);
    if(message==13) {
        Debug_Printf("Received LAN SaveGame List [%ls] from player %ls\012",value->c_str(),source->Name.c_str());
        Decode_Hex_Records_UR(&engine::saves::Metadata(),text,player);
    } else if(message==14) {
        auto* selected=reimpl::at<std::int32_t>(0x140a11758);
        if(source->Ready && reimpl::original<bool(*)(game_stl::WString*,game_stl::WString*)>(0x1400bac60)(
            &source->Identity,engine::net::Broadcaster_Field<game_stl::WString>(0x38)) && !*reimpl::at<std::uint8_t>(0x140a61f29)) {
            *selected=-1;
            if(value->Size>=2) {
                std::int32_t index=-1;
                // Preserve the original narrow CRT wrapper and its wide-format
                // address, despite the apparent mismatch (0x1400ba1d7).
                reimpl::original<std::int32_t(*)(char*,const char*,...)>(0x140058a10)(
                    reinterpret_cast<char*>(const_cast<wchar_t*>(value->c_str())),reimpl::at<const char>(0x1408152e8),&index);
                if(((static_cast<std::uint32_t>(index)+1)&0xfffffeff)!=0 &&
                   Get_Local_Player_Locked_BQ(engine::net::Broadcaster_Field<void>(0x0))) {
                    if(index<static_cast<std::int32_t>(source->SavesEnd-source->Saves)) {
                        auto& key=source->Saves[index];
                        *selected=reimpl::original<std::int32_t(*)(void*,std::int32_t,std::int32_t)>(0x140055600)(
                            &engine::saves::Metadata(),key.A,key.B);
                    }
                }
            }
        }
        Update_Load_Game_Title_VA(*selected);
    }
}
REIMPL_REPLACE(0x1400ba150,leaf::Receive_Lan_Save_Game_VF);

void Show_Invade_Planet_Dialog_VF(void* fleet, void* planet) {
    if(*reimpl::at<std::uint8_t>(0x140a61ee8)==1 || !fleet || !planet) return;
    auto name=Heap_Text_VF(0x140806370,24,24);
    *reimpl::at<std::uint32_t>(0x140a11514)=Create_Named_Dialog_UZ(engine::ui::Primary_GUI_Field<void,0>(),&name,
        reimpl::at<void>(0x1400a7de0),0,1,::engine::constants::Scalar_One,1);
    game_stl::Tidy(&name);
    *reimpl::at<void*>(0x140a61ef0)=fleet;
    *reimpl::at<void*>(0x140a61ef8)=planet;
    *reimpl::at<std::uint8_t>(0x140a61ee8)=1;
    game_stl::WString format{}; format.Capacity=7;
    Find_Or_Add_Narrow_Localization_UR(localization::Master_As<void>(),reimpl::at<const char>(0x140806390),&format);
    auto* current=*reimpl::at<Planet_VF*>(0x140a61ef8);
    wchar_t buffer[128];
    Format_Wide_Counted_IY(buffer,128,format.c_str(),current->Type->Name.c_str());
    game_stl::WString rendered{}; rendered.Capacity=7;
    Assign_Wide_Text_TC(&rendered,buffer,std::wcslen(buffer));
    auto control=Inline_Text_VF(reimpl::at<const char>(0x1408063a8),15);
    Set_Gadget_Text_NY(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a11514),
        reinterpret_cast<const std::string*>(&control),&rendered);
    game_stl::Tidy(&control); game_stl::Tidy(&rendered); game_stl::Tidy(&format);
}
REIMPL_REPLACE(0x1400a7aa0,leaf::Show_Invade_Planet_Dialog_VF);
}

namespace engine::ui {
void Parse_RC_Group(void* parser,Dialog& owner,gui::script::Token_Node*& cursor,gui::script::Token_Node* end) {
    auto* current=cursor;
    if(!current || current==end || current->Value.Kind!=15)throw std::invalid_argument("Expected GUI BEGIN");
    current=current->Next;
    while(current && current!=end && current->Value.Kind!=0x10) {
        auto* previous=current;
        switch(current->Value.Kind) {
        case 0x11:Parse_RC_Pushbutton(owner,current,end);break;
        case 0x12:Parse_RC_Text(owner,current,end);break;
        case 0x13:Parse_RC_Editbox(owner,current,end);break;
        case 0x14:Parse_RC_Combobox(owner,current,end);break;
        case 0x15:leaf::Parse_Listbox_UL(parser,&owner,&current);break;
        case 0x16:leaf::Parse_Scrollbar_UE(parser,&owner,&current);break;
        case 0x17:leaf::Parse_Dialog_Control_Bounded_VA(parser,&owner,&current,end);break;
        case 0x20:Parse_Frame_Control(owner,current,end);break;
        default:throw std::invalid_argument("Unsupported GUI gadget token");
        }
        if(current==previous)throw std::logic_error("GUI gadget parser did not advance");
    }
    if(!current || current==end)throw std::invalid_argument("Unterminated GUI group");
    cursor=current->Next;
}
}
