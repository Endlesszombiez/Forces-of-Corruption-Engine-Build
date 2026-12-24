#include "game/ui/video_options.hpp"
#include "game/maps/catalog.hpp"
#include "game/io/file_class.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/modes/manager.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/render/global_colors.hpp"
// Original names unknown. Layouts follow the assigned disassembly.
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_lh/leaf_api_lh.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/static_templates.hpp"
#include "game/chunk/chunk_writer.hpp"
#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_gz/leaf_api_gz.hpp"
#include "game/leaf/leaf_ku/leaf_api_ku.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_f/leaf_f.hpp"
#include "game/leaf/leaf_kl/leaf_api_kl.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_ki/leaf_api_ki.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_cw/leaf_api_cw.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/foundation/identity_map.hpp"
#include <intrin.h>
#include <immintrin.h>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>
namespace {
struct Record24 { std::uint64_t Values[3]; };
struct Record16 { std::uint64_t Values[2]; };
static_assert(sizeof(Record24)==0x18);
static_assert(sizeof(Record16)==0x10);
struct OwnedRecords { std::uint64_t Unknown; game_stl::Vector<Record16> Records; };
static_assert(offsetof(OwnedRecords, Records)==8);
static_assert(sizeof(OwnedRecords)==0x20);
struct CleanupOwner {
    std::uint64_t Unknown00;
    game_stl::List Nodes;
    game_stl::Vector<void*> Buckets;
    std::uint8_t Unknown30[0x10];
    game_stl::Vector<OwnedRecords*> Owned;
    game_stl::Vector<Record24> Records58;
    std::uint64_t Unknown70;
    game_stl::Vector<void*> Pointers78;
    std::uint64_t Unknown90;
    game_stl::Vector<Record24> Records98;
    std::uint64_t UnknownB0;
    game_stl::Vector<std::uint32_t> DwordsB8, DwordsD0;
    std::uint64_t UnknownE8;
    game_stl::Vector<std::uint32_t> DwordsF0;
};
static_assert(offsetof(CleanupOwner, Nodes)==8);
static_assert(offsetof(CleanupOwner, Buckets)==0x18);
static_assert(offsetof(CleanupOwner, Owned)==0x40);
static_assert(offsetof(CleanupOwner, Records58)==0x58);
static_assert(offsetof(CleanupOwner, Pointers78)==0x78);
static_assert(offsetof(CleanupOwner, Records98)==0x98);
static_assert(offsetof(CleanupOwner, DwordsB8)==0xb8);
static_assert(offsetof(CleanupOwner, DwordsD0)==0xd0);
static_assert(offsetof(CleanupOwner, DwordsF0)==0xf0);
template<class T> void Free_If_Present(game_stl::Vector<T>* v) {
    if(v->First) game_stl::Free_Storage(v);
}
// Field assignment deliberately skips the alignment padding at +0x14.
struct CopyRecord64 {
    std::uint64_t Object;
    std::uint32_t Value08, Value0C, Value10, Padding14;
    std::uint64_t Link18;
    std::uint32_t Value20, Value24, Value28, Value2C;
    std::uint64_t Link30, Link38;
};
static_assert(sizeof(CopyRecord64)==0x40);
static_assert(offsetof(CopyRecord64, Object)==0);
static_assert(offsetof(CopyRecord64, Value08)==8);
static_assert(offsetof(CopyRecord64, Value0C)==0xc);
static_assert(offsetof(CopyRecord64, Value10)==0x10);
static_assert(offsetof(CopyRecord64, Link18)==0x18);
static_assert(offsetof(CopyRecord64, Value20)==0x20);
static_assert(offsetof(CopyRecord64, Value24)==0x24);
static_assert(offsetof(CopyRecord64, Value28)==0x28);
static_assert(offsetof(CopyRecord64, Value2C)==0x2c);
static_assert(offsetof(CopyRecord64, Link30)==0x30);
static_assert(offsetof(CopyRecord64, Link38)==0x38);
struct CopyOwner { std::uint64_t Unknown; CopyRecord64* Data; std::uint32_t Count, Flags; };
static_assert(offsetof(CopyOwner, Data)==8);
static_assert(offsetof(CopyOwner, Flags)==0x14);
void Assign_Record(CopyRecord64& d,const CopyRecord64& s) {
    d.Object=s.Object; d.Value08=s.Value08; d.Value0C=s.Value0C; d.Value10=s.Value10;
    d.Link18=s.Link18; d.Value20=s.Value20; d.Value24=s.Value24;
    d.Value28=s.Value28; d.Value2C=s.Value2C; d.Link30=s.Link30; d.Link38=s.Link38;
}
using IntTriple=engine::ui::Video_Resolution;
static_assert(sizeof(IntTriple)==12);
static_assert(offsetof(IntTriple,Width)==0);
static_assert(offsetof(IntTriple,Height)==4);
static_assert(offsetof(IntTriple,Refresh)==8);
float Wrapped_Distance(std::int32_t a,std::int32_t b) {
    return std::fabs(static_cast<float>(static_cast<std::int32_t>(static_cast<std::uint32_t>(a)-static_cast<std::uint32_t>(b))));
}
}
namespace leaf {
void Destroy_Container_Owner_LH(void* self) {
    auto* o=static_cast<CleanupOwner*>(self);
    Free_If_Present(&o->DwordsF0); Free_If_Present(&o->DwordsD0);
    Free_If_Present(&o->DwordsB8); Free_If_Present(&o->Records98);
    Free_If_Present(&o->Pointers78); Free_If_Present(&o->Records58);
    std::uint32_t i=0;
    if(o->Owned.size()!=0) do {
        auto* item=o->Owned.First[i];
        if(item) { Free_If_Present(&item->Records); game_stl::Game_Delete(item,0x20); }
        ++i;
    } while(static_cast<std::uint64_t>(i)<o->Owned.size());
    o->Owned.Last=o->Owned.First;
    Free_If_Present(&o->Owned);
    // Original frees this array using its used length, even when null.
    game_stl::Deallocate_Bytes(o->Buckets.First,o->Buckets.size()*8);
    o->Buckets.First=nullptr; o->Buckets.Last=nullptr; o->Buckets.End=nullptr;
    o->Nodes.Head->Prev->Next=nullptr;
    auto* node=o->Nodes.Head->Next;
    while(node) { auto* next=node->Next; game_stl::Game_Delete(node,0x20); node=next; }
    game_stl::Game_Delete(o->Nodes.Head,0x20);
}
REIMPL_REPLACE(0x140046760,leaf::Destroy_Container_Owner_LH);
void Copy_Records64_LH(void* self,std::int32_t destination,std::int32_t source,std::int32_t count) {
    auto* o=static_cast<CopyOwner*>(self);
    if(count==0) return;
    if(o->Flags & 0x80000000u) {
        std::memmove(o->Data+destination,o->Data+source,static_cast<std::size_t>(static_cast<std::int64_t>(count)*64));
        return;
    }
    if(source<destination) {
        for(std::int64_t i=count;i>0;--i) Assign_Record(o->Data[static_cast<std::int64_t>(destination)+i-1],o->Data[static_cast<std::int64_t>(source)+i-1]);
    } else {
        for(std::int64_t i=0;i<count;++i) Assign_Record(o->Data[static_cast<std::int64_t>(destination)+i],o->Data[static_cast<std::int64_t>(source)+i]);
    }
}
REIMPL_REPLACE(0x14004a6c0,leaf::Copy_Records64_LH);
std::uint32_t Closest_Int_Triple_LH(std::int32_t x,std::int32_t y,std::int32_t z) {
    const auto count=engine::ui::Video_Options().Resolution_Count;
    const auto* data=engine::ui::Video_Options().Resolutions;
    float best=1.0e18f; // .rdata 140800804
    std::uint32_t result=0;
    for(std::int32_t i=0;i<count;++i) {
        const float distance=(Wrapped_Distance(data[i].Width,x)+Wrapped_Distance(data[i].Height,y))+Wrapped_Distance(data[i].Refresh,z);
        if(best>distance) { best=distance; result=static_cast<std::uint32_t>(i); }
    }
    return result;
}
REIMPL_REPLACE(0x140127e00,leaf::Closest_Int_Triple_LH);
}

