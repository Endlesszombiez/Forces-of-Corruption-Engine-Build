#include "game/modes/land_search.hpp"
#include "game/ai/perceptual_wrappers.hpp"
#include "game/modes/terrain_grid.hpp"
#include "game/ui/story_summary.hpp"
#include "game/gameobject/behavior_queries.hpp"
#include "game/behaviors/locomotor_runtime.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include "game/gameobject/go_c/position_query.hpp"
#include "game/gameobject/animation_state.hpp"
#include "game/leaf/leaf_g/ratio_predicate.hpp"
#include "game/leaf/leaf_l/keyed_lookup.hpp"
#include "game/leaf/leaf_aj/index_record.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/ai/perception_tokens.hpp"
#include "game/render/lightning.hpp"
#include "game/audio/speech_database.hpp"
#include "game/audio/music_database.hpp"
#include "game/ui/targeting_hud.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/simulation/auto_resolve.hpp"
#include "game/simulation/random_state.hpp"
#include "game/render/model_animations.hpp"
#include "game/modes/manager.hpp"
#include "game/signals/runtime.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/audio/lifecycle.hpp"
#include "game/render/player_palette.hpp"
#include "game/render/lazy_colors.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/render/mesh_loading.hpp"
#include "game/render/render_target_state.hpp"
#include "game/localization/database.hpp"
#include "game/io/archive_manager.hpp"
#include "game/timing/clock.hpp"
#include "game/players/registry_access.hpp"
#include "game/net/float_quantizer.hpp"
#include "game/leaf/leaf_oz/leaf_api_oz.hpp"
#include "game/leaf/leaf_ou/leaf_api_ou.hpp"
#include "game/leaf/leaf_po/leaf_api_po.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_cd/leaf_api_cd.hpp"
#include "game/leaf/leaf_lt/leaf_api_lt.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_tu/leaf_api_tu.hpp"
#include "game/leaf/leaf_kh/leaf_api_kh.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/render/model_hierarchy.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_vl/leaf_api_vl.hpp"
#include "game/leaf/leaf_lh/leaf_api_lh.hpp"
#include "game/leaf/leaf_lk/leaf_api_lk.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_ap/leaf_api_ap.hpp"
#include "game/leaf/leaf_kw/leaf_api_kw.hpp"
#include "game/leaf/leaf_tf/leaf_api_tf.hpp"
#include "game/leaf/leaf_tp/leaf_api_tp.hpp"
#include "game/leaf/leaf_ts/leaf_api_ts.hpp"
#include "game/leaf/leaf_vf/leaf_api_vf.hpp"
#include "game/leaf/leaf_vi/leaf_api_vi.hpp"
#include "game/leaf/leaf_uy/leaf_api_uy.hpp"
#include "game/leaf/leaf_ve/leaf_api_ve.hpp"
#include "game/leaf/leaf_wn/leaf_api_wn.hpp"
#include "game/leaf/leaf_us/leaf_api_us.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_iv/leaf_api_iv.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_ug/leaf_api_ug.hpp"
#include "game/leaf/leaf_um/leaf_api_um.hpp"
#include "game/leaf/leaf_wd/leaf_api_wd.hpp"
#include "game/leaf/leaf_ws/leaf_api_ws.hpp"
#include "game/leaf/leaf_ah/leaf_api_ah.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/ability/perceptual_evaluator.hpp"
#include "game/leaf/leaf_av/leaf_api_av.hpp"
#include "game/leaf/leaf_cx/leaf_api_cx.hpp"
#include "game/leaf/leaf_qr/leaf_api_qr.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_tg/leaf_api_tg.hpp"
#include "game/leaf/leaf_va/leaf_api_va.hpp"
#include "game/leaf/leaf_yd/leaf_api_yd.hpp"
#include "game/leaf/leaf_cw/leaf_api_cw.hpp"
#include "game/leaf/leaf_io/leaf_api_io.hpp"
#include "game/leaf/leaf_ku/leaf_api_ku.hpp"
#include "game/leaf/leaf_uk/leaf_api_uk.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include "game/leaf/leaf_rd/leaf_api_rd.hpp"
#include "game/leaf/leaf_ra/leaf_api_ra.hpp"
#include "game/collision/collision_common.hpp"
#include "game/datapack/dp_f/locomotor_data_pack.hpp"
#include "game/leaf/leaf_bu/leaf_api_bu.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_ge/leaf_api_ge.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/leaf/leaf_sg/leaf_api_sg.hpp"
#include "game/leaf/leaf_st/leaf_api_st.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_cg/leaf_api_cg.hpp"
#include "game/leaf/leaf_pu/leaf_api_pu.hpp"
#include <intrin.h>
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_sf/leaf_api_sf.hpp"
#include "game/leaf/leaf_sq/leaf_api_sq.hpp"
#include "game/leaf/leaf_uz/leaf_api_uz.hpp"
#include "game/leaf/leaf_uc/leaf_api_uc.hpp"
#include "game/leaf/leaf_yb/leaf_api_yb.hpp"
#include "game/leaf/leaf_ye/leaf_api_ye.hpp"
#include "game/leaf/leaf_lv/leaf_api_lv.hpp"
#include "game/leaf/leaf_mf/leaf_api_mf.hpp"
#include "game/leaf/leaf_yg/leaf_api_yg.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/core/debug.hpp"
#include <d3d9.h>
#include <cstring>
#include "core/hook.hpp"
#include "game/ui/named_control.hpp"
#include "game/leaf/leaf_ym/leaf_api_ym.hpp"
#include "game/leaf/leaf_yf/leaf_api_yf.hpp"
#include "game/leaf/leaf_ya/leaf_api_ya.hpp"
#include "game/leaf/leaf_yc/leaf_api_yc.hpp"
#include "game/leaf/leaf_cm/leaf_api_cm.hpp"
#include "game/leaf/leaf_oq/leaf_api_oq.hpp"
#include "game/leaf/leaf_os/leaf_api_os.hpp"
#include "game/leaf/leaf_op/leaf_api_op.hpp"
#include "game/leaf/leaf_wc/leaf_api_wc.hpp"
#include "game/leaf/leaf_j/leaf_api_j.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/foundation/random_hash.hpp"
#include "game/gameobject/go_d/go_d.hpp"
#include "game/statics/msvc_stl.hpp"
#include <cstddef>
#include <cmath>
#include <cstdint>

