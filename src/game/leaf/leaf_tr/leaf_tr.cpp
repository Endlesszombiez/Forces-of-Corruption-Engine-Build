#include "game/leaf/leaf_v/leaf_api_v.hpp"
#include "game/leaf/leaf_s/leaf_api_s.hpp"
#include "game/gameobject/go_b/go_b.hpp"
#include "game/pathfinding/space_pathfinder.hpp"
#include "game/datapack/dp_f/locomotor_data_pack.hpp"
#include "game/leaf/leaf_ac/leaf_api_ac.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/collision/collision_common.hpp"
#include "game/players/credit_queues.hpp"
#include "game/players/index_lookup.hpp"
#include "game/players/player_lifetime.hpp"
#include "game/render/color_names.hpp"
#include <memory>
#include <bit>
#include "game/factions/database_runtime.hpp"
#include "game/render/radar_database.hpp"
#include "game/ui/listbox.hpp"
#include "game/foundation/trivial_vector_storage.hpp"
#include "game/ui/combobox.hpp"
#include "game/ui/editbox.hpp"
#include "game/ui/control_notification.hpp"
#include "game/leaf/leaf_u/leaf_api_u.hpp"
#include "game/config/game_constants.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/foundation/bitfield_enums.hpp"
#include "game/lua/script/value_lifetime.hpp"
#include "game/modes/manager.hpp"
#include "game/signals/generator.hpp"
#include "game/signals/registry.hpp"
#include "game/signals/map_resources.hpp"
#include "game/events/queue.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/ui/layout.hpp"
#include "game/ui/ui_scenes.hpp"
#include "game/render/teletype_text.hpp"
#include "game/render/draw_text.hpp"
#include "game/render/global_colors.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "game/foundation/trigonometry.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/render/hierarchy_pose.hpp"
#include "game/render/renderable_mesh_type.hpp"
#include "game/render/primitive_effects.hpp"
#include "game/render/instance_parameters.hpp"
#include "game/render/effect_records.hpp"
#include "game/render/primitive_buffers.hpp"
#include "game/render/dynamic_buffers.hpp"
#include "game/players/registry_access.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_sz/leaf_api_sz.hpp"
#include "leaf_api_tr.hpp"
#include "core/hook.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/singletons.hpp"
#include "game/leaf/leaf_tm/leaf_api_tm.hpp"
#include "game/leaf/leaf_tj/leaf_api_tj.hpp"
#include "game/leaf/leaf_to/leaf_api_to.hpp"
#include "game/leaf/leaf_kp/leaf_api_kp.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_le/leaf_api_le.hpp"
#include "game/leaf/leaf_tn/leaf_api_tn.hpp"
#include "game/leaf/leaf_cg/leaf_api_cg.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/lua/script/lua_script.hpp"
#include <cstddef>
#include <cstring>
#include <algorithm>

namespace {
// SignalGeneratorClass (RTTI 0x140855a20), owned map at +0x10.
struct Signal_TR { void* Vtable; std::uint64_t Unknown08; void* Listeners; };
static_assert(offsetof(Signal_TR, Listeners)==0x10);
struct Idle_TR { std::uint8_t Unknown00[0x40]; std::int32_t Pending; };
static_assert(offsetof(Idle_TR,Pending)==0x40);
struct Gadget_Template_TR { std::uint8_t Unknown00[0x70]; game_stl::String Name; };
static_assert(offsetof(Gadget_Template_TR,Name)==0x70);
struct Manager_TR { void* Owner; std::uint8_t Unknown08[0x24]; std::int32_t Limit; std::uint8_t Unknown30[0x20]; };
static_assert(offsetof(Manager_TR,Owner)==0);
static_assert(offsetof(Manager_TR,Limit)==0x2c);
static_assert(sizeof(Manager_TR)==0x50);
struct Gadget_TR {
    void** Vtable; std::uint8_t Unknown08[0x78]; Gadget_Template_TR* Template; void* Owner;
    std::uint8_t Unknown90[0xb8]; Manager_TR Managers[3];
};
static_assert(offsetof(Gadget_TR,Template)==0x80);
static_assert(offsetof(Gadget_TR,Owner)==0x88);
static_assert(offsetof(Gadget_TR,Managers)==0x148);
struct Perception_TR { std::uint8_t Unknown00[0x180]; std::uint8_t Allies; };
static_assert(offsetof(Perception_TR,Allies)==0x180);
struct Player_TR { std::uint8_t Unknown00[0x4c]; std::int32_t Id; };
static_assert(offsetof(Player_TR,Id)==0x4c);
struct Object_TR { std::uint8_t Unknown00[0x58]; std::int32_t Player; std::uint8_t Unknown5c[0x23c]; void* Type; };
static_assert(offsetof(Object_TR,Player)==0x58);
static_assert(offsetof(Object_TR,Type)==0x298);
// Text reveal and color interpolation; original name unknown. 0x140278820.
struct Reveal_TR {
    std::uint8_t Unknown00[0x70]; game_stl::WString Full;
    std::uint8_t Unknown90[0x10]; float Color[4]; float Shadow[4];
    std::uint8_t Unknownc0[8]; float Interval; float Remaining;
    std::uint8_t Fade; std::uint8_t Unknownd1[7]; float Fade_Time;
    float Target_Color[4]; float Target_Shadow[4]; std::uint32_t Unknownfc;
    game_stl::WString Visible; std::uint8_t Unknown120[0x40]; std::uint8_t Dirty;
};
static_assert(offsetof(Reveal_TR,Full)==0x70);
static_assert(offsetof(Reveal_TR,Color)==0xa0);
static_assert(offsetof(Reveal_TR,Shadow)==0xb0);
static_assert(offsetof(Reveal_TR,Interval)==0xc8);
static_assert(offsetof(Reveal_TR,Remaining)==0xcc);
static_assert(offsetof(Reveal_TR,Fade)==0xd0);
static_assert(offsetof(Reveal_TR,Fade_Time)==0xd8);
static_assert(offsetof(Reveal_TR,Target_Color)==0xdc);
static_assert(offsetof(Reveal_TR,Target_Shadow)==0xec);
static_assert(offsetof(Reveal_TR,Visible)==0x100);
static_assert(offsetof(Reveal_TR,Dirty)==0x160);
}
namespace leaf {
// Adjustor thunk retains the deleting destructor's flags and result.
void* Delete_Adjusted_Grenade_Ability_TR(void* self,std::uint32_t flags) {
    return Delete_Grenade_Attack_Ability_TM(static_cast<char*>(self)-8,flags);
}
REIMPL_REPLACE(0x140700738,leaf::Delete_Adjusted_Grenade_Ability_TR);
std::uintptr_t Draw_Mesh_Level_Thunk_TR(void* self,std::uint8_t snapshot) { return Draw_Mesh_Level_TJ(self,snapshot); }
REIMPL_REPLACE(0x14013d810,leaf::Draw_Mesh_Level_Thunk_TR);
void* Delete_Signal_Generator_TR(void* self,std::uint32_t flags) {
    return engine::signals::Delete_Generator(self,flags);
}
REIMPL_REPLACE(0x1402416f0,leaf::Delete_Signal_Generator_TR);
void* Return_Is_Idle_TR(void* self) {
    auto* value=static_cast<luascript::LuaBool*>(game_stl::Game_New(0x18));
    if(!value) return nullptr;
    value->RefCount=0;
    value->Value=static_cast<Idle_TR*>(self)->Pending==0;
    engine::lua::Initialize_Bool_Header(value);
    auto* result=luascript::Alloc_Lua_Table();
    luascript::Push(result,value);
    return result;
}
REIMPL_REPLACE(0x14057bab0,leaf::Return_Is_Idle_TR);
void Initialize_Gadget_Managers_TR(void* self,void* owner) {
    auto* gadget=static_cast<Gadget_TR*>(self);
    gadget->Owner=owner;
    if(gadget->Template && gadget->Template->Name.Size && gadget->Template->Name.c_str()) {
        game_stl::String name{}; game_stl::Construct_Empty(&name);
        const char* text=gadget->Template->Name.c_str();
        Assign_String_TA(&name,text,std::strlen(text));
        // signature from call site 0x14035433d: rcx self, rdx text, r8d zero.
        reinterpret_cast<void(*)(void*,const char*,std::uint32_t)>(gadget->Vtable[20])(self,name.c_str(),0);
        game_stl::Tidy(&name);
    }
    for(auto& manager:gadget->Managers) manager.Owner=self;
    for(auto& manager:gadget->Managers) manager.Limit=100;
}
REIMPL_REPLACE(0x1403542a0,leaf::Initialize_Gadget_Managers_TR);
std::uint8_t Record_Perception_For_Allies_TR(void* self,void* object,void* excluded) {
    auto* target=static_cast<Object_TR*>(object);
    if(!target || !target->Type || excluded) return 0;
    std::int32_t id=target->Player;
    auto* players=::players::Primary_Field<game_stl::Vector<Player_TR*>>();
    auto* local=static_cast<Player_TR*>(::collision::Find_Flagged_Owner(players));
    if(local->Id==id) {
        id=Lookup_Value08_Or_Minus_One_LE_Entry(engine::modes::Manager_Field<void,0x0>());
        if(id==-1) return 0;
    }
    std::uint8_t recorded=0;
    if(static_cast<Perception_TR*>(self)->Allies==1) {
        for(std::int32_t i=0;i<static_cast<std::int32_t>(players->Last-players->First);++i) {
            auto* player=::players::Native_Index_Lookup<Player_TR*(*)(void*,std::int32_t)>()(players,i);
            if(player && Flag_Table_Is_Clear(player,id)==1) recorded|=static_cast<std::uint8_t>(Record_Perception_History_TN(self,object,static_cast<std::uint32_t>(player->Id)));
        }
    } else recorded=Record_Perception_History_TN(self,object,static_cast<std::uint32_t>(id));
    if(recorded==1) Apply_Effect_To_Two_Objects_CG(self,object,nullptr);
    return recorded;
}
REIMPL_REPLACE(0x1406fa920,leaf::Record_Perception_For_Allies_TR);
void Advance_Text_Reveal_TR(void* self,float delta) {engine::graphics::Tick_Teletype_Text(self,delta);}
REIMPL_REPLACE(0x140278820,leaf::Advance_Text_Reveal_TR);
}