namespace {
// Serialized records: exact 0xb0 stride and field order at 140133550.
struct SavedRecord {
    std::uint64_t Unknown00;
    game_stl::String Name;
    std::uint32_t Position[3], Rotation[3];
    std::uint32_t Value40,Value44,Value48,Value4C;
    std::uint8_t Unknown50[0x30];
    std::uint8_t Flag80,Flag81,Flag82,Unknown83;
    std::uint32_t Value84;
    std::uint8_t Unknown88[8];
    game_stl::String OtherName;
};
static_assert(sizeof(SavedRecord)==0xb0);
static_assert(offsetof(SavedRecord,Name)==8);
static_assert(offsetof(SavedRecord,Position)==0x28);
static_assert(offsetof(SavedRecord,Rotation)==0x34);
static_assert(offsetof(SavedRecord,Value40)==0x40);
static_assert(offsetof(SavedRecord,Value44)==0x44);
static_assert(offsetof(SavedRecord,Value48)==0x48);
static_assert(offsetof(SavedRecord,Value4C)==0x4c);
static_assert(offsetof(SavedRecord,Flag80)==0x80);
static_assert(offsetof(SavedRecord,Flag81)==0x81);
static_assert(offsetof(SavedRecord,Flag82)==0x82);
static_assert(offsetof(SavedRecord,Value84)==0x84);
static_assert(offsetof(SavedRecord,OtherName)==0x90);
struct SavedOwner { std::uint8_t Unknown[0xc8]; SavedRecord* Records; };
static_assert(offsetof(SavedOwner,Records)==0xc8);
struct FilterEvent { std::int32_t Kind; std::uint32_t Unknown04; game_stl::String Name; std::uint32_t Unknown28; std::int32_t Value; };
static_assert(offsetof(FilterEvent,Kind)==0);
static_assert(offsetof(FilterEvent,Name)==8);
static_assert(offsetof(FilterEvent,Value)==0x2c);
void Close_Filter() {
    if(*reimpl::at<std::uint8_t>(0x140a61f9c)) {
        leaf::Disable_Entry_By_Id_BP(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a11880),1);
        *reimpl::at<std::int32_t>(0x140a11880)=-1;
        *reimpl::at<std::uint8_t>(0x140a61f9c)=0;
    }
}
bool Matches_Name(const game_stl::String& s,std::uintptr_t va,std::uint64_t length) {
    return s.Size==length && std::memcmp(s.c_str(),reimpl::at<const char>(va),static_cast<std::size_t>(length))==0;
}
struct ModeEvent {
    std::int32_t Kind,Player;
    std::uint64_t Code;
    std::uint32_t Value;
    std::uint16_t Flags;
    std::uint8_t Padding16[2];
    game_stl::Vector<game_stl::String> Text;
};
static_assert(offsetof(ModeEvent,Kind)==0);
static_assert(offsetof(ModeEvent,Player)==4);
static_assert(offsetof(ModeEvent,Code)==8);
static_assert(offsetof(ModeEvent,Value)==0x10);
static_assert(offsetof(ModeEvent,Flags)==0x14);
static_assert(offsetof(ModeEvent,Text)==0x18);
static_assert(sizeof(ModeEvent)==0x30);
struct PlayerId { std::uint8_t Unknown[0x4c]; std::int32_t Id; };
static_assert(offsetof(PlayerId,Id)==0x4c);
}
namespace leaf {
bool Write_Object_Records_LH(void* self,void* writer,std::int32_t count) {
    auto* o=static_cast<SavedOwner*>(self);
    auto* w=static_cast<ChunkWriterClass*>(writer);
    bool result=w->Begin_Chunk(2);
    for(std::int32_t i=0;i<count;++i) {
        result=w->Begin_Chunk(3)&result;
        auto* r=o->Records+i;
        auto scalar=[&](std::uint8_t id,const void* value,std::int32_t bytes) {
            result=w->Begin_Micro_Chunk(id)&result;
            result=w->Write(value,bytes,nullptr)&result;
            result=w->End_Micro_Chunk()&result;
        };
        scalar(6,&r->Value40,4); scalar(0xd,&r->Flag80,1);
        scalar(7,&r->Value44,4); scalar(8,&r->Value48,4); scalar(9,&r->Value4C,4);
        result=w->Begin_Micro_Chunk(10)&result;
        for(int j=0;j<3;++j) result=w->Write(&r->Position[j],4,nullptr)&result;
        result=w->End_Micro_Chunk()&result;
        result=w->Begin_Micro_Chunk(11)&result;
        for(int j=0;j<3;++j) result=w->Write(&r->Rotation[j],4,nullptr)&result;
        result=w->End_Micro_Chunk()&result;
        result=w->Begin_Micro_Chunk(12)&result;
        result=w->Write_String(r->Name.c_str(),nullptr)&result;
        result=w->End_Micro_Chunk()&result;
        result=w->Begin_Micro_Chunk(19)&result;
        result=w->Write_String(r->OtherName.c_str(),nullptr)&result;
        result=w->End_Micro_Chunk()&result;
        scalar(18,&r->Flag81,1); scalar(35,&r->Flag82,1); scalar(20,&r->Value84,4);
        result=w->End_Chunk()&result;
    }
    return w->End_Chunk()&result;
}
REIMPL_REPLACE(0x140133550,leaf::Write_Object_Records_LH);
// Callback registered at 1400c3d75.
void Handle_Server_Filter_LH(void* event) {
    const auto tls=*reimpl::at<std::uint32_t>(0x140b3b9a0);
    auto** blocks=reinterpret_cast<std::uint8_t**>(__readgsqword(0x58));
    struct EpochBlock { std::uint8_t Unknown[0xd4]; std::int32_t Epoch; };
    static_assert(offsetof(EpochBlock,Epoch)==0xd4);
    auto* guard=reimpl::at<std::int32_t>(0x140a61fb0);
    if(*guard>reinterpret_cast<EpochBlock*>(blocks[tls])->Epoch) {
        reimpl::call<void>(0x14076a054,guard);
        if(*guard==-1) {
            reimpl::call<std::int32_t>(0x140769ee4,reimpl::at<void>(0x1407e9410));
            reimpl::call<void>(0x140769ff4,guard);
        }
    }
    auto* e=static_cast<FilterEvent*>(event);
    if(e->Kind==0) { Close_Filter(); return; }
    if(e->Kind==7) {
        if(Matches_Name(e->Name,0x1408156e8,26)) *reimpl::at<std::int32_t>(0x140a61fa0)=e->Value;
        if(Matches_Name(e->Name,0x140815728,28)) *reimpl::at<std::int32_t>(0x140a11884)=e->Value;
        if(Matches_Name(e->Name,0x140815748,28)) *reimpl::at<std::int32_t>(0x140a11888)=e->Value;
        if(Matches_Name(e->Name,0x140815788,25)) *reimpl::at<std::int32_t>(0x140a61fa4)=e->Value;
        return;
    }
    if(e->Kind!=1) return;
    if((e->Name.Size==17 && std::memcmp(e->Name.c_str(),"IDC_CANCEL_BUTTON",17)==0) || Matches_Name(e->Name,0x1407ffb28,23)) Close_Filter();
    if(e->Name.Size==17 && std::memcmp(e->Name.c_str(),"IDC_BUTTON_ACCEPT",17)==0) {
        *reimpl::at<std::int32_t>(0x140a61fa8)=*reimpl::at<std::int32_t>(0x140a61fa0);
        *reimpl::at<std::int32_t>(0x140a1188c)=*reimpl::at<std::int32_t>(0x140a11884);
        *reimpl::at<std::int32_t>(0x140a11890)=*reimpl::at<std::int32_t>(0x140a11888);
        *reimpl::at<std::int32_t>(0x140a61fac)=*reimpl::at<std::int32_t>(0x140a61fa4);
        Close_Filter();
    }
    if(Matches_Name(e->Name,0x140805f60,19)) {
        *reimpl::at<std::int32_t>(0x140a11884)=2;
        *reimpl::at<std::int32_t>(0x140a11888)=9;
        *reimpl::at<std::int32_t>(0x140a61fa0)=0;
        *reimpl::at<std::int32_t>(0x140a61fa4)=0;
        Update_Server_Filter_Controls_KU();
    }
}
REIMPL_REPLACE(0x1400c47a0,leaf::Handle_Server_Filter_LH);
void Post_Player_Mode_Events_LH() {
    auto count=[] { auto* v=::players::Primary_Field<game_stl::Vector<void*>>(); return static_cast<std::int32_t>(v->size()); };
    for(std::int32_t i=0;i<count();++i) {
        auto* player=static_cast<PlayerId*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),i));
        const auto mode=*engine::modes::Manager_Field<std::int32_t,0xd0>();
        if(mode>=18 && mode<=22) {
            ModeEvent e;
            e.Kind=mode; e.Player=player->Id; e.Code=0xd2; e.Value=0; e.Flags=0;
            e.Text={nullptr,nullptr,nullptr};
            Append_Through_Holder_LH(engine::modes::Manager_Field<void,0x0>(),reinterpret_cast<std::uintptr_t>(&e));
            if(e.Text.First) {
                for(auto* s=e.Text.First;s!=e.Text.Last;++s) game_stl::Tidy(s);
                game_stl::Deallocate_Bytes(e.Text.First,e.Text.capacity()*0x20);
            }
        }
    }
}
REIMPL_REPLACE(0x1400cac70,leaf::Post_Player_Mode_Events_LH);
void Refresh_Story_Text_LH() {
    auto* texts=*reimpl::at<game_stl::Vector<game_stl::WString>*>(0x140a622f8);
    if(!texts || texts->size()==0) return;
    std::uint32_t i=0;
    do {
        game_stl::Vector<game_stl::WString> lines{nullptr,nullptr,nullptr};
        game_stl::String name;
        auto make_name=[&] { std::memcpy(name.Buffer,"IDC_STORY_TEXT",14); name.Buffer[14]=0; name.Size=14; name.Capacity=15; };
        make_name();
        Wrap_Gadget_Text_By_Name_BS(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a121f0),reinterpret_cast<std::string*>(&name),reinterpret_cast<std::wstring*>(texts->First+i),reinterpret_cast<std::vector<std::wstring>*>(&lines));
        game_stl::Tidy(&name);
        if(lines.size()!=0) {
            for(auto* line=lines.First;line!=lines.Last;++line) {
                const auto id=*reimpl::at<std::uint32_t>(0x140a62308);
                *reimpl::at<std::uint32_t>(0x140a62308)=id+1;
                make_name();
                Dispatch_Named_Dialog_Entry_Thunk(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a121f0),reinterpret_cast<std::string*>(&name),line,id,engine::graphics::Global_Color_Data(engine::graphics::Global_Color::Tutorial_Text),engine::graphics::Global_Color_Data(engine::graphics::Global_Color::Tutorial_Text),0,0,1,0);
                game_stl::Tidy(&name);
            }
            make_name();
            statics::Dialog_Control_Action<0x1401d1690>(engine::ui::Primary_GUI_Field<std::uint8_t,0>(),*reimpl::at<std::int32_t>(0x140a121f0),reinterpret_cast<std::string*>(&name));
            game_stl::Tidy(&name);
        }
        if(lines.First) {
            auto* end=lines.Last;
            for(auto* line=lines.First;line!=end;++line) game_stl::Tidy(line);
            game_stl::Deallocate_Bytes(lines.First,lines.capacity()*0x20);
        }
        ++i;
        texts=*reimpl::at<game_stl::Vector<game_stl::WString>*>(0x140a622f8);
    } while(static_cast<std::uint64_t>(i)<texts->size());
}
REIMPL_REPLACE(0x140106680,leaf::Refresh_Story_Text_LH);
}