namespace {
// Original class names unknown; fields are evidenced by the assigned routines.
struct Animation_Settings_YM {
    std::uint8_t Pad00[0x30]; std::uint8_t Mode;
    std::uint8_t Pad31[6]; std::uint8_t Conditional;
    std::uint8_t Pad38[0x77]; std::uint8_t Idle_Disabled;
};
static_assert(offsetof(Animation_Settings_YM,Mode)==0x30);
static_assert(offsetof(Animation_Settings_YM,Conditional)==0x37);
static_assert(offsetof(Animation_Settings_YM,Idle_Disabled)==0xaf);
struct Idle_State_YM { std::uint8_t Pad00[0xf4]; std::uint8_t Enabled; };
static_assert(offsetof(Idle_State_YM,Enabled)==0xf4);
struct Animation_Record_YM { std::uint8_t Pad00[8]; std::uint32_t Animation; float Speed; std::uint32_t Transition; std::int32_t Deadline; };
static_assert(offsetof(Animation_Record_YM,Animation)==8);
static_assert(offsetof(Animation_Record_YM,Speed)==0xc);
static_assert(offsetof(Animation_Record_YM,Transition)==0x10);
static_assert(offsetof(Animation_Record_YM,Deadline)==0x14);
struct Animation_Slots_YM { std::uint8_t Pad00[0xb0]; void* Slots; };
static_assert(offsetof(Animation_Slots_YM,Slots)==0xb0);
struct Object_State_YM { std::uint8_t Pad00[0x50]; std::int32_t Kind; };
static_assert(offsetof(Object_State_YM,Kind)==0x50);
struct Object_YM {
    void** Vtable; std::uint8_t Pad08[0xc0]; Object_State_YM* State;
    std::uint8_t PadD0[0x20]; Idle_State_YM* Idle;
    std::uint8_t PadF8[0x98]; Animation_Record_YM* Animation;
    std::uint8_t Pad198[0x100]; Animation_Settings_YM* Settings;
    Animation_Slots_YM* Model; std::uint8_t Pad2A8[0xfa];
    std::uint8_t Flags; std::uint8_t Pad3A3[4]; std::uint8_t Active;
};
static_assert(offsetof(Object_YM,State)==0xc8);
static_assert(offsetof(Object_YM,Idle)==0xf0);
static_assert(offsetof(Object_YM,Animation)==0x190);
static_assert(offsetof(Object_YM,Settings)==0x298);
static_assert(offsetof(Object_YM,Model)==0x2a0);
static_assert(offsetof(Object_YM,Flags)==0x3a2);
static_assert(offsetof(Object_YM,Active)==0x3a7);
struct Mode_YM { std::uint8_t Pad00[0x10]; std::int32_t Frame; std::uint8_t Pad14[0x2c]; void* Bombardment; };
static_assert(offsetof(Mode_YM,Frame)==0x10);
static_assert(offsetof(Mode_YM,Bombardment)==0x40);
struct Muzzle_YM { std::uint8_t Pad00[0xa0]; Object_YM* Object; };
static_assert(offsetof(Muzzle_YM,Object)==0xa0);
struct Bombardment_YM { std::uint8_t Pad00[0x24]; std::int32_t Player; std::uint8_t Pad28[0x20]; float Position[3]; };
static_assert(offsetof(Bombardment_YM,Player)==0x24);
static_assert(offsetof(Bombardment_YM,Position)==0x48);
struct Perception_YM { std::uint8_t Pad00[0x10]; void* Special; game_stl::Vector<void*> Categories[6]; };
static_assert(offsetof(Perception_YM,Special)==0x10);
static_assert(offsetof(Perception_YM,Categories)==0x18);
bool Contains_YM(const game_stl::Vector<void*>* v,void* item) {
    const auto count=static_cast<std::uint64_t>((reinterpret_cast<std::intptr_t>(v->Last)-reinterpret_cast<std::intptr_t>(v->First))>>3);
    for(std::uint32_t i=0; i<count; ++i) if(v->First[i]==item) return true;
    return false;
}
}
namespace leaf {
void Clear_Global_Selection_YM(std::uint8_t sound) { Clear_Selection_References_YF(engine::ui::HUD_Field<void,0x0>(),sound); }
REIMPL_REPLACE(0x140037920,leaf::Clear_Global_Selection_YM);
void* Find_Filtered_Perception_YM(void* self,std::uint32_t category,std::uintptr_t,void* excluded,void* included) {
    auto* s=static_cast<Perception_YM*>(self);
    if(category==4) return s->Special;
    if(category>5) return nullptr;
    Refresh_Perception_Cache_YA(self,static_cast<std::int32_t>(category),0);
    auto& v=s->Categories[category];
    auto* first=v.First;
    const auto count=static_cast<std::uint64_t>((reinterpret_cast<std::intptr_t>(v.Last)-reinterpret_cast<std::intptr_t>(first))>>3);
    for(std::uint32_t i=0;i<count;++i) {
        void* item=first[i];
        if(excluded && Contains_YM(static_cast<game_stl::Vector<void*>*>(excluded),item)) continue;
        auto* allow=static_cast<game_stl::Vector<void*>*>(included);
        if(!allow || allow->First==allow->Last || Contains_YM(allow,item)) return item;
    }
    return nullptr;
}
REIMPL_REPLACE(0x140664450,leaf::Find_Filtered_Perception_YM);
void Begin_Special_Animation_YM(void*,void* object) {
    auto* s=static_cast<Object_YM*>(object);
    if(s->State && s->State->Kind==4) {
        Change_Object_Animation_YF(object,0x2b,0,0,0.0f,1.15f,0,0,0,0);
        Set_Flag_Pair(s->Model,1);
        s->Flags|=1;
        Set_Hierarchy_Model_Flag_OS(s->Model,1);
        reimpl::original<void(*)(void*,float,std::uint8_t)>(0x1403a7b30)(object,0.0f,0);
        s->Active=1;
    }
}
REIMPL_REPLACE(0x140643a30,leaf::Begin_Special_Animation_YM);
bool Hide_Muzzle_Flash_YM(void* self) {
    auto* s=static_cast<Muzzle_YM*>(self);
    if(s->Object) {
        auto* object=s->Object;
        const float duration=foundation::random_range(engine::simulation::Random_State_Field<std::uint32_t>(),0.1f,0.5f);
        if(!Change_Object_Animation_YF(object,6,0xffff,1,duration,1.0f,0,0,0,0)) {
            auto* settings=object->Settings;
            auto group=Get_Dominant_Relation_WC(object);
            Change_Object_Animation_YF(object,group,0,settings->Mode,0.1f,1.0f,0,0,0,0);
        }
        Set_Muzzle_Flash_Visibility_CM(self,0);
    }
    return true;
}
REIMPL_REPLACE(0x14071ec30,leaf::Hide_Muzzle_Flash_YM);
void Update_Bombardment_Position_YM(void* self) {
    auto* s=static_cast<Bombardment_YM*>(self);
    auto quantize=net::Quantize_Range;
    auto* grid=net::Event_Quantizers().data();
    s->Position[0]=quantize(grid,s->Position[0],1);
    s->Position[1]=quantize(grid,s->Position[1],2);
    s->Position[2]=quantize(grid,s->Position[2],3);
    const double absolute=foundation::Absolute(static_cast<double>(s->Position[2]));
    if(static_cast<float>(absolute)<0.0001f) s->Position[2]=0.0f;
    auto* mode=*engine::modes::Manager_Field<Mode_YM*,0x38>();
    void* target=mode->Bombardment;
    if(target && Point_Outside_Object_Radii_OQ(target,s->Player,s->Position)) Begin_Planetary_Bombardment_YC(target,s->Player,s->Position);
}
REIMPL_REPLACE(0x14052aff0,leaf::Update_Bombardment_Position_YM);
bool Schedule_Animation_YM(void*,void* object,std::uint32_t animation,float duration,std::uint32_t transition,float speed) {
    auto* s=static_cast<Object_YM*>(object);
    if(!s || !s->Animation) return false;
    auto* record=s->Animation;
    auto* mode=*engine::modes::Manager_Field<Mode_YM*,0x38>();
    const auto frame=mode?mode->Frame:0;
    record->Animation=animation;
    record->Speed=speed;
    record->Deadline=static_cast<std::int32_t>(static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>())*duration+static_cast<float>(frame)+0.5f);
    record->Transition=transition;
    std::int32_t repeats=0;
    if(s->Model && s->Model->Slots) {
        void* slot=Slot_Pointer_At_Or_Null(s->Model->Slots,0,0);
        if(slot) {
            // Signature from call site 0x14058f0f8: rcx=slot; rdx is vtable scratch. EAX consumed.
            const auto count=(*reinterpret_cast<std::int32_t(*** )(void*)>(slot))[5](slot);
            // Signature from call site 0x14058f103: rcx=slot, XMM0 consumed as float.
            const float rate=(*reinterpret_cast<float(*** )(void*)>(slot))[7](slot);
            repeats=static_cast<std::int32_t>((static_cast<float>(count)-rate*duration)+0.5f);
            if(repeats<0) repeats=0;
        }
    }
    Change_Object_Animation_YF(object,0,0,0,0.0f,1.0f,repeats,0,0,0);
    return true;
}
REIMPL_REPLACE(0x14058f030,leaf::Schedule_Animation_YM);
void Begin_Idle_Animation_YM(void* object,std::uint8_t conditional) {
    if(!object) return;
    auto* s=static_cast<Object_YM*>(object);
    auto* go=static_cast<GameObjectClass*>(object);
    const auto group=gameobject::Get_Unknown2A0_Int_Or_Minus_One(go);
    if(gameobject::Get_Type_Flag_Byte(go,true) && !s->Settings->Idle_Disabled) {
        if(s->Idle->Enabled && group!=0x19) GameObject_Stop_Locomotor_OP(object);
        return;
    }
    if(conditional && s->Settings->Conditional==1) return;
    // Signature from call site 0x140569498: rcx=object, edx=1, RAX consumed as pointer.
    void* child=(*reinterpret_cast<void*(*** )(void*,std::int32_t)>(object))[2](object,1);
    // Signature from call site 0x1405694a6: rcx=child, rdx is vtable scratch; AL tested.
    if(child && (*reinterpret_cast<bool(*** )(void*)>(child))[0x1a8/8](child)) return;
    if(reimpl::original<bool(*)(std::int32_t)>(0x14027b590)(group)) return;
    if(static_cast<std::uint32_t>(group)-5<=1) return;
    if(gameobject::Model_Flag_108(object)) return;
    const float duration=foundation::random_range(engine::simulation::Random_State_Field<std::uint32_t>(),0.2f,0.75f);
    Change_Object_Animation_YF(object,6,0,1,duration,1.0f,0,0,0,0);
}
REIMPL_REPLACE(0x140569400,leaf::Begin_Idle_Animation_YM);
}

namespace {
struct Component_Manager_YM {
    std::uint8_t Pad00[0x20b4]; std::uint32_t State; void* Current;
    std::uint8_t Pad20C0[0x18]; void* Component;
    std::uint8_t Pad20E0[0xc0]; void* Associated;
};
static_assert(offsetof(Component_Manager_YM,State)==0x20b4);
static_assert(offsetof(Component_Manager_YM,Current)==0x20b8);
static_assert(offsetof(Component_Manager_YM,Component)==0x20d8);
static_assert(offsetof(Component_Manager_YM,Associated)==0x21a0);
struct Slice_YM { std::uint8_t Active; std::uint8_t Pad01[3]; float Value; void* Callback; game_stl::Vector<void*> Pairs; };
static_assert(offsetof(Slice_YM,Active)==0);
static_assert(offsetof(Slice_YM,Value)==4);
static_assert(offsetof(Slice_YM,Callback)==8);
static_assert(offsetof(Slice_YM,Pairs)==0x10);

}
namespace leaf {
void Remove_Component_YM(void* self,void* component) {
    auto* s=static_cast<Component_Manager_YM*>(self);
    void* root=reinterpret_cast<void*>(leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(component),0));
    if(root) {
        // Signature from call site 0x1403057e2: rcx=root, edx=0x2b; r8 is vtable scratch.
        void* handler=(*reinterpret_cast<void*(*** )(void*,std::int32_t)>(root))[2](root,0x2b);
        if(!handler) return;
        Sell_Object_Event_YE(handler,root);
    }
    s->State=0; s->Current=nullptr;
    void* entry=reinterpret_cast<void*>(leaf_c::Global_Table72_Value(0x210));
    // Signature from call site 0x140305825: rcx=entry, dl=1; r8 vtable scratch.
    if(entry) (*reinterpret_cast<void(*** )(void*,std::uint8_t)>(entry))[15](entry,1);
    void* old=s->Component;
    if(component==old) {
        if(old) { BaseComponent_Destroy_SF(old); game_stl::Game_Delete(old,200); }
        s->Component=nullptr; s->Associated=nullptr;
    } else {
        Set_Pointer_Slot_RX(component,nullptr,0);
        // Signature from call site 0x140305874: rcx=component, dl=1.
        (*reinterpret_cast<void(*** )(void*,std::uint8_t)>(component))[15](component,1);
    }
}
REIMPL_REPLACE(0x1403057b0,leaf::Remove_Component_YM);
void Begin_Component_Drag_YM(void* self) {
    auto* s=static_cast<leaf_c::FlagNode*>(self);
    if((s->Flags&4) || leaf_c::Has_Flag2_In_Chain(s)) return;
    if(!leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(self),0)) return;
    if(!reimpl::original<bool(*)(void*)>(0x14034ce20)(self)) return;
    Debug_Printf("Initiating drag of %s\012",Text_CStr_Or_Null_Entry(self));
    void* manager=engine::ui::Command_Bar_At<void,0x140b27f60>();
    Drag_Reinforcement_YE(manager,self,0,0);
    Select_Component_UC(manager,self,0,0);
    // Signature from call site 0x140346e53: rcx=self, dl=1; return ignored.
    (*reinterpret_cast<void(*** )(void*,std::uint8_t)>(self))[17](self,1);
    Toggle_Shadow_Blob_YB(manager,1);
}
REIMPL_REPLACE(0x140346de0,leaf::Begin_Component_Drag_YM);
extern "C" void* Owned_Named_Method_140346de0() noexcept {return reinterpret_cast<void*>(&leaf::Begin_Component_Drag_YM);}
void Show_Slice_Dialog_YM(void* pairs,std::uint32_t selected,float value,void* callback) {
    auto* s=reimpl::at<Slice_YM>(0x140a62230);
    if(s->Active) return;
    auto* source=static_cast<game_stl::Vector<void*>*>(pairs);
    if(pairs!=&s->Pairs) Assign_Pair16_Vector_SQ(&s->Pairs,source->First,source->Last);
    *reimpl::at<std::uint32_t>(0x140a11f24)=selected;
    s->Value=value; s->Callback=callback;
    game_stl::String name;
    name.Pointer=static_cast<char*>(game_stl::Game_New(0x20)); name.Size=0x10; name.Capacity=0x1f;
    std::memcpy(name.Pointer,"IDD_SLICE_DIALOG",0x10);name.Pointer[0x10]=0;
    *reimpl::at<std::uint32_t>(0x140a11f20)=Create_Named_Dialog_UZ(engine::ui::Primary_GUI_Field<void,0>(),&name,reimpl::at<void>(0x1400f53f0),0,1,1.0f,1);
    game_stl::Tidy(&name);
    if(*reimpl::at<std::int32_t>(0x140a11f20)==-1) s->Active=0;
    else {s->Active=1; Populate_Slice_List_YF();}
}
REIMPL_REPLACE(0x1400f5200,leaf::Show_Slice_Dialog_YM);
void Read_Vertex_Buffer_YM(void* self,void* reader) { engine::graphics::Read_Mesh_Raw_Chunk(self,reader); }
void Read_Legacy_Vertex_Buffer_YM(void* self,void* reader) { engine::graphics::Read_Mesh_Legacy_Chunk(self,reader); }
}

