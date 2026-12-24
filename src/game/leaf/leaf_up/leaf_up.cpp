#include "game/foundation/modifier_functors.hpp"
#include "game/gameobject/go_a/go_a.hpp"
#include "game/gameobject/go_b/go_b.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/leaf/leaf_ik/leaf_api_ik.hpp"
#include "game/players/credit_queues.hpp"
#include "game/ui/component_tables.hpp"
#include "game/story/definition_runtime.hpp"
#include "game/simulation/random_state.hpp"
#include "game/lua/script/diagnostics.hpp"
#include "game/leaf/leaf_au/leaf_api_au.hpp"
#include "game/modes/perception_grid.hpp"
#include "game/modes/manager.hpp"
#include "game/signals/runtime.hpp"
#include "game/console/resources.hpp"
#include "game/platform/steam_connection.hpp"
#include "game/story/tutorial_state.hpp"
#include "game/foundation/formatting.hpp"
#include "game/render/terrain_shadow_resources.hpp"
#include "game/net/primary_network.hpp"
#include "game/net/connection.hpp"
#include "game/net/packet_filter.hpp"
#include "game/net/packet_pool.hpp"
#include "game/players/registry_access.hpp"
#include "game/leaf/leaf_h/leaf_api_h.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_jq/leaf_api_jq.hpp"
#include "game/leaf/leaf_kq/leaf_api_kq.hpp"
#include "game/leaf/leaf_rv/leaf_api_rv.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_cs/leaf_api_cs.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
#include "game/leaf/leaf_pe/leaf_api_pe.hpp"
#include "game/leaf/leaf_po/leaf_api_po.hpp"
#include "game/leaf/leaf_ry/leaf_api_ry.hpp"
#include "game/leaf/leaf_st/leaf_api_st.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_td/leaf_api_td.hpp"
#include "game/leaf/leaf_te/leaf_api_te.hpp"
#include "game/leaf/leaf_tr/leaf_api_tr.hpp"
#include "game/leaf/leaf_um/leaf_api_um.hpp"
#include "game/leaf/leaf_un/leaf_api_un.hpp"
#include "game/net/bit_stream.hpp"
#include "game/datapack/dp_f/locomotor_data_pack.hpp"
#include <intrin.h>
#include <cstdarg>
#include "leaf_api_up.hpp"
#include "core/hook.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/foundation/random_hash.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_is/leaf_api_is.hpp"
#include "game/leaf/leaf_jj/leaf_api_jj.hpp"
#include "game/leaf/leaf_jl/leaf_api_jl.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include "game/leaf/leaf_pg/leaf_api_pg.hpp"
#include "game/leaf/leaf_pj/leaf_api_pj.hpp"
#include "game/leaf/leaf_pn/leaf_api_pn.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_qs/leaf_api_qs.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_tx/leaf_api_tx.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_uc/leaf_api_uc.hpp"
#include "game/leaf/leaf_ud/leaf_api_ud.hpp"
#include "game/leaf/leaf_uk/leaf_api_uk.hpp"
#include "game/leaf/leaf_ul/leaf_api_ul.hpp"
#include <cstddef>
#include <cstring>
#include <windows.h>

namespace {
using U8=std::uint8_t;
using U32=std::uint32_t;
using I32=std::int32_t;
using U64=std::uint64_t;
using UP=std::uintptr_t;
#define FIELD(T,F,O) static_assert(offsetof(T,F)==O)
// Original names unknown; layouts follow the loads/stores in this group's disassembly.
struct Event_UP { void** Vtable; U8 Pad08[0x30]; U32 Hash; I32 Kind; };
FIELD(Event_UP,Vtable,0); FIELD(Event_UP,Hash,0x38); FIELD(Event_UP,Kind,0x3c);
struct Event_Set_UP { U8 Pad00[0x1a98]; Event_UP** First; Event_UP** Last; };
FIELD(Event_Set_UP,First,0x1a98); FIELD(Event_Set_UP,Last,0x1aa0);
struct Event_Owner_UP { U8 Pad00[0x10]; void* Object; Event_Set_UP* Set; U8 Pending; };
FIELD(Event_Owner_UP,Object,0x10); FIELD(Event_Owner_UP,Set,0x18); FIELD(Event_Owner_UP,Pending,0x20);
struct Mode_UP { void** Vtable; U8 Pad08[8]; I32 Frame; };
FIELD(Mode_UP,Vtable,0); FIELD(Mode_UP,Frame,0x10);
// Slot calls are typed individually below from their call sites; no synthetic virtual class.
template<class F> F Slot_UP(void* object, unsigned slot) { return reinterpret_cast<F>((*static_cast<void***>(object))[slot]); }
struct Camera_Owner_UP { U8 Pad00[0x18]; void* Camera; U8 Pad20[0x28]; void* Group; };
FIELD(Camera_Owner_UP,Camera,0x18); FIELD(Camera_Owner_UP,Group,0x48);
struct Cursor_UP { U8 Pad00[0x48]; game_stl::WString Text; U8 Pad68[0x1c]; U8 Enabled; };
FIELD(Cursor_UP,Text,0x48); FIELD(Cursor_UP,Enabled,0x84);
struct Packet_Owner_UP { U8 Pad00[0x18]; void* Handler; const char* Name; U8 Pad28[8]; void* Connection; std::uint16_t Port; };
FIELD(Packet_Owner_UP,Handler,0x18); FIELD(Packet_Owner_UP,Name,0x20); FIELD(Packet_Owner_UP,Connection,0x30); FIELD(Packet_Owner_UP,Port,0x38);
struct Type_Name_UP { U8 Pad00[0xf8]; game_stl::String Name; };
FIELD(Type_Name_UP,Name,0xf8);
struct Object_Type_UP { U8 Pad00[0x298]; Type_Name_UP* Type; };
FIELD(Object_Type_UP,Type,0x298);
struct Name_Owner_UP { U8 Pad00[0x60]; void* Object; };
FIELD(Name_Owner_UP,Object,0x60);
struct Rect_UP { I32 X,Y,Width,Height; };
FIELD(Rect_UP,X,0); FIELD(Rect_UP,Y,4); FIELD(Rect_UP,Width,8); FIELD(Rect_UP,Height,12);
struct Cell_UP { U8 Pad00[0x14]; U32 Value; U8 Pad18[4]; };
FIELD(Cell_UP,Value,0x14); static_assert(sizeof(Cell_UP)==0x1c);
struct Cell_Table_UP { U8 Pad00[0x10]; Cell_UP* Cells; };
FIELD(Cell_Table_UP,Cells,0x10);
struct Grid_UP { U8 Pad00[0x18]; U32** Indices; U8 Pad20[0x10]; Cell_Table_UP** Tables; U8 Pad38[0x30]; I32 Stride; U8 Pad6c[0x34]; Rect_UP Bounds; };
FIELD(Grid_UP,Indices,0x18); FIELD(Grid_UP,Tables,0x30); FIELD(Grid_UP,Stride,0x68); FIELD(Grid_UP,Bounds,0xa0);
I32 Mode_Kind_UP() {
    void* mode=*engine::modes::Manager_Field<void*,0x38>();
    // GameModeClass slot 28: LandModeClass 0x14018ceb0, GalacticModeClass 0x14017d070,
    // SpaceModeClass 0x14018cec0 return constant EAX and read no arguments.
    return mode ? Slot_UP<I32(*)(void*)>(mode,28)(mode) : *engine::modes::Manager_Field<I32,0x1c>();
}
struct Player_Record_UP { U8 Pad00[0x68]; void* Key; U8 Pad70[0x168]; };
FIELD(Player_Record_UP,Key,0x68); static_assert(sizeof(Player_Record_UP)==0x1d8);
struct Lobby_UP { U8 Pad00[0x2d0]; game_stl::Vector<Player_Record_UP> Players; U8 Pad2e8[0x5c]; U8 Active; };
FIELD(Lobby_UP,Players,0x2d0); FIELD(Lobby_UP,Active,0x344);
struct Player_Info_UP { U32 Id; U8 Pad04[4]; void** Vtable; U8 Pad10[0x88]; game_stl::WString* Text; };
FIELD(Player_Info_UP,Id,0); FIELD(Player_Info_UP,Vtable,8); FIELD(Player_Info_UP,Text,0x98);
struct Text_Info_UP { game_stl::WString Text; U32 First[4]; U32 Second[4]; };
FIELD(Text_Info_UP,First,0x20); FIELD(Text_Info_UP,Second,0x30);
struct Selection_UP { U8 Pad00[0xa8]; Player_Info_UP** Entries; U8 Padb0[0x11]; U8 Valid; U8 Padc2[2]; I32 Index; U8 Enabled; U8 Padc9[0xcf]; I32 Count; };
FIELD(Selection_UP,Entries,0xa8); FIELD(Selection_UP,Valid,0xc1); FIELD(Selection_UP,Index,0xc4); FIELD(Selection_UP,Enabled,0xc8); FIELD(Selection_UP,Count,0x198);
struct Player_UP { U8 Pad00[0x4c]; I32 Id; U8 Pad50[0x310]; void* Manager; U8 Pad368[0x38]; void* Extra; U8 Pad3a8[0x38]; I32 Counters[7]; I32 Counter; U8 Dirty; };
FIELD(Player_UP,Id,0x4c); FIELD(Player_UP,Manager,0x360); FIELD(Player_UP,Extra,0x3a0); FIELD(Player_UP,Counters,0x3e0); FIELD(Player_UP,Counter,0x3fc); FIELD(Player_UP,Dirty,0x400);
struct Id_Object_UP { U8 Pad00[0x50]; U32 Id; };
FIELD(Id_Object_UP,Id,0x50);
struct Id_List_UP { U8 Pad00[0x48]; game_stl::Vector<U32> Ids; U32 Special; };
FIELD(Id_List_UP,Ids,0x48); FIELD(Id_List_UP,Special,0x60);
} // namespace

