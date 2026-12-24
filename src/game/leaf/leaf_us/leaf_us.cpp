#include "game/modes/land_search.hpp"
#include "game/foundation/campaign_vectors.hpp"
#include "game/leaf/leaf_x/leaf_api_x.hpp"
#include "game/leaf/leaf_af/leaf_api_af.hpp"
#include "game/gameobject/movement_layer.hpp"
#include "game/modes/setup_phase.hpp"
#include "game/net/broadcaster.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include <bit>
#include "game/leaf/leaf_lr/leaf_api_lr.hpp"
#include "game/render/game_scene.hpp"
#include "game/audio/music_database.hpp"
#include <cstdint>
#include <string>
std::int64_t Name_Hash_Schrage(std::uint64_t,const std::string*);
#include "game/ai/goal_manager.hpp"
#include "game/ai/proposal_manager.hpp"
#include "game/io/story_log.hpp"
#include "game/modes/manager.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/io/random_history.hpp"
#include "game/application/startup_settings.hpp"
#include "game/platform/steam_context.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/io/logging.hpp"
#include "game/profile/player_profile.hpp"
#include "game/render/cull_tree.hpp"
#include "game/render/light_source.hpp"
#include "game/anim/skeleton.hpp"
#include "game/net/nat_utility.hpp"
#include "game/net/primary_network.hpp"
#include "game/net/connection.hpp"
#include "game/net/packet_handler.hpp"
#include "game/net/rate_budget.hpp"
#include "game/net/packet_filter.hpp"
#include "game/net/packet_pool.hpp"
#include "game/players/registry_access.hpp"
#include "game/leaf/leaf_cx/leaf_api_cx.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include "core/hook.hpp"
#include "leaf_api_us.hpp"
#include "game/net/bit_stream.hpp"
#include "game/leaf/leaf_ls/leaf_api_ls.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/collision/collision_common.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
#include <windows.h>
#include <intrin.h>
#include <cstring>
#include <cmath>
#include <algorithm>
#include "game/leaf/leaf_ul/leaf_api_ul.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_uc/leaf_api_uc.hpp"
#include "game/leaf/leaf_uk/leaf_api_uk.hpp"
#include "game/leaf/leaf_ki/leaf_api_ki.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_nu/leaf_api_nu.hpp"
#include "game/leaf/leaf_pn/leaf_api_pn.hpp"
#include "game/leaf/leaf_px/leaf_api_px.hpp"
#include "game/leaf/leaf_sk/leaf_api_sk.hpp"
#include "game/leaf/leaf_st/leaf_api_st.hpp"
#include "game/leaf/leaf_tx/leaf_api_tx.hpp"
#include "game/leaf/leaf_at/leaf_api_at.hpp"
#include "game/leaf/leaf_sn/leaf_api_sn.hpp"
#include "game/leaf/leaf_ky/leaf_api_ky.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_pj/leaf_api_pj.hpp"
#include "game/leaf/leaf_rg/leaf_api_rg.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
#include "game/leaf/leaf_pf/leaf_api_pf.hpp"
#include "game/leaf/leaf_qj/leaf_api_qj.hpp"
#include "game/leaf/leaf_rh/leaf_api_rh.hpp"
#include "game/leaf/leaf_su/leaf_api_su.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_ap/leaf_api_ap.hpp"
#include "game/leaf/leaf_aq/leaf_api_aq.hpp"

