#include "game/saves/owner_animation.hpp"
#include "game/application/tactical_controls.hpp"
#include "game/gameobject/reaction_animation.hpp"
#include "game/render/mesh_additive.hpp"
#include "game/ai/build_task.hpp"
#include "game/leaf/leaf_ax/leaf_api_ax.hpp"
#include "game/gameobject/animation_state.hpp"
#include "game/foundation/scalar_one.hpp"
#include "game/leaf/leaf_g/ratio_predicate.hpp"
#include "game/foundation/angle_wrap.hpp"
#include "game/statics/static_templates.hpp"
#include "game/model/vertex_formats.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/factions/database_runtime.hpp"
#include "game/config/game_constants.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/production/data.hpp"
#include "game/simulation/random_state.hpp"
#include "game/render/model_animations.hpp"
#include "game/ability/registry.hpp"
#include "game/modes/manager.hpp"
#include "game/signals/runtime.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/render/hardware_detection.hpp"
#include "game/render/graphics_profiles.hpp"
#include "game/render/terrain_renderer_resources.hpp"
#include "game/render/terrain_geometry_api.hpp"
#include "game/render/mesh_loading.hpp"
#include "game/render/effect_instance.hpp"
#include "game/render/model_access.hpp"
#include "game/render/texture.hpp"
#include "game/render/device_state.hpp"
#include "game/localization/database.hpp"
// leaf_yl: original names unknown; layouts follow the assigned disassembly.
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/render/frame_lifecycle.hpp"
#include "game/ui/named_control.hpp"
#include "game/leaf/leaf_yl/leaf_api_yl.hpp"
#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_nm/leaf_api_nm.hpp"
#include "game/leaf/leaf_ya/leaf_api_ya.hpp"
#include "game/leaf/leaf_sn/leaf_api_sn.hpp"
#include "game/leaf/leaf_pu/leaf_api_pu.hpp"
#include "game/leaf/leaf_yb/leaf_api_yb.hpp"
#include "game/leaf/leaf_ye/leaf_api_ye.hpp"
#include "game/leaf/leaf_yf/leaf_api_yf.hpp"
#include "game/leaf/leaf_yd/leaf_api_yd.hpp"
#include "game/leaf/leaf_bz/leaf_api_bz.hpp"
#include "game/leaf/leaf_pg/leaf_api_pg.hpp"
#include "game/leaf/leaf_ph/leaf_api_ph.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_wl/leaf_api_wl.hpp"
#include "game/leaf/leaf_bu/leaf_api_bu.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_lt/leaf_api_lt.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/leaf/leaf_my/leaf_api_my.hpp"
#include "game/leaf/leaf_ok/leaf_api_ok.hpp"
#include "game/leaf/leaf_tg/leaf_api_tg.hpp"
#include "game/leaf/leaf_tm/leaf_api_tm.hpp"
#include "game/leaf/leaf_tn/leaf_api_tn.hpp"
#include "game/leaf/leaf_uz/leaf_api_uz.hpp"
#include "game/leaf/leaf_xu/leaf_api_xu.hpp"
#include "game/leaf/leaf_vc/leaf_api_vc.hpp"
#include "game/leaf/leaf_vh/leaf_api_vh.hpp"
#include "game/leaf/leaf_cu/leaf_api_cu.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_xr/leaf_api_xr.hpp"
#include "game/gameobject/go_d/go_d.hpp"
#include "game/leaf/leaf_we/leaf_api_we.hpp"
#include "game/leaf/leaf_ml/leaf_api_ml.hpp"
#include "game/leaf/leaf_co/leaf_api_co.hpp"
#include "game/leaf/leaf_ge/leaf_api_ge.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_vu/leaf_api_vu.hpp"
#include "game/leaf/leaf_wc/leaf_api_wc.hpp"
#include "game/leaf/leaf_os/leaf_api_os.hpp"
#include "game/leaf/leaf_pt/leaf_api_pt.hpp"
#include "game/leaf/leaf_st/leaf_api_st.hpp"
#include "game/leaf/leaf_vg/leaf_api_vg.hpp"
#include "game/leaf/leaf_sx/leaf_api_sx.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"

#include "game/leaf/leaf_lv/leaf_api_lv.hpp"
#include "game/leaf/leaf_mg/leaf_api_mg.hpp"
#include "game/leaf/leaf_mf/leaf_api_mf.hpp"
#include "game/leaf/leaf_oe/leaf_api_oe.hpp"
#include "game/leaf/leaf_oq/leaf_api_oq.hpp"
#include "game/leaf/leaf_uc/leaf_api_uc.hpp"
#include "game/leaf/leaf_wi/leaf_api_wi.hpp"
#include "game/leaf/leaf_yg/leaf_api_yg.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_j/leaf_api_j.hpp"
#include "game/leaf/leaf_kz/leaf_api_kz.hpp"
#include "game/render/model_hierarchy.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_cg/leaf_api_cg.hpp"
#include "game/leaf/leaf_oj/leaf_api_oj.hpp"
#include "game/leaf/leaf_rh/leaf_api_rh.hpp"
#include "game/leaf/leaf_rj/leaf_api_rj.hpp"
#include "game/leaf/leaf_uq/leaf_api_uq.hpp"
#include "game/leaf/leaf_xj/leaf_api_xj.hpp"
#include <intrin.h>
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include "game/leaf/leaf_rd/leaf_api_rd.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_wa/leaf_api_wa.hpp"
#include "game/leaf/leaf_wq/leaf_api_wq.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_p/leaf_api_p.hpp"
#include "game/leaf/leaf_vn/leaf_api_vn.hpp"
#include "game/leaf/leaf_vo/leaf_api_vo.hpp"
#include "game/leaf/leaf_vw/leaf_api_vw.hpp"
#include "game/leaf/leaf_vx/leaf_api_vx.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_rn/leaf_api_rn.hpp"
#include "game/leaf/leaf_vs/leaf_api_vs.hpp"
#include "game/statics/singletons.hpp"
#include <d3d9.h>
#include <cstring>
#include <limits>
#include <cmath>
#include <cstddef>
#include <cstdint>
namespace {
struct Tether { std::uint8_t Pad[0x50]; void* Target; };
static_assert(offsetof(Tether,Target)==0x50);
struct Fleet { std::uint8_t Pad[0xc0]; Tether* Render; };
static_assert(offsetof(Fleet,Render)==0xc0);
struct Mode_List { std::uint8_t Pad[0x68]; std::int32_t Count; };
static_assert(offsetof(Mode_List,Count)==0x68);
struct Mode_Container { std::uint8_t Pad[0x18]; Mode_List* List; };
static_assert(offsetof(Mode_Container,List)==0x18);
struct Visibility { std::uint8_t Pad[0x28]; Mode_Container* Owner; std::uint8_t Ready; std::uint8_t Counted; std::uint8_t Pad32[6]; game_stl::WString Text; };
static_assert(offsetof(Visibility,Owner)==0x28);
static_assert(offsetof(Visibility,Ready)==0x30);
static_assert(offsetof(Visibility,Counted)==0x31);
static_assert(offsetof(Visibility,Text)==0x38);
struct Faction { std::uint8_t Pad[0x2fb0]; std::uint32_t Has_Penalty; };
static_assert(offsetof(Faction,Has_Penalty)==0x2fb0);
struct Player { std::uint8_t Pad[0x58]; std::int32_t Id; std::uint8_t Pad5c[0xc]; Faction* Name; std::uint8_t Pad70[0x18]; std::int32_t Level; };
static_assert(offsetof(Player,Id)==0x58);
static_assert(offsetof(Player,Name)==0x68);
static_assert(offsetof(Player,Level)==0x88);
struct Settings { std::uint32_t Unknown; std::int32_t First; std::int32_t Second; std::uint8_t Pad[0x14]; std::uint8_t Flags; };
static_assert(offsetof(Settings,First)==4);
static_assert(offsetof(Settings,Second)==8);
static_assert(offsetof(Settings,Flags)==0x20);
struct Model_Object { std::uint8_t Pad[0x298]; void* Type; void* Model; };
static_assert(offsetof(Model_Object,Type)==0x298);
static_assert(offsetof(Model_Object,Model)==0x2a0);
struct Color_Owner { std::uint8_t Pad[0x28]; Model_Object* Object; };
static_assert(offsetof(Color_Owner,Object)==0x28);
struct Special_State { std::uint8_t Pad[0x2d0]; std::uint32_t State; std::uint8_t Active; };
static_assert(offsetof(Special_State,State)==0x2d0);
static_assert(offsetof(Special_State,Active)==0x2d4);
struct Special_Object { std::uint8_t Pad[0x38]; std::uint8_t Signal[0x20]; std::int32_t Owner; std::uint8_t Pad5c[0xa4]; Special_State* State; };
static_assert(offsetof(Special_Object,Signal)==0x38);
static_assert(offsetof(Special_Object,Owner)==0x58);
static_assert(offsetof(Special_Object,State)==0x100);
struct Audio_Record { std::uint8_t Pad[0x1a0]; void* Event; };
static_assert(offsetof(Audio_Record,Event)==0x1a0);
std::int32_t Player_Count_YL() { return static_cast<std::int32_t>(static_cast<std::intptr_t>(*::players::Primary_Field<std::uintptr_t, 0x8>()-*::players::Primary_Field<std::uintptr_t>())>>3); }
// Signature from call sites 0x140346afd and 0x1402925c2: rcx receiver, eax state.
std::int32_t Mode_State_YL(void* object) { using Fn=std::int32_t(*)(void*); return (*static_cast<Fn**>(object))[0xe0/8](object); }
}
namespace leaf {
std::uintptr_t Render_And_Clear_Queued_Geometry_YL(void* self) {
    Render_Queued_Geometry_YA(self,0xbff);
    return Clear_Render_Tasks_NM(self);
}
REIMPL_REPLACE(0x140180d90,leaf::Render_And_Clear_Queued_Geometry_YL);
void Set_Fleet_Tether_Target_YL(void* self,void* fleet,void* target,std::uint8_t enabled) {
    auto* f=static_cast<Fleet*>(fleet);
    if(f->Render) f->Render->Target=target;
    if(!target) { Update_Tether_Render_SN(self,fleet); return; }
    for(std::int32_t i=0;i<Player_Count_YL();++i) {
        void* player=collision::Find_Owner_By_Index(::players::Primary_Field<void>(),i);
        if(player) Warn_Enemy_Fleet_YF(player,fleet,target,enabled);
    }
}
REIMPL_REPLACE(0x140435690,leaf::Set_Fleet_Tether_Target_YL);
void Initialize_Mode_Visibility_YL(void* self) {
    auto* s=static_cast<Visibility*>(self);
    if(s->Ready || !*engine::config::Game_Constants_Field<std::uint8_t,0x2ef>()) return;
    if(!s->Counted) {
        for(std::int32_t i=0;i<s->Owner->List->Count;++i)
            Count_Unexcluded_Behaviors_PU(self,Cached_List_Element_At_Entry(s->Owner->List,i),1);
        s->Counted=1;
    }
    Update_Mode_Visibility_YB(self);
    s->Text.Size=0;
    (s->Text.Capacity>=8?s->Text.Pointer:s->Text.Buffer)[0]=0;
    s->Ready=1;
}
REIMPL_REPLACE(0x1403c05d0,leaf::Initialize_Mode_Visibility_YL);
void Retreat_For_Current_Mode_YL() {
    void* mode=*engine::modes::Manager_Field<void*,0x38>();
    std::int32_t state=mode?Mode_State_YL(mode):*engine::modes::Manager_Field<std::int32_t,0x1c>();
    if(state==2) { Request_Retreat_YB(engine::ui::Command_Bar_At<void,0x140b27f60>()); return; }
    mode=*engine::modes::Manager_Field<void*,0x38>();
    state=mode?Mode_State_YL(mode):*engine::modes::Manager_Field<std::int32_t,0x1c>();
    if(state==1) Retreat_Clicked_YE(engine::ui::Command_Bar_At<void,0x140b27f60>());
}
REIMPL_REPLACE(0x140346ae0,leaf::Retreat_For_Current_Mode_YL);
extern "C" void* Owned_Named_Method_140346ae0() noexcept {return reinterpret_cast<void*>(&leaf::Retreat_For_Current_Mode_YL);}
void Update_Player_Technology_YL(void* self,void*,void* technology,void* settings) {
    if(!technology) return;
    void* mode=*engine::modes::Manager_Field<void*,0x38>();
    if((mode?Mode_State_YL(mode):*engine::modes::Manager_Field<std::int32_t,0x1c>())!=0) return;
    auto* list=static_cast<game_stl::Vector<Player*>*>(self);
    auto* config=static_cast<Settings*>(settings);
    for(std::int32_t i=0;i<static_cast<std::int32_t>(list->Last-list->First);++i) {
        auto** slot=list->First+i;
        auto* faction=(*slot)->Name;
        if(!faction) continue;
        if(config->Flags&0x20) {
            const std::int32_t penalty=faction->Has_Penalty? -1:0;
            Set_Technology_Level_YD(*slot,config->First+penalty,1,0);
            list->First[i]->Level=config->Second+penalty;
        } else {
            auto level=leaf::Technology_Name_Value_AX(technology,faction);
            Set_Technology_Level_YD(*slot,level,1,0);
            auto** saved=list->First;
            level=leaf::Technology_Limit_Name_Value_AX(technology,faction);
            saved[i]->Level=level;
        }
    }
}
REIMPL_REPLACE(0x140292590,leaf::Update_Player_Technology_YL);
void Apply_Owner_Model_Color_YL(void* self,void* owner) {
    tiny::Do_Nothing(); // 0x14001fa90, empty folded base method.
    auto* s=static_cast<Color_Owner*>(self);
    auto* player=static_cast<Player*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),static_cast<Player*>(owner)->Id));
    auto animation=Find_Named_Id_Case_Insensitive_BZ(s->Object->Type,reinterpret_cast<const std::string*>(player?player->Name:nullptr));
    engine::application::Observe_Ion_Owner_Animation(s->Object,animation,"before");
    {
        engine::saves::Space_Owner_Fixups::Refresh refresh(s->Object->Model);
        Change_Object_Animation_YF(s->Object,0,animation,1,0.0f,::engine::constants::Scalar_One,0,0,0,0);
    }
    engine::application::Observe_Ion_Owner_Animation(s->Object,animation,"after");
    float color[4];
    Compute_Owner_Color_UA(self,color);
    float model_color[3]={color[0],color[1],color[2]};
    if(s->Object->Model) Set_Model_Color_WL(s->Object->Model,model_color,0);
    Clone_Additive_Mesh_Shaders_PG(self);
    float additive[4]={model_color[0],model_color[1],model_color[2],engine::graphics::Mesh_Additive_Alpha};
    Set_Mesh_Additive_PH(self,additive);
    tiny::Do_Nothing(); // 0x1401f9440, Color3 destructor.
}
REIMPL_REPLACE(0x1405011c0,leaf::Apply_Owner_Model_Color_YL);
void Stop_Object_Special_State_YL(void*,void* object) {
    auto* o=static_cast<Special_Object*>(object);
    if(!o || !o->State) return;
    auto* state=o->State;
    state->State=0;
    void* dispatcher=engine::signals::Get_Dispatcher();
    Dispatch_Optional_Signal_UB(dispatcher,&o->Signal,0x29,0);
    Change_Object_Animation_YF(object,0x6b,0xffff,0,(0x1p-1f),::engine::constants::Scalar_One,0,0,0,0);
    if(state->Active==1) {
        reimpl::original<void(*)(void*,std::int32_t)>(0x1403657c0)(*engine::modes::Manager_Field<void*,0x38>(),o->Owner);
        state->Active=0;
    }
    auto* audio=static_cast<Audio_Record*>(Scan_Records_From_Index_Entry(object,0x34));
    if(audio && audio->Event) Set_Object_Loop_Audio_BU(object,0,audio->Event);
}
REIMPL_REPLACE(0x140713d20,leaf::Stop_Object_Special_State_YL);
}