namespace leaf {
void Refill_Lua_Array_Pool_UP() { Refill_Lua_Array_Pool_UK(); }
REIMPL_REPLACE(0x140248890,leaf::Refill_Lua_Array_Pool_UP);
// Both recovered draw callees have void declarations.
void Draw_Camera_Group_UP(void* self) {
    auto* p=static_cast<Camera_Owner_UP*>(self);
    if(p->Camera) Refresh_Mode_Cameras_QS(p->Camera);
    Draw_All_Group_Members_UB(p->Group);
}
REIMPL_REPLACE(0x140362c30,leaf::Draw_Camera_Group_UP);
bool Set_Text_Cursor_UP(void* self,U8 enabled) {
 return engine::console::Set_Cursor(self,enabled);
}
REIMPL_REPLACE(0x14007ee80,leaf::Set_Text_Cursor_UP);
// Entry implemented by game/net/connection_manager.cpp.

void Post_Tutorial_Selection_UP(void* self,void* object,I32 player) {
    if(player!=Current_Pointer_Field_4C(::players::Primary_Field<void>())) return;
    Log_Format_JL("TUTORIAL - Unit(s) selected\015\012");
    game_stl::String name;
    Copy_String_Construct(&name,&static_cast<Object_Type_UP*>(object)->Type->Name);
    Dispatch_Or_Queue_Story_Event_TY(self,0x24,nullptr,&name,nullptr);
    if(name.Capacity>=16) game_stl::Deallocate_Bytes(name.Pointer,name.Capacity+1);
}
REIMPL_REPLACE(0x14032f1b0,leaf::Post_Tutorial_Selection_UP);
void Post_Story_Value_UP(void* self,void* object,I32 value) {
    Log_Format_JL("STORY - BASE DESTROYED on planet %s\015\012",static_cast<Object_Type_UP*>(object)->Type->Name.c_str());
    Dispatch_Or_Queue_Story_Event_TY(self,7,nullptr,object,&value);
}
REIMPL_REPLACE(0x140327110,leaf::Post_Story_Value_UP);
UP Format_Object_Name_UP(void* self,void* output) {
    auto* p=static_cast<Name_Owner_UP*>(self);
    if(!p->Object) {
        Assign_String_TA(output,"NULL",4);
        return reinterpret_cast<UP>(output);
    }
    void* type=GameObject_Get_Effective_Type_OV(p->Object);
    return Format_String_UA(output,"GameObject: %8.8X, Type: %s",p->Object,static_cast<Type_Name_UP*>(type)->Name.c_str());
}
REIMPL_REPLACE(0x140581c60,leaf::Format_Object_Name_UP);
U32 Collision_Cell_Index_UP(void* self,const I32* point,I32 layer) {
    auto* p=static_cast<Grid_UP*>(self);
    if(Mode_Kind_UP()!=1) return 0xffffffff;
    Rebuild_Collision_Grid_UB(self);
    if(layer!=0) return 0xffffffff;
    U32* cells=p->Indices[layer];
    const auto& b=p->Bounds;
    if(point[0]<b.X || point[0]>=static_cast<I32>(U32(b.X)+U32(b.Width)) || point[1]<b.Y || point[1]>=static_cast<I32>(U32(b.Y)+U32(b.Height))) return 0xffffffff;
    U32 index=(U32(point[1])-U32(b.Y))*U32(p->Stride)-U32(b.X)+U32(point[0]);
    return cells[index];
}
REIMPL_REPLACE(0x14050e6c0,leaf::Collision_Cell_Index_UP);
U32 Collision_Cell_Value_UP(void* self,const I32* point,I32 object,I32 layer) {
    auto* p=static_cast<Grid_UP*>(self);
    if(Mode_Kind_UP()!=1) return 0xffffffff;
    Rebuild_Collision_Grid_UB(self);
    if(object==-1 || layer!=0) return 0xffffffff;
    if(!reimpl::original<bool(*)(const Rect_UP*,const I32*)>(0x14050e5e0)(&p->Bounds,point)) return 0xffffffff;
    U32 index=(U32(point[1])-U32(p->Bounds.Y))*U32(p->Stride)-U32(p->Bounds.X)+U32(point[0]);
    return p->Tables[layer]->Cells[p->Indices[layer][index]].Value;
}
REIMPL_REPLACE(0x14050ead0,leaf::Collision_Cell_Value_UP);
void Remove_Lobby_Player_UP(void* self,void* key) {
    void* manager=engine::steam::Get_Connection();
    reimpl::original<void(*)(void*,void*)>(0x14006a230)(manager,key);
    auto* p=static_cast<Lobby_UP*>(self);
    if(!p->Active) return;
    auto* end=p->Players.Last;
    auto* item=p->Players.First;
    while(item!=end && item->Key!=key) ++item;
    if(item==end) return;
    for(auto* next=item+1;next!=end;++next) Move_Player_Options_UD(next-1,next);
    Destroy_Internet_Player_KO(p->Players.Last-1);
    --p->Players.Last;
    Update_Sum_Of_Spans_Div_472(self);
}
REIMPL_REPLACE(0x140073e40,leaf::Remove_Lobby_Player_UP);
U32 Get_Selected_Player_UP(void* self,void* text,void* first,void* second,UP* extra) {
    auto* p=static_cast<Selection_UP*>(self);
    if(p->Enabled && p->Count>0 && p->Index>=0 && p->Valid) {
        auto* item=p->Entries[p->Index];
        Assign_Wide_String_TX(text,item->Text);
        if(first) std::memcpy(first,static_cast<Text_Info_UP*>(static_cast<void*>(item->Text))->First,16);
        if(second) std::memcpy(second,static_cast<Text_Info_UP*>(static_cast<void*>(item->Text))->Second,16);
        // signature from call site 0x1401cea41: rcx = embedded object +8; rdx is vtable scratch; rax result.
        if(extra) *extra=Slot_UP<UP(*)(void*)>(&item->Vtable,18)(&item->Vtable);
        return item->Id;
    }
    auto* out=static_cast<game_stl::WString*>(text); out->Size=0;
    if(out->Capacity>=8) out->Pointer[0]=0; else out->Buffer[0]=0;
    return 0xffffffff;
}
REIMPL_REPLACE(0x1401ce9b0,leaf::Get_Selected_Player_UP);
void Initialize_Player_Mode_UP(void* self,void* mode) {
    auto* p=static_cast<Player_UP*>(self);
    if(p->Manager) Add_Tactical_Manager_TZ(p->Manager,mode);
    // signature from call sites 0x140285787/0x1402857b8: only rcx is defined, AL / EAX read.
    if(Slot_UP<bool(*)(void*)>(mode,30)(mode)) {
        p->Extra=engine::players::credits::Replace(p->Extra,p->Id);
    }
    I32 kind=Slot_UP<I32(*)(void*)>(mode,28)(mode);
    p->Counters[kind]=0x5a; p->Counter=0; p->Dirty=1;
}
REIMPL_REPLACE(0x140285760,leaf::Initialize_Player_Mode_UP);
void Notify_Filtered_Events_UP(void* self,void* argument) {
    auto* p=static_cast<Event_Owner_UP*>(self); auto* set=p->Set;
    for(auto** i=set->First;i!=set->Last;++i) {
        auto* event=*i;
        if(event && static_cast<U8>(Check_Mode_Filter_PN(self,event,nullptr)) && static_cast<U32>(Query_Event_State_UB(self,event))==1) {
            // signature from call site 0x14037bd1b: rcx event, rdx owner object, r8 entry argument; return ignored (slot 13).
            Slot_UP<void(*)(void*,void*,void*)>(event,13)(event,p->Object,argument);
        }
    }
}
REIMPL_REPLACE(0x14037bcb0,leaf::Notify_Filtered_Events_UP);
I32 Count_Matching_Events_UP(void* self,I32 kind,void* argument) {
    auto* p=static_cast<Event_Owner_UP*>(self);
    if(!p->Object || !p->Set) return 0;
    I32 count=0; auto* set=p->Set;
    for(auto** i=set->First;i!=set->Last;++i) {
        auto* e=*i;
        if(!e || e->Kind!=kind || static_cast<U32>(Query_Event_State_UB(self,e))!=1) continue;
        // signature from call site 0x14037bfd1: rcx event, rdx owner object, r8 argument; AL tested (slot 5).
        if(!argument || (Slot_UP<bool(*)(void*,void*,void*)>(e,5)(e,p->Object,argument) && Is_Faction_Compatible_PJ(p->Object,e))) ++count;
    }
    return count;
}
REIMPL_REPLACE(0x14037bf50,leaf::Count_Matching_Events_UP);
UP Dispatch_Named_Event_UP(void* self,const char* name,void* argument,UP pass_r9) {
    auto* p=static_cast<Event_Owner_UP*>(self);
    if(!name) return 0;
    U32 hash=crc32_bytes_Entry(name,static_cast<U32>(std::strlen(name)),0);
    if(!hash) return 0;
    auto* set=p->Set;
    for(auto** i=set->First;i!=set->Last;++i) {
        auto* e=*i;
        if(!e || e->Hash!=hash) continue;
        if(!static_cast<U8>(Check_Mode_Filter_PN(self,e,nullptr)) || static_cast<U32>(Query_Event_State_UB(self,e))!=1 || (p->Object && !Is_Faction_Compatible_PJ(p->Object,e))) return 0;
        // signature from call site 0x14037c512: tail slot 5, rcx event, rdx owner, r8 argument; r9 is volatile after prior calls (rule 9).
        (void)pass_r9;
        return Slot_UP<UP(*)(void*,void*,void*,UP)>(e,5)(e,p->Object,argument,0);
    }
    return 0;
}
REIMPL_REPLACE(0x14037c430,leaf::Dispatch_Named_Event_UP);
bool Activate_Pending_Events_UP(void* self,void* argument) {
    auto* p=static_cast<Event_Owner_UP*>(self);
    if(!p->Object || !p->Set || !p->Pending) return false;
    p->Pending=0; auto* set=p->Set;
    for(auto** i=set->First;i!=set->Last;++i) {
        auto* e=*i;
        if(!e || !static_cast<U8>(Check_Mode_Filter_PN(self,e,nullptr)) || static_cast<U32>(Query_Event_State_UB(self,e))!=1) continue;
        // signature from call sites 0x14037d884/891: rcx event, EAX signed count (slot 3).
        if(Slot_UP<I32(*)(void*)>(e,3)(e)>0) {
            I32 count=Slot_UP<I32(*)(void*)>(e,3)(e);
            if(count>0) {
                auto* mode=*engine::modes::Manager_Field<Mode_UP*,0x38>();
                I32 frame=mode ? mode->Frame : 0; if(frame<0) frame=0;
                I32 value=foundation::random_integer(engine::simulation::Random_State_Field<U32>(),frame,static_cast<I32>(U32(frame)+U32(count)));
                Set_Event_Value_UB(self,e,static_cast<U32>(value));
            }
        }
        // signature from call site 0x14037d8d9: rcx event, rdx owner object, r8 entry argument; return ignored (slot 17).
        Slot_UP<void(*)(void*,void*,void*)>(e,17)(e,p->Object,argument);
    }
    return true;
}
REIMPL_REPLACE(0x14037d7f0,leaf::Activate_Pending_Events_UP);
bool Query_Events_UP(void* self,void* argument) {
    auto* p=static_cast<Event_Owner_UP*>(self);
    if(!p->Object || !p->Set) return false;
    struct Signal_Object { U8 Pad00[0x38]; U8 Signal[0x2fd]; U8 Marker; };
    static_assert(offsetof(Signal_Object,Signal)==0x38); static_assert(offsetof(Signal_Object,Marker)==0x335);
    auto* a=static_cast<Signal_Object*>(argument);
    if(a && a->Marker!=0xff) {
        void* generator=engine::signals::Get_Dispatcher();
        Attach_Signal_If_Present_QP(generator,a->Signal,self,0xe);
    }
    if(p->Pending==1) return false;
    I32 count=0; auto* set=p->Set;
    for(auto** i=set->First;i!=set->Last;++i) {
        auto* e=*i;
        // signature from call site 0x14037ced5: rcx event, rdx owner object, r8 argument; AL tested (slot 18).
        if(e && static_cast<U32>(Query_Event_State_UB(self,e))==1 && Slot_UP<bool(*)(void*,void*,void*)>(e,18)(e,p->Object,argument)) ++count;
    }
    return count>0;
}
REIMPL_REPLACE(0x14037ce30,leaf::Query_Events_UP);
} // namespace leaf