namespace {
// Partial layouts below are established by the corresponding assigned disassembly.
struct Render_US { std::uint8_t Pad[0x80]; std::int32_t Buffer; };
static_assert(offsetof(Render_US, Buffer)==0x80);
struct Named_US { std::uint8_t Pad[0x68]; game_stl::String Name; };
static_assert(offsetof(Named_US, Name)==0x68);
struct Reference_US { std::uint8_t Pad[0x38]; Named_US* Object; };
static_assert(offsetof(Reference_US, Object)==0x38);
struct Light_US { std::uint8_t Pad[0x120]; void* Shadow; };
static_assert(offsetof(Light_US, Shadow)==0x120);
struct Drag_US { std::uint8_t Pad[0xc0]; std::uint8_t Flags; };
static_assert(offsetof(Drag_US, Flags)==0xc0);
struct Gadget_US { std::uint8_t Pad[0x30]; std::uint32_t Kind; };
static_assert(offsetof(Gadget_US, Kind)==0x30);
struct Goal_US { std::uint8_t Pad[0x10]; void** First; void** Last; };
static_assert(offsetof(Goal_US, First)==0x10);
static_assert(offsetof(Goal_US, Last)==0x18);
struct Steam_Context_US { std::uint8_t Pad[0x10]; void* Friends; void* Utils; };
static_assert(offsetof(Steam_Context_US, Friends)==0x10);
static_assert(offsetof(Steam_Context_US, Utils)==0x18);
struct Interface_Owner_US { std::uint8_t Pad[0x28]; void* Object; };
static_assert(offsetof(Interface_Owner_US, Object)==0x28);
struct Mode_US { std::uint8_t Pad[0x18]; std::int32_t Mode; };
static_assert(offsetof(Mode_US, Mode)==0x18);
struct Member_US { std::uint8_t Pad[0xf0]; Mode_US* State; };
static_assert(offsetof(Member_US, State)==0xf0);
struct Dialog_US { std::int32_t Id; std::uint8_t Pad[0xdc]; std::uint8_t Hidden; };
static_assert(offsetof(Dialog_US, Id)==0);
static_assert(offsetof(Dialog_US, Hidden)==0xe0);
struct Dialog_Node_US { Dialog_Node_US* Next; Dialog_Node_US* Prev; Dialog_US* Dialog; };
static_assert(offsetof(Dialog_Node_US, Next)==0);
static_assert(offsetof(Dialog_Node_US, Dialog)==0x10);
struct Dialog_Manager_US { std::uint8_t Pad[0x90]; Dialog_Node_US* Head; std::uint64_t Count; };
static_assert(offsetof(Dialog_Manager_US, Head)==0x90);
static_assert(offsetof(Dialog_Manager_US, Count)==0x98);
Dialog_US* Find_Dialog_US(Dialog_Manager_US* manager, std::int32_t id) {
    if(manager->Count) for(auto* n=manager->Head->Next;n!=manager->Head;n=n->Next)
        if(!n->Dialog->Hidden&&n->Dialog->Id==id) return n->Dialog;
    return nullptr;
}
void Clear_Wide_US(game_stl::WString* text) {
    text->Size=0;
    (text->Capacity>=8?text->Pointer:text->Buffer)[0]=0;
}
struct Tree_Node_US { std::uint8_t Pad[0x19]; std::uint8_t Nil; std::uint8_t Pad1[6]; game_stl::String Key; };
static_assert(offsetof(Tree_Node_US, Nil)==0x19);
static_assert(offsetof(Tree_Node_US, Key)==0x20);
struct Bound_US { std::uint8_t Pad[0x10]; Tree_Node_US* Node; };
static_assert(offsetof(Bound_US, Node)==0x10);
struct Name_Map_US { std::uint8_t Pad[0x18]; std::uint8_t Map[0x10]; };
static_assert(offsetof(Name_Map_US, Map)==0x18);
// LogWindowItem (RTTI 0x140890ba0): debug base followed by its line ring.
struct Log_Window_US {
    std::uint8_t Base[0x58]; std::uint8_t Enabled; std::uint8_t Pad[3];
    std::int32_t LineCount; std::int32_t First; std::int32_t Last;
    game_stl::Vector<game_stl::String> Lines; game_stl::String Text;
};
static_assert(offsetof(Log_Window_US, Enabled)==0x58);
static_assert(offsetof(Log_Window_US, LineCount)==0x5c);
static_assert(offsetof(Log_Window_US, First)==0x60);
static_assert(offsetof(Log_Window_US, Last)==0x64);
static_assert(offsetof(Log_Window_US, Lines)==0x68);
static_assert(offsetof(Log_Window_US, Text)==0x80);
// Named effect list owned by the type at +0x18 of its activation state.
struct Effects_Type_US { std::uint8_t Pad[0xf8]; game_stl::String Name; std::uint8_t Pad1[0x1a98-0x118]; void** First; void** Last; };
static_assert(offsetof(Effects_Type_US, Name)==0xf8);
static_assert(offsetof(Effects_Type_US, First)==0x1a98);
static_assert(offsetof(Effects_Type_US, Last)==0x1aa0);
struct Effects_US { std::uint8_t Pad[0x10]; void* Source; Effects_Type_US* Type; std::uint8_t Applied; };
static_assert(offsetof(Effects_US, Source)==0x10);
static_assert(offsetof(Effects_US, Type)==0x18);
static_assert(offsetof(Effects_US, Applied)==0x20);
struct Effect_US { std::uint8_t Pad[0x18]; game_stl::String Name; std::uint8_t Pad1[4]; std::uint32_t Kind; };
static_assert(offsetof(Effect_US, Name)==0x18);
static_assert(offsetof(Effect_US, Kind)==0x3c);
struct Effect_Target_US { std::uint8_t Pad[0x298]; Effects_Type_US* Type; };
static_assert(offsetof(Effect_Target_US, Type)==0x298);
}
namespace leaf {
// Tiny al-render forward: target declaration fixes both integer positions.
void Flush_Selected_Render_Buffer_US(void* self,void* render) {
    Flush_Render_Batches_UL(render,static_cast<Render_US*>(self)->Buffer);
}
REIMPL_REPLACE(0x14013b630,leaf::Flush_Selected_Render_Buffer_US);
std::uint32_t Describe_Named_Object_US(void* self,void* out) {
    return Format_String_UA(out,"%s:%p, Name: %s","No-RTTI-In-Release",self,static_cast<Named_US*>(self)->Name.c_str());
}
REIMPL_REPLACE(0x140248cd0,leaf::Describe_Named_Object_US);
std::uint32_t Describe_Object_Reference_US(void* self,void* out) {
    auto* s=static_cast<Reference_US*>(self);
    if(!s->Object) return Format_String_UA(out,"%s: (NULL)","No-RTTI-In-Release",&s->Object);
    return Format_String_UA(out,"%s:%p, Name: %s","No-RTTI-In-Release",&s->Object,s->Object->Name.c_str());
}
REIMPL_REPLACE(0x140258ce0,leaf::Describe_Object_Reference_US);
float* Compute_Path_Heading_Result_US(void* self,float* out,void* path,std::uint32_t index,const float* point,std::uintptr_t,std::uint8_t obstacle,std::uint8_t force) {
    float steering[3]={}; out[0]=0;out[1]=0;out[2]=0;
    Compute_Path_Heading_UA(self,path,index,point,obstacle,force,out,steering);
    return out;
}
REIMPL_REPLACE(0x140639ab0,leaf::Compute_Path_Heading_Result_US);
void Attach_Light_And_Shadow_US(void* self,void* owner) {
 static_cast<engine::graphics::Light_Source*>(self)->Attach_Scene(owner);
}
// Debug_Printf is void; the other tail defines EAX and is preserved.
std::uint32_t Begin_Component_Drag_US(void* self) {
    if(!(static_cast<Drag_US*>(self)->Flags&4)&&leaf_c::Has_Flag2_In_Chain(static_cast<leaf_c::FlagNode*>(self))==false&&
       leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(self),0)&&reimpl::original<bool(*)(void*)>(0x14034ce20)(self)) {
        Select_Component_UC(engine::ui::Command_Bar_At<void,0x140b27f60>(),self,0,0);
        const char* name=Text_CStr_Or_Null_Entry(self);
        leaf::Debug_Printf_RZ("Initiating drag of %s\012",name);
        return 0;
    }
    return reimpl::original<std::uint32_t(*)(void*)>(0x1403caab0)(engine::ui::Command_Bar_At<void,0x140b27f60>());
}
REIMPL_REPLACE(0x140346570,leaf::Begin_Component_Drag_US);
extern "C" void* Owned_Named_Method_140346570() noexcept {return reinterpret_cast<void*>(&leaf::Begin_Component_Drag_US);}
void Clear_And_Wrap_Gadget_Text_US(void*,void* gadget,void* input,void* output) {
    auto* v=static_cast<game_stl::Vector<game_stl::WString>*>(output);
    for(auto* p=v->First;p!=v->Last;++p) Tidy_WString_Member_Entry(p);
    v->Last=v->First;
    if(gadget&&static_cast<Gadget_US*>(gadget)->Kind==11) Wrap_Gadget_Text_TY(gadget,input,output);
}
REIMPL_REPLACE(0x1401c4030,leaf::Clear_And_Wrap_Gadget_Text_US);
void* Describe_Goal_Functions_US(void* self,void* out) {
    auto** tls=reinterpret_cast<void**>(__readgsqword(0x58));
    struct Thread_Data { std::uint8_t Reserved[0xd4]; std::int32_t Epoch; };
    static_assert(offsetof(Thread_Data,Epoch)==0xd4);
    auto* epoch=&static_cast<Thread_Data*>(tls[*reimpl::at<std::uint32_t>(0x140b3b9a0)])->Epoch;
    auto* guard=reimpl::at<std::int32_t>(0x140b31a28);
    if(*guard>*epoch) {
        reimpl::call<void>(0x14076a054,guard);
        if(*guard==-1) {
            auto* text=reimpl::at<game_stl::String>(0x140b31a08);
            text->Size=0;text->Capacity=15;text->Pointer=nullptr;
            reimpl::call<std::int32_t>(0x140769ee4,reimpl::at<void>(0x1407f37c0));
            reimpl::call<void>(0x140769ff4,guard);
        }
    }
    auto* s=static_cast<Goal_US*>(self);
    Format_String_UA(reimpl::at<void>(0x140b31a08),"Goal Functions(%d)",static_cast<std::int64_t>(s->Last-s->First));
    Copy_String_Construct(out,reimpl::at<void>(0x140b31a08));return out;
}
REIMPL_REPLACE(0x1404dd970,leaf::Describe_Goal_Functions_US);
void Open_Steam_News_US() {
    game_stl::String text{};game_stl::Construct_Empty(&text);
    using Context=Steam_Context_US*(*)(void*);
    auto get=&engine::steam::Context_Call<Context>; // SteamInternal_ContextInit (IAT).
    void* utils=get(nullptr)->Utils;
    // signature from call site 0x140071ced: only RCX is defined; EAX is consumed.
    using AppId=std::uint32_t(*)(void*);
    auto id=(*static_cast<AppId**>(utils))[9](utils);
    Format_String_UA(&text,"http://store.steampowered.com/news/?appids=%d",id);
    void* friends=get(nullptr)->Friends;
    // signature from call site 0x140071d29: RCX=friends, RDX=text; return ignored.
    using Open=void(*)(void*,const char*);
    (*static_cast<Open**>(friends))[30](friends,text.c_str());
    game_stl::Tidy(&text);
}
REIMPL_REPLACE(0x140071cc0,leaf::Open_Steam_News_US);
void Set_Formation_Movement_Mode_US(void* self,std::int32_t mode) {
    Set_Movement_Mode_UK(self,mode);
    void* object=static_cast<Interface_Owner_US*>(self)->Object;
    if(!object)return;
    // signature from call site 0x14062f57a: RCX=object, EDX=0x16; RAX is pointer.
    using Query=void*(*)(void*,std::uint32_t);
    void* team=(*static_cast<Query**>(object))[2](object,0x16);
    if(!team)return;
    auto count=collision::Interface_Member_Count(team);
    for(std::int32_t i=0;i<count;++i) {
        auto* member=static_cast<Member_US*>(collision::Interface_Member_At(team,i));
        if(member&&member->State)member->State->Mode=mode;
    }
}
REIMPL_REPLACE(0x14062f550,leaf::Set_Formation_Movement_Mode_US);
// Native implementation in game/io/archive_manager.cpp.
std::uint64_t Get_Dialog_Text_Entry_US(void* self,std::int32_t id,const std::string* key,std::int32_t index,void* out,void* pair_a,void* pair_b) {
    Clear_Wide_US(static_cast<game_stl::WString*>(out));
    auto* dialog=Find_Dialog_US(static_cast<Dialog_Manager_US*>(self),id);
    if(!dialog)return 0xffffffff;
    void* entry=Find_Entry_By_Name(dialog,key);
    if(!entry)return 0xffffffff;
    return Get_Text_Entry_TY(entry,index,out,pair_a,pair_b);
}
REIMPL_REPLACE(0x1401c41c0,leaf::Get_Dialog_Text_Entry_US);
std::uint64_t Get_Dialog_Current_Text_US(void* self,std::int32_t id,const std::string* key,void* out,float* first,float* second) {
    Clear_Wide_US(static_cast<game_stl::WString*>(out));
    float temporary[4];
    std::memcpy(first,Float4_Set_One(temporary),16);
    std::memcpy(second,Float4_Set_One(temporary),16);
    auto* dialog=Find_Dialog_US(static_cast<Dialog_Manager_US*>(self),id);
    if(!dialog)return 0xffffffff;
    void* entry=Find_Entry_By_Name(dialog,key);
    if(!entry)return 0xffffffff;
    return Copy_Current_Wide_Record_UC(entry,out,first,second);
}
REIMPL_REPLACE(0x1401c1020,leaf::Get_Dialog_Current_Text_US);
// Native font ownership: game/text/font_manager.cpp and font_policy.cpp.
void* Construct_Log_Window_US(void* self) {return engine::story_log::Construct_Window(self);}
REIMPL_REPLACE(0x1405309a0,leaf::Construct_Log_Window_US);
std::uint8_t Apply_Initial_Effects_US(void* self,void* target) {
    auto* s=static_cast<Effects_US*>(self);
    if(!s->Source||!s->Type||s->Applied==1)return 0;
    auto* type=s->Type;
    for(auto** it=type->First;it!=type->Last;++it) {
        void* effect=*it;
        if(!effect||Query_Event_State_UB(self,effect)!=1||!static_cast<std::uint8_t>(Check_Mode_Filter_PN(self,effect,nullptr)))continue;
        // Decoded 12-entry table at 0x14037bad8: cases 1..5 and 12 enter +0xa3.
        switch(static_cast<Effect_US*>(effect)->Kind) {
        case 1:case 2:case 3:case 4:case 5:case 12: {
            // signature from call site 0x14037ba90: RCX=effect, RDX=source, R8=target.
            using Apply=void(*)(void*,void*,void*);
            (*static_cast<Apply**>(effect))[16](effect,s->Source,target);
            Erase_Named_Record_KY(self,effect);break;
        }
        default:break;
        }
    }
    s->Applied=1;return 1;
}
REIMPL_REPLACE(0x14037b9e0,leaf::Apply_Initial_Effects_US);
std::uint8_t Dispatch_Effect_Event_US(void* self,void* source,std::uint32_t a,std::uint32_t b) {
    auto* s=static_cast<Effects_US*>(self);
    if(s->Applied==1||source!=s->Source)return 0;
    std::uint8_t result=0;auto* type=s->Type;
    for(auto** it=type->First;it!=type->Last;++it) {
        void* effect=*it;
        if(!effect||!static_cast<std::uint8_t>(Check_Mode_Filter_PN(self,effect,nullptr))||Query_Event_State_UB(self,effect)!=1)continue;
        // signature from call site 0x14037d07c: RCX=effect, RDX=source, R8D=a, R9D=b; AL consumed.
        using Event=std::uint8_t(*)(void*,void*,std::uint32_t,std::uint32_t);
        result|=(*static_cast<Event**>(effect))[25](effect,s->Source,a,b);
    }
    return result;
}
REIMPL_REPLACE(0x14037cff0,leaf::Dispatch_Effect_Event_US);
bool Apply_Target_Effects_US(void* self,void* target) {
    auto* s=static_cast<Effects_US*>(self);if(!s->Source||!s->Type)return false;
    auto* type=s->Type;std::uint32_t count=0;
    for(auto** it=type->First;it!=type->Last;++it) {
        void* effect=*it;
        if(!effect||!static_cast<std::uint8_t>(Check_Mode_Filter_PN(self,effect,nullptr))||Query_Event_State_UB(self,effect)!=1)continue;
        // signature from call sites 0x14037cb49 / 0x14037cbc0: RCX=effect, RDX=source, R8=target; AL read.
        using Apply=std::uint8_t(*)(void*,void*,void*);
        if(s->Applied==1) {
            if((*static_cast<Apply**>(effect))[5](effect,s->Source,target)==1&&Is_Faction_Compatible_PJ(s->Source,effect)) {
                leaf::Debug_Printf_RZ("%s will apply his/her %s effect to %s if its ability cancellation is lifted.\012",s->Type->Name.c_str(),static_cast<Effect_US*>(effect)->Name.c_str(),static_cast<Effect_Target_US*>(target)->Type->Name.c_str());
                Apply_Named_Object_Effect(effect,s->Source,target,1,0);
            }
        } else if((*static_cast<Apply**>(effect))[20](effect,s->Source,target))++count;
    }
    return static_cast<std::int32_t>(count)>0;
}
REIMPL_REPLACE(0x14037cab0,leaf::Apply_Target_Effects_US);
} // namespace leaf

