#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/leaf/leaf_g/timeout_predicate.hpp"
#include "game/statics/static_templates.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/players/index_lookup.hpp"
#include "game/factions/database_runtime.hpp"
#include "game/render/galactic_camera.hpp"
#include "game/config/game_constants.hpp"
#include "game/modes/manager.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/story/tutorial_state.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/localization/database.hpp"
// Campaign selection and tooltip routines. Original names unknown.
#include "game/players/registry_access.hpp"
#include "game/modes/mode_vectors.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_aao/leaf_api_aao.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_aal/leaf_api_aal.hpp"
#include "game/leaf/leaf_cl/leaf_api_cl.hpp"
#include "game/leaf/leaf_cf/leaf_api_cf.hpp"
#include "game/leaf/leaf_co/leaf_api_co.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_jj/leaf_api_jj.hpp"
#include "game/leaf/leaf_mg/leaf_api_mg.hpp"
#include "game/leaf/leaf_oz/leaf_api_oz.hpp"
#include "game/leaf/leaf_rb/leaf_api_rb.hpp"
#include "game/leaf/leaf_ro/leaf_api_ro.hpp"
#include "game/leaf/leaf_rs/leaf_api_rs.hpp"
#include "game/leaf/leaf_te/leaf_api_te.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_uc/leaf_api_uc.hpp"
#include "game/leaf/leaf_wi/leaf_api_wi.hpp"
#include "game/leaf/leaf_wp/leaf_api_wp.hpp"
#include "game/leaf/leaf_xl/leaf_api_xl.hpp"
#include "game/leaf/leaf_xt/leaf_api_xt.hpp"
#include "game/leaf/leaf_ye/leaf_api_ye.hpp"
#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_pr/leaf_api_pr.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_rn/leaf_api_rn.hpp"
#include "game/leaf/leaf_uq/leaf_api_uq.hpp"
#include "game/leaf/leaf_zd/leaf_api_zd.hpp"
#include "game/leaf/leaf_zg/leaf_api_zg.hpp"
#include "game/leaf/leaf_yy/leaf_api_yy.hpp"
#include "game/leaf/leaf_yw/leaf_api_yw.hpp"
#include "game/leaf/leaf_ql/leaf_api_ql.hpp"
#include "game/leaf/leaf_ze/leaf_api_ze.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_zs/leaf_api_zs.hpp"
#include "game/leaf/leaf_ur/leaf_api_ur.hpp"
#include "game/leaf/leaf_zx/leaf_api_zx.hpp"
#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include <windows.h>
#include <intrin.h>
#include <cstddef>
#include <cstring>
#include <cwchar>