namespace {
struct Selection_State_UP { U8 Pad00[0x2188]; std::uint16_t Flags; U8 Pad218a[0x1e]; U8 Notify; U8 Pad21a9[0x627]; void (*Callback)(); };
FIELD(Selection_State_UP,Flags,0x2188); FIELD(Selection_State_UP,Notify,0x21a8); FIELD(Selection_State_UP,Callback,0x27d0);
struct Shadow_UP { U8 Pad00[0x20]; U8 Membership[0x48]; void* First; void* Last; U8 Pad88[8]; };
FIELD(Shadow_UP,Membership,0x20); FIELD(Shadow_UP,First,0x68); FIELD(Shadow_UP,Last,0x70); static_assert(sizeof(Shadow_UP)==0x80);
template<class T> struct Dynamic_UP { void* Vtable; T* Data; I32 Count; U32 Capacity; };
static_assert(sizeof(Dynamic_UP<void*>)==0x18);
FIELD(Dynamic_UP<void*>,Data,8); FIELD(Dynamic_UP<void*>,Count,0x10); FIELD(Dynamic_UP<void*>,Capacity,0x14);
I32 Capacity_UP(U32 value) { return static_cast<I32>(value<<1)>>1; }
struct Path_Owner_UP { game_stl::Vector<void*> First; U8 Pad18[0x48]; U8 Owned; U8 Pad61[0x17]; game_stl::Vector<void*> Paths; game_stl::Vector<U32> Indices; };
FIELD(Path_Owner_UP,First,0); FIELD(Path_Owner_UP,Owned,0x60); FIELD(Path_Owner_UP,Paths,0x78); FIELD(Path_Owner_UP,Indices,0x90);
struct Waypoint_Owner_UP { U8 Pad00[0x8e8]; game_stl::Vector<void*> Waypoints; game_stl::Vector<void*> References; };
FIELD(Waypoint_Owner_UP,Waypoints,0x8e8); FIELD(Waypoint_Owner_UP,References,0x900);
struct Grid_Arrays_UP { U8 Pad00[8]; game_stl::Vector<void*> Objects; U8 Pad20[0x60]; game_stl::Vector<U32> Values; U8 Bits[0x20]; game_stl::Vector<U32> Counts; };
FIELD(Grid_Arrays_UP,Objects,8); FIELD(Grid_Arrays_UP,Values,0x80); FIELD(Grid_Arrays_UP,Bits,0x98); FIELD(Grid_Arrays_UP,Counts,0xb8);
struct Network_Profile_UP { U8 Pad00[0x20]; game_stl::WString Name; U8 Pad40[0x30]; U8 Key[0x56]; U8 Changed; };
FIELD(Network_Profile_UP,Name,0x20); FIELD(Network_Profile_UP,Key,0x70); FIELD(Network_Profile_UP,Changed,0xc6);
struct Profile_Owner_UP { U8 Pad00[0x30]; I32 State; U8 Pad34[4]; game_stl::WString Name; U8 Pad58[0x1c0]; U32 Sequence; U32 Id; };
FIELD(Profile_Owner_UP,State,0x30); FIELD(Profile_Owner_UP,Name,0x38); FIELD(Profile_Owner_UP,Sequence,0x218); FIELD(Profile_Owner_UP,Id,0x21c);
struct Packet_UP { BitStreamClass Stream; };
struct Packet_Fields_UP { U8 Pad00[0x78]; U32 Kind; U8 Pad7c[4]; U32 Sequence; };
FIELD(Packet_Fields_UP,Kind,0x78); FIELD(Packet_Fields_UP,Sequence,0x80);
struct Collision_Type_UP { U8 Pad00[0x169c]; U32 Category; };
FIELD(Collision_Type_UP,Category,0x169c);
struct Collision_Object_UP { U8 Pad00[0x50]; U32 Owner; U8 Pad54[0x244]; Collision_Type_UP* Type; };
FIELD(Collision_Object_UP,Owner,0x50); FIELD(Collision_Object_UP,Type,0x298);
struct Collision_Entry_UP { U8 Pad00[0x7c]; U32 Owner; };
FIELD(Collision_Entry_UP,Owner,0x7c);
struct Key32_UP { U8 Bytes[0x20]; }; static_assert(sizeof(Key32_UP)==0x20);
struct Modifier_UP { U8 Pad00[0xc]; I32 Owner; U8 Pad10[8]; Key32_UP First; Key32_UP Second; U8 Pad58[8]; Key32_UP Third; };
FIELD(Modifier_UP,Owner,0xc); FIELD(Modifier_UP,First,0x18); FIELD(Modifier_UP,Second,0x38); FIELD(Modifier_UP,Third,0x60);
struct Modifier_Owner_UP { U8 Pad00[0x184]; I32 Index; U8 Pad188[8]; void* Filter; U8 All_Owners; };
FIELD(Modifier_Owner_UP,Index,0x184); FIELD(Modifier_Owner_UP,Filter,0x190); FIELD(Modifier_Owner_UP,All_Owners,0x198);
struct Owner_Id_UP { U8 Pad00[0x58]; U32 Owner; };
FIELD(Owner_Id_UP,Owner,0x58);
struct Effect_Type_UP { U8 Pad00[0x1290]; I32 Key; };
FIELD(Effect_Type_UP,Key,0x1290);
struct Effect_Command_UP { U8 Pad00[0xc]; I32 Kind; Effect_Type_UP* Type; };
FIELD(Effect_Command_UP,Kind,0xc); FIELD(Effect_Command_UP,Type,0x10);
struct Effect_Sets_UP { Key32_UP First; Key32_UP Second; };
FIELD(Effect_Sets_UP,First,0); FIELD(Effect_Sets_UP,Second,0x20);
struct Effect_Holder_UP { U8 Pad00[0x138]; Effect_Sets_UP* Sets; };
FIELD(Effect_Holder_UP,Sets,0x138);
struct Effect_State_UP { U8 Pad00[8]; I32 Kind; };
FIELD(Effect_State_UP,Kind,8);
struct Effect_Object_UP { U8 Pad00[0xf0]; Effect_Holder_UP* Holder; U8 Padf8[0xb0]; Effect_State_UP* State; U8 Pad1b0[0x1f2]; U8 Flags; };
FIELD(Effect_Object_UP,Holder,0xf0); FIELD(Effect_Object_UP,State,0x1a8); FIELD(Effect_Object_UP,Flags,0x3a2);
struct Lua_Name_UP { U8 Pad00[0x68]; game_stl::String Name; };
FIELD(Lua_Name_UP,Name,0x68);
struct Tls_UP { U8 Pad00[0xd4]; I32 Epoch; }; FIELD(Tls_UP,Epoch,0xd4);
} // namespace
namespace leaf {
void Clear_Selection_Notify_UP(void* self,UP pass_rdx,UP pass_r8,UP pass_r9) {
    (void)pass_rdx; auto* p=static_cast<Selection_State_UP*>(self); p->Flags=0;
    Select_Component_UC(self,nullptr,pass_r8,pass_r9);
    auto callback=p->Callback;
    // signature from call site 0x1402e77ae: no argument registers are defined after Select_Component; result ignored.
    if(callback && p->Notify) { callback(); p->Notify=0; }
}
REIMPL_REPLACE(0x1402e7780,leaf::Clear_Selection_Notify_UP);

void Clear_Terrain_Shadows_UP() { engine::graphics::Clear_Shadow_Batches(); }
void Destroy_Path_Storage_UP(void* self) {
    auto* p=static_cast<Path_Owner_UP*>(self);
    if(p->Owned) {
        for(U32 i=0;i<p->Paths.size();++i) {
            void* path=p->Paths.First[i];
            if(path) { static_cast<LocomotorSubObject*>(path)->LocomotorSubObject::~LocomotorSubObject(); game_stl::Game_Delete(path,0x48); }
        }
        Resize_Qwords_Zero_TY(&p->Paths,0);
    }
    if(p->Indices.First) game_stl::Free_Storage(&p->Indices);
    if(p->Paths.First) game_stl::Free_Storage(&p->Paths);
    if(p->First.First) game_stl::Free_Storage(&p->First);
}
REIMPL_REPLACE(0x140440d90,leaf::Destroy_Path_Storage_UP);
void Clear_Waypoint_References_UP(void* self,UP pass_rdx,UP pass_r8,UP pass_r9) {
    (void)pass_rdx; auto* p=static_cast<Waypoint_Owner_UP*>(self);
    for(U32 i=0;i<p->Waypoints.size();++i) {
        void* waypoint=p->Waypoints.First[i];
        if(waypoint) { Destroy_Waypoint_Holder_PE(waypoint); game_stl::Game_Delete(waypoint,0x18); }
    }
    U64 old_count=p->Waypoints.size();
    if(old_count) p->Waypoints.Last=p->Waypoints.First;
    void* mode=*engine::modes::Manager_Field<void*,0x38>(); void* manager=nullptr;
    // signature from call site 0x14003e954: rcx mode, rdx retains the defined array base, r8 retains its element count; RAX manager (slot 32).
    if(mode) manager=Slot_UP<void*(*)(void*,void*,U64)>(mode,32)(mode,p->Waypoints.First,old_count);
    for(U32 i=0;i<p->References.size();++i) {
        // signature from call site 0x14003e98f: rcx manager, rdx reference; return ignored (slot 6).
        if(manager) Slot_UP<void(*)(void*,void*)>(manager,6)(manager,p->References.First[i]);
    }
    (void)pass_r8; (void)pass_r9;
    Resize_Reference_Vector_TX(&p->References,0,0,0);
}
REIMPL_REPLACE(0x14003e8b0,leaf::Clear_Waypoint_References_UP);
void Resize_Grid_Arrays_UP(void* self) {
    auto* p=static_cast<Grid_Arrays_UP*>(self); U64 count=static_cast<U32>(p->Objects.size()); U32 zero=0;
    U64 old=p->Values.size();
    if(count<old) p->Values.Last=p->Values.First+count;
    else if(count>old) {
        if(count>p->Values.capacity()) Grow_Fill_Dword_Vector_TD(&p->Values,count,&zero);
        else p->Values.Last=leaf::Fill_Dwords_IK(&p->Values,p->Values.Last,count-old,&zero);
    }
    Resize_Bit_Vector_UB(p->Bits,count,0);
    old=p->Counts.size();
    if(count<old) p->Counts.Last=p->Counts.First+count;
    else if(count>old) {
        if(count>p->Counts.capacity()) Grow_Filled_Dwords_ST(&p->Counts,count,&zero);
        else { U64 bytes=(count-old)*4; std::memset(p->Counts.Last,0,bytes); p->Counts.Last+=count-old; }
    }
}
REIMPL_REPLACE(0x14067cc40,leaf::Resize_Grid_Arrays_UP);
void Copy_Object_Ids_UP(void* self,void* input,void* object) {
    auto* p=static_cast<Id_List_UP*>(self); auto* source=static_cast<game_stl::Vector<Id_Object_UP*>*>(input);
    Resize_Zero_Dwords_UA(&p->Ids,static_cast<U32>(source->size()));
    for(U32 i=0;i<p->Ids.size();++i) { auto* entry=i<source->size()?source->First[i]:nullptr; p->Ids.First[i]=entry->Id; }
    if(object) {
        // signature from call site 0x1403c4acc: rcx object, edx=4; RAX queried interface (slot 2).
        void* component=Slot_UP<void*(*)(void*,U32)>(object,2)(object,4);
        if(component) {
            void* entry=reimpl::original<void*(*)(void*,void*)>(0x140432c50)(component,object);  // reads rdx only (0x1403c4ad4)
            if(entry) p->Special=static_cast<Id_Object_UP*>(entry)->Id;
        }
    }
}
REIMPL_REPLACE(0x1403c4a30,leaf::Copy_Object_Ids_UP);
bool Is_Collision_Compatible_UP(void* self,void* object,void* target) {
    if(!object || !target) return false;
    // signature from call site 0x140683600: rcx object, edx=1; RAX component (slot 2).
    void* component=Slot_UP<void*(*)(void*,U32)>(object,2)(object,1);
    if(!component) return false;
    // signature from call site 0x140683612: rcx component, rdx is vtable scratch; EAX tested (slot 49).
    if(Slot_UP<I32(*)(void*)>(component,49)(component)) {
        void* mode=*engine::modes::Manager_Field<void*,0x38>();
        // signature from call site 0x14068362a: only rcx defined after previous call; RAX manager (slot 70).
        void* manager=Slot_UP<void*(*)(void*)>(mode,70)(mode);
        if(manager) {
            game_stl::Vector<void*> entries{};
            Find_Colliding_Entries_UN(manager,0,object,&entries);
            for(U32 i=0;i<entries.size();++i) {
                void* entry=entries.First[i];
                if(!entry || entry==self) continue;
                // signature from call site 0x14068368a: rcx entry only; EAX signed kind (slot 9).
                I32 kind=Slot_UP<I32(*)(void*)>(entry,9)(entry);
                if(kind==2 || (kind==3 && static_cast<Collision_Entry_UP*>(entry)->Owner!=static_cast<Collision_Object_UP*>(object)->Owner)) {
                    if(entries.First) game_stl::Deallocate_Bytes(entries.First,entries.capacity()*8);
                    return false;
                }
            }
            if(entries.First) game_stl::Deallocate_Bytes(entries.First,entries.capacity()*8);
        }
    }
    U32 category=static_cast<Collision_Object_UP*>(object)->Type->Category;
    if(category-7>2) return true;
    return static_cast<Collision_Object_UP*>(target)->Type->Category-5>1;
}
REIMPL_REPLACE(0x1406835c0,leaf::Is_Collision_Compatible_UP);
U32 Remove_Owner_Modifiers_UP(void* self,void* object) {
    void* mode=*engine::modes::Manager_Field<void*,0x38>(); if(!mode) return 0;
    // signature from call site 0x140704701: rcx mode, rdx entry object; RAX manager (slot 40).
    void* manager=Slot_UP<void*(*)(void*,void*)>(mode,40)(mode,object); if(!manager) return 0;
    auto* p=static_cast<Modifier_Owner_UP*>(self); Key32_UP key;
    Init_Object_Key_From_Name(self,&key,object,0);
    U32 owner=static_cast<Owner_Id_UP*>(object)->Owner;
    game_stl::Vector<Modifier_UP*> entries;
    Collect_List_Entries_By_Owner_CS(manager,&entries,p->Filter,owner);
    U8 removed=0;
    for(auto** i=entries.First;i!=entries.Last;++i) {
        auto* entry=*i;
        if(entry && (p->All_Owners || static_cast<U32>(entry->Owner)==owner)) {
            removed=static_cast<U8>(removed | static_cast<U8>(Remove_Matching_Keys_TZ(&entry->First,&key,&p->Index)));
            removed=static_cast<U8>(removed | static_cast<U8>(Remove_Matching_Keys_TZ(&entry->Second,&key,&p->Index)));
            removed=static_cast<U8>(removed | static_cast<U8>(Remove_Matching_Keys_TZ(&entry->Third,&key,&p->Index)));
        }
    }
    if(entries.First) { game_stl::Free_Storage(&entries); }
    Clear_Object_Key_Record(&key);
    return removed;
}
REIMPL_REPLACE(0x1407046e0,leaf::Remove_Owner_Modifiers_UP);
void Remove_Surface_Effect_UP(void* self,void* object) {
    auto* command=static_cast<Effect_Command_UP*>(self); auto* p=static_cast<Effect_Object_UP*>(object);
    if(command->Kind!=12 || !(p->Flags&4)) return;
    auto* holder=p->Holder;
    if(holder) {
        Key32_UP key;
        Construct_Persistent_Surface_Key_TZ(self,&key,object,command->Type->Key);
        Erase_Matching_Key_Records_TX(&holder->Sets->First,&key);
        Erase_Matching_Key_Records_TX(&holder->Sets->Second,&key);
        Clear_Object_Key_Record(&key);
    }
    if(p->State && p->State->Kind==5) {
        // Callee is void; sole caller 0x140645020 ignores RAX.
        gameobject::Set_Light_Effect_State(reinterpret_cast<GameObjectClass*>(object),0);
    }
}
REIMPL_REPLACE(0x1405efbe0,leaf::Remove_Surface_Effect_UP);
void Update_Local_Profile_UP(void* self,void* profile,U8 changed) {
    auto* p=static_cast<Profile_Owner_UP*>(self); auto* q=static_cast<Network_Profile_UP*>(profile);
    if(p->State!=2 || p->Name.Size!=q->Name.Size) return;
    if(std::memcmp(p->Name.c_str(),q->Name.c_str(),p->Name.Size*2)) return;
    q->Changed=changed; Copy_Local_Profile_UB(self);
    if(Get_Local_Player_Locked_BQ(self)!=profile) return;
    void* sender=net::Primary_Handler_As<void>(); if(!sender) return;
    auto* packet=static_cast<BitStreamClass*>(Acquire_Packet_PO(net::Primary_Packet_Pool(),0)); if(!packet) return;
    // signature from call site 0x1403331a4: rcx packet, rdx vtable scratch; return ignored (slot 0).
    Slot_UP<void(*)(void*)>(packet,0)(packet);
    auto* fields=static_cast<Packet_Fields_UP*>(static_cast<void*>(packet)); fields->Kind=1;
    U32 sequence=p->Sequence; p->Sequence=sequence+1; fields->Sequence=sequence;
    net::Write_Packet_Filter(net::Packet_Filter(net::PacketFilterId::Kind4),packet);
    packet->Write_Bits(p->Id,32); packet->Write_Bits(15,8);
    packet->Write_Bits(Hash_Six_Byte_Key_RY(q->Key),32); packet->Write_Bits(q->Changed,1);
    Broadcast_And_Remove_Packet_TC(self,packet,sender);
}
REIMPL_REPLACE(0x1403330e0,leaf::Update_Local_Profile_UP);

void Log_Lua_Message_UP(void* self,const char* format,...) {
    if(!format || !engine::lua::Callbacks().Message) return;
    char buffer[0x408]; va_list args; va_start(args,format);
    U64 options=*(&foundation::formatting::Printf_Options());
    foundation::formatting::Narrow(options|1,buffer,0x3ff,format,nullptr,args);
    va_end(args);
    game_stl::String message; message.Pointer=static_cast<char*>(game_stl::Allocate_Bytes(0x2010)); message.Pointer[0]=0; message.Size=0; message.Capacity=0x200f;
    Format_String_UA(&message,"LuaScript: \"%s\", Message: %s",static_cast<Lua_Name_UP*>(self)->Name.c_str(),buffer);
    // signature from call site 0x140248506: rcx formatted text; other registers volatile after formatter, return ignored.
    (engine::lua::Callbacks().Message)(message.c_str());
    game_stl::String newline; newline.Pointer=nullptr; newline.Buffer[0]='\n'; newline.Buffer[1]=0; newline.Size=1; newline.Capacity=15;
    if(message.Capacity-message.Size<1) {
        Grow_String_Append_SW(&message,1,0,&newline,1);
        if(newline.Capacity>=16) game_stl::Deallocate_Bytes(newline.Pointer,newline.Capacity+1);
    } else {
        char* dest=const_cast<char*>(message.c_str()); U64 size=message.Size++; dest[size]='\n'; dest[size+1]=0;
    }
    Send_Debugger_Output_TA(&message,0);
    if(message.Capacity>=16) game_stl::Deallocate_Bytes(message.Pointer,message.Capacity+1);
}
REIMPL_REPLACE(0x140248420,leaf::Log_Lua_Message_UP);
} // namespace leaf