#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_sl/leaf_api_sl.hpp"
#include "game/leaf/leaf_kw/leaf_api_kw.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_f/leaf_f.hpp"
#include "game/leaf/leaf_sx/leaf_api_sx.hpp"
namespace {
struct Selection_Vector_TR { void* Vtable; void** Data; std::int32_t Count; std::uint32_t Capacity; };
static_assert(offsetof(Selection_Vector_TR,Data)==8);
static_assert(offsetof(Selection_Vector_TR,Count)==0x10);
static_assert(offsetof(Selection_Vector_TR,Capacity)==0x14);
struct Selection_TR {
    std::uint8_t Unknown00[0x40]; Selection_Vector_TR Selected;
    std::uint8_t Unknown58[0x10]; void* Object; void* Leader; void* Pending;
    std::uint8_t Unknown80[0x64]; std::uint8_t Active;
};
static_assert(offsetof(Selection_TR,Selected)==0x40);
static_assert(offsetof(Selection_TR,Object)==0x68);
static_assert(offsetof(Selection_TR,Leader)==0x70);
static_assert(offsetof(Selection_TR,Pending)==0x78);
static_assert(offsetof(Selection_TR,Active)==0xe4);
struct Team_Members_TR { std::uint8_t Unknown00[0x10]; void** Data; std::int32_t Count; };
static_assert(offsetof(Team_Members_TR,Data)==0x10);
static_assert(offsetof(Team_Members_TR,Count)==0x18);
struct Selectable_TR { std::uint8_t Unknown00[0x110]; Team_Members_TR* Members; std::uint8_t Unknown118[0x198]; Selectable_TR* Leader; std::uint8_t Unknown2b8[0x7d]; std::uint8_t Kind; };
static_assert(offsetof(Selectable_TR,Members)==0x110);
static_assert(offsetof(Selectable_TR,Leader)==0x2b0);
static_assert(offsetof(Selectable_TR,Kind)==0x335);
void Post_Selection_TR(Selection_Vector_TR* vector) {
    void* storage=game_stl::Game_New(0x248);
    void* event=storage?leaf::Construct_Select_Event_TA(storage):nullptr;
    leaf::Collect_Unique_Object_Ids(event,vector);
    leaf::Add_Outgoing_Event_SL(events::Outgoing_Field<void>(),event);
}
// GUI style record, accessed in 0x1401cdbe0, including its two float4 colors.
struct Style_TR {
    game_stl::WString Text; void* Font; std::uint32_t Font_Flags;
    float Color[4]; float Shadow[4]; std::uint8_t Flags[2]; std::uint8_t Unknown4e[2]; float Scale; std::uint32_t Extra;
};
static_assert(offsetof(Style_TR,Text)==0);
static_assert(offsetof(Style_TR,Font)==0x20);
static_assert(offsetof(Style_TR,Font_Flags)==0x28);
static_assert(offsetof(Style_TR,Color)==0x2c);
static_assert(offsetof(Style_TR,Shadow)==0x3c);
static_assert(offsetof(Style_TR,Flags)==0x4c);
static_assert(offsetof(Style_TR,Scale)==0x50);
static_assert(offsetof(Style_TR,Extra)==0x54);
struct Styled_Gadget_TR {
    std::uint8_t Unknown00[0x10]; game_stl::String Name; std::uint8_t Unknown30[0x50];
    std::uint32_t* Id; std::uint8_t Unknown88[0x48]; Styled_Gadget_TR* Override;
};
static_assert(offsetof(Styled_Gadget_TR,Name)==0x10);
static_assert(offsetof(Styled_Gadget_TR,Id)==0x80);
static_assert(offsetof(Styled_Gadget_TR,Override)==0xd0);
struct Text_Node_TR { Text_Node_TR* Next; void* Previous; std::uint32_t Id; std::uint32_t Unknown14; game_stl::String Text; std::uint32_t Value; std::uint8_t Flag; };
static_assert(offsetof(Text_Node_TR,Next)==0);
static_assert(offsetof(Text_Node_TR,Id)==0x10);
static_assert(offsetof(Text_Node_TR,Text)==0x18);
static_assert(offsetof(Text_Node_TR,Value)==0x38);
static_assert(offsetof(Text_Node_TR,Flag)==0x3c);
struct Text_Result_TR { std::uint8_t Unknown00[0x28]; game_stl::WString Text; };
static_assert(offsetof(Text_Result_TR,Text)==0x28);
struct Line_Effect_TR { std::uint8_t Unknown00[0x124]; float Color[4]; };
static_assert(offsetof(Line_Effect_TR,Color)==0x124);
struct Line_Owner_TR { std::uint8_t Unknown00[0x3b0]; Line_Effect_TR** Effect; };
static_assert(offsetof(Line_Owner_TR,Effect)==0x3b0);
}
namespace leaf {
void Initialize_Selection_TR(void* self,void* object) {
    auto* owner=static_cast<Selection_TR*>(self); auto* target=static_cast<Selectable_TR*>(object);
    owner->Object=object; owner->Pending=nullptr; owner->Selected.Count=0; owner->Active=1;
    if(target->Kind!=0xff) { owner->Leader=object; return; }
    owner->Leader=target->Leader;
    const auto capacity=static_cast<std::int32_t>(owner->Selected.Capacity<<1)>>1;
    std::int32_t index=0;
    if(capacity<=0) { Resize_Pointer_Vector_BV(&owner->Selected,static_cast<std::uint32_t>(capacity+std::max(capacity/10,10)),0,1); index=owner->Selected.Count; }
    owner->Selected.Data[index]=object;
    ++owner->Selected.Count;
    if(owner->Selected.Count>0) Post_Selection_TR(&owner->Selected);
}
REIMPL_REPLACE(0x1400336b0,leaf::Initialize_Selection_TR);
bool Remove_Selection_TR(void* self,void* object,std::uint8_t notify) {
    auto* owner=static_cast<Selection_TR*>(self); auto& selected=owner->Selected;
    auto find=[&](void* value) { if(selected.Data) for(std::int32_t i=0;i<selected.Count;++i) if(selected.Data[i]==value) return i; return -1; };
    if(!object || find(object)<0) return false;
    auto remove=[&](void* value) { const auto i=find(value); if(i!=-1) Erase_Pointer_Vector_BP(&selected,i); };
    if(!gameobject::Has_Link_Object_With_Byte_348(reinterpret_cast<GameObjectClass*>(object))) remove(object);
    else {
        auto* leader=static_cast<Selectable_TR*>(object)->Leader;
        if(leader) {
            remove(leader);
            auto* members=leader->Members;
            if(members) {
                const std::int32_t count=members->Count;
                for(std::int32_t i=0;i<count;++i) if(i<members->Count) { void* member=members->Data[i]; if(member) remove(member); }
            }
        }
    }
    if(notify==1) Post_Selection_TR(&selected);
    return true;
}
REIMPL_REPLACE(0x14003ad40,leaf::Remove_Selection_TR);
float Measure_Override_Text_TR(void* self,void* text) {
    auto* gadget=static_cast<Styled_Gadget_TR*>(self);
    Style_TR style; style.Text.Pointer=nullptr; style.Text.Size=0; style.Text.Capacity=7;
    style.Font=nullptr; style.Font_Flags=0;
    Float4_Set_One(style.Color); Float4_Set_One(style.Shadow);
    style.Flags[0]=0;style.Flags[1]=0;style.Scale=1.0f;style.Extra=0;
    auto* name=gadget->Override?&gadget->Override->Name:&gadget->Name;
    auto* source=static_cast<Style_TR*>(Find_Override_Record_KW(engine::ui::Primary_GUI_Field<void,0>(),*gadget->Id,name,11));
    if(&style.Text!=&source->Text) leaf::Assign_Wide_Text_TC(&style.Text,source->Text.c_str(),source->Text.Size);
    style.Font=source->Font;style.Font_Flags=source->Font_Flags;
    std::memcpy(style.Color,source->Color,16);std::memcpy(style.Shadow,source->Shadow,16);
    style.Flags[0]=source->Flags[0];style.Flags[1]=source->Flags[1];style.Scale=source->Scale;style.Extra=source->Extra;
    const float result=leaf_f::Measure_Text_Width_Ratio(static_cast<const std::wstring*>(text),style.Font,style.Flags[1]);


    game_stl::Tidy(&style.Text);
    return result;
}
REIMPL_REPLACE(0x1401cdbe0,leaf::Measure_Override_Text_TR);
void Read_Next_Wide_Text_TR(void*,void* output,void** iterator) {
    auto* node=static_cast<Text_Node_TR*>(*iterator);
    game_stl::String text; text.Pointer=nullptr;text.Size=0;text.Capacity=15;
    std::uint32_t id=node->Id; Assign_String_TA(&text,node->Text.c_str(),node->Text.Size);
    std::uint32_t value=node->Value; std::uint8_t flag=node->Flag;
    node=static_cast<Text_Node_TR*>(*iterator)->Next;*iterator=node;
    id=node->Id;Assign_String_TA(&text,node->Text.c_str(),node->Text.Size);value=node->Value;flag=node->Flag;
    game_stl::WString wide;
    auto* result=static_cast<game_stl::WString*>(Construct_Wide_From_UTF8_BP(&wide,reinterpret_cast<const std::string*>(&text)));
    auto* destination=&static_cast<Text_Result_TR*>(output)->Text;
    if(destination!=result) {
        Tidy_WString_Member_Entry(destination);
        *destination=*result;
        result->Size=0;result->Capacity=7;result->Buffer[0]=0;
    }
    game_stl::Tidy(&wide);
    node=static_cast<Text_Node_TR*>(*iterator)->Next;*iterator=node;
    id=node->Id;Assign_String_TA(&text,node->Text.c_str(),node->Text.Size);value=node->Value;flag=node->Flag;
    (void)id;(void)value;(void)flag;
    game_stl::Tidy(&text);
}
REIMPL_REPLACE(0x1401dc730,leaf::Read_Next_Wide_Text_TR);
void Reset_And_Seed_Line_Effect_TR(void* self,std::uint8_t seed) {
    auto* owner=static_cast<Line_Owner_TR*>(self);
    if(*owner->Effect) {
        Clear_Line_Elements_S(*owner->Effect);
        if(*owner->Effect) ::tiny::Store_Byte_Field<0x114, 0x0>(*owner->Effect);
    }
    if(!seed) return;
    float color[4]; Copy_Float4(color,*owner->Effect?(*owner->Effect)->Color:nullptr);
    float temporary[8]; auto* scaled=static_cast<float*>(Scale_And_Clamp_Color_BV(color,temporary,0.7f));
    std::memcpy(color,scaled,16);
    for(float distance:{0.15f,0.4f,0.55f,0.89f,-0.45f,-0.7f,-0.5f,-0.89f}) {
        if(!*owner->Effect) break;
        float size[2]={3.5f,3.5f};
        Append_Line_Segment_SX(*owner->Effect,distance,50.0f,size,color);
    }
    if(*owner->Effect) leaf::Set_Line_Timer_V(*owner->Effect,10);
    
}
REIMPL_REPLACE(0x1405c3360,leaf::Reset_And_Seed_Line_Effect_TR);
}