namespace {
struct StatusTable { void** Images; std::int32_t Count; std::uint32_t Flags; std::uint64_t Unknown; };
static_assert(sizeof(StatusTable)==24);
static_assert(offsetof(StatusTable,Images)==0);
static_assert(offsetof(StatusTable,Count)==8);
struct StatusOwner {
    std::uint8_t Unknown[0x138];
    StatusTable Normal[13],FriendlySelected[13],Other[13],Selected[13],Blink[12];
    void** LastBlinkImages; std::int32_t LastBlinkCount; std::uint32_t LastBlinkFlags;
    void* MarkedImages[13]; void* DamagedImages[13];
};
static_assert(offsetof(StatusOwner,Normal)==0x138);
static_assert(offsetof(StatusOwner,FriendlySelected)==0x270);
static_assert(offsetof(StatusOwner,Other)==0x3a8);
static_assert(offsetof(StatusOwner,Selected)==0x4e0);
static_assert(offsetof(StatusOwner,Blink)==0x618);
static_assert(offsetof(StatusOwner,LastBlinkImages)==0x738);
static_assert(offsetof(StatusOwner,LastBlinkCount)==0x740);
static_assert(offsetof(StatusOwner,MarkedImages)==0x748);
static_assert(offsetof(StatusOwner,DamagedImages)==0x7b0);
struct StatusChild { std::uint8_t Unknown[0x48]; std::int32_t Kind; };
static_assert(offsetof(StatusChild,Kind)==0x48);
struct StatusElement { std::uint8_t Unknown[0x20]; StatusChild* Child; std::uint8_t Unknown28[0x46]; std::uint8_t Marked; };
static_assert(offsetof(StatusElement,Child)==0x20);
static_assert(offsetof(StatusElement,Marked)==0x6e);
struct StatusSubject { std::uint8_t Unknown[0x58]; std::int32_t Id; };
static_assert(offsetof(StatusSubject,Id)==0x58);
struct SelectionCount { std::uint8_t Unknown[0x10]; std::int32_t Count; };
static_assert(offsetof(SelectionCount,Count)==0x10);
struct StatusGlobal { std::uint8_t Unknown[0x18]; leaf_c::Entry72Owner* Entries; };
static_assert(offsetof(StatusGlobal,Entries)==0x18);
void* Status_Image(void** images,std::int32_t count,float ratio) {
    if(count<=0) return nullptr;
    auto index=_mm_cvttss_si32(_mm_set_ss(static_cast<float>(count)*ratio));
    if(index>=count-1) index=count-1;
    return images[index];
}
void* Status_Image(StatusTable* table,std::uint32_t kind,float ratio) {
    if(kind>12 || ratio<0.0f || ratio>1.0f) return nullptr;
    return Status_Image(table[kind].Images,table[kind].Count,ratio);
}
// Lobby player array stride 0x1d8; team at +94 and side at +98.
struct LobbyPlayer {
    std::uint8_t Unknown00[0x94]; std::int32_t Team; std::uint32_t Side;
    std::uint8_t Unknown9C[0x1d8-0x9c];
};
static_assert(sizeof(LobbyPlayer)==0x1d8);
static_assert(offsetof(LobbyPlayer,Team)==0x94);
static_assert(offsetof(LobbyPlayer,Side)==0x98);
struct LobbyLayout {
    std::uint8_t Unknown00[0x1d0]; game_stl::String Name;
    std::uint8_t Unknown1F0[0x20]; std::int32_t Mode;
    std::uint8_t Unknown214[0x2b8-0x214];
    game_stl::Vector<LobbyPlayer> Players,OtherPlayers;
};
static_assert(offsetof(LobbyLayout,Name)==0x1d0);
static_assert(offsetof(LobbyLayout,Mode)==0x210);
static_assert(offsetof(LobbyLayout,Players)==0x2b8);
static_assert(offsetof(LobbyLayout,OtherPlayers)==0x2d0);
struct LobbyRules { std::uint8_t Unknown[0xb5]; std::uint8_t RequireSides; };
static_assert(offsetof(LobbyRules,RequireSides)==0xb5);
struct TreeNodeLH { TreeNodeLH* Left; TreeNodeLH* Parent; TreeNodeLH* Right; std::uint8_t Color,IsNil; };
static_assert(offsetof(TreeNodeLH,Left)==0);
static_assert(offsetof(TreeNodeLH,Parent)==8);
static_assert(offsetof(TreeNodeLH,Right)==0x10);
static_assert(offsetof(TreeNodeLH,Color)==0x18);
static_assert(offsetof(TreeNodeLH,IsNil)==0x19);
struct TreeLH { TreeNodeLH* Head; std::uint64_t Size; };
static_assert(offsetof(TreeLH,Head)==0);
static_assert(offsetof(TreeLH,Size)==8);
}
namespace leaf {
void* Select_Status_Image_LH(void* self,void* subject,void* element,void* selected,void* selection) {
    if(!subject || !element) return nullptr;
    const float ratio=Clamp_Field_28_By_Value(element);
    auto* current=static_cast<PlayerId*>(Current_Pointer(::players::Primary_Field<void>()));
    if(!current) return nullptr;
    auto* o=static_cast<StatusOwner*>(self);
    auto* e=static_cast<StatusElement*>(element);
    const auto kind=e->Child->Kind;
    const auto index=static_cast<std::uint32_t>(kind);
    if(leaf_f::Get_Flag_Is_One(reinterpret_cast<leaf_f::FlagTableOwner*>(current),static_cast<StatusSubject*>(subject)->Id)) {
        auto* global=*engine::modes::Manager_Field<StatusGlobal*,0x38>();
        auto* list=leaf_c::Entry72_At(global->Entries,current->Id);
        struct Count30 { std::uint8_t Unknown[0x30]; std::int32_t Count; };
        static_assert(offsetof(Count30,Count)==0x30);
        if(list && reinterpret_cast<Count30*>(list)->Count>0 && Cursor_Scan_Flagged_Ratio_LH(self,list,subject)) {
            if(selected==element || (selection && static_cast<SelectionCount*>(selection)->Count>0)) return Status_Image(o->FriendlySelected,index,ratio);
            return Status_Image(o->Normal,index,ratio);
        }
        if(selected!=element) return Status_Image(o->Other,index,ratio);
    } else if(selected==element) {
        const float second=Clamp_Field_28_By_Value(element);
        if(second<1.0f && Byte_6f_Or_Id_Contained_LH(element,current->Id)==0) return o->DamagedImages[kind];
    } else {
        if(static_cast<std::uint8_t>(Byte_6f_Or_Id_Contained_LH(element,current->Id))==1) {
            if(*engine::simulation::Synchronizer_Field<std::int32_t,0x0>()%30<15) {
                if(index>12 || ratio<0.0f || ratio>1.0f) return nullptr;
                if(index==12) return Status_Image(o->LastBlinkImages,o->LastBlinkCount,ratio);
                return Status_Image(o->Blink,index,ratio);
            }
        } else if(e->Marked==1) return o->MarkedImages[kind];
        return Status_Image(o->Other,index,ratio);
    }
    return Status_Image(o->Selected,index,ratio);
}
REIMPL_REPLACE(0x14003f8d0,leaf::Select_Status_Image_LH);
bool Validate_Lobby_Teams_LH(void* self) {
    if(FileClass::Priority_Data_Roots().ActiveCount!=0) return true;
    auto* o=static_cast<LobbyLayout*>(self);
    std::uint8_t teams[3]={0,0,0}; std::int32_t sides[3]={-1,-1,-1}; bool conflict=false;
    auto scan=[&](game_stl::Vector<LobbyPlayer>& v) {
        auto remaining=v.size(); auto* p=v.First;
        while(remaining!=0) {
            // Signed test deliberately retains the original's lack of a lower bound.
            if(p->Team<3) teams[p->Team]=1;
            if(p->Side<3) { conflict=conflict || (sides[p->Side]!=-1 && sides[p->Side]!=p->Team); sides[p->Side]=p->Team; }
            ++p; --remaining;
        }
    };
    scan(o->OtherPlayers); scan(o->Players);
    const auto teamCount=static_cast<unsigned>(teams[0]!=0)+static_cast<unsigned>(teams[1]!=0)+static_cast<unsigned>(teams[2]!=0);
    const auto sideCount=static_cast<unsigned>(sides[0]!=-1)+static_cast<unsigned>(sides[1]!=-1)+static_cast<unsigned>(sides[2]!=-1);
    auto* rules=static_cast<LobbyRules*>(Find_Named_Record_KL(engine::maps::Get(),&o->Name));
    if(o->Mode==1) return teamCount>=1;
    if(rules && rules->RequireSides) return teamCount>=1 && sideCount>=2 && !conflict;
    return teams[0]!=0 && teams[1]!=0;
}
REIMPL_REPLACE(0x14006e240,leaf::Validate_Lobby_Teams_LH);
void* Extract_Tree_Node_LH(void* self,void* node) {
    auto* tree=static_cast<TreeLH*>(self); auto* erased=static_cast<TreeNodeLH*>(node);
    auto* successor=erased->Right;
    if(!successor->IsNil) { while(!successor->Left->IsNil) successor=successor->Left; }
    else {
        auto* child=erased; successor=child->Parent;
        while(!successor->IsNil && child==successor->Right) { child=successor; successor=successor->Parent; }
    }
    auto* fix=erased->Right; TreeNodeLH* parent;
    if(!erased->Left->IsNil && !erased->Right->IsNil && successor!=erased) {
        fix=successor->Right;
        erased->Left->Parent=successor; successor->Left=erased->Left;
        if(successor==erased->Right) parent=successor;
        else {
            parent=successor->Parent;
            if(!fix->IsNil) fix->Parent=parent;
            parent->Left=fix; successor->Right=erased->Right; erased->Right->Parent=successor;
        }
        if(tree->Head->Parent==erased) tree->Head->Parent=successor;
        else if(erased->Parent->Left==erased) erased->Parent->Left=successor;
        else erased->Parent->Right=successor;
        successor->Parent=erased->Parent;
        const auto color=successor->Color; successor->Color=erased->Color; erased->Color=color;
    } else {
        if(!erased->Left->IsNil) fix=erased->Left;
        parent=erased->Parent;
        if(!fix->IsNil) fix->Parent=parent;
        if(tree->Head->Parent==erased) tree->Head->Parent=fix;
        else if(parent->Left==erased) parent->Left=fix;
        else parent->Right=fix;
        if(tree->Head->Left==erased) {
            auto* minimum=parent;
            if(!fix->IsNil) { minimum=fix; while(!minimum->Left->IsNil) minimum=minimum->Left; }
            tree->Head->Left=minimum;
        }
        if(tree->Head->Right==erased) {
            auto* maximum=parent;
            if(!fix->IsNil) { maximum=fix; while(!maximum->Right->IsNil) maximum=maximum->Right; }
            tree->Head->Right=maximum;
        }
    }
    if(erased->Color==1) {
        while(fix!=tree->Head->Parent && fix->Color==1) {
            if(fix==parent->Left) {
                auto* sibling=parent->Right;
                if(sibling->Color==0) {
                    sibling->Color=1; parent->Color=0; Rotate_Left_LH(tree,parent); sibling=parent->Right;
                }
                if(!sibling->IsNil) {
                    if(sibling->Left->Color==1 && sibling->Right->Color==1) sibling->Color=0;
                    else {
                        if(sibling->Right->Color==1) { sibling->Left->Color=1; sibling->Color=0; Rotate_Right_LH(tree,sibling); sibling=parent->Right; }
                        sibling->Color=parent->Color; parent->Color=1; sibling->Right->Color=1;
                        Rotate_Left_LH(tree,parent); break;
                    }
                }
            } else {
                auto* sibling=parent->Left;
                if(sibling->Color==0) {
                    sibling->Color=1; parent->Color=0; Rotate_Right_LH(tree,parent); sibling=parent->Left;
                }
                if(!sibling->IsNil) {
                    if(sibling->Right->Color==1 && sibling->Left->Color==1) sibling->Color=0;
                    else {
                        if(sibling->Left->Color==1) { sibling->Right->Color=1; sibling->Color=0; Rotate_Left_LH(tree,sibling); sibling=parent->Left; }
                        sibling->Color=parent->Color; parent->Color=1; sibling->Left->Color=1;
                        Rotate_Right_LH(tree,parent); break;
                    }
                }
            }
            fix=parent; parent=parent->Parent;
        }
        fix->Color=1;
    }
    if(tree->Size!=0) --tree->Size;
    return erased;
}
REIMPL_REPLACE(0x140069ba0,leaf::Extract_Tree_Node_LH);
}