namespace {
struct Inspection_Record { std::uint8_t Storage[0x1a8]; };
static_assert(sizeof(Inspection_Record)==0x1a8);
struct Hardware_Profile {
    game_stl::String Name; std::uint8_t Pad20[8]; game_stl::Vector<game_stl::String> Names;
    double TextureMegabytes,CpuGHz; std::uint32_t PixelVersion,VertexVersion;
    double Fill0,Fill1,Fill2,Fill3,IndexedValue; std::uint32_t Vendor;
    std::uint8_t Pad84[4]; game_stl::Vector<std::uint32_t> Devices;
};
static_assert(offsetof(Hardware_Profile,Name)==0);
static_assert(offsetof(Hardware_Profile,Names)==0x28);
static_assert(offsetof(Hardware_Profile,TextureMegabytes)==0x40);
static_assert(offsetof(Hardware_Profile,Devices)==0x88);
static_assert(sizeof(Hardware_Profile)==0xa0);
struct Graphics_Adapter { std::uint8_t Pad[0x20]; std::uint32_t Index; };
static_assert(offsetof(Graphics_Adapter,Index)==0x20);
struct Mode_Manager { std::uint8_t Pad[0x18]; void* Objects; };
static_assert(offsetof(Mode_Manager,Objects)==0x18);
struct Filter_Player { std::uint8_t Pad[0x4c]; std::int32_t Owner; };
static_assert(offsetof(Filter_Player,Owner)==0x4c);
struct Filtered_Objects { std::uint8_t Pad[8]; void** Data; std::int32_t Count; };
static_assert(offsetof(Filtered_Objects,Data)==8);
static_assert(offsetof(Filtered_Objects,Count)==0x10);
}
namespace leaf {
void Inspect_Object_YL(void* self) {
    Inspection_Record local;
    Construct_String_Tree_Owner_MY(&local);
    auto* records=reimpl::at<game_stl::Vector<Inspection_Record>>(0x140a62538);
    if(records->Last==records->End) Insert_Inspection_Record_YE(records,records->Last,&local);
    else { Copy_Effect_Description_XU(records->Last,&local); ++records->Last; }
    const auto index=static_cast<std::int32_t>(records->Last-records->First)-1;
    Create_Object_Preview_UZ(self,records->First+index);
    switch(*reimpl::at<std::int32_t>(0x140a62360)) {
        case 0: Gather_Object_Type_Information_TG(self,records->First+index); break;
        case 1: Collect_Trade_Route_Summary_TM(self,records->First+index); break;
        case 2: Collect_Type_Counts_TN(self,records->First+index); break;
    }
    Destroy_Inspection_Record_OK(&local);
}
REIMPL_REPLACE(0x14010a7c0,leaf::Inspect_Object_YL);

std::uint32_t End_Cinematic_Cleanup_YL() {
    void* key=First_Element_With_Flag_108((&engine::factions::Primary()));
    auto* player=reinterpret_cast<Filter_Player*>(leaf_c::Find_By_Key68(::players::Primary_Field<leaf_c::KeyedArrayOwner>(),key));
    float point[3]={0,0,0};
    auto* mode=*engine::modes::Manager_Field<Mode_Manager*,0x38>();
    auto* objects=static_cast<Filtered_Objects*>(Filter_Objects_KX(mode->Objects,1,-1,player->Owner,point,0.0f,0x7fffffff,-1));
    for(std::int32_t i=0;i<objects->Count;++i) if(objects->Data[i]) Refresh_Object_Children_YE(objects->Data[i]);
    if(!*engine::modes::Manager_Field<void*,0x38>()) {
        // Preserve the original's absolute-null vtable load at 0x140541ee6.
        auto address=std::uintptr_t{0};
        auto* table=*reinterpret_cast<std::uintptr_t* volatile*>(address);
        using Fn=void*(*)(void*);
        void* collision=reinterpret_cast<Fn>(table[0x230/8])(nullptr);
        if(collision) Update_Collision_Object_List_XR(collision);
    }
    return 0;
}
REIMPL_REPLACE(0x140541e20,leaf::End_Cinematic_Cleanup_YL);
}