#include "game/leaf/leaf_ll/leaf_api_ll.hpp"
#include "game/leaf/leaf_lt/leaf_api_lt.hpp"
#include "game/leaf/leaf_th/leaf_api_th.hpp"
#include "game/leaf/leaf_is/leaf_api_is.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
namespace {
// GUIGadgetClass common copy fields (constructor 0x1401e3c30).
struct Gadget_Base_TR {
    void* Vtable; std::uint32_t Id; std::uint32_t Unknown0c; game_stl::String Name;
    std::uint32_t Flags; float Bounds[4]; std::uint32_t Values[4]; std::uint32_t Unknown54;
    game_stl::WString Label; std::uint8_t Unknown78[0x20];
};
static_assert(sizeof(Gadget_Base_TR)==0x98);
static_assert(offsetof(Gadget_Base_TR,Id)==8);
static_assert(offsetof(Gadget_Base_TR,Name)==0x10);
static_assert(offsetof(Gadget_Base_TR,Flags)==0x30);
static_assert(offsetof(Gadget_Base_TR,Bounds)==0x34);
static_assert(offsetof(Gadget_Base_TR,Values)==0x44);
static_assert(offsetof(Gadget_Base_TR,Label)==0x58);
struct Draw_Text_TR { std::uint8_t Storage[0xc8]; };
struct Texture_Rect_TR { std::uint8_t Storage[0x90]; };
// GUIGadgetEditboxClass, RTTI vtable 0x1408503c8.
struct Editbox_TR {
    Gadget_Base_TR Base; game_stl::WString Caption; std::uint64_t State; std::uint32_t Mode;
    float Color[4]; float Shadow[4]; std::uint16_t Flags; std::uint8_t Unknowne6[2];
    std::uint64_t Scale; game_stl::WString Text;
    std::uint32_t Unknown110; std::uint32_t Cursor; std::uint8_t Editing; std::uint8_t Unknown119[3];
    std::uint32_t Selection; std::uint32_t Maximum; std::uint32_t Unknown124; std::uint32_t Mask;
    std::uint8_t Flag12c; std::uint8_t Unknown12d[3]; std::int64_t Index; std::uint8_t Flag138;
    std::uint8_t Unknown139[7]; game_stl::WString Saved; game_stl::Vector<void*> Records;
    Draw_Text_TR Draw; std::uint8_t Primitive[0x40]; void* Pointer; std::uint32_t Value; std::uint32_t Unknown28c;
};
static_assert(offsetof(Editbox_TR,Caption)==0x98);
static_assert(offsetof(Editbox_TR,State)==0xb8);
static_assert(offsetof(Editbox_TR,Mode)==0xc0);
static_assert(offsetof(Editbox_TR,Color)==0xc4);
static_assert(offsetof(Editbox_TR,Shadow)==0xd4);
static_assert(offsetof(Editbox_TR,Flags)==0xe4);
static_assert(offsetof(Editbox_TR,Scale)==0xe8);
static_assert(offsetof(Editbox_TR,Text)==0xf0);
static_assert(offsetof(Editbox_TR,Cursor)==0x114);
static_assert(offsetof(Editbox_TR,Editing)==0x118);
static_assert(offsetof(Editbox_TR,Selection)==0x11c);
static_assert(offsetof(Editbox_TR,Maximum)==0x120);
static_assert(offsetof(Editbox_TR,Mask)==0x128);
static_assert(offsetof(Editbox_TR,Flag12c)==0x12c);
static_assert(offsetof(Editbox_TR,Index)==0x130);
static_assert(offsetof(Editbox_TR,Flag138)==0x138);
static_assert(offsetof(Editbox_TR,Saved)==0x140);
static_assert(offsetof(Editbox_TR,Records)==0x160);
static_assert(offsetof(Editbox_TR,Draw)==0x178);
static_assert(offsetof(Editbox_TR,Primitive)==0x240);
static_assert(offsetof(Editbox_TR,Pointer)==0x280);
static_assert(offsetof(Editbox_TR,Value)==0x288);
static_assert(sizeof(Editbox_TR)==0x290);
// GUIGadgetComboboxClass, RTTI vtable 0x1408504d0.
struct Combobox_TR {
    Gadget_Base_TR Base; game_stl::WString Caption; float Color[4]; float Shadow[4];
    std::int32_t Index; std::uint32_t Unknowndc; std::uint64_t State; std::uint8_t Flag;
    std::uint8_t Unknowne9[7]; Texture_Rect_TR Rectangles[3]; game_stl::Vector<void*> Vectors[2];
    Draw_Text_TR Draw; std::uint8_t Flag398; std::uint8_t Flag399; std::uint8_t Unknown39a[2]; std::uint32_t Tail[6];
};
static_assert(offsetof(Combobox_TR,Caption)==0x98);
static_assert(offsetof(Combobox_TR,Color)==0xb8);
static_assert(offsetof(Combobox_TR,Shadow)==0xc8);
static_assert(offsetof(Combobox_TR,Index)==0xd8);
static_assert(offsetof(Combobox_TR,State)==0xe0);
static_assert(offsetof(Combobox_TR,Flag)==0xe8);
static_assert(offsetof(Combobox_TR,Rectangles)==0xf0);
static_assert(offsetof(Combobox_TR,Vectors)==0x2a0);
static_assert(offsetof(Combobox_TR,Draw)==0x2d0);
static_assert(offsetof(Combobox_TR,Flag398)==0x398);
static_assert(offsetof(Combobox_TR,Flag399)==0x399);
static_assert(offsetof(Combobox_TR,Tail)==0x39c);
void Copy_Gadget_Fields_TR(Gadget_Base_TR* destination,const Gadget_Base_TR* source) {
    destination->Id=source->Id;
    if(&destination->Name!=&source->Name) leaf::Assign_String_TA(&destination->Name,source->Name.c_str(),source->Name.Size);
    destination->Flags=source->Flags;std::memcpy(destination->Bounds,source->Bounds,16);
    for(int i=0;i<4;++i) destination->Values[i]=source->Values[i];
    if(&destination->Label!=&source->Label) leaf::Assign_Wide_Text_TC(&destination->Label,source->Label.c_str(),source->Label.Size);
}
// Constructors zero only the first qword of a fresh small-string buffer.
void Empty_Wide_TR(game_stl::WString* text) { text->Pointer=nullptr;text->Size=0;text->Capacity=7; }
}
namespace leaf {
void* Clone_Editbox_TR(void* self) {return engine::ui::Clone_Editbox(self);}
REIMPL_REPLACE(0x1401e4f10,leaf::Clone_Editbox_TR);
void* Clone_Combobox_TR(void* self) {return engine::ui::Clone_Combobox(self);}
REIMPL_REPLACE(0x1401e7f50,leaf::Clone_Combobox_TR);
}

namespace {
struct Point_TR { float X,Y,Z; };
static_assert(sizeof(Point_TR)==12);
struct Width_TR { float Left,Right; };
static_assert(sizeof(Width_TR)==8);
struct Path_Draw_TR {
    std::uint8_t Unknown00[0x58]; std::uint8_t Path[0x48]; game_stl::Vector<Point_TR> Widths;
    std::uint8_t Unknownb8[0x130]; std::uint8_t Output[0x18];
};
static_assert(offsetof(Path_Draw_TR,Path)==0x58);
static_assert(offsetof(Path_Draw_TR,Widths)==0xa0);
static_assert(offsetof(Path_Draw_TR,Output)==0x1e8);
}
namespace leaf {
void Update_Attachment_Transforms_TR(void* self,std::uintptr_t rdx,std::uintptr_t r8,std::uintptr_t r9) {
    engine::graphics::Update_Hierarchy_Pose(self,rdx,r8,r9);
}
void Draw_Path_Widths_TR(void* self,void* widths) {
    if(!engine::pathfinding::Path_Widths_Debug_Flag()) return;
    auto* object=static_cast<Path_Draw_TR*>(self);auto* values=static_cast<game_stl::Vector<Width_TR>*>(widths);
    float red[4];engine::graphics::Color_Constructor<float*(*)(float*,std::int32_t,std::int32_t,std::int32_t,std::int32_t)>(red,255,0,0,255);
    auto sample=[&](float distance,Point_TR* position,Point_TR* direction) { return reimpl::original<bool(*)(void*,float,Point_TR*,Point_TR*)>(0x14054eee0)(object->Path,distance,position,direction); };
    for(std::uint32_t i=0;i<static_cast<std::uint64_t>(values->Last-values->First);++i) {
        Point_TR position{},direction{};
        if(sample(static_cast<float>(static_cast<std::uint64_t>(i))*engine::pathfinding::Path_Sample_Interval(),&position,&direction)) {
            const float left=values->First[i].Left;const float negative=-direction.Y;
            Point_TR a{position.X+negative*left,position.Y+left*direction.X,position.Z+left*0.0f};
            const float right=values->First[i].Right;
            Point_TR b{position.X-negative*right,position.Y-right*direction.X,position.Z-right*0.0f};
            Create_Terrain_Line_Effects_TM(&a.X,&b.X,red,object->Output);
        }
    }
    float blue[4];engine::graphics::Color_Constructor<float*(*)(float*,std::int32_t,std::int32_t,std::int32_t,std::int32_t)>(blue,0,0,255,255);
    auto count=[&] { return static_cast<std::uint32_t>(object->Widths.Last-object->Widths.First); };
    auto width=[&](std::uint32_t i) { return (static_cast<std::uint64_t>(i)<static_cast<std::uint64_t>(object->Widths.Last-object->Widths.First)?object->Widths.First+i:reimpl::at<Point_TR>(0x140b2f130))->Y; };
    if(count()>1) for(std::uint32_t i=0;i+1<count();++i) {
        Point_TR position{},direction{};
        const float distance=static_cast<float>(static_cast<std::uint64_t>(i))*engine::pathfinding::Path_Sample_Interval();
        if(sample(distance,&position,&direction)) {
            const float dx=-direction.Y,dy=direction.X;const float first=width(i);
            Point_TR a{position.X+dx*first,position.Y+first*dy,position.Z+first*0.0f};
            if(sample(engine::pathfinding::Path_Sample_Interval()+distance,&position,&direction)) {
                const float next=width(i+1);
                Point_TR b{position.X+dx*next,position.Y+dy*next,position.Z+next*0.0f};
                Create_Terrain_Line_Effects_TM(&a.X,&b.X,blue,object->Output);
            }
        }
    }

}
REIMPL_REPLACE(0x140415720,leaf::Draw_Path_Widths_TR);
}

#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/leaf/leaf_td/leaf_api_td.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/net/bit_stream.hpp"
#include "game/core/debug.hpp"
#include <bit>
namespace {
struct Debugger_TR { std::uint8_t Unknown00[0x30]; void* Client; };
static_assert(offsetof(Debugger_TR,Client)==0x30);
struct Peer_TR { std::uint8_t Unknown00[0x18]; std::uint32_t Id; };
static_assert(offsetof(Peer_TR,Id)==0x18);
struct Path_Key_TR { Point_TR Position; Point_TR Direction; float Speed; std::uint8_t Unknown1c[0x14]; float Time; };
static_assert(offsetof(Path_Key_TR,Position)==0);
static_assert(offsetof(Path_Key_TR,Direction)==0xc);
static_assert(offsetof(Path_Key_TR,Speed)==0x18);
static_assert(offsetof(Path_Key_TR,Time)==0x30);
static_assert(sizeof(Path_Key_TR)==0x34);
struct Speed_TR { std::uint8_t Unknown00[0xec]; float Speed; };
static_assert(offsetof(Speed_TR,Speed)==0xec);
struct Speed_Owner_TR { std::uint8_t Unknown00[0xa8]; Speed_TR* Data; };
static_assert(offsetof(Speed_Owner_TR,Data)==0xa8);
struct Path_Request_TR {
    std::uint8_t Unknown00[0xb8]; Point_TR Start; Point_TR End; Speed_Owner_TR* Owner;
    std::uint8_t Unknownd8[8]; float Heading; std::uint8_t Unknowne4[8]; float End_Heading;
    float Speed; std::uint8_t Unknownf4[0x2c]; std::uint8_t Use_End_Heading;
};
static_assert(offsetof(Path_Request_TR,Start)==0xb8);
static_assert(offsetof(Path_Request_TR,End)==0xc4);
static_assert(offsetof(Path_Request_TR,Owner)==0xd0);
static_assert(offsetof(Path_Request_TR,Heading)==0xe0);
static_assert(offsetof(Path_Request_TR,End_Heading)==0xec);
static_assert(offsetof(Path_Request_TR,Speed)==0xf0);
static_assert(offsetof(Path_Request_TR,Use_End_Heading)==0x120);
float Sin_TR(float angle) { return (std::bit_cast<std::uint32_t>(angle)&0x7f800000)>0x1d000000?foundation::Sine(angle):angle; }
float Cos_TR(float angle) { return (std::bit_cast<std::uint32_t>(angle)&0x7f800000)>0x1d000000?foundation::Cosine(angle):1.0f; }
}
namespace leaf {
void Process_Child_Script_List_TR(void* self,void* peer,void* stream) {
    auto* reader=static_cast<BitStreamClass*>(stream);
    const auto script=reader->Read_Bits(32);
    const auto count=static_cast<std::int32_t>(reader->Read_Bits(32));
    game_stl::Vector<game_stl::String> names{};
    for(std::int32_t i=0;i<count;++i) {
        game_stl::String name;name.Pointer=nullptr;name.Size=0;name.Capacity=15;
        reader->Read_String(*reinterpret_cast<std::string*>(&name));
        Debug_Printf("LuaNetworkDebuggerClass::Process_Child_Script_List_Response -- Child Script: %s\012",name.c_str());
        if(names.Last==names.End) Insert_String_Copy_Reallocate_TD(&names,names.Last,&name);
        else { Copy_String_Construct(names.Last,&name);++names.Last; }
        game_stl::Tidy(&name);
    }
    void* client=static_cast<Debugger_TR*>(self)->Client;
    if(client) {
        // signature from call site 0x14024dc74: rcx client, edx peer id, r8d script id, r9 vector; result ignored.
        auto** slots=*static_cast<void***>(client);
        reinterpret_cast<void(*)(void*,std::uint32_t,std::uint32_t,void*)>(slots[10])(client,static_cast<Peer_TR*>(peer)->Id,script,&names);
    }
    if(names.First) {
        const auto* last=names.Last;
        for(auto* name=names.First;name!=last;++name) game_stl::Tidy(name);
        game_stl::Free_Storage(&names);
    }
}
REIMPL_REPLACE(0x14024da80,leaf::Process_Child_Script_List_TR);
void Create_Two_Point_Path_TR(void* self,void* output) {
    auto* request=static_cast<Path_Request_TR*>(self);auto* keys=static_cast<game_stl::Vector<Path_Key_TR>*>(output);
    float speed=0;
    if(request->Owner && request->Owner->Data) speed=request->Owner->Data->Speed;
    // The stack record begins at rsp+0x2c; the constructor writes exactly 0x34 bytes.
    Path_Key_TR temporary;const Point_TR zero{};
    auto append=[&](const Point_TR* point) {
        auto* record=leaf_h::Construct_Record52(reinterpret_cast<leaf_h::Record52*>(&temporary),reinterpret_cast<const std::uint32_t*>(point),reinterpret_cast<const std::uint32_t*>(&zero));
        if(keys->Last==keys->End) Insert_Record52_SZ(keys,keys->Last,record);
        else { leaf_h::ToolTipInfo_Assign(reinterpret_cast<leaf_h::ToolTipInfo*>(keys->Last),reinterpret_cast<const leaf_h::ToolTipInfo*>(record));++keys->Last; }
    };
    append(&request->Start);append(&request->End);
    auto* first=reinterpret_cast<Path_Key_TR*>(reinterpret_cast<LocomotorSubObject*>(keys)->Key_Or_Default(0));
    auto* second=reinterpret_cast<Path_Key_TR*>(reinterpret_cast<LocomotorSubObject*>(keys)->Key_Or_Default(1));
    first->Speed=speed;first->Time=static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x0>());
    // Original operation order: (pi * 2) / 360, then multiply the heading.
    const float radians=(3.1415927410125732f*2.0f)/360.0f;
    const float start_angle=radians*request->Heading;
    const float sine=Sin_TR(start_angle);const float cosine=Cos_TR(start_angle);
    first->Direction={cosine,sine,0};
    auto* mode=*engine::modes::Manager_Field<void*,0x38>();
    // signature from call site 0x14059e8d4: rcx mode, eax mode index; no other live argument.
    const auto kind=reinterpret_cast<std::int32_t(*)(void*)>((*static_cast<void***>(mode))[28])(mode);
    const float end_speed=kind==2?(*engine::config::Game_Constants_Field<std::uint8_t,0x1551>()?*engine::config::Game_Constants_Field<float,0x1554>():0.0f):request->Speed;
    const float dx=request->End.X-request->Start.X,dy=request->End.Y-request->Start.Y,dz=request->End.Z-request->Start.Z;
    const float length=foundation::Square_Root((dx*dx+dy*dy)+dz*dz);
    second->Speed=end_speed;second->Time=length/request->Speed+first->Time;
    Point_TR direction;
    if(request->Use_End_Heading) {
        const float angle=radians*request->End_Heading;
        const float end_sine=Sin_TR(angle);const float end_cosine=Cos_TR(angle);
        direction={end_cosine,end_sine,0};
    } else {
        direction={request->End.X-request->Start.X,request->End.Y-request->Start.Y,request->End.Z-request->Start.Z};
        const float magnitude=foundation::Square_Root((direction.Y*direction.Y+direction.X*direction.X)+direction.Z*direction.Z);
        if(magnitude>0) { const float inverse=1.0f/magnitude;direction.X=inverse*direction.X;direction.Y=inverse*direction.Y;direction.Z=inverse*direction.Z; }
    }
    second->Direction=direction;
}
REIMPL_REPLACE(0x14059e700,leaf::Create_Two_Point_Path_TR);
}