namespace {
struct Path_Key_YM { std::uint8_t Pad00[0x30]; float Time; };
static_assert(sizeof(Path_Key_YM)==0x34);
static_assert(offsetof(Path_Key_YM,Time)==0x30);
struct Path_YM { std::uint8_t Pad00[0x18]; game_stl::Vector<Path_Key_YM> Keys; std::uint8_t Pad30[0x30]; std::uint32_t Cursor; std::uint8_t Pad64[9]; std::uint8_t Active; };
static_assert(offsetof(Path_YM,Keys)==0x18);
static_assert(offsetof(Path_YM,Cursor)==0x60);
static_assert(offsetof(Path_YM,Active)==0x6d);
#pragma pack(push,1)
struct Motion_Clear_YM { std::uint8_t Pad00[0xec]; std::uint64_t Residual; };
#pragma pack(pop)
static_assert(offsetof(Motion_Clear_YM,Residual)==0xec);
struct Moving_Object_YM {
    std::uint8_t Pad00[0x78]; float Position[3]; float Orientation[3];
    std::uint8_t Pad90[0x18]; LocomotorDataPackClass* Motion;
    std::uint8_t PadB0[0x1e8]; void* Type;
};
static_assert(offsetof(Moving_Object_YM,Position)==0x78);
static_assert(offsetof(Moving_Object_YM,Orientation)==0x84);
static_assert(offsetof(Moving_Object_YM,Motion)==0xa8);
static_assert(offsetof(Moving_Object_YM,Type)==0x298);
struct Controller_YM { std::uint8_t Pad00[0x28]; Moving_Object_YM* Object; };
static_assert(offsetof(Controller_YM,Object)==0x28);
std::uint64_t Path_Count_YM(const Path_YM* p) {return static_cast<std::uint64_t>((reinterpret_cast<std::intptr_t>(p->Keys.Last)-reinterpret_cast<std::intptr_t>(p->Keys.First))/0x34);}
struct Attack_Data_YM { std::uint8_t Pad00[0x208]; void* Target; std::uint16_t Flags; };
static_assert(offsetof(Attack_Data_YM,Target)==0x208);
static_assert(offsetof(Attack_Data_YM,Flags)==0x210);
struct Attack_Object_YM { void** Vtable; std::uint8_t Pad08[0x70]; float Position[3]; float Orientation[3]; std::uint8_t Pad90[0x70]; Attack_Data_YM* Attack; };
static_assert(offsetof(Attack_Object_YM,Position)==0x78);
static_assert(offsetof(Attack_Object_YM,Orientation)==0x84);
static_assert(offsetof(Attack_Object_YM,Attack)==0x100);
struct Attack_Behavior_YM { void** Vtable; std::uint8_t Pad08[0x170]; float Probability; std::uint8_t Pad17C[0x14]; std::int32_t Group; float Speed; };
static_assert(offsetof(Attack_Behavior_YM,Probability)==0x178);
static_assert(offsetof(Attack_Behavior_YM,Group)==0x190);
static_assert(offsetof(Attack_Behavior_YM,Speed)==0x194);
struct Stealth_Data_YM {std::uint8_t Pad00[0x290]; float Current; float Target; float Velocity; std::uint8_t Pad29C[4]; float Smooth_Time; std::uint8_t Pad2A4[4]; float Color[4]; std::int32_t Countdown;};
static_assert(offsetof(Stealth_Data_YM,Current)==0x290);
static_assert(offsetof(Stealth_Data_YM,Target)==0x294);
static_assert(offsetof(Stealth_Data_YM,Velocity)==0x298);
static_assert(offsetof(Stealth_Data_YM,Smooth_Time)==0x2a0);
static_assert(offsetof(Stealth_Data_YM,Color)==0x2a8);
static_assert(offsetof(Stealth_Data_YM,Countdown)==0x2b8);
struct Stealth_Object_YM {std::uint8_t Pad00[0xf0];void* Health;std::uint8_t PadF8[8];Stealth_Data_YM* Data;std::uint8_t Pad108[0x198];void* Model;};
static_assert(offsetof(Stealth_Object_YM,Health)==0xf0);
static_assert(offsetof(Stealth_Object_YM,Data)==0x100);
static_assert(offsetof(Stealth_Object_YM,Model)==0x2a0);
struct Stealth_Behavior_YM {void** Vtable;std::uint8_t Pad08[0x170];float Color[4];};
static_assert(offsetof(Stealth_Behavior_YM,Color)==0x178);
struct Model_Flag_YM {std::uint8_t Pad00[0x31];std::uint8_t Flags;};
static_assert(offsetof(Model_Flag_YM,Flags)==0x31);
}
namespace leaf {
bool Resume_Path_YM(void* self) {
    auto* s=static_cast<Controller_YM*>(self);
    if(gameobject::Get_Unknown2A0_Int_Or_Minus_One(reinterpret_cast<GameObjectClass*>(s->Object))!=0x30)
        Change_Object_Animation_YF(s->Object,0x30,0xffff,0,(0.03333f*6.0f),1,0,0,0,0);
    auto* motion=s->Object->Motion;
    if(!motion ||  ::gameobject::Object_Animation_State(s->Object)!=2) return true;
    auto* path=static_cast<Path_YM*>(collision::Collision_Last_Ticket(motion));
    if(!path) return true;
    path->Active=1;
    const std::uint32_t frame=*engine::simulation::Synchronizer_Field<std::uint32_t,0x0>();
    if(static_cast<std::int32_t>(Path_Count_YM(path))) {
        auto* first=reinterpret_cast<Path_Key_YM*>(reinterpret_cast<LocomotorSubObject*>(&path->Keys)->Key_Or_Default(static_cast<std::uint32_t>(0)));
        const auto shift=frame-static_cast<std::uint32_t>(static_cast<std::int64_t>(first->Time));
        const float delta=static_cast<float>(static_cast<std::uint64_t>(shift));
        if(static_cast<std::int32_t>(Path_Count_YM(path))) {
            std::uint32_t i=0;
            do {
                const float time=reimpl::original<float(*)(void*,std::uint32_t)>(0x14054fc80)(&path->Keys,i);
                reimpl::original<void(*)(void*,std::uint32_t,float)>(0x140550c20)(&path->Keys,i,time+delta);
                ++i;
            }while(i<static_cast<std::uint32_t>(Path_Count_YM(path)));
        }
    }
    tiny::Set_Dword_Field<0x48>(motion,0x13);
    Change_Object_Animation_YF(s->Object,0x31,0xffff,1,(0.03333f*3.0f),1,0,0,0,0);
    Set_Engine_Moving_Audio_BU(s->Object,1);
    return false;
}
REIMPL_REPLACE(0x140642530,leaf::Resume_Path_YM);
bool Finish_Path_YM(void* self,std::uint32_t* error) {
    auto* s=static_cast<Controller_YM*>(self); auto* motion=s->Object->Motion;
    if(!motion) {*error=0x80650001;return true;}
    reinterpret_cast<Motion_Clear_YM*>(motion)->Residual=0;
    auto* path=static_cast<Path_YM*>(collision::Collision_Last_Ticket(motion));
    if(path && path->Active) {
        if(path->Cursor+2==static_cast<std::int32_t>(Path_Count_YM(path))) {
            float heading[4];
            behaviors::Locomotor_Path_Bisector(path,heading,s->Object);
            const float dot=heading[2]*(s->Object->Position[0]-heading[0])+heading[3]*(s->Object->Position[1]-heading[1]);
            if(dot>-10.0f) Advance_Progress_SG(path);
        }
        if(!leaf_h::Cursor_At_Last_Or_Empty(reinterpret_cast<leaf_h::Entries52Owner*>(path))) {
            tiny::Set_Dword_Field<0x48>(motion,0);return true;
        }
        const float limit=Scaled_Field_38C_By_Mode(s->Object->Type);
        float orientation[3];std::memcpy(orientation,s->Object->Orientation,sizeof orientation);
        float result[3]={0,0,0};
        auto* current=static_cast<Path_YM*>(collision::Collision_Last_Ticket(s->Object->Motion));
        if(!current) std::memcpy(result,s->Object->Orientation,sizeof result);
        else {float steering[4];Compute_Path_Heading_UA(self,current,current->Cursor,s->Object->Position,1,0,result,steering);}
        if(result[0]!=1.0e18f || result[1]!=1.0e18f || result[2]!=1.0e18f) {
            float delta[3];Subtract_Euler_Once_CE(result,delta,orientation);
            // MINSS returns the second operand for NaN, as this conditional does.
            const float threshold=limit<1.0f?limit:(std::isnan(limit)?limit:1.0f);
            if(delta[2]>threshold) {tiny::Set_Dword_Field<0x48>(motion,0x20);return false;}
        }
        motion->LocomotorDataPackClass::Pop_Last_Queued_Element(s->Object);
    }
    auto* object=s->Object;
    if(gameobject::Get_Unknown2A0_Int_Or_Minus_One(reinterpret_cast<GameObjectClass*>(object))==0x11 && !Is_Animation_At_End_ST(object)) return true;
    const auto group=Get_Dominant_Relation_WC(s->Object);
    Change_Object_Animation_YF(s->Object,group,0,0,(0.03333f*15.0f),1,0,0,0,0);
    tiny::Set_Dword_Field<0x48>(motion,0x25);return true;
}
REIMPL_REPLACE(0x14063a8e0,leaf::Finish_Path_YM);
bool Begin_Generic_Attack_YM(void* self,void* object,void* target) {
    auto* s=static_cast<Attack_Behavior_YM*>(self);auto* o=static_cast<Attack_Object_YM*>(object);
    // Signature from call site 0x140700120: entry rcx,rdx,r8 are still defined, AL tested.
    if(!(*reinterpret_cast<bool(***)(void*,void*,void*)>(self))[5](self,object,target)) return false;
    auto* data=o->Attack;if(!data)return false;
    if(gameobject::Get_Unknown2A0_Int_Or_Minus_One(static_cast<GameObjectClass*>(object))==s->Group &&  ::gameobject::Object_Animation_State(object)!=2)return false;
    // Signature from call site 0x140700167: rcx=object,edx=1, pointer result.
    void* child=(*reinterpret_cast<void*(***)(void*,std::int32_t)>(object))[2](object,1);
    // Signature from call site 0x140700175: rcx=child, AL tested, rdx is scratch.
    if(child&&(*reinterpret_cast<bool(***)(void*)>(child))[53](child))return false;
    if(gameobject::Special_Ability_Accepts(object))return false;
    if(!Check_Target_With_Script_Override(self,object,target,nullptr)||Check_Target_Exclusion_With_Script_Override(self,object,target,nullptr))return false;
    float direction[3],delta[3];Direction_To_Euler_BV(direction,o->Position,static_cast<Attack_Object_YM*>(target)->Position);Subtract_Euler_Once_CE(direction,delta,o->Orientation);
    if(std::fabs(delta[2])>5.0f || s->Probability==0.0f)return false;
    if(leaf_h::Random_Unit()>s->Probability)return false;
    Count_Selected_Behaviors_PU(object,1,1);
    Change_Object_Animation_YF(object,s->Group,0xffff,0,0.2f,s->Speed,0,0,0,0);
    Apply_Effect_To_Two_Objects_CG(self,object,target);
    data->Target=target;data->Flags=0x100;
    Debug_Printf("-- GenericAttack begun. Target == 0x%08X\012",target);return true;
}
REIMPL_REPLACE(0x140700100,leaf::Begin_Generic_Attack_YM);
void Update_Stealth_Color_YM(void* self,void* object,std::int32_t revealer) {
    (void)engine::graphics::Lazy_Color_Data(engine::graphics::Lazy_Color::Stealth);
    auto* s=static_cast<Stealth_Behavior_YM*>(self);auto* o=static_cast<Stealth_Object_YM*>(object);auto* d=o->Data;if(!d)return;
    const float omega=d->Smooth_Time*2.0f;
    const float x=omega*(*engine::simulation::Synchronizer_Field<float,0x24>());
    const float decay=1.0f/(((x+1.0f)+(x*0.48f)*x)+((x*0.235f)*x)*x);
    const float difference=d->Current-d->Target;
    const float change=(difference*omega+d->Velocity)*(*engine::simulation::Synchronizer_Field<float,0x24>());
    const float current=(change+difference)*decay+d->Target;
    d->Velocity=(d->Velocity-change*omega)*decay;d->Current=current;
    engine::graphics::Blend_From_Lazy_Color(d->Color,s->Color,current,engine::graphics::Lazy_Color::Stealth);
    auto invoke=[&](){// Signature from call sites 0x140714d0e/0x140714d34: rcx=self,rdx=object,r8d=3; ignored return.
        (*reinterpret_cast<void(***)(void*,void*,std::uint32_t)>(self))[15](self,object,3);};
    auto model_flag=[&](){return static_cast<Model_Flag_YM*>(reinterpret_cast<void*>(tiny::Get_Qword_Field<0x48>(o->Model)));};
    if(d->Countdown) {
        if(o->Health && ::leaf::Ratio_110_At_Most_Limit_Entry(o->Health)){invoke();return;}
        --d->Countdown;
        if(d->Countdown<1)invoke();
        else {Update_Stealth_Reveal_YA(object,revealer);if(o->Model)if(auto* f=model_flag())f->Flags&=0xfe;}
    }
    if(d->Target==0.0f && d->Current-0.0f<0.01f && 0.0f-d->Current<0.01f && o->Model)if(auto* f=model_flag())f->Flags|=1;
}
REIMPL_REPLACE(0x140714b40,leaf::Update_Stealth_Color_YM);
}

