#include "game/application/tactical_controls.hpp"
#include "game/render/frame_lifecycle.hpp"
#include "game/modes/mode_vectors.hpp"
#include "game/production/pending_records.hpp"
#include "game/players/control_source_query.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/foundation/story_flags.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/application/development_session.hpp"
#include "game/ability/ability_runtime.hpp"
#include "game/audio/sfx_conversation.hpp"
#include "game/audio/speech_database.hpp"
#include "game/config/game_constants.hpp"
#include "game/production/construction_record.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/modes/manager.hpp"
#include "game/modes/mode_vectors.hpp"
#include "game/events/queue.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/audio/audio_constants.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/render/render_state.hpp"
#include "game/render/window_activity.hpp"
#include "game/render/window_platform.hpp"
#include "game/render/window_state.hpp"
#include "game/render/device_cache.hpp"
#include "game/render/device_state.hpp"
#include "game/localization/database.hpp"
#include "game/players/registry_access.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include "game/leaf/leaf_zo/leaf_api_zo.hpp"
#include "game/leaf/leaf_yi/leaf_api_yi.hpp"
#include "game/leaf/leaf_py/leaf_api_py.hpp"
#include "game/leaf/leaf_ze/leaf_api_ze.hpp"
#include "game/leaf/leaf_zg/leaf_api_zg.hpp"
#include "game/leaf/leaf_nv/leaf_api_nv.hpp"
#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
#include "game/leaf/leaf_nt/leaf_api_nt.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_uq/leaf_api_uq.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/chunk/chunk_writer.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/statics/msvc_stl.hpp"
#include <windows.h>
#include <cstddef>
#include <cstring>
#include <cmath>
#include <d3d9.h>
#include "game/leaf/leaf_bm/leaf_api_bm.hpp"
#include "game/leaf/leaf_bn/leaf_api_bn.hpp"
#include "game/leaf/leaf_os/leaf_api_os.hpp"
#include "game/leaf/leaf_oy/leaf_api_oy.hpp"
#include "game/leaf/leaf_yg/leaf_api_yg.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_la/leaf_api_la.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_ky/leaf_api_ky.hpp"
#include "game/leaf/leaf_bb/leaf_api_bb.hpp"
#include "game/leaf/leaf_zc/leaf_api_zc.hpp"
#include "game/leaf/leaf_zd/leaf_api_zd.hpp"
#include "game/leaf/leaf_pf/leaf_api_pf.hpp"
#include "game/leaf/leaf_sd/leaf_api_sd.hpp"
#include "game/leaf/leaf_sl/leaf_api_sl.hpp"
#include "game/leaf/leaf_xt/leaf_api_xt.hpp"
#include "game/leaf/leaf_xj/leaf_api_xj.hpp"
#include "game/leaf/leaf_co/leaf_api_co.hpp"
#include "game/core/debug.hpp"
#include "game/leaf/leaf_zf/leaf_api_zf.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_pq/leaf_api_pq.hpp"
#include "game/leaf/leaf_qj/leaf_api_qj.hpp"
#include "game/leaf/leaf_wd/leaf_api_wd.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/leaf/leaf_is/leaf_api_is.hpp"
#include "game/leaf/leaf_st/leaf_api_st.hpp"
#include "game/leaf/leaf_sa/leaf_api_sa.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_ks/leaf_api_ks.hpp"
#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include "game/leaf/leaf_lh/leaf_api_lh.hpp"
#include "game/leaf/leaf_oq/leaf_api_oq.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_sf/leaf_api_sf.hpp"
#include "game/leaf/leaf_si/leaf_api_si.hpp"
#include "game/leaf/leaf_vm/leaf_api_vm.hpp"
#include "game/leaf/leaf_wk/leaf_api_wk.hpp"
#include "game/leaf/leaf_yw/leaf_api_yw.hpp"

