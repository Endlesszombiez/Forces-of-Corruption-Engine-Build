#include "game/ui/gui_manager_runtime.hpp"
#include "game/foundation/scanning.hpp"
#include "game/net/nat_utility.hpp"
#include "game/net/primary_network.hpp"
#include "game/timing/clock.hpp"
#include "game/net/packet_filter.hpp"
#include "game/net/packet_pool.hpp"
// UPnP detail-list population; original function name unknown.
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/ui/listbox.hpp"
#include "game/ui/named_control.hpp"
#include "game/leaf/leaf_xi/leaf_api_xi.hpp"
#include "game/leaf/leaf_kw/leaf_api_kw.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_su/leaf_api_su.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/statics/msvc_stl.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace {
// List-box cell, from constructors 1401caf40 / 1401caed0.
struct Cell_XI {
    game_stl::WString Text;
    float Foreground[4];
    float Background[4];
    std::uint32_t Flags;
    std::uint8_t Padding44[4];
    void* Object;
};
static_assert(sizeof(Cell_XI)==0x50);
static_assert(offsetof(Cell_XI,Text)==0);
static_assert(offsetof(Cell_XI,Foreground)==0x20);
static_assert(offsetof(Cell_XI,Background)==0x30);
static_assert(offsetof(Cell_XI,Flags)==0x40);
static_assert(offsetof(Cell_XI,Object)==0x48);
// Override record returned by 1401c3140 (also described in leaf_kw).
struct Style_XI {
    game_stl::WString Text;
    std::uint64_t Present;
    std::uint32_t Unknown28;
    float Foreground[4];
    float Background[4];
    std::uint8_t Enabled;
    std::uint8_t Selected;
    std::uint8_t Padding4e[2];
    float Scale;
    std::uint32_t Unknown54;
};
static_assert(sizeof(Style_XI)==0x58);
static_assert(offsetof(Style_XI,Text)==0);
static_assert(offsetof(Style_XI,Present)==0x20);
static_assert(offsetof(Style_XI,Unknown28)==0x28);
static_assert(offsetof(Style_XI,Foreground)==0x2c);
static_assert(offsetof(Style_XI,Background)==0x3c);
static_assert(offsetof(Style_XI,Enabled)==0x4c);
static_assert(offsetof(Style_XI,Selected)==0x4d);
static_assert(offsetof(Style_XI,Scale)==0x50);
static_assert(offsetof(Style_XI,Unknown54)==0x54);
// UPnP device table, strings and bitrates as read at 140124d00..14012698d.
struct Device_XI {
    game_stl::WString Text[12];
    std::uint8_t NatEnabled;
    std::uint8_t PortMappingEnabled;
    std::uint8_t Padding182[6];
    game_stl::WString WanAccessType;
    game_stl::WString PhysicalLinkStatus;
    std::int32_t UpstreamMaxBitrate;
    std::int32_t DownstreamMaxBitrate;
};
static_assert(sizeof(Device_XI)==0x1d0);
static_assert(offsetof(Device_XI,Text)==0);
static_assert(offsetof(Device_XI,NatEnabled)==0x180);
static_assert(offsetof(Device_XI,PortMappingEnabled)==0x181);
static_assert(offsetof(Device_XI,WanAccessType)==0x188);
static_assert(offsetof(Device_XI,PhysicalLinkStatus)==0x1a8);
static_assert(offsetof(Device_XI,UpstreamMaxBitrate)==0x1c8);
static_assert(offsetof(Device_XI,DownstreamMaxBitrate)==0x1cc);
using Cells_XI=game_stl::Vector<Cell_XI>;

void Control_Name_XI(game_stl::String* name,bool inlineCopy) {
    if(inlineCopy) {
        name->Pointer=static_cast<char*>(game_stl::Game_New(0x20));
        name->Size=0x18; name->Capacity=0x1f;
        std::memcpy(name->Pointer,"IDC_UPNP_DETAILS_LISTBOX\000",0x19);
    } else {
        name->Pointer=nullptr; name->Size=0; name->Capacity=0xf;
        leaf::Assign_String_TA(name,"IDC_UPNP_DETAILS_LISTBOX",0x18);
    }
}
void Append_Cell_XI(Cells_XI* cells,const Cell_XI* cell) {
    if(cells->Last!=cells->End) {
        engine::ui::Copy_Listbox_Column(cells->Last,cell);
        ++cells->Last;
    } else leaf::Insert_Record80_SU(cells,cells->Last,cell);
}
void Add_Row_XI(Cells_XI* cells,Cell_XI* label,Cell_XI* value,std::uint32_t row,bool inlineCopy) {
    Append_Cell_XI(cells,label); Append_Cell_XI(cells,value);
    game_stl::String name;
    Control_Name_XI(&name,inlineCopy);
    engine::ui::Add_Named_Listbox_Row(
        engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::uint32_t>(0x140a122f0),&name,cells,row,row,0,0,nullptr);
    game_stl::Tidy(&name);
}
void Clear_Rows_XI(Cells_XI* cells) {
    auto* end=cells->Last;
    // The first fifteen iterations inline vector::clear; the final ones call resize(0).
    if(end!=cells->First) {
        for(auto* p=cells->First;p!=end;++p) engine::ui::Destroy_Listbox_Column(p);
        cells->Last=cells->First;
    }
}
void Set_Cell_Text_XI(Cell_XI* cell,const game_stl::WString* text) {
    if(static_cast<const void*>(cell)!=static_cast<const void*>(text))
        leaf::Assign_Wide_Text_TC(&cell->Text,text->c_str(),text->Size);
}
void Label_XI(Cell_XI* cell,std::uintptr_t address,std::uint64_t count) {
    leaf::Assign_Wide_Text_TC(&cell->Text,reimpl::at<const wchar_t>(address),count);
}

} // namespace