namespace {
// Named controls use game-owned strings, with the original allocation size/capacity.
void Init_Control_Name_YM(game_stl::String& name,std::uintptr_t address,std::uint64_t length,bool heap) {
    if(heap) {
        name.Pointer=static_cast<char*>(game_stl::Game_New(0x20));name.Size=length;name.Capacity=0x1f;
        std::memcpy(name.Pointer,reimpl::at<const char>(address),static_cast<std::size_t>(length));name.Pointer[length]=0;
    } else {game_stl::Construct_Empty(&name);leaf::Assign_String_TA(&name,reimpl::at<const char>(address),length);}
}
const std::string* Control_Name_YM(const game_stl::String& name) {return reinterpret_cast<const std::string*>(&name);}
void* UI_YM(){return engine::ui::Primary_GUI_Field<void,0>();}
void Ref_Call_YM(void* object,std::size_t slot) {(*reinterpret_cast<void(***)(void*)>(object))[slot](object);}
}
namespace leaf {
void Start_Story_Goal_YM(const char* name,std::int32_t category) {
    engine::ui::Story_Summary().Resume_At=0;engine::ui::Story_Summary().Command=0;engine::ui::Story_Summary().Lines=0;
    game_stl::String control;game_stl::Construct_Empty(&control);Assign_String_TA(&control,"IDC_STORY_RECAP",15);
    engine::ui::Clear_Named_Listbox_Rows(UI_YM(),engine::ui::Story_Summary().Dialog,Control_Name_YM(control),1);game_stl::Tidy(&control);
    game_stl::Construct_Empty(&control);Assign_String_TA(&control,"IDC_GOAL_LIST",13);
    const auto count=engine::ui::Named_Listbox_Row_Count(UI_YM(),engine::ui::Story_Summary().Dialog,Control_Name_YM(control));game_stl::Tidy(&control);
    if(static_cast<std::int32_t>(count)>0) {
        game_stl::Construct_Empty(&control);Assign_String_TA(&control,"IDC_GOAL_LIST",13);
        engine::ui::Select_Named_Listbox_Row(UI_YM(),engine::ui::Story_Summary().Dialog,Control_Name_YM(control),0);game_stl::Tidy(&control);
        engine::ui::Story_Summary().Selected=0;
        engine::ui::Story_Summary().Record=Select_Story_Goal_KU(name,category);
        if(engine::ui::Story_Summary().Record==-1){Reset_Text_And_Flags_Entry(engine::ui::Command_Bar_At<void,0x140b27f60>());Refresh_Image_Control_CW();}
        else {const auto time=engine::timing::Clock_Ticks();Run_Story_Sequence_YE(time-engine::timing::Clock_Origin());}
    }
}
REIMPL_REPLACE(0x140109f20,leaf::Start_Story_Goal_YM);
void Refresh_Planet_Slots_YM() {
    if(*reimpl::at<std::int32_t>(0x140a62598)==-1)return;
    const auto count=[&](){return static_cast<std::int32_t>((*reimpl::at<std::intptr_t>(0x140a62540)-*reimpl::at<std::intptr_t>(0x140a62538))/0x1a8);};
    game_stl::String name;
    auto init=[&](bool heap){Init_Control_Name_YM(name,0x140818328,0x14,heap);};
    const auto id=[](){return *reimpl::at<std::int32_t>(0x140a12230);};
    if(count()<7) {
        init(true);Invoke_Named_Control_Slot12_RD(UI_YM(),id(),Control_Name_YM(name));game_stl::Tidy(&name);
        init(true);Set_Gadget_Visible_NY(UI_YM(),id(),Control_Name_YM(name),0);game_stl::Tidy(&name);
        init(true);engine::ui::Set_Named_Slider_Mode(UI_YM(),id(),Control_Name_YM(name),0);game_stl::Tidy(&name);
        init(false);engine::ui::Set_Named_Slider_Steps(UI_YM(),id(),Control_Name_YM(name),(0x1p+1f));game_stl::Tidy(&name);
        init(false);Dispatch_Gadget_Float23_BS(UI_YM(),id(),Control_Name_YM(name),0);game_stl::Tidy(&name);
    } else {
        const float fraction=static_cast<float>(*reimpl::at<std::int32_t>(0x140a62598))/static_cast<float>(count()-6);
        init(true);engine::ui::Set_Named_Slider_Mode(UI_YM(),id(),Control_Name_YM(name),1);game_stl::Tidy(&name);
        init(true);const float range=static_cast<float>(count()-6);engine::ui::Set_Named_Slider_Steps(UI_YM(),id(),Control_Name_YM(name),range);game_stl::Tidy(&name);
        init(true);Dispatch_Gadget_Float23_BS(UI_YM(),id(),Control_Name_YM(name),fraction);game_stl::Tidy(&name);
        init(true);Named_Control_Slot11_RA(UI_YM(),id(),Control_Name_YM(name));game_stl::Tidy(&name);
        init(true);Set_Gadget_Visible_NY(UI_YM(),id(),Control_Name_YM(name),1);game_stl::Tidy(&name);
    }
    auto total=static_cast<std::int32_t>((*reimpl::at<std::intptr_t>(0x140a62378)-*reimpl::at<std::intptr_t>(0x140a62370))>>3);
    std::int32_t start=0,end;
    const auto selected=*reimpl::at<std::int32_t>(0x140a62598);
    if(selected<0)end=total<6?total:6;
    else {start=selected<=total?selected:total;end=static_cast<std::int32_t>(static_cast<std::uint32_t>(start)+6);if(end<0)end=0;else if(total<end)end=total;}
    for(std::int32_t i=0;i<6;++i)Set_Planet_Control_Visibility_UK(i,0);
    auto replace=[](std::uintptr_t global,void* value){auto*& old=*reimpl::at<void*>(global);if(old!=value){if(old)Ref_Call_YM(old,1);old=value;if(value)Ref_Call_YM(value,0);}};
    // Signatures from call sites 0x14011d948/95d/982/997: ref-count slots 1/0, only receiver defined (rdx is vtable scratch).
    replace(0x140a62550,engine::graphics::Create_Render_Target(0x80,0x80));
    replace(0x140a62388,engine::graphics::Create_Depth_Buffer(0x80,0x80));
    for(auto i=start;i<end;++i){Set_Planet_Control_Visibility_UK(i-start,1);Update_Planet_Display_YE(i,i-start);}
    // Signature from call sites 0x14011d9f8/0x14011da11: ref-count release slot 1.
    if(auto*& a=*reimpl::at<void*>(0x140a62550);a){Ref_Call_YM(a,1);a=nullptr;}
    if(auto*& b=*reimpl::at<void*>(0x140a62388);b){Ref_Call_YM(b,1);b=nullptr;}
}
REIMPL_REPLACE(0x14011d2f0,leaf::Refresh_Planet_Slots_YM);
}

