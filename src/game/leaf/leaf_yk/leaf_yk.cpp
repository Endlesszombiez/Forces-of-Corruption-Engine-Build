#include "game/events/ev_c/reinforce_event.hpp"
#include "game/ai/conflict_evaluation.hpp"
#include "game/gameobject/behavior_queries.hpp"
#include "game/gameobject/go_c/position_query.hpp"
#include "game/gameobject/animation_state.hpp"
#include "game/leaf/leaf_g/ratio_predicate.hpp"
#include "game/behaviors/behavior.hpp"
#include "game/foundation/angle_wrap.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/ai/perceptual_wrappers.hpp"
#include "game/ai/perception_tokens.hpp"
#include "game/camera/motion_runtime.hpp"
#include "game/render/lightning.hpp"
#include "game/audio/music_database.hpp"
#include "game/config/game_constants.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/lua/script/game_commands.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/simulation/random_state.hpp"
#include "game/production/construction_record.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/render/model_animations.hpp"
#include "game/modes/manager.hpp"
#include "game/foundation/byte_calculation.hpp"
#include "game/signals/runtime.hpp"
#include "game/events/queue.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/audio/audio_constants.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/render/terrain_geometry_api.hpp"
#include "game/render/device_state.hpp"
#include "game/players/registry_access.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_gf/leaf_api_gf.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/render/model_hierarchy.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_ou/leaf_api_ou.hpp"
#include "game/leaf/leaf_oz/leaf_api_oz.hpp"
#include "game/leaf/leaf_po/leaf_api_po.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_ry/leaf_api_ry.hpp"
#include "game/leaf/leaf_sl/leaf_api_sl.hpp"
#include "game/foundation/random_hash.hpp"
#include "game/leaf/leaf_bb/leaf_api_bb.hpp"
#include "game/leaf/leaf_ml/leaf_api_ml.hpp"
#include "game/leaf/leaf_ps/leaf_api_ps.hpp"
#include "game/leaf/leaf_pt/leaf_api_pt.hpp"
#include "game/leaf/leaf_vg/leaf_api_vg.hpp"
#include "game/leaf/leaf_vu/leaf_api_vu.hpp"
#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include "game/leaf/leaf_cx/leaf_api_cx.hpp"
#include "game/leaf/leaf_le/leaf_api_le.hpp"
#include "game/leaf/leaf_rq/leaf_api_rq.hpp"
#include "game/leaf/leaf_vy/leaf_api_vy.hpp"
#include "game/leaf/leaf_wc/leaf_api_wc.hpp"
#include "game/leaf/leaf_wp/leaf_api_wp.hpp"
#include "game/leaf/leaf_nk/leaf_api_nk.hpp"
#include "game/leaf/leaf_vn/leaf_api_vn.hpp"
#include "game/leaf/leaf_vs/leaf_api_vs.hpp"
#include "game/leaf/leaf_vx/leaf_api_vx.hpp"
#include "game/leaf/leaf_lx/leaf_api_lx.hpp"
#include "game/leaf/leaf_p/leaf_api_p.hpp"
#include "game/leaf/leaf_pv/leaf_api_pv.hpp"
#include "game/leaf/leaf_ot/leaf_api_ot.hpp"
#include "game/leaf/leaf_vr/leaf_api_vr.hpp"
#include "game/lua/script/lua_script.hpp"
#include "game/leaf/leaf_h/leaf_api_h.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/gameobject/go_d/go_d.hpp"
#include "game/gameobject/go_a/go_a.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_bu/leaf_api_bu.hpp"
#include "game/leaf/leaf_cg/leaf_api_cg.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_gz/leaf_api_gz.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_oi/leaf_api_oi.hpp"
#include "game/leaf/leaf_pu/leaf_api_pu.hpp"
#include "game/leaf/leaf_tx/leaf_api_tx.hpp"
#include "game/leaf/leaf_xt/leaf_api_xt.hpp"
#include "game/leaf/leaf_yb/leaf_api_yb.hpp"
#include "game/leaf/leaf_yf/leaf_api_yf.hpp"
#include "game/leaf/leaf_rh/leaf_api_rh.hpp"
#include "game/leaf/leaf_rj/leaf_api_rj.hpp"
#include "game/leaf/leaf_xj/leaf_api_xj.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/leaf/leaf_lt/leaf_api_lt.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "core/hook.hpp"
#include "game/ui/named_control.hpp"
#include "game/leaf/leaf_yk/leaf_api_yk.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/ability/perceptual_evaluator.hpp"
#include "game/leaf/leaf_bn/leaf_api_bn.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_mg/leaf_api_mg.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include "game/leaf/leaf_qr/leaf_api_qr.hpp"
#include "game/leaf/leaf_ra/leaf_api_ra.hpp"
#include "game/leaf/leaf_rd/leaf_api_rd.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_uf/leaf_api_uf.hpp"
#include "game/leaf/leaf_uh/leaf_api_uh.hpp"
#include "game/leaf/leaf_ya/leaf_api_ya.hpp"
#include "game/leaf/leaf_yc/leaf_api_yc.hpp"
#include "game/leaf/leaf_yd/leaf_api_yd.hpp"
#include "game/leaf/leaf_yg/leaf_api_yg.hpp"
#include <d3d9.h>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <cmath>
#include <intrin.h>