namespace leaf {
void Populate_UPnP_Details_XI() {
    game_stl::String name;
    Control_Name_XI(&name,true);
    engine::ui::Clear_Named_Listbox_Rows(
        engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::uint32_t>(0x140a122f0),&name,false);
    game_stl::Tidy(&name);
    Control_Name_XI(&name,true);
    auto* source=static_cast<Style_XI*>(Find_Override_Record_KW(engine::ui::Primary_GUI_Field<void,0>(),
        *reimpl::at<std::uint32_t>(0x140a122f0),&name,11));
    Style_XI style;
    style.Text.Pointer=nullptr; style.Text.Size=0; style.Text.Capacity=0;
    const auto size=source->Text.Size;
    if(size<8) {
        std::memcpy(style.Text.Buffer,source->Text.c_str(),16); style.Text.Capacity=7;
    } else {
        auto capacity=size|7;
        if(capacity>0x7ffffffffffffffeULL) capacity=0x7ffffffffffffffeULL;
        style.Text.Pointer=static_cast<wchar_t*>(Allocate_Count_Wchars_IY(&style.Text,capacity+1));
        std::memmove(style.Text.Pointer,source->Text.c_str(),size*2+2);
        style.Text.Capacity=capacity;
    }
    style.Text.Size=size; style.Present=source->Present; style.Unknown28=source->Unknown28;
    Copy_Float4(style.Foreground,source->Foreground); Copy_Float4(style.Background,source->Background);
    style.Enabled=source->Enabled; style.Selected=source->Selected;
    style.Scale=source->Scale; style.Unknown54=source->Unknown54;
    game_stl::Tidy(&name);
    Cell_XI label,value;
    engine::ui::Construct_Listbox_Column(&label);
    engine::ui::Construct_Listbox_Column(&value);
    Cells_XI cells{nullptr,nullptr,nullptr};
    float foreground[4],background[4];
    Copy_Float4(foreground,style.Foreground); Copy_Float4(background,style.Background);
    label.Flags=0; label.Object=nullptr; value.Flags=0x3e99999a; value.Object=nullptr;
    std::memcpy(label.Foreground,foreground,16); std::memcpy(value.Foreground,foreground,16);
    std::memcpy(label.Background,background,16); std::memcpy(value.Background,background,16);
    const auto nat=net::Primary_Nat_Utility().Snapshot();
    std::uint32_t row=0;
    if(static_cast<std::int32_t>(nat.Devices.size())!=0) {
        std::int32_t index=0;
        std::uint64_t offsetIndex=0;
        if(static_cast<std::int32_t>(nat.Devices.size())>0) do {
            auto* device=&nat.Devices[offsetIndex];
            constexpr std::uintptr_t labels[]={0x140818840,0x140818868,0x140818890,0x1408188b8,
                0x1408188e0,0x140818908,0x140818930,0x140818958,0x140818980,0x1408189a8,0x1408189d0,0x1408189f8};
            for(std::uint32_t field=0;field<12;++field) {
                Label_XI(&label,labels[field],field==10?17:16);
                Assign_Wide_Text_TC(&value.Text,device->Text[field].data(),device->Text[field].size());
                Add_Row_XI(&cells,&label,&value,row+field,field<3);
                Clear_Rows_XI(&cells);
            }
            Label_XI(&label,0x140818a20,16);
            const wchar_t* text=reimpl::at<const wchar_t>(device->Nat?0x140818a44:0x1408053cc);
            std::uint64_t length=0; while(text[length]) ++length;
            Assign_Wide_Text_TC(&value.Text,text,length);
            Add_Row_XI(&cells,&label,&value,row+12,false); Clear_Rows_XI(&cells);
            Label_XI(&label,0x140818a48,18);
            text=reimpl::at<const wchar_t>(device->Mapping?0x140818a44:0x1408053cc);
            length=0; while(text[length]) ++length;
            Assign_Wide_Text_TC(&value.Text,text,length);
            Add_Row_XI(&cells,&label,&value,row+13,false); Clear_Rows_XI(&cells);
            Label_XI(&label,0x140818a70,13); Assign_Wide_Text_TC(&value.Text,device->Access.data(),device->Access.size());
            Add_Row_XI(&cells,&label,&value,row+14,false); Resize_Record80_SW(&cells,0);
            Label_XI(&label,0x140818a90,18); Assign_Wide_Text_TC(&value.Text,device->Link.data(),device->Link.size());
            Add_Row_XI(&cells,&label,&value,row+15,false); Resize_Record80_SW(&cells,0);
            Label_XI(&label,0x140818ab8,18);
            const auto upstream=std::to_wstring(device->Upstream);
            Assign_Wide_Text_TC(&value.Text,upstream.data(),upstream.size());
            Add_Row_XI(&cells,&label,&value,row+16,false); Resize_Record80_SW(&cells,0);
            Label_XI(&label,0x140818ae0,20);
            const auto downstream=std::to_wstring(device->Downstream);
            Assign_Wide_Text_TC(&value.Text,downstream.data(),downstream.size());
            Add_Row_XI(&cells,&label,&value,row+17,false); row+=18; Resize_Record80_SW(&cells,0);
            ++index; ++offsetIndex;
        } while(index<static_cast<std::int32_t>(nat.Devices.size()));
        Label_XI(&label,0x1407ff7e8,0); Label_XI(&value,0x1407ff7e8,0);
        Add_Row_XI(&cells,&label,&value,row,false); Resize_Record80_SW(&cells,0);
    }
    Control_Name_XI(&name,false);
    engine::ui::Refresh_Named_Listbox(engine::ui::Primary_GUI_Field<void,0>(),
        *reimpl::at<std::uint32_t>(0x140a122f0),&name);
    game_stl::Tidy(&name);

    if(cells.First) { Clear_Rows_XI(&cells); game_stl::Free_Storage(&cells); }
    engine::ui::Destroy_Listbox_Column(&value);
    engine::ui::Destroy_Listbox_Column(&label);
      game_stl::Tidy(&style.Text);
}
REIMPL_REPLACE(0x140124a20,leaf::Populate_UPnP_Details_XI);
} // namespace leaf

#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_nq/leaf_api_nq.hpp"
#include "game/leaf/leaf_pj/leaf_api_pj.hpp"
#include "game/leaf/leaf_po/leaf_api_po.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_ry/leaf_api_ry.hpp"
#include "game/leaf/leaf_sh/leaf_api_sh.hpp"
#include "game/leaf/leaf_sl/leaf_api_sl.hpp"
#include "game/leaf/leaf_td/leaf_api_td.hpp"
#include "game/leaf/leaf_te/leaf_api_te.hpp"
#include "game/leaf/leaf_tr/leaf_api_tr.hpp"
#include "game/leaf/leaf_tx/leaf_api_tx.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include "game/leaf/leaf_uc/leaf_api_uc.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_uq/leaf_api_uq.hpp"
#include "game/leaf/leaf_uu/leaf_api_uu.hpp"
#include "game/leaf/leaf_uz/leaf_api_uz.hpp"
#include "game/leaf/leaf_wd/leaf_api_wd.hpp"
#include "game/leaf/leaf_wn/leaf_api_wn.hpp"
#include "game/leaf/leaf_wf/leaf_api_wf.hpp"
#include "game/leaf/leaf_bg/leaf_api_bg.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/net/bit_stream.hpp"
#include "game/core/debug.hpp"
#include <windows.h>