namespace {
struct LobbyDescriptor {
    std::uint64_t Identity,Session;
    game_stl::String Text[5];
    std::uint32_t Properties[7]; std::uint8_t Flag;
};
static_assert(sizeof(LobbyDescriptor)==0xd0);
static_assert(offsetof(LobbyDescriptor,Identity)==0);
static_assert(offsetof(LobbyDescriptor,Session)==8);
static_assert(offsetof(LobbyDescriptor,Text)==0x10);
static_assert(offsetof(LobbyDescriptor,Properties)==0xb0);
static_assert(offsetof(LobbyDescriptor,Flag)==0xcc);
struct RingProxy { void* Owner; std::uint64_t Unknown; };
static_assert(offsetof(RingProxy,Owner)==0);
static_assert(offsetof(RingProxy,Unknown)==8);
struct LobbyRing { RingProxy* Proxy; void** Blocks; std::uint64_t BlockCount,Offset,Size; };
static_assert(sizeof(LobbyRing)==0x28);
static_assert(offsetof(LobbyRing,Proxy)==0);
static_assert(offsetof(LobbyRing,Blocks)==8);
static_assert(offsetof(LobbyRing,BlockCount)==0x10);
static_assert(offsetof(LobbyRing,Offset)==0x18);
static_assert(offsetof(LobbyRing,Size)==0x20);
struct LobbyReset {
    std::uint8_t Unknown00[0x160]; LobbyDescriptor Session;
    std::uint8_t Snapshot[0x24]; std::int32_t State;
    std::uint8_t Unknown258[0x60];
    game_stl::Vector<LobbyPlayer> Players,OtherPlayers;
    LobbyRing Ring;
    std::uint8_t Unknown310[0x30];
    std::int32_t Index,Pending; std::uint8_t Flag;
};
static_assert(offsetof(LobbyReset,Session)==0x160);
static_assert(offsetof(LobbyReset,Snapshot)==0x230);
static_assert(offsetof(LobbyReset,State)==0x254);
static_assert(offsetof(LobbyReset,Players)==0x2b8);
static_assert(offsetof(LobbyReset,OtherPlayers)==0x2d0);
static_assert(offsetof(LobbyReset,Ring)==0x2e8);
static_assert(offsetof(LobbyReset,Index)==0x340);
static_assert(offsetof(LobbyReset,Pending)==0x344);
static_assert(offsetof(LobbyReset,Flag)==0x348);
// Hash table layouts shared by the two insertion routines and the pair rehash.
template<class Node> struct HashBucketLH { Node* First; Node* Last; };
template<class Node> struct HashLH {
    std::uint32_t Unknown00; float MaxLoad; Node* Head; std::uint64_t Size;
    HashBucketLH<Node>* Buckets; HashBucketLH<Node>* Last; HashBucketLH<Node>* End;
    std::uint64_t Mask,BucketCount;
};
struct IdNodeLH { IdNodeLH* Next; IdNodeLH* Prev; std::uint64_t Key; std::uint32_t Value,Padding; };
struct PairNodeLH { PairNodeLH* Next; PairNodeLH* Prev; std::uint32_t First,Second; };
struct StringNodeLH { StringNodeLH* Next; StringNodeLH* Prev; game_stl::String Key; void* Value; };
static_assert(sizeof(IdNodeLH)==0x20);
static_assert(sizeof(StringNodeLH)==0x38);
static_assert(offsetof(IdNodeLH,Next)==0);
static_assert(offsetof(IdNodeLH,Prev)==8);
static_assert(offsetof(IdNodeLH,Key)==0x10);
static_assert(offsetof(IdNodeLH,Value)==0x18);
static_assert(offsetof(PairNodeLH,Next)==0);
static_assert(offsetof(PairNodeLH,Prev)==8);
static_assert(offsetof(PairNodeLH,First)==0x10);
static_assert(offsetof(PairNodeLH,Second)==0x14);
static_assert(offsetof(StringNodeLH,Next)==0);
static_assert(offsetof(StringNodeLH,Prev)==8);
static_assert(offsetof(StringNodeLH,Key)==0x10);
static_assert(offsetof(StringNodeLH,Value)==0x30);
static_assert(offsetof(HashLH<IdNodeLH>,MaxLoad)==4);
static_assert(offsetof(HashLH<IdNodeLH>,Head)==8);
static_assert(offsetof(HashLH<IdNodeLH>,Size)==0x10);
static_assert(offsetof(HashLH<IdNodeLH>,Buckets)==0x18);
static_assert(offsetof(HashLH<IdNodeLH>,Mask)==0x30);
static_assert(offsetof(HashLH<IdNodeLH>,BucketCount)==0x38);
template<class Node> struct InsertResultLH { Node* NodeValue; std::uint8_t Inserted; };
static_assert(offsetof(InsertResultLH<IdNodeLH>,NodeValue)==0);
static_assert(offsetof(InsertResultLH<IdNodeLH>,Inserted)==8);
struct HashPositionLH { StringNodeLH* Before; StringNodeLH* Found; };
static_assert(offsetof(HashPositionLH,Before)==0);
static_assert(offsetof(HashPositionLH,Found)==8);
float Unsigned_Float(std::uint64_t value) {
    if(value<0x8000000000000000ull) return static_cast<float>(static_cast<std::int64_t>(value));
    const float half=static_cast<float>(static_cast<std::int64_t>((value>>1)|(value&1)));
    return half+half;
}
std::uint64_t Growth_Count(std::uint64_t size,std::uint64_t buckets,float maxLoad) {
    float required=std::ceil(Unsigned_Float(size+1)/maxLoad);
    std::uint64_t high=0;
    const float boundary=9223372036854775808.0f; // 140800808
    if(required>=boundary) { required-=boundary; if(required<boundary) high=0x8000000000000000ull; }
    auto count=static_cast<std::uint64_t>(_mm_cvttss_si64(_mm_set_ss(required)))+high;
    if(count<8) count=8;
    if(buckets<count) { if(buckets>=512) buckets=count; else { buckets*=8; if(buckets<count) buckets=count; } }
    return buckets;
}
template<class Node> void Link_Hash_Node(HashLH<Node>* h,Node* before,Node* n,std::uint64_t hash) {
    auto* previous=before->Prev;
    ++h->Size;
    n->Next=before; n->Prev=previous; previous->Next=n; before->Prev=n;
    auto& b=h->Buckets[hash&h->Mask];
    if(b.First==h->Head) { b.First=n; b.Last=n; }
    else if(b.First==before) b.First=n;
    else if(b.Last==previous) b.Last=n;
}
void Splice_Node_Before(PairNodeLH* node,PairNodeLH* next,PairNodeLH* before) {
    auto* previous=node->Prev; previous->Next=next;
    auto* last=next->Prev; last->Next=before;
    auto* position=before->Prev; position->Next=node;
    before->Prev=last; next->Prev=previous; node->Prev=position;
}
bool Pair_Less(const PairNodeLH* a,const PairNodeLH* b) {
    return a->First<b->First || (a->First==b->First && a->Second<b->Second);
}
}
std::int64_t Name_Hash_Schrage(std::uint64_t,const std::string*);
namespace leaf {
void Rehash_Pair_Table_LH(void* self,std::uint64_t requested) {
    if(requested>(std::uint64_t{1}<<59)) reimpl::call<void>(0x1407408dc,reimpl::at<const char>(0x140800788));
    auto* h=static_cast<HashLH<PairNodeLH>*>(self);
    auto* head=h->Head;
    const auto bits=(requested-1)|1;
    unsigned long highest;
    _BitScanReverse64(&highest,bits);
    const std::uint64_t buckets=std::uint64_t{1}<<((highest+1)&63);
    Assign_Qword_Storage_KO(&h->Buckets,buckets*2,reinterpret_cast<std::uint64_t>(head));
    h->Mask=buckets-1; h->BucketCount=buckets;
    auto* node=h->Head->Next;
    while(node!=head) {
        auto* next=node->Next;
        const auto hash=(static_cast<std::uint64_t>(node->First)^0xdeadbeef)+(static_cast<std::uint64_t>(node->Second)^0xdeadbeef);
        auto& b=h->Buckets[hash&h->Mask];
        if(b.First==head) b.First=b.Last=node;
        else {
            auto* position=b.Last;
            if(!Pair_Less(node,position)) {
                position=position->Next;
                if(position!=node) Splice_Node_Before(node,next,position);
                b.Last=node;
            } else {
                while(b.First!=position) { position=position->Prev; if(!Pair_Less(node,position)) break; }
                if(b.First==position && Pair_Less(node,position)) { Splice_Node_Before(node,next,position); b.First=node; }
                else Splice_Node_Before(node,next,position->Next);
            }
        }
        node=next;
    }
}
REIMPL_REPLACE(0x14007c500,leaf::Rehash_Pair_Table_LH);
void* Insert_Id_Dword_LH(void* self,void* output,const std::uint64_t* key) {
    auto* h=static_cast<HashLH<IdNodeLH>*>(self);
    auto* out=static_cast<InsertResultLH<IdNodeLH>*>(output);
    const auto word=(static_cast<std::uint32_t>(*key)^0xdeadbeefu)&0x7fffffffu;
    auto hashValue=static_cast<std::int32_t>((word%127773)*16807)-static_cast<std::int32_t>((word/127773)*2836);
    if(hashValue<0) hashValue+=0x7fffffff;
    const auto hash=static_cast<std::uint64_t>(static_cast<std::int64_t>(hashValue));
    auto locate=[&](std::uint64_t value,IdNodeLH** found) {
        auto& b=h->Buckets[hash&h->Mask]; auto* before=h->Head; auto* candidate=b.Last;
        *found=nullptr;
        if(candidate!=h->Head) {
            while(value<candidate->Key) { before=candidate; if(candidate==b.First) return before; candidate=candidate->Prev; }
            before=candidate->Next;
            if(value<=candidate->Key) *found=candidate;
        }
        return before;
    };
    IdNodeLH* found; auto* before=locate(*key,&found);
    if(found) { out->NodeValue=found; out->Inserted=0; return out; }
    if(h->Size==0x7ffffffffffffffull) reimpl::call<void>(0x1407408dc,reimpl::at<const char>(0x140800768));
    auto* node=static_cast<IdNodeLH*>(game_stl::Game_New(0x20));
    node->Key=*key; node->Value=0;
    if(Unsigned_Float(h->Size+1)/Unsigned_Float(h->BucketCount)>h->MaxLoad) {
        const auto requested=Growth_Count(h->Size,h->BucketCount,h->MaxLoad);
        foundation::rebuild_identity_buckets(reinterpret_cast<foundation::IdentityMap*>(h),requested);
        before=locate(node->Key,&found);
    }
    Link_Hash_Node(h,before,node,hash);
    out->NodeValue=node; out->Inserted=1; return out;
}
REIMPL_REPLACE(0x1400db2c0,leaf::Insert_Id_Dword_LH);
void* Insert_String_Pointer_LH(void* self,void* output,const void* key) {
    auto* h=static_cast<HashLH<StringNodeLH>*>(self);
    auto* out=static_cast<InsertResultLH<StringNodeLH>*>(output);
    const auto hash=static_cast<std::uint64_t>(Name_Hash_Schrage(reinterpret_cast<std::uint64_t>(self),static_cast<const std::string*>(key)));
    HashPositionLH position;
    Find_String_Hash_Position_KO(self,&position,key,hash);
    if(position.Found) { out->NodeValue=position.Found; out->Inserted=0; return out; }
    if(h->Size==0x492492492492492ull) reimpl::call<void>(0x1407408dc,reimpl::at<const char>(0x140800768));
    auto* node=static_cast<StringNodeLH*>(game_stl::Game_New(0x38));
    Copy_String_Construct(&node->Key,key); node->Value=nullptr;
    if(Unsigned_Float(h->Size+1)/Unsigned_Float(h->BucketCount)>h->MaxLoad) {
        Rehash_String_Table_KU(self,Growth_Count(h->Size,h->BucketCount,h->MaxLoad));
        auto* result=static_cast<HashPositionLH*>(Find_String_Hash_Position_KO(self,&position,&node->Key,hash));
        position=*result;
    }
    Link_Hash_Node(h,position.Before,node,hash);
    out->NodeValue=node; out->Inserted=1; return out;
}
REIMPL_REPLACE(0x14011f790,leaf::Insert_String_Pointer_LH);
}