namespace {
struct Movement_Type { std::uint8_t Pad[0x35]; std::uint8_t Enabled; std::uint8_t Pad36[0x2386]; float Limit; };
static_assert(offsetof(Movement_Type,Enabled)==0x35);
static_assert(offsetof(Movement_Type,Limit)==0x23bc);
struct Locomotor { std::uint8_t Pad[0xec]; std::uint32_t Unknown; std::uint8_t Padf0[4]; float Remaining; std::uint8_t Padf8[0x1b0]; std::int32_t State; };
static_assert(offsetof(Locomotor,Unknown)==0xec);
static_assert(offsetof(Locomotor,Remaining)==0xf4);
static_assert(offsetof(Locomotor,State)==0x2a8);
struct Moving_Object { std::uint8_t Pad[0xa8]; Locomotor* Movement; std::uint8_t Padb0[0x1e8]; Movement_Type* Type; };
static_assert(offsetof(Moving_Object,Movement)==0xa8);
static_assert(offsetof(Moving_Object,Type)==0x298);
struct Movement_Owner { std::uint8_t Pad[0x28]; Moving_Object* Object; };
static_assert(offsetof(Movement_Owner,Object)==0x28);
struct Path_Record { std::uint8_t Pad[0x6d]; std::uint8_t Active; };
static_assert(offsetof(Path_Record,Active)==0x6d);
struct Animation_Request { std::uint8_t Pad[0x1c]; float Duration; std::uint8_t Tail[0x10]; };
static_assert(offsetof(Animation_Request,Duration)==0x1c);
static_assert(sizeof(Animation_Request)==0x30);
std::int32_t Current_Animation_YL(void* object) {return gameobject::Get_Unknown2A0_Int_Or_Minus_One(static_cast<GameObjectClass*>(object));}
bool Animation_In_Set_YL(std::int32_t group) {return reimpl::original<bool(*)(std::int32_t)>(0x14027b5e0)(group);}
bool Animation_Is_Listed_YL(const std::int32_t* group) {return gameobject::Animation_Is_Listed(group);}
void Set_Animation_Duration_YL(void* object,float value) {reimpl::original<void(*)(void*,float,std::uint8_t)>(0x1403a7b70)(object,value,0);}
}
namespace leaf {
void Update_Movement_Animation_YL(void* self) {
    auto* s=static_cast<Movement_Owner*>(self);
    if(!s->Object->Movement || !s->Object->Type) return;
    float parameter=*engine::config::Game_Constants_Field<float,0x1518>(),duration=1.0f,frame=0.0f;
    std::uint32_t flags=0xffff;
    const auto group=Choose_Movement_Animation_WE(self,&parameter,&duration,&flags,&frame);
    auto current=Current_Animation_YL(s->Object);
    if(current==group) {
        Set_Animation_Duration_YL(s->Object,duration);
        const auto other=reimpl::original<std::int32_t(*)(void*)>(0x140395b10)(s->Object);
        if((other==2 && current==0x42)||(other==0x42 && current==2))
            reimpl::original<void(*)(void*,float)>(0x1403a8120)(s->Object,duration);
        return;
    }
    float fade;
    if(Animation_In_Set_YL(current) || Animation_Is_Listed_YL(&current)) fade=::engine::constants::Scalar_One;
    else if(Is_Special_Render_Mode_CO(current)) fade=0.5f;
    else fade=duration;
    Set_Animation_Duration_YL(s->Object,fade);
    const bool mode=!Animation_In_Set_YL(group);
    Change_Object_Animation_YF(s->Object,group,flags,static_cast<std::uint8_t>(mode),parameter,duration,0,0,0,0);
    const auto count=Object_Animation_Frame_Count_ML(s->Object,group);
    if(count) {
        auto frames=reimpl::original<std::int32_t(*)(void*)>(0x140395570)(s->Object);
        reimpl::original<void(*)(void*,float,std::uint8_t)>(0x1403a7b30)(s->Object,static_cast<float>(frames)*(frame/static_cast<float>(count)),0);
    }
}
REIMPL_REPLACE(0x14062cf90,leaf::Update_Movement_Animation_YL);
void Play_Turn_Animation_YL(void* self,void* from,void* to) {
    auto* s=static_cast<Movement_Owner*>(self);
    const auto group=Current_Animation_YL(s->Object);
    const auto ability=Is_Unit_Ability_Enabled_VU(s->Object,7,1);
    float speed=Scaled_Field_38C_By_Mode(s->Object->Type);
    if(::collision::Object_Component_State_Is_Seven(s->Object)) speed*=*engine::config::Game_Constants_Field<float,0x150c>();
    if(Is_Special_Render_Mode_CO(group)) return;
    float angles[3];
    Subtract_Euler_Once_CE(static_cast<const float*>(from),angles,static_cast<const float*>(to));
    float time=static_cast<float>(foundation::Absolute(static_cast<double>(angles[2])))/speed;
    time*=0.03333f;
    const float maximum=*engine::config::Game_Constants_Field<float,0x1528>();
    if(!(time<maximum)) time=maximum; // minss selects its second operand on NaN.
    const float angle=::Wrap_Degrees_180(angles[2]);
    Get_Dominant_Relation_WC(s->Object);
    const std::int32_t turn=(ability?0x48:3)+((angle<0.0f || std::isnan(angle))?1:0);
    const float rate=ability?0.5f:(1.0f);
    if(Object_Animation_Frame_Count_ML(s->Object,turn)) Change_Object_Animation_YF(s->Object,turn,0xffff,1,time,rate,0,0,0,0);
}
REIMPL_REPLACE(0x14062bef0,leaf::Play_Turn_Animation_YL);
bool Update_Movement_Path_State_YL(void* self,std::uint32_t* status) {
    auto* s=static_cast<Movement_Owner*>(self);
    auto* locomotor=s->Object->Movement;
    auto* type=s->Object->Type;
    if(!locomotor || !type) {*status=0x80650001;return true;}
    if(type->Limit>0.0f && locomotor->State!=1) {locomotor->State=2;return true;}
    auto* path=static_cast<Path_Record*>(collision::Collision_Last_Ticket(locomotor));
    auto set_state=[&](std::uint32_t value){tiny::Set_Dword_Field<0x48>(locomotor,value);};
    if(!path || leaf_h::Cursor_At_Last_Or_Empty(reinterpret_cast<leaf_h::Entries52Owner*>(path))) {set_state(0x15);return false;}
    if(!path->Active) {set_state(type->Enabled?0x14+(Current_Animation_YL(s->Object)!=0x10):0x15);return false;}
    if(!type->Enabled) {set_state(0x13);Advance_Movement_Along_Path_VG(self);return true;}
    if(Current_Animation_YL(s->Object)!=0x10) {
        float rate=Movement_Time_Factor_PT(type,s->Object);
        Change_Object_Animation_YF(s->Object,0x10,0xffff,0,0.03333f*6.0f,rate,0,0,0,0);
        locomotor->Unknown=0;
        Advance_Movement_Along_Path_VG(self);
        return true;
    }
    const float base=gameobject::Get_Unknown2A0_Float_Or_Minus_One(reinterpret_cast<GameObjectClass*>(s->Object));
    Animation_Request request;
    Init_Record30_Default(&request);
    Copy_Animation_Request_SX(s->Object,&request);
    float remaining=request.Duration+base;
    const auto frames=reimpl::original<std::int32_t(*)(void*)>(0x140395570)(s->Object);
    remaining-=static_cast<float>(frames-2);
    if(!(remaining>0.0f)) remaining=0.0f;
    locomotor->Remaining=remaining;
    if(Is_Animation_At_End_ST(s->Object)) {set_state(0x13);Reset_Animation_Request_OS(&request);return false;}
    Reset_Animation_Request_OS(&request);
    Advance_Movement_Along_Path_VG(self);
    return true;
}
REIMPL_REPLACE(0x14061ff40,leaf::Update_Movement_Path_State_YL);
}

namespace {
// alD3dMesh: buffer types follow CreateVertexBuffer/CreateIndexBuffer.
struct Cpu_Mesh_Buffers { void* Indices; void* Vertices; };
static_assert(offsetof(Cpu_Mesh_Buffers,Indices)==0);
static_assert(offsetof(Cpu_Mesh_Buffers,Vertices)==8);
struct Mesh {
    std::uint8_t Pad[0x20]; std::int32_t Vertex_Count,Triangle_Count,Vertex_Type;
    std::uint32_t Format; std::int32_t Stride; std::int32_t Merged_Count;std::uint8_t Merge_Flag;std::uint8_t Pad39[0x37];
    IDirect3DIndexBuffer9* Indices; IDirect3DVertexBuffer9* Vertices;
    std::uint8_t Pad80[0x88]; Cpu_Mesh_Buffers* Cpu;
};
static_assert(offsetof(Mesh,Vertex_Count)==0x20);
static_assert(offsetof(Mesh,Triangle_Count)==0x24);
static_assert(offsetof(Mesh,Vertex_Type)==0x28);
static_assert(offsetof(Mesh,Format)==0x2c);
static_assert(offsetof(Mesh,Stride)==0x30);
static_assert(offsetof(Mesh,Merged_Count)==0x34);static_assert(offsetof(Mesh,Merge_Flag)==0x38);
static_assert(offsetof(Mesh,Indices)==0x70);
static_assert(offsetof(Mesh,Vertices)==0x78);
static_assert(offsetof(Mesh,Cpu)==0x108);
struct Mesh_Vertex { std::uint8_t Storage[0x90]; };
static_assert(sizeof(Mesh_Vertex)==0x90);
struct Type_Chain { void* Unknown; Type_Chain* Next; };
static_assert(offsetof(Type_Chain,Next)==8);
struct Mesh_Type { std::uint8_t Pad[0x94]; std::int32_t Vertex_Type; };
static_assert(offsetof(Mesh_Type,Vertex_Type)==0x94);
struct Mesh_Source { void* Vtable; std::uint8_t Pad[0x28]; Mesh_Type* Type; };
static_assert(offsetof(Mesh_Source,Type)==0x30);
void Report_D3D_Error_YL(std::int32_t result) {
    if(result>=0) return;
    using Debug=void(*)(const char*);
    (*reimpl::at<Debug>(reimpl::Import::KERNEL32_OutputDebugStringA))(leaf::Error_Code_Name_YG(result));
    (*reimpl::at<Debug>(reimpl::Import::KERNEL32_OutputDebugStringA))("\n");
}
}
namespace leaf {
std::uintptr_t Read_Mesh_Indices_YL(void* self,void* reader) { return engine::graphics::Read_Mesh_Index_Chunk(self,reader); }
void Read_Mesh_Vertices_YL(void* self,void* reader) { engine::graphics::Read_Mesh_General_Chunk(self,reader); }
bool Create_Mesh_From_Vertices_YL(void* self,const void* vertices,std::int32_t count,const void* indices,std::int32_t index_count,void* source,std::uint8_t bounds) { return engine::graphics::Create_Mesh_From_General(self,vertices,count,indices,index_count,source,bounds); }
}