namespace {
struct Record16_UP { U64 First,Second; }; static_assert(sizeof(Record16_UP)==0x10);
struct Internet_Player_UP {
    game_stl::WString Name,Password,Description;
    U32 Value60; U8 Pad64[4]; U64 Handle; U64 Values70[4]; U32 Values90[9]; std::uint16_t Flagsb4; U8 Padb6[2]; U32 Valueb8; U8 Flagsbc[11]; U8 Padc7;
    game_stl::WString Clan,Address; U32 Values108[6]; U8 Clans[0x18]; U32 Value138; U8 Pad13c[4];
    game_stl::Vector<Record16_UP> Records; U32 Values158[3]; U8 Flags164[2]; U8 Pad166[2];
    game_stl::String Text168,Text188; U8 Flags1a8[3]; U8 Pad1ab; U32 Value1ac; U8 Flag1b0; U8 Pad1b1[7]; Dynamic_UP<U64> Points; U32 Values1d0[2];
};
FIELD(Internet_Player_UP,Name,0); FIELD(Internet_Player_UP,Password,0x20); FIELD(Internet_Player_UP,Description,0x40); FIELD(Internet_Player_UP,Value60,0x60); FIELD(Internet_Player_UP,Handle,0x68); FIELD(Internet_Player_UP,Values70,0x70); FIELD(Internet_Player_UP,Values90,0x90); FIELD(Internet_Player_UP,Flagsb4,0xb4); FIELD(Internet_Player_UP,Valueb8,0xb8); FIELD(Internet_Player_UP,Flagsbc,0xbc);
FIELD(Internet_Player_UP,Clan,0xc8); FIELD(Internet_Player_UP,Address,0xe8); FIELD(Internet_Player_UP,Values108,0x108); FIELD(Internet_Player_UP,Clans,0x120); FIELD(Internet_Player_UP,Value138,0x138); FIELD(Internet_Player_UP,Records,0x140); FIELD(Internet_Player_UP,Values158,0x158); FIELD(Internet_Player_UP,Flags164,0x164); FIELD(Internet_Player_UP,Text168,0x168); FIELD(Internet_Player_UP,Text188,0x188); FIELD(Internet_Player_UP,Flags1a8,0x1a8); FIELD(Internet_Player_UP,Value1ac,0x1ac); FIELD(Internet_Player_UP,Flag1b0,0x1b0); FIELD(Internet_Player_UP,Points,0x1b8); FIELD(Internet_Player_UP,Values1d0,0x1d0); static_assert(sizeof(Internet_Player_UP)==0x1d8);

struct Icon_Style_UP { void* Owner; U64 Zeros[4]; U32 Value; I32 Percent; U64 Scale; U32 Value38; U8 Pad3c[4]; U64 Extra; U8 Enabled; U8 Pad49[7]; };
FIELD(Icon_Style_UP,Owner,0); FIELD(Icon_Style_UP,Zeros,8); FIELD(Icon_Style_UP,Value,0x28); FIELD(Icon_Style_UP,Percent,0x2c); FIELD(Icon_Style_UP,Scale,0x30); FIELD(Icon_Style_UP,Value38,0x38); FIELD(Icon_Style_UP,Extra,0x40); FIELD(Icon_Style_UP,Enabled,0x48); static_assert(sizeof(Icon_Style_UP)==0x50);
struct Icon_Type_UP { U8 Pad00[0x310]; U32 First[2]; U32 Second[2]; U8 Pad320[0x8c]; float Radius; U8 Pad3b0[0x34]; U8 Flags; };
FIELD(Icon_Type_UP,First,0x310); FIELD(Icon_Type_UP,Second,0x318); FIELD(Icon_Type_UP,Radius,0x3ac); FIELD(Icon_Type_UP,Flags,0x3e4);
// IconComponentClass RTTI 0x140863850; base constructor stores Type +0x80.
struct Icon_UP { U8 Pad00[0x80]; Icon_Type_UP* Type; U8 Pad88[0x40]; U8 Flag; U8 Padc9[0x7f]; Icon_Style_UP Styles[3]; U64 Values238[3]; float Radius; U8 Pad254[4]; U64 Value258; U32 First[2]; U32 Second[2]; U8 Flags; };
FIELD(Icon_UP,Type,0x80); FIELD(Icon_UP,Flag,0xc8); FIELD(Icon_UP,Styles,0x148); FIELD(Icon_UP,Values238,0x238); FIELD(Icon_UP,Radius,0x250); FIELD(Icon_UP,Value258,0x258); FIELD(Icon_UP,First,0x260); FIELD(Icon_UP,Second,0x268); FIELD(Icon_UP,Flags,0x270);
struct Pending_Request_UP { U8 Active; U8 Pad01[3]; I32 Mode,Index,Id; game_stl::String First,Second; UP Context; game_stl::String Extra; U8 Flag78; U8 Pad79[3]; U32 Value7c; U8 Flag80,Flag81; U8 Pad82[2]; U32 Value84; U8 Pad88; U8 Flag89,Flag8a; };
FIELD(Pending_Request_UP,Active,0); FIELD(Pending_Request_UP,Mode,4); FIELD(Pending_Request_UP,Index,8); FIELD(Pending_Request_UP,Id,0xc); FIELD(Pending_Request_UP,First,0x10); FIELD(Pending_Request_UP,Second,0x30); FIELD(Pending_Request_UP,Context,0x50); FIELD(Pending_Request_UP,Extra,0x58); FIELD(Pending_Request_UP,Flag78,0x78); 
FIELD(Pending_Request_UP,Value7c,0x7c); FIELD(Pending_Request_UP,Flag80,0x80); FIELD(Pending_Request_UP,Flag81,0x81); FIELD(Pending_Request_UP,Value84,0x84); FIELD(Pending_Request_UP,Flag89,0x89); FIELD(Pending_Request_UP,Flag8a,0x8a);
struct Request_Owner_UP { U8 Pad00[0x38]; void* Ready; U8 Pad40[0xb0]; Pending_Request_UP Request; };
FIELD(Request_Owner_UP,Ready,0x38); FIELD(Request_Owner_UP,Request,0xf0);
struct Trade_Value_UP { U8 Pad00[0x48]; U32 Amount; }; FIELD(Trade_Value_UP,Amount,0x48);
struct Trade_Factor_UP { float Scale; U32 Owner; };
FIELD(Trade_Factor_UP,Scale,0); FIELD(Trade_Factor_UP,Owner,4);
struct Trade_Data_UP { U8 Pad00[0x68]; Trade_Factor_UP Factor; }; FIELD(Trade_Data_UP,Factor,0x68);
struct Trade_Object_UP { U8 Pad00[0xb8]; Trade_Data_UP* Data; }; FIELD(Trade_Object_UP,Data,0xb8);
struct Trade_Entry_UP { U8 Pad00[8]; Trade_Value_UP* Value; U8 Pad10[8]; Trade_Object_UP* Object; }; FIELD(Trade_Entry_UP,Value,8); FIELD(Trade_Entry_UP,Object,0x18); static_assert(sizeof(Trade_Entry_UP)==0x20);
struct Trade_Owner_UP { U8 Pad00[0x58]; Trade_Entry_UP* Entries; I32 Count; U8 Pad64[4]; float Scale; U8 Pad6c[0x34]; U8 Modifiers[0x10]; };
FIELD(Trade_Owner_UP,Entries,0x58); FIELD(Trade_Owner_UP,Count,0x60); FIELD(Trade_Owner_UP,Scale,0x68); FIELD(Trade_Owner_UP,Modifiers,0xa0);
struct Trade_Context_UP { U8 Pad00[0x28]; void* Source; }; FIELD(Trade_Context_UP,Source,0x28);
struct Trade_Modifier_UP { U32 Value; I32 Expiration; U32 Text; U8 Pad0c[4]; Key32_UP Key; };
FIELD(Trade_Modifier_UP,Value,0); FIELD(Trade_Modifier_UP,Expiration,4); FIELD(Trade_Modifier_UP,Text,8); FIELD(Trade_Modifier_UP,Key,0x10); static_assert(sizeof(Trade_Modifier_UP)==0x30);
} // namespace
namespace leaf {
void* Copy_Internet_Player_UP(void* self,const void* source) {
    auto* p=static_cast<Internet_Player_UP*>(self); auto* q=static_cast<const Internet_Player_UP*>(source);
    Copy_Construct_WString(&p->Name,&q->Name); Copy_Construct_WString(&p->Password,&q->Password); Copy_Construct_WString(&p->Description,&q->Description);
    p->Value60=q->Value60; p->Handle=q->Handle;
    for(unsigned i=0;i<4;++i) p->Values70[i]=q->Values70[i];
    for(unsigned i=0;i<9;++i) p->Values90[i]=q->Values90[i];
    p->Flagsb4=q->Flagsb4; p->Valueb8=q->Valueb8;
    for(unsigned i=0;i<11;++i) p->Flagsbc[i]=q->Flagsbc[i];
    Copy_Construct_WString(&p->Clan,&q->Clan); Copy_Construct_WString(&p->Address,&q->Address);
    for(unsigned i=0;i<6;++i) p->Values108[i]=q->Values108[i];
    Copy_Clan_Vector_TY(p->Clans,q->Clans); p->Value138=q->Value138;
    p->Records={};
    if(q->Records.First!=q->Records.Last) {
        U64 bytes=reinterpret_cast<UP>(q->Records.Last)-reinterpret_cast<UP>(q->Records.First); U64 count=bytes>>4;
        auto* first=static_cast<Record16_UP*>(Allocate_Count_Records_16_IY(&p->Records,count));
        p->Records.First=first; p->Records.Last=first;
        p->Records.End=reinterpret_cast<Record16_UP*>(reinterpret_cast<UP>(first)+count*16);
        std::memmove(first,q->Records.First,bytes); p->Records.Last=p->Records.End;
    }
    for(unsigned i=0;i<3;++i) p->Values158[i]=q->Values158[i];
    p->Flags164[0]=q->Flags164[0]; p->Flags164[1]=q->Flags164[1];
    Copy_String_Construct(&p->Text168,&q->Text168); Copy_String_Construct(&p->Text188,&q->Text188);
    for(unsigned i=0;i<3;++i) p->Flags1a8[i]=q->Flags1a8[i];
    p->Value1ac=q->Value1ac; p->Flag1b0=q->Flag1b0; DynamicVector_Vector2_Copy_OV(&p->Points,&q->Points);
    p->Values1d0[0]=q->Values1d0[0]; p->Values1d0[1]=q->Values1d0[1]; return self;
}
REIMPL_REPLACE(0x14007ae70,leaf::Copy_Internet_Player_UP);
void Resize_Internet_Players_UP(void* self,U32 requested,U8 set_count,U8 preserve) {
    auto* p=static_cast<Dynamic_UP<Internet_Player_UP>*>(self);
    I32 count=static_cast<I32>(requested);
    if(!requested) reimpl::original<void(*)(void*)>(0x14002cc20)(self);
    else {
        auto* old=p->Data; Internet_Player_UP* data=nullptr;
        if(p->Capacity&0x80000000) {
            HANDLE heap=(*reimpl::at<HANDLE(WINAPI*)()>(reimpl::Import::KERNEL32_GetProcessHeap))();
            U64 bytes=static_cast<U64>(static_cast<std::int64_t>(count))*0x1d8;
            if(!old) data=static_cast<Internet_Player_UP*>((*reimpl::at<LPVOID(WINAPI*)(HANDLE,DWORD,SIZE_T)>(reimpl::Import::KERNEL32_HeapAlloc))(heap,0,bytes));
            else data=static_cast<Internet_Player_UP*>((*reimpl::at<LPVOID(WINAPI*)(HANDLE,DWORD,LPVOID,SIZE_T)>(reimpl::Import::KERNEL32_HeapReAlloc))(heap,0,old,bytes));
        } else {
            U64 n=static_cast<U64>(static_cast<std::int64_t>(count));
            U64 bytes=n>(~U64{0}-8)/0x1d8 ? ~U64{0}:n*0x1d8+8;
            auto* block=static_cast<U64*>(reimpl::call<void*>(0x140769c9c,bytes));
            if(block) {
                *block=n; data=reinterpret_cast<Internet_Player_UP*>(block+1);
                for(U64 i=0;i<n;++i) Construct_Internet_Player_UB(data+i);
            }
            if(old) {
                if(preserve) {
                    I32 copies=Capacity_UP(p->Capacity); if(count<copies) copies=count;
                    for(I32 i=0;i<copies;++i) Assign_Configuration_TR(data+i,p->Data+i);
                }
                if(p->Data) Delete_Internet_Player_PC(p->Data,3);
            }
        }
        p->Data=data; p->Capacity=(p->Capacity&0x80000000)|(requested&0x7fffffff);
        if(!old) p->Count=0; else if(count<p->Count) p->Count=count;
    }
    if(set_count) p->Count=Capacity_UP(p->Capacity);
}
REIMPL_REPLACE(0x14002ced0,leaf::Resize_Internet_Players_UP);
void* Construct_Icon_Component_UP(void* self,void* owner) {
    Construct_Base_Component_UA(self,owner); auto* p=static_cast<Icon_UP*>(self);
    engine::ui::Install_Component_Table(self,engine::ui::Component_Kind::Icon);
    for(auto& style:p->Styles) {
        for(auto& value:style.Zeros) value=0;
        style.Value=0; style.Percent=100; style.Scale=0x3f800000; style.Value38=0; style.Extra=0; style.Enabled=1;
    }
    p->First[0]=p->First[1]=p->Second[0]=p->Second[1]=0; p->Flags&=0x80; p->Flag=0;
    for(auto& value:p->Values238) value=0; p->Value258=0;
    for(auto& style:p->Styles) { style.Owner=self; style.Percent=100; }
    auto* type=p->Type; U8 flag;
    if(type) { for(auto& style:p->Styles) style.Enabled=type->Flags&1; p->Radius=type->Radius; flag=type->Flags>>3; }
    else { p->Radius=0.0f; flag=1; for(auto& style:p->Styles) style.Enabled=1; }
    p->Flags=static_cast<U8>((p->Flags&0x7f)|(flag<<7));
    if(owner) {
        const U32* first=type?type->First:nullptr; p->First[0]=first[0];p->First[1]=first[1];
        type=p->Type;const U32* second=type?type->Second:nullptr;p->Second[0]=second[0];p->Second[1]=second[1];
    } else p->First[0]=p->First[1]=p->Second[0]=p->Second[1]=0;
    return self;
}
REIMPL_REPLACE(0x1403492e0,leaf::Construct_Icon_Component_UP);
bool Set_Pending_Request_UP(void* self,I32 id,I32 mode,I32 index,const void* first,void* second,UP context,const void* extra,U8 flag168,U32 value16c,U8 flag170,U8 flag171,U32 value174,U8 flag179,U8 flag17a) {
    auto* p=static_cast<Request_Owner_UP*>(self); auto* a=static_cast<const game_stl::String*>(first); auto* b=static_cast<game_stl::String*>(second);
    if(id==0x3fffff || U32(mode)-1>1 || index==-1 || !a->Size || !b->Size || p->Request.Active==1 || !p->Ready) { Tidy_String_Member_Entry(second);return false; }
    auto& r=p->Request; Reset_Record_Strings_Entry(&r); r.Active=1;r.Mode=mode;r.Index=index;r.Id=id;
    Assign_String_UA(&r.First,first);Assign_String_UA(&r.Second,second);r.Context=context;
    r.Flag78=flag168;r.Value7c=value16c;r.Flag80=flag170;r.Flag81=flag171;r.Value84=value174;r.Flag89=flag179;r.Flag8a=flag17a;
    if(extra && static_cast<const game_stl::String*>(extra)->Size) Assign_String_UA(&r.Extra,extra);
    *engine::tutorial::Field<U8>(0x1f5)=1;*engine::tutorial::Field<U8>(0x29d)=1;Tidy_String_Member_Entry(second);return true;
}
REIMPL_REPLACE(0x14028bd70,leaf::Set_Pending_Request_UP);
U32 Update_Trade_Route_Modifier_UP(void* self,void* object,void* input,I32* output) {
    if(!object || !input) return 0;
    I32 owner=-1;Update_Production_Modifiers_UK(self,object,&owner);
    auto* p=static_cast<Trade_Owner_UP*>(input); U32 total=0; I32 count=p->Count;
    for(I32 i=0;i<count;++i) {
        auto* route=p->Entries[i].Object;
        if(route && route->Data) {
            auto* factor=&route->Data->Factor;
            if(leaf::Global_Lookup_Flag_And_Positive_Entry(factor,owner) && p->Scale>=1.0f && factor->Scale>=1.0f) total+=p->Entries[i].Value->Amount;
        }
    }
    I32 kind=13; Key32_UP key;
    void* key_source=Key_Init_From_Source(&key,static_cast<Trade_Context_UP*>(self)->Source,6,0);
    auto* values=static_cast<game_stl::Vector<Trade_Modifier_UP>*>(Tree_Vector_Value_TA(p->Modifiers,&kind));
    if(values->capacity()<16) Rebuild_Key_Vector_KQ(values,16);
    // Original .rdata duration at 0x140891814 is -1.0, so expiry is -1; no clock calls are reached.
    auto* entry=values->First;
    while(entry!=values->Last && leaf_h::Record_Key_Not_Equal_Raw(&entry->Key,key_source)) ++entry;
    if(entry!=values->Last) {
        entry->Value=total;entry->Expiration=-1;
        entry->Text=crc32_bytes_Entry("TEXT_TOOLTIP_TRADE_ROUTES",25,0);
    } else {
        Trade_Modifier_UP value;value.Value=total;value.Expiration=-1;
        Copy_Object_Key_Record_Entry(&value.Key,key_source);
        value.Text=crc32_bytes_Entry("TEXT_TOOLTIP_TRADE_ROUTES",25,0);
        if(values->Last==values->End) Insert_Key_Triple_TE(values,values->Last,&value);
        else { auto* dest=values->Last;dest->Value=value.Value;dest->Expiration=value.Expiration;dest->Text=value.Text;Copy_Object_Key_Record_Entry(&dest->Key,&value.Key);++values->Last; }
        Clear_Object_Key_Record(&value.Key);
    }
    Clear_Object_Key_Record(&key);
    void* compare=engine::modifiers::Int_Greater_Table();void* combine=engine::modifiers::Int_Plus_Table();
    I32 result=Reduce_Int_Modifiers_OV(p->Modifiers,&combine,&compare);
    if(result<0) result=0;else if(result>5) result=5;
    *output=owner;return static_cast<U32>(result);
}
REIMPL_REPLACE(0x1403f6df0,leaf::Update_Trade_Route_Modifier_UP);
} // namespace leaf