namespace {
// Original names unknown; fields follow the loads/stores in these routines.
struct Particle_Owner_ZO { std::uint8_t Pad[0xd0]; void* Particles; };
static_assert(offsetof(Particle_Owner_ZO, Particles) == 0xd0);
struct Reduction_Ability_ZO {
    std::uint8_t Pad[0x18]; game_stl::String Name;
    std::uint8_t Pad38[4]; std::int32_t Activation;
    std::uint8_t Pad40; std::uint8_t Manual;
    std::uint8_t Pad42[0x1e]; std::uint64_t Categories;
    std::uint8_t Pad68[0x10]; std::int32_t TypeCount;
    std::uint8_t Pad7c[0xfc]; float Reduction;
};
static_assert(offsetof(Reduction_Ability_ZO, Name) == 0x18);
static_assert(offsetof(Reduction_Ability_ZO, Activation) == 0x3c);
static_assert(offsetof(Reduction_Ability_ZO, Manual) == 0x41);
static_assert(offsetof(Reduction_Ability_ZO, Categories) == 0x60);
static_assert(offsetof(Reduction_Ability_ZO, TypeCount) == 0x78);
static_assert(offsetof(Reduction_Ability_ZO, Reduction) == 0x178);
struct Production_Node_ZO { Production_Node_ZO* Next; Production_Node_ZO* Previous; std::uint64_t Key; void* Value; };
static_assert(offsetof(Production_Node_ZO, Previous) == 8);
static_assert(offsetof(Production_Node_ZO, Value) == 0x18);
struct Production_List_ZO { std::uint64_t Unknown; Production_Node_ZO Sentinel; std::uint64_t Unknown28; std::uint32_t Id; };
static_assert(offsetof(Production_List_ZO, Sentinel) == 8);
static_assert(offsetof(Production_List_ZO, Id) == 0x30);
struct Command_Label_ZO { game_stl::String Name; game_stl::WString Text; std::uint32_t State; std::uint8_t Flag; std::uint8_t Pad45[3]; std::uint32_t Value; std::uint8_t Tail[4]; };
static_assert(sizeof(Command_Label_ZO) == 0x50);
static_assert(offsetof(Command_Label_ZO, Text) == 0x20);
static_assert(offsetof(Command_Label_ZO, State) == 0x40);
static_assert(offsetof(Command_Label_ZO, Flag) == 0x44);
static_assert(offsetof(Command_Label_ZO, Value) == 0x48);
struct Command_Labels_ZO { std::uint8_t Pad[0xc0]; Command_Label_ZO* Labels; std::int32_t Count; };
static_assert(offsetof(Command_Labels_ZO, Labels) == 0xc0);
static_assert(offsetof(Command_Labels_ZO, Count) == 0xc8);
struct Positioned_Object_ZO { std::uint8_t Pad[0x84]; float Position[3]; };
static_assert(offsetof(Positioned_Object_ZO, Position) == 0x84);
struct Path_Follower_ZO { std::uint8_t Pad[0x28]; Positioned_Object_ZO* Object; };
static_assert(offsetof(Path_Follower_ZO, Object) == 0x28);
struct Path_Point_ZO { float Position[3]; std::uint8_t Tail[0x28]; };
static_assert(sizeof(Path_Point_ZO) == 0x34);
struct Path_ZO { std::uint8_t Pad[0x18]; game_stl::Vector<Path_Point_ZO> Points; };
static_assert(offsetof(Path_ZO, Points) == 0x18);
struct Terrain_Mode_ZO { std::uint8_t Pad[0x338]; void* Terrain; };
static_assert(offsetof(Terrain_Mode_ZO, Terrain) == 0x338);
struct Movement_Type_ZO { std::uint8_t Pad[0x1b68]; float Height; std::uint8_t Pad1b6c[0x2b8]; float Clearance; };
static_assert(offsetof(Movement_Type_ZO, Height) == 0x1b68);
static_assert(offsetof(Movement_Type_ZO, Clearance) == 0x1e24);
struct Fleet_Type_ZO {
    std::uint8_t Pad[0xf8]; game_stl::String Name;
    std::uint8_t Pad118[0xe98]; void* GalacticSound;
    std::uint8_t Padfb8[0x3f8]; void* SelectableSound;
    std::uint8_t Pad13b8[8]; void* DetectableSound;
};
static_assert(offsetof(Fleet_Type_ZO, Name) == 0xf8);
static_assert(offsetof(Fleet_Type_ZO, GalacticSound) == 0xfb0);
static_assert(offsetof(Fleet_Type_ZO, SelectableSound) == 0x13b0);
static_assert(offsetof(Fleet_Type_ZO, DetectableSound) == 0x13c0);
struct Fleet_Object_ZO { std::uint8_t Pad[0x50]; std::uint32_t Id; std::uint8_t Pad54[4]; std::int32_t Owner; std::uint8_t Pad5c[0x1c]; float Position[3]; std::uint8_t Pad84[0x214]; Fleet_Type_ZO* Type; };
static_assert(offsetof(Fleet_Object_ZO, Id) == 0x50);
static_assert(offsetof(Fleet_Object_ZO, Owner) == 0x58);
static_assert(offsetof(Fleet_Object_ZO, Position) == 0x78);
static_assert(offsetof(Fleet_Object_ZO, Type) == 0x298);
struct Story_Resource_ZO { std::uint8_t Pad[0x640]; game_stl::String Name; };
static_assert(offsetof(Story_Resource_ZO, Name) == 0x640);
struct Story_Node_ZO { Story_Node_ZO *Next,*Previous; std::uint32_t Key; std::uint32_t Pad14; Story_Resource_ZO* Story; };
static_assert(offsetof(Story_Node_ZO, Key) == 0x10);
static_assert(offsetof(Story_Node_ZO, Story) == 0x18);
struct Story_Name_ZO { std::uint32_t Id; std::uint32_t Pad04; game_stl::String Name; };
static_assert(sizeof(Story_Name_ZO) == 0x28);
static_assert(offsetof(Story_Name_ZO, Name) == 8);
struct Story_State_ZO {
    std::uint8_t Pad[0x40]; void* Mode;
    game_stl::Vector<Story_Name_ZO> Names;
    std::uint64_t Unknown60; Story_Node_ZO* Stories;
    std::uint8_t Pad70[0x50]; Command_Label_ZO* Labels;
    std::int32_t LabelCount; std::uint32_t Padcc; std::uint32_t Value;
};
static_assert(offsetof(Story_State_ZO, Mode) == 0x40);
static_assert(offsetof(Story_State_ZO, Names) == 0x48);
static_assert(offsetof(Story_State_ZO, Stories) == 0x68);
static_assert(offsetof(Story_State_ZO, Labels) == 0xc0);
static_assert(offsetof(Story_State_ZO, LabelCount) == 0xc8);
static_assert(offsetof(Story_State_ZO, Value) == 0xd0);
struct Story_Global_Node_ZO { Story_Global_Node_ZO *Next,*Previous; std::uint32_t Key; std::uint8_t Record[0x24]; };
static_assert(offsetof(Story_Global_Node_ZO, Key) == 0x10);
static_assert(offsetof(Story_Global_Node_ZO, Record) == 0x14);
struct Timer_Type_ZO { std::uint8_t Pad[0x2ee4]; float Duration; };
static_assert(offsetof(Timer_Type_ZO, Duration) == 0x2ee4);
struct Command_Timer_ZO { std::uint8_t Pad[0x60]; std::uint8_t Reset; std::uint8_t Pad61[7]; Timer_Type_ZO* Type; std::uint8_t Pad70[0x278]; std::int32_t State; std::uint8_t Pad2ec[4]; std::uint32_t Timer[2]; std::uint8_t Started; };
static_assert(offsetof(Command_Timer_ZO, Reset) == 0x60);
static_assert(offsetof(Command_Timer_ZO, Type) == 0x68);
static_assert(offsetof(Command_Timer_ZO, State) == 0x2e8);
static_assert(offsetof(Command_Timer_ZO, Timer) == 0x2f0);
static_assert(offsetof(Command_Timer_ZO, Started) == 0x2f8);
struct Dword_Array_ZO { void* VTable; std::uint32_t* Data; std::int32_t Count; std::uint32_t Capacity; };
static_assert(offsetof(Dword_Array_ZO, Data) == 8);
static_assert(offsetof(Dword_Array_ZO, Count) == 0x10);
static_assert(offsetof(Dword_Array_ZO, Capacity) == 0x14);
struct Invasion_ZO { std::uint32_t Planet; std::int32_t Attacker,Defender; std::uint32_t Pad0c; Dword_Array_ZO Units; std::uint32_t Flags; std::uint32_t Pad2c; game_stl::String Name; std::uint8_t Option; std::uint8_t Tail[7]; };
static_assert(sizeof(Invasion_ZO) == 0x58);
static_assert(offsetof(Invasion_ZO, Attacker) == 4);
static_assert(offsetof(Invasion_ZO, Defender) == 8);
static_assert(offsetof(Invasion_ZO, Units) == 0x10);
static_assert(offsetof(Invasion_ZO, Flags) == 0x28);
static_assert(offsetof(Invasion_ZO, Name) == 0x30);
static_assert(offsetof(Invasion_ZO, Option) == 0x50);
struct Invasions_ZO { std::uint8_t Pad[0x480]; void* VTable; Invasion_ZO* Data; std::int32_t Count; std::uint32_t Capacity; };
static_assert(offsetof(Invasions_ZO, VTable) == 0x480);
static_assert(offsetof(Invasions_ZO, Data) == 0x488);
static_assert(offsetof(Invasions_ZO, Count) == 0x490);
static_assert(offsetof(Invasions_ZO, Capacity) == 0x494);
struct Planet_Behavior_ZO { std::uint8_t Pad[0x124]; std::int32_t Defender; std::uint8_t Pad128[8]; std::int32_t Invasion; };
static_assert(offsetof(Planet_Behavior_ZO, Defender) == 0x124);
static_assert(offsetof(Planet_Behavior_ZO, Invasion) == 0x130);
struct Planet_ZO { std::uint8_t Pad[0xb8]; Planet_Behavior_ZO* Behavior; std::uint8_t Padc0[0x1d8]; Fleet_Type_ZO* Type; };
static_assert(offsetof(Planet_ZO, Behavior) == 0xb8);
static_assert(offsetof(Planet_ZO, Type) == 0x298);
struct Owner_Value_ZO { std::uint8_t Pad[0xc]; std::int32_t Owner; };
static_assert(offsetof(Owner_Value_ZO, Owner) == 0xc);
struct Player_Sounds_ZO { std::uint8_t Pad[0x640]; void* Invade; std::uint8_t Pad648[8]; void* SpecialInvade; };
static_assert(offsetof(Player_Sounds_ZO, Invade) == 0x640);
static_assert(offsetof(Player_Sounds_ZO, SpecialInvade) == 0x650);
struct Player_ZO { std::uint8_t Pad[0x4c]; std::int32_t Id; std::uint8_t Pad50[0x18]; Player_Sounds_ZO* Sounds; };
static_assert(offsetof(Player_ZO, Id) == 0x4c);
static_assert(offsetof(Player_ZO, Sounds) == 0x68);
struct Event_Type_ZO { void* Name; Event_Type_ZO* Base; };
static_assert(offsetof(Event_Type_ZO, Base) == 8);
struct Build_Event_ZO { std::uint8_t Pad[0x20]; std::int32_t Player,Id; std::uint64_t Unknown28; void* Object; };
static_assert(offsetof(Build_Event_ZO, Player) == 0x20);
static_assert(offsetof(Build_Event_ZO, Id) == 0x24);
static_assert(offsetof(Build_Event_ZO, Object) == 0x30);
struct Build_Queue_ZO { std::uint8_t Pad[0x30]; std::int32_t Count; };
static_assert(offsetof(Build_Queue_ZO, Count) == 0x30);
struct Build_Resource_ZO { std::uint8_t Pad[0xa0]; void* Command; };
static_assert(offsetof(Build_Resource_ZO, Command) == 0xa0);
struct Build_Task_ZO { std::uint8_t Pad[0x20]; void* Type; std::uint8_t Pad28[0x10]; Build_Resource_ZO* Resource; float Cost; };
static_assert(offsetof(Build_Task_ZO, Type) == 0x20);
static_assert(offsetof(Build_Task_ZO, Resource) == 0x38);
static_assert(offsetof(Build_Task_ZO, Cost) == 0x40);
struct Current_Build_ZO { std::uint8_t Pad[0x30]; void* ReleaseInterface; std::uint8_t Pad38[0x70]; std::uint8_t Finished; };
static_assert(offsetof(Current_Build_ZO, ReleaseInterface) == 0x30);
static_assert(offsetof(Current_Build_ZO, Finished) == 0xa8);
struct Planet_Build_Queue_ZO { std::uint8_t Pad[0x10]; Build_Queue_ZO* Queue; Current_Build_ZO* Current; std::int32_t Id; };
static_assert(offsetof(Planet_Build_Queue_ZO, Queue) == 0x10);
static_assert(offsetof(Planet_Build_Queue_ZO, Current) == 0x18);
static_assert(offsetof(Planet_Build_Queue_ZO, Id) == 0x20);
struct Build_Player_ZO { std::uint8_t Pad[0x360]; void* Control; };
static_assert(offsetof(Build_Player_ZO, Control) == 0x360);
struct Build_Control_ZO { std::uint8_t Pad[0x50]; void* Owner; };
static_assert(offsetof(Build_Control_ZO, Owner) == 0x50);
struct Build_Control_Owner_ZO { std::uint8_t Pad[0x38]; void* Listener; };
static_assert(offsetof(Build_Control_Owner_ZO, Listener) == 0x38);
struct Holder_Owner_ZO { std::uint8_t Pad[0x28]; void* Holder; };
static_assert(offsetof(Holder_Owner_ZO, Holder) == 0x28);
struct Retreat_ZO { void* VTable; std::uint8_t Pad08[0x10]; std::int32_t State,Player,Frame,Timeout,Delay; };
static_assert(offsetof(Retreat_ZO, State) == 0x18);
static_assert(offsetof(Retreat_ZO, Player) == 0x1c);
static_assert(offsetof(Retreat_ZO, Frame) == 0x20);
static_assert(offsetof(Retreat_ZO, Timeout) == 0x24);
static_assert(offsetof(Retreat_ZO, Delay) == 0x28);
struct Icon_Type_ZO { std::uint8_t Pad[0x13]; std::uint8_t First; std::uint8_t Pad14[3]; std::uint8_t Second; std::uint8_t Pad18[0x7e]; std::uint8_t ShowChildren; };
static_assert(offsetof(Icon_Type_ZO, First) == 0x13);
static_assert(offsetof(Icon_Type_ZO, Second) == 0x17);
static_assert(offsetof(Icon_Type_ZO, ShowChildren) == 0x96);
struct Icon_Object_ZO;
struct Icon_Group_ZO { std::uint8_t Pad[0x20]; Icon_Object_ZO** Objects; std::int32_t Count; };
static_assert(offsetof(Icon_Group_ZO, Objects) == 0x20);
static_assert(offsetof(Icon_Group_ZO, Count) == 0x28);
struct Icon_Object_ZO { std::uint8_t Pad[0xf8]; Icon_Group_ZO* Group; std::uint8_t Pad100[0x198]; Icon_Type_ZO* Type; std::uint8_t Pad2a0[0x10]; Icon_Object_ZO* Parent; std::uint8_t Pad2b8[0x7f]; std::int8_t Container; std::uint8_t Pad338[0x10]; std::int8_t Visible; };
static_assert(offsetof(Icon_Object_ZO, Group) == 0xf8);
static_assert(offsetof(Icon_Object_ZO, Type) == 0x298);
static_assert(offsetof(Icon_Object_ZO, Parent) == 0x2b0);
static_assert(offsetof(Icon_Object_ZO, Container) == 0x337);
static_assert(offsetof(Icon_Object_ZO, Visible) == 0x348);
struct Icon_Pair_ZO { void* Text; void* Detail; std::uint8_t Stale; std::uint8_t Tail[7]; };
static_assert(sizeof(Icon_Pair_ZO) == 0x18);
static_assert(offsetof(Icon_Pair_ZO, Detail) == 8);
static_assert(offsetof(Icon_Pair_ZO, Stale) == 0x10);
struct Icon_Node_ZO { Icon_Node_ZO *Left,*Parent,*Right; std::uint8_t Color,Nil; std::uint8_t Pad1a[6]; Icon_Object_ZO* Key; Icon_Pair_ZO* Value; };
static_assert(sizeof(Icon_Node_ZO) == 0x30);
static_assert(offsetof(Icon_Node_ZO, Parent) == 8);
static_assert(offsetof(Icon_Node_ZO, Right) == 0x10);
static_assert(offsetof(Icon_Node_ZO, Color) == 0x18);
static_assert(offsetof(Icon_Node_ZO, Nil) == 0x19);
static_assert(offsetof(Icon_Node_ZO, Key) == 0x20);
static_assert(offsetof(Icon_Node_ZO, Value) == 0x28);
struct Icon_Map_ZO { Icon_Node_ZO* Head; std::uint64_t Size; };
static_assert(offsetof(Icon_Map_ZO, Size) == 8);
struct Icon_Pointers_ZO { void* VTable; Icon_Object_ZO** Data; std::int32_t Count; std::uint32_t Capacity; };
static_assert(sizeof(Icon_Pointers_ZO) == 0x18);
static_assert(offsetof(Icon_Pointers_ZO, Data) == 8);
static_assert(offsetof(Icon_Pointers_ZO, Count) == 0x10);
static_assert(offsetof(Icon_Pointers_ZO, Capacity) == 0x14);
struct Icon_Owner_ZO { std::uint8_t Pad[0xfc0]; void* Camera; std::uint8_t Padfc8[0x30]; float Width,Height; std::uint8_t Pad1000[8]; float ScaleX,ScaleY; std::uint8_t Pad1010[0xfe8]; Icon_Map_ZO Map; std::uint8_t Pad2008[0x20]; void** Widget; std::uint8_t Pad2030[0x170]; void* Selected; std::uint8_t Pad21a8[0x4f1]; std::uint8_t Disabled; std::uint8_t Pad269a; std::uint8_t Category; };
static_assert(offsetof(Icon_Owner_ZO, Camera) == 0xfc0);
static_assert(offsetof(Icon_Owner_ZO, Width) == 0xff8);
static_assert(offsetof(Icon_Owner_ZO, Height) == 0xffc);
static_assert(offsetof(Icon_Owner_ZO, ScaleX) == 0x1008);
static_assert(offsetof(Icon_Owner_ZO, ScaleY) == 0x100c);
static_assert(offsetof(Icon_Owner_ZO, Map) == 0x1ff8);
static_assert(offsetof(Icon_Owner_ZO, Widget) == 0x2028);
static_assert(offsetof(Icon_Owner_ZO, Selected) == 0x21a0);
static_assert(offsetof(Icon_Owner_ZO, Disabled) == 0x2699);
static_assert(offsetof(Icon_Owner_ZO, Category) == 0x269b);
struct Icon_Mode_ZO { std::uint8_t Pad[0x18]; void* Registry; };
static_assert(offsetof(Icon_Mode_ZO, Registry) == 0x18);
struct Icon_Registry_ZO { std::uint8_t Pad[0x68]; std::int32_t Count; };
static_assert(offsetof(Icon_Registry_ZO, Count) == 0x68);
struct Icon_Detail_ZO { std::uint8_t Pad[0xc8]; std::uint8_t VectorC8[0x18],VectorE0[0x18]; std::uint8_t Padf8[0x40]; void* Release138; std::uint8_t Pad140[0x48]; void* Release188; std::uint8_t Pad190[0x48]; void* Release1d8; std::uint8_t Pad1e0[0x48]; void* Release228; std::uint8_t Pad230[0x48]; void* Release278; std::uint8_t Pad280[0x48]; void* Release2c8; };
static_assert(offsetof(Icon_Detail_ZO, VectorC8) == 0xc8);
static_assert(offsetof(Icon_Detail_ZO, VectorE0) == 0xe0);
static_assert(offsetof(Icon_Detail_ZO, Release138) == 0x138);
static_assert(offsetof(Icon_Detail_ZO, Release188) == 0x188);
static_assert(offsetof(Icon_Detail_ZO, Release1d8) == 0x1d8);
static_assert(offsetof(Icon_Detail_ZO, Release228) == 0x228);
static_assert(offsetof(Icon_Detail_ZO, Release278) == 0x278);
static_assert(offsetof(Icon_Detail_ZO, Release2c8) == 0x2c8);
struct Widget_Metrics_ZO { std::uint8_t Pad[0x14]; float Scale; std::uint8_t Pad18[0x18]; float Height; };
static_assert(offsetof(Widget_Metrics_ZO, Scale) == 0x14);
static_assert(offsetof(Widget_Metrics_ZO, Height) == 0x30);
Icon_Node_ZO* Next_Icon_Node_ZO(Icon_Node_ZO* node) {
    if (!node->Right->Nil) { node = node->Right; while (!node->Left->Nil) node = node->Left; return node; }
    auto* parent = node->Parent;
    while (!parent->Nil && node == parent->Right) { node = parent; parent = parent->Parent; }
    return parent;
}
void Append_Icon_Pointer_ZO(Icon_Pointers_ZO& vector, Icon_Object_ZO* value) {
    const auto capacity = static_cast<std::int32_t>(vector.Capacity << 1) >> 1;
    if (vector.Count >= capacity) {
        const auto next = static_cast<std::uint32_t>(capacity) + static_cast<std::uint32_t>(capacity/10<10?10:capacity/10);
        if (!next) {
            if (vector.Data) { reimpl::call<void>(0x140769c94,vector.Data,std::uint64_t{0}); vector.Data = nullptr; vector.Capacity &= 0x80000000; vector.Count = 0; }
        } else {
            const auto size = static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int32_t>(next)));
            auto* data = reimpl::call<Icon_Object_ZO**>(0x140769c9c,size>SIZE_MAX/8?SIZE_MAX:size*8);
            if (vector.Data) {
                const auto copy = static_cast<std::int32_t>(next)<capacity?static_cast<std::int32_t>(next):capacity;
                for (std::int32_t i = 0; i < copy; ++i) data[i] = vector.Data[i];
                reimpl::call<void>(0x140769c94,vector.Data,std::uint64_t{0});
            } else vector.Count = 0;
            vector.Data = data;
            vector.Capacity = (vector.Capacity & 0x80000000) | (next & 0x7fffffff);
            if (static_cast<std::int32_t>(next) < vector.Count) vector.Count = static_cast<std::int32_t>(next);
        }
    }
    vector.Data[vector.Count++] = value;
}
}