namespace {
// VisiblePerceptualEvaluatorClass<LandLocationPerceptualEvaluatorClass>, RTTI
// confirms both vtables; 0x1406d5b70 writes callback +0x88 and tree +0xa0.
struct Hint_Input_YM {std::uint8_t Pad00[0xd0];std::uint8_t Set[0x10];};
static_assert(offsetof(Hint_Input_YM,Set)==0xd0);
struct Evaluator_Owner_YM {std::uint8_t Pad00[0xa8];void* Tactical;std::uint8_t PadB0[0x40];Hint_Input_YM* Hint;};
static_assert(offsetof(Evaluator_Owner_YM,Tactical)==0xa8);
static_assert(offsetof(Evaluator_Owner_YM,Hint)==0xf0);
struct Sweep_Owner_YM {std::uint8_t Pad00[0x178];game_stl::Vector<void*> Candidates;};
static_assert(offsetof(Sweep_Owner_YM,Candidates)==0x178);
struct Id_Object_YM {std::uint8_t Pad00[0x50];std::uint32_t Id;};
static_assert(offsetof(Id_Object_YM,Id)==0x50);
void* New_Visible_Evaluator_YM(std::uintptr_t callback) {
    return engine::ai::New_Cached_Evaluator(engine::ai::Cached_Evaluator_Kind::TacticalLocation,callback,5);
}
}
namespace leaf {
bool Initialize_Visible_Locations_YM(void* self) {
    Initialize_Tactical_Location_Evaluators_YA(self);
    auto* a=New_Visible_Evaluator_YM(0x1406d5750);Insert_Evaluator_Record_QR(self,*engine::ai::Perception_Token_Field<std::uint32_t,0x140a43f70>(),a);
    auto* b=New_Visible_Evaluator_YM(0x1406d5740);Insert_Evaluator_Record_QR(self,*engine::ai::Perception_Token_Field<std::uint32_t,0x140a43f6c>(),b);
    auto* c=New_Visible_Evaluator_YM(0x1406d5860);Insert_Evaluator_Record_QR(self,*engine::ai::Perception_Token_Field<std::uint32_t,0x140a43f8c>(),c);
    auto* owner=static_cast<Evaluator_Owner_YM*>(self);
    if(!owner->Tactical && owner->Hint) {
        game_stl::String name;game_stl::Construct_Empty(&name);Assign_String_TA(&name,"Test_Hint_Set",13);
        auto* hint=Create_Hint_Evaluator_CX(Control_Name_YM(name),owner->Hint->Set);
        const bool result=Insert_Evaluator_Record_QR(self,*engine::ai::Perception_Token_Field<std::uint32_t,0x140a43e48>(),hint);game_stl::Tidy(&name);return result;
    } else {auto* value=Allocate_E8_Object_And_Init();return Insert_Evaluator_Record_QR(self,*engine::ai::Perception_Token_Field<std::uint32_t,0x140a43e48>(),value);}
    // LandLocationPerceptualEvaluatorClass slot 8 forwards the final insertion's AL result.
}
REIMPL_REPLACE(0x1406d5b70,leaf::Initialize_Visible_Locations_YM);
void* Collect_Swept_Candidates_YM(void* self,void* ids,std::uint8_t expand) {
    Resize_Zero_Dwords_UA(ids,0);
    auto* mode=*engine::modes::Manager_Field<void*,0x38>();
    // Signature from call site 0x14067736d: rcx=mode, pointer RAX result.
    void* scene=(*reinterpret_cast<void*(***)(void*)>(mode))[0x238/8](mode);if(!scene)return nullptr;
    void* query=::leaf::Find_Element_By_Key_Int_20_Entry(scene,0x10);
    if(!query || !engine::pathfinding::Query().Object)return nullptr;
    mode=*engine::modes::Manager_Field<void*,0x38>();
    // Signature from call site 0x1406773ad: rcx=mode; rdx is vtable scratch.
    void* peers=(*reinterpret_cast<void*(***)(void*)>(mode))[0x230/8](mode);if(!peers)return nullptr;
    Collect_Collision_Peer_Ids_TG(peers,engine::pathfinding::Query().Object,&engine::pathfinding::Search().Excluded);
    auto* globals=&engine::pathfinding::Search().Excluded;
    if(engine::pathfinding::Query().Target!=0x3fffff) {
        if(globals->Last==globals->End)Insert_Dword_Reallocate_TA(globals,globals->Last,&engine::pathfinding::Query().Target);
        else *globals->Last++=engine::pathfinding::Query().Target;
    }
    struct Rect_YM {float X,Y,Width,Height;};
    const auto* rect=engine::pathfinding::Search().Bounds;
    const float sx=engine::modes::Terrain_Grid().Cell_Width,sy=engine::modes::Terrain_Grid().Cell_Height;
    Rect_YM area;area.X=static_cast<float>(rect[0])*sx;area.Y=static_cast<float>(rect[1])*sy;
    area.Width=static_cast<float>(rect[0]+rect[2]-1)*sx-area.X;area.Height=static_cast<float>(rect[1]+rect[3]-1)*sy-area.Y;
    game_stl::Vector<void*> candidates{nullptr,nullptr,nullptr};float radius,other;
    collision::Collision_Object_Dimensions(engine::pathfinding::Query().Object,&radius,&other);
    float expansion=(radius<other?radius:other)+0.5f;
    if(expand)expansion+=engine::pathfinding::Query().Clearance;
    reimpl::original<void(*)(void*,const void*,void*)>(0x1405d7a00)(query,&area,&candidates);
    for(std::uint32_t i=0;i<candidates.size();++i) {
        void* candidate=candidates.First[i];
        if(!Reject_Collision_Peer_VA(self,candidate,0)) {
            const auto id=static_cast<Id_Object_YM*>(candidate)->Id;auto* out=static_cast<game_stl::Vector<std::uint32_t>*>(ids);
            if(out->Last==out->End)Insert_Dword_Reallocate_TA(out,out->Last,&id);else *out->Last++=id;
            auto& pointers=static_cast<Sweep_Owner_YM*>(self)->Candidates;
            if(pointers.Last==pointers.End){const auto value=reinterpret_cast<std::uint64_t>(candidate);Insert_Qword_Vector_TB(&pointers,pointers.Last,&value);}else *pointers.Last++=candidate;
        }
    }
    const auto frame=*engine::simulation::Synchronizer_Field<std::int32_t,0x0>();void* sweep=nullptr;void* memory=game_stl::Game_New(0x30);
    if(memory)sweep=Init_Empty_Index_Record_AJ_Entry(memory);
    Build_Swept_Bounds_YD(sweep,frame,frame,ids,expansion,reimpl::original<bool(*)(void*,void*,void*)>(0x140677650));
    if(candidates.First)game_stl::Deallocate_Bytes(candidates.First,static_cast<std::uint64_t>(reinterpret_cast<std::uintptr_t>(candidates.End)-reinterpret_cast<std::uintptr_t>(candidates.First))&~std::uint64_t{7});
    return sweep;
}
REIMPL_REPLACE(0x140677340,leaf::Collect_Swept_Candidates_YM);
}

namespace {
struct UI_Event_YM {std::int32_t Kind;std::uint8_t Pad04[4];game_stl::String Name;};
static_assert(offsetof(UI_Event_YM,Kind)==0);
static_assert(offsetof(UI_Event_YM,Name)==8);
bool Event_Name_YM(const UI_Event_YM* event,const char* text,std::size_t length) {return event->Name.Size==length && std::memcmp(event->Name.c_str(),text,length)==0;}
void Stop_Audio_Previews_YM() {leaf::Clear_Active_Sfx_UA(audio::Primary_Sound_Manager_Field<void,0x0>());leaf::Clear_Stream_Entry_List(audio::Music_Field<void,0x0>());leaf::Kill_All_Active_Speech_WD(audio::Speech_Field<void,0x0>(),1);}
void Audition_YM(){if(*reimpl::at<std::uint8_t>(0x140a10ba0)==1)leaf::Audition_Selected_SFX_YB();else if(*reimpl::at<std::uint8_t>(0x140a61a91)==1)leaf::Play_Selected_Sfx_Event_UM();else if(*reimpl::at<std::uint8_t>(0x140a61a92)==1)leaf::Open_Terrain_Speech_WS();}
struct Story_Dialog_YM {std::uint8_t Active;std::uint8_t Choice;std::uint8_t Pad02[6];void* Story;std::uint64_t Cursor;void* Callback;std::uint32_t State[3];std::uint8_t Pad2C[4];float Color[4];};
static_assert(offsetof(Story_Dialog_YM,Active)==0);
static_assert(offsetof(Story_Dialog_YM,Choice)==1);
static_assert(offsetof(Story_Dialog_YM,Story)==8);
static_assert(offsetof(Story_Dialog_YM,Cursor)==0x10);
static_assert(offsetof(Story_Dialog_YM,Callback)==0x18);
static_assert(offsetof(Story_Dialog_YM,State)==0x20);
static_assert(offsetof(Story_Dialog_YM,Color)==0x30);
struct Mode_Status_YM {void** Vtable;std::uint8_t Pad08[4];std::int32_t Status;};
static_assert(offsetof(Mode_Status_YM,Status)==0xc);
}
namespace leaf {
void Handle_Audio_Audition_Event_YM(void* event_ptr) {
    auto* e=static_cast<UI_Event_YM*>(event_ptr);
    if(!Back_Entry_Has_Id(UI_YM(),*reimpl::at<std::int32_t>(0x140a10b98)))return;
    if(e->Kind==0){reimpl::original<void(*)()>(0x1400595a0)();return;}
    if(e->Kind==1){
        if(Event_Name_YM(e,"IDC_PLAY_BUTTON",0xf))Audition_YM();
        if(Event_Name_YM(e,"IDC_STOP_BUTTON",0xf))Stop_Audio_Previews_YM();
        if(Event_Name_YM(e,"IDC_CANCEL_BUTTON",0x11))reimpl::original<void(*)()>(0x1400595a0)();
    } else if(e->Kind==2){
        Stop_Audio_Previews_YM();
        if(Event_Name_YM(e,"IDC_SFX_RADIO_BUTTON",0x14)) {*reimpl::at<std::uint8_t>(0x140a10ba0)=1;*reimpl::at<std::uint8_t>(0x140a61a91)=0;*reimpl::at<std::uint8_t>(0x140a61a92)=0;Populate_Sound_Audition_List_YF();}
        if(Event_Name_YM(e,"IDC_MUSIC_RADIO_BUTTON",0x16)) {*reimpl::at<std::uint8_t>(0x140a10ba0)=0;*reimpl::at<std::uint8_t>(0x140a61a91)=1;*reimpl::at<std::uint8_t>(0x140a61a92)=0;Fill_Music_Event_List_YC();}
        if(Event_Name_YM(e,"IDC_SPEECH_RADIO_BUTTON",0x17)) {*reimpl::at<std::uint8_t>(0x140a10ba0)=0;*reimpl::at<std::uint8_t>(0x140a61a91)=0;*reimpl::at<std::uint8_t>(0x140a61a92)=1;Fill_Speech_Event_List_YC();}
        Update_Audio_Event_Previews_UG();
    } else if(e->Kind==10) {if(Event_Name_YM(e,"IDC_SFXEVENTS_LIST",0x12))Audition_YM();}
    else if(e->Kind==12) {
        game_stl::WString text;text.Size=0;text.Capacity=7;text.Buffer[0]=0;
        game_stl::String name;Init_Control_Name_YM(name,0x140802b98,0x12,true);
        const auto index=static_cast<std::int32_t>(Read_Entry_Wide_Text_BP(UI_YM(),*reimpl::at<std::int32_t>(0x140a10b98),Control_Name_YM(name),&text,nullptr,nullptr,nullptr));game_stl::Tidy(&name);
        if(index!=-1 && index!=*reimpl::at<std::int32_t>(0x140a10b9c)){Update_Audio_Event_Previews_UG();*reimpl::at<std::int32_t>(0x140a10b9c)=index;}
        Refresh_Sample_Counts_CW();game_stl::Tidy(&text);
    }
}
REIMPL_REPLACE(0x140059620,leaf::Handle_Audio_Audition_Event_YM);
void Show_Story_Dialog_YM(void* story,const void* text_ptr,std::uint8_t choice,void* callback) {
    auto* s=reimpl::at<Story_Dialog_YM>(0x140a622e0);if(s->Active==1)return;
    game_stl::String name;Init_Control_Name_YM(name,0x140818150,0x10,true);
    *reimpl::at<std::uint32_t>(0x140a121f0)=Create_Named_Dialog_UZ(UI_YM(),&name,reimpl::at<void>(0x140105270),5,1,1,1);game_stl::Tidy(&name);
    auto id=[](){return *reimpl::at<std::int32_t>(0x140a121f0);};
    Init_Control_Name_YM(name,0x1407ffb28,0x17,true);Set_Gadget_Visible_NY(UI_YM(),id(),Control_Name_YM(name),0);game_stl::Tidy(&name);
    Init_Control_Name_YM(name,0x140818168,0xe,false);engine::ui::Set_Named_Control_Active_By_Id(UI_YM(),id(),Control_Name_YM(name),0);game_stl::Tidy(&name);
    s->State[0]=s->State[1]=s->State[2]=0;s->Cursor=0;s->Story=story;
    std::memcpy(s->Color,engine::graphics::Palette_Color(1),16);s->Color[3]=1;
    auto* text=static_cast<const game_stl::WString*>(text_ptr);auto* destination=reimpl::at<game_stl::WString>(0x140a121f8);
    if(text->Size && text!=destination)leaf::Assign_Wide_Text_TC(destination,text->c_str(),text->Size);
    s->Callback=callback;
    auto* mode=*engine::modes::Manager_Field<Mode_Status_YM*,0x38>();
    if(mode && mode->Status==0) {
        // Signature from call site 0x140104d86: rcx=mode, slot 7; no return consumed.
        (*reinterpret_cast<void(***)(void*)>(mode))[7](mode);
        if(!*engine::simulation::Synchronizer_Field<std::uint8_t,0xb0b0>()){*engine::simulation::Synchronizer_Field<std::uint8_t,0xb0b0>()=1;*engine::simulation::Synchronizer_Field<std::uint8_t,0xb0b5>()=0;}
        Call_Pending_Handles(audio::Primary_Audio_Field<void,0x490>());
    }
    s->Active=1;s->Choice=choice;
    auto visible=[&](std::uintptr_t address,std::uint64_t length,std::uint8_t value,bool heap){Init_Control_Name_YM(name,address,length,heap);Set_Gadget_Visible_NY(UI_YM(),id(),Control_Name_YM(name),value);game_stl::Tidy(&name);};
    if(choice) {visible(0x140818178,0x17,1,true);visible(0x140818190,0x17,1,true);visible(0x1408181a8,0x1d,0,true);}
    else {visible(0x1408181a8,0x1d,1,true);visible(0x140818178,0x17,0,false);visible(0x140818190,0x17,0,false);}
    const auto time=engine::timing::Clock_Ticks();Process_Tutorial_Commands_YC(time-engine::timing::Clock_Origin());
}
REIMPL_REPLACE(0x140104b00,leaf::Show_Story_Dialog_YM);
}