namespace {
// Original names unknown. Layouts follow the member accesses in the assigned routines.
struct Reference_YK { void** Vtable; };
static_assert(offsetof(Reference_YK,Vtable)==0);
template<class F> F Slot_YK(void* object,std::size_t slot) { return reinterpret_cast<F>(static_cast<Reference_YK*>(object)->Vtable[slot]); }
void Reference_Call_YK(void* object,std::size_t slot) { Slot_YK<void(*)(void*)>(object,slot)(object); }
void Report_D3D_Error_YK(HRESULT result) {
    if(result<0) {
        // RIP targets 140199376/140199383: OutputDebugStringA and newline.
        auto output=*reimpl::at<void(*)(const char*)>(reimpl::Import::KERNEL32_OutputDebugStringA);
        output(leaf::Error_Code_Name_YG(result)); output("\n");
    }
}
struct Cube_Source_YK { std::uint8_t Pad[8]; const void* Data; std::uint32_t Size; };
static_assert(offsetof(Cube_Source_YK,Data)==8); static_assert(offsetof(Cube_Source_YK,Size)==0x10);
struct Cube_Texture_YK { std::uint8_t Pad[0x70]; Cube_Source_YK* Source; IDirect3DCubeTexture9* Texture; };
static_assert(offsetof(Cube_Texture_YK,Source)==0x70); static_assert(offsetof(Cube_Texture_YK,Texture)==0x78);
struct Terrain_Buffer_YK { std::uint8_t Pad[0x30]; std::uint32_t Triangles; std::uint8_t Pad34[4]; IDirect3DIndexBuffer9* Buffer; };
static_assert(offsetof(Terrain_Buffer_YK,Triangles)==0x30); static_assert(offsetof(Terrain_Buffer_YK,Buffer)==0x38);
struct Evaluator_YK { void* Vtable; std::uint8_t Pad08[0x10]; void* Secondary_Vtable; std::uint8_t Pad20[0x68]; void* Callback; std::uint32_t Callback_Tag; std::uint32_t Padding; void* Context; void* Head; std::uint64_t Size; };
static_assert(offsetof(Evaluator_YK,Secondary_Vtable)==0x18); static_assert(offsetof(Evaluator_YK,Callback)==0x88); static_assert(offsetof(Evaluator_YK,Callback_Tag)==0x90); static_assert(offsetof(Evaluator_YK,Context)==0x98); static_assert(offsetof(Evaluator_YK,Head)==0xa0); static_assert(offsetof(Evaluator_YK,Size)==0xa8); static_assert(sizeof(Evaluator_YK)==0xb0);
struct Tree_Node_YK { Tree_Node_YK* Left; Tree_Node_YK* Parent; Tree_Node_YK* Right; std::uint16_t Flags; };
static_assert(offsetof(Tree_Node_YK,Left)==0); static_assert(offsetof(Tree_Node_YK,Parent)==8); static_assert(offsetof(Tree_Node_YK,Right)==0x10); static_assert(offsetof(Tree_Node_YK,Flags)==0x18);
struct Wrapper_Lists_YK { std::uint8_t Pad00[0x60]; game_stl::Vector<void*> Wrappers; std::uint8_t Pad78[0x18]; game_stl::Vector<std::uint32_t> Values; std::uint8_t PadA8[0x48]; void* Script_Holder; };
static_assert(offsetof(Wrapper_Lists_YK,Wrappers)==0x60); static_assert(offsetof(Wrapper_Lists_YK,Values)==0x90); static_assert(offsetof(Wrapper_Lists_YK,Script_Holder)==0xf0);
const std::string* Key_YK(const game_stl::String& key) { return reinterpret_cast<const std::string*>(&key); }
void Construct_Key_YK(game_stl::String& key,const char* text,std::uint64_t length,bool inline_allocation) {
    if(inline_allocation) { key.Pointer=static_cast<char*>(game_stl::Game_New(0x20)); key.Size=length;key.Capacity=0x1f;std::memcpy(key.Pointer,text,static_cast<std::size_t>(length));key.Pointer[length]=0; }
    else { key.Pointer=nullptr;key.Size=0;key.Capacity=15;leaf::Assign_String_TA(&key,text,length); }
}
void Set_Visible_YK(std::uintptr_t id_address,const char* text,std::uint64_t length,std::uint8_t flag,bool allocate=false) {
    game_stl::String key;Construct_Key_YK(key,text,length,allocate);
    leaf::Set_Gadget_Visible_NY(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(id_address),Key_YK(key),flag);game_stl::Tidy(&key);
}
void Set_Scroll_YK(std::uintptr_t id_address,std::int32_t count,std::int32_t selected,std::int32_t rows,bool allocate_disabled) {
    // All original slider literals resolve to 140818328 (verified bytes).
    const char* text=reimpl::at<const char>(0x140818328);game_stl::String key;
    auto make=[&](bool allocate){Construct_Key_YK(key,text,0x14,allocate);};
    if(count>rows) {
        const float fraction=static_cast<float>(selected)/static_cast<float>(count-rows);
        make(true);engine::ui::Set_Named_Slider_Mode(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(id_address),Key_YK(key),1);game_stl::Tidy(&key);
        make(true);engine::ui::Set_Named_Slider_Steps(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(id_address),Key_YK(key),static_cast<float>((rows==6?static_cast<std::int32_t>(static_cast<std::int64_t>(*reimpl::at<std::uintptr_t>(0x140a62540)-*reimpl::at<std::uintptr_t>(0x140a62538))/0x1a8):count)-rows));game_stl::Tidy(&key);
        make(true);leaf::Dispatch_Gadget_Float23_BS(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(id_address),Key_YK(key),fraction);game_stl::Tidy(&key);
        make(true);leaf::Named_Control_Slot11_RA(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(id_address),Key_YK(key));game_stl::Tidy(&key);
        Set_Visible_YK(id_address,text,0x14,1,true);
    } else {
        make(true);leaf::Invoke_Named_Control_Slot12_RD(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(id_address),Key_YK(key));game_stl::Tidy(&key);
        Set_Visible_YK(id_address,text,0x14,0,true);
        make(allocate_disabled);engine::ui::Set_Named_Slider_Mode(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(id_address),Key_YK(key),0);game_stl::Tidy(&key);
        make(false);engine::ui::Set_Named_Slider_Steps(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(id_address),Key_YK(key),*reimpl::at<float>(0x1408007d4));game_stl::Tidy(&key);
        make(false);leaf::Dispatch_Gadget_Float23_BS(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(id_address),Key_YK(key),0.0f);game_stl::Tidy(&key);
    }
}
struct Fleet_Row_YK { std::uint8_t Data[0x10]; };
static_assert(sizeof(Fleet_Row_YK)==0x10);
std::int32_t Span_Count_YK(std::uintptr_t first,std::uintptr_t last,unsigned shift) { return static_cast<std::int32_t>((static_cast<std::int64_t>(*reimpl::at<std::uintptr_t>(last)-*reimpl::at<std::uintptr_t>(first)))>>shift); }
}
namespace {
struct Triple_YK { float X,Y,Z; }; static_assert(sizeof(Triple_YK)==12);static_assert(offsetof(Triple_YK,X)==0);static_assert(offsetof(Triple_YK,Y)==4);static_assert(offsetof(Triple_YK,Z)==8);
struct Dynamic_YK { void* Vtable; void** Data; std::int32_t Count; std::uint32_t Capacity; }; static_assert(sizeof(Dynamic_YK)==0x18);static_assert(offsetof(Dynamic_YK,Data)==8);static_assert(offsetof(Dynamic_YK,Count)==0x10);static_assert(offsetof(Dynamic_YK,Capacity)==0x14);
struct Ability_Data_YK {
    std::uint8_t Pad0[0x1a8];
    Dynamic_YK Effects;
    Dynamic_YK Targets;
    Dynamic_YK Source_Indices;
    Dynamic_YK Target_Indices;
    std::uint8_t Pad208[0xb8];
    std::int32_t Active;
    std::int32_t Target_Id;
    std::int32_t Duration;
    std::int32_t State;
    std::int32_t Timer;
    std::uint8_t Started;
};
static_assert(offsetof(Ability_Data_YK,Effects)==0x1a8);
static_assert(offsetof(Ability_Data_YK,Targets)==0x1c0);
static_assert(offsetof(Ability_Data_YK,Source_Indices)==0x1d8);
static_assert(offsetof(Ability_Data_YK,Target_Indices)==0x1f0);
static_assert(offsetof(Ability_Data_YK,Active)==0x2c0);
static_assert(offsetof(Ability_Data_YK,Target_Id)==0x2c4);
static_assert(offsetof(Ability_Data_YK,Duration)==0x2c8);
static_assert(offsetof(Ability_Data_YK,State)==0x2cc);
static_assert(offsetof(Ability_Data_YK,Timer)==0x2d0);
static_assert(offsetof(Ability_Data_YK,Started)==0x2d4);
struct Locomotor_YK {
    std::uint8_t Pad0[0xec];
    float Speed;
    std::uint8_t PadF0[0x4];
    float Frame;
    std::uint8_t PadF8[0x1a4];
    std::uint8_t Reset;
    std::uint8_t Pad29D[0x16];
    std::uint8_t Special;
    std::uint8_t Pad2B4[0x4];
    float Minimum_Ratio;
};
static_assert(offsetof(Locomotor_YK,Speed)==0xec);
static_assert(offsetof(Locomotor_YK,Frame)==0xf4);
static_assert(offsetof(Locomotor_YK,Reset)==0x29c);
static_assert(offsetof(Locomotor_YK,Special)==0x2b3);
static_assert(offsetof(Locomotor_YK,Minimum_Ratio)==0x2b8);
struct Combat_YK {
    std::uint8_t Pad0[0x8];
    void* Target;
    std::uint8_t Pad10[0x38];
    Triple_YK Current;
    Triple_YK Requested;
    std::uint8_t Pad60[0xc];
    float Time;
    std::uint8_t Pad70[0x86];
    std::uint8_t Updated;
};
static_assert(offsetof(Combat_YK,Target)==0x8);
static_assert(offsetof(Combat_YK,Current)==0x48);
static_assert(offsetof(Combat_YK,Requested)==0x54);
static_assert(offsetof(Combat_YK,Time)==0x6c);
static_assert(offsetof(Combat_YK,Updated)==0xf6);
struct Superweapon_YK {
    std::uint8_t Pad0[0x10];
    void* Target;
    std::uint8_t Pad18[0x8];
    std::int32_t State;
    std::uint8_t Pad24[0xc];
    std::int32_t Timer;
};
static_assert(offsetof(Superweapon_YK,Target)==0x10);
static_assert(offsetof(Superweapon_YK,State)==0x20);
static_assert(offsetof(Superweapon_YK,Timer)==0x30);
struct Idle_YK {
    std::uint8_t Pad0[0x50];
    std::uint64_t Timer_Pair;
    float Duration;
    std::int32_t Previous_Animation;
};
static_assert(offsetof(Idle_YK,Timer_Pair)==0x50);
static_assert(offsetof(Idle_YK,Duration)==0x58);
static_assert(offsetof(Idle_YK,Previous_Animation)==0x5c);
struct Game_Type_YK {
    std::uint8_t Pad0[0x35];
    std::uint8_t Uses_Frame;
    std::uint8_t Pad36[0x2c];
    std::uint8_t Eligible;
    std::uint8_t Pad63[0x28];
    std::uint8_t Special_Player;
    std::uint8_t Pad8C[0x528];
    Triple_YK Default_Position;
    Triple_YK Alternate_Position;
    float Position_Timeout;
    std::uint8_t Pad5D0[0x1098];
    float Animation_Speed;
    std::uint8_t Pad166C[0xa7c];
    float Turn_Duration;
    std::uint8_t Pad20EC[0x58];
    float Superweapon_Duration;
    std::uint8_t Pad2148[0x18];
    void* Sound_First;
    std::uint8_t Pad2168[0x8];
    void* Sound_Second;
    std::uint8_t Pad2178[0x28];
    void* Playback;
    std::uint8_t Pad21A8[0x20c];
    float Special_Speed;
};
static_assert(offsetof(Game_Type_YK,Uses_Frame)==0x35);
static_assert(offsetof(Game_Type_YK,Eligible)==0x62);
static_assert(offsetof(Game_Type_YK,Special_Player)==0x8b);
static_assert(offsetof(Game_Type_YK,Default_Position)==0x5b4);
static_assert(offsetof(Game_Type_YK,Alternate_Position)==0x5c0);
static_assert(offsetof(Game_Type_YK,Position_Timeout)==0x5cc);
static_assert(offsetof(Game_Type_YK,Animation_Speed)==0x1668);
static_assert(offsetof(Game_Type_YK,Turn_Duration)==0x20e8);
static_assert(offsetof(Game_Type_YK,Superweapon_Duration)==0x2144);
static_assert(offsetof(Game_Type_YK,Sound_First)==0x2160);
static_assert(offsetof(Game_Type_YK,Sound_Second)==0x2170);
static_assert(offsetof(Game_Type_YK,Playback)==0x21a0);
static_assert(offsetof(Game_Type_YK,Special_Speed)==0x23b4);
struct Object_YK {
    void** Vtable;
    std::uint8_t Pad8[0x30];
    std::uint8_t Signal[0x20];
    std::int32_t Owner;
    std::uint8_t Pad5C[0x1c];
    Triple_YK Position;
    std::uint8_t Pad84[0x8];
    float Heading;
    std::uint8_t Pad90[0x18];
    Locomotor_YK* Locomotor;
    std::uint8_t PadB0[0x28];
    Idle_YK* Idle;
    std::uint8_t PadE0[0x10];
    Combat_YK* Combat;
    std::uint8_t PadF8[0x8];
    Ability_Data_YK* Ability;
    std::uint8_t Pad108[0x8];
    void* Team;
    std::uint8_t Pad118[0x30];
    Superweapon_YK* Superweapon;
    std::uint8_t Pad150[0x8];
    void* Weapon;
    std::uint8_t Pad160[0x138];
    Game_Type_YK* Type;
    void* Model;
    std::uint8_t Pad2A8[0x18];
    void* Parent;
    std::uint8_t Pad2C8[0x6d];
    std::int8_t Planet_Tag;
    std::uint8_t Pad336[0x12];
    std::int8_t Team_Tag;
    std::uint8_t Pad349[0x18];
    std::int8_t Weapon_Tag;
    std::uint8_t Pad362[0x7];
    std::int8_t Activation_Tag;
    std::uint8_t Pad36A[0xe];
    std::int8_t Visibility_Tag;
    std::uint8_t Pad379[0x15];
    std::int8_t Controller_Tag;
    std::uint8_t Pad38F[0x11];
    std::uint8_t Flags0;
    std::uint8_t Flags1;
    std::uint8_t Flags2;
};
static_assert(offsetof(Object_YK,Vtable)==0x0);
static_assert(offsetof(Object_YK,Signal)==0x38);
static_assert(offsetof(Object_YK,Owner)==0x58);
static_assert(offsetof(Object_YK,Position)==0x78);
static_assert(offsetof(Object_YK,Heading)==0x8c);
static_assert(offsetof(Object_YK,Locomotor)==0xa8);
static_assert(offsetof(Object_YK,Idle)==0xd8);
static_assert(offsetof(Object_YK,Combat)==0xf0);
static_assert(offsetof(Object_YK,Ability)==0x100);
static_assert(offsetof(Object_YK,Team)==0x110);
static_assert(offsetof(Object_YK,Superweapon)==0x148);
static_assert(offsetof(Object_YK,Weapon)==0x158);
static_assert(offsetof(Object_YK,Type)==0x298);
static_assert(offsetof(Object_YK,Model)==0x2a0);
static_assert(offsetof(Object_YK,Parent)==0x2c0);
static_assert(offsetof(Object_YK,Planet_Tag)==0x335);
static_assert(offsetof(Object_YK,Team_Tag)==0x348);
static_assert(offsetof(Object_YK,Weapon_Tag)==0x361);
static_assert(offsetof(Object_YK,Activation_Tag)==0x369);
static_assert(offsetof(Object_YK,Visibility_Tag)==0x378);
static_assert(offsetof(Object_YK,Controller_Tag)==0x38e);
static_assert(offsetof(Object_YK,Flags0)==0x3a0);
static_assert(offsetof(Object_YK,Flags1)==0x3a1);
static_assert(offsetof(Object_YK,Flags2)==0x3a2);
struct Behavior_YK {
    void** Vtable;
    std::uint8_t Pad8[0x20];
    Object_YK* Object;
    std::uint8_t Pad30[0xf8];
    void* Related_Type;
    std::uint8_t Pad130[0x48];
    float Duration;
    std::uint8_t Pad17C[0x4];
    float Chance;
    float Base;
    float Multiplier;
    float Secondary;
};
static_assert(offsetof(Behavior_YK,Vtable)==0x0);
static_assert(offsetof(Behavior_YK,Object)==0x28);
static_assert(offsetof(Behavior_YK,Related_Type)==0x128);
static_assert(offsetof(Behavior_YK,Duration)==0x178);
static_assert(offsetof(Behavior_YK,Chance)==0x180);
static_assert(offsetof(Behavior_YK,Base)==0x184);
static_assert(offsetof(Behavior_YK,Multiplier)==0x188);
static_assert(offsetof(Behavior_YK,Secondary)==0x18c);
struct Event_Record_YK {
    std::uint8_t Pad0[0x1a0];
    void* Audio;
};
static_assert(offsetof(Event_Record_YK,Audio)==0x1a0);
std::int32_t Animation_YK(void* object) { return gameobject::Get_Unknown2A0_Int_Or_Minus_One(static_cast<GameObjectClass*>(object)); }
std::int32_t Animation_State_YK(void* object) { return  ::gameobject::Object_Animation_State(object); }
void Animate_YK(void* object,std::int32_t animation,std::uint8_t mode,float duration,float speed=1.0f,std::int32_t repeats=0) { leaf::Change_Object_Animation_YF(object,animation,0xffff,mode,duration,speed,repeats,0,0,0); }
void* Game_Mode_YK() { return *engine::modes::Manager_Field<void*,0x38>(); }
std::int32_t Mode_Kind_YK(void* entry_object=nullptr) {
    void* mode=Game_Mode_YK();
    // signature from call sites 140713bcf / 1406fe6db: RCX mode and untouched entry RDX object; EAX kind, slot 28.
    // 140036379 follows another call, so its volatile RDX is a don't-care.
    return Slot_YK<std::int32_t(*)(void*,void*)>(mode,28)(mode,entry_object);
}
void* Query_Interface_YK(void* object,std::uint32_t id) {
    // signature from call sites 1406fe221 / 1402e0642: RCX object, EDX id, RAX interface; slot 2.
    return Slot_YK<void*(*)(void*,std::uint32_t)>(object,2)(object,id);
}
void Start_Record_Audio_YK(void* object) { auto* record=static_cast<Event_Record_YK*>(leaf::Scan_Records_From_Index_Entry(object,0x34));if(record->Audio)leaf::Set_Object_Loop_Audio_BU(object,1,record->Audio); }
}
namespace leaf {
void Retreat_Global_Button_YK() { auto value=leaf_c::Global_Table72_Value(0xe8);Retreat_Clicked_YD(reinterpret_cast<std::uintptr_t>(engine::ui::Command_Bar_At<void,0x140b27f60>()),reinterpret_cast<void*>(value)); }
REIMPL_REPLACE(0x1400dca10,leaf::Retreat_Global_Button_YK);
void Create_Terrain_Indices_YK(void* self) {
    auto* p=static_cast<Terrain_Buffer_YK*>(self);p->Triangles=0x782;
    // IDirect3DIndexBuffer9 slots 2 Release, 11 Lock, 12 Unlock.
    if(p->Buffer){p->Buffer->Release();p->Buffer=nullptr;}
    Report_D3D_Error_YK(Create_Index_Buffer_MG(0x2d0c,0,0x65,1,&p->Buffer));
    std::uint16_t* output;Report_D3D_Error_YK(p->Buffer->Lock(0,0x2d0c,reinterpret_cast<void**>(&output),0));
    for(std::uint16_t y=0;y<31;++y)for(std::uint16_t x=0;x<31;++x){const auto a=static_cast<std::uint16_t>(y*32+x),b=static_cast<std::uint16_t>((y+1)*32+x);*output++=a;*output++=a+1;*output++=b+1;*output++=a;*output++=b+1;*output++=b;}
    p->Buffer->Unlock();
}
REIMPL_REPLACE(0x140190380,leaf::Create_Terrain_Indices_YK);
bool Register_Planet_Type_Evaluator_YK(void* self) {
    Initialize_Type_Evaluators_YA(self);
    return engine::ai::Publish_New_Child_Evaluator(self,*engine::ai::Perception_Token_Field<std::uint32_t,0x140a43d10>(),engine::ai::New_Cached_Evaluator(engine::ai::Cached_Evaluator_Kind::Planet,0x1406511c0,0));
}
REIMPL_REPLACE(0x140651200,leaf::Register_Planet_Type_Evaluator_YK);
void Append_Type_And_Value_YK(void* self,void* type,std::uint32_t value) {
    auto* p=static_cast<Wrapper_Lists_YK*>(self);void* context=reinterpret_cast<void*>(tiny::Get_Qword_Field<0x48>(p->Script_Holder));void* wrapper=Create_Type_Wrapper_YD(type,context);
    // signature from call site 1405fa014/02e/050: RCX wrapper; slots 0 Add_Ref, 1 Release.
    if(wrapper)Reference_Call_YK(wrapper,0);
    if(p->Wrappers.Last==p->Wrappers.End)Insert_Reference_SV(&p->Wrappers,p->Wrappers.Last,&wrapper);
    else {*p->Wrappers.Last=wrapper;if(wrapper)Reference_Call_YK(wrapper,0);++p->Wrappers.Last;}
    if(wrapper)Reference_Call_YK(wrapper,1);
    if(p->Values.Last==p->Values.End)Insert_Dword_Reallocate_TA(&p->Values,p->Values.Last,&value);else {*p->Values.Last=value;++p->Values.Last;}
}
REIMPL_REPLACE(0x1405f9fd0,leaf::Append_Type_And_Value_YK);
void Update_Fleet_Summary_YK() {
    const auto selected=*reimpl::at<std::int32_t>(0x140a62570);if(selected==-1)return;
    const auto count=Span_Count_YK(0x140a62578,0x140a62580,4);
    Set_Scroll_YK(0x140a1222c,count,selected,10,true);
    auto first=*reimpl::at<std::int32_t>(0x140a62570);if(first<0)first=0;else if(first>count)first=count;
    auto last=static_cast<std::int32_t>(static_cast<std::uint32_t>(first)+10);if(last<0)last=0;else if(last>count)last=count;
    for(std::int32_t row=0;row<10;++row)Set_Planet_Row_UH(row,0);
    std::int32_t row=0;for(auto i=first;i<last;++i,++row){Set_Planet_Row_UH(row,1);Update_Planet_Fleet_Row_YC(*reimpl::at<Fleet_Row_YK*>(0x140a62578)+i,row);}
}
REIMPL_REPLACE(0x1401173d0,leaf::Update_Fleet_Summary_YK);
void Update_Income_Summary_YK() {
    const auto selected=*reimpl::at<std::int32_t>(0x140a62560);if(selected==-1)return;
    auto record_count=[](){return static_cast<std::int32_t>(static_cast<std::int64_t>(*reimpl::at<std::uintptr_t>(0x140a62540)-*reimpl::at<std::uintptr_t>(0x140a62538))/0x1a8);};
    Set_Scroll_YK(0x140a12228,record_count(),selected,6,false);
    const auto count=Span_Count_YK(0x140a62370,0x140a62378,3);auto first=*reimpl::at<std::int32_t>(0x140a62560);if(first<0)first=0;else if(first>count)first=count;
    auto last=static_cast<std::int32_t>(static_cast<std::uint32_t>(first)+6);if(last<0)last=0;else if(last>count)last=count;
    for(std::int32_t row=0;row<6;++row)Set_Planet_Row_Visible_UF(row,0);
    const std::uintptr_t labels[]={0x1408182c0,0x140818340,0x140818360,0x140818380};const std::uint64_t lengths[]={0x1a,0x1b,0x1c,0x22};
    for(unsigned i=0;i<4;++i)Set_Visible_YK(0x140a12228,reimpl::at<const char>(labels[i]),lengths[i],0);
    for(auto i=first;i<last;++i){Set_Planet_Row_Visible_UF(i-first,1);Update_Planet_Income_Row_YD(i,static_cast<std::uint32_t>(i-first));}
    game_stl::WString formatted;formatted.Pointer=nullptr;formatted.Size=0;formatted.Capacity=7;
    const std::uintptr_t totals[]={0x140818340,0x140818360,0x140818380,0x1408183a8};const std::uint64_t sizes[]={0x1b,0x1c,0x22,0x16};
    for(unsigned i=0;i<4;++i){std::uint32_t value;if(i<3)value=*reimpl::at<std::uint32_t>(0x140a623c4+i*4);else value=*reimpl::at<std::uint32_t>(0x140a623cc)+*reimpl::at<std::uint32_t>(0x140a623c8)+*reimpl::at<std::uint32_t>(0x140a623c4);
        Format_Wide_String_TZ(&formatted,reimpl::at<const wchar_t>(0x1407ffa20),value);const wchar_t* text=formatted.Capacity>7?formatted.Pointer:formatted.Buffer;
        std::uint64_t length=0;while(text[length])++length;game_stl::WString copy;copy.Pointer=nullptr;copy.Size=0;copy.Capacity=7;Assign_Wide_Text_TC(&copy,text,length);
        game_stl::String key;Construct_Key_YK(key,reimpl::at<const char>(totals[i]),sizes[i],false);Set_Gadget_Text_NY(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a12228),Key_YK(key),&copy);game_stl::Tidy(&key);game_stl::Tidy(&copy);
        Set_Visible_YK(0x140a12228,reimpl::at<const char>(totals[i]),sizes[i],1);
    }game_stl::Tidy(&formatted);
}
REIMPL_REPLACE(0x1401136a0,leaf::Update_Income_Summary_YK);