namespace leaf {
bool Has_Particle_Instances_ZO(void* self) {
    return static_cast<std::int32_t>(Add_Particles_YI(static_cast<Particle_Owner_ZO*>(self)->Particles)) > 0;
}
REIMPL_REPLACE(0x14013c680, leaf::Has_Particle_Instances_ZO);

std::int32_t Recreate_Render_Device_ZO() {
    if(!engine::graphics::frames::Before_Display_Change())return static_cast<std::int32_t>(0x8876086c);
    *engine::graphics::Windowed_Field<std::uint8_t>() = *engine::graphics::Display_Field<std::uint8_t,0x0>();
    Shutdown_Render_Device_PY();
    std::int32_t error = Create_Render_Device_ZE();
    if (error >= 0) return 0;
    if (error != static_cast<std::int32_t>(0x8876017c)) error = static_cast<std::int32_t>(0x8200000c);
    if (!*engine::graphics::Windowed_Field<std::uint8_t>()) {
        *engine::graphics::Windowed_Field<std::uint8_t>() = 1;
        *engine::graphics::Display_Field<std::uint8_t,0x0>() = 1;
        engine::graphics::Switch_Window_Style_And_Menu();
        const auto y = *engine::graphics::Window_Main_Field<std::int32_t,0x14>();
        const auto x = *engine::graphics::Window_Main_Field<std::int32_t,0x10>();
        const auto height = *engine::graphics::Window_Main_Field<std::int32_t,0x1c>() - y;
        const auto width = *engine::graphics::Window_Main_Field<std::int32_t,0x18>() - x;
        // IAT 0x1407fd758 is SetWindowPos (checked against the PE import table).
        (*reimpl::at<BOOL(WINAPI*)(HWND,HWND,int,int,int,int,UINT)>(reimpl::Import::USER32_SetWindowPos))(
            *engine::graphics::Window_Main_Field<HWND,0x0>(), HWND_NOTOPMOST, x, y, width, height, engine::development::Window_Position_Flags(0x40));
    }
    return Display_D3D_Error_NV(error, 1);
}
REIMPL_REPLACE(0x140176560, leaf::Recreate_Render_Device_ZO);

std::int32_t Set_Render_Mode_ZO(std::uint32_t mode) {
    if(!engine::graphics::frames::Before_Display_Change())return static_cast<std::int32_t>(0x8876086c);
    engine::graphics::Enter_Display_Timer();
    if (*engine::graphics::Display_Field<std::uint8_t,0x0>()) *engine::graphics::Display_Field<std::uint32_t,0x34>() = mode;
    else *engine::graphics::Display_Field<std::uint32_t,0x7c>() = mode;
    *engine::graphics::Presentation_Field<std::uint32_t,0x10>() = mode;
    std::int32_t error = 0;
    if (*engine::graphics::Device_Field<void*>()) {
        error = Reset_D3D_Device_ZG();
        if (error < 0) {
            if (error != static_cast<std::int32_t>(0x8876017c)) error = static_cast<std::int32_t>(0x8200000c);
            Display_D3D_Error_NV(error, 1);
        }
    }
    engine::graphics::Leave_Display_Timer();
    return error;
}
REIMPL_REPLACE(0x1401787c0, leaf::Set_Render_Mode_ZO);

std::uintptr_t Validate_Reduce_Production_Time_ZO(void* self) {
    auto result = Validate_Special_Ability_NT(self);
    auto* ability = static_cast<Reduction_Ability_ZO*>(self);
    if (ability->Activation != 3) {
        engine::abilities::Warn("Error: (%s) The only currently supported Activation_Style is Galactic_Automatic.", ability->Name.c_str());
        result = 0; // CODEX_INDIRECT rule 8: popup residual RAX is not a value.
        ability->Activation = 3;
        ability->Manual = 0;
    }
    if (!ability->Categories && ability->TypeCount <= 0) {
        engine::abilities::Warn("Warning: (%s) You should really specify a value for either Applicable_Unit_Categories\012or Applicable_Unit_Types, otherwise this ability won't affect any units at all.", ability->Name.c_str());
        result = 0;
    }
    if (ability->Reduction >= 1.0f) { // 0x1407ffaf8 = 1.0f; unordered takes JB exit.
        engine::abilities::Warn("Error: (%s) Time_Reduction_Percentage must be < 1.0", ability->Name.c_str());
        ability->Reduction = 0.0f;
        result = 0;
    }
    return result;
}
REIMPL_REPLACE(0x14070bc30, leaf::Validate_Reduce_Production_Time_ZO);

std::uint32_t Save_Production_List_ZO(void* self, void* writer) {
    auto* list = static_cast<Production_List_ZO*>(self);
    auto* out = static_cast<ChunkWriterClass*>(writer);
    std::uint32_t id = list->Id;
    std::uint8_t ok = out->Begin_Chunk(0) & 1;
    ok &= static_cast<std::uint8_t>(out->Begin_Micro_Chunk(2));
    ok &= static_cast<std::uint8_t>(out->Write(&id, 4, nullptr));
    ok &= static_cast<std::uint8_t>(out->End_Micro_Chunk());
    void* identity = self;
    ok &= static_cast<std::uint8_t>(out->Begin_Micro_Chunk(1));
    ok &= static_cast<std::uint8_t>(out->Write(&identity, 8, nullptr));
    ok &= static_cast<std::uint8_t>(out->End_Micro_Chunk());
    foundation::note_saved_identity(reinterpret_cast<std::uint64_t>(identity));
    ok &= static_cast<std::uint8_t>(out->End_Chunk());
    for (auto* node = list->Sentinel.Previous; node != &list->Sentinel; node = node->Previous) {
        void* value = node->Value;
        ok &= static_cast<std::uint8_t>(out->Begin_Chunk(3));
        ok &= static_cast<std::uint8_t>(Save_Production_ZE(value, writer));
        ok &= static_cast<std::uint8_t>(out->End_Chunk());
    }
    return ok;
}
REIMPL_REPLACE(0x140725ac0, leaf::Save_Production_List_ZO);

void Rename_Command_Label_ZO(void* self, const void* key, const void* name) {
    auto* owner = static_cast<Command_Labels_ZO*>(self);
    auto* search = static_cast<const game_stl::String*>(key);
    auto* replacement = static_cast<const game_stl::String*>(name);
    const auto count = owner->Count;
    auto* labels = owner->Labels;
    const auto searchCapacity = search->Capacity;
    for (std::int32_t i = 0; i < count; ++i) {
        const char* searchData = searchCapacity >= 16 ? search->Pointer : search->Buffer;
        if (labels[i].Name.Size != search->Size || std::memcmp(labels[i].Name.c_str(), searchData, labels[i].Name.Size)) continue;
        if (&labels[i].Name != replacement) {
            leaf::Assign_String_TA(&labels[i].Name,replacement->c_str(),replacement->Size);
            labels = owner->Labels;
        }
        labels[i].State = 0;
        auto* target = &owner->Labels[i].Text;
        auto* text = static_cast<game_stl::WString*>(Find_Localized_Name_UQ(localization::Master_As<void>(), name, 1));
        if (target != text) reimpl::original<void*(*)(void*,const wchar_t*,std::uint64_t)>(0x1400228a0)(target,text->c_str(),text->Size);
        Rebuild_Objective_Panel_ZG(engine::ui::Command_Bar_At<void,0x140b27f60>(), 0);
        return;
    }
}
REIMPL_REPLACE(0x14032ad10, leaf::Rename_Command_Label_ZO);

void Flash_Matching_Command_ZO(void* self, std::int32_t category, void* type) {
    void* found = nullptr;
    if (category == 1) {
        const std::int32_t ranges[3][2] = {{0x79,0xe0},{0x60,0x69},{0x6a,0x72}};
        for (const auto& range : ranges) {
            for (std::int32_t i = range[0]; i <= range[1]; ++i) {
                auto* command = reinterpret_cast<leaf_c::ParentSlotNode*>(leaf_c::Global_Table72_Value(i));
                if (!command) continue;
                void* object = reinterpret_cast<void*>(leaf_c::Root_Slot(command, 0));
                if (object && GameObject_Get_Effective_Type_OV(object) == type) { found = command; break; }
            }
            if (found) break;
        }
    } else if (category == 2) {
        if (*engine::config::Game_Constants_Field<std::int32_t,0x121f4>() + 9 < 10) return;
        for (std::int32_t i = 10; i <= *engine::config::Game_Constants_Field<std::int32_t,0x121f4>() + 9; ++i) {
            found = reinterpret_cast<void*>(leaf_c::Global_Table72_Value(i));
            if (!found) continue;
            const auto index = static_cast<std::int32_t>(leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(found), 0));
            if (foundation::Type_Directory_Element_As<void>(foundation::Type_Directory_Field<void,0x0>(), index) == type) break;
        }
        // Original also flashes the final non-null command if no type matched.
    } else if (category == 3) {
        found = reimpl::original<void*(*)(void*,std::int32_t,std::int32_t,void*)>(0x1402f4e20)(self,0x109,*engine::config::Game_Constants_Field<std::int32_t,0x121f0>()+0x108,type);
    } else return;
    if (found) Flash_Command_Component_ZE(self,found,1,0.5f,3,nullptr);
}
REIMPL_REPLACE(0x1402f5a50, leaf::Flash_Matching_Command_ZO);