namespace {
// HackAbilityClass and ForceLightningAbilityClass use these beam fields;
// RTTI slots 30/4 and disassembly 0x1407013d0/0x1406fd880 establish the layouts.
template<class T> struct Beam_Vector_YM {void* Vtable;T* Data;std::int32_t Count;std::uint32_t Capacity;};
static_assert(offsetof(Beam_Vector_YM<void*>,Data)==8);
static_assert(offsetof(Beam_Vector_YM<void*>,Count)==0x10);
static_assert(offsetof(Beam_Vector_YM<void*>,Capacity)==0x14);
struct Beam_Data_YM {std::uint8_t Pad[0x1a8];Beam_Vector_YM<void*> Effects;Beam_Vector_YM<void*> Targets;Beam_Vector_YM<std::int32_t> First_Bones;Beam_Vector_YM<std::int32_t> Second_Bones;};
static_assert(offsetof(Beam_Data_YM,Effects)==0x1a8);
static_assert(offsetof(Beam_Data_YM,Targets)==0x1c0);
static_assert(offsetof(Beam_Data_YM,First_Bones)==0x1d8);
static_assert(offsetof(Beam_Data_YM,Second_Bones)==0x1f0);
struct Beam_Object_YM {std::uint8_t Pad00[0x38];std::uint8_t Identity[0x40];float Position[3];std::uint8_t Pad84[0x7c];Beam_Data_YM* Data;std::uint8_t Pad108[8];void* Parent;std::uint8_t Pad118[0x180];Animation_Settings_YM* Settings;void* Model;std::uint8_t Pad2A8[0x18];void* Target_Parent;std::uint8_t Pad2C8[0x80];std::int8_t Parent_Index;std::uint8_t Pad349[0x57];std::uint8_t Flags;};
static_assert(offsetof(Beam_Object_YM,Identity)==0x38);
static_assert(offsetof(Beam_Object_YM,Position)==0x78);
static_assert(offsetof(Beam_Object_YM,Data)==0x100);
static_assert(offsetof(Beam_Object_YM,Parent)==0x110);
static_assert(offsetof(Beam_Object_YM,Settings)==0x298);
static_assert(offsetof(Beam_Object_YM,Model)==0x2a0);
static_assert(offsetof(Beam_Object_YM,Target_Parent)==0x2c0);
static_assert(offsetof(Beam_Object_YM,Parent_Index)==0x348);
static_assert(offsetof(Beam_Object_YM,Flags)==0x3a0);
struct Beam_Behavior_YM {std::uint8_t Pad00[0x180];std::uint8_t Effect_Name[8];float Restart_Time;std::uint8_t Pad18C[0x14];game_stl::String First_Bone;game_stl::String Second_Bone;};
static_assert(offsetof(Beam_Behavior_YM,Effect_Name)==0x180);
static_assert(offsetof(Beam_Behavior_YM,Restart_Time)==0x188);
static_assert(offsetof(Beam_Behavior_YM,First_Bone)==0x1a0);
static_assert(offsetof(Beam_Behavior_YM,Second_Bone)==0x1c0);
struct Beam_Effect_YM {std::uint8_t Pad00[0x166];std::uint8_t Finished;};
static_assert(offsetof(Beam_Effect_YM,Finished)==0x166);
struct Beam_Matrix_YM {float Values[12];};
void Beam_Position_YM(Beam_Object_YM* object,std::int32_t bone,float* out) {
    auto* model=game::Get_Hierarchy_Model(object->Model);
    Beam_Matrix_YM matrix;
    leaf::alHModel_Copy_Matrix_NF(model,bone,&matrix);
    out[0]=matrix.Values[3];out[1]=matrix.Values[7];out[2]=matrix.Values[11];
}
}
namespace leaf {
bool Begin_Beam_Attack_YM(void* self,void* object_ptr,void* target_ptr) {
    auto* object=static_cast<Beam_Object_YM*>(object_ptr);auto* target=static_cast<Beam_Object_YM*>(target_ptr);if(!object)return false;
    auto* effective=object;
    // Signature from call site 0x140701410: incoming rcx,rdx,r8 remain defined; pointer result.
    if(object->Parent_Index!=-1 && object->Parent){effective=static_cast<Beam_Object_YM*>((*reinterpret_cast<void*(***)(void*,void*,void*)>(self))[11](self,object,target));if(!effective)return false;}
    // Signature from call site 0x14070142b: rcx=self, rdx=object, r8=target; AL predicate.
    if(!(*reinterpret_cast<bool(***)(void*,void*,void*)>(self))[5](self,object,target))return false;
    auto* data=object->Data;if(!data || leaf::Object_Model_Animation_Count_As<std::uint32_t>(effective,0x5a)<1)return false;
    foundation::free_dynamic_vector_storage(&data->First_Bones);
    foundation::free_dynamic_vector_storage(&data->Second_Bones);
    foundation::free_dynamic_vector_storage(&data->Targets);
    leaf::Tidy_Texture_References_OU(&data->Effects);
    if(gameobject::Get_Unknown2A0_Int_Or_Minus_One(reinterpret_cast<GameObjectClass*>(effective))==0x5a &&  ::gameobject::Object_Animation_State(effective)!=2)return false;
    if(!Check_Target_With_Script_Override(self,object,target,0) || Check_Target_Exclusion_With_Script_Override(self,object,target,0))return false;
    float direction[4];Direction_To_Euler_BV(direction,effective->Position,target->Position);direction[0]=0;direction[1]=0;
    Set_Object_Position_Pair(effective,direction);
    Count_Selected_Behaviors_PU(effective,1,1);Change_Object_Animation_YF(effective,0x5a,0xffff,0,0.1f,1,0,0,0,0);
    auto** original_target=static_cast<void**>(game_stl::Game_New(0x50));*original_target=target;
    void** wrapped=nullptr;if(target){wrapped=static_cast<void**>(game_stl::Game_New(0x50));*wrapped=(target->Flags&0x40)&&target->Target_Parent?target->Target_Parent:target;}
    float first[3],second[3]; ::gameobject::Position_With_Type_Offset<float*, float*>(effective,first);
    auto* behavior=static_cast<Beam_Behavior_YM*>(self);
    auto* model=game::Get_Hierarchy_Model(effective->Model);
    auto first_bone=leaf::Find_Owner_String_Index_RW(model,behavior->First_Bone.c_str());
    if(first_bone>=0)Beam_Position_YM(effective,first_bone,first);
    if(*original_target){
        auto* t=static_cast<Beam_Object_YM*>(*original_target); ::gameobject::Position_With_Type_Offset<float*, float*>(t,second);
        model=game::Get_Hierarchy_Model(t->Model);
        auto second_bone=leaf::Find_Owner_String_Index_RW(model,behavior->Second_Bone.c_str());
        if(second_bone>=0)Beam_Position_YM(t,second_bone,second);
        void* effect=Spawn_Template_SV(&engine::graphics::Lightning_Templates(),first,second,static_cast<void*>(behavior->Effect_Name),0);
        if(effect){
            auto* owner=reinterpret_cast<void*>(GameObjectClass_Get_Render_Scene_OZ(effective));
            // Signatures from call sites 0x140701739/74a: owner slot15 returns pointer; attachment slot21 takes effect.
            if(owner){owner=(*reinterpret_cast<void*(***)(void*)>(owner))[15](owner);if(owner)(*reinterpret_cast<void(***)(void*,void*)>(owner))[21](owner,effect);}
            leaf::Add_Vector_Dword_BV(&data->First_Bones,&first_bone);
            leaf::Add_Vector_Dword_BV(&data->Second_Bones,&second_bone);
            leaf::Dynamic_Vector_Add_Pointer(&data->Targets,wrapped);
            // Signatures from call sites 0x14070177d..17f5: refcount slots 0/1, receiver only.
            Ref_Call_YM(effect,0);auto& vector=data->Effects;
            const auto capacity=static_cast<std::int32_t>(vector.Capacity<<1)>>1;
            if(vector.Count>=capacity)leaf::Resize_Texture_References_PO(&vector,capacity+(capacity/10<10?10:capacity/10),0,1);
            auto& slot=vector.Data[vector.Count++];if(slot!=effect){if(slot)Ref_Call_YM(slot,1);slot=effect;Ref_Call_YM(effect,0);}Ref_Call_YM(effect,1);
        }
    }
    Apply_Effect_To_Two_Objects_CG(self,object,*wrapped);Set_Interface_46_Value(reinterpret_cast<GameObjectClass*>(object),0x14);
    game_stl::Game_Delete(wrapped,0);game_stl::Game_Delete(original_target,0);return true;
}
REIMPL_REPLACE(0x1407013d0,leaf::Begin_Beam_Attack_YM);
void Update_Beam_Attack_YM(void* self,void* object_ptr) {
    auto* object=static_cast<Beam_Object_YM*>(object_ptr);if(!object)return;
    auto mode=*engine::modes::Manager_Field<void*,0x38>();auto kind=*engine::modes::Manager_Field<std::int32_t,0x1c>();
    // Signature from call site 0x1406fd8b6: mode slot28, receiver only, EAX mode.
    if(mode)kind=(*reinterpret_cast<std::int32_t(***)(void*)>(mode))[28](mode);
    if(kind!=1 || !object->Data)return;auto* data=object->Data;
    if(gameobject::Get_Unknown2A0_Int_Or_Minus_One(reinterpret_cast<GameObjectClass*>(object))==0x28){
        if( ::gameobject::Object_Animation_State(object)==2){
            if(data->Targets.Count>0 && data->Targets.Data[0]){
                Count_Selected_Behaviors_PU(object,0,1);auto* settings=object->Settings;auto group=Get_Dominant_Relation_WC(object);
                Change_Object_Animation_YF(object,group,0,settings->Mode,0,1,0,0,0,0);
                leaf::Release_Three_Dynamic_Buffers_CD(data);leaf::Tidy_Texture_References_OU(&data->Effects);
            }
            void* writer=engine::signals::Get_Dispatcher();
            leaf::Dispatch_Optional_Signal_UB(writer,object->Identity,0x29,0);
        }else{
            std::int32_t i=0;for(;i<data->Effects.Count;++i){
                if(data->Targets.Data[i] && data->Effects.Data[i]){
                    float first[3],second[3]; ::gameobject::Position_With_Type_Offset<float*, float*>(object,first);
                     ::gameobject::Position_With_Type_Offset<float*, float*>(data->Targets.Data[i],second);
                    if(data->First_Bones.Data[i]>=0)Beam_Position_YM(object,data->First_Bones.Data[i],first);
                    if(data->Second_Bones.Data[i]>=0)Beam_Position_YM(static_cast<Beam_Object_YM*>(data->Targets.Data[i]),data->Second_Bones.Data[i],second);
                    leaf::Set_Corners_And_Notify_Children(data->Effects.Data[i],first,second);
                }
            }
            if(data->Targets.Count>0 && data->Effects.Count<1 && ::gameobject::Get_Unknown2A0_Float_Or_Minus_One(reinterpret_cast<GameObjectClass*>(object))>=static_cast<Beam_Behavior_YM*>(self)->Restart_Time)
                leaf::Create_Target_Beams_TU(self,object,data);
        }
    }
    for(std::int64_t i=static_cast<std::int32_t>(data->Effects.Count-1);i>=0;--i){
        auto* effect=static_cast<Beam_Effect_YM*>(data->Effects.Data[i]);if(effect && effect->Finished==1){
            reimpl::original<void(*)(void*)>(0x1407dcd00)(effect);auto* slots=data->Effects.Data;
            // Signature from call site 0x1406fdc01: slot1 release, receiver only.
            if(slots[i]){Ref_Call_YM(slots[i],1);slots[i]=nullptr;}
        }
    }
}
REIMPL_REPLACE(0x1406fd880,leaf::Update_Beam_Attack_YM);
}