#include "game/leaf/leaf_rr/leaf_api_rr.hpp"
#include "game/leaf/leaf_rg/leaf_api_rg.hpp"
#include "game/statics/static_templates.hpp"
namespace {
// Radar resources, original name unknown; destructor field accesses at 0x140355900.
struct Radar_TR {
    std::uint8_t Unknown00[0x68]; void* Resource; std::uint8_t Unknown70[0x18];
    game_stl::String Name; std::uint8_t Unknowna8[8]; std::uint8_t ColorB0[0x10];
    std::uint8_t Unknownc0[4]; std::uint8_t ColorC4[0x10]; std::uint8_t ColorD4[0x10];
    std::uint8_t Unknowne4[0x14]; game_stl::String Texture;
    std::uint8_t Unknown118[8]; std::uint8_t Color120[0x10]; std::uint8_t Unknown130[0x10];
    statics::TreeNodeLayout* Head; std::uint64_t TreeSize; std::uint8_t Component[0x308];
    std::uint8_t StringPair[0x68]; game_stl::Vector<void*> Items; std::uint8_t Color4d8[0x10];
    std::uint8_t Unknown4e8[5]; std::uint8_t Enabled; std::uint8_t Unknown4ee[2]; game_stl::String Caption;
};
static_assert(offsetof(Radar_TR,Resource)==0x68);
static_assert(offsetof(Radar_TR,Name)==0x88);
static_assert(offsetof(Radar_TR,ColorB0)==0xb0);
static_assert(offsetof(Radar_TR,ColorC4)==0xc4);
static_assert(offsetof(Radar_TR,ColorD4)==0xd4);
static_assert(offsetof(Radar_TR,Texture)==0xf8);
static_assert(offsetof(Radar_TR,Color120)==0x120);
static_assert(offsetof(Radar_TR,Head)==0x140);
static_assert(offsetof(Radar_TR,Component)==0x150);
static_assert(offsetof(Radar_TR,StringPair)==0x458);
static_assert(offsetof(Radar_TR,Items)==0x4c0);
static_assert(offsetof(Radar_TR,Color4d8)==0x4d8);
static_assert(offsetof(Radar_TR,Enabled)==0x4ed);
static_assert(offsetof(Radar_TR,Caption)==0x4f0);
}
namespace leaf {
void Destroy_Radar_Resources_TR(void* self) {
 engine::graphics::Destroy_Radar_Manager(*static_cast<engine::graphics::Radar_Manager*>(self));
}
REIMPL_REPLACE(0x140355900,leaf::Destroy_Radar_Resources_TR);
}

#include "game/leaf/leaf_bn/leaf_api_bn.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_by/leaf_api_by.hpp"
#include "game/leaf/leaf_sg/leaf_api_sg.hpp"
#include "game/leaf/leaf_sx/leaf_api_sx.hpp"
#include <d3d9.h>
namespace {
// Streaming buffer pools; layouts from 0x140183e80.
}
namespace leaf {
void Commit_Streaming_Buffers_TR(void* argument,std::int32_t count24,std::int32_t count36,std::int32_t count_index) {
    engine::graphics::Commit_Primitive_Buffer_Ranges(*engine::graphics::Primitive_Queue<void*>(),argument,count24,count36,count_index);
}
REIMPL_REPLACE(0x140183e80,leaf::Commit_Streaming_Buffers_TR);
}

#include "game/leaf/leaf_oy/leaf_api_oy.hpp"
#include "game/leaf/leaf_py/leaf_api_py.hpp"
#include "game/leaf/leaf_sb/leaf_api_sb.hpp"
#include "game/leaf/leaf_cn/leaf_api_cn.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
namespace {
struct Render_Target_TR { std::uint8_t Unknown00[0x38]; void* Texture; };
static_assert(offsetof(Render_Target_TR,Texture)==0x38);
struct Faction_Tech_TR { std::uint8_t Unknown00[0x2fb0]; std::int32_t Adjustment; };
static_assert(offsetof(Faction_Tech_TR,Adjustment)==0x2fb0);
}
namespace leaf {
void Update_Tech_Level_Text_TR() {
    auto start=Starting_Tech_Level_CN();auto maximum=Maximum_Tech_Level_CN();
    if(!*reimpl::at<std::uint8_t>(0x140a621d1)) { *reimpl::at<std::int32_t>(0x140a621ec)=start;*reimpl::at<std::int32_t>(0x140a621f0)=maximum; }
    const auto selected=*reimpl::at<std::int32_t>(0x140a11d64);
    if(selected!=-1) {
        auto* faction=(reinterpret_cast<Faction_Tech_TR**>(engine::factions::Primary().Objects.Vector))[selected];
        if(faction) { start+=faction->Adjustment;maximum+=faction->Adjustment; }
    }
    wchar_t buffer[128];
    auto display=[&](std::int32_t level,std::uintptr_t label,std::uint64_t length) {
        Format_Wide_Counted_IY(buffer,128,L"%d",level);
        game_stl::WString text;Empty_Wide_TR(&text);
        std::uint64_t size=0;while(buffer[size]) ++size;
        Assign_Wide_Text_TC(&text,buffer,size);
        game_stl::String name;name.Pointer=static_cast<char*>(game_stl::Game_New(0x30));name.Size=length;name.Capacity=0x2f;
        std::memcpy(name.Pointer,reimpl::at<char>(label),length);name.Pointer[length]=0;
        Set_Gadget_Text_NY(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a11d60),reinterpret_cast<std::string*>(&name),&text);
        game_stl::Tidy(&name);Tidy_WString_Member_Entry(&text);
    };
    display(start,0x140817170,0x26);display(maximum,0x140817198,0x21);
}
REIMPL_REPLACE(0x1400ed760,leaf::Update_Tech_Level_Text_TR);
}

#include "game/leaf/leaf_st/leaf_api_st.hpp"
namespace {
struct Mask_Node_TR { Mask_Node_TR* Next; Mask_Node_TR* Previous; std::uint64_t Key; game_stl::String Value; };
static_assert(offsetof(Mask_Node_TR,Previous)==8);
static_assert(offsetof(Mask_Node_TR,Key)==0x10);
static_assert(offsetof(Mask_Node_TR,Value)==0x18);
struct Mask_Map_TR { std::uint8_t Unknown00[0x10]; Mask_Node_TR* Head; std::uint64_t Size; Mask_Node_TR** Buckets; std::uint8_t Unknown28[0x10]; std::uint64_t Mask; };
static_assert(offsetof(Mask_Map_TR,Head)==0x10);
static_assert(offsetof(Mask_Map_TR,Buckets)==0x20);
static_assert(offsetof(Mask_Map_TR,Mask)==0x38);
void Prepend_And_Move_TR(game_stl::String* output,game_stl::String* suffix) {
    const auto length=output->Size;const auto* source=output->c_str();
    if(suffix->Capacity-suffix->Size<length) leaf::Grow_Insert_String_ST(suffix,length,0,0,source,length);
    else { char* target=suffix->Capacity>15?suffix->Pointer:suffix->Buffer;std::memmove(target+length,target,suffix->Size+1);std::memmove(target,source,length);suffix->Size+=length; }
    auto moved=*suffix;suffix->Size=0;suffix->Capacity=15;suffix->Buffer[0]=0;
    game_stl::Tidy(output);*output=moved;game_stl::Tidy(suffix);
}
}
namespace leaf {
void* Format_Mask_Names_TR(void* self,void* result,std::uint64_t mask){return foundation::Format_UInt64_Mask(self,result,mask);}
REIMPL_REPLACE(0x14046e060,leaf::Format_Mask_Names_TR);
}

#include "game/leaf/leaf_oe/leaf_api_oe.hpp"
#include <Windows.h>
namespace {
struct Effect_Record_TR { void* Reference; game_stl::String Name; std::uint64_t Value; std::int32_t Index; std::uint8_t Flags; std::uint8_t Padding[3]; };
static_assert(offsetof(Effect_Record_TR,Reference)==0);
static_assert(offsetof(Effect_Record_TR,Name)==8);
static_assert(offsetof(Effect_Record_TR,Value)==0x28);
static_assert(offsetof(Effect_Record_TR,Index)==0x30);
static_assert(offsetof(Effect_Record_TR,Flags)==0x34);
static_assert(sizeof(Effect_Record_TR)==0x38);
struct Effect_Array_TR { void* Vtable; Effect_Record_TR* Data; std::int32_t Count; std::uint32_t Capacity; };
static_assert(offsetof(Effect_Array_TR,Data)==8);
static_assert(offsetof(Effect_Array_TR,Count)==0x10);
static_assert(offsetof(Effect_Array_TR,Capacity)==0x14);
}
namespace leaf {
void Resize_Effect_Records_TR(void* self,std::uint32_t capacity,std::uint8_t activate,std::uint8_t preserve) {
    engine::graphics::Resize_Effect_Texture_Vector(self,capacity,activate,preserve);
}
REIMPL_REPLACE(0x1401b15c0,leaf::Resize_Effect_Records_TR);
}