namespace {
struct Grid_Vertex { float X,Y,Z,Nx,Ny,Nz; std::uint32_t Color; float U,V; };
static_assert(sizeof(Grid_Vertex)==0x24);
static_assert(offsetof(Grid_Vertex,X)==0); static_assert(offsetof(Grid_Vertex,Y)==4);
static_assert(offsetof(Grid_Vertex,Z)==8); static_assert(offsetof(Grid_Vertex,Nx)==0xc);
static_assert(offsetof(Grid_Vertex,Ny)==0x10); static_assert(offsetof(Grid_Vertex,Nz)==0x14);
static_assert(offsetof(Grid_Vertex,Color)==0x18);static_assert(offsetof(Grid_Vertex,U)==0x1c);static_assert(offsetof(Grid_Vertex,V)==0x20);
struct Grid { std::uint8_t Pad[8]; void* Scale; std::uint8_t Pad10[0x30]; std::uint32_t Triangle_Count,Vertex_Count,Format,Stride; IDirect3DIndexBuffer9* Indices; IDirect3DVertexBuffer9* Vertices; };
static_assert(offsetof(Grid,Scale)==8);static_assert(offsetof(Grid,Triangle_Count)==0x40);static_assert(offsetof(Grid,Vertex_Count)==0x44);static_assert(offsetof(Grid,Format)==0x48);static_assert(offsetof(Grid,Stride)==0x4c);static_assert(offsetof(Grid,Indices)==0x50);static_assert(offsetof(Grid,Vertices)==0x58);
struct Turn_Locomotor { std::uint8_t Pad[0x48]; std::int32_t State; };
static_assert(offsetof(Turn_Locomotor,State)==0x48);
struct Turn_Object {std::uint8_t Pad[0x78]; float Position[3]; float Angles[3]; std::uint8_t Pad90[0x18]; Turn_Locomotor* Movement;};
static_assert(offsetof(Turn_Object,Position)==0x78);static_assert(offsetof(Turn_Object,Angles)==0x84);static_assert(offsetof(Turn_Object,Movement)==0xa8);
struct Turn_Owner {std::uint8_t Pad[0x28]; Turn_Object* Object;};
static_assert(offsetof(Turn_Owner,Object)==0x28);
}
namespace leaf {

void Build_Grid_Buffers_YL(void* self){engine::graphics::Build_Terrain_Renderer_Grid(self);}
void Advance_Turn_Toward_Target_YL(void* self,const float* target,float* residual) {
    auto* s=static_cast<Turn_Owner*>(self);
    if(!s->Object->Movement) return;
    float desired[3]={target[0],target[1],target[2]};
    float angles[3]={s->Object->Angles[0],s->Object->Angles[1],s->Object->Angles[2]},difference[3];
    Subtract_Euler_Once_CE(desired,difference,angles);
    const float delta=::Wrap_Degrees_180(difference[2]);
    float angle=::Wrap_Degrees_180(angles[2]);
    const auto state=s->Object->Movement->State;
    const float threshold=state==0x20?0.0f:10.0f;
    std::int32_t group=2;
    if(delta>threshold) group=3;
    else if(-threshold>delta) group=4;
    else if(state==0x20) group=Current_Animation_YL(s->Object);
    float remaining=0;
    if(delta>0) {
        if(delta>*residual) angle+=*residual;
        else {remaining=*residual-delta;angle+=delta;}
    } else {
        if(-delta>*residual) angle-=*residual;
        else {remaining=*residual+delta;angle+=delta;}
    }
    *residual=remaining;
    auto* movement=s->Object->Movement;
    if(movement) {
        const auto current=Current_Animation_YL(s->Object);
        if((static_cast<std::uint32_t>(current)-2<=2 || Animation_In_Set_YL(current) || (current==0x11 && movement->State==0x20)) && current!=group) {
            bool blocked=false;
            if(gameobject::Model_Flag_108(s->Object)) {
                const auto next=reimpl::original<std::int32_t(*)(void*)>(0x140395b10)(s->Object);
                blocked=(next==3 && group==4)||(next==4 && group==3);
            }
            if(!blocked) {
                if((current==3 && group==4)||(current==4 && group==3)) group=2;
                std::int32_t transition=1;
                if(gameobject::Model_Flag_108(s->Object) && reimpl::original<std::int32_t(*)(void*)>(0x140395b10)(s->Object)==2 && group==2) transition=3;
                const float frame=gameobject::Get_Unknown2A0_Float_Or_Minus_One(reinterpret_cast<GameObjectClass*>(s->Object));
                const auto repeats=_mm_cvttss_si32(_mm_set_ss(frame+0.5f));
                Change_Object_Animation_YF(s->Object,group,0xffff,1,(0.03333f*15.0f),::engine::constants::Scalar_One,repeats,transition,0,0);
            }
        }
    }
    float rotation[3]={0,0,Wrap_Degrees_To_0_360(angle)};
    Set_Object_Position_Pair(s->Object,rotation);
    // Signature from call site 0x140639e59: rcx owner, rdx object position.
    using Fn=void(*)(void*,const float*);
    (*static_cast<Fn**>(self))[0x2f8/8](self,s->Object->Position);
}
REIMPL_REPLACE(0x140639bb0,leaf::Advance_Turn_Toward_Target_YL);
}

namespace {
struct Shader_Mesh { std::uint8_t Pad[0x30]; std::uint8_t Flags,Options; };
static_assert(offsetof(Shader_Mesh,Flags)==0x30);static_assert(offsetof(Shader_Mesh,Options)==0x31);
struct Timed_Type {std::uint8_t Pad[0xa00];std::uint32_t Duration;};
static_assert(offsetof(Timed_Type,Duration)==0xa00);
struct Animation_Model {std::uint8_t Pad[0xb0];void* Animations;};
static_assert(offsetof(Animation_Model,Animations)==0xb0);
struct Object_Mode {std::uint8_t Pad[0x20];void* Mode;};
static_assert(offsetof(Object_Mode,Mode)==0x20);
struct Animation_Timer {std::uint8_t Pad[0x18];std::int32_t End;};
static_assert(offsetof(Animation_Timer,End)==0x18);
struct Timed_Object {std::uint8_t Pad[0x58];std::int32_t Owner;std::uint8_t Pad5c[0xdc];Animation_Timer* Timer;std::uint8_t Pad140[0x158];Timed_Type* Type;Animation_Model* Model;std::uint8_t Pad2a8[0x10];Object_Mode* Context;};
static_assert(offsetof(Timed_Object,Owner)==0x58);static_assert(offsetof(Timed_Object,Timer)==0x138);static_assert(offsetof(Timed_Object,Type)==0x298);static_assert(offsetof(Timed_Object,Model)==0x2a0);static_assert(offsetof(Timed_Object,Context)==0x2b8);
struct Adjustment_Player {std::uint8_t Pad[0x360];void* Adjustments;};
static_assert(offsetof(Adjustment_Player,Adjustments)==0x360);
struct Adjustment {std::uint8_t Pad[0x2c];float Space,Land;};
static_assert(offsetof(Adjustment,Space)==0x2c);static_assert(offsetof(Adjustment,Land)==0x30);
struct Mode_Time {std::uint8_t Pad[0x10];std::int32_t Frame;};
static_assert(offsetof(Mode_Time,Frame)==0x10);
}
namespace leaf {
void Initialize_Timed_Object_Animation_YL(void*,void* object) {
    tiny::Do_Nothing();
    auto* o=static_cast<Timed_Object*>(object);
    if(!o->Model) return;
    void* hierarchy=game::Get_Hierarchy_Model(o->Model);
    if(!hierarchy) return;
    for(std::int32_t i=0;i<engine::graphics::Hierarchy_Count_As<std::int32_t>(hierarchy);++i) {
        auto* mesh=static_cast<Shader_Mesh*>(Pair16_Value_At(hierarchy,i));
        if(mesh->Options&0x20) mesh->Flags|=1;
    }
    std::int64_t duration=o->Type->Duration;
    auto player=[&](){return static_cast<Adjustment_Player*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),o->Owner));};
    float rate=1.0f;
    if(player() && player()->Adjustments) {
        float multiplier=1.0f;
        if(Mode_State_YL(o->Context->Mode)==2) multiplier=static_cast<Adjustment*>(Get_Adjustment_KZ(player()->Adjustments))->Space;
        else if(Mode_State_YL(o->Context->Mode)==1) multiplier=static_cast<Adjustment*>(Get_Adjustment_KZ(player()->Adjustments))->Land;
        duration=_mm_cvttss_si64(_mm_set_ss(static_cast<float>(duration)*multiplier));
    }
    const auto unsigned_duration=static_cast<std::uint32_t>(duration);
    if(!unsigned_duration || !o->Timer) return;
    void* animation=Slot_Pointer_At_Or_Null(o->Model->Animations,0x4a,0);
    if(!animation) return;
    auto* mode=*engine::modes::Manager_Field<Mode_Time*,0x38>();
    const std::int32_t elapsed=static_cast<std::int32_t>(static_cast<std::uint32_t>(o->Timer->End)-static_cast<std::uint32_t>(mode?mode->Frame:0));
    const float fraction=1.0f-((static_cast<float>(elapsed)/static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>()))/static_cast<float>(unsigned_duration));
    // Signatures from call sites 0x1405d701a/0x1405d704c (rcx, eax frame count)
    // and 0x1405d7039/0x1405d705c (rcx, xmm0 playback duration).
    using Count=std::int32_t(*)(void*);using Length=float(*)(void*);
    auto count=[&](){return (*static_cast<Count**>(animation))[5](animation);};
    auto length=[&](){return (*static_cast<Length**>(animation))[7](animation);};
    const auto calculated=_mm_cvttss_si32(_mm_set_ss(static_cast<float>(count())*fraction));
    const auto repeats=calculated<0?0:calculated;
    if(length()!=0.0f) {const float frames=static_cast<float>(count());rate=(frames/length())/static_cast<float>(unsigned_duration);}
    Change_Object_Animation_YF(object,0x4a,0,0,0.0f,rate,repeats,0,0,0);
}
REIMPL_REPLACE(0x1405d6e40,leaf::Initialize_Timed_Object_Animation_YL);
}

namespace {
struct Ability_State {std::uint8_t Pad[8];std::uint8_t Manager[0x2b0];std::int32_t Count;};
static_assert(offsetof(Ability_State,Manager)==8);static_assert(offsetof(Ability_State,Count)==0x2b8);
struct Effect_Object {std::uint8_t Pad[0x78];float Position[3];std::uint8_t Pad84[0x7c];Ability_State* Ability;std::uint8_t Pad108[0x190];void* Type;};
static_assert(offsetof(Effect_Object,Position)==0x78);static_assert(offsetof(Effect_Object,Ability)==0x100);static_assert(offsetof(Effect_Object,Type)==0x298);
struct Target_Effect {std::uint8_t Pad[0x128];void* Related_Type;std::uint8_t Pad130[0x50];float Chance,Base,Scale,Duration;};
static_assert(offsetof(Target_Effect,Related_Type)==0x128);static_assert(offsetof(Target_Effect,Chance)==0x180);static_assert(offsetof(Target_Effect,Base)==0x184);static_assert(offsetof(Target_Effect,Scale)==0x188);static_assert(offsetof(Target_Effect,Duration)==0x18c);
void* Query_Component_YL(void* object,std::uint32_t type) {
    // Signature from call sites 0x1406f72a0 and 0x1406f72eb: rcx receiver,
    // edx component id, full RAX result. Scratch RAX is the table pointer.
    using Fn=void*(*)(void*,std::uint32_t);return (*static_cast<Fn**>(object))[2](object,type);
}
}
namespace leaf {
bool Apply_Target_Teleport_Effect_YL(void* self,void* object,void* target) {
    // Signatures from call sites 0x1406f726b (rcx,rdx,r8d) and
    // 0x1406f728a (rcx,rdx,r8; AL predicate).
    if(object && target) {using Fn=void(*)(void*,void*,std::uint32_t);(*static_cast<Fn**>(self))[15](self,object,3);}
    using Check=bool(*)(void*,void*,void*);
    if(!(*static_cast<Check**>(self))[5](self,object,target)) return false;
    void* component=Query_Component_YL(target,0x31);
    if(!component) return false;
    const auto group=Current_Animation_YL(object);
    if(static_cast<std::uint32_t>(group)-0x25<=1 && Named_List_Contains_Object_UB(self,object,target)==1) return true;
    if(group==0x27) return false;
    void* behavior=Query_Component_YL(object,1);
    // Signature from call site 0x1406f72f9: rcx only, AL predicate, RDX scratch vtable.
    if(behavior) {using Fn=bool(*)(void*);if((*static_cast<Fn**>(behavior))[0x1a8/8](behavior)) return false;}
    if(!Check_Target_With_Script_Override(self,object,target,nullptr)) return false;
    if(Check_Target_Exclusion_With_Script_Override(self,object,target,nullptr)) return false;
    auto* effect=static_cast<Target_Effect*>(self);
    const float chance=leaf_h::Random_Unit();
    if(chance>=effect->Chance) return false;
    auto* source=static_cast<Effect_Object*>(object);
    auto* destination=static_cast<Effect_Object*>(target);
    auto* ability=source->Ability;
    if(ability) SpecialAbilityManagerClass_Cancel_Named_OJ(&ability->Manager,reimpl::at<const char>(0x1408b5f68),1);
    Apply_Named_Object_Effect(self,object,target,0,1);
    float direction[3];Direction_To_Euler_BV(direction,source->Position,destination->Position);
    direction[0]=0;direction[1]=0;
    Set_Object_Position_Pair(object,direction);
    Set_Object_Behavior_Counters_PT(object,1,1);
    Change_Object_Animation_YF(object,0x25,0xffff,0,(0x1.99999ap-3f),::engine::constants::Scalar_One,0,0,0,0);
    Apply_Effect_To_Two_Objects_CG(self,object,target);
    const float speed=Get_Modified_Speed_RJ(destination->Type,target);
    const float value=Modified_Player_Value_RH(destination->Type,target);
    float amount=(speed+value)*effect->Scale+effect->Base;
    Begin_Fade_Teleport_XJ(component,target,effect->Related_Type);
    reimpl::original<void(*)(void*,void*,void*,float,float)>(0x140633700)(component,target,object,amount,effect->Duration);
    if(ability && ability->Count) Begin_Timed_Effect_UQ(object,(0x1.333334p-2f));
    void* mode=*engine::modes::Manager_Field<void*,0x38>();
    // Signature from call site 0x1406f74ac: rcx mode, rdx object, r8 target.
    if(mode) {using Fn=void(*)(void*,void*,void*);(*static_cast<Fn**>(mode))[0x260/8](mode,object,target);}
    return true;
}
REIMPL_REPLACE(0x1406f7240,leaf::Apply_Target_Teleport_Effect_YL);
}