namespace {
using U32_XI=std::uint32_t;
using WString_XI=game_stl::WString;
struct Endpoint_XI { U32_XI Address; std::uint16_t Port; std::uint16_t Padding; };
static_assert(sizeof(Endpoint_XI)==8);
static_assert(offsetof(Endpoint_XI,Address)==0);
static_assert(offsetof(Endpoint_XI,Port)==4);
struct Pair_XI { float X,Y; };
static_assert(sizeof(Pair_XI)==8);
template<class T> struct Dynamic_XI { void* Vtable; T* Data; std::int32_t Count; U32_XI Capacity; };
static_assert(sizeof(Dynamic_XI<Pair_XI>)==0x18);
static_assert(offsetof(Dynamic_XI<Pair_XI>,Data)==8);
static_assert(offsetof(Dynamic_XI<Pair_XI>,Count)==0x10);
static_assert(offsetof(Dynamic_XI<Pair_XI>,Capacity)==0x14);
// InternetPlayerClass, constructor 14002c1f0; packet fields at 14033763d onward.
struct Player_XI {
    WString_XI Name,Password,Display;
    std::uint8_t Padding60[0x10];
    Endpoint_XI Address;
    std::uint8_t Padding78[0x10];
    Endpoint_XI Alternate;
    std::int32_t Color,Faction,Team,Unknown9c,Slot;
    std::uint8_t PaddingA4[0xc];
    U32_XI LastSeen;
    std::uint8_t PaddingB4[4];
    std::int32_t State;
    std::uint8_t FlagBC;
    std::uint8_t PaddingBD[3];
    std::uint8_t Internet,Existing,UnknownC2,Local,Host,Pending,Ready;
    std::uint8_t PaddingC7;
    WString_XI Clan,ClanTag;
    U32_XI Value108,Value10c,Value110;
    std::int32_t Value114;
    std::uint8_t Padding118[0x40];
    U32_XI Value158;
    std::uint8_t Padding15c[4];
    U32_XI Value160;
    std::uint8_t Padding164[0x4c];
    std::uint8_t Flag1b0;
    std::uint8_t Padding1b1[7];
    Dynamic_XI<Pair_XI> Locations;
    Pair_XI Position;
};
#define XI_FIELD(T,F,O) static_assert(offsetof(T,F)==O)
XI_FIELD(Player_XI,Name,0); XI_FIELD(Player_XI,Password,0x20); XI_FIELD(Player_XI,Display,0x40);
XI_FIELD(Player_XI,Address,0x70); XI_FIELD(Player_XI,Alternate,0x88);
XI_FIELD(Player_XI,Color,0x90); XI_FIELD(Player_XI,Faction,0x94); XI_FIELD(Player_XI,Team,0x98);
XI_FIELD(Player_XI,Unknown9c,0x9c); XI_FIELD(Player_XI,Slot,0xa0); XI_FIELD(Player_XI,LastSeen,0xb0);
XI_FIELD(Player_XI,State,0xb8); XI_FIELD(Player_XI,FlagBC,0xbc); XI_FIELD(Player_XI,Internet,0xc0);
XI_FIELD(Player_XI,Existing,0xc1); XI_FIELD(Player_XI,Local,0xc3); XI_FIELD(Player_XI,Host,0xc4);
XI_FIELD(Player_XI,Pending,0xc5); XI_FIELD(Player_XI,Ready,0xc6); XI_FIELD(Player_XI,Clan,0xc8);
XI_FIELD(Player_XI,ClanTag,0xe8); XI_FIELD(Player_XI,Value108,0x108); XI_FIELD(Player_XI,Value10c,0x10c);
XI_FIELD(Player_XI,Value110,0x110); XI_FIELD(Player_XI,Value114,0x114); XI_FIELD(Player_XI,Value160,0x160);
XI_FIELD(Player_XI,Value158,0x158); XI_FIELD(Player_XI,Flag1b0,0x1b0); XI_FIELD(Player_XI,Locations,0x1b8); XI_FIELD(Player_XI,Position,0x1d0);
static_assert(sizeof(Player_XI)==0x1d8);
struct Mutex_XI { HANDLE Handle; const char* Owner; };
XI_FIELD(Mutex_XI,Handle,0); XI_FIELD(Mutex_XI,Owner,8);
struct Settings_XI { U32_XI Values[7]; float Value; std::uint8_t Flags; std::uint8_t Padding[3]; };
XI_FIELD(Settings_XI,Values,0); XI_FIELD(Settings_XI,Value,0x1c); XI_FIELD(Settings_XI,Flags,0x20);
static_assert(sizeof(Settings_XI)==0x24);
// BroadcasterClass::Process_Packet, named by 14085e9b0.
struct Broadcaster_XI {
    std::uint8_t Padding00[0x30];
    std::int32_t Mode;
    std::uint8_t Padding34[4];
    WString_XI Password;
    std::uint8_t Padding58[0x20];
    WString_XI LobbyName,LobbyDescription;
    std::int32_t FactionMode;
    std::uint8_t PaddingBC[8];
    std::uint8_t Restricted;
    std::uint8_t PaddingC5[3];
    Dynamic_XI<Player_XI> LanPlayers,InternetPlayers;
    std::uint8_t PaddingF8[0x38];
    Mutex_XI Mutex;
    std::uint8_t Padding140[0x30];
    std::uint8_t RememberAddresses;
    std::uint8_t Padding171[3];
    Settings_XI Settings;
    void (*Message)(Player_XI*,U32_XI,void*);
    void (*Added)(Player_XI*);
    std::uint8_t Padding1a8[8];
    void (*Text)(Player_XI*,void*);
    void (*Joined)(Player_XI*);
    void (*Left)(Player_XI*);
    void (*HostChanged)(Player_XI*);
    void (*Changed)(Player_XI*);
    void (*Updated)(Player_XI*,std::uintptr_t,std::uintptr_t,std::uintptr_t);
    void (*SettingsChanged)(Settings_XI*,U32_XI);
    void (*Disconnected)(Player_XI*);
    std::uint8_t Padding1f0[0x28];
    U32_XI Sequence,Protocol,LobbyValue;
    std::uint8_t Padding224[4];
    std::uint8_t LobbyFlag,KeepFaction;
    std::uint8_t Padding22a[6];
    Dynamic_XI<Pair_XI> Locations;
    Pair_XI Position;
};
XI_FIELD(Broadcaster_XI,Mode,0x30); XI_FIELD(Broadcaster_XI,Password,0x38);
XI_FIELD(Broadcaster_XI,LobbyName,0x78); XI_FIELD(Broadcaster_XI,LobbyDescription,0x98);
XI_FIELD(Broadcaster_XI,FactionMode,0xb8); XI_FIELD(Broadcaster_XI,Restricted,0xc4);
XI_FIELD(Broadcaster_XI,LanPlayers,0xc8); XI_FIELD(Broadcaster_XI,InternetPlayers,0xe0);
XI_FIELD(Broadcaster_XI,Mutex,0x130); XI_FIELD(Broadcaster_XI,RememberAddresses,0x170);
XI_FIELD(Broadcaster_XI,Settings,0x174); XI_FIELD(Broadcaster_XI,Message,0x198);
XI_FIELD(Broadcaster_XI,Added,0x1a0); XI_FIELD(Broadcaster_XI,Text,0x1b0);
XI_FIELD(Broadcaster_XI,Joined,0x1b8); XI_FIELD(Broadcaster_XI,Left,0x1c0);
XI_FIELD(Broadcaster_XI,HostChanged,0x1c8); XI_FIELD(Broadcaster_XI,Changed,0x1d0);
XI_FIELD(Broadcaster_XI,Updated,0x1d8); XI_FIELD(Broadcaster_XI,SettingsChanged,0x1e0);
XI_FIELD(Broadcaster_XI,Disconnected,0x1e8); XI_FIELD(Broadcaster_XI,Sequence,0x218);
XI_FIELD(Broadcaster_XI,Protocol,0x21c); XI_FIELD(Broadcaster_XI,LobbyValue,0x220);
XI_FIELD(Broadcaster_XI,LobbyFlag,0x228); XI_FIELD(Broadcaster_XI,KeepFaction,0x229);
XI_FIELD(Broadcaster_XI,Locations,0x230); XI_FIELD(Broadcaster_XI,Position,0x248);
struct Packet_XI {
    std::uint8_t Padding00[0x78]; U32_XI Kind; std::uint8_t Padding7c[4]; U32_XI Sequence;
    std::uint8_t Padding84[0x14]; Endpoint_XI Address;
};
XI_FIELD(Packet_XI,Kind,0x78); XI_FIELD(Packet_XI,Sequence,0x80); XI_FIELD(Packet_XI,Address,0x98);
struct Connection_XI { std::uint8_t Padding00[0xa0]; std::uint16_t Port; };
XI_FIELD(Connection_XI,Port,0xa0);
struct GamePlayer_XI { std::uint8_t Padding00[0x50]; U32_XI Color,Team; };
XI_FIELD(GamePlayer_XI,Color,0x50); XI_FIELD(GamePlayer_XI,Team,0x54);
#undef XI_FIELD

U32_XI Time_XI() { return engine::timing::Clock_Ticks(); }
void Empty_Wide_XI(WString_XI* s) { s->Pointer=nullptr;s->Size=0;s->Capacity=7; }
bool Read_Wide_XI(BitStreamClass* packet,WString_XI* text) {
    return packet->BitStreamClass::Read_Wide_String(*reinterpret_cast<std::wstring*>(text));
}
void Assign_Wide_XI(WString_XI* dst,const WString_XI* src) {
    if(dst!=src) leaf::Assign_Wide_Text_TC(dst,src->c_str(),src->Size);
}
bool Equal_Wide_XI(const WString_XI* a,const WString_XI* b) {
    return reimpl::original<bool(*)(const void*,const void*)>(0x1400bac60)(a,b);
}
Player_XI* Find_Player_XI(Broadcaster_XI* self,const Endpoint_XI* address) {
    return static_cast<Player_XI*>(leaf::Find_Broadcast_Player_TE(self,address));
}
Player_XI* Local_Player_XI(Broadcaster_XI* self) {
    return static_cast<Player_XI*>(leaf::Get_Local_Player_Locked_BQ(self));
}
void Fix_Color_Faction_XI(Broadcaster_XI* self,Player_XI* player) {
    auto color=leaf::Fix_Player_Color_Clash_WD(self,static_cast<U32_XI>(player->Color),player,-1);
    if(color!=static_cast<U32_XI>(player->Color)) { player->Color=static_cast<std::int32_t>(color);leaf::Send_Key_Packet_UC(self,player); }
    auto faction=leaf::Fix_Faction_Mismatch_WF(self,player->Faction,player,-1);
    if(faction!=static_cast<U32_XI>(player->Faction)) { player->Faction=static_cast<std::int32_t>(faction);leaf::Send_Record_Packet_TX(self,player); }
}
void Acquire_XI(Mutex_XI** out,Mutex_XI* lock) {
    reimpl::original<void*(*)(void*,void*,const char*)>(0x140332eb0)(out,lock,reimpl::at<const char>(0x14085e9b0));
}
void Release_XI(Mutex_XI** out) { reimpl::original<void(*)(void*)>(0x140333040)(out); }
Dynamic_XI<Pair_XI> Empty_Pairs_XI() {
    Dynamic_XI<Pair_XI> result;result.Vtable=reimpl::at<void>(0x1407ff920);result.Data=nullptr;result.Count=0;result.Capacity=0;return result;
}
void Free_Pairs_XI(Dynamic_XI<Pair_XI>* pairs) {
    if(pairs->Data) {
        if(static_cast<std::int32_t>(pairs->Capacity)<0)
            (*reimpl::at<BOOL(WINAPI*)(HANDLE,DWORD,LPVOID)>(reimpl::Import::KERNEL32_HeapFree))((*reimpl::at<HANDLE(WINAPI*)()>(reimpl::Import::KERNEL32_GetProcessHeap))(),0,pairs->Data);
        else game_stl::Game_Delete(pairs->Data,0);
    }
}
// Inlined growth in packet type 1 starts with a positive allocator flag;
// capacity, rather than the active count, is copied by the original.
void Grow_Pairs_Inline_XI(Dynamic_XI<Pair_XI>* v,std::int32_t requested) {
    auto* old=v->Data;const auto capacity=static_cast<std::int32_t>(v->Capacity<<1)>>1;
    if(requested==0) {
        if(old) {game_stl::Game_Delete(old,0);v->Data=nullptr;v->Capacity&=0x80000000;v->Count=0;}
        return;
    }
    const auto count=static_cast<std::uint64_t>(static_cast<std::int64_t>(requested));
    const auto bytes=count>UINT64_MAX/8?UINT64_MAX:count*8;
    auto* storage=reimpl::original<Pair_XI*(*)(std::uint64_t)>(0x140769c9c)(bytes);
    if(storage) for(std::uint64_t i=0;i<count;++i) storage[i]={0.0f,0.0f};
    if(old) {
        const auto copyCount=requested<capacity?requested:capacity;
        for(std::int32_t i=0;i<copyCount;++i) storage[i]=old[i];
        game_stl::Game_Delete(old,0);
        if(requested<v->Count) v->Count=requested;
    } else v->Count=0;
    v->Data=storage;v->Capacity=(v->Capacity&0x80000000)|(static_cast<U32_XI>(requested)&0x7fffffff);
}
void Read_Pairs_XI(BitStreamClass* packet,Dynamic_XI<Pair_XI>* v,U32_XI count,bool inlineGrowth) {
    if(static_cast<std::int32_t>(count)<=0) return;
    for(U32_XI n=0;n<count;++n) {
        const float x=leaf::Read_Quantized_Field(packet,1);
        const float y=leaf::Read_Quantized_Field(packet,2);
        const auto capacity=static_cast<std::int32_t>(v->Capacity<<1)>>1;
        if(capacity<=v->Count) {
            const auto extra=capacity/10<10?10:capacity/10;
            const auto requested=static_cast<std::int32_t>(static_cast<U32_XI>(capacity)+static_cast<U32_XI>(extra));
            if(inlineGrowth) Grow_Pairs_Inline_XI(v,requested);
            else leaf::Resize_Pair32_Vector_NQ(v,requested,0,1);
        }
        const auto index=v->Count;v->Count=static_cast<std::int32_t>(static_cast<U32_XI>(index)+1);
        v->Data[index]={x,y};
    }
}
void Send_Probe_XI(Broadcaster_XI* self,Player_XI* player) {
    if(player->Local || player->State!=1 || player->Value114!=-1) return;
    void* connection=net::Primary_Handler_As<void>();
    auto* packet=static_cast<Packet_XI*>(leaf::Acquire_Packet_PO(net::Primary_Packet_Pool(),0));
    if(!connection || !packet) return;
    // BitStreamClass slot 0 Reset; signature from call site 1403379b5:
    // RCX=packet, RDX is only the vtable scratch; no other defined arguments.
    (*reinterpret_cast<void(***)(void*)>(packet))[0](packet);
    packet->Kind=1;const auto sequence=self->Sequence;self->Sequence=sequence+1;packet->Sequence=sequence;
    net::Write_Packet_Filter(net::Packet_Filter(net::PacketFilterId::Kind8),packet);
    auto* stream=reinterpret_cast<BitStreamClass*>(packet);
    stream->BitStreamClass::Write_Bits(0,1);
    stream->BitStreamClass::Write_Bits(Time_XI()-engine::timing::Clock_Origin(),32);
    Endpoint_XI address=player->Address;
    leaf::Copy_Word_RW(&packet->Address,&address);
    std::uint8_t blocked=0;leaf::Send_Packet_With_Rate_Limit_BS(connection,packet,&blocked,0);
    net::Return_Packet(net::Primary_Packet_Pool(),packet);
}
void Add_Player_XI(Broadcaster_XI* self,Player_XI* player) {
    auto* lock=&self->Mutex;
    if((*reimpl::at<DWORD(WINAPI*)(HANDLE,DWORD)>(reimpl::Import::KERNEL32_WaitForSingleObject))(lock->Handle,10000)==0)
        lock->Owner=reimpl::at<const char>(0x14085eaa0);
    else Debug_Printf("ThreadLockMutexClass -- %s failed to obtain mutex within 10 seconds (current owner is %s)\012",reimpl::at<const char>(0x14085eaa0),
        lock->Owner?lock->Owner:"Unknown");
    Debug_Printf("Adding player %ls to lan list\012",player->Name.c_str());
    leaf::Add_Lan_Player_Record(player->Internet?static_cast<void*>(&self->InternetPlayers):static_cast<void*>(&self->LanPlayers),player);
    // signature from call site 140337afc: only RCX=player survives Add_Lan_Player_Record.
    if(self->Added) self->Added(player);
    const char* owner=lock->Owner;lock->Owner=nullptr;
    if(!(*reimpl::at<BOOL(WINAPI*)(HANDLE)>(reimpl::Import::KERNEL32_ReleaseMutex))(lock->Handle)) {
        const auto error=(*reimpl::at<DWORD(WINAPI*)()>(reimpl::Import::KERNEL32_GetLastError))();
        Debug_Printf("ReleaseMutex failed with error code %d - %s (mutex owner is %s)\012",error,"RunDebugBuild",owner);
    }
}
} // namespace