void Stop_Ability_Animation_YK(void*,void* object) {
    if(!object||Mode_Kind_YK(object)!=1)return;auto animation=Animation_YK(object);
    if(animation==0x21){if(Animation_State_YK(object)!=2)return;Animate_YK(object,0x22,1,0.1f);}
    else if(animation==0x23){if(Animation_State_YK(object)!=2)return;Count_Selected_Behaviors_PU(object,0,1);Animate_YK(object,0,1,0.2f);}
}
REIMPL_REPLACE(0x1406fe6c0,leaf::Stop_Ability_Animation_YK);
bool Start_Ability_Animation_YK(void*,void* object) {
    auto* p=static_cast<Object_YK*>(object);if(!p->Ability)return false;
    if(p->Combat&&::leaf::Ratio_110_At_Most_Limit_Entry(p->Combat))return false;
    if(gameobject::Special_Ability_Accepts(object))return false;
    auto animation=Animation_YK(object);if(static_cast<std::uint32_t>(animation)-0x69u<=1)return true;if(animation==0x6b)return false;
    Refresh_Object_Then_Forward(object);Animate_YK(object,0x69,0,0.0f);Start_Record_Audio_YK(object);return true;
}
REIMPL_REPLACE(0x140713a90,leaf::Start_Ability_Animation_YK);
void Stop_Timed_Ability_YK(void*,void* object,std::int32_t reason) {
    auto* p=static_cast<Object_YK*>(object);if(!p||!p->Ability)return;p->Ability->State=0;
    void* dispatcher=engine::signals::Get_Dispatcher();
    Dispatch_Optional_Signal_UB(dispatcher,p->Signal,0x29,0);
    if(p->Locomotor&&p->Locomotor->Reset)gameobject::Reset_Locomotor_29C_2A0(reinterpret_cast<GameObjectClass*>(p));
    if(reason!=3)Animate_YK(object,0x68,0,0.5f);
}
REIMPL_REPLACE(0x140713710,leaf::Stop_Timed_Ability_YK);
void Update_Timed_Ability_YK(void* self,void* object) {
    auto* behavior=static_cast<Behavior_YK*>(self);auto* p=static_cast<Object_YK*>(object);auto* data=p->Ability;if(!data||Mode_Kind_YK(object)!=1)return;
    if(Animation_YK(object)==0x69&&Animation_State_YK(object)==2){Notify_Item_If_Ready_Entry(Game_Mode_YK(),p->Owner);data->Started=1;Set_Interface_46_Value(reinterpret_cast<GameObjectClass*>(p),0x34);Animate_YK(object,0x6a,1,0.1f);data->Timer=_mm_cvttss_si32(_mm_set_ss(static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>())*behavior->Duration));return;}
    if(data->Timer==0)return;Start_Record_Audio_YK(object);
    if(!(p->Combat&&::leaf::Ratio_110_At_Most_Limit_Entry(p->Combat))&&!GameObjectClass_Has_Active_Orders_OI(object)){data->Timer=static_cast<std::int32_t>(static_cast<std::uint32_t>(data->Timer)-1);if(data->Timer>0)return;}
    // signature from call site 140713cff: RCX self, RDX object, R8D reason 3; slot 15.
    Slot_YK<void(*)(void*,void*,std::uint32_t)>(self,15)(self,object,3);
}
REIMPL_REPLACE(0x140713ba0,leaf::Update_Timed_Ability_YK);
bool Begin_Target_Ability_YK(void* self,void* object,void* target) {
    auto* behavior=static_cast<Behavior_YK*>(self);auto* p=static_cast<Object_YK*>(object);auto* t=static_cast<Object_YK*>(target);if(!p||!t||!p->Ability)return false;
    if(p->Ability->Target_Id==0x3fffff){struct Target_Id {std::uint8_t Pad[0x50];std::int32_t Id;};static_assert(offsetof(Target_Id,Id)==0x50);p->Ability->Target_Id=static_cast<Target_Id*>(target)->Id;}
    if(!Check_Target_With_Script_Override(self,object,target,nullptr))return false;
    Triple_YK angles;Direction_To_Euler_BV(&angles,&p->Position,&t->Position);angles.X=0;angles.Y=0;Set_Object_Position_Pair(object,&angles.X);
    if(p->Ability){p->Ability->Active=1;p->Ability->Duration=_mm_cvttss_si32(_mm_set_ss(static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>())*behavior->Chance));}
    Apply_Effect_To_Two_Objects_CG(self,object,target);Count_Selected_Behaviors_PU(object,1,1);Animate_YK(object,0x70,0,0.1f);Refresh_Object_Then_Forward(object);Set_Interface_46_Value(reinterpret_cast<GameObjectClass*>(p),0x32);return true;
}
REIMPL_REPLACE(0x140712600,leaf::Begin_Target_Ability_YK);
bool Begin_Teleport_Attack_YK(void* self,void* object,void* target) {
    auto* b=static_cast<Behavior_YK*>(self);auto* p=static_cast<Object_YK*>(object);auto* t=static_cast<Object_YK*>(target);
    // signatures from call sites 1406fe1db slot 15 (RCX,RDX,R8D) and 1406fe1f2 slot 5 (RCX,RDX,R8,AL).
    if(p&&t)Slot_YK<void(*)(void*,void*,std::uint32_t)>(self,15)(self,object,3);
    if(!Slot_YK<bool(*)(void*,void*,void*)>(self,5)(self,object,target))return false;
    if(p->Combat&&::leaf::Ratio_110_At_Most_Limit_Entry(p->Combat))return false;
    void* teleport=Query_Interface_YK(target,0x30);if(!teleport||reimpl::original<bool(*)(void*,void*)>(0x14063efa0)(teleport,target))return false;
    void* locomotor=Query_Interface_YK(object,1);
    // signature from call site 1406fe25d: RCX interface only, AL predicate, slot 53.
    if(locomotor&&Slot_YK<bool(*)(void*)>(locomotor,53)(locomotor))return false;
    if(!Check_Target_With_Script_Override(self,object,target,nullptr)||Check_Target_Exclusion_With_Script_Override(self,object,target,nullptr))return false;
    if(leaf_h::Random_Unit()>=b->Chance)return false;
    Apply_Named_Object_Effect(self,object,target,0,1);Triple_YK angles;Direction_To_Euler_BV(&angles,&p->Position,&t->Position);angles.X=0;angles.Y=0;Set_Object_Position_Pair(object,&angles.X);Count_Selected_Behaviors_PU(object,1,1);Animate_YK(object,0x21,0,0.2f);Apply_Effect_To_Two_Objects_CG(self,object,target);
    const float first=Get_Modified_Speed_RJ(t->Type,target);const float second=Modified_Player_Value_RH(t->Type,target);const float value=(first+second)*b->Multiplier+b->Base;
    Begin_Teleport_XJ(teleport,target,b->Related_Type);reimpl::original<void(*)(void*,void*,const void*,float,float)>(0x14063fa30)(teleport,target,object,value,b->Secondary);Set_Interface_46_Value(reinterpret_cast<GameObjectClass*>(p),0xd);return true;
}
REIMPL_REPLACE(0x1406fe1b0,leaf::Begin_Teleport_Attack_YK);
bool Begin_Superweapon_Cooldown_YK(void* self) {
    struct Owner {std::uint8_t Pad[0x28];Object_YK* Object;};static_assert(offsetof(Owner,Object)==0x28);auto* b=static_cast<Owner*>(self);
    if(!Check_Global_Chain_Flags())return false;auto* data=b->Object->Superweapon;if(data->State!=4||!data->Target)return false;
    Begin_Battle_Flyby_At_Cursor_YA(engine::camera::Motion_Field<void,0x0>(),b->Object,data->Target,1);data->State=5;data->Timer=_mm_cvttss_si32(_mm_set_ss(static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>())*b->Object->Type->Superweapon_Duration));
    if(void* sound=b->Object->Type->Sound_First)Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),sound,0.0f,0,0);
    if(void* sound=b->Object->Type->Sound_Second)Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),sound,0.0f,0,0);
    if(void* playback=b->Object->Type->Playback)Queue_Playback_TX(audio::Music_Field<void,0x0>(),playback,8,0,0);
    struct Mode {std::uint8_t Pad[0x28];void* Manager;};static_assert(offsetof(Mode,Manager)==0x28);reimpl::original<void(*)(void*)>(0x140341fe0)(static_cast<Mode*>(Game_Mode_YK())->Manager);return true;
}
REIMPL_REPLACE(0x14042a200,leaf::Begin_Superweapon_Cooldown_YK);
void Play_Directional_Turn_YK(void* self,float duration,const void* direction) {
    auto* b=static_cast<Behavior_YK*>(self);auto* idle=b->Object->Idle;if(!idle||!reimpl::original<bool(*)(const void*)>(0x1404ad350)(&idle->Timer_Pair)||idle->Duration!=0.0f||Byte_D1_Of_Ptr_298_Or_Zero(b->Object))return;
    auto previous=Animation_YK(b->Object);if(!gameobject::Animation_Is_Listed(&previous)&&!reimpl::original<bool(*)(std::int32_t)>(0x14027b5e0)(previous))return;
    const bool special=gameobject::Animation_Is_Listed(&previous)||previous==6;std::int32_t animation=special?0x56:0x52;Triple_YK zero{0,0,0},angles;Direction_To_Euler_BV(&angles,&zero,direction);const float delta=::Wrap_Degrees_180(angles.Z-b->Object->Heading);const float absolute=std::fabs(delta);
    // COMISS/JBE selects the side turn for unordered angles too.
    if(!(absolute<45.0f)){if(absolute>135.0f)animation=special?0x55:0x51;else animation=delta>0.0f?(special?0x54:0x50):(special?0x53:0x4f);}
    if(reimpl::original<std::int32_t(*)(void*,std::int32_t)>(0x14038f9e0)(b->Object,animation)&&Change_Object_Animation_YF(b->Object,animation,0xffff,1,b->Object->Type->Turn_Duration,1.0f,0,0,0,0)){idle->Duration=duration;idle->Previous_Animation=previous;}
}
REIMPL_REPLACE(0x14062dde0,leaf::Play_Directional_Turn_YK);