void* Path_Facing_Angles_ZO(void* self, void* output, void* path, const float* position) {
    auto* follower = static_cast<Path_Follower_ZO*>(self);
    float next[3];
    if (!path || !Copy_Next_Path_Point_LA_Entry(path, next)) {
        std::memcpy(output, follower->Object->Position, 12);
        return output;
    }
    void* mode = *engine::modes::Manager_Field<void*,0x38>();
    // Signature from call site 0x14064571f: rcx=mode; EAX is compared as an integer.
    const auto kind = mode ? (*static_cast<std::int32_t(***)(void*)>(mode))[0xe0/8](mode)
                           : *engine::modes::Manager_Field<std::int32_t,0x1c>();
    float projected[3];
    const float* destination = next;
    if (kind == 1) {
        float dx = next[0] - position[0], dy = next[1] - position[1];
        float length = foundation::Square_Root(dx*dx + dy*dy + 0.0f);
        if (length > 0.0f) { const float inverse = 1.0f/length; dx *= inverse; dy *= inverse; }
        void* object = follower->Object;
        float speed = collision::Collision_Type_Speed(GameObject_Get_Effective_Type_OV(object),object);
        mode = *engine::modes::Manager_Field<void*,0x38>();
        projected[0] = dx*speed + position[0];
        projected[1] = dy*speed + position[1];
        if (mode) {
            auto* points = &static_cast<Path_ZO*>(path)->Points;
            auto index = static_cast<std::uint32_t>(points->Last - points->First - 1);
            auto* last = static_cast<float*>(Get_Entry_Clamped(points,index));
            float dz = last[2] - position[2];
            float ax = last[0] - position[0], ay = last[1] - position[1];
            length = foundation::Square_Root(ax*ax + ay*ay + dz*dz);
            object = follower->Object;
            speed = collision::Collision_Type_Speed(GameObject_Get_Effective_Type_OV(object),object);
            projected[2] = speed*dz/length + position[2];
            object = follower->Object;
            const float halfSpeed = collision::Collision_Type_Speed(GameObject_Get_Effective_Type_OV(object),object)*0.5f;
            const float ground = Terrain_Bilinear_Height_CE(static_cast<Terrain_Mode_ZO*>(mode)->Terrain,projected[0],projected[1]);
            const float above = position[2] - ground;
            const float height = static_cast<Movement_Type_ZO*>(GameObject_Get_Effective_Type_OV(follower->Object))->Height;
            if (ground + height > projected[2]) {
                if (height > above) {
                    const float difference = height-above;
                    projected[2] = (halfSpeed < difference ? halfSpeed : difference) + position[2]; // MINSS chooses source on unordered.
                } else if (halfSpeed*2.0f + height > above) projected[2] = position[2];
            }
            mode = *engine::modes::Manager_Field<void*,0x38>();
            // Signature from call site 0x140645929: only rcx is defined after the preceding direct call; full RAX is the query object.
            void* query = (*static_cast<void*(***)(void*)>(mode))[0x238/8](mode);
            float rectangle[4];
            rectangle[3] = 0.0f;
            rectangle[0] = position[0] - Scaled_Child_Value_KY_Entry(GameObject_Get_Effective_Type_OV(follower->Object));
            rectangle[1] = position[1] - Scaled_Child_Value_KY_Entry(GameObject_Get_Effective_Type_OV(follower->Object));
            rectangle[2] = Scale_Callee_Float_By_20(GameObject_Get_Effective_Type_OV(follower->Object));
            rectangle[3] = rectangle[2];
            if (Query_Object_History_ZC(query,follower->Object,rectangle,static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x0>()))) {
                const float limit = ground + static_cast<Movement_Type_ZO*>(GameObject_Get_Effective_Type_OV(follower->Object))->Clearance;
                const float step = halfSpeed + position[2];
                projected[2] = step < limit ? step : limit;
            }
            destination = projected;
        }
    }
    Direction_To_Euler_BV(output,position,destination);
    return output;
}
REIMPL_REPLACE(0x140645690, leaf::Path_Facing_Angles_ZO);