namespace {
struct NameHolderLH { std::uint8_t Unknown[0x140]; game_stl::WString Name; };
struct NamedObjectLH { std::uint8_t Unknown[0x298]; NameHolderLH* Holder; };
static_assert(offsetof(NameHolderLH,Name)==0x140);
static_assert(offsetof(NamedObjectLH,Holder)==0x298);
bool Wide_Name_Less(const void* left,const void* right) {
    const auto& a=static_cast<const NamedObjectLH*>(left)->Holder->Name;
    const auto& b=static_cast<const NamedObjectLH*>(right)->Holder->Name;
    const auto n=a.Size<b.Size?a.Size:b.Size;
    const auto* ac=a.c_str(); const auto* bc=b.c_str();
    for(std::uint64_t i=0;i<n;++i) {
        const auto av=static_cast<std::uint16_t>(ac[i]),bv=static_cast<std::uint16_t>(bc[i]);
        if(av!=bv) return av<bv;
    }
    return a.Size<b.Size;
}
void Swap_Name_Pointers(void** a,void** b) { void* value=*a; *a=*b; *b=value; }
struct NamePartitionLH { void** First; void** Last; };
static_assert(offsetof(NamePartitionLH,First)==0);
static_assert(offsetof(NamePartitionLH,Last)==8);
}
namespace leaf {
void* Partition_Wide_Names_LH(void* output,void** first,void** last,std::uintptr_t) {
    auto* middle=first+(last-first)/2;
    if(last-first-1>40) {
        const auto step=(last-first)/8;
        Sort_Three_Name_Pointers_KI(first,first+step,first+step*2);
        Sort_Three_Name_Pointers_KI(middle-step,middle,middle+step);
        Sort_Three_Name_Pointers_KI(last-step*2-1,last-step-1,last-1);
        Sort_Three_Name_Pointers_KI(first+step,middle,last-step-1);
    } else Sort_Three_Name_Pointers_KI(first,middle,last-1);
    auto* pivotFirst=middle;
    auto* pivotLast=middle+1;
    while(first<pivotFirst && !Wide_Name_Less(*(pivotFirst-1),*pivotFirst) && !Wide_Name_Less(*pivotFirst,*(pivotFirst-1))) --pivotFirst;
    while(pivotLast<last && !Wide_Name_Less(*pivotLast,*pivotFirst) && !Wide_Name_Less(*pivotFirst,*pivotLast)) ++pivotLast;
    auto* greater=pivotLast; auto* less=pivotFirst;
    for(;;) {
        for(;greater<last;++greater) {
            if(Wide_Name_Less(*pivotFirst,*greater)) continue;
            if(Wide_Name_Less(*greater,*pivotFirst)) break;
            if(pivotLast!=greater) Swap_Name_Pointers(pivotLast,greater);
            ++pivotLast;
        }
        while(first<less) {
            auto* previous=less-1;
            if(Wide_Name_Less(*previous,*pivotFirst)) { --less; continue; }
            if(Wide_Name_Less(*pivotFirst,*previous)) break;
            --pivotFirst; --less;
            if(pivotFirst!=less) Swap_Name_Pointers(pivotFirst,less);
        }
        if(less==first && greater==last) {
            auto* out=static_cast<NamePartitionLH*>(output); out->First=pivotFirst; out->Last=pivotLast; return out;
        }
        if(less==first) {
            if(pivotLast!=greater) Swap_Name_Pointers(pivotFirst,pivotLast);
            Swap_Name_Pointers(pivotFirst,greater);
            ++pivotFirst; ++pivotLast; ++greater;
        } else if(greater==last) {
            --less; --pivotFirst;
            if(less!=pivotFirst) Swap_Name_Pointers(less,pivotFirst);
            --pivotLast; Swap_Name_Pointers(pivotFirst,pivotLast);
        } else { --less; Swap_Name_Pointers(greater,less); ++greater; }
    }
}
REIMPL_REPLACE(0x1400da980,leaf::Partition_Wide_Names_LH);
}