void* Next_Ground_Base_Type_YK(void* self,void* script,void* parameters) {return engine::lua::Query_Next_Base(self,script,parameters,true);}
REIMPL_REPLACE(0x14069a390,leaf::Next_Ground_Base_Type_YK);
bool Set_Object_Action_Visibility_YK(void* self,std::int32_t action,std::uint8_t visible) {
    auto* p=static_cast<Object_YK*>(self);if(!Can_Perform_Object_Action_VN(self,action,1,1)&&visible)return false;
    if(action==1&&visible){void* ability=Query_Interface_YK(self,0x45);if(ability&&tiny::Dword_Field_Equals<0x3c,0>(ability))return false;}
    struct Locomotor_Visibility {std::uint8_t Pad[0x1f0];void* State;};static_assert(offsetof(Locomotor_Visibility,State)==0x1f0);
    if(p->Locomotor){void* state=reinterpret_cast<Locomotor_Visibility*>(p->Locomotor)->State;if(state)Reset_State_If_Last_Item_Unready(state);}
    const auto inverse=static_cast<std::uint8_t>(visible^1);
    if(action==1){
        struct Model {std::uint8_t Pad[0xa8];std::int32_t Index;};static_assert(offsetof(Model,Index)==0xa8);
        if(p->Model){const auto index=static_cast<Model*>(p->Model)->Index;if(index!=-1){void* model=game::Get_Hierarchy_Model(p->Model);if(model){struct Flags {std::uint8_t Pad[0x30];std::uint8_t Value;};static_assert(offsetof(Flags,Value)==0x30);auto* record=static_cast<Flags*>(Pair16_Value_At(model,index));if(record){record->Value&=0xfe;record->Value|=inverse;}}}}
        struct Mode {std::uint8_t Pad[0x10];std::uint32_t Frame;};static_assert(offsetof(Mode,Frame)==0x10);
        struct Stamp {std::uint8_t Pad[0x30];std::uint32_t Frame;};static_assert(offsetof(Stamp,Frame)==0x30);
        for(auto id:{0x10u,0xfu})if(void* record=Query_Interface_YK(self,id)){void* mode=Game_Mode_YK();static_cast<Stamp*>(record)->Frame=(mode?static_cast<Mode*>(mode)->Frame:0)+1;}
    }else if(action==9||action==0x2b){void* model=p->Model;if(model){Set_Visibility_State_VS(model,0,inverse);Set_Visibility_State_VS(model,1,visible);if(action==0x2b){std::uint32_t frames=0;if(p->Model)frames=Model_Get_Animation_Frame_Count_LX(p->Model);const float frame=p->Model?Gated_Float_Or_Minus1(p->Model):-1.0f;const auto remaining=static_cast<std::int32_t>(frames-static_cast<std::uint32_t>(_mm_cvttss_si32(_mm_set_ss(frame)))-1);Animate_YK(self,inverse+0x19,0,(0x1.110a14p-5f),p->Type->Animation_Speed,remaining<0?0:remaining);}}}
    else if(action==0x1d||action==0x3a){if(p->Model)Set_Visibility_State_VS(p->Model,5,visible);}else return false;
    if(p->Visibility_Tag!=-1){void* ability=Query_Interface_YK(self,0x46);if(ability){if(visible)reimpl::original<void(*)(void*,std::int32_t)>(0x14042fde0)(ability,action);else if(!Slot_Flag_Clear_Or_Value_Ordered(ability,action))Refresh_Recharge_Preserving_Fraction_VX(ability,action);}}
    return true;
}
REIMPL_REPLACE(0x1403a4250,leaf::Set_Object_Action_Visibility_YK);
std::uint32_t Update_Target_Aiming_YK(void* self,void* target,std::int32_t frame) {
    auto* b=static_cast<Behavior_YK*>(self);auto* t=static_cast<Object_YK*>(target);if(!t||!b->Object||!t->Combat)return 0x650000;auto* combat=t->Combat;
    // 1404c2f70 reads R8D (frame), even though the decompiler omits it.
    static_cast<::BehaviorClass*>(self)->BehaviorClass::Update(static_cast<::GameObjectClass*>(target), frame);
    auto disable=[&](){if(void* ability=Query_Interface_YK(b->Object,9)){
        // signature from call sites 1406322eb/353: RCX interface, DL=1; slot 27.
        Slot_YK<void(*)(void*,std::uint8_t)>(ability,27)(ability,1);}};
    if(combat->Target&&!Relate_Related_Owner_Pair_Entry(b->Object,static_cast<std::uint32_t>(static_cast<Object_YK*>(combat->Target)->Owner),0))disable();
    if(t->Type->Special_Player&&Game_Mode_YK()){
        void* mode=Game_Mode_YK();
        // signature from call site 14063231c: RCX mode, EDX owner, RAX player; slot 68.
        void* player=Slot_YK<void*(*)(void*,std::int32_t)>(mode,68)(mode,t->Owner);
        if(player&&!engine::calculation::Player_Eligibility(player)){disable();if(Animation_YK(b->Object)!=0x66)Animate_YK(b->Object,0x66,0,0.0f);return 0x650000;}
        if(Animation_YK(b->Object)==0x66){Animate_YK(b->Object,0x67,0,0.0f);return 0x650000;}
        if(Animation_YK(b->Object)==0x67&&Animation_State_YK(b->Object)!=2)return 0x650000;
    }
    auto* own=b->Object->Combat;if(own){if(own->Time!=0.0f){auto* type=b->Object->Type;const float elapsed=static_cast<float>(*engine::simulation::Synchronizer_Field<std::uint32_t,0x0>())/static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>())-combat->Time;if(elapsed>type->Position_Timeout){own->Requested=type->Default_Position;if(Byte_D1_Of_Ptr_298_Or_Zero(b->Object)&&(GameObject_Can_Move_OT(b->Object)||GameObjectClass_Is_Locomotor_State24_OI(b->Object)))own->Requested=type->Alternate_Position;own->Time=0;}}
        if(!own->Updated)Update_Aiming_Bones_PV(self);const bool different=own->Requested.X!=own->Current.X||own->Requested.Y!=own->Current.Y||own->Requested.Z!=own->Current.Z;reimpl::original<void(*)(void*,std::uint8_t)>(0x1403a8080)(b->Object,static_cast<std::uint8_t>(different));}
    return 0x650000;
}
REIMPL_REPLACE(0x140632270,leaf::Update_Target_Aiming_YK);
void* Collect_Planet_Cache_Representatives_YK(void* self) {
    struct Link {std::uint8_t Pad[0x28];void* Next;};static_assert(offsetof(Link,Next)==0x28);
    struct Final_Link {std::uint8_t Pad[0x68];std::intptr_t Value;};static_assert(offsetof(Final_Link,Value)==0x68);
    struct Owner {std::uint8_t Pad[0x28];void* Link;std::uint8_t Pad30[0xa0];void** First;void** Last;};static_assert(offsetof(Owner,Link)==0x28);static_assert(offsetof(Owner,First)==0xd0);static_assert(offsetof(Owner,Last)==0xd8);
    struct Cache {std::uint8_t Pad[0x204];std::uint8_t Changed;};static_assert(offsetof(Cache,Changed)==0x204);
    struct References {
        game_stl::Vector<void*> Value{};
        ~References(){for(auto** it=Value.First;it!=Value.Last;++it)if(*it)Reference_Call_YK(*it,1);if(Value.First)game_stl::Free_Storage(&Value);}
    };
    static References scratch;
    auto* result=&scratch.Value;void** first=result->First;void** last=result->Last;if(first!=last){for(auto it=first;it!=last;++it)if(*it)Reference_Call_YK(*it,1);result->Last=first;}
    auto* p=static_cast<Owner*>(self);void* link=static_cast<Link*>(p->Link)->Next;link=static_cast<Link*>(link)->Next;const auto value=static_cast<Final_Link*>(link)->Value;
    // signatures from call sites: 1404e1c2a slot 7 gets RCX representative and defined RDX input First;
    // 1404e1c97 slot 7 gets RCX representative and EDX index; 1404e1d27 has only RCX defined.
    // 1404e1c3a/55 slot 6 gets RCX only (RDX is volatile or vtable scratch); both return RAX.
    auto cache=[](void* item,std::uintptr_t pass_rdx=0){return Slot_YK<void*(*)(void*,std::uintptr_t)>(item,7)(item,pass_rdx);};auto object=[](void* item){return Slot_YK<void*(*)(void*)>(item,6)(item);};
    std::uint32_t index=0;while(index<static_cast<std::uint64_t>((reinterpret_cast<std::intptr_t>(p->Last)-reinterpret_cast<std::intptr_t>(p->First))>>3)){
        void* item=p->First[index];static_cast<Cache*>(cache(item,reinterpret_cast<std::uintptr_t>(p->First)))->Changed=0;void* owner=object(item);void* planet=Query_Interface_YK(owner,3);owner=object(item);
        if(engine::ai::Conflict_Faction(planet,owner)==value){bool found=false;std::uint32_t j=0;while(j<static_cast<std::uint64_t>((reinterpret_cast<std::intptr_t>(result->Last)-reinterpret_cast<std::intptr_t>(result->First))>>3)){void* record=cache(result->First[j],j);
            // signature from call site 1404e1caa: RCX cache, RDX item, R8D=1, R9D=0; AL match, slot 5.
            if(Slot_YK<bool(*)(void*,void*,std::uint32_t,std::uint32_t)>(record,5)(record,item,1,0)){found=true;break;}++j;}
            if(!found){Reference_Call_YK(item,0);if(result->Last==result->End)Insert_Reference_SV(result,result->Last,&item);else{*result->Last=item;if(item)Reference_Call_YK(item,0);++result->Last;}Reference_Call_YK(item,1);Refresh_Perception_Cache_YA(cache(item),1,1);}
        }++index;
    }return result;
}
REIMPL_REPLACE(0x1404e1b60,leaf::Collect_Planet_Cache_Representatives_YK);
void Activate_First_Group_Object_YK(void* self,std::int32_t group) {
    struct Group {void* Vtable;Object_YK** Data;std::int32_t Count;std::uint32_t Capacity;};static_assert(sizeof(Group)==24);static_assert(offsetof(Group,Data)==8);static_assert(offsetof(Group,Count)==0x10);
    struct Owner {std::uint8_t Pad[0x18c0];Group Groups[77];std::uint8_t Pad1ff8[0xbb];std::uint8_t FlagA;std::uint8_t Pad20b4[0x34];std::uint8_t FlagB;std::uint8_t Pad20e9[0x78f];void(*Callback)(std::uint8_t);};static_assert(offsetof(Owner,Groups)==0x18c0);static_assert(offsetof(Owner,FlagA)==0x20b3);static_assert(offsetof(Owner,FlagB)==0x20e8);static_assert(offsetof(Owner,Callback)==0x2878);
    struct Weapon {std::uint8_t Pad[0x28];std::uint8_t Active;};static_assert(offsetof(Weapon,Active)==0x28);
    auto* p=static_cast<Owner*>(self);if(static_cast<std::uint32_t>(group)-1>0x4b||p->Groups[group].Count<=0)return;auto* object=p->Groups[group].Data[0];if(!object||!Game_Mode_YK())return;void* mode=Game_Mode_YK();
    // signature from call site 1402e05cd: RCX mode, EDX owner, RAX player; slot 68.
    void* player=Slot_YK<void*(*)(void*,std::int32_t)>(mode,68)(mode,object->Owner);if(!player)return;
    if(object->Type->Special_Player==1&&!engine::calculation::Player_Eligibility(player)){Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),*audio::Audio_Constants_Field<void*,0x68>(),0.0f,0,0);return;}
    auto notify=[&](){
        // signature from call sites 1402e065f/6a8/6e5: CL=1; callback-address register is scratch.
        if(p->Callback)p->Callback(1);p->FlagA=0;p->FlagB=0;
    };
    if(object->Weapon_Tag!=-1){if(void* ability=Query_Interface_YK(object,0x2f)){notify();Toggle_Weapon_Activation_YA(ability,object);}}
    else if(object->Activation_Tag!=-1){auto* weapon=static_cast<Weapon*>(object->Weapon);if(weapon&&!weapon->Active){notify();weapon->Active=1;}}
    else if(object->Controller_Tag!=-1){void* controller=reimpl::original<void*(*)(GameObjectClass*)>(0x140394e60)(reinterpret_cast<GameObjectClass*>(object));if(controller){notify();reimpl::original<void(*)(void*,std::uint8_t)>(0x140387d20)(controller,1);}}
    Invoke_Ability_Target_YB(engine::ui::Command_Bar_At<void,0x140b27f60>(),group,2);
}
REIMPL_REPLACE(0x1402e0570,leaf::Activate_First_Group_Object_YK);