namespace {
struct Credits_Player {std::uint8_t Pad[0x70];float Credits;};
static_assert(offsetof(Credits_Player,Credits)==0x70);
struct Buy_Buffer {void* Data;std::uint32_t Count,Capacity;};
static_assert(offsetof(Buy_Buffer,Data)==0);static_assert(offsetof(Buy_Buffer,Count)==8);static_assert(offsetof(Buy_Buffer,Capacity)==0xc);
void Clear_Buy_Buffer_YL(Buy_Buffer* buffer) {
    if(!buffer->Data) return;
    if(buffer->Capacity&0x80000000) {
        using Heap=void*(*)();using Free=std::int32_t(*)(void*,std::uint32_t,void*);
        void* heap=(*reimpl::at<Heap>(reimpl::Import::KERNEL32_GetProcessHeap))();
        (*reimpl::at<Free>(reimpl::Import::KERNEL32_HeapFree))(heap,0,buffer->Data);
    } else game_stl::Game_Delete(buffer->Data,0);
    buffer->Capacity&=0x80000000;buffer->Data=nullptr;buffer->Count=0;
}
void Dialog_String_YL(game_stl::String* value,std::uintptr_t address,std::uint64_t length,bool heap) {
    value->Size=length;value->Capacity=heap?31:15;
    char* data=value->Buffer;
    if(heap) {value->Pointer=static_cast<char*>(game_stl::Game_New(32));data=value->Pointer;}
    std::memcpy(data,reimpl::at<const char>(address),static_cast<std::size_t>(length));data[length]=0;
}
void Free_Dialog_String_YL(game_stl::String* value) {if(value->Capacity>=16) game_stl::Deallocate_Bytes(value->Pointer,value->Capacity+1);}
}
namespace leaf {
void Open_Skirmish_Buy_Dialog_YL(void* context,std::uint8_t flag,std::uint32_t category) {
    if(*reimpl::at<std::uint8_t>(0x140a62210)==1) return;
    *reimpl::at<std::uint32_t>(0x140a62218)=0;*reimpl::at<std::uint32_t>(0x140a62214)=0;
    *reimpl::at<std::uint32_t>(0x140a11d8c)=category;
    game_stl::String name;
    Dialog_String_YL(&name,0x140817260,0x1d,true);
    *reimpl::at<std::int32_t>(0x140a11d88)=static_cast<std::int32_t>(Create_Named_Dialog_UZ(engine::ui::Primary_GUI_Field<void,0>(),&name,reimpl::at<void>(0x1400ee400),0,1,::engine::constants::Scalar_One,1));
    Free_Dialog_String_YL(&name);
    if(*reimpl::at<std::int32_t>(0x140a11d88)==-1) {*reimpl::at<std::uint8_t>(0x140a62210)=0;return;}
    Dialog_String_YL(&name,0x1407ffb28,0x17,true);
    Set_Gadget_Visible_NY(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a11d88),reinterpret_cast<const std::string*>(&name),0);
    Free_Dialog_String_YL(&name);
    *reimpl::at<std::uint8_t>(0x140a62210)=1;
    if(!*engine::modes::Manager_Field<void*,0x38>()) {
        *reimpl::at<std::uint32_t>(0x140a62214)=*engine::config::Game_Constants_Field<std::uint32_t,0x1184c>();
        *reimpl::at<std::uint32_t>(0x140a62218)=*engine::config::Game_Constants_Field<std::uint32_t,0x1184c>();
    } else {
        auto* player=static_cast<Credits_Player*>(Current_Pointer(::players::Primary_Field<void>()));
        *reimpl::at<std::int32_t>(0x140a62218)=_mm_cvttss_si32(_mm_set_ss(player->Credits));
        Dialog_String_YL(&name,0x140817280,15,false);
        Invoke_Named_Control_Slot12_RD(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a11d88),reinterpret_cast<const std::string*>(&name));Free_Dialog_String_YL(&name);
        Dialog_String_YL(&name,0x140817290,19,true);
        Invoke_Named_Control_Slot12_RD(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a11d88),reinterpret_cast<const std::string*>(&name));Free_Dialog_String_YL(&name);
        Dialog_String_YL(&name,0x1408172a8,15,false);
        Invoke_Named_Control_Slot12_RD(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a11d88),reinterpret_cast<const std::string*>(&name));Free_Dialog_String_YL(&name);
        Dialog_String_YL(&name,0x1408172d0,14,false);
        void* text=Find_Localized_Text_UP(localization::Master_As<void>(),"TEXT_BUTTON_REINFORCE");
        Set_Gadget_Text_NY(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a11d88),reinterpret_cast<const std::string*>(&name),text);Free_Dialog_String_YL(&name);
    }
    *reimpl::at<void*>(0x140a62220)=context;*reimpl::at<std::uint8_t>(0x140a62211)=flag;
    Clear_Buy_Buffer_YL(reimpl::at<Buy_Buffer>(0x140a11db0));
    Clear_Buy_Buffer_YL(reimpl::at<Buy_Buffer>(0x140a11d98));
    Refresh_Selectable_Types_WQ();Populate_Skirmish_Buy_List_YF();
    Dialog_String_YL(&name,0x1408172e0,31,true);
    engine::ui::Select_Named_Listbox_Row(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a11d88),reinterpret_cast<const std::string*>(&name),0);
    Free_Dialog_String_YL(&name);
    Refresh_Credits_Balance_WA();
}
REIMPL_REPLACE(0x1400eddd0,leaf::Open_Skirmish_Buy_Dialog_YL);
}

namespace {
struct Cloak_Type {std::uint8_t Pad[0x30];std::uint8_t Mode;};static_assert(offsetof(Cloak_Type,Mode)==0x30);
struct Cloak_Ability {std::uint8_t Pad[0x28];std::uint8_t Blocked;};static_assert(offsetof(Cloak_Ability,Blocked)==0x28);
struct Cloak_Movement {std::uint8_t Pad[0x1f0];void* State;std::uint8_t Pad1f8[0xac];std::uint8_t Flag;};
static_assert(offsetof(Cloak_Movement,State)==0x1f0);static_assert(offsetof(Cloak_Movement,Flag)==0x2a4);
struct Cloak_Children {std::uint8_t Pad[0x10];void** Data;std::int32_t Count;};
static_assert(offsetof(Cloak_Children,Data)==0x10);static_assert(offsetof(Cloak_Children,Count)==0x18);
struct Cloak_State {std::uint8_t Pad[8];std::int32_t Active;};static_assert(offsetof(Cloak_State,Active)==8);
struct Cloak_Object {
    std::uint8_t Pad[0xa8];Cloak_Movement* Movement;std::uint8_t Padb0[0x40];void* Status;
    std::uint8_t Padf8[8];Cloak_Ability* Ability;std::uint8_t Pad108[8];Cloak_Children* Children;
    std::uint8_t Pad118[0xf8];Cloak_State* State;std::uint8_t Pad218[0x80];Cloak_Type* Type;void* Model;std::uint8_t Pad2a8[8];Cloak_Object* Linked;
    std::uint8_t Pad2b8[0x7b];std::uint8_t Behavior1;std::uint8_t Pad334[0x14];std::uint8_t Behavior16;
    std::uint8_t Pad349[0x2f];std::uint8_t Behavior46;std::uint8_t Pad379[0xa];std::uint8_t Behavior83;
    std::uint8_t Pad384[6];std::uint8_t Behavior8a;std::uint8_t Pad38b[0x1c];std::uint8_t CheckState;
    std::uint8_t Pad3a8[0x98];void* Cloak;std::uint8_t Cloaked;
};
static_assert(offsetof(Cloak_Object,Movement)==0xa8);static_assert(offsetof(Cloak_Object,Status)==0xf0);static_assert(offsetof(Cloak_Object,Ability)==0x100);static_assert(offsetof(Cloak_Object,Children)==0x110);static_assert(offsetof(Cloak_Object,State)==0x210);static_assert(offsetof(Cloak_Object,Type)==0x298);static_assert(offsetof(Cloak_Object,Model)==0x2a0);static_assert(offsetof(Cloak_Object,Linked)==0x2b0);static_assert(offsetof(Cloak_Object,Behavior1)==0x333);static_assert(offsetof(Cloak_Object,Behavior16)==0x348);static_assert(offsetof(Cloak_Object,Behavior46)==0x378);static_assert(offsetof(Cloak_Object,Behavior83)==0x383);static_assert(offsetof(Cloak_Object,Behavior8a)==0x38a);static_assert(offsetof(Cloak_Object,CheckState)==0x3a7);static_assert(offsetof(Cloak_Object,Cloak)==0x440);static_assert(offsetof(Cloak_Object,Cloaked)==0x448);
}
namespace leaf {
bool Set_Children_Cloaked_YL(void* self,std::uint8_t enabled) {
    auto* o=static_cast<Cloak_Object*>(self);
    const bool global=engine::ability::Flag2a(engine::ability::Table_As<void>(),7);
    if(!global && o->Behavior16!=0xff) {
        void* component=Query_Component_YL(self,0x16);
        std::int32_t i=0;
        auto count=[&](){return collision::Interface_Member_Count(component);};
        if(count()<1) return false;
        for(;;) {
            void* child=collision::Interface_Member_At(component,i);
            if(child && Has_Unit_Ability_VO(child,7)) break;
            ++i;if(i>=count()) return false;
        }
    } else if(!o->Cloak) return false;
    bool blocked=false;
    if(o->Status && ::leaf::Ratio_104_Below_Limit_Entry(o->Status)) blocked=true;
    else if(o->Status && ::leaf::Ratio_110_At_Most_Limit_Entry(o->Status) && engine::ability::Flag2c(engine::ability::Table_As<void>(),7)) blocked=true;
    if(!blocked && o->CheckState) {
        Cloak_State* state=nullptr;
        if(o->Behavior83!=0xff) state=o->State;
        else if(o->Linked && o->Linked->Behavior83!=0xff) state=o->Linked->State;
        if(!state || !state->Active) blocked=true;
    }
    if(!blocked && o->Ability && o->Ability->Blocked) blocked=true;
    if(!blocked && o->Behavior8a!=0xff) blocked=true;
    if(!blocked && o->Behavior46!=0xff) {
        void* recharge=Query_Component_YL(self,0x46);
        if(recharge && !leaf_h::Slot_Value_Nonpositive(static_cast<leaf_h::SlotOwner*>(recharge),7) && leaf_h::Slot_Flag_Clear_Or_Value_Ordered(static_cast<leaf_h::SlotOwner*>(recharge),7)) blocked=true;
    }
    if(!blocked && o->Behavior16!=0xff) {
        void* component=Query_Component_YL(self,0x16);
        for(std::int32_t i=0;i<collision::Interface_Member_Count(component);++i) {
            void* child=collision::Interface_Member_At(component,i);
            if(child && !Can_Perform_Object_Action_VN(child,7,1,1)) {blocked=true;break;}
        }
    }
    if(!blocked && o->Behavior1!=0xff) {
        void* behavior=Query_Component_YL(self,1);
        // Signature from call site 0x1403a3727: rcx behavior, AL predicate; RDX table scratch.
        if(behavior) {using Fn=bool(*)(void*);blocked=(*static_cast<Fn**>(behavior))[0x2b0/8](behavior);}
    }
    if(blocked && enabled) return false;
    if(o->Behavior16!=0xff && o->Children) {
        auto* children=o->Children;
        if(o->Behavior46!=0xff) {
            void* recharge=Query_Component_YL(self,0x46);
            if(recharge) {if(enabled) reimpl::original<void(*)(void*,std::int32_t)>(0x14042fde0)(recharge,7);else Refresh_Recharge_Preserving_Fraction_VX(recharge,7);}
        }
        const auto count=children->Count;
        for(std::int64_t i=0;i<count;++i) if(i<children->Count) {
            auto* child=static_cast<Cloak_Object*>(children->Data[i]);
            if(!child || !child->Cloak) continue;
            child->Cloaked=enabled;
            auto group=child->Model?statics::Field_If_Attached_Or_Minus_One<0xc4>(static_cast<const std::uint8_t*>(child->Model)):-1;
            if(Animation_In_Set_YL(group)) {
                auto* type=child->Type;
                group=static_cast<std::int32_t>(Get_Dominant_Relation_WC(child));
                Change_Object_Animation_YF(child,group,0,type->Mode,(0x1.99999ap-2f),::engine::constants::Scalar_One,0,0,0,0);
            }
        }
        auto* movement=o->Movement;
        if(movement->State) {Reset_State_If_Last_Item_Unready(movement->State);movement=o->Movement;}
        if(movement) movement->Flag=0;
    }
    return true;
}
REIMPL_REPLACE(0x1403a3500,leaf::Set_Children_Cloaked_YL);
}