namespace {
using S = game_stl::String;
using W = game_stl::WString;
// Fields evidenced by 1402e2910, 1403de570 and 1403e4660.
struct Type_AAO {
    std::uint8_t Pad0[0xf8]; S Name; std::uint8_t Pad118[0x28]; W DisplayName;
    std::uint8_t Pad160[0x1770]; S Label; std::uint8_t Pad18f0[0x830]; std::int32_t Amount;
};
static_assert(offsetof(Type_AAO, Name)==0xf8);
static_assert(offsetof(Type_AAO, DisplayName)==0x140);
static_assert(offsetof(Type_AAO, Label)==0x18d0);
static_assert(offsetof(Type_AAO, Amount)==0x2120);
struct Planet_Data_AAO {
    std::uint8_t Pad0[0x2c8]; std::uint8_t Destroyed; std::uint8_t Selectable;
    std::uint8_t Pad2ca[0x2a]; std::int32_t Corruption;
};
static_assert(offsetof(Planet_Data_AAO, Destroyed)==0x2c8);
static_assert(offsetof(Planet_Data_AAO, Selectable)==0x2c9);
static_assert(offsetof(Planet_Data_AAO, Corruption)==0x2f4);
struct Object_AAO {
    void** Vtable; std::uint8_t Pad8[0x70]; float Position[3]; std::uint8_t Pad84[0x34];
    Planet_Data_AAO* Planet; std::uint8_t Padc0[0x1d8]; Type_AAO* Type;
    std::uint8_t Pad2a0[0x95]; std::uint8_t Category; std::uint8_t FleetCategory;
};
static_assert(offsetof(Object_AAO, Position)==0x78);
static_assert(offsetof(Object_AAO, Planet)==0xb8);
static_assert(offsetof(Object_AAO, Type)==0x298);
static_assert(offsetof(Object_AAO, Category)==0x335);
static_assert(offsetof(Object_AAO, FleetCategory)==0x336);
struct Planet_Record_AAO { Object_AAO* Object; std::uint8_t Pad8[0x180]; };
static_assert(sizeof(Planet_Record_AAO)==0x188);
struct Component_AAO { std::uint8_t Pad0[0xa8]; std::uint32_t Id; };
static_assert(offsetof(Component_AAO,Id)==0xa8);
struct Mode_AAO { std::uint8_t Pad0[0x44]; std::int32_t Kind; };
static_assert(offsetof(Mode_AAO,Kind)==0x44);
struct Faction_AAO { std::uint8_t Pad0[0x10b]; std::uint8_t NoCorruption; };
static_assert(offsetof(Faction_AAO,NoCorruption)==0x10b);
struct Player_AAO { std::uint8_t Pad0[0x68]; Faction_AAO* Faction; };
static_assert(offsetof(Player_AAO,Faction)==0x68);
struct Owner_AAO { std::uint8_t Pad0[4]; std::int32_t Id; };
static_assert(offsetof(Owner_AAO,Id)==4);
struct UI_AAO {
    std::uint8_t Pad0[0x560]; std::uint8_t TextOutput[0x10]; std::int32_t Busy;
    std::uint8_t Pad574[0x1c]; void* Tooltip; std::int32_t Delay; std::int32_t ResetDelay;
    std::uint8_t TooltipActive; std::uint8_t Dirty; std::uint8_t LayoutDirty;
    std::uint8_t Pad5a3[0x21]; std::uint8_t ClearPending; std::uint8_t Pending;
    std::uint8_t Pad5c6[6]; float Timeout; std::uint8_t AlternatePending;
    std::uint8_t Pad5d1[0x80f]; Planet_Record_AAO* Records; std::int32_t RecordCount;
    std::uint8_t Padec[4]; Planet_Record_AAO* SelectedRecord; std::int32_t SelectedIndex;
    std::uint8_t PadDFC[0x18c]; Object_AAO* DelayedPlanet; std::int32_t DelayedState;
    std::uint8_t PadF94[0x14]; void* Model;
    std::uint8_t PadFB0[0x160]; std::uint8_t SelectionStorage[0x18]; std::uint8_t SelectionDirty;
    std::uint8_t Pad1129[0xf07]; Object_AAO* Hovered;
    std::uint8_t Pad2038[0xe4]; std::int32_t State;
    std::uint8_t Pad2120[0x30]; Object_AAO* Selected;
    std::uint8_t Pad2158[0x48]; Component_AAO* Component; std::uint8_t CallbackPending;
    std::uint8_t Pad21a9[0x4f7]; std::int32_t SuppressCount; std::uint8_t Enabled;
    std::uint8_t Pad26a5[0xa3]; S CorruptFaction;
    std::uint8_t Pad2768[0x68]; void (*Callback)();
    std::uint8_t Pad27d8[0x108]; void* BusyA; std::uint8_t Pad28e8[0x20]; void* BusyB;
    std::uint8_t Pad2910[0x20]; void* BusyC; std::uint8_t Pad2938[0xfb]; std::uint8_t GroundBusy; std::uint8_t SpaceBusy;
};
#define CHECK_AAO(field, offset) static_assert(offsetof(UI_AAO,field)==offset)
CHECK_AAO(TextOutput,0x560); CHECK_AAO(Busy,0x570); CHECK_AAO(Tooltip,0x590);
CHECK_AAO(Delay,0x598); CHECK_AAO(ResetDelay,0x59c); CHECK_AAO(TooltipActive,0x5a0);
CHECK_AAO(Dirty,0x5a1); CHECK_AAO(LayoutDirty,0x5a2); CHECK_AAO(ClearPending,0x5c4);
CHECK_AAO(Pending,0x5c5); CHECK_AAO(Timeout,0x5cc); CHECK_AAO(AlternatePending,0x5d0);
CHECK_AAO(Records,0xde0); CHECK_AAO(RecordCount,0xde8); CHECK_AAO(SelectedRecord,0xdf0);
CHECK_AAO(SelectedIndex,0xdf8); CHECK_AAO(DelayedPlanet,0xf88); CHECK_AAO(DelayedState,0xf90);
CHECK_AAO(Model,0xfa8); CHECK_AAO(SelectionStorage,0x1110); CHECK_AAO(SelectionDirty,0x1128);
CHECK_AAO(Hovered,0x2030); CHECK_AAO(State,0x211c); CHECK_AAO(Selected,0x2150);
CHECK_AAO(Component,0x21a0); CHECK_AAO(CallbackPending,0x21a8); CHECK_AAO(SuppressCount,0x26a0);
CHECK_AAO(Enabled,0x26a4); CHECK_AAO(CorruptFaction,0x2748); CHECK_AAO(Callback,0x27d0);
CHECK_AAO(BusyA,0x28e0); CHECK_AAO(BusyB,0x2908); CHECK_AAO(BusyC,0x2930);
CHECK_AAO(GroundBusy,0x2a33); CHECK_AAO(SpaceBusy,0x2a34);
#undef CHECK_AAO
Mode_AAO* Mode_AAO_Current() { return engine::graphics::Galactic_Camera<Mode_AAO>(); }
void* Widget_AAO(std::int32_t id) { return engine::ui::Named_Binding(id); }
const char* Icon_AAO(void* widget,std::uint32_t index) { return statics::String_Element_Or_Null<0x90>(reinterpret_cast<const std::uint8_t*>(widget), index); }

void Assign_Wide_AAO(W* out,const W* from) {
    if(out!=from) reimpl::original<W*(*)(W*,const wchar_t*,std::uint64_t)>(0x1400228a0)(out,from->c_str(),from->Size);
}
S Small_String_AAO(const char* text) {
    S result; game_stl::Construct_Empty(&result); result.Size=std::strlen(text);
    std::memcpy(result.Buffer,text,result.Size+1); return result;
}
}