void Apply_Healing_To_Nearby_Objects_YK(void* self,void* source) {
    struct Healing {std::uint8_t Pad[0x178];float Radius;std::uint8_t Pad17c[12];std::uint8_t Single;};static_assert(offsetof(Healing,Radius)==0x178);static_assert(offsetof(Healing,Single)==0x188);
    struct Player {std::uint8_t Pad[0x4c];std::int32_t Id;};static_assert(offsetof(Player,Id)==0x4c);
    struct Mode {std::uint8_t Pad[0x18];void* Objects;};static_assert(offsetof(Mode,Objects)==0x18);
    auto* b=static_cast<Healing*>(self);auto* object=static_cast<Object_YK*>(source);
    if(b->Radius<=0.0f){if(!(1.0f>Get_Clamped_Progress_BW(source)))return;Apply_Force_Healing_CX(self,source);Apply_Effect_To_Two_Objects_CG(self,source,nullptr);return;}
    auto owner=object->Owner;if(static_cast<Player*>(collision::Find_Flagged_Owner(::players::Primary_Field<void>()))->Id==owner){owner=Lookup_Value08_Or_Minus_One_LE_Entry(engine::modes::Manager_Field<void,0x0>());if(owner==-1)return;}
    Triple_YK position=object->Position;auto* nearby=static_cast<Dynamic_YK*>(Query_Radius_Objects_VY(static_cast<Mode*>(Game_Mode_YK())->Objects,-1,-1,&position.X,b->Radius,0x7fffffff,0));
    bool found=false;Object_YK* selected=nullptr;float minimum=1.0f;
    for(std::int32_t i=0;i<nearby->Count;++i){auto* candidate=static_cast<Object_YK*>(nearby->Data[i]);if(!candidate||candidate->Team_Tag!=-1||!leaf_h::Test_Object_Against_Owner(static_cast<leaf_h::PairFieldsOwner*>(self),candidate)||!Relate_Flag_Owner_Pair_Entry(candidate,static_cast<std::uint32_t>(owner),0)||!candidate->Model||Get_Active_Hardpoint_Fraction_RQ(candidate)>=1.0f||(candidate->Flags2&4))continue;
        if(b->Single==1){if(minimum>Get_Active_Hardpoint_Fraction_RQ(candidate)){selected=candidate;minimum=Get_Active_Hardpoint_Fraction_RQ(candidate);}}
        else {Apply_Force_Healing_CX(self,candidate);found=true;Apply_Effect_To_Two_Objects_CG(self,nullptr,candidate);}
    }
    if(b->Single==1){if(selected){Apply_Force_Healing_CX(self,selected);found=true;Apply_Effect_To_Two_Objects_CG(self,source,selected);}else goto animation;}
    if(b->Single==0&&found)Apply_Effect_To_Two_Objects_CG(self,source,nullptr);
animation:
    if(leaf::Object_Model_Animation_Count_As<std::int32_t>(source,0x76))Animate_YK(source,found?0x76:0,1,0.1f);
}
REIMPL_REPLACE(0x1406fbf80,leaf::Apply_Healing_To_Nearby_Objects_YK);
void Process_Construction_Request_YK(void* self) {
    struct Request {std::uint8_t Pad[0x24];std::int32_t Owner;std::uint8_t Pad28[0x20];std::int32_t Type;std::int32_t Object;std::uint32_t Flags;std::uint8_t Cancel;std::uint8_t Pad55[3];std::int32_t Category;std::int32_t Index;};
    static_assert(offsetof(Request,Owner)==0x24);static_assert(offsetof(Request,Type)==0x48);static_assert(offsetof(Request,Object)==0x4c);static_assert(offsetof(Request,Flags)==0x50);static_assert(offsetof(Request,Cancel)==0x54);static_assert(offsetof(Request,Category)==0x58);static_assert(offsetof(Request,Index)==0x5c);
    struct Player {std::uint8_t Pad[0x4c];std::int32_t Id;};static_assert(offsetof(Player,Id)==0x4c);
    struct Mode {std::uint8_t Pad[0x18];void* Objects;};static_assert(offsetof(Mode,Objects)==0x18);
    // ObjectUnderConstructionClass, vtable 140868d18. Stack record rsp+40..78.
    struct Construction {void* Vtable;void* Type;std::uint32_t Zero10;std::uint32_t Registry;std::uint32_t Scaled;std::uint32_t Zero1c;std::int32_t Owner;std::uint32_t Flags;std::uint32_t Zero28;std::int32_t Object;std::uint64_t Zero30;};
    static_assert(sizeof(Construction)==0x38);static_assert(offsetof(Construction,Type)==8);static_assert(offsetof(Construction,Registry)==0x14);static_assert(offsetof(Construction,Scaled)==0x18);static_assert(offsetof(Construction,Zero1c)==0x1c);static_assert(offsetof(Construction,Owner)==0x20);static_assert(offsetof(Construction,Flags)==0x24);static_assert(offsetof(Construction,Zero28)==0x28);static_assert(offsetof(Construction,Object)==0x2c);static_assert(offsetof(Construction,Zero30)==0x30);
    auto* p=static_cast<Request*>(self);void* player=collision::Find_Owner_By_Index(::players::Primary_Field<void>(),p->Owner);void* type=p->Type==0x7fff?nullptr:foundation::Type_Directory_Element_As<void>(foundation::Type_Directory_Field<void,0x0>(),p->Type);
    auto* mode=static_cast<Mode*>(Find_Child_By_Id(engine::modes::Manager_Field<void,0x0>(),0));auto* object=static_cast<Object_YK*>(collision::Find_Object_By_Id(mode->Objects,p->Object));
    // signature from call site 14052433a: RCX object, EDX=6; R8 is vtable scratch, slot 2, RAX interface.
    void* ability=Query_Interface_YK(object,6);
    if(p->Cancel==1){if(!type)Cancel_First_Task_YA(ability,object,p->Category,player,1);else if(p->Index==-1)Remove_Task_Of_Type_YC(ability,object,p->Category,type,player,1);else Remove_Queued_Task_YF(ability,object,p->Category,type,player,p->Index,1);return;}
    if(Can_Produce_Type_WC(player,type,object,1,0,nullptr,nullptr)){if(ability)Queue_Object_Construction_WP(ability,object,type,player,p->Flags);return;}
    Construction record;engine::production::Install_Construction_Table(&record);record.Type=type;record.Zero10=0;record.Registry=0;record.Scaled=0;record.Owner=static_cast<Player*>(player)->Id;record.Flags=p->Flags;record.Zero28=0;record.Object=p->Object;record.Zero30=0;Set_Registry_Value_And_Scaled(&record.Registry,0.0f);record.Zero1c=0;
    void* dispatcher=engine::signals::Get_Dispatcher();
    Dispatch_Optional_Signal_UB(dispatcher,object->Signal,3,reinterpret_cast<std::uintptr_t>(&record));
}
REIMPL_REPLACE(0x1405242c0,leaf::Process_Construction_Request_YK);