namespace {
struct Reaction_Type {std::uint8_t Pad[0x20e0];float Radius,Strength,Duration,Recovery,ListedRecovery,NormalRecovery;};
static_assert(offsetof(Reaction_Type,Radius)==0x20e0);static_assert(offsetof(Reaction_Type,Strength)==0x20e4);static_assert(offsetof(Reaction_Type,Duration)==0x20e8);static_assert(offsetof(Reaction_Type,Recovery)==0x20ec);static_assert(offsetof(Reaction_Type,ListedRecovery)==0x20f0);static_assert(offsetof(Reaction_Type,NormalRecovery)==0x20f4);
struct Reaction_Data {std::uint8_t Pad[0x50];leaf_h::IntSpan Timer;float Amount;std::int32_t Previous;};
static_assert(offsetof(Reaction_Data,Timer)==0x50);static_assert(offsetof(Reaction_Data,Amount)==0x58);static_assert(offsetof(Reaction_Data,Previous)==0x5c);
struct Reaction_Object {std::uint8_t Pad[0x28];std::uint8_t Link[0x50];float Position[3];std::uint8_t Pad84[8];float Angle;std::uint8_t Pad90[0x48];Reaction_Data* Reaction;std::uint8_t Pade0[0x1b8];Reaction_Type* Type;std::uint8_t Pad2a0[0x99];std::uint8_t Behavior;};
static_assert(offsetof(Reaction_Object,Link)==0x28);static_assert(offsetof(Reaction_Object,Position)==0x78);static_assert(offsetof(Reaction_Object,Angle)==0x8c);static_assert(offsetof(Reaction_Object,Reaction)==0xd8);static_assert(offsetof(Reaction_Object,Type)==0x298);static_assert(offsetof(Reaction_Object,Behavior)==0x339);
struct Reaction_Component {std::uint8_t Pad[0x28];Reaction_Object* Object;};static_assert(offsetof(Reaction_Component,Object)==0x28);
struct Spatial_Node {void* Unknown;void* Object_Link;std::uint8_t Pad10[8];Spatial_Node* Next;};
static_assert(offsetof(Spatial_Node,Object_Link)==8);static_assert(offsetof(Spatial_Node,Next)==0x18);
struct Spatial_Query {std::uint8_t Pad[8];Spatial_Node* First;};static_assert(offsetof(Spatial_Query,First)==8);
struct Reaction_Box {float Position[3],Extent[3];};static_assert(sizeof(Reaction_Box)==0x18);
}
namespace leaf {
void Apply_Nearby_Reaction_Animations_YL(void* self) {
    auto* source=static_cast<Reaction_Object*>(self);if(!source) return;
    auto* mode=*engine::modes::Manager_Field<Mode_Manager*,0x38>();
    auto* query=reinterpret_cast<Spatial_Query*>(::tiny::Get_Qword_Field<0xd8>(mode->Objects));
    Reaction_Box box;
    std::memcpy(box.Position,source->Position,sizeof(box.Position));
    const float radius=source->Type->Radius;
    box.Extent[0]=radius;box.Extent[1]=radius;box.Extent[2]=radius;
    const float squared=radius*radius;
    Query_Spatial_Bounds_VW(query,&box);
    for(auto* node=query->First;node;node=node->Next) {
        auto* candidate=node->Object_Link?reinterpret_cast<Reaction_Object*>(static_cast<std::uint8_t*>(node->Object_Link)-offsetof(Reaction_Object,Link)):nullptr;
        if(!candidate || candidate->Behavior==0xff) continue;
        auto* component=static_cast<Reaction_Component*>(Query_Component_YL(candidate,7));
        const float dy=candidate->Position[1]-source->Position[1];
        const float dx=candidate->Position[0]-source->Position[0];
        float strength=(1.0f-((dx*dx+dy*dy)*0.5f)/squared)*source->Type->Strength;
        if(0.25f>strength) strength=0.25f;else if(1.0f<strength) strength=1.0f;
        float delta[3]={candidate->Position[0]-source->Position[0],candidate->Position[1]-source->Position[1],candidate->Position[2]-source->Position[2]};
        auto* object=component->Object;
        auto* data=object->Reaction;
        if(!data || !leaf_h::Span_Sum_Within_Global_Limit(&data->Timer) || data->Amount!=0.0f || Byte_D1_Of_Ptr_298_Or_Zero(object)) continue;
        auto group=Current_Animation_YL(object);
        if(!Animation_Is_Listed_YL(&group) && !Animation_In_Set_YL(group)) continue;
        const bool listed=Animation_Is_Listed_YL(&group) || group==6;
        std::int32_t reaction=listed?0x56:0x52;
        float zero[3]={0,0,0},direction[3];Direction_To_Euler_BV(direction,zero,delta);
        const float angle=::Wrap_Degrees_180(direction[2]-object->Angle);
        const float absolute=std::fabs(angle);
        if(!(45.0f>absolute)) {
            if(absolute>135.0f) --reaction;
            else reaction=listed?(angle>0.0f?0x54:0x53):(angle>0.0f?0x50:0x4f);
        }
        if(Object_Animation_Frame_Count_ML(object,reaction) && Change_Object_Animation_YF(object,reaction,0xffff,1,object->Type->Duration,1.0f,0,0,0,0)) {data->Amount=strength;data->Previous=group;}
    }
}
REIMPL_REPLACE(0x14062e040,leaf::Apply_Nearby_Reaction_Animations_YL);
}