namespace leaf {
void Populate_Object_Tooltip_AAO(void* self,void* object,std::uint8_t alternate) {
    auto* ui=static_cast<UI_AAO*>(self); auto* obj=static_cast<Object_AAO*>(object);
    if(ui->Delay>0 && !alternate) return;
    if(obj && leaf::Timeout_Check_Field_2BC_Entry(obj)) {
        const auto player=Current_Pointer_Field_4C(::players::Primary_Field<void>());
        if(Relate_Related_Owner_Pair_Entry(obj,static_cast<std::uintptr_t>(player),0)) return;
    }
    if(!obj || (ui->State==1 ? !ui->Enabled : (static_cast<std::uint32_t>(ui->State)-2<=1 && ui->SuppressCount>0))) {
        ui->TooltipActive=0;
        if(ui->Tooltip) {
            if(ui->Busy) { ui->Delay=ui->ResetDelay; ui->ClearPending=0; ui->Pending=1; return; }
            ui->Timeout=*engine::config::Game_Constants_Field<float,0x13b8>();
        } else if(ui->State!=1) return;
        Clear_UI_Entries_BW(self); ui->Tooltip=nullptr; return;
    }
    const auto player=Current_Pointer_Field_4C(::players::Primary_Field<void>());
    if(Check_Mode_Grid_Points_PC(*engine::modes::Manager_Field<void*,0x38>(),player,obj,0)) {
        Change_UI_Selection_CO(self,nullptr); return;
    }
    auto* type=static_cast<Type_AAO*>(GameObject_Get_Effective_Type_OV(obj));
    if(!alternate) {
        if(Pick_Campaign_Star_Base_AAL(self) || !Change_UI_Selection_CO(self,type)) return;
    } else Destroy_Owned_Text_Buttons_WI(self);
    W title; Copy_Construct_WString(&title,&type->DisplayName);
    bool finish=true;
    if(obj->Category==0xff) {
        if(obj->FleetCategory!=0xff) {
            if(Create_Fleet_Detail_ZS(self,obj)) Post_Generic_Story_Trigger_UR(
                static_cast<std::uint8_t*>(*engine::modes::Manager_Field<void*,0x38>())+0xa0,"fleet_tooltip");
            else finish=false;
        } else Populate_Type_Tooltip_ZX(self,type,0,obj);
    } else if((Mode_AAO_Current()->Kind!=3 || alternate) && obj->Planet->Selectable) {
        auto* owner=static_cast<Owner_AAO*>(Get_Cached_Owner_Value_KR(obj));
        auto* playerObject=::players::Native_Index_Lookup<Player_AAO*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),owner->Id);
        Faction_AAO* faction=playerObject->Faction;
        Planet_Data_AAO* planet=obj->Planet;
        const auto destroyed=planet->Destroyed;
        const auto alignment=Select_Object_Faction_PR(self,obj);
        const char* icon=Icon_AAO(Widget_AAO(0x1f2),static_cast<std::uint32_t>(alignment));
        float color[4]; Float4_Set_One(color);
        if(Is_Visible_To_Player_RN(obj,-1)==1) std::memcpy(color,Select_Field_By_Current(faction,0),sizeof color);
        else {
            S neutral=Small_String_AAO("Neutral");
            void* neutralFaction=Find_Named_Element_Entry((&engine::factions::Primary()),&neutral);
            std::memcpy(color,Select_Field_By_Current(neutralFaction,0),sizeof color); game_stl::Tidy(&neutral);
        }
        // Signature from call site 1402e2c3e: RCX object, EDX=3; result RAX.
        void* behavior=reinterpret_cast<void*(*)(void*,std::uint32_t)>(obj->Vtable[2])(obj,3);
        const float income=reimpl::original<float(*)(void*,void*)>(0x1403f9610)(behavior,obj);
        const auto credits=Round_Float_To_Int(income);
        struct Labels_AAO { void* Vtable; S* Items; std::uint32_t Count; std::uint32_t Capacity; } labels;
        static_assert(offsetof(Labels_AAO,Items)==8); static_assert(offsetof(Labels_AAO,Count)==0x10);
        static_assert(offsetof(Labels_AAO,Capacity)==0x14);
        engine::modes::Install_Vector_Table(&labels,engine::modes::Vector_Kind::Strings); labels.Items=nullptr; labels.Count=0; labels.Capacity=0;
        S* items=nullptr;
        std::uint32_t savedCapacity=0;
        if(!destroyed) {
            S label; leaf::Copy_String_Construct(&label,&type->Label);
            auto* allocation=static_cast<std::uint64_t*>(reimpl::call<void*>(0x140769c9c,std::uint64_t{0x148}));
            if(allocation) {
                *allocation=10; items=reinterpret_cast<S*>(allocation+1);
                for(std::uint32_t i=0;i<10;++i) { items[i].Pointer=nullptr; items[i].Size=0; items[i].Capacity=15; }
            }
            labels.Items=items; labels.Count=1; labels.Capacity=10; savedCapacity=10;
            if(items!=&label) leaf::Assign_String_TA(items,label.c_str(),label.Size);
            game_stl::Tidy(&label);
        }
        float corruptionColor[4]; Float4_Set_One(corruptionColor);
        W body; body.Pointer=nullptr; body.Size=0; body.Capacity=7;
        bool corrupt=false;
        if(planet->Corruption!=-1 && !faction->NoCorruption) {
            void* corruptFaction=Find_Named_Element_Entry((&engine::factions::Primary()),&ui->CorruptFaction);
            if(corruptFaction) std::memcpy(corruptionColor,Select_Field_By_Current(corruptFaction,1),sizeof corruptionColor);
            const auto id=Int32_2F4_Of_Sub_B8_Or_Minus1(obj);
            if(id!=-1) {
                void* name=statics::Element_Or_Null<0x12020,0x12018,32>(engine::config::Game_Constants_Field<void,0x0>(),id);
                if(name) Assign_Wide_AAO(&body,static_cast<W*>(Find_Localized_Name_UQ(localization::Master_As<void>(),name,1)));
            } else Assign_Wide_AAO(&body,static_cast<W*>(leaf::Find_Localized_Text_UP(localization::Master_As<void>(),"TEXT_ENCYCLOPEDIA_PLANET_CORRUPTED")));
            corrupt=true;
        }
        const float scale=(1.0f);
        Populate_Detail_Panel_ZD(self,type->Amount,icon,&title,&body,credits,nullptr,&labels,scale,scale,alternate,corrupt?corruptionColor:nullptr);
        if(!destroyed) Create_Localized_Type_Labels_ZG(self,type,alternate);
        else {
            auto* localized=static_cast<W*>(leaf::Find_Localized_Text_UP(localization::Master_As<void>(),"TEXT_ENCYCLOPEDIA_PLANET_DESTROYED"));
            W text; Copy_Construct_WString(&text,localized);
            Create_Wrapped_Text_YY(self,Widget_AAO(0x1e7),&text,&ui->TextOutput,nullptr,1,0,0,0,0);
            game_stl::Tidy(&text);
        }
        void* divider=Widget_AAO(0x1e5);
        float half=*static_cast<float*>(statics::Field_Subobject_Or_Null<0x80, 0x2e0>(divider)) / (0x1p+1f);
        float position=half-*static_cast<float*>(statics::Field_Subobject_Or_Null<0x80, 0x2f8>(divider));
        Create_Panel_Component_YW(self,0x1ea,"e_line2.tga",_mm_cvttss_si32(_mm_set_ss(position)),1,scale,alternate,1);
        std::int32_t active=0;
        if(Can_Produce_Space_QL(obj,-1)) active=reimpl::original<std::int32_t(*)(void*,void*)>(0x1403f8b30)(behavior,obj);
        auto count=reimpl::original<std::int32_t(*)(void*,void*)>(0x140372780)(type,obj);
        Create_Command_Icon_Row_ZE(self,0,active,count,1,alternate,0,"i_bar_icons_space.tga",color);
        active=0;
        if(Can_Produce_Ground_QL(obj,-1)) active=reimpl::original<std::int32_t(*)(void*,void*)>(0x1403f8af0)(behavior,obj);
        count=reimpl::original<std::int32_t(*)(void*,void*)>(0x140372740)(type,obj);
        Create_Command_Icon_Row_ZE(self,0,active,count,1,alternate,0,"i_bar_icons_land.tga",color);
        game_stl::Tidy(&body);
        if(items) {
            if(savedCapacity&0x80000000) {
                const auto heap=(*reimpl::at<HANDLE(*)()>(reimpl::Import::KERNEL32_GetProcessHeap))();
                (*reimpl::at<BOOL(*)(HANDLE,DWORD,LPVOID)>(reimpl::Import::KERNEL32_HeapFree))(heap,0,items);
            } else Delete_Strings_KO(items,3);
        }

    } else finish=false;
    if(finish) { ui->Dirty=1; ui->LayoutDirty=1; if(!alternate) ui->AlternatePending=0; Layout_Panel_Rows_YW(self,alternate); }
    game_stl::Tidy(&title);
}
REIMPL_REPLACE(0x1402e2910,leaf::Populate_Object_Tooltip_AAO);
}