bool Update_Movement_Animation_YK(void* self,std::uint32_t* status) {
    auto* b=static_cast<Behavior_YK*>(self);if(!b->Object->Locomotor||!b->Object->Type){*status=0x80650001;return true;}
    Advance_Movement_Along_Path_VG(self);std::int32_t animation=-1,frame=0;std::uint32_t selector=0xffff;float speed=1.0f,duration=0.0f;auto* locomotor=b->Object->Locomotor;
    if(locomotor){if(locomotor->Special){animation=0x73;speed=b->Object->Type->Special_Speed;}
        else if(auto* type=b->Object->Type){const auto current=Animation_YK(b->Object);const float movement=locomotor->Speed;const float maximum=collision::Collision_Type_Speed(type,b->Object);animation=Is_Unit_Ability_Enabled_VU(b->Object,7,1)?0x43:2;const auto uses_frame=type->Uses_Frame;
            if(b->Object->Flags1&2)animation=0x3d;else if(!uses_frame&&movement==0.0f)animation=Get_Dominant_Relation_WC(b->Object);
            speed=Movement_Time_Factor_PT(type,b->Object);if(Owner_Flag_Or_Zero(b->Object)==1)gameobject::Get_Locomotor_State(reinterpret_cast<GameObjectClass*>(b->Object),&animation,&selector,&speed);
            bool frame_from_locomotor=uses_frame!=0;
            if(animation==2){if(!uses_frame&&Object_Animation_Frame_Count_ML(b->Object,0x42)!=0){bool force_turn=false;bool keep_move=false;
                    if(current==0x42&&gameobject::Model_Flag_108(b->Object))force_turn=true;
                    else if(current==2&&gameobject::Model_Flag_108(b->Object))keep_move=true;
                    if(!keep_move&&(maximum**engine::config::Game_Constants_Field<float,0x1504>()>movement||force_turn)){animation=0x42;speed=Turn_Time_PS(type,b->Object);}else {animation=2;speed=Movement_Time_Factor_PT(type,b->Object);}
                    const float ratio=locomotor->Speed/maximum;speed=(ratio>locomotor->Minimum_Ratio?ratio:locomotor->Minimum_Ratio)*speed;frame_from_locomotor=false;
                }else {const float ratio=movement/maximum;speed=speed*(ratio>locomotor->Minimum_Ratio?ratio:locomotor->Minimum_Ratio);}}
            if(frame_from_locomotor)frame=_mm_cvttss_si32(_mm_set_ss(locomotor->Frame));
            else {if((current==2&&animation==0x42)||(current==0x42&&animation==2)){const auto old_count=static_cast<std::int32_t>(Object_Animation_Frame_Count_ML(b->Object,current));const auto new_count=static_cast<std::int32_t>(Object_Animation_Frame_Count_ML(b->Object,animation));const float current_frame=gameobject::Get_Unknown2A0_Float_Or_Minus_One(reinterpret_cast<GameObjectClass*>(b->Object));frame=_mm_cvttss_si32(_mm_set_ss(static_cast<float>(new_count)*(current_frame/static_cast<float>(old_count))));if(frame<0)frame=0;else if(frame>new_count-1)frame=new_count-1;}
                else {const auto count=static_cast<std::int32_t>(Object_Animation_Frame_Count_ML(b->Object,animation));frame=count>0?foundation::random_integer(engine::simulation::Random_State_Field<std::uint32_t>(),0,count-1):0;}duration=*engine::config::Game_Constants_Field<float,0x1518>();}
        }}
    if(Animation_YK(b->Object)!=animation){Change_Object_Animation_YF(b->Object,animation,selector,1,duration,speed,0,0,0,0);if(Object_Animation_Frame_Count_ML(b->Object,animation))reimpl::original<void(*)(void*,std::int32_t,std::uint8_t)>(0x1403a7af0)(b->Object,frame,0);}
    if(Animation_YK(b->Object)!=-1){ // 140265550 confirms XMM1 float; the existing integer accessor declaration has the wrong ABI.
        reimpl::original<void(*)(void*,float,std::uint8_t)>(0x1403a7b70)(b->Object,speed,0);}
    return true;
}
REIMPL_REPLACE(0x14061f840,leaf::Update_Movement_Animation_YK);