namespace {
struct Retreat_Gate_YM {std::uint8_t Pad00[0x20];std::uint8_t Allowed;};
static_assert(offsetof(Retreat_Gate_YM,Allowed)==0x20);
struct Retreat_Mode_YM {void** Vtable;std::uint8_t Pad08[0x20];Retreat_Gate_YM* Gate;void* Battle;};
static_assert(offsetof(Retreat_Mode_YM,Gate)==0x28);
static_assert(offsetof(Retreat_Mode_YM,Battle)==0x30);
// Signature from call sites 0x1400dc6df/703/814/844: mode slot28, only receiver, EAX mode.
std::int32_t Retreat_Mode_Kind_YM(void* mode){return (*reinterpret_cast<std::int32_t(***)(void*)>(mode))[28](mode);}
void Battle_Call_YM(std::size_t slot){void* battle=*engine::simulation::Auto_Resolve_Field<void*,0x0>();(*reinterpret_cast<void(***)(void*)>(battle))[slot](battle);}
std::uint32_t Battle_Value_YM(std::size_t slot){void* battle=*engine::simulation::Auto_Resolve_Field<void*,0x0>();return (*reinterpret_cast<std::uint32_t(***)(void*)>(battle))[slot](battle);}
}
namespace leaf {
void Handle_Autoresolve_Event_YM(void* event_ptr) {
    auto* event=static_cast<UI_Event_YM*>(event_ptr);if(!Back_Entry_Has_Id(UI_YM(),engine::ui::Retreat_Dialog().Dialog))return;
    auto mode=[](){return *engine::modes::Manager_Field<Retreat_Mode_YM*,0x38>();};
    auto close=[](){if(engine::ui::Retreat_Dialog().Active){Disable_Entry_By_Id_BP(UI_YM(),engine::ui::Retreat_Dialog().Dialog,true);engine::ui::Retreat_Dialog().Active=0;engine::ui::Retreat_Dialog().Dialog=-1;}};
    if(event->Kind==0){close();return;}
    if(event->Kind==12){auto* m=mode();if(!m)return;if(Retreat_Mode_Kind_YM(m)==2 || Retreat_Mode_Kind_YM(m)==1){if(!m->Gate || !m->Gate->Allowed)return;}reimpl::original<void(*)()>(0x1400dc590)();return;}
    if(event->Kind!=1)return;
    // Signatures from call sites 0x1400dc6ca..7d5: slots9/4/6/14 take the explicitly loaded EDX/DL; other slots receiver only.
    if(Event_Name_YM(event,"IDC_AUTORESOLVE",0xf)){
        auto* m=mode();if(m && m->Battle){void* battle=m->Battle;auto** table=*static_cast<void***>(battle);const auto player=Current_Pointer_Field_4C(::players::Primary_Field<void>());
            if(reinterpret_cast<std::int32_t(*)(void*,std::int32_t)>(table[9])(battle,player)==0){
                if(Retreat_Mode_Kind_YM(mode())==2)Battle_Call_YM(1);else if(Retreat_Mode_Kind_YM(mode())==1)Battle_Call_YM(2);else {close();return;}
                Battle_Call_YM(8);void* state=*engine::simulation::Auto_Resolve_Field<void*,0x0>();table=*static_cast<void***>(state);
                const auto value=reinterpret_cast<std::uint32_t(*)(void*)>(table[27])(state);state=*engine::simulation::Auto_Resolve_Field<void*,0x0>();
                const auto result=reinterpret_cast<std::int32_t(*)(void*,std::uint32_t)>(table[4])(state,value);
                if(result==0){state=*engine::simulation::Auto_Resolve_Field<void*,0x0>();
                    if((*reinterpret_cast<std::int32_t(***)(void*,std::uint8_t)>(state))[6](state,1)==0x670002){
                        battle=mode()->Battle;
                        if(battle){table=*static_cast<void***>(battle);const auto owner=Battle_Value_YM(21);
                            if(reinterpret_cast<std::int32_t(*)(void*,std::uint32_t)>(table[9])(battle,owner)==0){
                                table=*static_cast<void***>(battle);const auto owner2=Battle_Value_YM(21);reinterpret_cast<void(*)(void*,std::uint32_t)>(table[14])(battle,owner2);Battle_Call_YM(7);close();return;
                            }
                        }
                        Battle_Call_YM(9);
                    }
                }
                Battle_Call_YM(7);
            }
        }
    }else if(Event_Name_YM(event,"IDC_RETREAT",0xb)){
        if(Retreat_Mode_Kind_YM(mode())==1)Retreat_Clicked_YD(0x140b27f60,reinterpret_cast<void*>(leaf_c::Global_Table72_Value(0xe8)));
        else if(Retreat_Mode_Kind_YM(mode())==2)Request_Space_Retreat_YF(engine::ui::Command_Bar_At<void,0x140b27f60>(),reinterpret_cast<void*>(leaf_c::Global_Table72_Value(0xe8)));
    }
    close();
}
REIMPL_REPLACE(0x1400dc5d0,leaf::Handle_Autoresolve_Event_YM);
}