#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
namespace {
struct Shader_Parameter_TR { void* Handle; const char* Name; std::uint8_t Unknown10[8]; std::int32_t Type,Subtype; std::uint32_t Unknown20; std::int32_t Width; std::uint8_t Unknown28[0x20]; };
static_assert(offsetof(Shader_Parameter_TR,Handle)==0);
static_assert(offsetof(Shader_Parameter_TR,Name)==8);
static_assert(offsetof(Shader_Parameter_TR,Type)==0x18);
static_assert(offsetof(Shader_Parameter_TR,Subtype)==0x1c);
static_assert(offsetof(Shader_Parameter_TR,Width)==0x24);
static_assert(sizeof(Shader_Parameter_TR)==0x48);
struct Shader_TR { std::uint8_t Unknown00[0x170]; game_stl::Vector<Shader_Parameter_TR> Parameters; };
static_assert(offsetof(Shader_TR,Parameters)==0x170);
struct Material_TR { void** Vtable; std::uint8_t Unknown08[0x28]; Shader_TR* Shader; game_stl::Vector<void*> Parameters; };
static_assert(offsetof(Material_TR,Vtable)==0);
static_assert(offsetof(Material_TR,Shader)==0x30);
static_assert(offsetof(Material_TR,Parameters)==0x38);
// alD3dEffectParamInterface and its float/Vector2/Vector3/Vector4/texture subclasses (RTTI 0x14081b250..340).
struct Effect_Parameter_TR { void** Vtable; void* Handle; std::uint32_t Crc; std::uint32_t Unknown14; std::uint64_t Value; game_stl::String TextureName; };
static_assert(offsetof(Effect_Parameter_TR,Vtable)==0);
static_assert(offsetof(Effect_Parameter_TR,Handle)==8);
static_assert(offsetof(Effect_Parameter_TR,Crc)==0x10);
static_assert(offsetof(Effect_Parameter_TR,Value)==0x18);
static_assert(offsetof(Effect_Parameter_TR,TextureName)==0x20);
}
namespace leaf {


}

#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_nq/leaf_api_nq.hpp"
#include "game/leaf/leaf_sm/leaf_api_sm.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
namespace {
struct Named_Value_TR { std::uint32_t Key; std::uint32_t Padding; game_stl::String Name; };
static_assert(offsetof(Named_Value_TR,Key)==0);
static_assert(offsetof(Named_Value_TR,Name)==8);
static_assert(sizeof(Named_Value_TR)==0x28);
struct Pair_TR { std::uint32_t First,Second; };
static_assert(offsetof(Pair_TR,First)==0);
static_assert(offsetof(Pair_TR,Second)==4);
struct Record16_TR { std::uint8_t Bytes[16]; };
template<class T> struct Dynamic_Array_TR { void* Vtable;T* Data;std::int32_t Count;std::uint32_t Capacity; };
static_assert(offsetof(Dynamic_Array_TR<Pair_TR>,Data)==8);
static_assert(offsetof(Dynamic_Array_TR<Pair_TR>,Count)==0x10);
static_assert(offsetof(Dynamic_Array_TR<Pair_TR>,Capacity)==0x14);
// Configuration assignment; original class name unknown, field widths from 0x14002c690.
struct Configuration_TR {
    game_stl::WString Text[3];std::uint32_t Kind;std::uint32_t Padding64;std::uint64_t Value;
    std::uint64_t Words[4];std::uint32_t Settings[9];std::uint16_t Option;std::uint16_t Paddingb6;
    std::uint32_t Flags;std::uint8_t Toggles[11];std::uint8_t Paddingc7;
    game_stl::WString Labels[2];std::uint32_t Parameters[6];Dynamic_Array_TR<Named_Value_TR> Names;
    std::uint32_t Index;std::uint32_t Padding13c;game_stl::Vector<Record16_TR> Records;
    std::uint32_t Counts[3];std::uint8_t Modes[2];std::uint8_t Padding166[2];game_stl::String Paths[2];
    std::uint8_t States[3];std::uint8_t Padding1ab;std::uint32_t StateValue;std::uint8_t Enabled;
    std::uint8_t Padding1b1[7];Dynamic_Array_TR<Pair_TR> Pairs;std::uint32_t Tail[2];
};
static_assert(offsetof(Configuration_TR,Text)==0x0);
static_assert(offsetof(Configuration_TR,Kind)==0x60);
static_assert(offsetof(Configuration_TR,Value)==0x68);
static_assert(offsetof(Configuration_TR,Words)==0x70);
static_assert(offsetof(Configuration_TR,Settings)==0x90);
static_assert(offsetof(Configuration_TR,Option)==0xb4);
static_assert(offsetof(Configuration_TR,Flags)==0xb8);
static_assert(offsetof(Configuration_TR,Toggles)==0xbc);
static_assert(offsetof(Configuration_TR,Labels)==0xc8);
static_assert(offsetof(Configuration_TR,Parameters)==0x108);
static_assert(offsetof(Configuration_TR,Names)==0x120);
static_assert(offsetof(Configuration_TR,Index)==0x138);
static_assert(offsetof(Configuration_TR,Records)==0x140);
static_assert(offsetof(Configuration_TR,Counts)==0x158);
static_assert(offsetof(Configuration_TR,Modes)==0x164);
static_assert(offsetof(Configuration_TR,Paths)==0x168);
static_assert(offsetof(Configuration_TR,States)==0x1a8);
static_assert(offsetof(Configuration_TR,StateValue)==0x1ac);
static_assert(offsetof(Configuration_TR,Enabled)==0x1b0);
static_assert(offsetof(Configuration_TR,Pairs)==0x1b8);
static_assert(offsetof(Configuration_TR,Tail)==0x1d0);

}
namespace leaf {
void* Assign_Configuration_TR(void* self,const void* source) {
    auto* target=static_cast<Configuration_TR*>(self);auto* from=static_cast<const Configuration_TR*>(source);
    auto wide=[](game_stl::WString* a,const game_stl::WString* b) { if(a!=b) Assign_Wide_Text_TC(a,b->c_str(),b->Size); };
    auto narrow=[](game_stl::String* a,const game_stl::String* b) { if(a!=b) Assign_String_TA(a,b->c_str(),b->Size); };
    for(int i=0;i<3;++i) wide(target->Text+i,from->Text+i);
    target->Kind=from->Kind;target->Value=from->Value;
    for(int i=0;i<4;++i) Copy_Word_RW(target->Words+i,from->Words+i);
    for(int i=0;i<9;++i) target->Settings[i]=from->Settings[i];
    target->Option=from->Option;target->Flags=from->Flags;
    for(int i=0;i<11;++i) target->Toggles[i]=from->Toggles[i];
    for(int i=0;i<2;++i) wide(target->Labels+i,from->Labels+i);
    for(int i=0;i<6;++i) target->Parameters[i]=from->Parameters[i];
    if(&target->Names!=&from->Names) {
        statics::Clear_Vector_Class<0x14001f160>(reinterpret_cast<statics::VectorClassLayout*>(&target->Names));
        target->Names.Capacity=from->Names.Capacity;
        const auto capacity=(static_cast<std::int32_t>(target->Names.Capacity<<1)>>1);
        if(capacity) {
            Resize_Key_Name_Array_TJ(&target->Names,capacity,0,1);
            for(std::int32_t i=0;i<from->Names.Count;++i) { target->Names.Data[i].Key=from->Names.Data[i].Key;narrow(&target->Names.Data[i].Name,&from->Names.Data[i].Name); }
            target->Names.Count=from->Names.Count;
        }
    }
    target->Index=from->Index;
    if(&target->Records!=&from->Records) {
        const auto count=from->Records.Last-from->Records.First;
        if(static_cast<std::uint64_t>(target->Records.End-target->Records.First)<static_cast<std::uint64_t>(count)) Reset_Storage16_SM(&target->Records,count);
        std::memmove(target->Records.First,from->Records.First,static_cast<std::size_t>(count)*16);target->Records.Last=target->Records.First+count;
    }
    for(int i=0;i<3;++i) target->Counts[i]=from->Counts[i];
    for(int i=0;i<2;++i) target->Modes[i]=from->Modes[i];
    for(int i=0;i<2;++i) narrow(target->Paths+i,from->Paths+i);
    for(int i=0;i<3;++i) target->States[i]=from->States[i];
    target->StateValue=from->StateValue;target->Enabled=from->Enabled;
    if(&target->Pairs!=&from->Pairs) {
        foundation::free_dynamic_vector_storage(&target->Pairs);target->Pairs.Capacity=from->Pairs.Capacity;
        const auto capacity=(static_cast<std::int32_t>(target->Pairs.Capacity<<1)>>1);
        if(capacity) { Resize_Pair32_Vector_NQ(&target->Pairs,capacity,0,1);for(std::int32_t i=0;i<from->Pairs.Count;++i) { target->Pairs.Data[i].First=from->Pairs.Data[i].First;target->Pairs.Data[i].Second=from->Pairs.Data[i].Second; }target->Pairs.Count=from->Pairs.Count; }
    }
    target->Tail[0]=from->Tail[0];target->Tail[1]=from->Tail[1];return self;
}
REIMPL_REPLACE(0x14002c690,leaf::Assign_Configuration_TR);
}

#include "game/foundation/identity_map.hpp"
#include "game/chunk/chunk_reader.hpp"
namespace {
struct Loaded_Widget_TR {
    std::uint8_t Unknown00[0x3c];std::uint32_t Value;std::uint8_t Unknown40[0xc];std::uint8_t Flag4c,Flag4d,Unknown4e,Flag4f;
    game_stl::String Texts[15];game_stl::String ExtraText;std::uint8_t Unknown250[0x70];
    game_stl::Vector<game_stl::WString> Names;std::uint8_t Unknown2d8[0x2c];std::uint32_t Value304;
    std::uint8_t Unknown308[0x58];std::uint32_t Value360;
};
static_assert(offsetof(Loaded_Widget_TR,Value)==0x3c);
static_assert(offsetof(Loaded_Widget_TR,Flag4c)==0x4c);
static_assert(offsetof(Loaded_Widget_TR,Flag4d)==0x4d);
static_assert(offsetof(Loaded_Widget_TR,Flag4f)==0x4f);
static_assert(offsetof(Loaded_Widget_TR,Texts)==0x50);
static_assert(offsetof(Loaded_Widget_TR,ExtraText)==0x230);
static_assert(offsetof(Loaded_Widget_TR,Names)==0x2c0);
static_assert(offsetof(Loaded_Widget_TR,Value304)==0x304);
static_assert(offsetof(Loaded_Widget_TR,Value360)==0x360);

}
namespace leaf {
std::uint8_t Load_Widget_Texts_TR(void* self,void* input) {
    auto* widget=static_cast<Loaded_Widget_TR*>(self);auto* reader=static_cast<ChunkReaderClass*>(input);std::uint8_t success=1;
    while(reader->Open_Chunk()) {
        const auto id=reader->Cur_Chunk_Id();
        if(id==0x19) {
            auto* end=widget->Names.Last;
            for(auto* name=widget->Names.First;name!=end;++name) Tidy_WString_Member_Entry(name);
            widget->Names.Last=widget->Names.First;
            game_stl::WString name;Empty_Wide_TR(&name);std::uint64_t identity=0;std::int32_t index=0;std::uint8_t ok=1;
            while(reader->Open_Micro_Chunk()) {
                switch(reader->Cur_Micro_Chunk_Id()) {
                case 0x13:reader->Read(&widget->Flag4c,1,nullptr);break;
                case 0x14:reader->Read(&widget->Flag4d,1,nullptr);break;
                case 0x38:reader->Read(&widget->Flag4f,1,nullptr);break;
                case 0x1b: { std::uint64_t saved=0;ok&=static_cast<std::uint8_t>(reader->Read(&saved,8,nullptr));foundation::register_saved_identity(saved,reinterpret_cast<std::uint64_t>(self));break; }
                case 0x20:
                    ok&=static_cast<std::uint8_t>(reader->Read_WString(reinterpret_cast<std::wstring*>(&name),nullptr));
                    if(widget->Names.Last==widget->Names.End) Insert_Wide_String_TC(&widget->Names,widget->Names.Last,&name);
                    else {
                        auto* target=widget->Names.Last;target->Pointer=nullptr;target->Size=0;target->Capacity=0;
                        const auto* source=name.c_str();std::uint64_t capacity=7;
                        if(name.Size<8) std::memcpy(target->Buffer,source,16);
                        else { capacity=std::min(name.Size|7,0x7ffffffffffffffeULL);target->Pointer=static_cast<wchar_t*>(Allocate_Count_Wchars_IY(target,capacity+1));std::memmove(target->Pointer,source,name.Size*2+2); }
                        target->Size=name.Size;target->Capacity=capacity;++widget->Names.Last;
                    }
                    break;
                case 0x21:reader->Read(&identity,8,nullptr);break;
                case 0x22:ok&=static_cast<std::uint8_t>(reader->Read_String(reinterpret_cast<std::string*>(widget->Texts+index),nullptr));++index;break;
                case 0x23:reader->Read(&widget->Value,4,nullptr);break;
                case 0x24:reader->Read_String(reinterpret_cast<std::string*>(&widget->ExtraText),nullptr);break;
                case 0x2d:reader->Read(&widget->Value304,4,nullptr);break;
                }
                reader->Close_Micro_Chunk();
            }
            if(identity) foundation::register_saved_identity(identity,reinterpret_cast<std::uint64_t>(&widget->Names));
            Tidy_WString_Member_Entry(&name);success&=ok;
        } else if(id==0x1a) {
            while(reader->Open_Micro_Chunk()) { if(reader->Cur_Micro_Chunk_Id()==0x15) reader->Read(&widget->Value360,4,nullptr);reader->Close_Micro_Chunk(); }
        }
        reader->Close_Chunk();
    }
    return success;
}
REIMPL_REPLACE(0x14045a850,leaf::Load_Widget_Texts_TR);
}