#pragma warning(push)
#pragma warning(disable:4701) // Required unwritten stack copy on the original kind=1/null-mode path.
void Issue_Cursor_Target_Event_YK(void* self,const float* mouse) {
    struct Selection {std::uint8_t Pad[0xec];std::int32_t Id;std::uint8_t Padf0[0xec0];void* Audio;};static_assert(offsetof(Selection,Id)==0xec);static_assert(offsetof(Selection,Audio)==0xfb0);
    struct Controller {std::uint8_t Pad[0x818];std::int32_t Index;std::uint8_t Pad81c[4];Selection* Selected;};static_assert(offsetof(Controller,Index)==0x818);static_assert(offsetof(Controller,Selected)==0x820);
    struct Mode {std::uint8_t Pad[0x90];void* Camera;};static_assert(offsetof(Mode,Camera)==0x90);
    struct Successor {std::uint8_t Pad[0x40];std::uint8_t Units[16];};static_assert(offsetof(Successor,Units)==0x40);
    struct Node {std::uint8_t Pad[0x20];std::int32_t* Values;};static_assert(offsetof(Node,Values)==0x20);
    struct Player_Type {std::uint8_t Pad[0x2270];void* Audio;};static_assert(offsetof(Player_Type,Audio)==0x2270);
    struct Player {std::uint8_t Pad[0x68];Player_Type* Type;};static_assert(offsetof(Player,Type)==0x68);
    auto* p=static_cast<Controller*>(self);if(!p->Selected)return;auto* manager=engine::modes::Manager_Field<void,0x0>();void* successor=nullptr;if(!Is_Unblocked_Tactical_Owner_NA(manager)){successor=Find_Successor_Field_498_Entry(manager,Game_Mode_YK());if(!successor)return;}
    // signature from call site 140036379: RCX mode only defined, slot 28, EAX kind.
    const auto kind=Game_Mode_YK()?Mode_Kind_YK():*engine::modes::Manager_Field<std::int32_t,0x1c>();Triple_YK position; // Original kind=1/null-mode path only copies the unwritten local.
    if(kind==1){if(Game_Mode_YK())Screen_Terrain_Point_TA(Game_Mode_YK(),_mm_cvttss_si32(_mm_set_ss(mouse[0])),_mm_cvttss_si32(_mm_set_ss(mouse[1])),&position.X);}
    else {struct Ray_Vector {Triple_YK Value;std::uint32_t Padding;};static_assert(sizeof(Ray_Vector)==16);Ray_Vector origin,direction;Camera_Pixel_Ray_RY(static_cast<Mode*>(Game_Mode_YK())->Camera,_mm_cvttss_si32(_mm_set_ss(mouse[0])),_mm_cvttss_si32(_mm_set_ss(mouse[1])),&origin.Value.X,&direction.Value.X);const float z=origin.Value.Z+direction.Value.Z*10000.0f;position.Z=0.0f;position.X=((origin.Value.X+direction.Value.X*10000.0f)-origin.Value.X)/(z-origin.Value.Z)*(0.0f-origin.Value.Z)+origin.Value.X;position.Y=((origin.Value.Y+direction.Value.Y*10000.0f)-origin.Value.Y)/(z-origin.Value.Z)*(0.0f-origin.Value.Z)+origin.Value.Y;}
    auto* players=::players::Primary_Field<leaf_c::PointerList>();Node* node=nullptr;const bool tactical=Is_Unblocked_Tactical_Owner_NA(manager);if(!tactical){auto key=leaf_c::Current_Pointer_Field_4C(players);std::uintptr_t result[2];node=*static_cast<Node**>(Insert_Persistent_Units_QP(static_cast<Successor*>(successor)->Units,result,&key));}
    auto* event=new ReinforceEventClass();
    event->Unknown_0x48=tactical?p->Selected->Id:node->Values[p->Index];
    event->Unknown_0x4c=position.X;
    event->Unknown_0x50=position.Y;
    event->Unknown_0x54=position.Z;
    Add_Outgoing_Event_SL(events::Outgoing_Field<void>(),event);
    if(p->Selected){auto* player=static_cast<Player*>(leaf_c::Current_Pointer(players));void* audio=p->Selected->Audio;if(!audio)audio=player->Type->Audio;if(audio)Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),audio,0.0f,0,0);}
    Clear_Selection_References_YF(self,0);
}
REIMPL_REPLACE(0x140036300,leaf::Issue_Cursor_Target_Event_YK);
#pragma warning(pop)