namespace {
void Remember_Address_XI(Broadcaster_XI* self,const Endpoint_XI* source) {
    if(!self->RememberAddresses) return;
    auto port=source->Port;
    auto* connection=net::Primary_Handler_As<Connection_XI>();
    if(!port && connection) port=connection->Port;
    auto* addresses=reimpl::at<Dynamic_XI<Endpoint_XI>>(0x140a17330);
    for(std::int32_t i=0;i<addresses->Count;++i)
        if(addresses->Data[i].Address==source->Address && addresses->Data[i].Port==port) return;
    Endpoint_XI address;
    // 1403375c3: RCX=&local, EDX=source address, R8W=resolved port.
    reimpl::original<Endpoint_XI*(*)(Endpoint_XI*,std::int32_t,std::uint16_t)>(0x140202370)(&address,static_cast<std::int32_t>(source->Address),port);
    const auto capacity=static_cast<std::int32_t>(addresses->Capacity<<1)>>1;
    if(capacity<=addresses->Count) {
        const auto extra=capacity/10<10?10:capacity/10;
        leaf::Resize_Word_Vector_SL(addresses,static_cast<U32_XI>(capacity)+static_cast<U32_XI>(extra),0,1);
    }
    const auto index=addresses->Count;addresses->Count=static_cast<std::int32_t>(static_cast<U32_XI>(index)+1);
    leaf::Copy_Word_RW(addresses->Data+index,&address);
}
bool Same_Wide_Inline_XI(const WString_XI* a,const WString_XI* b);
void Process_Announcement_XI(Broadcaster_XI* self,BitStreamClass* packet,Endpoint_XI* source) {
    const U32_XI state=static_cast<std::uint8_t>(packet->BitStreamClass::Read_Bits(8));
    const auto color=static_cast<std::int32_t>(static_cast<std::int8_t>(packet->BitStreamClass::Read_Bits(8)));
    const auto faction=static_cast<std::int32_t>(static_cast<std::int8_t>(packet->BitStreamClass::Read_Bits(8)));
    const auto team=static_cast<std::int32_t>(static_cast<std::int8_t>(packet->BitStreamClass::Read_Bits(8)));
    const auto internet=static_cast<std::uint8_t>(packet->BitStreamClass::Read_Bits(1)&1);
    const auto slot=static_cast<std::int32_t>(static_cast<std::int8_t>(packet->BitStreamClass::Read_Bits(8)));
    const auto flag=static_cast<std::uint8_t>(packet->BitStreamClass::Read_Bits(1)&1);
    WString_XI name,password,display,clan,clanTag;
    Empty_Wide_XI(&name);Empty_Wide_XI(&password);Empty_Wide_XI(&clan);Empty_Wide_XI(&display);Empty_Wide_XI(&clanTag);
    Read_Wide_XI(packet,&name);Read_Wide_XI(packet,&password);Read_Wide_XI(packet,&display);Read_Wide_XI(packet,&clan);
    const auto flag1b0=static_cast<std::uint8_t>(packet->BitStreamClass::Read_Bits(1)&1);
    Read_Wide_XI(packet,&clanTag);
    const auto value160=packet->BitStreamClass::Read_Bits(32);
    const auto pairCount=packet->BitStreamClass::Read_Bits(32);
    auto pairs=Empty_Pairs_XI();
    Read_Pairs_XI(packet,&pairs,pairCount,true);
    const float x=leaf::Read_Quantized_Field(packet,1);
    const float y=leaf::Read_Quantized_Field(packet,2);
    const auto value108=packet->BitStreamClass::Read_Bits(32);
    const auto value10c=packet->BitStreamClass::Read_Bits(32);
    const auto value110=packet->BitStreamClass::Read_Bits(32);
    const auto ready=static_cast<std::uint8_t>(packet->BitStreamClass::Read_Bits(1)&1);
    bool added=false;
    Player_XI* player=nullptr;
    if(!internet) player=Find_Player_XI(self,source);
    bool proceed=true;
    if(self->Restricted && self->Mode==1) {
        if(!player || Equal_Wide_XI(&player->Password,&self->Password)) proceed=false;
        else player->Existing=1;
    } else if(player) player->Existing=1;
    else {
        void* memory=game_stl::Game_New(0x1d8);
        if(memory) player=static_cast<Player_XI*>(leaf::Construct_Internet_Player_UB(memory));
        leaf::Copy_Word_RW(&player->Address,source);leaf::Copy_Word_RW(&player->Alternate,source);
        player->Existing=0;added=true;
        if(::net::Primary_Endpoint_Is_Local(source)) player->Local=1;
        else { player->Local=0;Remember_Address_XI(self,source); }
    }
    if(proceed && (static_cast<U32_XI>(player->State)==state ||
        !leaf::Handle_Player_Transition_UZ(self,player,static_cast<std::int32_t>(state),&password,&display))) {
        player->State=static_cast<std::int32_t>(state);
        Assign_Wide_XI(&player->Password,&password);Assign_Wide_XI(&player->Display,&display);
        player->FlagBC=flag;
        bool changed=false;
        if(!added) changed=!Same_Wide_Inline_XI(&player->Name,&name) || player->Color!=color || player->Faction!=faction || player->Team!=team;
        Assign_Wide_XI(&player->Name,&name);player->Color=color;player->Faction=faction;player->Team=team;
        player->Internet=internet;player->Slot=slot;
        Assign_Wide_XI(&player->Clan,&clan);Assign_Wide_XI(&player->ClanTag,&clanTag);
        player->Value108=value108;player->Value10c=value10c;player->Value110=value110;
        player->Ready=ready;player->Flag1b0=flag1b0;player->Value160=value160;
        leaf::Assign_Pair_Vector_PJ(&player->Locations,&pairs);player->Position={x,y};player->Host=player->State==1;
        // signature from call site 140337880: RCX=player, other registers volatile after 14002c5f0.
        if(changed && self->Changed) self->Changed(player);
        player->LastSeen=Time_XI()-engine::timing::Clock_Origin();
        auto newColor=leaf::Fix_Player_Color_Clash_WD(self,static_cast<U32_XI>(player->Color),player,-1);
        if(newColor!=static_cast<U32_XI>(player->Color)) {player->Color=static_cast<std::int32_t>(newColor);leaf::Send_Key_Packet_UC(self,player);}
        if(!self->KeepFaction || self->FactionMode==1) {
            auto newFaction=leaf::Fix_Faction_Mismatch_WF(self,player->Faction,player,-1);
            if(newFaction!=static_cast<U32_XI>(player->Faction)) {player->Faction=static_cast<std::int32_t>(newFaction);leaf::Send_Record_Packet_TX(self,player);}
        }
        if(self->Mode==1 && Equal_Wide_XI(&player->Password,&self->Password) && player->Slot<1 && !player->Host) {
            player->Pending=0;leaf::Update_Lobby_Player_Result_WN(self,player);
            if(player->Slot==-1) leaf::Send_Record_Selected_TY(self,player);
        }
        Send_Probe_XI(self,player);
        if(added) Add_Player_XI(self,player);
    }
    Free_Pairs_XI(&pairs);
    game_stl::Tidy(&clanTag);game_stl::Tidy(&display);game_stl::Tidy(&clan);game_stl::Tidy(&password);game_stl::Tidy(&name);
}
// Inline comparison is used here: the original makes no string-comparison call.
bool Same_Wide_Inline_XI(const WString_XI* a,const WString_XI* b) {
    if(a->Size!=b->Size) return false;
    auto* p=a->c_str();auto* q=b->c_str();
    for(std::uint64_t i=0;i<a->Size;++i) if(p[i]!=q[i]) return false;
    return true;
}
void Process_Settings_XI(Broadcaster_XI* self,BitStreamClass* packet,Endpoint_XI* source) {
    auto* player=Find_Player_XI(self,source);
    if(!player) return;
    player->LastSeen=Time_XI()-engine::timing::Clock_Origin();
    if(player->State!=1 || self->Mode!=2 || !Equal_Wide_XI(&player->Password,&self->Password)) return;
    WString_XI name,description;Empty_Wide_XI(&name);Empty_Wide_XI(&description);
    Read_Wide_XI(packet,&name);
    const auto flag=static_cast<std::uint8_t>(packet->BitStreamClass::Read_Bits(1)&1);
    Read_Wide_XI(packet,&description);
    const auto value=packet->BitStreamClass::Read_Bits(32);
    const auto count=packet->BitStreamClass::Read_Bits(32);
    auto pairs=Empty_Pairs_XI();Read_Pairs_XI(packet,&pairs,count,false);
    const float x=leaf::Read_Quantized_Field(packet,1),y=leaf::Read_Quantized_Field(packet,2);
    bool changed=false;
    if(!Same_Wide_Inline_XI(&name,&self->LobbyName) || flag!=self->LobbyFlag ||
       !Same_Wide_Inline_XI(&description,&self->LobbyDescription) || value!=self->LobbyValue) {
        Assign_Wide_XI(&self->LobbyName,&name);Assign_Wide_XI(&self->LobbyDescription,&description);
        self->LobbyValue=value;self->LobbyFlag=flag;
        leaf::Assign_Pair_Vector_PJ(&self->Locations,&pairs);self->Position={x,y};changed=true;
    }
    for(auto& field:self->Settings.Values) field=packet->BitStreamClass::Read_Bits(32);
    self->Settings.Value=leaf::Read_Quantized_Field(packet,0);
    for(U32_XI bit=0;bit<5;++bit) {
        const auto valueBit=packet->BitStreamClass::Read_Bits(1);
        self->Settings.Flags=static_cast<std::uint8_t>(self->Settings.Flags&~(1u<<bit));
        self->Settings.Flags=static_cast<std::uint8_t>(self->Settings.Flags|((valueBit&1)<<bit));
    }
    self->Settings.Flags=static_cast<std::uint8_t>(packet->BitStreamClass::Read_Bits(8));
    // signature from call site 140338afd: RCX=&Settings, EDX=zero-extended changed byte.
    if(self->SettingsChanged) self->SettingsChanged(&self->Settings,changed?1u:0u);
    Free_Pairs_XI(&pairs);game_stl::Tidy(&description);game_stl::Tidy(&name);
}
} // namespace