namespace {
// Owner +0x310 contains nested DynamicVectorClass<string>; each element is 0x18 bytes.
struct Nested_Strings_UP { U8 Pad00[0x310]; Dynamic_UP<Dynamic_UP<game_stl::String>> Rows; };
FIELD(Nested_Strings_UP,Rows,0x310);
struct String_Array_Header_UP { U64 Count; game_stl::String First; };
FIELD(String_Array_Header_UP,Count,0); FIELD(String_Array_Header_UP,First,8);
game_stl::String* Allocate_Strings_UP(I32 count) {
    U64 n=static_cast<U64>(static_cast<std::int64_t>(count));
    U64 bytes=n>(~U64{0}-8)/32?~U64{0}:n*32+8;
    auto* block=static_cast<String_Array_Header_UP*>(reimpl::call<void*>(0x140769c9c,bytes));
    if(!block) return nullptr;
    block->Count=n; auto* data=&block->First;
    for(U64 i=0;i<n;++i) { data[i].Pointer=nullptr; game_stl::Construct_Empty(data+i); }
    return data;
}
void Delete_String_Array_UP(game_stl::String* data) {
    auto* header=reinterpret_cast<String_Array_Header_UP*>(reinterpret_cast<UP>(data)-offsetof(String_Array_Header_UP,First));
    U64 count=header->Count;
    while(count) game_stl::Tidy(data+--count);
    reimpl::call<void>(0x140769ca4,header,header->Count*32+8);
}
} // namespace
namespace leaf {
void Append_Nested_Strings_UP(void* self,void* source) {engine::story::Append_Event_Prerequisites(self,source);}
REIMPL_REPLACE(0x140451330,leaf::Append_Nested_Strings_UP);
} // namespace leaf