void Queue_Fleet_Move_ZO(void* self, void* fleet, void* destination, std::uint8_t sound) {
    Clear_Selection_And_Release_Objects_BV(self);
    if (GameObject_Has_Active_Locomotion_PF(fleet)) {
        Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),*audio::Audio_Constants_Field<void*,0x68>(),0.0f,0,0);
        return;
    }
    void* event = reimpl::call<void*>(0x140769c58, std::uint64_t{0x50});
    if (event) event = reimpl::original<void*(*)(void*)>(0x1403af290)(event);
    auto* object = static_cast<Fleet_Object_ZO*>(fleet);
    auto* target = static_cast<Fleet_Object_ZO*>(destination);
    Set_Dword_Pair_SD(event,object->Id,target->Id);
    Add_Outgoing_Event_SL(events::Outgoing_Field<void>(),event);
    if (sound != 1) return;
    float point[3]; std::memcpy(point,target->Position,sizeof point);
    if (object->Owner != Current_Pointer_Field_4C(::players::Primary_Field<void>())) return;
    auto getMode = [] {
        void* mode = *engine::modes::Manager_Field<void*,0x38>();
        // Signature from call sites 0x14003c00b and 0x14003c062: rcx=mode, integer EAX result.
        return mode ? (*static_cast<std::int32_t(***)(void*)>(mode))[0xe0/8](mode) : *engine::modes::Manager_Field<std::int32_t,0x1c>();
    };
    void* sfx = nullptr;
    if (getMode() == 0) {
        sfx = object->Type->GalacticSound;
        if (!sfx) Debug_Printf("WARNING: %s has no Fleet Move SFXEvent defined.\n",object->Type->Name.c_str());
    } else if (getMode() == 2) {
        if (Has_Selectable_At_Point_ZD(point)) sfx = object->Type->SelectableSound;
        else if (Has_Detectable_Object_At_ZC(point)) sfx = object->Type->DetectableSound;
    }
    if (!sfx) sfx = Select_Type_Icon_CO(object->Type,fleet);
    if (sfx) Play_Object_SFX_XJ(audio::Primary_Sound_Manager_Field<void,0x0>(),sfx,fleet,0.0f,0);
}
REIMPL_REPLACE(0x14003bf20, leaf::Queue_Fleet_Move_ZO);