#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/leaf/leaf_so/leaf_api_so.hpp"
#include "game/leaf/leaf_tg/leaf_api_tg.hpp"
namespace {
struct New_Player_TR {
    std::uint8_t Unknown00[0x18];void** ReferenceVtable;std::uint8_t Unknown20[8];game_stl::WString Name;
    std::int32_t Index,Id;std::uint32_t Color,Unknown54;std::uint64_t Address;std::uint16_t Unknown60;
    std::uint8_t Flag;std::uint8_t Unknown63[5];void* Faction;std::uint32_t State;std::uint8_t Unknown74[0x32c];void* Extra;
};
static_assert(offsetof(New_Player_TR,ReferenceVtable)==0x18);
static_assert(offsetof(New_Player_TR,Name)==0x28);
static_assert(offsetof(New_Player_TR,Index)==0x48);
static_assert(offsetof(New_Player_TR,Id)==0x4c);
static_assert(offsetof(New_Player_TR,Color)==0x50);
static_assert(offsetof(New_Player_TR,Address)==0x58);
static_assert(offsetof(New_Player_TR,Flag)==0x62);
static_assert(offsetof(New_Player_TR,Faction)==0x68);
static_assert(offsetof(New_Player_TR,State)==0x70);
static_assert(offsetof(New_Player_TR,Extra)==0x3a0);

}
namespace leaf {
std::int32_t Create_Player_TR(void* self,const void* name,std::uint8_t flag,std::int32_t id,std::uint32_t color,const char* faction,const void* address) {
    auto* players=static_cast<game_stl::Vector<New_Player_TR*>*>(self);
    if(id==-1) {
        id=::players::Find_Available_Id(self,::players::kPlayerCapacity);
        if(id==-1) return -1;
    }
    const auto count=static_cast<std::int32_t>(players->Last-players->First);
    for(std::int32_t i=0;i<count;++i) if(players->First[i]->Id==id) return -1;
    // Before append this owner contains only a newly initialized native player.
    // Append retains its own reference; failures after publication leave it list-owned.
    auto discard=[](New_Player_TR* p){engine::players::Delete_Player(p,1);};
    std::unique_ptr<New_Player_TR,decltype(discard)> pending(static_cast<New_Player_TR*>(engine::players::New_Named_Player(name)),discard);
    auto* player=pending.get();
    player->Id=id;player->Color=color;
    if(!faction) player->Faction=*reinterpret_cast<void**>(engine::factions::Primary().Objects.Vector);
    else { struct Text{game_stl::String Value{};Text(){game_stl::Construct_Empty(&Value);}~Text(){game_stl::Tidy(&Value);}} text;
        Assign_String_TA(&text.Value,faction,std::strlen(faction));player->Faction=Find_Named_Element_Entry((&engine::factions::Primary()),&text.Value); }
    player->Flag=flag;player->State=0;
    if(address) Copy_Word_RW(&player->Address,address);
    if(Is_Unblocked_Tactical_Owner_NA(engine::modes::Manager_Field<void,0x0>())) { player->Extra=engine::players::credits::Replace(player->Extra,player->Id); }
    // Ref-count secondary base at +0x18, slots 0/1; signature from call sites 0x140291c96, 0x140291cad and 0x140291ccb, rcx only.
    auto* reference=&player->ReferenceVtable;
    reinterpret_cast<void(*)(void*)>(player->ReferenceVtable[0])(reference);
    ::players::Append_Player(self,player);
    pending.release();
    reinterpret_cast<void(*)(void*)>(player->ReferenceVtable[1])(reference);
    const auto index=static_cast<std::int32_t>(players->Last-players->First)-1;player->Index=index;
    const auto* text=player->Name.c_str();const auto* color_name=engine::graphics::Color_Name(std::bit_cast<std::int32_t>(player->Color));
    Debug_Printf("Added player %ls to PlayerList. ID = %d, color = %s\n",text,player->Id,color_name);
    ::players::Rebuild_Index(self);return index;
}
REIMPL_REPLACE(0x140291a50,leaf::Create_Player_TR);
}

#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_kq/leaf_api_kq.hpp"
#include "game/leaf/leaf_rv/leaf_api_rv.hpp"
#include "game/leaf/leaf_te/leaf_api_te.hpp"
#include <immintrin.h>
namespace {
struct Object_Key_TR { std::uint8_t Bytes[32]; };
struct Action_Record_TR { std::int32_t Code,Delay;std::uint32_t Crc,Padding;Object_Key_TR Key; };
static_assert(offsetof(Action_Record_TR,Code)==0);
static_assert(offsetof(Action_Record_TR,Delay)==4);
static_assert(offsetof(Action_Record_TR,Crc)==8);
static_assert(offsetof(Action_Record_TR,Key)==0x10);
static_assert(sizeof(Action_Record_TR)==0x30);
struct Action_Type_TR { std::uint8_t Unknown00[0x120];game_stl::String Name; };
static_assert(offsetof(Action_Type_TR,Name)==0x120);
struct Action_Object_TR { std::uint8_t Unknown00[0x298];Action_Type_TR* Type; };
static_assert(offsetof(Action_Object_TR,Type)==0x298);
struct Action_Context_TR { std::uint8_t Unknown00[0xa0];std::uint8_t Map[0xb8];Action_Object_TR** First;std::int32_t FirstCount;std::uint8_t Unknown164[0xc];Action_Object_TR** Second;std::int32_t SecondCount; };
static_assert(offsetof(Action_Context_TR,Map)==0xa0);
static_assert(offsetof(Action_Context_TR,First)==0x158);
static_assert(offsetof(Action_Context_TR,FirstCount)==0x160);
static_assert(offsetof(Action_Context_TR,Second)==0x170);
static_assert(offsetof(Action_Context_TR,SecondCount)==0x178);
}
namespace leaf {
void Populate_Object_Actions_TR(std::uintptr_t,std::uintptr_t,void* self) {
    auto* context=static_cast<Action_Context_TR*>(self);std::int32_t category=5;
    for(int list=0;list<2;++list) for(std::int32_t i=0;i<(list?context->SecondCount:context->FirstCount);++i) {
        auto* object=(list?context->Second:context->First)[i];if(!object || !object->Type) continue;
        auto* type=object->Type;std::int32_t code=0;
        leaf::Read_Political_Control_AC(type,&code,nullptr);
        if(!code) continue;
        Object_Key_TR key;reimpl::original<void*(*)(void*,void*,std::uint64_t,std::uint32_t)>(0x1404ad4f0)(&key,type,~std::uint64_t{0},0);
        game_stl::String name;Copy_String_Construct(&name,&type->Name);const auto* text=name.c_str();
        const float scale=(0.0f);
        auto* values=static_cast<game_stl::Vector<Action_Record_TR>*>(Tree_Vector_Value_TA(context->Map,&category));
        if(static_cast<std::uint64_t>(values->End-values->First)<16) Rebuild_Key_Vector_KQ(values,16);
        std::int32_t delay=0;
        if(!list) delay=Scale_Round_Plus_Base_Entry(context->Map,scale);
        else if(scale>0) { const auto base=Get_Registry_Value10();const auto time=Get_Global_Count_As_Float_RV()*scale+0.5f;delay=static_cast<std::int32_t>(static_cast<std::uint32_t>(_mm_cvttss_si64(_mm_set_ss(time)))+static_cast<std::uint32_t>(base)); }
        else if(scale==-1.0f) delay=-1;
        Action_Record_TR record;record.Code=code;record.Delay=delay;Copy_Object_Key_Record_Entry(&record.Key,&key);
        record.Crc=text?crc32_bytes_Entry(text,static_cast<std::uint32_t>(std::strlen(text)),0):0;
        if(values->Last==values->End) Insert_Key_Triple_TE(values,values->Last,&record);
        else { auto* target=values->Last;target->Code=record.Code;target->Delay=record.Delay;target->Crc=record.Crc;Copy_Object_Key_Record_Entry(&target->Key,&record.Key);++values->Last; }
        Clear_Object_Key_Record(&record.Key);game_stl::Tidy(&name);Clear_Object_Key_Record(&key);
        if(++category>12) return;
    }
}
REIMPL_REPLACE(0x1403f5980,leaf::Populate_Object_Actions_TR);
}

#include "game/leaf/leaf_bq/leaf_api_bq.hpp"

#include "game/leaf/leaf_ce/leaf_api_ce.hpp"

#include "game/leaf/leaf_im/leaf_api_im.hpp"

#include "game/leaf/leaf_kw/leaf_api_kw.hpp"

#include "game/leaf/leaf_lu/leaf_api_lu.hpp"

#include "game/leaf/leaf_nt/leaf_api_nt.hpp"

#include "game/leaf/leaf_od/leaf_api_od.hpp"

#include "game/leaf/leaf_ow/leaf_api_ow.hpp"

#include "game/leaf/leaf_su/leaf_api_su.hpp"

#include "game/leaf/leaf_sw/leaf_api_sw.hpp"