namespace {
void Process_Player_Update_XI(Broadcaster_XI* self,BitStreamClass* packet,Endpoint_XI* source) {
    auto* sender=Find_Player_XI(self,source);if(!sender) return;
    auto* local=Local_Player_XI(self);if(!local) return;
    if(!Equal_Wide_XI(&local->Password,&sender->Password) || !self->Updated) return;
    game_stl::String text;text.Pointer=nullptr;text.Size=0;text.Capacity=15;
    const auto count=static_cast<std::uint8_t>(packet->BitStreamClass::Read_Bits(8));
    packet->BitStreamClass::Read_String(*reinterpret_cast<std::string*>(&text));
    std::uintptr_t callbackRdx=0,callbackR8=0,callbackR9=0;
    if(text.Size && count) {
        // rbp+0x50..rsp+0x950 is the original 0x800-byte character scratch area.
        char buffer[0x800];
        for(U32_XI i=0;i<count;++i) {
            U32_XI slot=0,color=0,faction=0,team=0;
            const auto fields=foundation::scanning::Narrow(
                text.c_str(),reimpl::at<const char>(0x14085e918),&slot,&color,&faction,&team,buffer);
            callbackRdx=callbackR8=callbackR9=0;
            if(fields==5) {
                std::uint64_t length=0;while(buffer[length]) ++length;
                leaf::Assign_String_TA(&text,buffer,length);
            }
            if(fields>=4 && slot!=15) {
                std::uint64_t index=0;
                for(std::int32_t n=0;n<self->LanPlayers.Count;++n,++index) {
                    auto* player=self->LanPlayers.Data+index;
                    callbackR8=reinterpret_cast<std::uintptr_t>(player);
                    bool samePassword=false;
                    if(player->State==2) {
                        const auto* localText=local->Password.c_str();
                        const auto* playerText=player->Password.c_str();
                        callbackR9=reinterpret_cast<std::uintptr_t>(playerText);
                        callbackRdx=player->Password.Size;
                        if(callbackRdx==local->Password.Size) {
                            samePassword=true;
                            if(callbackRdx) {
                                callbackR9-=reinterpret_cast<std::uintptr_t>(localText);
                                for(std::uint64_t character=0;callbackRdx;++character,--callbackRdx)
                                    if(localText[character]!=playerText[character]) {samePassword=false;break;}
                            }
                        }
                    }
                    if(samePassword && static_cast<U32_XI>(player->Slot)==slot) {
                        Debug_Printf("Updating player info for %ls. Old color = %d, new color = %d, old faction = %d, new faction = %d, old team = %d, new team = %d\012",player->Name.c_str(),player->Color,color,player->Faction,faction,player->Team,team);
                        // Re-read the vector after Debug_Printf, as the original does.
                        self->LanPlayers.Data[index].Color=static_cast<std::int32_t>(color);
                        self->LanPlayers.Data[index].Faction=static_cast<std::int32_t>(faction);
                        self->LanPlayers.Data[index].Team=static_cast<std::int32_t>(team);
                        auto* gamePlayer=reimpl::original<GamePlayer_XI*(*)(void*,std::int32_t)>(0x140294c10)(::players::Primary_Field<void>(),static_cast<std::int32_t>(index));
                        if(gamePlayer) {
                            reimpl::original<void*(*)(void*,std::int32_t)>(0x140288850)(gamePlayer,static_cast<std::int32_t>(faction));
                            gamePlayer->Color=color;gamePlayer->Team=team;
                        }
                        callbackRdx=callbackR8=callbackR9=0;
                    }
                }
            }
        }
    }
    // signature from call site 1403382f5: RCX=saved sender; RDX/R8/R9
    // preserve the final inline comparison's remaining length, player and
    // string difference. A helper call invalidates them (pass zero then).
    self->Updated(sender,callbackRdx,callbackR8,callbackR9);game_stl::Tidy(&text);
}
void Process_Internet_List_XI(Broadcaster_XI* self,BitStreamClass* packet) {
    WString_XI password;Empty_Wide_XI(&password);Read_Wide_XI(packet,&password);
    if(self->Mode==2 && Same_Wide_Inline_XI(&self->Password,&password)) {
        const auto count=packet->BitStreamClass::Read_Bits(32);
        reimpl::original<void(*)(void*)>(0x14002cc20)(&self->InternetPlayers);
        if(static_cast<std::int32_t>(count)>0) for(U32_XI n=0;n<count;++n) {
            Player_XI player;leaf::Construct_Internet_Player_UB(&player);player.Internet=1;
            player.Unknown9c=static_cast<std::int32_t>(packet->BitStreamClass::Read_Bits(32));
            player.Color=static_cast<std::int8_t>(packet->BitStreamClass::Read_Bits(8));
            player.Faction=static_cast<std::int8_t>(packet->BitStreamClass::Read_Bits(8));
            player.Team=static_cast<std::int8_t>(packet->BitStreamClass::Read_Bits(8));
            player.Slot=static_cast<std::int8_t>(packet->BitStreamClass::Read_Bits(8));
            player.Value158=static_cast<U32_XI>(static_cast<std::int32_t>(static_cast<std::int8_t>(packet->BitStreamClass::Read_Bits(8))));
            player.State=2;Assign_Wide_XI(&player.Password,&password);player.FlagBC=0;player.Host=0;player.Ready=1;
            wchar_t name[12];leaf::Format_Wide_Counted_IY(name,8,L"P%d",player.Unknown9c);
            std::uint64_t length=0;while(name[length]) ++length;
            leaf::Assign_Wide_Text_TC(&player.Name,name,length);
            const auto capacity=static_cast<std::int32_t>(self->InternetPlayers.Capacity<<1)>>1;
            if(self->InternetPlayers.Count>=capacity) {
                const auto extra=capacity/10<10?10:capacity/10;
                leaf::Resize_Internet_Players_UP(&self->InternetPlayers,static_cast<U32_XI>(capacity)+static_cast<U32_XI>(extra),0,1);
            }
            const auto index=self->InternetPlayers.Count;
            self->InternetPlayers.Count=static_cast<std::int32_t>(static_cast<U32_XI>(index)+1);
            leaf::Assign_Configuration_TR(self->InternetPlayers.Data+index,&player);
            leaf::Destroy_Internet_Player_KO(&player);
        }
    }
    game_stl::Tidy(&password);
}
void Refresh_Local_XI(Broadcaster_XI* self,Player_XI* player) {
    if(player==Local_Player_XI(self)) leaf::Copy_Local_Profile_UB(self);
}
} // namespace