std::uint8_t Save_Story_State_ZO(void* self, void* writer) {
    story::Operation traversal(&story::Get());
    auto* state = static_cast<Story_State_ZO*>(self);
    auto* out = static_cast<ChunkWriterClass*>(writer);
    // Signature from call site 0x14032b3a6: rcx=mode, EAX saved as a dword.
    std::int32_t mode = state->Mode ? (*static_cast<std::int32_t(***)(void*)>(state->Mode))[0xe0/8](state->Mode) : -1;
    std::uint8_t ok = out->Begin_Chunk(0) & 1;
    auto micro = [&](std::uint8_t tag, const void* data, std::int32_t bytes) {
        ok &= static_cast<std::uint8_t>(out->Begin_Micro_Chunk(tag));
        ok &= static_cast<std::uint8_t>(out->Write(data,bytes,nullptr));
        ok &= static_cast<std::uint8_t>(out->End_Micro_Chunk());
    };
    void* identity = self;
    micro(1,&identity,8);
    foundation::note_saved_identity(reinterpret_cast<std::uint64_t>(identity));
    micro(3,&mode,4);
    micro(0x37,&state->Value,4);
    ok &= static_cast<std::uint8_t>(out->End_Chunk());
    for (std::uint32_t i = 0; i < static_cast<std::uint64_t>(state->Names.Last-state->Names.First); ++i) {
        ok &= static_cast<std::uint8_t>(out->Begin_Chunk(2));
        micro(9,&state->Names.First[i].Id,4);
        ok &= static_cast<std::uint8_t>(out->Begin_Micro_Chunk(10));
        ok &= static_cast<std::uint8_t>(out->Write_String(state->Names.First[i].Name.c_str(),nullptr));
        ok &= static_cast<std::uint8_t>(out->End_Micro_Chunk());
        ok &= static_cast<std::uint8_t>(out->End_Chunk());
    }
    for (auto* node = state->Stories->Next; node != state->Stories; node = node->Next) {
        ok &= static_cast<std::uint8_t>(out->Begin_Chunk(4));
        ok &= static_cast<std::uint8_t>(out->Begin_Micro_Chunk(5));
        ok &= static_cast<std::uint8_t>(out->Write_String(node->Story->Name.c_str(),nullptr));
        ok &= static_cast<std::uint8_t>(out->End_Micro_Chunk());
        ok &= static_cast<std::uint8_t>(out->End_Chunk());
        ok &= static_cast<std::uint8_t>(out->Begin_Chunk(6));
        ok &= Save_Story_ZF(node->Story,writer);
        ok &= static_cast<std::uint8_t>(out->End_Chunk());
    }
    for (std::int32_t i = 0; i < state->LabelCount; ++i) {
        ok &= static_cast<std::uint8_t>(out->Begin_Chunk(0x39));
        ok &= static_cast<std::uint8_t>(out->Write_WString(state->Labels[i].Text.c_str(),nullptr));
        ok &= static_cast<std::uint8_t>(out->End_Chunk());
        ok &= static_cast<std::uint8_t>(out->Begin_Chunk(0x31));
        ok &= static_cast<std::uint8_t>(out->Begin_Micro_Chunk(0x32));
        ok &= static_cast<std::uint8_t>(out->Write_String(state->Labels[i].Name.c_str(),nullptr));
        ok &= static_cast<std::uint8_t>(out->End_Micro_Chunk());
        micro(0x34,&state->Labels[i].State,4);
        micro(0x35,&state->Labels[i].Flag,1);
        micro(0x36,&state->Labels[i].Value,4);
        ok &= static_cast<std::uint8_t>(out->End_Chunk());
    }
    if (reinterpret_cast<std::uintptr_t>(self) == std::uintptr_t{0}-0x60 || !writer) {
        ok = 0;
        if (!writer) return 0;
    } else {
        std::uint8_t mapOk = out->Begin_Chunk(7) & 1;
        for (auto* node = state->Stories->Next; node != state->Stories; node = node->Next) {
            const auto saved = ok;
            ok = out->Begin_Chunk(0) & 1;
            micro(1,&node->Key,4);
            micro(2,&node->Story,8);
            ok &= static_cast<std::uint8_t>(out->End_Chunk());
            mapOk &= ok;
            ok = saved;
        }
        mapOk &= static_cast<std::uint8_t>(out->End_Chunk());
        ok &= mapOk;
    }
    std::uint8_t globalOk = out->Begin_Chunk(0x1c) & 1;
    auto head = [] { return *story::Field<Story_Global_Node_ZO*,8>(); };
    for (auto* node = head()->Next; node != head(); node = node->Next) {
        const auto saved = ok;
        ok = out->Begin_Chunk(0) & 1;
        micro(1,&node->Key,4);
        micro(2,&node->Record,0x24);
        ok &= static_cast<std::uint8_t>(out->End_Chunk());
        globalOk &= ok;
        ok = saved;
    }
    globalOk &= static_cast<std::uint8_t>(out->End_Chunk());
    return globalOk & ok;
}
REIMPL_REPLACE(0x14032b380, leaf::Save_Story_State_ZO);

std::uintptr_t Start_Command_Timer_ZO(void* self) {
    const bool active = Is_Unblocked_Tactical_Owner_NA(engine::modes::Manager_Field<void,0x0>());
    auto* timer = static_cast<Command_Timer_ZO*>(self);
    if (!active || timer->Started || timer->State) return active;
    Set_Registry_Value_And_Scaled(timer->Timer,timer->Type->Duration);
    const auto result = timer->Timer[1]; // 0x1404ad3c4 stores the returned EAX here.
    timer->Started = 1;
    if (timer->Reset) return Reset_Command_Widget_ZG(engine::ui::Command_Bar_At<void,0x140b27f60>());
    return result;
}
REIMPL_REPLACE(0x140280c50, leaf::Start_Command_Timer_ZO);

void Initiate_Land_Invasion_ZO(void* self, std::uint32_t planetId, const void* units, std::int32_t attacker, std::int32_t defender, const char* name, std::uint8_t prepend) {
    auto* planet = static_cast<Planet_ZO*>(collision::Find_Object_By_Id(self,planetId));
    if (!planet) return;
    Debug_Printf("GameObjectManagerClass::Land_Invade -- Invading planet %s\n",planet->Type->Name.c_str());
    Invasion_ZO record;
    record.Planet = planetId; record.Attacker = attacker;
    record.Units = {nullptr,nullptr,0,0x80000000};
    engine::modes::Install_Vector_Table(&record.Units,engine::modes::Vector_Kind::Indices);
    record.Flags = 0x3fffff;
    record.Name.Pointer = nullptr; record.Name.Size = 0; record.Name.Capacity = 15;
    record.Option = 0;
    auto* source = static_cast<const Dword_Array_ZO*>(units);
    if (&record.Units != source) {
        record.Units.Capacity = source->Capacity;
        const auto capacity = static_cast<std::int32_t>(source->Capacity << 1) >> 1;
        if (capacity) {
            const auto bytes = capacity < 0 ? UINT64_MAX : static_cast<std::uint64_t>(capacity)*4;
            if (static_cast<std::int32_t>(source->Capacity) < 0) {
                const HANDLE heap = (*reimpl::at<HANDLE(WINAPI*)()>(reimpl::Import::KERNEL32_GetProcessHeap))();
                record.Units.Data = static_cast<std::uint32_t*>((*reimpl::at<LPVOID(WINAPI*)(HANDLE,DWORD,SIZE_T)>(reimpl::Import::KERNEL32_HeapAlloc))(heap,0,bytes));
            } else record.Units.Data = reimpl::call<std::uint32_t*>(0x140769c9c,bytes);
            record.Units.Count = source->Count;
            record.Units.Capacity = (source->Capacity & 0x80000000) | static_cast<std::uint32_t>(capacity);
            for (std::int32_t i = 0; i < source->Count; ++i) record.Units.Data[i] = source->Data[i];
            record.Units.Count = source->Count;
        }
    }
    record.Defender = defender;
    if (name) leaf::Assign_String_TA(&record.Name,name,std::strlen(name));
    defender = record.Defender;
    if (defender == -1) {
        if (planet->Behavior->Invasion) defender = record.Defender = planet->Behavior->Defender;
        else {
            defender = record.Defender = static_cast<Owner_Value_ZO*>(Get_Cached_Owner_Value_KR(planet))->Owner;
            auto* players = ::players::Primary_Field<void>();
            if (defender == -1 || defender == reimpl::original<Player_ZO*(*)(void*)>(0x140294aa0)(players)->Id) {
                auto* objects = reimpl::original<DynamicVectorClass<Fleet_Object_ZO*>*(*)(void*)>(0x140397120)(planet);
                if (objects->ActiveCount) defender = record.Defender = objects->Vector[0]->Owner;
            }
        }
    }
    if (attacker == Current_Pointer_Field_4C(::players::Primary_Field<void>())) {
        auto* player = static_cast<Player_ZO*>(Current_Pointer(::players::Primary_Field<void>()));
        void* event = player->Sounds->Invade;
        bool speech = false;
        if (*engine::modes::Manager_Field<std::int32_t,0x1f4>() == attacker) {
            void* value = reimpl::original<void*(*)(void*,std::int32_t)>(0x140371450)(planet->Type,*engine::modes::Manager_Field<std::int32_t,0x1f8>());
            if (value) {
                audio::Reset_Speech_Conversation();
                audio::Cancel_SFX_Conversation();
                Kill_All_Active_Speech_WD(audio::Speech_Field<void,0x0>(),0);
                Queue_Speech_Event_BQ(audio::Speech_Field<void,0x0>(),value);
                speech = true;
            } else event = static_cast<Player_ZO*>(Current_Pointer(::players::Primary_Field<void>()))->Sounds->SpecialInvade;
        }
        if (!speech && event) Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),event,0.0f,0,0);
    }
    if (record.Attacker != defender) {
        auto* owner = static_cast<Invasions_ZO*>(self);
        if (prepend) Prepend_Record88_QJ(&owner->VTable,&record);
        else {
            const auto capacity = static_cast<std::int32_t>(owner->Capacity << 1) >> 1;
            if (owner->Count >= capacity) Resize_Selection_Records_PQ(&owner->VTable,capacity+(capacity/10<10?10:capacity/10),0,1);
            auto* dest = owner->Data + owner->Count++;
            dest->Planet = record.Planet; dest->Attacker = record.Attacker; dest->Defender = defender;
            if (&dest->Units != &record.Units) {
                foundation::free_dynamic_vector_storage(&dest->Units);
                dest->Units.Capacity = record.Units.Capacity;
                const auto count = static_cast<std::int32_t>(record.Units.Capacity << 1) >> 1;
                if (count) {
                    foundation::set_dword_vector_capacity(&dest->Units,count,0,1);
                    for (std::int32_t i = 0; i < record.Units.Count; ++i) dest->Units.Data[i] = record.Units.Data[i];
                    dest->Units.Count = record.Units.Count;
                }
            }
            dest->Flags = record.Flags;
            if (&dest->Name != &record.Name) leaf::Assign_String_TA(&dest->Name,record.Name.c_str(),record.Name.Size);
            dest->Option = record.Option;
        }
    }
    if (record.Name.Capacity >= 16) game_stl::Deallocate_Bytes(record.Name.Pointer,record.Name.Capacity+1);
    if (record.Units.Data) {
        if (record.Units.Capacity & 0x80000000) {
            const HANDLE heap = (*reimpl::at<HANDLE(WINAPI*)()>(reimpl::Import::KERNEL32_GetProcessHeap))();
            (*reimpl::at<BOOL(WINAPI*)(HANDLE,DWORD,LPVOID)>(reimpl::Import::KERNEL32_HeapFree))(heap,0,record.Units.Data);
        } else reimpl::call<void>(0x140769c94,record.Units.Data,std::uint64_t{0});
    }
}
REIMPL_REPLACE(0x1402b0520, leaf::Initiate_Land_Invasion_ZO);