namespace leaf {
bool Select_Campaign_Planet_AAO(void* self,void* object,std::uint8_t delayed) {
    auto* ui=static_cast<UI_AAO*>(self); auto* obj=static_cast<Object_AAO*>(object);
    if(ui->State!=1 || ui->BusyA || ui->BusyC || ui->BusyB) return false;
    if(obj) reimpl::original<void(*)(void*,void*)>(0x14032f150)(static_cast<std::uint8_t*>(*engine::modes::Manager_Field<void*,0x38>())+0xa0,obj);
    if(obj==ui->Selected) return true;
    if(obj) {
        if(delayed && Mode_AAO_Current()->Kind!=3) {
            leaf::Debug_Printf_RZ("\n@@@ Initiating a delayed selection of planet %s\n",obj->Type->Name.c_str());
            ui->DelayedPlanet=obj; ui->DelayedState=2;
            float position[3]; std::memcpy(position,obj->Position,sizeof position);
            Set_Mode_Camera_Position_RB(engine::tutorial::Field<void>(0x0),position); return true;
        }
        if(obj->Planet && !obj->Planet->Selectable) return false;
    }
    ui->Selected=obj; ui->SelectedRecord=nullptr; ui->SelectionDirty=1;
    ::foundation::free_dynamic_vector_storage(&ui->SelectionStorage);
    if(!ui->Selected) Remove_Pending_Selection_OZ(self);
    else {
        W name; Copy_Construct_WString(&name,&ui->Selected->Type->DisplayName);
        wchar_t upper[128]; const wchar_t* source=name.c_str(); wchar_t* dest=upper;
        do { *dest=*source; ++dest; } while(*source++);
        reimpl::original<wchar_t*(*)(wchar_t*)>(0x140781c2c)(upper);
        W text; text.Pointer=nullptr; text.Size=0; text.Capacity=7;
        reimpl::original<W*(*)(W*,const wchar_t*,std::uint64_t)>(0x1400228a0)(&text,upper,std::wcslen(upper));
        Set_Component_Text_And_Tidy_MG(3,&text);
        // Tail-forward helper: all integer positions preserved, rule 9; R8/R9 are volatile leftovers here.
        reimpl::original<std::uintptr_t(*)(std::int32_t,std::uintptr_t,std::uintptr_t,std::uintptr_t)>(0x140347b20)(3,0,0,0);
        text.Pointer=nullptr; text.Size=0; text.Capacity=7;
        reimpl::original<W*(*)(W*,const wchar_t*,std::uint64_t)>(0x1400228a0)(&text,upper,std::wcslen(upper));
        Set_Component_Text_And_Tidy_MG(699,&text);
        Update_Selection_Marker_RS(self,ui->Selected->Position);
        S sound; sound.Pointer=static_cast<char*>(reimpl::call<void*>(0x140769c58,std::uint64_t{32}));
        sound.Size=21; sound.Capacity=31;
        std::memcpy(sound.Pointer,"Planet_Dialog_Appears\000",22);
        Play_Named_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),&sound,0.0f,0,0); game_stl::Tidy(&sound);
        for(std::int32_t i=0;i<ui->RecordCount;++i) {
            if(ui->Records[i].Object==ui->Selected) { ui->SelectedIndex=i; ui->SelectedRecord=&ui->Records[i]; break; }
        }
        if(((static_cast<std::uint32_t>(Mode_AAO_Current()->Kind)-1)&0xfffffffd)==0) Set_Focused_Model_CL(Mode_AAO_Current(),ui->Selected);
        game_stl::Tidy(&name);
    }
    reimpl::original<void(*)(void*)>(0x1403e8a80)(self);
    Refresh_Production_Buttons_WP(self); return true;
}
REIMPL_REPLACE(0x1403de570,leaf::Select_Campaign_Planet_AAO);