bool Begin_Link_Effect_YK(void* self,void* source,void* target) {
    struct Effect {std::uint8_t Pad[0x180];game_stl::String Name;game_stl::String Source_Bone;game_stl::String Target_Bone;};static_assert(offsetof(Effect,Name)==0x180);static_assert(offsetof(Effect,Source_Bone)==0x1a0);static_assert(offsetof(Effect,Target_Bone)==0x1c0);
    struct Target_Record {Object_YK* Object;std::uint8_t Unwritten[0x48];};static_assert(sizeof(Target_Record)==0x50);
    struct Matrix {float Rows[3][4];};static_assert(sizeof(Matrix)==0x30);
    auto* object=static_cast<Object_YK*>(source);auto* destination=static_cast<Object_YK*>(target);if(!object)return false;Object_YK* effective=object;
    // signature from call site 14070c5c0: entry RCX self, RDX source, R8 target, slot 11 -> RAX object.
    if(object->Team_Tag!=-1&&object->Team){effective=Slot_YK<Object_YK*(*)(void*,void*,void*)>(self,11)(self,source,target);if(!effective)return false;}
    // signature from call site 14070c5db: RCX self, RDX source, R8 target; R9 vtable scratch, slot 5 -> AL.
    if(!Slot_YK<bool(*)(void*,void*,void*)>(self,5)(self,source,target))return false;auto* data=object->Ability;if(!data||leaf::Object_Model_Animation_Count_As<std::uint32_t>(effective,0x5b)<1)return false;
    foundation::free_dynamic_vector_storage(&data->Source_Indices);foundation::free_dynamic_vector_storage(&data->Target_Indices);foundation::free_dynamic_vector_storage(&data->Targets);Tidy_Texture_References_OU(&data->Effects);
    if(Animation_YK(effective)==0x5b&&Animation_State_YK(effective)!=2)return false;
    if(void* ability=Query_Interface_YK(source,1)){
        // signature from call site 14070c68d: RCX interface only; RDX vtable scratch, slot 53 -> AL blocked.
        if(Slot_YK<bool(*)(void*)>(ability,53)(ability))return false;}
    if(!Check_Target_With_Script_Override(self,source,target,nullptr)||Check_Target_Exclusion_With_Script_Override(self,source,target,nullptr))return false;
    Triple_YK angles;Direction_To_Euler_BV(&angles,&effective->Position,&destination->Position);angles.X=0;angles.Y=0;Set_Object_Position_Pair(effective,&angles.X);Count_Selected_Behaviors_PU(effective,1,1);Animate_YK(effective,0x5b,0,0.1f);
    auto* first=static_cast<Target_Record*>(reimpl::original<void*(*)(std::size_t)>(0x140769c9c)(0x50));first->Object=destination;Target_Record* second=nullptr;
    if(destination){auto* related=(destination->Flags0&0x40)&&destination->Parent?static_cast<Object_YK*>(destination->Parent):destination;second=static_cast<Target_Record*>(reimpl::original<void*(*)(std::size_t)>(0x140769c9c)(0x50));second->Object=related;}
    Triple_YK source_position; ::gameobject::Position_With_Type_Offset<Triple_YK*, Triple_YK*>(effective,&source_position);auto* settings=static_cast<Effect*>(self);auto source_index=Find_Owner_String_Index_RW(game::Get_Hierarchy_Model(effective->Model),settings->Source_Bone.c_str());
    if(source_index>=0){Matrix matrix;alHModel_Copy_Matrix_NF(game::Get_Hierarchy_Model(effective->Model),source_index,&matrix);source_position={matrix.Rows[0][3],matrix.Rows[1][3],matrix.Rows[2][3]};}
    if(auto* end=first->Object){Triple_YK target_position; ::gameobject::Position_With_Type_Offset<Triple_YK*, Triple_YK*>(end,&target_position);auto target_index=Find_Owner_String_Index_RW(game::Get_Hierarchy_Model(end->Model),settings->Target_Bone.c_str());if(target_index>=0){Matrix matrix;alHModel_Copy_Matrix_NF(game::Get_Hierarchy_Model(end->Model),target_index,&matrix);target_position={matrix.Rows[0][3],matrix.Rows[1][3],matrix.Rows[2][3]};}
        if(void* effect=Spawn_Template_SV(&engine::graphics::Lightning_Templates(),&source_position.X,&target_position.X,&settings->Name,0)){
            if(void* scene=reinterpret_cast<void*>(GameObjectClass_Get_Render_Scene_OZ(effective))){
                // signature from call site 14070c909: RCX scene only, RDX vtable scratch; slot 15 -> RAX owner.
                if(void* owner=Slot_YK<void*(*)(void*)>(scene,15)(scene)){
                    // signature from call site 14070c91a: RCX owner, RDX effect; R8 vtable scratch; slot 21, ignored return.
                    Slot_YK<void(*)(void*,void*)>(owner,21)(owner,effect);}}
            Add_Vector_Dword_BV(&data->Source_Indices,&source_index);Add_Vector_Dword_BV(&data->Target_Indices,&target_index);Dynamic_Vector_Add_Pointer(&data->Targets,second);
            // signatures from 14070c94d/9b0/9bd/9c5: RCX reference only; slots 0 Add_Ref and 1 Release.
            Reference_Call_YK(effect,0);const auto capacity=static_cast<std::int32_t>(data->Effects.Capacity<<1)>>1;if(data->Effects.Count>=capacity){const auto increment=capacity/10<10?10:capacity/10;Resize_Texture_References_PO(&data->Effects,capacity+increment,0,1);}auto** entries=data->Effects.Data;const auto index=data->Effects.Count++;void* previous=entries[index];if(previous!=effect){if(previous)Reference_Call_YK(previous,1);entries[index]=effect;Reference_Call_YK(effect,0);}Reference_Call_YK(effect,1);
        }}
    Apply_Effect_To_Two_Objects_CG(self,source,second->Object);Set_Interface_46_Value(reinterpret_cast<GameObjectClass*>(source),0x15);reimpl::original<void(*)(void*,std::size_t)>(0x140769c94)(second,0);reimpl::original<void(*)(void*,std::size_t)>(0x140769c94)(first,0);return true;
}
REIMPL_REPLACE(0x14070c580,leaf::Begin_Link_Effect_YK);

void Update_Ability_Availability_YK(void* self,void* object,void* context,void* target) {
    struct Availability {std::uint8_t Pad[0x28];void* Relations;std::uint8_t Pad30[0x280];std::uint8_t Enabled;std::uint8_t Pad2b1[3];std::int32_t Timer;std::int32_t Owner;};static_assert(offsetof(Availability,Relations)==0x28);static_assert(offsetof(Availability,Enabled)==0x2b0);static_assert(offsetof(Availability,Timer)==0x2b4);static_assert(offsetof(Availability,Owner)==0x2b8);
    struct Player_Type {std::uint8_t Pad[0x20a8];std::uint8_t Enabled;};static_assert(offsetof(Player_Type,Enabled)==0x20a8);
    struct Player {std::uint8_t Pad[0x4c];std::int32_t Id;std::uint8_t Pad50[0x18];Player_Type* Type;};static_assert(offsetof(Player,Id)==0x4c);static_assert(offsetof(Player,Type)==0x68);
    struct Mode {std::uint8_t Pad[0x18];void* Objects;};static_assert(offsetof(Mode,Objects)==0x18);
    if(!object||!context||!target)return;
    // signature from call site 140360dd1: all four entry argument registers untouched; slot 30 -> AL.
    if(!Slot_YK<bool(*)(void*,void*,void*,void*)>(self,30)(self,object,context,target)||!static_cast<Object_YK*>(object)->Type->Eligible)return;auto* p=static_cast<Availability*>(self);if(!p->Relations)return;
    auto disable=[&](){p->Enabled=0;p->Timer=-1;p->Owner=-1;};
    for(std::int32_t i=0;i<static_cast<std::int32_t>(::players::Primary_Count());++i){auto* player=static_cast<Player*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),i));if(!player||!reimpl::original<bool(*)(void*,std::int32_t,std::int32_t)>(0x1403464b0)(p->Relations,0x15,player->Id))continue;
        auto* owner=static_cast<Player*>(target);if(!owner->Type->Enabled){disable();return;}Triple_YK zero{0,0,0};auto* query=static_cast<Dynamic_YK*>(Filter_Objects_KX(static_cast<Mode*>(Game_Mode_YK())->Objects,0x3d,-1,-1,&zero.X,0.0f,0x7fffffff,-1));if(!query)return;
        // The original local vector retains its heap-allocation bit throughout; game-new alternatives are unreachable.
        auto heap=*reimpl::at<HANDLE(*)()>(reimpl::Import::KERNEL32_GetProcessHeap);auto alloc=*reimpl::at<void*(*)(HANDLE,DWORD,SIZE_T)>(reimpl::Import::KERNEL32_HeapAlloc);auto realloc=*reimpl::at<void*(*)(HANDLE,DWORD,void*,SIZE_T)>(reimpl::Import::KERNEL32_HeapReAlloc);auto free=*reimpl::at<BOOL(*)(HANDLE,DWORD,void*)>(reimpl::Import::KERNEL32_HeapFree);Object_YK** entries=nullptr;std::int32_t count=0;std::uint32_t capacity=0x80000000;
        for(std::int32_t j=0;j<query->Count;++j){auto* candidate=static_cast<Object_YK*>(query->Data[j]);if(!candidate||!candidate->Type->Eligible)continue;const auto limit=static_cast<std::int32_t>(capacity<<1)>>1;if(count>=limit){const auto grow=limit/10<10?10:limit/10;const auto next=static_cast<std::uint32_t>(limit)+static_cast<std::uint32_t>(grow);if(next==0){if(entries){free(heap(),0,entries);capacity&=0x80000000;entries=nullptr;count=0;}}
                else {const auto bytes=static_cast<std::size_t>(static_cast<std::int64_t>(static_cast<std::int32_t>(next)))*8;if(!entries){entries=static_cast<Object_YK**>(alloc(heap(),0,bytes));count=0;}else {entries=static_cast<Object_YK**>(realloc(heap(),0,entries,bytes));if(count>static_cast<std::int32_t>(next))count=static_cast<std::int32_t>(next);}capacity=(capacity&0x80000000)|(next&0x7fffffff);}}
            entries[count++]=candidate;}
        bool enabled=count>0;for(std::int32_t j=0;j<count;++j){auto* candidate=entries[j];if(candidate&&candidate!=object&&!Child_Id_Lookup_Then_Flag_Clear(candidate,target,0)){enabled=false;break;}}
        if(enabled){p->Enabled=1;p->Timer=Round_Float_To_Int(static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>())**engine::config::Game_Constants_Field<float,0x11b30>());p->Owner=owner->Id;Play_Timer_Warning_YB(self);}else disable();if(entries)free(heap(),0,entries);return;
    }
}
REIMPL_REPLACE(0x140360d90,leaf::Update_Ability_Availability_YK);

void Create_Terrain_Blend_YK(void* self,void* terrain,std::int32_t tile_x,std::int32_t tile_y,std::int32_t first,std::int32_t second) {
    engine::graphics::Build_Terrain_Blend(self,terrain,tile_x,tile_y,first,second);
}
} // namespace leaf