namespace {
// std::set<std::string>, node layout observed at 0x1400e5d37 and 0x1400f743f.
struct String_Node_YM {String_Node_YM* Left;String_Node_YM* Parent;String_Node_YM* Right;std::uint8_t Color;std::uint8_t Is_Nil;std::uint8_t Padding[6];game_stl::String Key;};
static_assert(offsetof(String_Node_YM,Left)==0);
static_assert(offsetof(String_Node_YM,Parent)==8);
static_assert(offsetof(String_Node_YM,Right)==0x10);
static_assert(offsetof(String_Node_YM,Color)==0x18);
static_assert(offsetof(String_Node_YM,Is_Nil)==0x19);
static_assert(offsetof(String_Node_YM,Key)==0x20);
static_assert(sizeof(String_Node_YM)==0x40);
struct String_Set_YM {String_Node_YM* Head;std::uint64_t Size;};
static_assert(offsetof(String_Set_YM,Head)==0);
static_assert(offsetof(String_Set_YM,Size)==8);
struct String_Hint_YM {std::uint64_t Location[2];std::uint8_t Duplicate;std::uint8_t Pad11[7];};
static_assert(offsetof(String_Hint_YM,Duplicate)==0x10);
static_assert(sizeof(String_Hint_YM)==0x18);
void Clear_String_Set_YM(String_Set_YM* set){auto* head=set->Head;leaf::Erase_String_Tree40_VL(reinterpret_cast<std::uintptr_t>(set),reinterpret_cast<std::uintptr_t>(set),head->Parent);head->Parent=head;head->Left=head;head->Right=head;set->Size=0;}
void Insert_String_Set_YM(String_Set_YM* set,const game_stl::String* key){
    String_Hint_YM hint;auto* found=static_cast<String_Hint_YM*>(leaf::Find_Tree_Hint_QI(set,&hint,set->Head->Left,key));
    auto* head=set->Head;const auto location=*found;
    if(!location.Duplicate){
        if(set->Size==0x3ffffffffffffff)leaf::Throw_Vector_Too_Long_RZ();
        auto* node=static_cast<String_Node_YM*>(game_stl::Game_New(0x40));
        leaf::Copy_String_Construct(&node->Key,key);
        node->Left=head;node->Parent=head;node->Right=head;node->Color=0;node->Is_Nil=0;leaf::Insert_Tree_Node_QI(set,location.Location,node);
    }
}
int Compare_Strings_YM(const game_stl::String& a,const game_stl::String& b){const auto n=a.Size<b.Size?a.Size:b.Size;const auto c=std::memcmp(a.c_str(),b.c_str(),n);if(c)return c;return a.Size<b.Size?-1:a.Size>b.Size?1:0;}
void Assign_String_YM(game_stl::String* out,const game_stl::String* in){if(out!=in)leaf::Assign_String_TA(out,in->c_str(),in->Size);}
}
namespace leaf {
void Initialize_SFX_Validation_YM(){
    if(*reimpl::at<std::uint8_t>(0x140a62198)==1)return;
    *engine::ui::Primary_GUI_Field<std::uint8_t,0x12f1>()=0;game_stl::String name;
    Init_Control_Name_YM(name,0x140816cd0,0x19,true);
    *reimpl::at<std::uint32_t>(0x140a11c88)=Create_Named_Dialog_UZ(UI_YM(),&name,reimpl::at<void>(0x1400e60a0),0,1,1,1);game_stl::Tidy(&name);
    auto id=[](){return *reimpl::at<std::int32_t>(0x140a11c88);};
    Init_Control_Name_YM(name,0x1407ffb28,0x17,true);Set_Gadget_Visible_NY(UI_YM(),id(),Control_Name_YM(name),0);game_stl::Tidy(&name);
    auto flag=[&](std::uintptr_t address,std::uint64_t length,bool heap,std::uint8_t value){Init_Control_Name_YM(name,address,length,heap);Dispatch_Gadget_Flag21_BS(UI_YM(),id(),Control_Name_YM(name),value);game_stl::Tidy(&name);};
    flag(0x140816cf0,0x19,true,0);flag(0x140816d10,0x1d,true,0);
    Init_Control_Name_YM(name,0x140816cf0,0x19,true);engine::ui::Set_Named_Listbox_Visible_Count(UI_YM(),id(),Control_Name_YM(name),0);game_stl::Tidy(&name);
    Init_Control_Name_YM(name,0x140816d10,0x1d,true);engine::ui::Set_Named_Listbox_Visible_Count(UI_YM(),id(),Control_Name_YM(name),0);game_stl::Tidy(&name);
    auto label=[&](std::uintptr_t text,std::uint64_t length,std::uintptr_t control,std::uint64_t control_length,bool heap){
        game_stl::WString wide;wide.Size=0;wide.Capacity=7;wide.Buffer[0]=0;
        leaf::Assign_Wide_Text_TC(&wide,reimpl::at<const wchar_t>(text),length);
        Init_Control_Name_YM(name,control,control_length,heap);
        const auto* color=static_cast<const float*>(engine::graphics::Palette_Color(1));
        Set_Gadget_Text_Color_By_Name_BS(UI_YM(),id(),Control_Name_YM(name),reinterpret_cast<const std::wstring*>(&wide),color);game_stl::Tidy(&name);game_stl::Tidy(&wide);
    };
    label(0x140816d30,6,0x140816d40,0x16,true);label(0x140816d58,3,0x140816d60,0x13,false);label(0x140816d78,9,0x140816d90,0x18,false);
    auto make_text=[](){void* memory=game_stl::Game_New(0x30);return memory?Init_Tree_Header(memory):nullptr;};
    *reimpl::at<void*>(0x140a621a0)=make_text();*reimpl::at<void*>(0x140a621a8)=make_text();
    localization::Load_File(*reimpl::at<void*>(0x140a621a0),0,reimpl::at<void>(0x140800a50));
    localization::Load_File(*reimpl::at<void*>(0x140a621a8),0,reimpl::at<void>(0x140800a50));
    *reimpl::at<std::int32_t>(0x140a11c90)=0;*reimpl::at<std::uint8_t>(0x140a62199)=1;
    flag(0x140816cf0,0x19,false,0);flag(0x140816d10,0x1d,false,1);
    auto* set=reimpl::at<String_Set_YM>(0x140a621b0);Clear_String_Set_YM(set);
    auto* files=reimpl::at<const char*>(0x140a11cc0);
    for(std::int32_t index=0;index<11;++index){
        if(index!=localization::Current_As<std::int32_t>()){
            const auto handle=Add_Megafile_Name_US(The_Archive_Manager(),files[index],0,0);
            if(handle!=-1){auto* vector=reimpl::at<Beam_Vector_YM<std::int32_t>>(0x140a11c98);const auto capacity=static_cast<std::int32_t>(vector->Capacity<<1)>>1;
                if(vector->Count>=capacity)foundation::set_dword_vector_capacity(vector,capacity+(capacity/10<10?10:capacity/10),0,1);
                vector->Data[vector->Count++]=handle;
            }
        }
    }
    auto* file=reimpl::original<void*(*)(const char*,const char*)>(0x14078013c)(*reimpl::at<const char*>(0x140a11cb0),reimpl::at<const char>(0x140816dac));
    if(file){char line[272];while(reimpl::original<char*(*)(char*,std::int32_t,void*)>(0x140780078)(line,256,file)){
        game_stl::String key;game_stl::Construct_Empty(&key);for(std::size_t i=0;i<256;++i){if(line[i]=='\n' || !line[i]){line[i]=0;break;}}
        leaf::Assign_String_TA(&key,line,std::strlen(line));
        if(Find_Name_Value_Sentinel18_Pointer_Entry(audio::Primary_Sound_Manager_Field<void,0x0>(),&key))Insert_String_Set_YM(set,&key);game_stl::Tidy(&key);
    }reimpl::original<std::int32_t(*)(void*)>(0x14077ff48)(file);}
    Populate_Language_List_TF();Refresh_SFX_List_YD();*reimpl::at<std::uint8_t>(0x140a62198)=1;*reimpl::at<std::int32_t>(0x140a6219c)=0;*reimpl::at<std::int32_t>(0x140a11c8c)=-1;Update_Sound_Selection_VE();
}
REIMPL_REPLACE(0x1400e5240,leaf::Initialize_SFX_Validation_YM);
void Handle_Speech_Tool_Event_YM(void* event_ptr){
    auto* event=static_cast<UI_Event_YM*>(event_ptr);if(!Back_Entry_Has_Id(UI_YM(),*reimpl::at<std::int32_t>(0x140a11f28)))return;
    auto selected=[](){return *reimpl::at<std::int32_t>(0x140a11f2c);};
    auto* set=reimpl::at<String_Set_YM>(0x140a62270);
    if(event->Kind==0){Close_Speech_Tool_WN();return;}
    if(event->Kind==2){Stop_Audio_Previews_YM();
        if(Event_Name_YM(event,"IDC_VIEW_ALL_RADIO_BUTTON",0x19)){*reimpl::at<std::uint32_t>(0x140a11f30)=1;*reimpl::at<std::uint8_t>(0x140a62259)=0;Populate_Speech_List_YE();*reimpl::at<std::int32_t>(0x140a11f2c)=-1;Refresh_Selected_Speech_VF();}
        if(Event_Name_YM(event,"IDC_VIEW_FLAGGED_RADIO_BUTTON",0x1d)){*reimpl::at<std::uint32_t>(0x140a11f30)=0;*reimpl::at<std::uint8_t>(0x140a62259)=1;Populate_Speech_List_YE();*reimpl::at<std::int32_t>(0x140a11f2c)=-1;Refresh_Selected_Speech_VF();}return;
    }
    if(event->Kind==10){
        if(Event_Name_YM(event,"IDC_LANGUAGE_LIST",0x11)){
            game_stl::WString wide;wide.Size=0;wide.Capacity=7;wide.Buffer[0]=0;game_stl::String name;Init_Control_Name_YM(name,0x140816db8,0x11,true);
            const auto language=static_cast<std::int32_t>(Read_Entry_Wide_Text_BP(UI_YM(),*reimpl::at<std::int32_t>(0x140a11f28),Control_Name_YM(name),&wide,nullptr,nullptr,nullptr));game_stl::Tidy(&name);
            *reimpl::at<std::int32_t>(0x140a6225c)=language;Clear_Owned_Text_Arrays_KW(*reimpl::at<void*>(0x140a62268));
            localization::Load_File(*reimpl::at<void*>(0x140a62268),language,reimpl::at<void>(0x140800a50));Populate_Language_Options_TP();Refresh_Local_List_UY();game_stl::Tidy(&wide);
        }
        if(Event_Name_YM(event,"IDC_SPEECHID_LIST",0x11))Refresh_Selected_Speech_VF();if(Event_Name_YM(event,"IDC_SAMPLES_LIST",0x10))Refresh_Speech_Sample_TS();return;
    }
    if(event->Kind!=1)return;
    if(Event_Name_YM(event,"IDC_CANCEL_BUTTON",0x11))Close_Speech_Tool_WN();if(Event_Name_YM(event,"IDC_SEARCH_BUTTON",0x11))Find_Speech_From_Search_VI();
    if(Event_Name_YM(event,"IDC_FLAG_BUTTON",0xf) && selected()>=0){
        game_stl::String key;game_stl::Construct_Empty(&key);auto* source=static_cast<game_stl::String*>(Pointer_Vector_48_Element_LK_Entry(audio::Speech_Field<void,0x0>(),selected()));
        if(source){Assign_String_YM(&key,source);Insert_String_Set_YM(set,&key);Populate_Speech_List_YE();game_stl::Tidy(&key);}
    }
    if(Event_Name_YM(event,"IDC_UNFLAG_BUTTON",0x11) && selected()>=0){
        game_stl::String key;game_stl::Construct_Empty(&key);auto* source=static_cast<game_stl::String*>(Pointer_Vector_48_Element_LK_Entry(audio::Speech_Field<void,0x0>(),selected()));
        if(source){Assign_String_YM(&key,source);auto* node=set->Head->Parent;auto* found=set->Head;
            while(!node->Is_Nil){if(Compare_Strings_YM(node->Key,key)<0)node=node->Right;else{found=node;node=node->Left;}}
            if(!found->Is_Nil && Compare_Strings_YM(key,found->Key)>=0 && found!=set->Head){auto* removed=static_cast<String_Node_YM*>(Extract_Tree_Node_LH(set,found));game_stl::Tidy(&removed->Key);game_stl::Game_Delete(removed,0x40);*reimpl::at<std::int32_t>(0x140a11f2c)=-1;Populate_Speech_List_YE();Refresh_Selected_Speech_VF();}game_stl::Tidy(&key);
        }
    }
    if(Event_Name_YM(event,"IDC_CLEAR_BUTTON",0x10)){Clear_String_Set_YM(set);if(*reimpl::at<std::uint8_t>(0x140a62259)){*reimpl::at<std::int32_t>(0x140a11f2c)=-1;Populate_Speech_List_YE();Refresh_Selected_Speech_VF();}}
    if(Event_Name_YM(event,"IDC_PLAYENG_BUTTON",0x12) && selected()>=0){if(void* entry=Pointer_Vector_48_Element_LK_Entry(audio::Speech_Field<void,0x0>(),selected()))Queue_Speech_Event_BQ(audio::Speech_Field<void,0x0>(),entry);}
    if(Event_Name_YM(event,"IDC_PLAYLOC_BUTTON",0x12) && selected()>=0){void* entry=Pointer_Vector_48_Element_LK_Entry(audio::Speech_Field<void,0x0>(),selected());const auto language=localization::Current_As<std::int32_t>();if(entry){localization::Current_As<std::int32_t>()=*reimpl::at<std::int32_t>(0x140a6225c);Queue_Speech_Event_BQ(audio::Speech_Field<void,0x0>(),entry);localization::Current_As<std::int32_t>()=language;}}
}
REIMPL_REPLACE(0x1400f6f60,leaf::Handle_Speech_Tool_Event_YM);
}