void On_Planet_Build_Event_ZO(void* self, void*, std::int32_t event, void* data) {
    auto* owner = static_cast<Planet_Build_Queue_ZO*>(self);
    auto isType = [&](const void* wanted) {
        if (!data) return false;
        // Signature from call sites 0x14053c519 / 0x14053c547: rcx=data, pointer result; slot 0 is the custom type-chain accessor.
        const void* entry=(*static_cast<const void*(***)(void*)>(data))[0](data);
        while(entry) { if(entry==wanted)return true;std::memcpy(&entry,static_cast<const std::uint8_t*>(entry)+8,sizeof entry); }
        return false;
    };
    auto* build = isType(engine::production::Construction_Type()) ? static_cast<Build_Event_ZO*>(data) : nullptr;
    const bool clear = isType(engine::production::Ownership_Change_Type());
    if (event == 3 || event == 4) {
        if (build->Id != owner->Id || owner->Id == -1) return;
        if ((!owner->Current || owner->Current->Finished) && build->Object) {
            auto* player = static_cast<Build_Player_ZO*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),build->Player));
            if (player &&  ::players::Control_Source_Present<bool, void*>(player)) {
                auto* control = static_cast<Build_Control_ZO*>(Find_Current_Global_Child_ST(player->Control,0));
                auto* controlOwner = static_cast<Build_Control_Owner_ZO*>(control->Owner);
                // Signature from call site 0x14053c6c1: rcx=object, edx=4, pointer result.
                void* holder = (*static_cast<void*(***)(void*,std::uint32_t)>(build->Object))[2](build->Object,4);
                void* listener = controlOwner->Listener;
                void* value = build->Object;
                if (holder) value = reimpl::original<void*(*)(void*,void*,std::uint32_t)>(0x140432710)(holder,static_cast<Holder_Owner_ZO*>(holder)->Holder,0);
                // Signature from call sites 0x14053c6e5 / 0x14053c6f8: rcx=listener, rdx=value. r8 at 6e5 is the vtable scratch.
                (*static_cast<void(***)(void*,void*)>(listener))[0x98/8](listener,value);
            }
        }
        if (owner->Current) {
            void* receiver = &owner->Current->ReleaseInterface;
            // Signature from call site 0x14053c70f: rcx is the +0x30 interface; slot 1 release, result unused.
            (*static_cast<void(***)(void*)>(receiver))[1](receiver);
            owner->Current = nullptr;
        }
        owner->Id = -1;
    } else if (event == 0xe && clear && data) {
        while (owner->Queue->Count > 0) {
            void* membership[4];
            auto* task = static_cast<Build_Task_ZO*>(Take_First_Membership(owner->Queue,membership));
            if (static_cast<double>(task->Cost) < 0.0) {
                Remove_Type_From_Command_ZG(task->Resource->Command,task->Type);
                Cancel_Build_Task_UQ(task->Resource);
            } else {
                Reset_Record_Sentinel_SA(task);
                auto* queue = static_cast<game_stl::Vector<Build_Task_ZO*>*>(engine::production::Pending_Records());
                if (queue->Last == queue->End) {
                    const auto value = reinterpret_cast<std::uint64_t>(task);
                    Insert_Qword_Vector_TB(queue,queue->Last,&value);
                } else *queue->Last++ = task;
            }
        }
    }
}
REIMPL_REPLACE(0x14053c4f0, leaf::On_Planet_Build_Event_ZO);

std::uintptr_t Update_Land_Retreat_ZO(void* self, std::int32_t frame) {
    auto* retreat = static_cast<Retreat_ZO*>(self);
    const auto delta = static_cast<std::int32_t>(static_cast<std::uint32_t>(frame)-static_cast<std::uint32_t>(retreat->Frame));
    retreat->Frame = frame;
    std::uint32_t result = static_cast<std::uint32_t>(retreat->Delay);
    if (retreat->Delay > 0) {
        retreat->Delay = static_cast<std::int32_t>(static_cast<std::uint32_t>(retreat->Delay)-static_cast<std::uint32_t>(delta));
        result = static_cast<std::uint32_t>(retreat->Delay);
        if (retreat->Delay > 0) return result;
        retreat->Delay = 0;
    }
    if (retreat->State <= 0) return result;
    result = Collect_Eligible_World_Objects_KS(self);
    if (retreat->State == 1) {
        // Signature from call site 0x140535bcd: rcx=self, edx=player; EAX tested.
        const auto valid = (*static_cast<std::uint32_t(***)(void*,std::int32_t)>(self))[0x48/8](self,retreat->Player);
        if (valid) {
            // Signature from tail call site 0x140535bea: rcx=self, edx=player, r8d=0; volatile r9 is don't-care (rule 9).
            return (*static_cast<std::uintptr_t(***)(void*,std::uintptr_t,std::uintptr_t,std::uintptr_t)>(self))[0x78/8](self,static_cast<std::uint32_t>(retreat->Player),0,0);
        }
        result = static_cast<std::uint32_t>(retreat->Timeout);
        if (retreat->Timeout > 0) {
            retreat->Timeout = static_cast<std::int32_t>(static_cast<std::uint32_t>(retreat->Timeout)-static_cast<std::uint32_t>(delta));
            if (retreat->Timeout <= 0) {
                retreat->Timeout = 0;
                // Signature from call site 0x140535c0b: only rcx=self is defined, result unused.
                (*static_cast<void(***)(void*)>(self))[0x60/8](self);
                tiny::Set_Dword_Field<0x18>(self,3);
                reimpl::original<void(*)(void*)>(0x140340480)(self);
            }
            result = static_cast<std::uint32_t>(Current_Pointer_Field_4C(::players::Primary_Field<void>()));
        }
    } else if (retreat->State == 3) {
        result = Is_Unblocked_Tactical_Owner_NA(engine::modes::Manager_Field<void,0x0>());
        if (!result) {
            result = Complete_Retreat_ZG(self);
            if (static_cast<std::uint8_t>(result) == 1) {
                // Signature from tail call site 0x140535bc0: rcx=self; volatile rdx/r8/r9 are don't-care, forwarded as zero (rule 9).
                const auto player=retreat->Player;
                const auto count=*reinterpret_cast<const std::int32_t*>(static_cast<const char*>(self)+0x40);
                const auto status=(*static_cast<std::uintptr_t(***)(void*,std::uintptr_t,std::uintptr_t,std::uintptr_t)>(self))[0x58/8](self,0,0,0);
                engine::application::Observe_Land_Retreat_Completion(self,player,frame,count);
                return status;
            }
        }
    }
    return result;
}
REIMPL_REPLACE(0x140535b40, leaf::Update_Land_Retreat_ZO);