namespace {
struct Texture_Record_TR { std::uint8_t Bytes[0x90]; };
struct Draw_Part_TR { void** Vtable;std::uint8_t Bytes[0x38]; };
static_assert(offsetof(Draw_Part_TR,Vtable)==0);
static_assert(sizeof(Draw_Part_TR)==0x40);
struct Child_Part_TR { std::uint8_t Unknown00[8];Draw_Part_TR Part;std::uint8_t Unknown48[0x50];game_stl::Vector<Width_TR> Dummy; };
struct Child_Render_Record_TR { std::uint8_t Unknown00[0x48];void* Item; };
static_assert(offsetof(Child_Render_Record_TR,Item)==0x48);
static_assert(sizeof(Child_Render_Record_TR)==0x50);
struct Child_Render_TR { std::uint8_t Unknown00[8];void** PartVtable;std::uint8_t Unknown10[0x88];game_stl::Vector<Child_Render_Record_TR> Records; };
static_assert(offsetof(Child_Render_TR,PartVtable)==8);
static_assert(offsetof(Child_Render_TR,Records)==0x98);
struct Frame_Template_TR { std::uint8_t Unknown00[0xb8];float X,Y; };
static_assert(offsetof(Frame_Template_TR,X)==0xb8);
static_assert(offsetof(Frame_Template_TR,Y)==0xbc);
struct Frame_TR {
    std::uint8_t Unknown00[0x10];game_stl::String Name;std::uint8_t Unknown30[0x14];float X,Y,Width,Height;
    std::uint8_t Unknown54[0x2c];Frame_Template_TR* Template;std::uint8_t Unknown88[0x18];float Bottom;
    std::uint32_t Unknowna4;Child_Render_TR** Children;std::uint8_t Unknownb0[0x34];float Margin;
    std::uint8_t Unknowne8[8];game_stl::Vector<Texture_Record_TR> Textures;Draw_Part_TR First,Second;
    std::uint8_t Unknown188[0x10];std::int32_t ChildCount;
};
static_assert(offsetof(Frame_TR,Name)==0x10);
static_assert(offsetof(Frame_TR,X)==0x44);
static_assert(offsetof(Frame_TR,Y)==0x48);
static_assert(offsetof(Frame_TR,Width)==0x4c);
static_assert(offsetof(Frame_TR,Height)==0x50);
static_assert(offsetof(Frame_TR,Template)==0x80);
static_assert(offsetof(Frame_TR,Bottom)==0xa0);
static_assert(offsetof(Frame_TR,Children)==0xa8);
static_assert(offsetof(Frame_TR,Margin)==0xe4);
static_assert(offsetof(Frame_TR,Textures)==0xf0);
static_assert(offsetof(Frame_TR,First)==0x108);
static_assert(offsetof(Frame_TR,Second)==0x148);
static_assert(offsetof(Frame_TR,ChildCount)==0x198);

}
namespace leaf {
void Build_Listbox_Frame_TR(void* self) {
    auto* frame=static_cast<Frame_TR*>(self);
    auto manager=[] { return engine::ui::Primary_UI_Scene<void*>(); };
    for(std::int32_t i=0;i<static_cast<std::int32_t>(frame->Textures.Last-frame->Textures.First);++i) Remove_From_Six_Render_Lists_CE(manager(),frame->Textures.First+i);
    Resize_Texture_Rects_SW(&frame->Textures,0);
    for(std::int32_t i=0;i<frame->ChildCount;++i) {
        auto* child=frame->Children[i];
        // signature from call site 0x1401cca0b: rcx child's +8 base, rax pointer result (slot 18).
        if(reinterpret_cast<void*(*)(void*)>(child->PartVtable[18])(&child->PartVtable)) Remove_From_Six_Render_Lists_CE(manager(),&frame->Children[i]->PartVtable);
        for(std::uint32_t j=0;j<static_cast<std::uint64_t>(frame->Children[i]->Records.Last-frame->Children[i]->Records.First);++j) Remove_From_Six_Render_Lists_CE(manager(),frame->Children[i]->Records.First[j].Item);
    }
    Remove_From_Six_Render_Lists_CE(manager(),&frame->First);Remove_From_Six_Render_Lists_CE(manager(),&frame->Second);
    auto* gui=reinterpret_cast<engine::ui::Dialog*>(frame->Template)->Owner;auto* texture=*reinterpret_cast<void**>(static_cast<unsigned char*>(gui)+0xb0);std::uint32_t rectangle[4]{};
    float screen_width=1024.0f,screen_height=768.0f;
    if(engine::ui::Layout_Mode()) { screen_width=static_cast<float>(Read_First_Of_Zeroed_Pair());if(engine::ui::Layout_Mode()) screen_height=static_cast<float>(Read_Second_Of_Zeroed_Pair()); }
    const float original_width=frame->Width;const float original_height=frame->Height;
    const float x=frame->Template->X+frame->X,y=frame->Template->Y+frame->Y;
    const float right=original_width+x,bottom=original_height+y;
    auto override_rect=[&](std::int32_t id) { Read_Override_Values_KW(gui,&frame->Name,id,rectangle); };
    auto append=[&](float left,float top,float width,float height) {
        Texture_Record_TR temporary;
        auto* value=Construct_Texture_Rect_OW(&temporary,left,top,width,height,texture);
        try{if(frame->Textures.Last==frame->Textures.End) Insert_TextureRect_SU(&frame->Textures,frame->Textures.Last,value);
        else { TextureRectClass_Copy_NT(frame->Textures.Last,value);++frame->Textures.Last; }
        }catch(...){Destroy_Texture_Rectangle_OD(&temporary);throw;}
        Destroy_Texture_Rectangle_OD(&temporary);
        Set_Texture_Pixel_Rect_BQ(frame->Textures.Last-1,rectangle[0],rectangle[1],rectangle[2],rectangle[3]);
    };
    override_rect(0x4d);append(x,y,original_width,original_height);
    override_rect(0x4b);const float iw=1.0f/screen_width,ih=1.0f/screen_height;
    append(x,y,static_cast<float>(rectangle[2])*iw,static_cast<float>(rectangle[3])*ih);
    const float top_left_x=static_cast<float>(rectangle[2])*iw+x,top_left_y=static_cast<float>(rectangle[3])*ih+y;
    override_rect(0x46);float h=static_cast<float>(rectangle[3])*ih;
    append(x,bottom-h,static_cast<float>(rectangle[2])*iw,h);
    const float bottom_left_x=static_cast<float>(rectangle[2])*iw+x,bottom_left_y=bottom-static_cast<float>(rectangle[3])*ih;
    override_rect(0x47);h=static_cast<float>(rectangle[3])*ih;float w=static_cast<float>(rectangle[2])*iw;
    append(right-w,bottom-h,w,h);
    const float bottom_right_x=right-static_cast<float>(rectangle[2])*iw,bottom_right_y=bottom-static_cast<float>(rectangle[3])*ih;
    override_rect(0x4c);w=static_cast<float>(rectangle[2])*iw;
    append(right-w,y,w,static_cast<float>(rectangle[3])*ih);
    const float top_right_x=right-static_cast<float>(rectangle[2])*iw,top_right_y=static_cast<float>(rectangle[3])*ih+y;
    override_rect(0x4a);append(top_left_x,y,top_right_x-top_left_x,static_cast<float>(rectangle[3])*ih);TextureRect_Align_Right_NY(frame->Textures.Last-1,top_right_x);
    override_rect(0x45);h=static_cast<float>(rectangle[3])*ih;append(bottom_left_x,bottom-h,bottom_right_x-bottom_left_x,h);TextureRect_Align_Right_NY(frame->Textures.Last-1,bottom_right_x);
    override_rect(0x48);append(x,top_left_y,static_cast<float>(rectangle[2])*iw,bottom_left_y-top_left_y);TextureRect_Align_Bottom_NY(frame->Textures.Last-1,bottom_left_y);
    override_rect(0x49);w=static_cast<float>(rectangle[2])*iw;append(right-w,top_right_y,w,bottom_right_y-top_right_y);TextureRect_Align_Bottom_NY(frame->Textures.Last-1,bottom_right_y);
    for(std::int32_t i=0;i<static_cast<std::int32_t>(frame->Textures.Last-frame->Textures.First);++i){auto* scene=static_cast<engine::graphics::Scene2D*>(manager());foundation::append_trivial_vector(&scene->Layers[4],static_cast<void*>(frame->Textures.First+i));reinterpret_cast<engine::graphics::Texture_Rect*>(frame->Textures.First+i)->Base.Owner=scene;}
    auto set_part=[&](Draw_Part_TR* part,const float* colors) {
        std::uint8_t primitive[0xf0];float color[5];auto** table=part->Vtable;
        auto* value=Construct_Draw_Primitive_LU(primitive,frame->Margin*0.5f+x,0,original_width-frame->Margin,frame->Bottom);
        // signature from call sites 0x1401cd3ff / 0x1401cd49a: rcx part, rdx primitive; slot 1, ignored return.
        reinterpret_cast<void(*)(void*,void*)>(table[1])(part,value);Destroy_Draw_Primitive_LU(primitive);
        table=part->Vtable;
        auto* rgba=engine::graphics::Color_Set<void*(*)(void*,float,float,float,float)>(color,colors[0],colors[1],colors[2],0.0f);
        // signature from call sites 0x1401cd444 / 0x1401cd4df: rcx part, rdx color; slot 5, ignored return.
        reinterpret_cast<void(*)(void*,void*)>(table[5])(part,rgba);
    };
    set_part(&frame->First,engine::graphics::Global_Color_Data(engine::graphics::Global_Color::Frame_Primary));set_part(&frame->Second,engine::graphics::Global_Color_Data(engine::graphics::Global_Color::Frame_Secondary));
}
void Rebuild_Frame_Textures_TR(void* self){engine::ui::Rebuild_Listbox(self);}
REIMPL_REPLACE(0x1401cc8f0,leaf::Rebuild_Frame_Textures_TR);
}

#include "game/leaf/leaf_ap/leaf_api_ap.hpp"

#include "game/leaf/leaf_pt/leaf_api_pt.hpp"

#include "game/leaf/leaf_sd/leaf_api_sd.hpp"