namespace leaf {
// Caller 140339d24 ignores RAX; every exit of this dispatcher is void.
void Broadcaster_Process_Packet_XI(void* object,void* packetObject) {
    auto* self=static_cast<Broadcaster_XI*>(object);
    auto* packet=static_cast<BitStreamClass*>(packetObject);
    auto* source=&static_cast<Packet_XI*>(packetObject)->Address;
    if(Is_Duplicate_Packet_SH(self,packet)) return;
    auto* connection=net::Primary_Handler_As<Connection_XI>();
    if(!net::Consume_Packet_Filter(net::Packet_Filter(net::PacketFilterId::Kind4),packet)) return;
    if(packet->BitStreamClass::Read_Bits(32)!=self->Protocol) return;
    const auto type=static_cast<std::uint8_t>(packet->BitStreamClass::Read_Bits(8));
    if(source->Address==0x7f000001 && connection && connection->Port==source->Port) return;
    // 140336e45: checked image-relative jump table at 140338e3c, entries 1..17.
    switch(type) {
    case 1: Process_Announcement_XI(self,packet,source);return;
    case 2: Process_Settings_XI(self,packet,source);return;
    case 3: {
        WString_XI text;Empty_Wide_XI(&text);Read_Wide_XI(packet,&text);
        auto* player=Find_Player_XI(self,source);
        if(player) player->LastSeen=Time_XI()-engine::timing::Clock_Origin();
        // signature from call site 140337fc9: RCX=player, RDX=&text.
        if(self->Text) self->Text(player,&text);
        game_stl::Tidy(&text);return;
    }
    case 4: {auto* player=Find_Player_XI(self,source);if(player) Remove_LAN_Player_UQ(self,player);return;}
    case 5: {
        auto* player=Find_Player_XI(self,source);if(!player) return;
        player->State=2;player->Ready=0;Read_Wide_XI(packet,&player->Password);
        // signature from call site 14033842e: RCX=player only.
        if(self->Joined) self->Joined(player);
        if(player==Local_Player_XI(self)) {Copy_Local_Profile_UB(self);return;}
        auto* local=Local_Player_XI(self);
        if(!local || local->State!=1 || !Equal_Wide_XI(&local->Password,&player->Password)) return;
        Fix_Color_Faction_XI(self,player);player->Slot=-1;player->Pending=0;Update_Lobby_Player_Result_WN(self,player);
        if(player->Slot==-1) Send_Record_Selected_TY(self,player);return;
    }
    case 6: {
        auto* player=Find_Player_XI(self,source);if(!player) return;
        if(player->State==1) {
            Mutex_XI* lock;Acquire_XI(&lock,&self->Mutex);
            for(std::int32_t i=0;i<self->LanPlayers.Count;++i) {
                auto* member=self->LanPlayers.Data+i;
                if(member->State==2 && Equal_Wide_XI(&member->Password,&player->Password)) {
                    member->State=0;
                    // signature from call site 140338c7a: RCX=vector element;
                    // RDX is the callback address scratch, not an argument.
                    if(self->Left) self->Left(self->LanPlayers.Data+i);
                }
            }
            Release_XI(&lock);
        }
        player->State=0;Read_Wide_XI(packet,&player->Password);
        // signature from call site 140338cbf: RCX=player only.
        if(self->Left) self->Left(player);
        if(player==Local_Player_XI(self)) {player->Slot=-1;Copy_Local_Profile_UB(self);}return;
    }
    case 7: {
        auto* player=Find_Player_XI(self,source);if(!player) return;
        player->State=1;player->Slot=0;player->Value108=packet->BitStreamClass::Read_Bits(32);
        Read_Wide_XI(packet,&player->Password);Read_Wide_XI(packet,&player->Display);
        player->Value10c=packet->BitStreamClass::Read_Bits(32);player->Value110=packet->BitStreamClass::Read_Bits(32);player->Ready=1;
        // signature from call site 1403383c9: RCX=player only.
        if(self->HostChanged) self->HostChanged(player);
        if(player==Local_Player_XI(self)) Copy_Local_Profile_UB(self);else player->Value114=-1;return;
    }
    case 8: case 10: case 16: case 17: {
        const auto id=packet->BitStreamClass::Read_Bits(32);
        auto value=packet->BitStreamClass::Read_Bits(type==10?32:8);
        auto* player=static_cast<Player_XI*>(Find_Broadcaster_Player_TD(self,static_cast<std::int32_t>(id)));if(!player) return;
        if(type!=10) value&=0xff;
        if(type==8) player->Color=static_cast<std::int32_t>(value);
        else if(type==10) player->Slot=static_cast<std::int32_t>(value);
        else if(type==16) player->Faction=static_cast<std::int32_t>(value);
        else player->Team=static_cast<std::int32_t>(value);
        Refresh_Local_XI(self,player);return;
    }
    case 9: Process_Player_Update_XI(self,packet,source);return;
    case 11: Process_Internet_List_XI(self,packet);return;
    case 12: {
        const auto hash=packet->BitStreamClass::Read_Bits(32);
        auto* sender=Find_Player_XI(self,source);if(!sender || sender->State!=1) return;
        Mutex_XI* lock;Acquire_XI(&lock,&self->Mutex);
        auto* local=Local_Player_XI(self);
        if(local && Hash_Six_Byte_Key_RY(&local->Address)==hash && local->State==2 && local->Password.Size) {
            // signature from call site 140338d69: RCX=local player only.
            if(self->Disconnected) self->Disconnected(local);
            Clear_Player_Name_UU(self);
        }
        Release_XI(&lock);return;
    }
    case 13: case 14: {
        WString_XI text;Empty_Wide_XI(&text);
        if(Read_Wide_XI(packet,&text)) {
            auto* player=Find_Player_XI(self,source);
            // signature from call site 140338555: RCX=player, EDX=type,
            // R8=&text, R9 is the callback target scratch.
            if(player && self->Message) self->Message(player,type,&text);
        }
        game_stl::Tidy(&text);return;
    }
    case 15: {
        const auto id=packet->BitStreamClass::Read_Bits(32);
        const auto ready=packet->BitStreamClass::Read_Bits(1)&1;
        auto* player=static_cast<Player_XI*>(Find_Broadcaster_Player_TD(self,static_cast<std::int32_t>(id)));if(!player) return;
        player->Ready=static_cast<std::uint8_t>(ready);Refresh_Local_XI(self,player);return;
    }
    default:return;
    }
}
REIMPL_REPLACE(0x140336d50,leaf::Broadcaster_Process_Packet_XI);
} // namespace leaf