void Refresh_Object_Icon_List_ZO(void* self) {
    auto* owner = static_cast<Icon_Owner_ZO*>(self);
    auto& map = owner->Map;
    for (auto* node = map.Head->Left; node != map.Head; node = Next_Icon_Node_ZO(node)) node->Value->Stale = 1;
    Icon_Pointers_ZO objects{};
    engine::modes::Install_Vector_Table(&objects,engine::modes::Vector_Kind::Object_Pointers);
    Icon_Pointers_ZO associations{};
    engine::modes::Install_Vector_Table(&associations,engine::modes::Vector_Kind::Object_Pointers);
    auto remember = [&](Icon_Object_ZO* object, Icon_Object_ZO* association) {
        if (objects.Data) for (std::int32_t i = 0; i < objects.Count; ++i) if (objects.Data[i] == object) return;
        Append_Icon_Pointer_ZO(objects,object);
        Append_Icon_Pointer_ZO(associations,association);
    };
    auto eligible = [](const Icon_Type_ZO* type) { return type && (type->First || type->Second); };
    if (owner->Category != 2 && !owner->Disabled) {
        const auto count = static_cast<Icon_Registry_ZO*>((*engine::modes::Manager_Field<Icon_Mode_ZO*,0x38>())->Registry)->Count;
        for (std::int32_t index = 0; index < count; ++index) {
            void* registry = (*engine::modes::Manager_Field<Icon_Mode_ZO*,0x38>())->Registry;
            auto* object = static_cast<Icon_Object_ZO*>(leaf::Cached_List_Element_At_Entry(registry,index));
            if (object->Visible != -1) {
                auto* node = map.Head;
                for (auto* cursor = map.Head->Parent; !cursor->Nil;) {
                    if (reinterpret_cast<std::uintptr_t>(cursor->Key) < reinterpret_cast<std::uintptr_t>(object)) cursor = cursor->Right;
                    else { node = cursor; cursor = cursor->Left; }
                }
                if (!node->Nil && reinterpret_cast<std::uintptr_t>(object) < reinterpret_cast<std::uintptr_t>(node->Key)) node = map.Head;
                Icon_Pair_ZO* pair;
                if (node == map.Head) {
                    void* foreground = reinterpret_cast<void*>(leaf_c::Global_Table72_Value(0xf3));
                    void* background = reinterpret_cast<void*>(leaf_c::Global_Table72_Value(0xf4));
                    pair = static_cast<Icon_Pair_ZO*>(Create_Object_Icon_YW(self,object,foreground,background,0));
                    struct Location { Icon_Node_ZO* Parent; std::uint32_t Left; std::uint32_t Padding; } location;
                    static_assert(offsetof(Location, Parent) == 0);
                    static_assert(offsetof(Location, Left) == 8);
                    static_assert(sizeof(Location) == 0x10);
                    location.Left = 0;
                    location.Parent = map.Head->Parent;
                    auto* lower = map.Head;
                    for (auto* cursor = location.Parent; !cursor->Nil;) {
                        location.Parent = cursor;
                        location.Left = reinterpret_cast<std::uintptr_t>(object) <= reinterpret_cast<std::uintptr_t>(cursor->Key);
                        if (location.Left) { lower = cursor; cursor = cursor->Left; }
                        else cursor = cursor->Right;
                    }
                    node = lower;
                    if (node->Nil || reinterpret_cast<std::uintptr_t>(object) < reinterpret_cast<std::uintptr_t>(node->Key)) {
                        if (map.Size == 0x555555555555555) Throw_Vector_Too_Long_RZ();
                        auto* fresh = reimpl::call<Icon_Node_ZO*>(0x140769c58,std::uint64_t{0x30});
                        fresh->Key = object; fresh->Value = nullptr;
                        fresh->Left = fresh->Parent = fresh->Right = map.Head;
                        fresh->Color = fresh->Nil = 0;
                        node = static_cast<Icon_Node_ZO*>(Insert_Tree_Node_QI(&map,&location,fresh));
                    }
                    node->Value = pair;
                } else pair = node->Value;
                pair->Stale = 0;
                Refresh_Object_Button_WK(self,object,pair);
                continue;
            }
            auto* group = object->Group;
            auto* type = static_cast<Icon_Type_ZO*>(GameObject_Get_Effective_Type_OV(object));
            if (object->Container == -1) {
                if (!group) {
                    if (!eligible(type)) continue;
                    auto* parent = object->Parent ? object->Parent : object;
                    bool position;
                    if (parent->Container == -1) {
                        remember(object,parent);
                        position = parent->Visible == -1;
                    } else {
                        auto* children = reimpl::original<Icon_Pointers_ZO*(*)(void*)>(0x140397bf0)(parent);
                        if (children->Count == 0) remember(object,parent);
                        position = !parent->Parent;
                    }
                    if (position) Position_Object_Ability_Icon_ZD(self,parent,reinterpret_cast<std::uint64_t>(object),0,1);
                } else {
                    std::int32_t offset = 0;
                    if (eligible(type)) {
                        offset = 1;
                        Position_Object_Ability_Icon_ZD(self,object,reinterpret_cast<std::uint64_t>(object),0,group->Count+1);
                        remember(object,object);
                    }
                    for (std::int32_t i = 0; i < group->Count; ++i) {
                        auto* child = group->Objects[i];
                        if (child->Type->First || child->Type->Second) {
                            Position_Object_Ability_Icon_ZD(self,object,reinterpret_cast<std::uint64_t>(child),i+offset,group->Count+offset);
                            remember(child,object);
                        }
                    }
                }
            } else {
                auto* children = reimpl::original<Icon_Pointers_ZO*(*)(void*)>(0x140397bf0)(object);
                if (!eligible(type)) {
                    for (std::int32_t i = 0; i < children->Count; ++i) {
                        auto* child = children->Data[i];
                        if ((child->Type->First || child->Type->Second) && object->Type->ShowChildren) {
                            Position_Object_Ability_Icon_ZD(self,object,reinterpret_cast<std::uint64_t>(child),i,children->Count);
                            remember(child,object);
                        }
                    }
                } else {
                    Position_Object_Ability_Icon_ZD(self,object,reinterpret_cast<std::uint64_t>(object),0,1);
                    remember(object,object);
                }
            }
        }
    }
    for (auto* node = map.Head->Left; node != map.Head;) {
        auto* current = node;
        auto* pair = node->Value;
        node = Next_Icon_Node_ZO(node);
        if (!pair->Stale) continue;
        if (pair->Text) {
            Destroy_Text_Button_VM(pair->Text);
            reimpl::call<void>(0x140769c94,pair->Text,std::uint64_t{0x7e8});
        }
        if (pair->Detail) {
            auto* detail = static_cast<Icon_Detail_ZO*>(pair->Detail);
            auto release = [](void* receiver) {
                if (!receiver) return;
                // Signature from call sites 0x14031a0f4 / 0x14031a106 / 0x14031a133: rcx=member, slot 1 release, result unused.
                (*static_cast<void(***)(void*)>(receiver))[1](receiver);
            };
            release(detail->Release2c8); release(detail->Release278);
            release(detail->Release228); release(detail->Release1d8);
            release(detail->Release188); release(detail->Release138);
            reimpl::original<void(*)(void*)>(0x1402da9f0)(detail->VectorE0);
            reimpl::original<void(*)(void*)>(0x1402da9f0)(detail->VectorC8);
            BaseComponent_Destroy_SF(detail);
            reimpl::call<void>(0x140769c94,detail,std::uint64_t{0x300});
        }
        if (owner->Selected == pair->Text) owner->Selected = nullptr;
        reimpl::call<void>(0x140769c94,pair,std::uint64_t{0x18});
        if (current == map.Head->Left && node == map.Head) reimpl::original<void(*)(void*)>(0x14008cac0)(&map);
        else {
            void* detached = Extract_Tree_Node_LH(&map,current);
            reimpl::call<void>(0x140769c94,detached,std::uint64_t{0x30});
        }
    }
    float screen[2] = {0,0};
    float point[3] = {30.0f-owner->Width/2.0f,owner->Height/2.0f-60.0f,0};
    if (owner->Widget) {
        Project_World_Point_BW(owner->Camera,point,&screen[0],&screen[1],nullptr);
        screen[0] *= owner->ScaleX; screen[1] *= owner->ScaleY;
        Set_Component_Position_OQ(*owner->Widget,screen,nullptr,1);
        void* receiver = *owner->Widget;
        // Signature from call site 0x14031a3aa: rcx=widget only, full RAX is a metrics pointer.
        auto* metrics = (*static_cast<Widget_Metrics_ZO*(***)(void*)>(receiver))[0x268/8](receiver);
        point[0] = point[0] + (metrics->Height*metrics->Scale+5.0f);
    }
    const auto association_storage = associations;
    const auto object_storage = objects;
    Update_Object_Buttons_SI(self,&associations,&objects);
    auto free = [](const Icon_Pointers_ZO& vector) {
        if (!vector.Data) return;
        if (vector.Capacity & 0x80000000) {
            HANDLE heap = (*reimpl::at<HANDLE(WINAPI*)()>(reimpl::Import::KERNEL32_GetProcessHeap))();
            (*reimpl::at<BOOL(WINAPI*)(HANDLE,DWORD,LPVOID)>(reimpl::Import::KERNEL32_HeapFree))(heap,0,vector.Data);
        } else reimpl::call<void>(0x140769c94,vector.Data,std::uint64_t{0});
    };
    free(association_storage); free(object_storage);
}
REIMPL_REPLACE(0x140318720, leaf::Refresh_Object_Icon_List_ZO);
}