void Refresh_Campaign_Selection_AAO(void* self) {
    auto* ui=static_cast<UI_AAO*>(self);
    S text; text.Pointer=nullptr; text.Size=0; text.Capacity=15;
    if(Story_Event_Allowed_CF(engine::tutorial::Field<void>(0x0),4,&text,&text)) {
        Mode_AAO* mode=Mode_AAO_Current();
        bool process=true;
        if(mode->Kind==3) {
            if(!ui->SpaceBusy) { Open_Planet_Ground_Panel_XL(self); process=false; }
        } else if(mode->Kind==0 && !ui->GroundBusy) {
            Object_AAO* selected=ui->Hovered;
            bool choose=selected && selected->Category!=0xff;
            if(!choose && ui->Component && ((ui->Component->Id-0x1f2)&0xffffffee)==0 && ui->Component->Id!=0x203) {
                const auto index=static_cast<std::int32_t>(reimpl::original<std::int64_t(*)(void*,std::int32_t)>(0x14034c770)(ui->Component,0));
                selected=ui->Records[index].Object; choose=true;
            }
            if(choose) { Select_Campaign_Planet_AAO(self,selected,0); mode=Mode_AAO_Current(); }
        }
        if(process && ui->Selected) {
            if(!reimpl::original<bool(*)(void*)>(0x1403d4130)(self) && mode->Kind==0) {
                Start_Planet_Zoom_YE(mode,ui->Selected,nullptr,0);
                Link_Owner_Matching_Objects_TC(self,ui->Selected);
                if(!reimpl::original<bool(*)(void*)>(0x14030a6a0)(self)) {
                    ui->Delay=0; Populate_Object_Tooltip_AAO(self,ui->Selected,1);
                    if(ui->Model) {
                        const auto ticks=*engine::simulation::Synchronizer_Field<std::uint32_t,0x0>();
                        const auto frequency=*engine::simulation::Synchronizer_Field<std::int32_t,0x20>();
                        Set_Model_Animation_State_RO(ui->Model,2,0,0,0.0f,(0x1.8p+0f),static_cast<float>(ticks)/static_cast<float>(frequency),0);
                    }
                }
            }
            Unselect_Campaign_Components_TE(self); Select_Component_UC(self,nullptr,0,0);
            if(ui->CallbackPending && ui->Callback) {
                // Signature from call site 1403e4835: no defined argument registers after 1403def00.
                ui->Callback(); ui->CallbackPending=0;
            }
        }
    }
    game_stl::Tidy(&text);
}
REIMPL_REPLACE(0x1403e4660,leaf::Refresh_Campaign_Selection_AAO);
}