#include "game/chunk/chunk_reader.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/foundation/reference_fixups.hpp"
#include "game/leaf/leaf_sx/leaf_api_sx.hpp"
#include "game/leaf/leaf_un/leaf_api_un.hpp"
#include "game/leaf/leaf_po/leaf_api_po.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_kt/leaf_api_kt.hpp"
#include "game/leaf/leaf_uj/leaf_api_uj.hpp"
#include "game/leaf/leaf_um/leaf_api_um.hpp"
#include "game/leaf/leaf_mz/leaf_api_mz.hpp"
#include "game/leaf/leaf_cc/leaf_api_cc.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
namespace {
struct Packet_Handler_US { std::uint8_t Pad[0xe0]; void* Configuration; };
static_assert(offsetof(Packet_Handler_US, Configuration)==0xe0);
struct Packet_Config_US { std::uint32_t Unknown; std::uint32_t BufferBytes; std::uint32_t Unknown8; std::uint32_t PoolBytes; };
static_assert(offsetof(Packet_Config_US, BufferBytes)==4);
static_assert(offsetof(Packet_Config_US, PoolBytes)==0xc);
struct Playback_Chain_US { std::uint8_t Pad[0x430]; void* Target; };
static_assert(offsetof(Playback_Chain_US, Target)==0x430);
struct Playback_Player_US { std::uint8_t Pad[0x68]; Playback_Chain_US* Chain; };
static_assert(offsetof(Playback_Player_US, Chain)==0x68);
struct Playback_US { std::uint8_t Pad[0x38]; void* Object; std::uint8_t Pad1[0x1e4-0x40]; std::uint8_t Blocked; };
static_assert(offsetof(Playback_US, Object)==0x38);
static_assert(offsetof(Playback_US, Blocked)==0x1e4);
struct Ticket_US { std::uint8_t Pad[0x50]; std::uint32_t Id; };
static_assert(offsetof(Ticket_US, Id)==0x50);
struct Triple_Record_US { game_stl::String Text[3]; std::uint64_t Value; std::uint64_t Flags; };
static_assert(offsetof(Triple_Record_US, Text)==0);
static_assert(offsetof(Triple_Record_US, Value)==0x60);
static_assert(offsetof(Triple_Record_US, Flags)==0x68);
static_assert(sizeof(Triple_Record_US)==0x70);
struct Triple_Vector_US { void* Vtable; Triple_Record_US* Data; std::int32_t Count; std::uint32_t Capacity; };
static_assert(offsetof(Triple_Vector_US, Data)==8);
static_assert(offsetof(Triple_Vector_US, Count)==0x10);
static_assert(offsetof(Triple_Vector_US, Capacity)==0x14);
struct Anim_US { std::uint8_t Pad[0x18]; game_stl::Vector<game_stl::String> Names; game_stl::Vector<std::uint16_t> Words; game_stl::Vector<std::uint32_t> Dwords; std::uint8_t Matrices[0x18]; std::uint8_t Matrices2[0x18]; };
static_assert(offsetof(Anim_US, Names)==0x18);
static_assert(offsetof(Anim_US, Words)==0x30);
static_assert(offsetof(Anim_US, Dwords)==0x48);
static_assert(offsetof(Anim_US, Matrices)==0x60);
static_assert(offsetof(Anim_US, Matrices2)==0x78);
struct Ref_Part_US { std::uint8_t Pad[0x10]; void* Vtable; };
static_assert(offsetof(Ref_Part_US, Vtable)==0x10);
struct Scoped_US {
    std::uint8_t Pad[0x10]; void* RefVtable; std::uint8_t Pad1[0x48-0x18];
    void* Scope; std::uint32_t Value50; std::uint32_t Value54; std::uint64_t Saved58;
    Ref_Part_US* Reference; Ref_Part_US* Plan; std::uint32_t Value70;std::uint32_t Value74;
    std::uint32_t Value78;std::uint32_t Value7c;std::uint64_t Saved80;
};
static_assert(offsetof(Scoped_US, RefVtable)==0x10);
static_assert(offsetof(Scoped_US, Scope)==0x48);
static_assert(offsetof(Scoped_US, Value50)==0x50);
static_assert(offsetof(Scoped_US, Value54)==0x54);
static_assert(offsetof(Scoped_US, Saved58)==0x58);
static_assert(offsetof(Scoped_US, Reference)==0x60);
static_assert(offsetof(Scoped_US, Plan)==0x68);
static_assert(offsetof(Scoped_US, Value70)==0x70);
static_assert(offsetof(Scoped_US, Value74)==0x74);
static_assert(offsetof(Scoped_US, Value78)==0x78);
static_assert(offsetof(Scoped_US, Value7c)==0x7c);
static_assert(offsetof(Scoped_US, Saved80)==0x80);
struct Formation_US { std::uint8_t Pad[0x28]; game_stl::Vector<std::uint64_t> References; std::uint8_t Base[0x68]; std::uint32_t ValueA8;std::uint8_t Pad1[4];std::uint32_t ValueB0; };
static_assert(offsetof(Formation_US, References)==0x28);
static_assert(offsetof(Formation_US, Base)==0x40);
static_assert(offsetof(Formation_US, ValueA8)==0xa8);
static_assert(offsetof(Formation_US, ValueB0)==0xb0);
struct Packet_Target_US { std::uint8_t Pad[8];void* Connection; };
static_assert(offsetof(Packet_Target_US, Connection)==8);
struct Script_US { std::uint8_t Pad[0x130]; std::uint32_t Id; };
static_assert(offsetof(Script_US, Id)==0x130);
// Effect resources released by 0x140598f50. The extra qword is not touched.
struct Resource_US { void* Primary;void* Owner;void* Secondary;std::uint64_t Unknown; };
static_assert(offsetof(Resource_US, Primary)==0);
static_assert(offsetof(Resource_US, Owner)==8);
static_assert(offsetof(Resource_US, Secondary)==0x10);
static_assert(sizeof(Resource_US)==0x20);
struct Resources_US { std::uint8_t Pad[0x148];game_stl::Vector<Resource_US*> Items;game_stl::Vector<std::uint32_t> Ids; };
static_assert(offsetof(Resources_US, Items)==0x148);
static_assert(offsetof(Resources_US, Ids)==0x160);
struct Mask_US { std::uint32_t Frame;std::uint8_t Pad[0x4c];std::int32_t Layer; };
static_assert(offsetof(Mask_US, Frame)==0);
static_assert(offsetof(Mask_US, Layer)==0x50);
struct Type_Flag_US { std::uint8_t Pad[0xd5]; std::uint8_t Special; };
static_assert(offsetof(Type_Flag_US, Special)==0xd5);
struct Move_Data_US { std::uint8_t Pad[0x63e];std::uint8_t Enabled; };
static_assert(offsetof(Move_Data_US, Enabled)==0x63e);
struct Mask_Object_US { std::uint8_t Pad[0x78];float Position[3];std::uint8_t Pad1[0x298-0x84];Type_Flag_US* Type;std::uint8_t Pad2[0x18];Move_Data_US* Movement;std::uint8_t Pad3[0x3a7-0x2c0];std::uint8_t Dead; };
static_assert(offsetof(Mask_Object_US, Position)==0x78);
static_assert(offsetof(Mask_Object_US, Type)==0x298);
static_assert(offsetof(Mask_Object_US, Movement)==0x2b8);
static_assert(offsetof(Mask_Object_US, Dead)==0x3a7);
}
namespace leaf {
bool Initialize_Network_Packets_US(std::uint16_t port,std::uint8_t private_addresses) {
    const bool previous=net::Primary_Nat_Lease().load()!=0;
    Init_COM_Ref_Object(&net::Primary_Nat_Utility());
    auto release_nat=[&]{
        Shutdown_Nat_Utility_UA(&net::Primary_Nat_Utility());
        if(previous && !net::Primary_Network_Initialized().load()){Shutdown_Nat_Utility_UA(&net::Primary_Nat_Utility());net::Primary_Nat_Lease()=0;}
    };
    bool success=false;
    try {
        success=net::Configure_Primary_Network(port,private_addresses!=0);
    }catch(...){release_nat();throw;}
    if(previous || !success)release_nat();
    if(success)net::Primary_Nat_Lease()=1;
    return success;
}
REIMPL_REPLACE(0x140208600,leaf::Initialize_Network_Packets_US);
void Queue_Player_Playback_US(void* self,std::uint8_t force) {
    auto* s=static_cast<Playback_US*>(self);if(!s->Object)return;
    // signature from call sites 0x14028ed60 / 0x14028ed7a: RCX only, AL tested.
    using Predicate=std::uint8_t(*)(void*);
    if(!(*static_cast<Predicate**>(s->Object))[31](s->Object))return;
    if(s->Object&&(*static_cast<Predicate**>(s->Object))[30](s->Object)==1)return;
    if(!force) {
        auto mode=*audio::Music_Field<std::uint32_t,0xc>();
        if(mode<=12&&((0x1902u>>mode)&1))return;
        if(s->Blocked==1)return;
    }
    if(!Current_Pointer(::players::Primary_Field<void>()))return;
    auto* player=static_cast<Playback_Player_US*>(Current_Pointer(::players::Primary_Field<void>()));
    if(player->Chain&&player->Chain->Target)Queue_Playback_TX(audio::Music_Field<void,0x0>(),player->Chain->Target,1,0,0);
}
REIMPL_REPLACE(0x14028ed40,leaf::Queue_Player_Playback_US);
bool Resolve_Path_Ticket_Position_US(void* context,void* object,float* out) {
    if(!context||!object)return false;
    engine::pathfinding::Land_Search search;
    auto* ids=&search.Excluded;
    Resize_Zero_Dwords_UA(ids,0);std::uint32_t id=static_cast<Ticket_US*>(object)->Id;
    if(ids->Last!=ids->End)*ids->Last++=id;else Insert_Dword_Reallocate_TA(ids,ids->Last,&id);
    engine::pathfinding::Query().Object=context;
    engine::pathfinding::Query().Target=static_cast<Ticket_US*>(object)->Id;
    float bounds[8];collision::Initialize_Collision_Bounds(bounds);
    if(!Build_Collision_Path_Bounds_PX(object,bounds,&id))return false;
    float result[2];float* point=Transform_Scale_Offset_LS_Entry(bounds,result);
    const float x=point[0],y=point[1];out[0]=x;out[1]=y;out[2]=0;return true;
}
REIMPL_REPLACE(0x14067c0b0,leaf::Resolve_Path_Ticket_Position_US);
void* Assign_Triple_Text_Vector_US(void* self,const void* source) {
    auto* d=static_cast<Triple_Vector_US*>(self);auto* s=static_cast<const Triple_Vector_US*>(source);
    if(d==s)return self;
    ::engine::resources::Clear_Campaign_Starting_Forces(self);
    d->Capacity^=(d->Capacity^s->Capacity)&0x7fffffff;
    d->Capacity=((d->Capacity^s->Capacity)&0x7fffffff)^s->Capacity;
    auto capacity=static_cast<std::int32_t>(d->Capacity<<1)>>1;
    if(!capacity)return self;
    Resize_Triple_Text_Array_UK(d,capacity,0,1);
    std::int32_t count=s->Count;
    for(std::int32_t i=0;i<count;++i) {
        auto* from=s->Data+i;auto* to=d->Data+i;
        to->Value=from->Value;to->Flags=from->Flags;
        for(std::size_t j=0;j<3;++j)if(&to->Text[j]!=&from->Text[j])Assign_String_TA(&to->Text[j],from->Text[j].c_str(),from->Text[j].Size);
        count=s->Count;
    }
    d->Count=count;return self;
}
REIMPL_REPLACE(0x140478270,leaf::Assign_Triple_Text_Vector_US);
void Resize_Animation_Tracks_US(void* self,std::int32_t requested) {
    engine::animation::Resize_Skeleton_Constants(self,requested);
}
// Registration moved to anim/skeleton.cpp.

void Send_Loaded_Script_Filenames_US(void*,void* target,void* script) {
    game_stl::Vector<game_stl::String> names{};Collect_Loaded_Script_Filenames_UN(script,&names);
    auto count=static_cast<std::uint32_t>(names.size());
    void* packet=Acquire_Packet_PO(net::Primary_Packet_Pool(),static_cast<std::int32_t>((count+2)*128));
    if(packet) {
        // signature from call site 0x14024fe69: RCX=packet, RDX=vtable (scratch); return ignored.
        using Reset=void(*)(void*);(*static_cast<Reset**>(packet))[0](packet);
        net::Write_Packet_Filter(net::Packet_Filter(net::PacketFilterId::Kind13),packet);
        static_cast<BitStreamClass*>(packet)->BitStreamClass::Write_Bits(32,32);
        static_cast<BitStreamClass*>(packet)->BitStreamClass::Write_Bits(static_cast<Script_US*>(script)->Id,32);
        static_cast<BitStreamClass*>(packet)->BitStreamClass::Write_Bits(static_cast<std::uint32_t>(names.size()),32);
        for(std::int32_t i=0;i<static_cast<std::int32_t>(names.size());++i)
            static_cast<BitStreamClass*>(packet)->BitStreamClass::Write_String(*reinterpret_cast<const std::string*>(names.First+i));
        leaf::Query_Connection_Reliable(static_cast<Packet_Target_US*>(target)->Connection,packet,nullptr);
    }
    if(names.First) {for(auto* p=names.First;p!=names.Last;++p)game_stl::Tidy(p);game_stl::Free_Storage(&names);}
}
REIMPL_REPLACE(0x14024fe00,leaf::Send_Loaded_Script_Filenames_US);
void Clear_Effect_Resources_US(void* self) {
    auto* s=static_cast<Resources_US*>(self);
    // Signature from call sites 0x140598fc4/0x140598fdd/0x140598ff5:
    // slot 1, RCX=resource, RDX=secondary or explicitly zero.
    using Release=void(*)(void*,void*);
    auto release=[](void* p,void* arg){(*static_cast<Release**>(p))[1](p,arg);};
    for(std::uint32_t i=0;i<s->Items.size();++i) {
        auto* r=s->Items.First[i];if(!r)continue;
        if(r->Secondary&&r->Owner) {
            // signature from call site 0x140598fb2: RCX=owner, RDX=secondary, ignored result.
            using Detach=void(*)(void*,void*);(*static_cast<Detach**>(r->Owner))[6](r->Owner,r->Secondary);
        }
        if(r->Secondary) {release(r->Secondary,r->Secondary);r->Secondary=nullptr;}
        r->Owner=nullptr;
        if(r->Primary) {release(r->Primary,nullptr);r->Primary=nullptr;}
        if(r->Secondary)release(r->Secondary,r->Secondary);
        // Signature from call site 0x140599003: only RCX is defined after release.
        if(r->Primary) {using Final_Release=void(*)(void*);(*static_cast<Final_Release**>(r->Primary))[1](r->Primary);}
        game_stl::Game_Delete(r,0x20);
    }
    Resize_Qwords_Zero_TY(&s->Items,0);Resize_Zero_Dwords_UA(&s->Ids,0);
}
REIMPL_REPLACE(0x140598f50,leaf::Clear_Effect_Resources_US);
// Rule 7: callers 0x140559260, 0x1405d4730, 0x140626390,
// 0x140632610, 0x140632670 and 0x14063d470 consume no return value;
// the two obstacle forwards implement void behavior notification slots.
void Update_Object_Movement_Mask_US(void* self,void* object,std::uint8_t force) {
    auto* obj=static_cast<Mask_Object_US*>(object);if(!obj||obj->Dead)return;
    void* manager=*engine::modes::Manager_Field<void*,0x38>();
    std::uint32_t mode;
    if(manager) {
        // signature from call site 0x14053ad2f: RCX=manager; EAX mode consumed.
        using Mode=std::uint32_t(*)(void*);mode=(*static_cast<Mode**>(manager))[28](manager);
    }else mode=*engine::modes::Manager_Field<std::uint32_t,0x1c>();
    if(mode==2&&obj->Type->Special) {reimpl::original<void(*)(void*,void*)>(0x140539470)(self,object);return;}
    if(!obj->Movement||!obj->Movement->Enabled)return;
    std::uint8_t created=0;auto* mask=static_cast<Mask_US*>(Ensure_Object_Mask_RG(self,object,&created));if(!mask)return;
    auto old=mask->Layer;
    auto layer=static_cast<std::int32_t>(Get_Object_Movement_Layer(reinterpret_cast<GameObjectClass*>(object),static_cast<std::uint8_t>(0)));
    auto frame=*engine::simulation::Synchronizer_Field<std::uint32_t,0x0>();
    Reset_Id_Record(mask);
    mask->Frame=frame;Append_Triple_UC(mask,obj->Position);mask->Layer=layer;
    if(force||layer!=old||created) {Mark_First_Entry_For_Each_Bit(self,static_cast<std::uint32_t>(layer));Mark_First_Entry_For_Each_Bit(self,static_cast<std::uint32_t>(old));}
}
REIMPL_REPLACE(0x14053acf0,leaf::Update_Object_Movement_Mask_US);
std::uint32_t Load_Formation_US(void* self,void* input) {
    auto* s=static_cast<Formation_US*>(self);auto* reader=static_cast<ChunkReaderClass*>(input);std::uint8_t result=1;
    while(reader->Open_Chunk()) {
        std::uint8_t ok=1;
        switch(reader->Cur_Chunk_Id()) {
        case 0: {void* obj=Create_Indexed_Formation_CC(self);ok=obj?static_cast<std::uint8_t>(Load_Object_Chunks_UM(obj,input)&1):0;break;}
        case 1:
            s->References.Last=s->References.First;
            while(reader->Open_Micro_Chunk()) {
                if(reader->Cur_Micro_Chunk_Id()==3) {
                    std::uint64_t saved;
                    ok&=static_cast<std::uint8_t>(reader->Read(&saved,8,nullptr));
                    if(ok) {
                        if(s->References.Last!=s->References.End)*s->References.Last++=saved;
                        else Insert_Qword_SV(&s->References,s->References.Last,&saved);
                    }
                }
                reader->Close_Micro_Chunk();
            }
            if(ok)for(std::uint32_t i=0;i<s->References.size();++i)
                foundation::enqueue_reference_fixup(reinterpret_cast<std::uintptr_t>(s->References.First+i),s->References.First[i],0,0);
            break;
        case 2:
            while(reader->Open_Micro_Chunk()) {
                switch(reader->Cur_Micro_Chunk_Id()) {
                case 0:reader->Read(&s->ValueA8,4,nullptr);break;
                case 1:{std::uint64_t saved=0;ok&=static_cast<std::uint8_t>(reader->Read(&saved,8,nullptr));foundation::register_saved_identity(saved,reinterpret_cast<std::uintptr_t>(self));break;}
                case 2:reader->Read(&s->ValueB0,4,nullptr);break;
                default:break;
                }
                reader->Close_Micro_Chunk();
            }
            break;
        case 3:ok=static_cast<std::uint8_t>(Load_Reference_Micros_MZ(s->Base,input)&1);break;
        default:ok=0;break;
        }
        result&=static_cast<std::uint8_t>(reader->Close_Chunk())&ok;
    }
    return result;
}
REIMPL_REPLACE(0x1404f7530,leaf::Load_Formation_US);
std::uint8_t Load_Scoped_Plan_US(void* self,void* input) {
    auto* s=static_cast<Scoped_US*>(self);auto* reader=static_cast<ChunkReaderClass*>(input);
    game_stl::String name{};game_stl::Construct_Empty(&name);std::uint8_t result=1;
    // signature from call sites 0x140692e22,0x140692e39,0x140692f5e:
    // RCX is the +0x10 reference subobject; slot 0 retains and slot 1 releases.
    using Ref=void(*)(void*);
    while(reader->Open_Chunk()) {
        const auto id=reader->Cur_Chunk_Id();
        if(id==11) {
            while(reader->Open_Micro_Chunk()) {
                switch(reader->Cur_Micro_Chunk_Id()) {
                case 0:{std::uint64_t saved=0;result&=static_cast<std::uint8_t>(reader->Read(&saved,8,nullptr));foundation::register_saved_identity(saved,reinterpret_cast<std::uintptr_t>(self));break;}
                case 1:reader->Read_String(reinterpret_cast<std::string*>(&name),nullptr);break;
                case 2:reader->Read(&s->Value50,4,nullptr);break;
                case 3:reader->Read(&s->Value54,4,nullptr);break;
                case 4: {
                    auto bytes=static_cast<std::int32_t>(reader->Cur_Micro_Chunk_Length());s->Saved58=0x3fffff;
                    result&=static_cast<std::uint8_t>(reader->Read(&s->Saved58,bytes,nullptr));
                    if(bytes==8&&s->Saved58)foundation::enqueue_reference_fixup(reinterpret_cast<std::uintptr_t>(&s->Saved58),s->Saved58,0,0);
                    break;
                }
                case 5: {
                    if(s->Reference) {(*reinterpret_cast<Ref**>(&s->Reference->Vtable))[1](&s->Reference->Vtable);s->Reference=nullptr;}
                    // Only fixup may publish a live production script to the goal.
                    std::uint64_t saved=0;
                    auto ok=static_cast<std::uint8_t>(reader->Read(&saved,sizeof saved,nullptr));
                    if(ok && saved)Add_Unique_Reference_Notification_BV(reinterpret_cast<std::uintptr_t>(&s->Reference),32,saved,0,0);
                    result&=ok&1;break;
                }
                case 6:reader->Read(&s->Value70,4,nullptr);break;
                case 7:reader->Read(&s->Value74,4,nullptr);break;
                case 8:result&=static_cast<std::uint8_t>(reader->Read(&s->Saved80,8,nullptr));if(s->Saved80)foundation::enqueue_reference_fixup(reinterpret_cast<std::uintptr_t>(&s->Saved80),s->Saved80,0,0);break;
                case 9:reader->Read(&s->Value78,4,nullptr);break;
                case 10:reader->Read(&s->Value7c,4,nullptr);break;
                case 13:{std::uint64_t saved=0;result&=static_cast<std::uint8_t>(reader->Read(&saved,8,nullptr));foundation::register_saved_identity(saved,self?reinterpret_cast<std::uintptr_t>(&s->RefVtable):0);break;}
                default:result=0;break;
                }
                reader->Close_Micro_Chunk();
            }
        } else if(id==12) {
            void* storage=game_stl::Game_New(0x210);
            auto* plan=storage?static_cast<Ref_Part_US*>(Construct_PotentialPlan_KT(storage)):nullptr;
            if(s->Plan!=plan) {
                if(s->Plan)(*reinterpret_cast<Ref**>(&s->Plan->Vtable))[1](&s->Plan->Vtable);
                s->Plan=plan;
                if(plan)(*reinterpret_cast<Ref**>(&plan->Vtable))[0](&plan->Vtable);
            }
            result &= static_cast<std::uint8_t>(Load_Goal_State_UM(s->Plan,input));
        }
        reader->Close_Chunk();
    }
    s->Scope=Find_Scoped_Value_UJ(engine::ai::Proposal_Registry_Slot(),&name);
    const auto answer=s->Scope?result:std::uint8_t{0};game_stl::Tidy(&name);return answer;
}
REIMPL_REPLACE(0x140692d80,leaf::Load_Scoped_Plan_US);
} // namespace leaf