namespace {
struct Build_List {std::uint8_t Pad[0x120];void** First;void** Last;};
static_assert(offsetof(Build_List,First)==0x120);static_assert(offsetof(Build_List,Last)==0x128);
struct Build_Location {std::uint8_t Pad[0x38];Build_List* List;};static_assert(offsetof(Build_Location,List)==0x38);
struct Build_Parent_Object {std::uint8_t Pad[0x34];std::int32_t State;std::uint8_t Pad38[0x18];Build_Location* Location;};
static_assert(offsetof(Build_Parent_Object,State)==0x34);static_assert(offsetof(Build_Parent_Object,Location)==0x50);
struct Build_Parent {std::uint8_t Pad[0x28];Build_Parent_Object* Object;};static_assert(offsetof(Build_Parent,Object)==0x28);
struct Build_Flags {std::uint8_t Pad[0xa8];std::uint8_t Blocked;std::uint8_t Pada9[0x27];std::uint8_t Deferred;};
static_assert(offsetof(Build_Flags,Blocked)==0xa8);static_assert(offsetof(Build_Flags,Deferred)==0xd0);
struct Build_Context {std::uint8_t Pad[0x58];void* Queue;std::uint8_t Pad60[8];void* Budget;};
static_assert(offsetof(Build_Context,Queue)==0x58);static_assert(offsetof(Build_Context,Budget)==0x68);
struct Build_Frame {std::uint8_t Pad[0x60];Build_Flags* Flags;std::uint8_t Pad68[0x20];Build_Context* Context;};
static_assert(offsetof(Build_Frame,Flags)==0x60);static_assert(offsetof(Build_Frame,Context)==0x88);
struct Build_Owner {std::uint8_t Pad[0xf0];Build_Frame* Frame;};static_assert(offsetof(Build_Owner,Frame)==0xf0);
struct Build_Type {std::uint8_t Pad[0x894];std::uint32_t Count;};static_assert(offsetof(Build_Type,Count)==0x894);
struct Build_Task {std::uint8_t Pad[0x10];std::uint8_t Reference[8];};static_assert(offsetof(Build_Task,Reference)==0x10);
struct Build_Plan {
    std::uint8_t Pad[0xc];std::uint32_t State;std::uint8_t Pad10[0x18];std::uint8_t Complete;
    std::uint8_t Pad29[0x17];std::uint8_t Listener[0x38];std::uint32_t Id;std::uint8_t Detached;
    std::uint8_t Pad7d[0xb];Build_Type* Type;std::uint8_t Pad90[8];void* Argument;Build_Owner* Owner;
    std::uint8_t SuppressCharge;std::uint8_t Pada9[0x1f];Build_Task* Task;std::uint8_t Charged;
};
static_assert(offsetof(Build_Plan,State)==0xc);static_assert(offsetof(Build_Plan,Complete)==0x28);static_assert(offsetof(Build_Plan,Listener)==0x40);static_assert(offsetof(Build_Plan,Id)==0x78);static_assert(offsetof(Build_Plan,Detached)==0x7c);static_assert(offsetof(Build_Plan,Type)==0x88);static_assert(offsetof(Build_Plan,Argument)==0x98);static_assert(offsetof(Build_Plan,Owner)==0xa0);static_assert(offsetof(Build_Plan,SuppressCharge)==0xa8);static_assert(offsetof(Build_Plan,Task)==0xc8);static_assert(offsetof(Build_Plan,Charged)==0xd0);
struct Build_Target {std::uint8_t Pad[0x3a0];void* Producer;};static_assert(offsetof(Build_Target,Producer)==0x3a0);
void Charge_Build_Plan_YL(Build_Plan* plan) {
    if(plan->Task && !plan->Charged && !plan->SuppressCharge && static_cast<std::int32_t>(leaf::Get_Type_Cost_VS(plan->Type,nullptr))>0) {
        plan->Charged=1;
        const auto cost=static_cast<std::int32_t>(leaf::Get_Type_Cost_VS(plan->Type,nullptr));
        reimpl::original<void(*)(void*,float)>(0x140691950)(plan->Owner->Frame->Context,static_cast<float>(cost));
    }
}
}
namespace leaf {
void Start_AI_Build_Plan_YL(void* self) {
    auto* s=static_cast<Build_Plan*>(self);
    auto* parent=static_cast<Build_Parent*>(Get_Target_Child_Value_UB(s->Owner->Frame));
    auto* location=parent->Object->Location;
    if(s->Owner->Frame->Flags->Blocked) {Charge_Build_Plan_YL(s);s->Detached=1;s->Complete=1;s->State=0x17;return;}
    parent=static_cast<Build_Parent*>(Get_Target_Child_Value_UB(s->Owner->Frame));
    if(parent->Object->State==0) {
        auto* task=reinterpret_cast<Build_Task*>(new engine::production::Planet_Build_Task);
        auto* current=s->Task;
        if(current!=task) {
            // Signatures from call sites 0x140648a97/0x140648ab1: rcx is
            // the +0x10 reference member; slot 1 release, slot 0 retain.
            using Fn=void(*)(void*);
            if(current) (*reinterpret_cast<Fn**>(&current->Reference))[1](&current->Reference);
            s->Task=task;current=task;
            if(task) {(*reinterpret_cast<Fn**>(&task->Reference))[0](&task->Reference);current=s->Task;}
        }
        reimpl::original<void(*)(void*,void*,void*,void*)>(0x140695720)(current,s->Type,s->Argument,self);
        reimpl::original<void(*)(void*)>(0x14053b7d0)(s->Task);
        auto bit=[&](std::int32_t bit){return leaf_c::Bit_Test_Table(reinterpret_cast<leaf_c::BitTableOwner*>(s->Type),bit,-1);};
        if(bit(0x5c)||bit(0x5b)||bit(0x60)||bit(0x5f)) {
            Charge_Build_Plan_YL(s);s->Detached=1;
            void* queue=s->Owner->Frame->Context->Queue;
            // Signature from call site 0x140648c56: rcx queue; full RAX result.
            using Fn=void*(*)(void*);void* item=(*static_cast<Fn**>(queue))[6](queue);
            reimpl::original<void(*)(void*,void*)>(0x1406956f0)(s->Task,item);
            s->Complete=1;s->State=2;return;
        }
        if(s->Type->Count) {Charge_Build_Plan_YL(s);s->Detached=1;s->Complete=1;s->State=2;return;}
    }
    if(Is_Unblocked_Tactical_Owner_NA(engine::modes::Manager_Field<void,0x0>()) && !s->Owner->Frame->Flags->Deferred) {
        auto* target=reimpl::original<Build_Target*(*)(void*)>(0x1405f7020)(s->Owner->Frame);
        if(target && target->Producer) {
            s->Id=engine::ai::Build_Task_Production_Id();
            auto* list=location->List;
            if(list->Last-list->First!=0) {
                std::uint32_t i=0;
                do {
                    if(Produce_Tactical_Object_YE(target->Producer,s->Type,list->First[i],s->Id)) {
                        Remove_Task_And_Charge_Budget_RN(s->Owner->Frame->Context->Budget,s->Type,nullptr);
                        Attach_Signal_If_Present_QP(statics::Signal_Generator(),target,&s->Listener,0x22);
                        Attach_Signal_If_Present_QP(statics::Signal_Generator(),target,&s->Listener,3);
                        ++engine::ai::Build_Task_Production_Id();return;
                    }
                    ++i;
                } while(static_cast<std::uint64_t>(i)<static_cast<std::uint64_t>(list->Last-list->First));
            }
        }
        s->State=7;
    } else {
        if(s->Owner->Frame->Flags->Deferred && Append_To_Matching_Lists_UA(location->List,self)) s->State=2;
        else {Charge_Build_Plan_YL(s);s->Detached=1;s->State=s->Task?2:7;}
    }
    s->Complete=1;
}
REIMPL_REPLACE(0x140648980,leaf::Start_AI_Build_Plan_YL);
}

#include "game/foundation/random_hash.hpp"
#include "game/behaviors/behavior.hpp"
#include "game/leaf/leaf_jg/leaf_api_jg.hpp"
#include "game/leaf/leaf_oi/leaf_api_oi.hpp"
#include "game/leaf/leaf_ot/leaf_api_ot.hpp"
#include "game/leaf/leaf_be/leaf_api_be.hpp"
namespace {
struct Reaction_Node_YL {Reaction_Node_YL* Next;Reaction_Node_YL* Prev;std::uint32_t Key;std::int32_t Remaining;};
static_assert(offsetof(Reaction_Node_YL,Key)==0x10);static_assert(offsetof(Reaction_Node_YL,Remaining)==0x14);
struct Reaction_Bucket_YL {Reaction_Node_YL* First;Reaction_Node_YL* Last;};
struct Reaction_State_YL {std::uint8_t Pad[8];std::uint32_t Next;std::int32_t Countdown;std::uint64_t Map;Reaction_Node_YL* Head;std::uint64_t Size;Reaction_Bucket_YL* Buckets;void* End;void* Capacity;std::uint64_t Mask;std::uint8_t Pad48[8];leaf_h::IntSpan Timer;float Amount;std::int32_t Previous;};
static_assert(offsetof(Reaction_State_YL,Next)==8);static_assert(offsetof(Reaction_State_YL,Countdown)==0xc);static_assert(offsetof(Reaction_State_YL,Map)==0x10);static_assert(offsetof(Reaction_State_YL,Head)==0x18);static_assert(offsetof(Reaction_State_YL,Size)==0x20);static_assert(offsetof(Reaction_State_YL,Buckets)==0x28);static_assert(offsetof(Reaction_State_YL,Mask)==0x40);static_assert(offsetof(Reaction_State_YL,Timer)==0x50);static_assert(offsetof(Reaction_State_YL,Amount)==0x58);static_assert(offsetof(Reaction_State_YL,Previous)==0x5c);
struct Recovery_Request_YL {std::uint8_t Pad[0xc];std::int32_t Group;std::uint8_t Pad10[0x1c];float Fraction;};static_assert(sizeof(Recovery_Request_YL)==0x30);static_assert(offsetof(Recovery_Request_YL,Group)==0xc);static_assert(offsetof(Recovery_Request_YL,Fraction)==0x2c);
struct Recovery_Owner_YL {std::uint8_t Pad[0x298];Reaction_Type* Type;std::uint8_t Pad2a0[0x10];void* Linked;};static_assert(offsetof(Recovery_Owner_YL,Type)==0x298);static_assert(offsetof(Recovery_Owner_YL,Linked)==0x2b0);
struct Recovery_Type_YL {std::uint8_t Pad[0x85];std::uint8_t Moving;};static_assert(offsetof(Recovery_Type_YL,Moving)==0x85);
}
namespace leaf {
std::uint32_t Update_Reaction_Animation_YL(void* self,void* object,std::uint32_t frame) {
    static_cast<BehaviorClass*>(self)->BehaviorClass::Update(static_cast<GameObjectClass*>(object),static_cast<std::int32_t>(frame));
    auto* owner=static_cast<Reaction_Component*>(self);auto* o=static_cast<Reaction_Object*>(object);
    auto* d=reinterpret_cast<Reaction_State_YL*>(o->Reaction);void* movement=Query_Component_YL(object,1);
    // Signatures from call sites 0x14062e5c1/0x14062e7d9: RCX only,
    // slots 0x110/8 and 0x228/8 return AL predicates.
    using Predicate=bool(*)(void*);
    if(movement && !reinterpret_cast<Recovery_Type_YL*>(o->Type)->Moving && (*static_cast<Predicate**>(movement))[0x110/8](movement)) {Clear_Identity_Map_Node18(&d->Map);d->Amount=0;return 0x650000;}
    if(Byte_D1_Of_Ptr_298_Or_Zero(object) && (GameObjectClass_Is_Locomotor_State24_OI(object)||GameObjectClass_Is_Locomotor_State26_OI(object)||GameObject_Can_Move_OT(object)))return 0x650000;
    bool pending=false;auto active=[](void* p){return gameobject::Model_Flag_108(p);};
    if(d->Previous!=-1) {
        Recovery_Request_YL request;Init_Record30_Default(&request);Copy_Animation_Request_SX(owner->Object,&request);
        if(request.Group==d->Previous) {
            if(request.Fraction>=1.0f || !active(owner->Object)) {
                const bool listed=Animation_Is_Listed_YL(&d->Previous)||d->Previous==6;
                Set_Registry_Value_And_Scaled(&d->Timer,listed?owner->Object->Type->ListedRecovery:owner->Object->Type->NormalRecovery);d->Previous=-1;
            }else pending=true;
        }else {
            pending=true;
            if(d->Amount==0.0f) {if(leaf_h::Span_Sum_Within_Global_Limit(&d->Timer))Change_Object_Animation_YF(owner->Object,d->Previous,0xffff,0,owner->Object->Type->Duration,1.0f,0,3,0,0);}
            else if(request.Fraction>=d->Amount || !active(owner->Object)) {
                reimpl::original<void(*)(void*,float)>(0x1403a8120)(owner->Object,(0x1.a36e2ep-14f));
                Set_Registry_Value_And_Scaled(&d->Timer,owner->Object->Type->Recovery*d->Amount);d->Amount=0;
            }
        }
        Reset_Animation_Request_OS(&request);
    }
    void* behavior=Query_Component_YL(object,9);
    if(!behavior) {void* linked=reinterpret_cast<Recovery_Owner_YL*>(owner->Object)->Linked;if(movement && (*static_cast<Predicate**>(movement))[0x228/8](movement) && linked)behavior=Query_Component_YL(linked,9);}
    auto current=Current_Animation_YL(object);const auto state= ::gameobject::Object_Animation_State(object);
    // Signature from call sites 0x14062e82a/0x14062eb1d: RCX only, AL byte.
    using State=std::uint8_t(*)(void*);auto status=[&](){return (*static_cast<State**>(behavior))[0xe0/8](behavior);};
    auto random=[&](std::int32_t lo,std::int32_t hi){return foundation::random_integer(engine::simulation::Random_State_Field<std::uint32_t>(),lo,hi);};
    auto play=[&](std::int32_t group,std::uint32_t index,float duration){Change_Object_Animation_YF(object,group,index,0,duration,1.0f,0,0,0,0);};
    if(behavior && status()==1) {
        d->Countdown=static_cast<std::int32_t>(static_cast<std::uint32_t>(random(0,*engine::simulation::Synchronizer_Field<std::int32_t,0x20>()))+0x5a);Clear_Identity_Map_Node18(&d->Map);
        if(current!=5 && current!=6 && !Animation_Is_Listed_YL(&current))return 0x650000;
        if(state!=2 || !Object_Animation_Frame_Count_ML(object,6))return 0x650000;
        play(6,0,0);return 0x650000;
    }
    for(auto* node=d->Head->Next;node!=d->Head;node=node->Next) {
        node->Remaining=static_cast<std::int32_t>(static_cast<std::uint32_t>(node->Remaining)-1);if(node->Remaining>0)continue;
        const auto key=(node->Key^0xdeadbeef)&0x7fffffff;auto hash=static_cast<std::int32_t>((key%0x1f31d)*0x41a7-(key/0x1f31d)*0xb14);
        if(hash<0)hash=static_cast<std::int32_t>(static_cast<std::uint32_t>(hash)+0x7fffffff);
        auto& bucket=d->Buckets[static_cast<std::uint64_t>(static_cast<std::int64_t>(hash))&d->Mask];
        if(bucket.Last==node) {if(bucket.First==node)bucket.First=bucket.Last=d->Head;else bucket.Last=node->Prev;}else if(bucket.First==node)bucket.First=node->Next;
        auto* next=node->Next;--d->Size;node->Prev->Next=next;next->Prev=node->Prev;game_stl::Game_Delete(node,0x18);node=next->Prev;
    }
    if(d->Countdown)d->Countdown=static_cast<std::int32_t>(static_cast<std::uint32_t>(d->Countdown)-1);if(pending)return 0x650000;
    auto dominant=Get_Dominant_Relation_WC(owner->Object);bool different=current!=dominant;
    bool category=false;if(different){const bool a=Is_Special_Surface_Type(dominant);const bool b=Is_Special_Surface_Type(current);category=a!=b;}
    if(state!=2 && state!=-1 && !category)return 0x650000;
    if(current!=5 && !Animation_Is_Listed_YL(&current) && current!=6) {
        if(frame>=d->Next) {
            const auto count=leaf::Object_Model_Animation_Count_As<std::uint32_t>(object,Get_Dominant_Relation_WC(owner->Object));
            const auto index=count>=2?static_cast<std::uint32_t>(random(1,static_cast<std::int32_t>(count-1))):0;
            play(dominant,index,different?gameobject::Reaction_Animation_Blend():0);d->Next=frame+static_cast<std::uint32_t>(random(0xd2,0x1c2));
        }else play(dominant,0,different?gameobject::Reaction_Animation_Blend():0);
    }else if(behavior) {
        if(d->Countdown<1 && status()!=1)play(Get_Dominant_Relation_WC(owner->Object),0,gameobject::Reaction_Animation_Blend());
        else play(6,0,foundation::random_range(engine::simulation::Random_State_Field<std::uint32_t>(),0.2f,0.75f));
    }
    return 0x650000;
}
REIMPL_REPLACE(0x14062e570,leaf::Update_Reaction_Animation_YL);
}