namespace {
#pragma pack(push,4)
struct Scroll_Event_TR { std::int32_t Type;std::uint32_t Padding;game_stl::String Name;std::uint8_t Flag;std::uint8_t Padding29[3];std::uint64_t Value2c;std::uint32_t Value34;float Progress;std::uint32_t Value3c;game_stl::WString Text;std::uint64_t Tail[2]; };
#pragma pack(pop)
static_assert(offsetof(Scroll_Event_TR,Type)==0);
static_assert(offsetof(Scroll_Event_TR,Name)==8);
static_assert(offsetof(Scroll_Event_TR,Flag)==0x28);
static_assert(offsetof(Scroll_Event_TR,Value2c)==0x2c);
static_assert(offsetof(Scroll_Event_TR,Value34)==0x34);
static_assert(offsetof(Scroll_Event_TR,Progress)==0x38);
static_assert(offsetof(Scroll_Event_TR,Value3c)==0x3c);
static_assert(offsetof(Scroll_Event_TR,Text)==0x40);
static_assert(offsetof(Scroll_Event_TR,Tail)==0x60);
static_assert(sizeof(Scroll_Event_TR)==0x70);
struct Scroll_Point_TR { std::uint32_t Unknown00;float X,Y; };
static_assert(offsetof(Scroll_Point_TR,X)==4);
static_assert(offsetof(Scroll_Point_TR,Y)==8);
struct Scrollbar_TR {
    std::uint8_t Unknown00[0x10];game_stl::String Name;std::uint8_t Unknown30[0x48];std::uint8_t Visible,Enabled;
    std::uint8_t Unknown7a[6];void** Callbacks;std::uint8_t Unknown88[8];std::uint8_t Mode;
    std::uint8_t Unknown91[7];std::uint8_t Dragging;std::uint8_t Unknown99[3];float Progress,Range;
    std::uint8_t Active;std::uint8_t Unknowna5[3];std::int32_t Repeat;
    std::uint8_t Unknownac[8];float Offset;std::uint8_t Unknownb8[4];float Height;
    std::uint8_t Unknownc0[0x38];Texture_Record_TR Thumb;std::uint8_t Unknown188[0x120];Texture_Record_TR Up,Down;
    std::uint8_t Unknown3c8[0x60];std::uint32_t NormalUp[4],PressedUp[4];std::uint8_t Unknown448[0x10];
    std::uint32_t NormalDown[4],PressedDown[4];std::uint8_t Unknown478[0x70];float UpBounds[4],DownBounds[4];
};
static_assert(offsetof(Scrollbar_TR,Name)==0x10);
static_assert(offsetof(Scrollbar_TR,Visible)==0x78);
static_assert(offsetof(Scrollbar_TR,Enabled)==0x79);
static_assert(offsetof(Scrollbar_TR,Callbacks)==0x80);
static_assert(offsetof(Scrollbar_TR,Mode)==0x90);
static_assert(offsetof(Scrollbar_TR,Dragging)==0x98);
static_assert(offsetof(Scrollbar_TR,Progress)==0x9c);
static_assert(offsetof(Scrollbar_TR,Range)==0xa0);
static_assert(offsetof(Scrollbar_TR,Active)==0xa4);
static_assert(offsetof(Scrollbar_TR,Repeat)==0xa8);
static_assert(offsetof(Scrollbar_TR,Offset)==0xb4);
static_assert(offsetof(Scrollbar_TR,Height)==0xbc);
static_assert(offsetof(Scrollbar_TR,Thumb)==0xf8);
static_assert(offsetof(Scrollbar_TR,Up)==0x2a8);
static_assert(offsetof(Scrollbar_TR,Down)==0x338);
static_assert(offsetof(Scrollbar_TR,NormalUp)==0x428);
static_assert(offsetof(Scrollbar_TR,PressedUp)==0x438);
static_assert(offsetof(Scrollbar_TR,NormalDown)==0x458);
static_assert(offsetof(Scrollbar_TR,PressedDown)==0x468);
static_assert(offsetof(Scrollbar_TR,UpBounds)==0x4e8);
static_assert(offsetof(Scrollbar_TR,DownBounds)==0x4f8);

float Scroll_Value_TR(void* part,std::size_t slot) {
    // signature from call sites 0x1401d87ec..0x1401d886f and 0x1401d8a24..0x1401d8a4c: rcx texture part only, xmm0 float; slots 14-17.
    return reinterpret_cast<float(*)(void*)>((*static_cast<void***>(part))[slot])(part);
}
void Scroll_Set_TR(void* part,void** table,float x,float y) {
    // signature from call sites 0x1401d887b / 0x1401d8b2d / 0x1401d8d58: rcx part, xmm1 x, xmm2 y; slot 2.
    reinterpret_cast<void(*)(void*,float,float)>(table[2])(part,x,y);
}
void Notify_Scroll_TR(Scrollbar_TR* scrollbar) {
    scrollbar->Progress=leaf::Scroll_Progress_PT(scrollbar);
    Scroll_Event_TR event;engine::ui::Control_Message_Guard owned(event.Name,event.Text);event.Type=4;event.Name.Pointer=nullptr;event.Name.Size=0;event.Name.Capacity=15;
    event.Flag=0;event.Value2c=0;event.Value34=0;event.Progress=0;event.Value3c=0;Empty_Wide_TR(&event.Text);event.Tail[0]=0;event.Tail[1]=0;
    leaf::Assign_String_TA(&event.Name,scrollbar->Name.c_str(),scrollbar->Name.Size);event.Progress=scrollbar->Progress;event.Flag=0;
    // signature from call sites 0x1401d890c / 0x1401d8bbe / 0x1401d8de9: rcx event, function table at self+0x80, entry 29; ignored return.
    engine::ui::Notify_Control(scrollbar->Callbacks,&event);
}

}
namespace leaf {
void Update_Scrollbar_Pointer_TR(void* self,void* input) {
    Save_Current_Dword_SD(self);auto* scrollbar=static_cast<Scrollbar_TR*>(self);auto* point=static_cast<Scroll_Point_TR*>(input);
    if(!scrollbar->Visible || !scrollbar->Enabled) return;
    if(scrollbar->Repeat>=0) scrollbar->Repeat=static_cast<std::int32_t>(static_cast<std::uint32_t>(scrollbar->Repeat)+1);
    auto set_rect=[](void* object,const std::uint32_t* rectangle) { Set_Texture_Pixel_Rect_BQ(object,rectangle[0],rectangle[1],rectangle[2],rectangle[3]); };
    if(scrollbar->Mode==1 && scrollbar->Dragging) {
        float value=point->Y-scrollbar->Offset;value-=Scroll_Value_TR(&scrollbar->Thumb,17)*0.5f;
        if(!(value>0)) value=0;
        const float limit=scrollbar->Height-Scroll_Value_TR(&scrollbar->Thumb,17);
        if(value>=limit) value=scrollbar->Height-Scroll_Value_TR(&scrollbar->Thumb,17);
        const float origin=Scroll_Value_TR(&scrollbar->Up,15)+scrollbar->Offset;value+=origin;
        const float old=Scroll_Value_TR(&scrollbar->Thumb,15);
        if(!(old<value) && !(old>value)) return; // UCOMISS JE also returns on unordered.
        auto** table=*reinterpret_cast<void***>(&scrollbar->Thumb);const float x=Scroll_Value_TR(&scrollbar->Thumb,14);
        Scroll_Set_TR(&scrollbar->Thumb,table,x,value);Notify_Scroll_TR(scrollbar);return;
    }
    if(scrollbar->Active!=1) { set_rect(&scrollbar->Up,scrollbar->NormalUp);set_rect(&scrollbar->Down,scrollbar->NormalDown);return; }
    float top=Scroll_Value_TR(&scrollbar->Thumb,15);top-=Scroll_Value_TR(&scrollbar->Up,15);
    const float width=Scroll_Value_TR(&scrollbar->Thumb,16),height=Scroll_Value_TR(&scrollbar->Thumb,17);
    const bool inside=point->X>=0 && point->Y>=top && !(point->X>width) && !(point->Y>height+top);
    if(!inside) {
        const bool up=leaf::Point_In_Rect_Inclusive_U(self,&point->X,scrollbar->UpBounds)==1;
        bool down=false;
        if(!up) down=leaf::Point_In_Rect_Inclusive_U(self,&point->X,scrollbar->DownBounds)==1;
        if(up || down) {
            if(scrollbar->Repeat<0) { if(up) { set_rect(&scrollbar->Up,scrollbar->PressedUp);set_rect(&scrollbar->Down,scrollbar->NormalDown);return; }set_rect(&scrollbar->Down,scrollbar->PressedDown); }
            else if(scrollbar->Repeat>10 && (scrollbar->Repeat&1)) {
                auto** table=*reinterpret_cast<void***>(&scrollbar->Thumb);
                float value=up?scrollbar->Progress-1.0f/(scrollbar->Range-1.0f):1.0f/(scrollbar->Range-1.0f)+scrollbar->Progress;
                value=value>0?value:0;value=value<1?value:1;scrollbar->Progress=value;
                const float y=Scaled_Offset_B(scrollbar);const float x=Scroll_Value_TR(&scrollbar->Thumb,14);Scroll_Set_TR(&scrollbar->Thumb,table,x,y);Notify_Scroll_TR(scrollbar);
            }
            if(down) { set_rect(&scrollbar->Up,scrollbar->NormalUp);return; }
            set_rect(&scrollbar->Down,scrollbar->NormalDown);return;
        }
    }
    set_rect(&scrollbar->Up,scrollbar->NormalUp);set_rect(&scrollbar->Down,scrollbar->NormalDown);
}
REIMPL_REPLACE(0x1401d8760,leaf::Update_Scrollbar_Pointer_TR);
}

#include "game/leaf/leaf_bp/leaf_api_bp.hpp"

#include "game/leaf/leaf_jm/leaf_api_jm.hpp"

#include "game/leaf/leaf_pr/leaf_api_pr.hpp"

#include "game/leaf/leaf_sv/leaf_api_sv.hpp"

#include <vector>
namespace {
struct Avoidance_Node_TR { Avoidance_Node_TR* Next;Avoidance_Node_TR* Previous;std::int32_t Id;std::uint32_t Padding;game_stl::Vector<std::int32_t> Ids; };
static_assert(offsetof(Avoidance_Node_TR,Previous)==8);
static_assert(offsetof(Avoidance_Node_TR,Id)==0x10);
static_assert(offsetof(Avoidance_Node_TR,Ids)==0x18);
struct Avoidance_TR { std::uint8_t Unknown00[0x80];Avoidance_Node_TR* Head;std::uint64_t Size;Avoidance_Node_TR** Buckets;std::uint8_t Unknown98[0x10];std::uint64_t Mask; };
static_assert(offsetof(Avoidance_TR,Head)==0x80);
static_assert(offsetof(Avoidance_TR,Buckets)==0x90);
static_assert(offsetof(Avoidance_TR,Mask)==0xa8);
struct Avoidance_Type_TR { std::uint8_t Unknown00[0x1688];std::uint32_t Category; };
static_assert(offsetof(Avoidance_Type_TR,Category)==0x1688);
struct Avoidance_Object_TR { void** Vtable;std::uint8_t Unknown08[0x48];std::int32_t Id;std::uint8_t Unknown54[0x24];Point_TR Position;std::uint8_t Unknown84[0x214];Avoidance_Type_TR* Type;std::uint8_t Unknown2a0[0x10];Avoidance_Object_TR* Alternate; };
static_assert(offsetof(Avoidance_Object_TR,Vtable)==0);
static_assert(offsetof(Avoidance_Object_TR,Id)==0x50);
static_assert(offsetof(Avoidance_Object_TR,Position)==0x78);
static_assert(offsetof(Avoidance_Object_TR,Type)==0x298);
static_assert(offsetof(Avoidance_Object_TR,Alternate)==0x2b0);
}
namespace leaf {
float* Compute_Obstacle_Steering_TR(void* self,float* output,const float* direction,void* owner) {
    auto zero=[&]() { output[0]=0;output[1]=0;output[2]=0;return output; };
    auto* object=static_cast<Avoidance_Object_TR*>(owner);if(!object) return zero();
    // signature from call site 0x140509899: rcx object, edx interface index 1, pointer rax.
    void* object_interface=reinterpret_cast<void*(*)(void*,std::uint32_t)>(object->Vtable[2])(object,1);
    bool alternate=false;auto* key_object=object;
    if(object_interface) {
        // signature from call site 0x1405098a7: rcx interface, rdx slot-table scratch, al predicate; slot 69.
        if(reinterpret_cast<bool(*)(void*)>((*static_cast<void***>(object_interface))[69])(object_interface) && object->Alternate) { alternate=true;key_object=object->Alternate; }
    }
    auto* map=static_cast<Avoidance_TR*>(self);const auto id=key_object->Id;
    const auto seed=(static_cast<std::uint32_t>(id)^0xdeadbeef)&0x7fffffff;
    const auto mixed=static_cast<std::int32_t>((seed%0x1f31d)*0x41a7-(seed/0x1f31d)*0xb14);
    const auto hash=mixed<0?static_cast<std::int32_t>(static_cast<std::uint32_t>(mixed)+0x7fffffff):mixed;
    const auto bucket=static_cast<std::uint64_t>(static_cast<std::int64_t>(hash))&map->Mask;
    auto* node=map->Buckets[2*bucket+1];if(node==map->Head) return zero();
    while(id<node->Id) { if(node==map->Buckets[2*bucket]) return zero();node=node->Previous; }
    if(node->Id<id || !node || node==map->Head) return zero();
    // Only the count of accepted weights is used after ranking.
    std::vector<Point_TR> candidates;
    float best_weight=-1;Point_TR best{};std::uint32_t best_index=0;
    for(std::uint32_t i=0;i<static_cast<std::uint64_t>(node->Ids.Last-node->Ids.First);++i) {
        void* obstacle=Find_Int_Keyed_Value_JM(self,static_cast<std::uint32_t>(node->Ids.First[i]));if(!obstacle) continue;
        // signature from call site 0x140509a5d: rcx obstacle, rdx slot-table scratch, xmm0 weight; slot 6.
        const float weight=reinterpret_cast<float(*)(void*)>((*static_cast<void***>(obstacle))[6])(obstacle);
        struct Steering_Result_TR { Point_TR Vector;std::uint32_t Padding; } steering_result;
        static_assert(sizeof(Steering_Result_TR)==0x10);auto& steering=steering_result.Vector;
        // signature from call site 0x140509a7a: rcx obstacle, rdx output, r8 object, r9 direction; slot 7.
        reinterpret_cast<void(*)(void*,Point_TR*,void*,const float*)>((*static_cast<void***>(obstacle))[7])(obstacle,&steering,object,direction);
        Point_TR normalized=steering;Normalize_Vector3_Fast_BP(&normalized);
        Point_TR start=object->Position;Point_TR end{start.X+normalized.X*25.0f,start.Y+normalized.Y*25.0f,start.Z+normalized.Z*25.0f};
        std::uint32_t result=0;const auto category=object->Type->Category;
        auto query=[&] { auto* manager=reimpl::original<void*(*)()>(0x1403b7cb0)();return reimpl::original<bool(*)(void*,const Point_TR*,const Point_TR*,std::uint32_t,std::uint32_t*)>(0x1405a4c10)(manager,&start,&end,category,&result); };
        if(!query()) continue;
        normalized={steering.X+direction[0],steering.Y+direction[1],steering.Z+direction[2]};
        end={start.X+normalized.X*25.0f,start.Y+normalized.Y*25.0f,start.Z+normalized.Z*25.0f};if(!query()) continue;
        candidates.push_back(steering);
        bool replace=weight>best_weight;
        if(weight==best_weight) {
            const float magnitude=foundation::Square_Root((steering.Y*steering.Y+steering.X*steering.X)+steering.Z*steering.Z);
            const float best_magnitude=foundation::Square_Root((best.X*best.X+best.Y*best.Y)+best.Z*best.Z);replace=magnitude>best_magnitude;
        }
        if(replace) { best=steering;best_weight=weight;best_index=i; }
    }
    Point_TR sum=best;
    for(std::size_t i=0;i<candidates.size();++i) {
        // The native comparison uses the original obstacle index, even after filtering.
        if(i==best_index) continue;
        const auto& v=candidates[i];
        const float dot=(best.Y*v.Y+best.X*v.X)+best.Z*v.Z;
        if(dot>=-0.5f) { sum.X+=v.X;sum.Y+=v.Y;sum.Z+=v.Z; }
    }
    if(alternate) { Point_TR result;auto* extra=Compute_Avoidance_PR(&result.X,object,direction,key_object,1.0f);sum.X+=extra[0];sum.Y+=extra[1];sum.Z+=extra[2]; }
    output[0]=sum.X;output[1]=sum.Y;output[2]=sum.Z;return output;
}
REIMPL_REPLACE(0x140509810,leaf::Compute_Obstacle_Steering_TR);
}