#include "game/leaf/leaf_ca/leaf_api_ca.hpp"
#include "game/leaf/leaf_pu/leaf_api_pu.hpp"
#include "game/leaf/leaf_uo/leaf_api_uo.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/statics/singletons.hpp"
namespace {
struct Entry_Record_US {
    std::uint8_t Pad[0x98];std::int32_t Index;std::uint8_t Pad1[0xc1-0x9c];
    std::uint8_t Changed;std::uint8_t UnknownC2;std::uint8_t Local;
    std::uint8_t Tail[0x1d8-0xc4];
};
static_assert(offsetof(Entry_Record_US, Index)==0x98);
static_assert(offsetof(Entry_Record_US, Changed)==0xc1);
static_assert(offsetof(Entry_Record_US, Local)==0xc3);
static_assert(sizeof(Entry_Record_US)==0x1d8);
struct Entry_Array_US { void* Vtable;Entry_Record_US* Data;std::int32_t Count;std::uint32_t Capacity; };
static_assert(offsetof(Entry_Array_US, Data)==8);
static_assert(offsetof(Entry_Array_US, Count)==0x10);
struct Dword_Array_US { void* Vtable;std::uint32_t* Data;std::int32_t Count;std::uint32_t Capacity; };
static_assert(offsetof(Dword_Array_US, Data)==8);
static_assert(offsetof(Dword_Array_US, Count)==0x10);
static_assert(offsetof(Dword_Array_US, Capacity)==0x14);
struct Matrix_US { float Rows[3][4]; };
static_assert(sizeof(Matrix_US)==0x30);
struct Owner_Id_US { std::uint8_t Pad[0x58];std::uint32_t Id; };
static_assert(offsetof(Owner_Id_US, Id)==0x58);
struct Radius_US { std::uint8_t Pad[0x23c];float Radius; };
static_assert(offsetof(Radius_US, Radius)==0x23c);
struct Attachment_US { std::uint8_t Pad[0x10];Owner_Id_US* Owner;std::uint8_t Pad1[8];Radius_US* Settings;std::uint8_t Pad2[0x10];std::int32_t Bone;std::int32_t Bone2; };
static_assert(offsetof(Attachment_US, Owner)==0x10);
static_assert(offsetof(Attachment_US, Settings)==0x20);
static_assert(offsetof(Attachment_US, Bone)==0x38);
static_assert(offsetof(Attachment_US, Bone2)==0x3c);
struct Position_US { std::uint8_t Pad[0x78];float Position[3]; };
static_assert(offsetof(Position_US, Position)==0x78);
struct Box_US { float Values[6]; };
static_assert(sizeof(Box_US)==0x18);
struct Box_Entry_US { void* Object;std::uint8_t Pad[0x18];void* Owner;std::uint32_t Index;Box_US Bounds; };
static_assert(offsetof(Box_Entry_US, Object)==0);
static_assert(offsetof(Box_Entry_US, Owner)==0x20);
static_assert(offsetof(Box_Entry_US, Index)==0x28);
static_assert(offsetof(Box_Entry_US, Bounds)==0x2c);
struct Box_Owner_US { Box_US Bounds;game_stl::Vector<std::uint64_t> Entries; };
static_assert(offsetof(Box_Owner_US, Bounds)==0);
static_assert(offsetof(Box_Owner_US, Entries)==0x18);
struct Hash_Node_US { Hash_Node_US* Next;Hash_Node_US* Prev;game_stl::String Name;std::uint64_t Value; };
static_assert(offsetof(Hash_Node_US, Next)==0);
static_assert(offsetof(Hash_Node_US, Prev)==8);
static_assert(offsetof(Hash_Node_US, Name)==0x10);
static_assert(offsetof(Hash_Node_US, Value)==0x30);
struct Name_Bucket_US { Hash_Node_US* First;Hash_Node_US* Last; };
struct Name_Hash_US { std::uint8_t Pad[8];Hash_Node_US* Head;std::uint64_t Count;Name_Bucket_US* Buckets;Name_Bucket_US* Last;Name_Bucket_US* End;std::uint64_t Mask; };
static_assert(offsetof(Name_Hash_US, Head)==8);
static_assert(offsetof(Name_Hash_US, Buckets)==0x18);
static_assert(offsetof(Name_Hash_US, Mask)==0x30);
struct Gui_Type_US { std::uint8_t Pad[0x90];game_stl::Vector<game_stl::String> Names; };
static_assert(offsetof(Gui_Type_US, Names)==0x90);
struct Gui_US { std::uint8_t Pad[0x48];Gui_Type_US** Type;std::uint8_t Pad1[0x74-0x50];std::uint32_t State;std::uint8_t Pad2[0x90-0x78];void* Registry; };
static_assert(offsetof(Gui_US, Type)==0x48);
static_assert(offsetof(Gui_US, State)==0x74);
static_assert(offsetof(Gui_US, Registry)==0x90);
struct Identity_Event_US {
    std::uint8_t Pad[0x28];void* Mode;std::uint8_t Active;std::uint8_t Pad1[7];game_stl::WString Name;
    game_stl::Vector<game_stl::Vector<std::uint64_t>> Groups;foundation::IdentityMap Map;
    std::uint8_t Pad2[0xe8-0xb0];game_stl::Vector<std::uint64_t>* Pending;
};
static_assert(offsetof(Identity_Event_US, Mode)==0x28);
static_assert(offsetof(Identity_Event_US, Active)==0x30);
static_assert(offsetof(Identity_Event_US, Name)==0x38);
static_assert(offsetof(Identity_Event_US, Groups)==0x58);
static_assert(offsetof(Identity_Event_US, Map)==0x70);
static_assert(offsetof(Identity_Event_US, Pending)==0xe8);
std::uint64_t Identity_Hash_US(std::uint64_t key) {
    const auto v=(static_cast<std::uint32_t>(key)^0xdeadbeefU)&0x7fffffffU;
    const auto raw=static_cast<std::int32_t>((v%127773)*16807)-static_cast<std::int32_t>((v/127773)*2836);
    return static_cast<std::uint64_t>(static_cast<std::int64_t>(raw<0?raw+0x7fffffff:raw));
}
}
namespace leaf {
std::uint32_t Clamp_Player_Indices_US(std::int32_t kind,void* first,void* second) {
    if(!*reimpl::at<std::uint8_t>(0x140a62280)||!*reimpl::at<std::uint8_t>(0x140a62283)||*reimpl::at<std::int32_t>(0x140a62290)<=0)return 0;
    auto* a=static_cast<Entry_Array_US*>(first);auto* b=static_cast<Entry_Array_US*>(second);std::uint32_t changed=0;
    auto limit=*reimpl::at<std::int32_t>(0x140a62290);
    for(std::int32_t i=0;i<a->Count;++i) {
        if(a->Data[i].Index>=limit) {
            a->Data[i].Index=limit-1;a->Data[i].Changed=1;
            if(a->Data[i].Local) {
                *player_profile::Field<std::int32_t>(&PlayerProfileClass::Team)=a->Data[i].Index;
                (&player_profile::Global())->PlayerProfileClass::Save();changed=1;
            }
            if(kind==1)Send_Record_Flag_TY(engine::net::Broadcaster_Field<void>(0x0),a->Data+i);
        }
        limit=*reimpl::at<std::int32_t>(0x140a62290);
    }
    for(std::int32_t i=0;i<b->Count;++i) {
        if(b->Data[i].Index>=limit) {b->Data[i].Index=limit-1;b->Data[i].Changed=1;}
        limit=*reimpl::at<std::int32_t>(0x140a62290);
    }
    return changed;
}
REIMPL_REPLACE(0x1401021b0,leaf::Clamp_Player_Indices_US);
// Native implementation in game/net/nat_utility.cpp.
bool Attachment_Covers_Object_US(void* self,void* object) {
    auto* s=static_cast<Attachment_US*>(self);if(!s->Settings||!object)return false;
    if(!Relate_Related_Owner_Pair_Entry(object,s->Owner->Id,0))return false;
    if(leaf::Object_Category_Mask_Check_X(s->Settings,object)==1)return false;
    auto* position=static_cast<Position_US*>(object)->Position;
    if(!Within_Attachment_Angles_UC(self,position))return false;
    if(Check_Mode_Grid_Points_PC(*engine::modes::Manager_Field<void*,0x38>(),static_cast<std::int32_t>(s->Owner->Id),object,1)==1)return false;
    void* model=Resolve_Model_Hierarchy_TC(self);if(!model)return false;
    Matrix_US a,b;if(!alHModel_Copy_Matrix_NF(model,s->Bone,&a))return false;
    float x=a.Rows[0][3],y=a.Rows[1][3];
    if(s->Bone2>=0) {
        if(!alHModel_Copy_Matrix_NF(model,s->Bone2,&b))return false;
        x=(b.Rows[0][3]+x)*0.5f;y=(b.Rows[1][3]+y)*0.5f; // 0x1407ffaf8 / 0x1408007d4 = 1/2.
    }
    x-=position[0];y-=position[1];const float distance=foundation::Square_Root(x*x+y*y);
    const float range=Modified_Object_Value_RH(self)+GameObject_Get_Bounds_Radius_OV(object);
    if(distance>range)return false;
    if(s->Settings->Radius>distance)return false;
    return true;
}
REIMPL_REPLACE(0x140386220,leaf::Attachment_Covers_Object_US);
void Add_Box_Entry_US(void* self,void* entry) {engine::graphics::Insert_Cull_Node_Entry(self,entry);}
namespace {
void Report_Cull_Bounds_Legacy(const engine::graphics::Cull_Query_Node* node,const engine::graphics::Cull_Query_Entry*) {
 if(!engine::logging::Random_History()||!(*engine::application::Startup_Field<std::uint8_t >(&engine::application::Startup().Sync_Filter)&0x20))return;
 game_stl::String label{};game_stl::Construct_Empty(&label);
 reimpl::original<std::uint64_t(*)(void*)>(0x14023b640)(&label);
 const auto* box=node->Bounds;std::uint32_t bits[6];std::memcpy(bits,box,24);
 const char* filename=engine::logging::Random_History_Name();
 Log_To_File_TZ(filename,reimpl::at<const char>(0x140852570),double(box[0]),bits[0],double(box[1]),bits[1],double(box[2]),bits[2],double(box[3]),bits[3],double(box[4]),bits[4],double(box[5]),bits[5],label.c_str());game_stl::Tidy(&label);
}
const bool cull_reporter_installed=[](){engine::graphics::Cull_Bounds_Reporter_Storage()=Report_Cull_Bounds_Legacy;return true;}();
}

void Remove_GUI_Registrations_US(void* self) {
    auto* s=static_cast<Gui_US*>(self);if(s->State==3)return;
    if(s->State-1u<2) {
        if(s->Registry)Remove_All_Pointer_Occurrences(s->Registry,self);
        auto* type=*s->Type;
        for(std::uint32_t i=0;i<type->Names.size();++i) {
            auto* manager=static_cast<Name_Hash_US*>(engine::ai::Goal_Registry_Slot());
            auto* key=static_cast<game_stl::String*>(Uppercase_Thread_String_UB(type->Names.First+i));
            // The map begins at manager+8; manager itself has an initial vtable.
            auto* map=reinterpret_cast<Name_Hash_US*>(&manager->Head);
            const auto hash=static_cast<std::uint64_t>(Name_Hash_Schrage(reinterpret_cast<std::uintptr_t>(map),reinterpret_cast<const std::string*>(key)));
            auto bucket=map->Buckets[hash&map->Mask];auto* node=bucket.Last;auto* found=map->Head;
            if(node!=map->Head)for(;;) {
                const auto count=std::min(key->Size,node->Name.Size);
                auto cmp=std::memcmp(key->c_str(),node->Name.c_str(),static_cast<std::size_t>(count));
                if(cmp>0||(cmp==0&&key->Size>=node->Name.Size)) {
                    // The original reverses the comparison before accepting the key.
                    cmp=std::memcmp(node->Name.c_str(),key->c_str(),static_cast<std::size_t>(count));
                    if(!(cmp<0||(cmp==0&&node->Name.Size<key->Size)))found=node?node:map->Head;
                    break;
                }
                if(node==bucket.First)break;node=node->Prev;
            }
            if(found!=map->Head&&found->Value)leaf::Decrement_Blocked_Goal_CX(s->Registry,found->Value);
        }
    }
    s->State=3;
}
REIMPL_REPLACE(0x140693750,leaf::Remove_GUI_Registrations_US);
void Handle_Group_Identity_Event_Body_US(void* self,void* sender,std::uint32_t kind,void* data) {
    auto* s=static_cast<Identity_Event_US*>(self);
    // signature from call site 0x1403bf358: RCX=mode, remaining arguments retain
    // incoming RDX=sender, R8D=kind, R9=data; EAX consumed.
    using Mode=std::uint32_t(*)(void*,void*,std::uint32_t,void*);
    if((*static_cast<Mode**>(s->Mode))[28](s->Mode,sender,kind,data)!=1)return;
    if(kind==29) {
        auto* a=static_cast<Dword_Array_US*>(data); // same dynamic-vector prefix; elements here are pointers.
        for(std::int32_t i=0;i<a->Count;++i)Append_Or_Finish_Pending_Group_UO(self,reinterpret_cast<void**>(a->Data)[i]);
        Append_Or_Finish_Pending_Group_UO(self,nullptr);
    }else if(kind==28) {
        if(s->Active)Count_Unexcluded_Behaviors_PU(self,data,1);
    }else if(kind==16) {
        // Sender points at the embedded +0x38 signal interface.
        const auto key=sender?reinterpret_cast<std::uintptr_t>(sender)-0x38:0;
        if(s->Pending)for(std::int32_t i=0;i<static_cast<std::int32_t>(s->Pending->size());++i)
            if(s->Pending->First[i]==key) {Finish_Pending_Group_CA(self);break;}
        auto* keys=static_cast<game_stl::Vector<std::uint64_t>*>(Get_Key_Vector_UB(self,key));
        for(std::int32_t i=0;i<static_cast<std::int32_t>(keys->size());++i) {
            auto& map=s->Map;auto& b=map.buckets[Identity_Hash_US(keys->First[i])&map.mask];auto* n=b.last;
            if(n==map.sentinel)continue;
            bool missing=false;
            while(keys->First[i]<n->key) {if(n==b.first){missing=true;break;}n=n->previous;}
            if(missing||n->key<keys->First[i])continue;if(!n)n=map.sentinel;if(n==map.sentinel)continue;
            auto& bucket=map.buckets[Identity_Hash_US(n->key)&map.mask];
            if(bucket.last==n) {
                if(bucket.first==n) {bucket.first=map.sentinel;bucket.last=map.sentinel;}
                else bucket.last=n->previous;
            }else if(bucket.first==n)bucket.first=n->next;
            --map.count;n->previous->next=n->next;n->next->previous=n->previous;game_stl::Game_Delete(n,0x20);
        }
        Resize_Qwords_Zero_TY(keys,0);
    }else if(kind==36&&s->Active) {
        Clear_Setup_Attachments_PN(self);Finish_Pending_Group_CA(self);
        Detach_Typed_Memberships_SW(reinterpret_cast<std::uintptr_t>(statics::Signal_Generator()),self);
        Free_Pointer_Vector_Range_Entry(s->Groups.First,s->Groups.Last);s->Groups.Last=s->Groups.First;
        foundation::clear_identity_map(&s->Map);Clear_Wide_US(&s->Name);s->Active=0;
    }
}
void Handle_Group_Identity_Event_US(void* self,void* sender,std::uint32_t kind,void* data){engine::modes::Handle_Setup_Phase_Signal(self,sender,kind,data);}
REIMPL_REPLACE(0x1403bf330,leaf::Handle_Group_Identity_Event_US);
} // namespace leaf