#include "game/leaf/leaf_kj/leaf_api_kj.hpp"
namespace {
struct Merge_Transform_YL {float Row[3][4];};static_assert(sizeof(Merge_Transform_YL)==0x30);
struct Merge_Vertex_YL {float X,Y,Z;std::uint32_t Color;float AnchorX,AnchorY;};
static_assert(offsetof(Merge_Vertex_YL,X)==0);static_assert(offsetof(Merge_Vertex_YL,Y)==4);static_assert(offsetof(Merge_Vertex_YL,Z)==8);static_assert(offsetof(Merge_Vertex_YL,Color)==0xc);static_assert(offsetof(Merge_Vertex_YL,AnchorX)==0x10);static_assert(offsetof(Merge_Vertex_YL,AnchorY)==0x14);
}
namespace leaf {
void* Merge_Transformed_Meshes_YL(void* transforms,void* sources,void* height,std::uint8_t flag) {
    auto* matrices=static_cast<game_stl::Vector<Merge_Transform_YL>*>(transforms);
    auto* meshes=static_cast<game_stl::Vector<Mesh*>*>(sources);
    const auto count=static_cast<std::int32_t>(matrices->Last-matrices->First);if(!count)return nullptr;
    if (FAILED(engine::graphics::frames::Before_Mesh_Read())) return nullptr;
    void* memory=game_stl::Game_New(0x110);auto* result=memory?static_cast<Mesh*>(Construct_D3d_Mesh_KJ(memory)):nullptr;
    auto* first=meshes->First[0];result->Vertex_Type=first->Vertex_Type;result->Format=first->Format;result->Stride=first->Stride;result->Merge_Flag=flag;
    for(std::int64_t i=0;i<count;++i){auto* source=meshes->First[i];result->Triangle_Count=static_cast<std::int32_t>(static_cast<std::uint32_t>(result->Triangle_Count)+source->Triangle_Count);result->Vertex_Count=static_cast<std::int32_t>(static_cast<std::uint32_t>(result->Vertex_Count)+source->Vertex_Count);}
    auto index_bytes=static_cast<std::uint32_t>(result->Triangle_Count)*6;
    Report_D3D_Error_YL(Create_Index_Buffer_MG(index_bytes,0,0x65,1,&result->Indices));
    void* storage;Report_D3D_Error_YL(result->Indices->Lock(0,index_bytes,&storage,0));auto* indices=static_cast<std::uint16_t*>(storage);
    const auto vertex_bytes=static_cast<std::uint32_t>(result->Stride)*static_cast<std::uint32_t>(result->Vertex_Count);
    Report_D3D_Error_YL(static_cast<std::int32_t>(Create_Vertex_Buffer_MF(vertex_bytes,0,result->Format,1,&result->Vertices)));
    const auto lock_result=result->Vertices->Lock(0,vertex_bytes,&storage,0);Report_D3D_Error_YL(lock_result);auto* vertices=static_cast<std::uint8_t*>(storage);
    const auto grass=Find_Vertex_Type_Name_OE(model::vertex_format_name_grass());
    std::uint16_t base=0;
    for(std::int64_t i=0;i<count;++i) {
        auto* source=meshes->First[i];void* source_vertices=nullptr;void* source_indices=nullptr;
        // IDirect3DVertexBuffer9/IndexBuffer9 slots 11 Lock and 12 Unlock.
        source->Vertices->Lock(0,0,&source_vertices,0x10);source->Indices->Lock(0,0,&source_indices,0x10);
        const auto index_count=static_cast<std::int32_t>(static_cast<std::uint32_t>(source->Triangle_Count)*3);
        // Native SIMD path is restricted to nonoverlapping ranges; the scalar
        // path preserves its forward traversal when source and target overlap.
        for(std::int64_t j=0;j<index_count;++j)indices[j]=static_cast<std::uint16_t>(static_cast<std::uint16_t*>(source_indices)[j]+base);
        base=static_cast<std::uint16_t>(base+source->Vertex_Count);indices+=index_count;
        const auto n=source->Vertex_Count;
        if(source->Vertex_Type==grass) {
            const float z=matrices->First[i].Row[2][3];
            for(std::int32_t j=0;j<n;++j) {
                const auto offset=static_cast<std::int32_t>(static_cast<std::uint32_t>(j)*source->Stride);
                auto* src=reinterpret_cast<Merge_Vertex_YL*>(static_cast<std::uint8_t*>(source_vertices)+offset);auto* dst=reinterpret_cast<Merge_Vertex_YL*>(vertices+offset);
                const auto& m=matrices->First[i];const float ax=src->AnchorX,ay=src->AnchorY;
                const float x=(ay*m.Row[0][1]+ax*m.Row[0][0])+(z*m.Row[0][2]+m.Row[0][3]);
                const float y=(ay*m.Row[1][1]+ax*m.Row[1][0])+(z*m.Row[1][2]+m.Row[1][3]);
                const float dz=src->Z-z;const float zy=ay*m.Row[2][1];const float zx=ax*m.Row[2][0];
                dst->X=(src->X-ax)+x;dst->Y=(src->Y-ay)+y;dst->Z=((z*m.Row[2][2]+m.Row[2][3])+zx)+(dz+zy);
                if(height) {
                    // Signature from call site 0x140187103, slot 0: RCX,
                    // XMM1=x and XMM2=y, XMM0 float result.
                    using Fn=float(*)(void*,float,float);const float h=(*static_cast<Fn**>(height))[0](height,x,y);dst->Z=(h-z)+dst->Z;
                }
                dst->AnchorX=x;dst->AnchorY=y;dst->Color=src->Color;
            }
        }else {
            const auto bytes=static_cast<std::int32_t>(static_cast<std::uint32_t>(n)*source->Stride);std::memmove(vertices,source_vertices,static_cast<std::size_t>(static_cast<std::int64_t>(bytes)));
            const auto& m=matrices->First[i];
            for(std::int32_t j=0;j<n;++j) {
                const auto offset=static_cast<std::int32_t>(static_cast<std::uint32_t>(j)*source->Stride);
                auto* src=reinterpret_cast<Merge_Vertex_YL*>(static_cast<std::uint8_t*>(source_vertices)+offset);auto* dst=reinterpret_cast<Merge_Vertex_YL*>(vertices+offset);
                dst->X=(src->Y*m.Row[0][1]+src->X*m.Row[0][0])+(m.Row[0][2]*src->Z+m.Row[0][3]);
                dst->Y=(m.Row[1][1]*src->Y+src->X*m.Row[1][0])+(m.Row[1][2]*src->Z+m.Row[1][3]);
                dst->Z=(src->X*m.Row[2][0]+m.Row[2][1]*src->Y)+(m.Row[2][2]*src->Z+m.Row[2][3]);
            }
        }
        vertices+=static_cast<std::int32_t>(static_cast<std::uint32_t>(n)*result->Stride);source->Vertices->Unlock();source->Indices->Unlock();
    }
    result->Indices->Unlock();Report_D3D_Error_YL(lock_result);Report_D3D_Error_YL(result->Vertices->Unlock());Read_Mesh_Buffers_UC(result);result->Merged_Count=count;return result;
}
REIMPL_REPLACE(0x140186c70,leaf::Merge_Transformed_Meshes_YL);
}

#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
namespace leaf {
void Build_Terrain_Layer_Batch_YL(void* output,void* terrain,std::int32_t tile_x,std::int32_t tile_y,std::int32_t layer) {
    engine::graphics::Build_Terrain_Layer(output,terrain,tile_x,tile_y,layer);
}
}