#include "game/leaf/leaf_lt/leaf_api_lt.hpp"
#include "game/leaf/leaf_oj/leaf_api_oj.hpp"
#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include "game/leaf/leaf_is/leaf_api_is.hpp"
namespace {
// RtsSceneClass::Environment, stride 0x198, from constructors, assignment
// (0x140272760), loader writes and 0x140276d80's light-direction arrays.
using Environment_US=engine::graphics::Game_Environment;
static_assert(offsetof(Environment_US, Name)==0x0);
static_assert(offsetof(Environment_US, Description)==0x20);
static_assert(offsetof(Environment_US, Category)==0x40);
static_assert(offsetof(Environment_US, Ambient)==0x60);
static_assert(offsetof(Environment_US, Background)==0x6c);
static_assert(offsetof(Environment_US, Intensities)==0x78);
static_assert(offsetof(Environment_US, Diffuse)==0x84);
static_assert(offsetof(Environment_US, Color90)==0x90);
static_assert(offsetof(Environment_US, Color9c)==0x9c);
static_assert(offsetof(Environment_US, LightYaw)==0xa8);
static_assert(offsetof(Environment_US, LightPitch)==0xb4);
static_assert(offsetof(Environment_US, Directions)==0xc0);
static_assert(offsetof(Environment_US, FogNear)==0xe4);
static_assert(offsetof(Environment_US, FogFar)==0xe8);
static_assert(offsetof(Environment_US, FogColor)==0xec);
static_assert(offsetof(Environment_US, FogEnabled)==0xf8);
static_assert(offsetof(Environment_US, Mode)==0x100);
static_assert(offsetof(Environment_US, Color104)==0x104);
static_assert(offsetof(Environment_US, Color110)==0x110);
static_assert(offsetof(Environment_US, LayerScale)==0x120);
static_assert(offsetof(Environment_US, LayerYaw)==0x124);
static_assert(offsetof(Environment_US, LayerPitch)==0x128);
static_assert(offsetof(Environment_US, Layer2Scale)==0x12c);
static_assert(offsetof(Environment_US, Layer2Yaw)==0x130);
static_assert(offsetof(Environment_US, Layer2Pitch)==0x134);
static_assert(offsetof(Environment_US, Value138)==0x138);
static_assert(offsetof(Environment_US, Value13c)==0x13c);
static_assert(offsetof(Environment_US, Value140)==0x140);
static_assert(offsetof(Environment_US, Value144)==0x144);
static_assert(offsetof(Environment_US, Text)==0x148);
static_assert(offsetof(Environment_US, Value168)==0x168);
static_assert(offsetof(Environment_US, Value16c)==0x16c);
static_assert(offsetof(Environment_US, Value170)==0x170);
static_assert(offsetof(Environment_US, Value174)==0x174);
static_assert(offsetof(Environment_US, Resource)==0x178);
static_assert(sizeof(Environment_US)==0x198);
struct Environment_Vector_US { void* Vtable;Environment_US* Data;std::int32_t Count;std::uint32_t Capacity; };
static_assert(offsetof(Environment_Vector_US, Data)==8);
static_assert(offsetof(Environment_Vector_US, Count)==0x10);
static_assert(offsetof(Environment_Vector_US, Capacity)==0x14);
struct Scene_US {
    std::uint8_t Base[0x78];std::uint8_t Loaded;std::uint8_t Pad79[7];void* Child;
    Environment_Vector_US Environments;std::int32_t Selected;std::int32_t Previous;
    float FogNear;float FogFar;float FogColor[3];std::uint8_t FogEnabled;std::uint8_t Valid;std::uint8_t PadBE[2];
    std::uint8_t State[0x6c];std::uint32_t Value12c;std::uint32_t Value130;std::uint32_t Value134;std::uint64_t Value138;
};
static_assert(offsetof(Scene_US, Loaded)==0x78);
static_assert(offsetof(Scene_US, Child)==0x80);
static_assert(offsetof(Scene_US, Environments)==0x88);
static_assert(offsetof(Scene_US, Selected)==0xa0);
static_assert(offsetof(Scene_US, Previous)==0xa4);
static_assert(offsetof(Scene_US, FogNear)==0xa8);
static_assert(offsetof(Scene_US, FogFar)==0xac);
static_assert(offsetof(Scene_US, FogColor)==0xb0);
static_assert(offsetof(Scene_US, FogEnabled)==0xbc);
static_assert(offsetof(Scene_US, Valid)==0xbd);
static_assert(offsetof(Scene_US, State)==0xc0);
static_assert(offsetof(Scene_US, Value12c)==0x12c);
static_assert(offsetof(Scene_US, Value130)==0x130);
static_assert(offsetof(Scene_US, Value134)==0x134);
static_assert(offsetof(Scene_US, Value138)==0x138);
struct Environment_Local_US { Environment_US Value;std::uint8_t Unused[0x18];Environment_Local_US(){leaf::Construct_Environment_QJ(&Value);}~Environment_Local_US(){leaf::Delete_Five_String_Records_LR(&Value,0);} };
static_assert(sizeof(Environment_Local_US)==0x1b0);
Environment_US& Select_Environment_US(Scene_US* scene,std::int32_t index) {return scene->Environments.Data[index<0?scene->Selected:index];}
void Append_Environment_US(Scene_US* scene,const Environment_US* value) {
    auto& v=scene->Environments;const auto capacity=static_cast<std::int32_t>(v.Capacity<<1)>>1;
    if(v.Count>=capacity)leaf::Resize_Environment_Vector_UJ(&v,static_cast<std::uint32_t>(capacity+std::max(capacity/10,10)),0,1);
    const auto index=v.Count;leaf::Assign_Configuration_Record_UB(v.Data+index,value);++v.Count;
}
void Clear_String_US(game_stl::String* text) {text->Size=0;*const_cast<char*>(text->c_str())=0;}
// The loader's inlined copy constructs a temporary even for empty strings.
void Copy_Environment_Text_US(game_stl::String* destination,const game_stl::String* source) {
    game_stl::String copy;leaf::Copy_String_Construct(&copy,source);
    try{Clear_String_US(destination);leaf::Assign_String_TA(destination,copy.c_str(),copy.Size);}catch(...){game_stl::Tidy(&copy);throw;}game_stl::Tidy(&copy);
}
}
namespace leaf {
void* Construct_Rts_Scene_US(void* self) {
    Construct_Scene_LT(self);auto* s=static_cast<Scene_US*>(self);
    engine::graphics::Install_Rts_Scene(self);s->Child=nullptr;
    engine::graphics::Install_Environment_Vector(&s->Environments);s->Environments.Data=nullptr;s->Environments.Count=0;s->Environments.Capacity=0;
    s->Value12c=0;s->Value130=0;s->Value134=0;
    try {
    void* storage=game_stl::Game_New(0x288);void* child=nullptr;
    try{child=alSimpleScene_Construct_OJ(storage);}catch(...){game_stl::Game_Delete(storage,0x288);throw;}
    if(s->Child!=child) {
        // signature from call sites 0x140272183 / 0x140272198: RCX is the
        // reference-counted alSimpleScene; slots 1 (release) and 0 (retain).
        using Ref=void(*)(void*);
        if(s->Child)(*static_cast<Ref**>(s->Child))[1](s->Child);
        s->Child=child;if(child)(*static_cast<Ref**>(child))[0](child);
    }
    Reset_Environment_Array_UM(&s->Environments);
    Environment_Local_US local;Append_Environment_US(s,&local.Value);
    s->Selected=0;s->Previous=-1;
    auto current=[s]() -> Environment_US& {return s->Environments.Data[s->Selected];};
    s->Environments.Data[0].Ambient[0]=1;s->Environments.Data[0].Ambient[1]=1;s->Environments.Data[0].Ambient[2]=1;
    for(float& value:current().Background)value=0;
    for(float& value:current().Diffuse)value=1;
    current().Color90[0]=0.25f;current().Color90[1]=0.25f;current().Color90[2]=0.5f;
    current().Color9c[0]=0.25f;current().Color9c[1]=0.25f;current().Color9c[2]=0.5f;
    // Verified RIP constants: yaw 0x40060a92 / 0x406a9280; pitch 0xbe32b8c3.
    Set_Light_Direction_Angles_BW(self,1,std::bit_cast<float>(0x40060a92u),std::bit_cast<float>(0xbe32b8c3u),-1);
    Set_Light_Direction_Angles_BW(self,2,std::bit_cast<float>(0x406a9280u),std::bit_cast<float>(0xbe32b8c3u),-1);
    Set_Light_Direction_Angles_BW(self,0,0,std::bit_cast<float>(0x3f490fdbu),-1);
    current().Intensities[0]=0.5f;current().Intensities[1]=1;current().Intensities[2]=1;
    current().FogEnabled=static_cast<engine::graphics::Game_Scene*>(self)->Active;
    const auto& base=*static_cast<engine::graphics::Game_Scene*>(self);float near_value=base.NearDistance,far_value=base.FarDistance;
    auto& near_record=current();near_record.FogNear=near_record.FogFar<near_value?near_record.FogFar:near_value;
    auto& far_record=current();far_record.FogFar=far_record.FogNear>far_value?far_record.FogNear:far_value;
    float color[3];std::memcpy(color,base.Color,sizeof color);
    std::memcpy(current().FogColor,color,12);s->FogNear=near_value;s->FogFar=far_value;std::memcpy(s->FogColor,color,12);s->Value138=0;
    s->FogEnabled=static_cast<engine::graphics::Game_Scene*>(self)->Active;
    s->Loaded=1;s->Valid=1;Zero_Object_6c_Entry(s->State);
    return self;
    }catch(...){engine::graphics::Delete_Rts_Scene(self,0);throw;}
}
REIMPL_REPLACE(0x140272100,leaf::Construct_Rts_Scene_US);
std::uint32_t Load_Scene_Environments_US(void* self,void* input) {
    auto* s=static_cast<Scene_US*>(self);auto* reader=static_cast<ChunkReaderClass*>(input);
    Environment_Local_US local;Reset_Environment_Array_UM(&s->Environments);
    std::uint8_t result=1;
    while(reader->Open_Chunk()) {
        const auto chunk=reader->Cur_Chunk_Id();
        if(chunk==5) {reader->Close_Chunk();break;}
        if(chunk==6) {
            Append_Environment_US(s,&local.Value);const auto index=s->Environments.Count-1;
            // These channels have no defaults in the original frame. Valid input
            // supplies them in micro chunks; their addresses escape to Read.
            float diffuse[3],color90[3],color9c[3],ambient[3],background[3],intensities[3],yaw[3],pitch[3];
            float fog_near=1000,fog_far=10000,fog_color[3]={1,1,1},color104[3]={0.3f,0.3f,1},color110[3]={0.5f,0.5f,0.5f};
            std::uint8_t fog_enabled=0;std::int32_t mode=1;
            float scale=1,scale2=1,yaw1=0,yaw2=0,pitch1=0,pitch2=0;
            std::uint32_t value138=0,value168=0;float value13c=0.9f,value140=1,value144=0.25f,value16c=2,value170=500,value174=30;
            game_stl::String name{},text{},category{},description{},resource{};
            game_stl::Construct_Empty(&name);game_stl::Construct_Empty(&text);game_stl::Construct_Empty(&category);game_stl::Construct_Empty(&description);game_stl::Construct_Empty(&resource);
            // Inline literal bytes loaded at 0x140818fc8 / 0x140818fd0.
            std::memcpy(resource.Buffer,"W_Clouds00",10);resource.Buffer[10]=0;resource.Size=10;
            char label[32];leaf::Format_Narrow_Unbounded_Flagged_IY(label,"Environment %d",index);
            game_stl::String initial{};game_stl::Construct_Empty(&initial);Assign_String_TA(&initial,label,std::strlen(label));
            auto& initial_record=Select_Environment_US(s,index);Clear_String_US(&initial_record.Name);Assign_String_TA(&initial_record.Name,initial.c_str(),initial.Size);game_stl::Tidy(&initial);
            while(reader->Open_Micro_Chunk()) {
                const auto id=reader->Cur_Micro_Chunk_Id();
                auto read=[reader](void* out,std::int32_t bytes=4) {return static_cast<std::uint8_t>(reader->Read(out,bytes,nullptr));};
                auto triple=[&read,&result](float* out) {result&=read(out);result&=read(out+1);result&=read(out+2);};
                // Decoded all 48 entries at 0x140275320; holes take the close-micro path.
                switch(id) {
                case 0:triple(diffuse);break;case 1:triple(color90);break;case 2:triple(color9c);break;
                case 3:triple(ambient);break;case 4:triple(background);break;
                case 5:read(intensities);break;case 6:read(intensities+1);break;case 7:read(intensities+2);break;
                case 8:read(yaw);break;case 9:read(yaw+1);break;case 10:read(yaw+2);break;
                case 11:read(pitch);break;case 12:read(pitch+1);break;case 13:read(pitch+2);break;
                case 15:triple(fog_color);break;case 16:read(&fog_enabled,1);break;case 17:read(&fog_near);break;case 18:read(&fog_far);break;case 19:read(&mode);break;
                case 20:reader->Read_String(reinterpret_cast<std::string*>(&name),nullptr);break;
                case 21:triple(color104);break;case 23:triple(color110);break;
                case 25:reader->Read_String(reinterpret_cast<std::string*>(&description),nullptr);break;
                case 26:reader->Read_String(reinterpret_cast<std::string*>(&category),nullptr);break;
                case 27:read(&scale);break;case 28:read(&scale2);break;case 29:read(&yaw1);break;case 30:read(&yaw2);break;case 31:read(&pitch1);break;case 32:read(&pitch2);break;
                case 33:read(&value138);break;case 35:read(&value140);break;case 36:read(&value13c);break;case 40:read(&value144);break;
                case 41:reader->Read_String(reinterpret_cast<std::string*>(&text),nullptr);break;
                case 43:read(&value168);break;case 44:read(&value16c);break;case 45:read(&value170);break;case 46:read(&value174);break;
                case 47:reader->Read_String(reinterpret_cast<std::string*>(&resource),nullptr);break;
                default:break;
                }
                reader->Close_Micro_Chunk();
            }
            auto current=[s,index]() -> Environment_US& {return Select_Environment_US(s,index);};
            std::memcpy(current().Diffuse,diffuse,12);std::memcpy(current().Color90,color90,12);std::memcpy(current().Color9c,color9c,12);
            std::memcpy(current().Ambient,ambient,12);std::memcpy(current().Background,background,12);
            current().Intensities[0]=intensities[0];current().Intensities[1]=intensities[1];current().Intensities[2]=intensities[2];
            Set_Light_Direction_Angles_BW(self,0,yaw[0],pitch[0],index);Set_Light_Direction_Angles_BW(self,1,yaw[1],pitch[1],index);Set_Light_Direction_Angles_BW(self,2,yaw[2],pitch[2],index);
            if(mode<0)mode=0;current().Mode=mode;Copy_Environment_Text_US(&current().Name,&name);
            current().FogEnabled=fog_enabled;
            auto& near_record=current();near_record.FogNear=near_record.FogFar<fog_near?near_record.FogFar:fog_near;
            auto& far_record=current();far_record.FogFar=far_record.FogNear>fog_far?far_record.FogNear:fog_far;
            std::memcpy(current().FogColor,fog_color,12);std::memcpy(current().Color104,color104,12);
            // Temporary size controls these defaults, even though scale/yaw/pitch
            // are overwritten below. Keep these writes before temporary destruction.
            game_stl::String copy;Copy_String_Construct(&copy,&description);
            Clear_String_US(&current().Description);Assign_String_TA(&current().Description,copy.c_str(),copy.Size);
            if(copy.Size==0) {current().LayerScale=1;current().LayerYaw=0;current().LayerPitch=0;}game_stl::Tidy(&copy);
            Copy_String_Construct(&copy,&category);Clear_String_US(&current().Category);Assign_String_TA(&current().Category,copy.c_str(),copy.Size);
            if(copy.Size==0) {current().Layer2Scale=1;current().Layer2Yaw=0;current().Layer2Pitch=0;}game_stl::Tidy(&copy);
            current().LayerScale=scale;current().Layer2Scale=scale2;
            // Original mulss constant at 0x14084e628: degrees to radians.
            const float radians=(0x1.1df46ap-6f);
            current().LayerYaw=yaw1*radians;current().Layer2Yaw=yaw2*radians;current().LayerPitch=pitch1*radians;current().Layer2Pitch=pitch2*radians;
            std::memcpy(current().Color110,color110,12);current().Value138=value138;s->Value138=0;
            current().Value13c=value13c;current().Value140=value140;current().Value144=value144;
            current().Value168=value168;current().Value16c=value16c;current().Value170=value170;current().Value174=value174;
            Copy_Environment_Text_US(&current().Resource,&resource);Copy_Environment_Text_US(&current().Text,&text);
            game_stl::Tidy(&category);game_stl::Tidy(&description);game_stl::Tidy(&text);game_stl::Tidy(&name);game_stl::Tidy(&resource);
        }
        reader->Close_Chunk();
    }
    return result;
}
REIMPL_REPLACE(0x140273b10,leaf::Load_Scene_Environments_US);
} // namespace leaf
