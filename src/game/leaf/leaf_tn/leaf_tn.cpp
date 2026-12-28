#include "game/factions/database_runtime.hpp"
#include "game/ui/staging_menu.hpp"
#include "game/ui/battle_summary.hpp"
#include "game/ui/dialog_activity.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/foundation/integer_parsing.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/gameobject/go_c/go_c.hpp"
#include "game/statics/static_templates.hpp"
#include "game/gameobject/go_d/go_d.hpp"
#include "game/foundation/trivial_hash_cleanup.hpp"
#include "game/foundation/scalar_one.hpp"
#include "game/saves/metadata_storage.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/foundation/campaign_database.hpp"
#include "game/factions/database_runtime.hpp"
#include "game/ui/radio.hpp"
#include "game/ai/diagnostics.hpp"
#include "game/config/game_constants.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/simulation/auto_resolve.hpp"
#include "game/simulation/random_state.hpp"
#include "game/lua/script/value_lifetime.hpp"
#include "game/leaf/leaf_jz/leaf_api_jz.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/lua/script/search_paths.hpp"
#include "game/foundation/fixed_enums.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/modes/manager.hpp"
#include "game/signals/runtime.hpp"
#include "game/signals/dispatcher_resources.hpp"
#include "game/events/queue.hpp"
#include "game/platform/steam_lobby.hpp"
#include "game/platform/steam_persona.hpp"
#include "game/ui/frame_control.hpp"
#include "game/ui/gadget.hpp"
#include "game/ui/ui_scenes.hpp"
#include "game/story/tutorial_state.hpp"
#include "game/render/draw_text.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "game/foundation/string_case.hpp"
#include "game/foundation/trigonometry.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/profile/player_profile.hpp"
#include "game/render/cubic_spline.hpp"
#include "game/render/terrain_overlay.hpp"
#include "game/render/transform_state.hpp"
#include "game/render/atlas_index.hpp"
#include "game/net/primary_network.hpp"
#include "game/threading/thread_identity.hpp"
#include "game/timing/clock.hpp"
#include "game/net/packet_filter.hpp"
#include "game/net/packet_pool.hpp"
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/ui/named_control.hpp"
#include "game/behaviors/behavior.hpp"
#include "game/leaf/leaf_tn/leaf_api_tn.hpp"
#include "game/leaf/leaf_sy/leaf_api_sy.hpp"
#include "game/leaf/leaf_st/leaf_api_st.hpp"
#include "game/leaf/leaf_cz/leaf_api_cz.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_ll/leaf_api_ll.hpp"
#include "game/leaf/leaf_is/leaf_api_is.hpp"
#include "game/leaf/leaf_lt/leaf_api_lt.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_ti/leaf_api_ti.hpp"
#include "game/leaf/leaf_kq/leaf_api_kq.hpp"
#include "game/leaf/leaf_f/leaf_f.hpp"
#include "game/leaf/leaf_oz/leaf_api_oz.hpp"
#include "game/leaf/leaf_te/leaf_api_te.hpp"
#include "game/lua/script/lua_script.hpp"
#include "game/statics/msvc_stl.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>
#include "game/leaf/leaf_cc/leaf_api_cc.hpp"
#include <bit>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_kj/leaf_api_kj.hpp"
#include "game/leaf/leaf_kl/leaf_api_kl.hpp"
#include "game/leaf/leaf_qe/leaf_api_qe.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_sl/leaf_api_sl.hpp"
#include "game/leaf/leaf_su/leaf_api_su.hpp"
#include "game/leaf/leaf_sx/leaf_api_sx.hpp"
#include "game/leaf/leaf_td/leaf_api_td.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"

namespace {
// GUI gadget common fields, as copied by the two Clone slots below.
struct Gadget_TN {
    void* Vtable; std::uint32_t Id; std::uint8_t Pad0c[4];
    game_stl::String Name;
    std::uint32_t Flags; std::uint32_t Rectangle[4];
    std::uint32_t Value44, Value48, Value4c, Value50;
    std::uint8_t Pad54[4]; game_stl::WString Text;
    std::uint8_t Pad78[0x20];
};
static_assert(offsetof(Gadget_TN, Id)==8);
static_assert(offsetof(Gadget_TN, Name)==0x10);
static_assert(offsetof(Gadget_TN, Flags)==0x30);
static_assert(offsetof(Gadget_TN, Rectangle)==0x34);
static_assert(offsetof(Gadget_TN, Value44)==0x44);
static_assert(offsetof(Gadget_TN, Value48)==0x48);
static_assert(offsetof(Gadget_TN, Value4c)==0x4c);
static_assert(offsetof(Gadget_TN, Value50)==0x50);
static_assert(offsetof(Gadget_TN, Text)==0x58);
static_assert(sizeof(Gadget_TN)==0x98);
struct Frame_TN { Gadget_TN Base; game_stl::Vector<void*> Items; };
static_assert(offsetof(Frame_TN, Items)==0x98);
static_assert(sizeof(Frame_TN)==0xb0);
struct Radio_TN {
    Gadget_TN Base; std::uint8_t State; std::uint8_t Pad99[3];
    std::uint32_t Value; std::uint8_t Checked; std::uint8_t Pada1[7];
    std::uint8_t Texture[0x90]; std::uint8_t DrawText[0xc8];
    game_stl::Vector<void*> Items; std::uint64_t Zero218;
    game_stl::Vector<void*> OtherItems; std::uint64_t Zero238;
};
static_assert(offsetof(Radio_TN, State)==0x98);
static_assert(offsetof(Radio_TN, Value)==0x9c);
static_assert(offsetof(Radio_TN, Checked)==0xa0);
static_assert(offsetof(Radio_TN, Texture)==0xa8);
static_assert(offsetof(Radio_TN, DrawText)==0x138);
static_assert(offsetof(Radio_TN, Items)==0x200);
static_assert(offsetof(Radio_TN, Zero218)==0x218);
static_assert(offsetof(Radio_TN, OtherItems)==0x220);
static_assert(offsetof(Radio_TN, Zero238)==0x238);
static_assert(sizeof(Radio_TN)==0x240);
void Copy_Gadget_TN(Gadget_TN* dest,const Gadget_TN* source) {engine::ui::Copy_Gadget_Fields(dest,source);}
struct Widget_Event_TN { std::uint8_t Pad[0xa8]; std::uint32_t Code; };
static_assert(offsetof(Widget_Event_TN, Code)==0xa8);
struct Player_TN { std::uint8_t Pad[0x62]; std::uint8_t Disabled; std::uint8_t Pad63[0x2fd]; void* Source; };
static_assert(offsetof(Player_TN, Disabled)==0x62);
static_assert(offsetof(Player_TN, Source)==0x360);
struct Evaluator_TN { std::uint8_t Pad[0x98]; Player_TN* Player; };
static_assert(offsetof(Evaluator_TN, Player)==0x98);
struct Child_TN { std::uint8_t Pad[0x40]; struct Holder_TN* Holder; };
static_assert(offsetof(Child_TN, Holder)==0x40);
struct Holder_TN { std::uint8_t Pad[0x190]; std::uint8_t Resource[0x90]; };
static_assert(offsetof(Holder_TN, Resource)==0x190);
struct Boolean_Owner_TN { std::uint8_t Pad[0x68]; std::uint8_t First, Unused, Second; };
static_assert(offsetof(Boolean_Owner_TN, First)==0x68);
static_assert(offsetof(Boolean_Owner_TN, Second)==0x6a);
struct Boolean_Value_TN { void** Vtable; std::uint32_t References; std::uint8_t Pad[4]; std::uint8_t Value; };
static_assert(offsetof(Boolean_Value_TN, References)==8);
static_assert(offsetof(Boolean_Value_TN, Value)==0x10);
struct Text_Style_TN { std::uint8_t Pad[0x170]; game_stl::String Name; };
static_assert(offsetof(Text_Style_TN, Name)==0x170);
struct Text_Control_TN {
    std::uint8_t Pad[0x80]; Text_Style_TN* Style; std::uint8_t Pad88[0x6e4];
    float Width,Height,Left,Top,Right,Bottom; std::uint32_t Weight;
    std::uint8_t Pad788[8]; std::int32_t Index;
};
static_assert(offsetof(Text_Control_TN, Style)==0x80);
static_assert(offsetof(Text_Control_TN, Width)==0x76c);
static_assert(offsetof(Text_Control_TN, Height)==0x770);
static_assert(offsetof(Text_Control_TN, Left)==0x774);
static_assert(offsetof(Text_Control_TN, Top)==0x778);
static_assert(offsetof(Text_Control_TN, Right)==0x77c);
static_assert(offsetof(Text_Control_TN, Bottom)==0x780);
static_assert(offsetof(Text_Control_TN, Weight)==0x784);
static_assert(offsetof(Text_Control_TN, Index)==0x790);
}
namespace leaf {
// Callback table 0x140a23df0. Original name unknown; dispatches fleet widget events.
void Dispatch_Fleet_Widget_TN(void*,void* widget) {
    const auto code=static_cast<Widget_Event_TN*>(widget)->Code;
    if(code-0x2cbu<=0x13u) Post_Fleet_Management_Events_SY(engine::ui::Command_Bar_At<void,0x140b27f60>(),widget);
}
REIMPL_REPLACE(0x140347a20, leaf::Dispatch_Fleet_Widget_TN);
extern "C" void* Owned_Named_Method_140347a20() noexcept {return reinterpret_cast<void*>(&leaf::Dispatch_Fleet_Widget_TN);}
// GUIGadgetFrameClass clone slot, pointer at 0x14084fe50.
void* Clone_GUI_Frame_TN(void* self) {
    return engine::ui::Clone_Frame_Control(self);
}
REIMPL_REPLACE(0x1401f8f80, leaf::Clone_GUI_Frame_TN);
// GUIGadgetRadiobuttonClass clone slot, pointer at 0x140850a38.
void* Clone_GUI_Radiobutton_TN(void* self) {return engine::ui::Clone_Radio(self);}
REIMPL_REPLACE(0x1401f17b0, leaf::Clone_GUI_Radiobutton_TN);
// Space player resource evaluator slot (vtable pointer at 0x1408b4878).
bool Evaluate_Available_Player_Resource_TN(void* self,void* source,double* output) {
    auto* player=static_cast<Evaluator_TN*>(self)->Player;
    if(!player) return false;
    if(player->Source && !player->Disabled) {
        auto* child=static_cast<Child_TN*>(Find_Current_Global_Child_ST(player->Source,0));
        if(child && child->Holder) {
            *output=static_cast<double>(Get_Clamped_Available_Or_Tail_70(child->Holder->Resource)); return true;
        }
    }
    return reimpl::original<bool(*)(void*,void*,double*)>(0x1406e05f0)(self,source,output);
}
REIMPL_REPLACE(0x140667b40, leaf::Evaluate_Available_Player_Resource_TN);
// Lua callback pointer 0x1408b6eb8; LuaValue<bool,5> slots 0/1 AddRef/Release.
void* Return_Both_Flags_TN(void* self) {
    auto* value=static_cast<Boolean_Value_TN*>(game_stl::Game_New(0x18));
    if(!value) return nullptr;
    const auto* owner=static_cast<const Boolean_Owner_TN*>(self);
    engine::lua::Initialize_Bool_Header(value); value->References=0;
    value->Value=owner->First && owner->Second;
    return luascript::Return_Variable(nullptr,reinterpret_cast<luascript::LuaVar*>(value));
}
REIMPL_REPLACE(0x1406968d0, leaf::Return_Both_Flags_TN);
// Text control slot pointer 0x140864188; RDX is forwarded to the setup routine.
void Setup_Text_Rectangle_TN(void* self,void* context) {
    Setup_Text_Style_TI(self,context);
    auto* owner=atlas::Command_Bar_Texture_As<leaf_f::CachedPairOwner>();
    const float width=static_cast<float>(leaf_f::Get_Cached_Value_18(owner));
    const float height=static_cast<float>(leaf_f::Get_Cached_Value_1C(atlas::Command_Bar_Texture_As<leaf_f::CachedPairOwner>()));
    auto* control=static_cast<Text_Control_TN*>(self);
    const char* name=control->Style && control->Style->Name.Size?control->Style->Name.c_str():nullptr;
    std::uint32_t left,top,w,h;
    const bool found=Find_Name_Values_KQ(atlas::Command_Bar_As<void>(),name,&left,&top,&w,&h);
    control->Width=static_cast<float>(w); control->Height=static_cast<float>(h);
    float x=0,y=0,right=0,bottom=0;
    if(found) { x=static_cast<float>(left)/width; y=static_cast<float>(top)/height;
        bottom=control->Height/height+y; right=control->Width/width+x; }
    control->Left=x; control->Top=y; control->Right=right; control->Bottom=bottom;
    control->Weight=100; control->Index=-1;
}
REIMPL_REPLACE(0x1403543c0, leaf::Setup_Text_Rectangle_TN);
}

namespace {
struct Registered_Record_TN { void* Owned[2]; std::uint32_t Value; std::uint8_t Pad[4]; };
static_assert(offsetof(Registered_Record_TN, Value)==0x10);
static_assert(sizeof(Registered_Record_TN)==0x18);
struct Camera_TN { std::uint8_t Pad[0x30]; float X,Y; };
static_assert(offsetof(Camera_TN, X)==0x30);
static_assert(offsetof(Camera_TN, Y)==0x34);
struct Render_Args_TN { Camera_TN* View; std::uint8_t Pad[0x14]; std::uint32_t Flags; };
static_assert(offsetof(Render_Args_TN, View)==0);
static_assert(offsetof(Render_Args_TN, Flags)==0x1c);
struct Render_Owner_TN { std::uint8_t Pad[0x108]; void* Renderer; std::uint8_t Pad110[0x10]; game_stl::Vector<void*> Meshes; };
static_assert(offsetof(Render_Owner_TN, Renderer)==0x108);
static_assert(offsetof(Render_Owner_TN, Meshes)==0x120);
struct Manager_Record_TN { std::uint8_t Pad[0x34]; std::uint32_t Id; };
static_assert(offsetof(Manager_Record_TN, Id)==0x34);
struct Manager_Owner_TN { std::uint8_t Pad[8]; Manager_Record_TN* Record; };
static_assert(offsetof(Manager_Owner_TN, Record)==8);
struct Matrix_TN { float Values[12]; };
static_assert(sizeof(Matrix_TN)==0x30);
struct Attachment_TN { std::uint8_t Pad[0x164]; Matrix_TN Current,Previous; };
static_assert(offsetof(Attachment_TN, Current)==0x164);
static_assert(offsetof(Attachment_TN, Previous)==0x194);
struct Draw_Properties_TN { std::uint8_t Pad[0x448]; float Extra,Weight,Blend; };
static_assert(offsetof(Draw_Properties_TN, Extra)==0x448);
static_assert(offsetof(Draw_Properties_TN, Weight)==0x44c);
static_assert(offsetof(Draw_Properties_TN, Blend)==0x450);
struct Draw_Object_TN {
    std::uint8_t Pad[0x78]; float Position[3]; std::uint8_t Pad84[8]; float Angle;
    std::uint8_t Pad90[0x18]; Attachment_TN* Attachment; std::uint8_t Padb0[0x198];
    Matrix_TN Fallback; std::uint8_t Pad278[0x20]; Draw_Properties_TN* Properties;
};
static_assert(offsetof(Draw_Object_TN, Position)==0x78);
static_assert(offsetof(Draw_Object_TN, Angle)==0x8c);
static_assert(offsetof(Draw_Object_TN, Attachment)==0xa8);
static_assert(offsetof(Draw_Object_TN, Fallback)==0x248);
static_assert(offsetof(Draw_Object_TN, Properties)==0x298);
}
namespace leaf {
// Original name unknown: assign a vector of 24-byte registered-text records.
void Assign_Registered_Records_TN(void* self,const void* first,const void* last) {
    auto* vector=static_cast<game_stl::Vector<Registered_Record_TN>*>(self);
    auto* source=static_cast<const Registered_Record_TN*>(first);
    auto* finish=static_cast<const Registered_Record_TN*>(last);
    const auto count=static_cast<std::uint64_t>(finish-source);
    auto old=vector->size(); auto* destination=vector->First;
    if(count>old) {
        if(count>vector->capacity()) { Reset_Owned24_Capacity_SU(self,count); destination=vector->First; old=0; }
        auto* split=source+old;
        while(source!=split) {
            Assign_Registered_Text_KL(destination,source); destination->Value=source->Value; ++source; ++destination;
        }
        destination=vector->Last;
        while(source!=finish) {
            Copy_Registered_String_QE(destination,source); destination->Value=source->Value; ++source; ++destination;
        }
        vector->Last=destination;
    } else {
        auto* end=destination+count;
        while(source!=finish) {
            Assign_Registered_Text_KL(destination,source); destination->Value=source->Value; ++source; ++destination;
        }
        for(auto* item=end;item!=vector->Last;++item) Release_Owned_Pointer_Base(item->Owned);
        vector->Last=end;
    }
}
REIMPL_REPLACE(0x1403661f0, leaf::Assign_Registered_Records_TN);
// Callback slot at 0x140831548. Unknown manager slot 5 constructs an out string.
void* Get_Tactical_Manager_Name_TN(void* self,void* output) {
    auto* manager=static_cast<void**>(foundation::Fixed_Enum_Slot(foundation::Fixed_Enum::Subgame_Mode));
    struct Scoped_Text {game_stl::String Value;Scoped_Text(){game_stl::Construct_Empty(&Value);}~Scoped_Text(){game_stl::Tidy(&Value);}} owned_name,owned_suffix;auto& name=owned_name.Value;
    // signature from call site 0x1405f53f2: RCX manager, RDX out string,
    // R8D record id, R9 manager (explicitly loaded before the call).
    reinterpret_cast<void(*)(void*,void*,std::uint32_t,void*)>((*static_cast<void***>(static_cast<void*>(manager)))[5])
        (manager,&name,static_cast<Manager_Owner_TN*>(self)->Record->Id,manager);
    auto& suffix=owned_suffix.Value; suffix.Pointer=static_cast<char*>(game_stl::Game_New(0x20));
    suffix.Size=0x14; suffix.Capacity=0x1f;
    std::memcpy(suffix.Pointer," Tactical AI Manager",20); suffix.Pointer[20]=0;
    auto* source=name.c_str(); const auto count=name.Size;
    game_stl::String* result=&suffix;
    if(count<=11) {
        suffix.Size=count+20;
        std::uint64_t before=count;
        const auto start=reinterpret_cast<std::uintptr_t>(source), dest=reinterpret_cast<std::uintptr_t>(suffix.Pointer);
        if(start+count>dest && start<=dest+20) before=dest<=start?0:dest-start;
        std::memmove(suffix.Pointer+count,suffix.Pointer,21);
        std::memmove(suffix.Pointer,source,before);
        std::memmove(suffix.Pointer+before,source+before+count,count-before);
    } else result=static_cast<game_stl::String*>(Grow_Insert_String_ST(&suffix,count,0,0,source,count));
    auto* out=static_cast<game_stl::String*>(output);
    out->Pointer=nullptr; out->Size=0; out->Capacity=0;
    std::memcpy(out,result,32); result->Size=0; result->Capacity=15; result->Buffer[0]=0;
    return output;
}
REIMPL_REPLACE(0x1405f53c0, leaf::Get_Tactical_Manager_Name_TN);
// Renderer callback (xref vtable). Original name unknown.
void Render_Offset_View_Meshes_TN(void* self,void* arguments,std::uintptr_t context) {
    auto* args=static_cast<Render_Args_TN*>(arguments); if(args->Flags&6) return;
    auto* owner=static_cast<Render_Owner_TN*>(self); auto* view=args->View;
    alignas(16) std::uint8_t saved[0x310];
    Construct_Float_Defaults_KJ(saved); Copy_View_State_QI(saved,view);
    view->X=view->X+(0x1.333334p-2f);
    view->Y=view->Y+(0x1.333334p-2f);
    Dispatch_Box_Layout_By_Mode(view); Update_Camera_Frusta_QP(view); Apply_Camera_Range_TD(view);
    if(engine::graphics::Fog_Of_War_Rendering()) {
        auto* renderer=owner->Renderer;
        // signature from call site 0x140192de1: RCX renderer, RDX args, R8 context.
        reinterpret_cast<void(*)(void*,void*,std::uintptr_t)>((*static_cast<void***>(renderer))[8])(renderer,arguments,context);
        renderer=owner->Renderer;
        // signature from call site 0x140192df0: RCX renderer, EDX zero.
        reinterpret_cast<void(*)(void*,std::uint32_t)>((*static_cast<void***>(renderer))[9])(renderer,0);
        for(std::int32_t i=0;i<static_cast<std::int32_t>(owner->Meshes.Last-owner->Meshes.First);++i) Draw_Index_Mesh_SX(owner->Meshes.First[i]);
        renderer=owner->Renderer;
        // signature from call sites 0x140192e46/53: RCX renderer only.
        reinterpret_cast<void(*)(void*)>((*static_cast<void***>(renderer))[10])(renderer);
        renderer=owner->Renderer;
        reinterpret_cast<void(*)(void*)>((*static_cast<void***>(renderer))[11])(renderer);
    }
    Apply_Camera_Range_TD(saved); Copy_View_State_QI(view,saved);
    reimpl::original<void(*)(void*)>(0x140140500)(saved);
}
REIMPL_REPLACE(0x140192d40, leaf::Render_Offset_View_Meshes_TN);
std::uint32_t Update_Attachment_Draw_TN(void* self,void* object,std::int32_t frame) {
    static_cast<BehaviorClass*>(self)->BehaviorClass::Update(static_cast<GameObjectClass*>(object),frame);
    auto* draw=static_cast<Draw_Object_TN*>(object); if(!draw->Attachment) return 0x80650001u;
    constexpr float radians_per_degree=(0x1.921fb6p+1f * 2.0f) / 360.0f;
    const float angle=radians_per_degree*draw->Angle;
    const auto exponent=std::bit_cast<std::uint32_t>(angle)&0x7f800000u;
    float sine=angle;
    if(exponent>0x1d000000u) sine=foundation::Sine(angle);
    const float cosine=exponent>0x1d000000u?foundation::Cosine(angle): ::engine::constants::Scalar_One;
    auto* attachment=draw->Attachment;
    const auto* a=attachment?&attachment->Current:&draw->Fallback;
    const auto* b=attachment?&attachment->Previous:&draw->Fallback;
    const float y=a->Values[7]-b->Values[7],x=a->Values[3]-b->Values[3],z=a->Values[11]-b->Values[11];
    const float distance=foundation::Square_Root((y*y+x*x)+z*z);
    if(distance!=0.0f) {
        float normal[4]={cosine*distance,sine*distance,distance*0.0f};
        auto* scene=reinterpret_cast<void*>(GameObjectClass_Get_Render_Scene_OZ(object));
        // signature from call site 0x14062492b: RCX scene; RDX is vtable scratch.
        void* target=reinterpret_cast<void*(*)(void*)>((*static_cast<void***>(scene))[15])(scene);
        float position[4]; std::memcpy(position,draw->Position,12);
        auto* properties=draw->Properties;
        Append_Draw_Record_TE(target,position,normal,properties->Weight,properties->Extra,properties->Blend);
    }
    return 0x650000;
}
REIMPL_REPLACE(0x1406247e0, leaf::Update_Attachment_Draw_TN);
}

#include "game/leaf/leaf_ra/leaf_api_ra.hpp"
#include "game/leaf/leaf_rd/leaf_api_rd.hpp"
namespace {
struct Selection_Type_TN { std::uint8_t Pad[0x208]; std::int32_t Type; };
static_assert(offsetof(Selection_Type_TN,Type)==0x208);
struct Selection_Result_TN { std::uint8_t Pad[0x228]; std::uint8_t Options; };
static_assert(offsetof(Selection_Result_TN,Options)==0x228);
void Control_Action_TN(const char* key,std::uint32_t action,std::uint8_t visible=0) {
    game_stl::String name{}; name.Capacity=15;
    leaf::Assign_String_TA(&name,key,std::strlen(key));
    auto* ui=engine::ui::Primary_GUI_Field<void,0>(); const auto dialog=engine::ui::Custom_Campaign().Dialog;
    auto* text=reinterpret_cast<const std::string*>(&name);
    if(action==0) leaf::Invoke_Named_Control_Slot12_RD(ui,dialog,text);
    else if(action==1) leaf::Named_Control_Slot11_RA(ui,dialog,text);
    else leaf::Set_Gadget_Visible_NY(ui,dialog,text,visible);
    game_stl::Tidy(&name);
}
struct Spline_Owner_TN { std::uint8_t Pad[0x10]; float (*First)[3]; float (*Last)[3]; };
static_assert(offsetof(Spline_Owner_TN,First)==0x10);
static_assert(offsetof(Spline_Owner_TN,Last)==0x18);
struct Cubic_TN { float Constant,Linear,Quadratic,Cubic; };
static_assert(sizeof(Cubic_TN)==16);
}
namespace leaf {
// Original name unknown: refresh the faction selection controls.
void Refresh_Faction_Controls_TN() {
    auto& menu = engine::ui::Custom_Campaign();
    menu.Options.Flags &= ~0x20;
    const std::string name("IDC_FACTION_COMBO");
    menu.Faction = engine::ui::Named_Control_Selection_Index_Signed(
        engine::ui::Primary_GUI_Manager(), menu.Dialog, &name);
    auto* map = menu.Selected();
    menu.Scenario = nullptr;
    if (map && menu.Faction >= 0 && menu.Faction < engine::factions::Primary().Objects.ActiveCount) {
        menu.Scenario = static_cast<engine::resources::Campaign_Record*>(
            Find_Selection_Type_SX(engine::resources::Campaigns(), map->Crc, menu.Faction));
    }
    const bool options = menu.Scenario && menu.Scenario->Enabled;
    Control_Action_TN("IDC_PLAY_BUTTON", menu.Scenario != nullptr);
    Control_Action_TN("IDC_SELECT_OPTIONS", options);
    Control_Action_TN("IDC_SELECT_OPTIONS", 2, options);
}
REIMPL_REPLACE(0x140095ca0, leaf::Refresh_Faction_Controls_TN);
void Set_Player_Status_Image_TN(std::int32_t dialog,std::uint32_t slot,std::uint32_t status) {
    if(slot>8 || status>2) return;
    float color[4];
    engine::graphics::Color_Constructor<void*(*)(void*,std::uint32_t,std::uint32_t,std::uint32_t,std::uint32_t)>(color,255,255,255,255);
    game_stl::String image{},key{}; image.Capacity=key.Capacity=15;
    auto* text=reimpl::at<const char*>(0x140a121d8)[status]; Assign_String_TA(&image,text,std::strlen(text));
    text=reimpl::at<const char*>(0x140a12080)[slot]; Assign_String_TA(&key,text,std::strlen(text));
    Set_Gadget_Image_By_Name_BS(engine::ui::Primary_GUI_Field<void,0>(),dialog,reinterpret_cast<const std::string*>(&key),
        reinterpret_cast<const std::string*>(&image),color,2,0);
    game_stl::Tidy(&key); game_stl::Tidy(&image);
    text=reimpl::at<const char*>(0x140a12080)[slot]; Assign_String_TA(&image,text,std::strlen(text));
    Named_Control_Slot11_RA(engine::ui::Primary_GUI_Field<void,0>(),dialog,reinterpret_cast<const std::string*>(&image));
    game_stl::Tidy(&image);
}
REIMPL_REPLACE(0x1401042e0, leaf::Set_Player_Status_Image_TN);
// Caller 0x14022ffc0 ignores RAX; the sized-delete tail ignores its size (rules 7/8).
void Calculate_Cubic_Spline_TN(void* self,float** values,void* output) {auto& spline=*static_cast<engine::graphics::Cubic_Spline*>(self);engine::graphics::Calculate_Cubic_Coefficients(*values,spline.Points.size(),*static_cast<game_stl::Vector<engine::graphics::Cubic_Polynomial>*>(output));}
REIMPL_REPLACE(0x140230950, leaf::Calculate_Cubic_Spline_TN);
}

#include "game/leaf/leaf_co/leaf_api_co.hpp"
#include "game/leaf/leaf_lu/leaf_api_lu.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_tk/leaf_api_tk.hpp"
#include "game/foundation/random_hash.hpp"
namespace {
struct Environment_Record_TN { std::uint8_t Pad[0x100]; std::uint32_t Kind; std::uint8_t Tail[0x94]; };
static_assert(offsetof(Environment_Record_TN,Kind)==0x100);
static_assert(sizeof(Environment_Record_TN)==0x198);
struct Environment_TN { std::uint8_t Pad[0x90]; Environment_Record_TN* Records; std::int32_t Count; std::uint8_t Pad9c[4]; std::int32_t Current; };
static_assert(offsetof(Environment_TN,Records)==0x90);
static_assert(offsetof(Environment_TN,Count)==0x98);
static_assert(offsetof(Environment_TN,Current)==0xa0);
struct Dependency_Type_TN { std::uint8_t Pad[0x1107]; std::uint8_t Blocked; };
static_assert(offsetof(Dependency_Type_TN,Blocked)==0x1107);
struct Dependency_TN { void** Vtable; std::uint8_t Pad[0x110]; Dependency_Type_TN* Type; };
static_assert(offsetof(Dependency_TN,Type)==0x118);
struct Dependency_Owner_TN { std::uint8_t Pad[0xd0]; game_stl::Vector<Dependency_TN*> Pending; };
static_assert(offsetof(Dependency_Owner_TN,Pending)==0xd0);
}
namespace leaf {
void Select_Environment_Kind_TN(void* self,std::uint32_t kind) {
    if(kind>4) { Select_Random_Environment_CO(self); return; }
    auto* owner=static_cast<Environment_TN*>(self);
    std::int32_t* indices=nullptr; std::int32_t size=0,capacity=0;
    // This local allocation never escapes: its process-heap flag remains zero.
    for(std::int32_t i=0;i<owner->Count;++i) {
        const auto index=i<0?owner->Current:i;
        const auto value=index>=owner->Count?0:owner->Records[index].Kind;
        if(value!=kind) continue;
        if(size>=capacity) {
            const auto growth=capacity/10<10?10:capacity/10;
            const auto next=static_cast<std::int32_t>(static_cast<std::uint32_t>(capacity)+static_cast<std::uint32_t>(growth));
            if(!next) { if(indices) game_stl::Game_Delete(indices,0); indices=nullptr; size=0; capacity=0; }
            else {
                const auto count=static_cast<std::uint64_t>(static_cast<std::int64_t>(next));
                auto* storage=static_cast<std::int32_t*>(reimpl::original<void*(*)(std::uint64_t)>(0x140769c9c)(count>UINT64_MAX/4?UINT64_MAX:count*4));
                if(indices) { for(std::int32_t j=0;j<(next<capacity?next:capacity);++j) storage[j]=indices[j]; game_stl::Game_Delete(indices,0); }
                else size=0;
                indices=storage; capacity=next;
                if(size>next) size=next;
            }
        }
        indices[size++]=i;
    }
    if(size) {
        const auto choice=size==1?0:reimpl::original<std::int32_t(*)(void*,std::int32_t,std::int32_t)>(0x1401ffb40)(engine::simulation::Random_State_Field<void>(),0,size-1);
        const auto selected=indices[choice]<0?0:indices[choice];
        owner->Current=selected<owner->Count?selected:owner->Count-1;
        Refresh_Light_Directions_LU(self); Apply_Animated_Lighting_SW(self);
    } else Select_Random_Environment_CO(self);
    if(indices) game_stl::Game_Delete(indices,0);
}
REIMPL_REPLACE(0x1402770e0, leaf::Select_Environment_Kind_TN);
void Process_Pending_Dependencies_TN(void* self) {
    const auto thread=(*reimpl::at<std::uint32_t(*)()>(reimpl::Import::KERNEL32_GetCurrentThreadId))();
    if(thread==*engine::threading::Main_Id_Field<std::uint32_t>() && *engine::graphics::Render_Pass_Active_Field<std::uint8_t>()) return;
    auto* pending=&static_cast<Dependency_Owner_TN*>(self)->Pending;
    game_stl::Vector<Dependency_TN*> copy{};
    auto* first=pending->First; auto* last=pending->Last;
    if(first!=last) {
        const auto count=static_cast<std::uint64_t>(last-first);
        if(count>0x1fffffffffffffffULL) leaf::Throw_Bad_Array_New_Length_Entry();
        copy.First=static_cast<Dependency_TN**>(game_stl::Allocate_Bytes(count*8));
        copy.End=copy.First+count; copy.Last=copy.First;
        for(auto* it=first;it!=last;++it) {
            *copy.Last=*it;
            // signature from call site 0x14017473e: RCX reference only, slot 0.
            if(*it) reinterpret_cast<void(*)(void*)>((*it)->Vtable[0])(*it);
            ++copy.Last;
        }
    }
    first=pending->First; last=pending->Last;
    const auto count=static_cast<std::uint32_t>(last-first);
    if(count) {
        for(auto* it=first;it!=last;++it) {
            // signature from call site 0x14017479b: RCX reference only, slot 1.
            if(*it) reinterpret_cast<void(*)(void*)>((*it)->Vtable[1])(*it);
        }
        pending->Last=first;
        for(;;) {
            std::uint32_t i=0;
            while(i<count && (!copy.First[i] || copy.First[i]->Type->Blocked)) ++i;
            if(i==count || i==UINT32_MAX) break;
            const auto changed=Remove_Dependency_Closure_TK(self,&copy,i,pending);
            std::uint32_t remaining=0;
            for(std::uint32_t j=0;j<count;++j) if(copy.First[j]) ++remaining;
            if(!remaining || !changed) break;
        }
    }
    if(copy.First) {
        for(auto* it=copy.First;it!=copy.Last;++it) {
            // signature from call site 0x14017485b: RCX reference only, slot 1.
            if(*it) reinterpret_cast<void(*)(void*)>((*it)->Vtable[1])(*it);
        }
        game_stl::Deallocate_Bytes(copy.First,static_cast<std::uint64_t>(copy.End-copy.First)*8);
    }
}
REIMPL_REPLACE(0x140174640, leaf::Process_Pending_Dependencies_TN);
}

#include <intrin.h>
#include <cwchar>
#include "game/foundation/identity_map.hpp"
namespace {
void Ensure_Static_String_TN(std::uintptr_t guardAddress,std::uintptr_t destructorAddress) {
    auto* guard=reimpl::at<std::int32_t>(guardAddress);
    const auto tls=reinterpret_cast<std::uintptr_t*>(__readgsqword(0x58))[*reimpl::at<std::uint32_t>(0x140b3b9a0)];
    const auto epoch=*reinterpret_cast<const std::int32_t*>(tls+0xd4);
    if(*guard>epoch) {
        reimpl::call<void>(0x14076a054,guard);
        if(*guard==-1) {
            reimpl::call<std::int32_t>(0x140769ee4,reimpl::at<void>(destructorAddress));
            reimpl::call<void>(0x140769ff4,guard);
        }
    }
}
struct Story_Load_TN {
    std::uint8_t Pad[0x3c]; std::uint32_t Value3c; std::uint8_t Pad40[12];
    std::uint8_t Flag4c,Flag4d,Pad4e,Flag4f; game_stl::String Parameters[15];
    game_stl::String Name; std::uint8_t Pad250[0x70]; game_stl::Vector<game_stl::WString> Text;
    std::uint8_t Pad2d8[0x2c]; std::uint32_t Value304;
};
static_assert(offsetof(Story_Load_TN,Value3c)==0x3c);
static_assert(offsetof(Story_Load_TN,Flag4c)==0x4c);
static_assert(offsetof(Story_Load_TN,Flag4d)==0x4d);
static_assert(offsetof(Story_Load_TN,Flag4f)==0x4f);
static_assert(offsetof(Story_Load_TN,Parameters)==0x50);
static_assert(offsetof(Story_Load_TN,Name)==0x230);
static_assert(offsetof(Story_Load_TN,Text)==0x2c0);
static_assert(offsetof(Story_Load_TN,Value304)==0x304);
void Copy_Wide_TN(game_stl::WString* out,const game_stl::WString* source) {
    const auto size=source->Size;
    out->Pointer=nullptr; out->Size=0; out->Capacity=0;
    if(size<8) { std::memcpy(out->Buffer,source->c_str(),16); out->Capacity=7; }
    else {
        auto capacity=size|7ULL; if(capacity>0x7ffffffffffffffeULL) capacity=0x7ffffffffffffffeULL;
        out->Pointer=static_cast<wchar_t*>(leaf::Allocate_Count_Wchars_IY(out,capacity+1));
        out->Capacity=capacity; std::memcpy(out->Pointer,source->c_str(),size*2+2);
    }
    out->Size=size;
}
}
namespace leaf {
void Update_Countdown_Text_TN() {
    if(!engine::ui::Battle_End().Continue_Vote || !*reimpl::at<std::uint8_t>(0x140a61d24)) return;
    const auto limit=*engine::config::Game_Constants_Field<std::uint32_t,0x11e28>()*1000u;
    auto time=engine::timing::Clock_Ticks();
    if(time-engine::timing::Clock_Origin()-*reimpl::at<std::uint32_t>(0x140a61c84)>limit) {
        auto* event=game_stl::Game_New(0x50);
        if(event) event=reimpl::original<void*(*)(void*)>(0x1404adfd0)(event);
        ::tiny::Set_Byte_Field<0x48>(event,0);
        Add_Outgoing_Event_SL(events::Outgoing_Field<void>(),event);
        ::tiny::Store_Byte_Field<0x44, 0x0>(engine::ui::Battle_Result_Votes());
    }
    time=engine::timing::Clock_Ticks();
    const auto seconds=(time-engine::timing::Clock_Origin()-*reimpl::at<std::uint32_t>(0x140a61c84))/1000;
    const auto maximum=*engine::config::Game_Constants_Field<std::uint32_t,0x11e28>();
    wchar_t buffer[32]; Format_Wide_Counted_IY(buffer,32,L"%d",maximum-(seconds<maximum?seconds:maximum));
    game_stl::WString text{}; text.Capacity=7; Assign_Wide_Text_TC(&text,buffer,std::wcslen(buffer));
    game_stl::String key{}; key.Pointer=static_cast<char*>(game_stl::Game_New(32)); key.Size=19; key.Capacity=31;
    std::memcpy(key.Pointer,"IDC_COUNTDOWN_TIMER",19); key.Pointer[19]=0;
    Set_Gadget_Text_NY(engine::ui::Primary_GUI_Field<void,0>(),engine::ui::Battle_End().Dialog,
        reinterpret_cast<const std::string*>(&key),&text);
    game_stl::Tidy(&key); game_stl::Tidy(&text);
}
REIMPL_REPLACE(0x14008c310, leaf::Update_Countdown_Text_TN);
void* Get_Base_Filename_TN(const void* input) {
    Ensure_Static_String_TN(0x140a7d088,0x1407ed5e0);
    auto* result=reimpl::at<game_stl::String>(0x140a15160);
    const auto* source=static_cast<const game_stl::String*>(input);
    if(source!=result) Assign_String_TA(result,source->c_str(),source->Size);
    std::uint64_t index=UINT64_MAX;
    for(auto i=result->Size;i;i--) if(result->c_str()[i-1]=='\\') { index=i-1; break; }
    if(static_cast<std::int32_t>(index)==-1) return result;
    const auto start=static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<std::int32_t>(index))+1);
    if(result->Size<start) reimpl::original<void(*)()>(0x1400501e0)();
    const auto size=result->Size-start;
    game_stl::String temporary{}; temporary.Capacity=15; temporary.Size=size;
    char* destination=temporary.Buffer;
    if(size>15) {
        if(size>0x7fffffffffffffffULL) leaf::Throw_Vector_Too_Long_RW();
        auto capacity=size|15ULL; if(capacity>0x7fffffffffffffffULL) capacity=0x7fffffffffffffffULL;
        if(capacity<22) capacity=22;
        temporary.Capacity=capacity; destination=static_cast<char*>(game_stl::Allocate_Bytes(capacity+1)); temporary.Pointer=destination;
    }
    std::memcpy(destination,result->c_str()+start,size); destination[size]=0;
    game_stl::Tidy(result); std::memcpy(result,&temporary,32); return result;
}
REIMPL_REPLACE(0x14021bea0, leaf::Get_Base_Filename_TN);
// Switch table at 0x14045af64, byte selector table 0x14045af90.
std::uint32_t Load_Story_Fields_TN(void* self,void* reader) {
    auto* story=static_cast<Story_Load_TN*>(self);
    for(auto* it=story->Text.First;it!=story->Text.Last;++it) game_stl::Tidy(it);
    story->Text.Last=story->Text.First;
    game_stl::WString text{}; text.Capacity=7;
    std::uint64_t fixup=0; std::int32_t parameter=0; std::uint8_t success=1;
    auto read=[&](void* destination,std::uint32_t bytes) { return reimpl::original<std::uint8_t(*)(void*,void*,std::uint32_t,std::uint32_t)>(0x140220730)(reader,destination,bytes,0); };
    while(reimpl::original<bool(*)(void*)>(0x140220610)(reader)) {
        switch(reimpl::original<std::uint32_t(*)(void*)>(0x140220710)(reader)) {
        case 0x13: read(&story->Flag4c,1); break;
        case 0x14: read(&story->Flag4d,1); break;
        case 0x1b: { std::uint64_t saved=0; success&=read(&saved,8); foundation::register_saved_identity(saved,reinterpret_cast<std::uint64_t>(self)); break; }
        case 0x20:
            success&=reimpl::original<std::uint8_t(*)(void*,void*,std::uint32_t)>(0x1402209a0)(reader,&text,0);
            if(story->Text.Last!=story->Text.End) { Copy_Wide_TN(story->Text.Last,&text); ++story->Text.Last; }
            else reimpl::original<void(*)(void*,void*,const void*)>(0x1400bbab0)(&story->Text,story->Text.Last,&text);
            break;
        case 0x21: read(&fixup,8); break;
        case 0x22: success&=reimpl::original<std::uint8_t(*)(void*,void*,std::uint32_t)>(0x140220800)(reader,&story->Parameters[parameter++],0); break;
        case 0x23: read(&story->Value3c,4); break;
        case 0x24: reimpl::original<std::uint8_t(*)(void*,void*,std::uint32_t)>(0x140220800)(reader,&story->Name,0); break;
        case 0x2d: read(&story->Value304,4); break;
        case 0x38: read(&story->Flag4f,1); break;
        default: break;
        }
        reimpl::original<bool(*)(void*)>(0x1402206a0)(reader);
    }
    if(fixup) foundation::register_saved_identity(fixup,reinterpret_cast<std::uint64_t>(&story->Text));
    game_stl::Tidy(&text); return success;
}
REIMPL_REPLACE(0x14045ac40, leaf::Load_Story_Fields_TN);
}

#include "game/leaf/leaf_os/leaf_api_os.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_bx/leaf_api_bx.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
namespace {
struct Diagnostics_TN { std::uint8_t Pad[0x58]; void* Source; std::uint8_t Active,Reported; };
static_assert(offsetof(Diagnostics_TN,Source)==0x58);
static_assert(offsetof(Diagnostics_TN,Active)==0x60);
static_assert(offsetof(Diagnostics_TN,Reported)==0x61);
struct Visibility_Event_TN { std::uint8_t Pad[0x50]; game_stl::String Planet,Faction,Level,Name,Duration; };
static_assert(offsetof(Visibility_Event_TN,Planet)==0x50);
static_assert(offsetof(Visibility_Event_TN,Faction)==0x70);
static_assert(offsetof(Visibility_Event_TN,Level)==0x90);
static_assert(offsetof(Visibility_Event_TN,Name)==0xb0);
static_assert(offsetof(Visibility_Event_TN,Duration)==0xd0);
struct Mode_TN { std::uint8_t Pad[0x18]; void* Objects; };
static_assert(offsetof(Mode_TN,Objects)==0x18);
struct Object_Array_TN { void* Vtable; void** Objects; std::int32_t Count; };
static_assert(offsetof(Object_Array_TN,Objects)==8);
static_assert(offsetof(Object_Array_TN,Count)==0x10);
}
namespace leaf {
bool Get_Diagnostic_Text_TN(void* self,void* output) {
    auto* owner=static_cast<Diagnostics_TN*>(self); auto* out=static_cast<game_stl::String*>(output);
    game_stl::String text;
    if(!owner->Active) {
        auto* result=static_cast<game_stl::String*>(AIDiagnosticsClass_Get_Text_OS(owner->Source,&text));
        if(out!=result) { game_stl::Tidy(out); std::memcpy(out,result,32); game_stl::Construct_Empty(result); }
        game_stl::Tidy(&text); return true;
    }
    auto* manager=engine::ai::Get_Diagnostics_Manager();
    reimpl::original<void(*)(void*,void*)>(0x140476760)(manager,self);
    if(owner->Reported) return false;
    engine::lua::Path_Text prefix_guard;auto& prefix=prefix_guard.Value; prefix.Size=3; std::memcpy(prefix.Buffer,"AI ",3); prefix.Buffer[3]=0;
    auto* result=AIDiagnosticsClass_Get_Text_OS(owner->Source,&text);
    game_stl::String combined;
    // The RDX byte loaded from the home area is unused by 0x140058010.
    Concatenate_Moved_Strings_SV(&combined,0,&prefix,result);
    game_stl::Tidy(out); std::memcpy(out,&combined,32);
    game_stl::Tidy(&prefix); game_stl::Tidy(&text); owner->Reported=1; return true;
}
REIMPL_REPLACE(0x1405f6230, leaf::Get_Diagnostic_Text_TN);
void Set_Planet_Visibility_TN(void* self) {
    auto* event=static_cast<Visibility_Event_TN*>(self);
    if(!event->Planet.Size || !event->Faction.Size || !event->Level.Size || !event->Name.Size) {
        Story_Log_Printf_NL("STORY REWARD - ERROR!  SET_PLANET_VISIBILITY_LEVEL failed due to incomplete parameters.\015\012"); return;
    }
    auto log=[](const char* reason,const game_stl::String& text) {
        Story_Log_Printf_NL("STORY REWARD - SET_PLANET_VISIBILITY_LEVEL: %s %s\015\012",reason,text.c_str());
    };
    auto* type=Find_Name_Record_BX(foundation::Type_Directory_Field<void,0x0>(),event->Planet.c_str());
    if(!type) { log("invalid planet",event->Planet); return; }
    auto* objects=static_cast<Object_Array_TN*>(Collect_Objects_Of_Type_BQ((*engine::modes::Manager_Field<Mode_TN*,0x38>())->Objects,type,nullptr));
    if(!objects->Count) { log("missing planet",event->Planet); return; }
    game_stl::String faction{}; faction.Capacity=15;
    Assign_String_TA(&faction,event->Faction.c_str(),std::strlen(event->Faction.c_str()));
    auto* factionType=Find_Named_Element_Entry((&engine::factions::Primary()),&faction); game_stl::Tidy(&faction);
    if(!factionType) { log("unknown faction",event->Faction); return; }
    auto* player=leaf_c::Find_By_Key68(::players::Primary_Field<leaf_c::KeyedArrayOwner>(),factionType);
    if(!player) { log("no player for faction",event->Faction); return; }
    auto* object=objects->Objects[0];
    // signature from call site 0x140461c6d: RCX object, EDX interface 3; RAX pointer.
    auto* planet=reinterpret_cast<void*(*)(void*,std::uint32_t)>((*static_cast<void***>(object))[2])(object,3);
    if(!planet) { log("not a planet",event->Planet); return; }
    const auto crc=crc32_bytes_Entry(event->Name.c_str(),static_cast<std::uint32_t>(event->Name.Size),0);
    if(foundation::Compare_Case_Insensitive(event->Level.c_str(),"none")==0) {
        Planetary_Remove_Visibility_NF(planet,player,static_cast<std::int32_t>(crc)); return;
    }
    std::uint32_t level=0; auto* manager=foundation::Fixed_Enum_Slot(foundation::Fixed_Enum::Visibility);
    // signature from call site 0x140461d01: RCX manager, RDX string, R8 out level; AL tested.
    if(!reinterpret_cast<bool(*)(void*,void*,std::uint32_t*)>((*static_cast<void***>(manager))[4])(manager,&event->Level,&level)) {
        log("invalid visibility level",event->Level); return;
    }
    float duration=(-1.0f);
    if(event->Duration.Size) duration=static_cast<float>(foundation::Parse_Double(event->Duration.c_str()));
    reimpl::original<void(*)(void*,void*,std::uint32_t,std::uint32_t,float)>(0x1403feb90)(planet,player,level,crc,duration);
}
REIMPL_REPLACE(0x140461a60, leaf::Set_Planet_Visibility_TN);
}

#include "game/io/file_class.hpp"
#include <new>
namespace {
void Make_Script_Path_TN(game_stl::String* destination,const game_stl::String* input,const game_stl::String* root,bool compiled) {
    engine::lua::Path_Text suffix_guard;auto& suffix=suffix_guard.Value;suffix.Size=compiled?3:4;
    std::memcpy(suffix.Buffer,compiled?".lc":".lua",suffix.Size+1);
    engine::lua::Path_Text prefix_guard;auto& prefix=prefix_guard.Value;
    if(root) {
        if(0x7fffffffffffffffULL-root->Size<input->Size) leaf::Throw_Vector_Too_Long_RW();
        leaf::Concat_Two_Pieces_String_JZ(&prefix,0,reinterpret_cast<std::uintptr_t>(root),root->c_str(),root->Size,input->c_str(),input->Size);
    } else {
        prefix.Size=2; std::memcpy(prefix.Buffer,"./",3);
        if(input->Size<14) {
            prefix.Size=input->Size+2; std::memmove(prefix.Buffer+2,input->c_str(),input->Size); prefix.Buffer[prefix.Size]=0;
        } else leaf::Grow_String_Append_SW(&prefix,input->Size,0,input->c_str(),input->Size);
    }
    engine::lua::Path_Text path_guard;auto& path=path_guard.Value;leaf::Concatenate_Moved_Strings_SV(&path,0,&prefix,&suffix);
    game_stl::Tidy(destination); std::memcpy(destination,&path,32);game_stl::Construct_Empty(&path);
}
}
namespace leaf {
void Find_Lua_Script_File_TN(const void* input,void* output) {
    const auto* name=static_cast<const game_stl::String*>(input);
    engine::lua::Path_Text path_guard;auto& path=path_guard.Value;
    Make_Script_Path_TN(&path,name,nullptr,false);
    FileClass file;
    if(!file.FileClass::Open_String(*reinterpret_cast<const std::string*>(&path),0,false,false)) {
        Make_Script_Path_TN(&path,name,nullptr,true);
        file.FileClass::Open_String(*reinterpret_cast<const std::string*>(&path),0,false,false);
    }
    bool found=file.FileClass::Is_Open();
    if(!found) {
        auto* roots=(&engine::lua::Search_Directories());
        for(std::int32_t i=0;i<static_cast<std::int32_t>(roots->Last-roots->First);++i) {
            Make_Script_Path_TN(&path,name,&roots->First[i],false);
            if(!file.FileClass::Open_String(*reinterpret_cast<const std::string*>(&path),0,false,false)) {
                Make_Script_Path_TN(&path,name,&roots->First[i],true);
                file.FileClass::Open_String(*reinterpret_cast<const std::string*>(&path),0,false,false);
            }
            if(file.FileClass::Is_Open()) { found=true; break; }
        }
    }
    if(found) {
        file.FileClass::Close();
        if(output!=&path) Assign_String_TA(output,path.c_str(),path.Size);
    }
    // Scoped file and path lifetimes also reclaim resources on exceptions.
    
}
REIMPL_REPLACE(0x140244d80, leaf::Find_Lua_Script_File_TN);
}

namespace {
// Object key constructor/copy 0x1404ad510/0x1404ad4a0 write through +0x18.
struct Object_Key_TN { std::uint32_t Id,Padding; std::uint64_t Object,Serial; std::uint32_t Flags,Tail; };
static_assert(sizeof(Object_Key_TN)==0x20);
static_assert(offsetof(Object_Key_TN,Object)==8);
static_assert(offsetof(Object_Key_TN,Serial)==0x10);
static_assert(offsetof(Object_Key_TN,Flags)==0x18);
struct History_Record_TN { std::uint32_t Values[3],Padding; Object_Key_TN Key; };
static_assert(offsetof(History_Record_TN,Key)==0x10);
static_assert(sizeof(History_Record_TN)==0x30);
struct History_Node_TN {
    History_Node_TN *Left,*Parent,*Right; std::uint8_t Color,Nil; std::uint8_t Pad[6];
    std::int32_t Key; std::uint8_t Pad24[4]; game_stl::Vector<History_Record_TN> Values;
};
static_assert(offsetof(History_Node_TN,Parent)==8);
static_assert(offsetof(History_Node_TN,Right)==0x10);
static_assert(offsetof(History_Node_TN,Color)==0x18);
static_assert(offsetof(History_Node_TN,Nil)==0x19);
static_assert(offsetof(History_Node_TN,Key)==0x20);
static_assert(offsetof(History_Node_TN,Values)==0x28);
static_assert(sizeof(History_Node_TN)==0x40);
struct History_Map_TN { History_Node_TN* Head; std::uint64_t Size; };
struct Tree_Location_TN { History_Node_TN* Parent; std::uint32_t Left,Padding; };
static_assert(offsetof(Tree_Location_TN,Left)==8);
static_assert(sizeof(Tree_Location_TN)==16);
game_stl::Vector<History_Record_TN>* History_Values_TN(History_Map_TN* map,std::int32_t key) {
    auto* head=map->Head; auto* node=head->Parent; auto* candidate=head;
    Tree_Location_TN location{node,0,0};
    while(!node->Nil) {
        location.Parent=node;
        if(node->Key<key) { node=node->Right; location.Left=0; }
        else { candidate=node; location.Left=1; node=node->Left; }
    }
    if(candidate->Nil || key<candidate->Key) {
        if(map->Size==0x3ffffffffffffffULL) leaf::Throw_Vector_Too_Long_RZ();
        node=static_cast<History_Node_TN*>(game_stl::Game_New(64)); node->Key=key; node->Values={};
        node->Left=node->Parent=node->Right=head; node->Color=node->Nil=0;
        candidate=static_cast<History_Node_TN*>(leaf::Insert_Tree_Node_QI(map,&location,node));
    }
    return &candidate->Values;
}
void Append_History_TN(game_stl::Vector<History_Record_TN>* vector,const History_Record_TN* value) {
    if(vector->Last!=vector->End) {
        std::memcpy(vector->Last->Values,value->Values,12);
        leaf::Copy_Object_Key_Record_Entry(&vector->Last->Key,&value->Key); ++vector->Last;
    } else leaf::Insert_Key_Triple_TE(vector,vector->Last,value);
}
struct History_Type_TN { std::uint8_t Pad[0x120]; game_stl::String Name; };
static_assert(offsetof(History_Type_TN,Name)==0x120);
struct History_Object_TN { std::uint8_t Pad[0x298]; History_Type_TN* Type; };
static_assert(offsetof(History_Object_TN,Type)==0x298);
struct History_Event_TN { std::uint8_t Pad[0x178]; float Weight; std::int32_t Kind; };
static_assert(offsetof(History_Event_TN,Weight)==0x178);
static_assert(offsetof(History_Event_TN,Kind)==0x17c);
}
namespace leaf {
std::uint32_t Load_History_Map_TN(void* self,void* reader) {
    if(!reader) return 0;
    auto* map=static_cast<History_Map_TN*>(self); std::uint8_t success=1;
    auto open=[&]() { return static_cast<ChunkReaderClass*>(reader)->Open_Chunk(); };
    auto close=[&]() { return static_cast<std::uint8_t>(static_cast<ChunkReaderClass*>(reader)->Close_Chunk()); };
    auto id=[&]() { return static_cast<ChunkReaderClass*>(reader)->Cur_Chunk_Id(); };
    auto microOpen=[&]() { return static_cast<ChunkReaderClass*>(reader)->Open_Micro_Chunk(); };
    auto microClose=[&]() { return static_cast<std::uint8_t>(static_cast<ChunkReaderClass*>(reader)->Close_Micro_Chunk()); };
    auto microId=[&]() { return static_cast<ChunkReaderClass*>(reader)->Cur_Micro_Chunk_Id(); };
    auto read=[&](void* out) { static_cast<ChunkReaderClass*>(reader)->Read(out,4,nullptr); };
    while(open()) {
        if(id()==0) while(open()) {
            if(id()==1) {
                std::int32_t key=0; bool hasKey=false;
                while(open()) {
                    const auto chunk=id();
                    if(chunk==2) {
                        while(microOpen()) { if(microId()==0) { read(&key); hasKey=true; } success&=microClose(); }
                        if(hasKey) { auto* values=History_Values_TN(map,key); if(values->capacity()<16) Rebuild_Key_Vector_KQ(values,16); }
                    } else if(chunk==3 && hasKey) {
                        History_Record_TN record; record.Values[0]=record.Values[1]=record.Values[2]=0;
                        leaf::Init_Key_Record_Mask_3fffff_Entry(&record.Key);
                        Append_History_TN(History_Values_TN(map,key),&record); Clear_Object_Key_Record(&record.Key);
                        auto* destination=History_Values_TN(map,key)->Last-1; std::uint8_t loaded=1;
                        while(open()) {
                            const auto field=id();
                            if(field==0) while(microOpen()) {
                                const auto part=microId(); if(part<3) read(&destination->Values[part]); loaded&=microClose();
                            }
                            else if(field==1) loaded&=static_cast<std::uint8_t>(leaf::Load_Object_Key_Record_CC(&destination->Key,static_cast<ChunkReaderClass*>(reader)));
                            loaded&=close();
                        }
                        success&=loaded;
                    }
                    success&=close();
                }
            }
            success&=close();
        }
        success&=close();
    }
    return success;
}
REIMPL_REPLACE(0x1404b8540, leaf::Load_History_Map_TN);
bool Record_Perception_History_TN(void* self,void* object,std::uint32_t playerId) {
    auto* mode=*engine::modes::Manager_Field<void*,0x38>(); if(!mode) return false;
    // signature from call site 0x1406faa92: RCX mode, EDX player id, R8D
    // unchanged incoming player id. RAX is the returned player pointer.
    auto* player=reinterpret_cast<void*(*)(void*,std::uint32_t,std::uint32_t)>((*static_cast<void***>(mode))[68])(mode,playerId,playerId);
    if(!player) return false;
    const auto* source=&static_cast<History_Object_TN*>(object)->Type->Name;
    game_stl::String name; name.Size=source->Size;
    if(source->Size<16) { std::memcpy(name.Buffer,source->c_str(),16); name.Capacity=15; }
    else {
        auto capacity=source->Size|15ULL; if(capacity>0x7fffffffffffffffULL) capacity=0x7fffffffffffffffULL;
        name.Pointer=static_cast<char*>(game_stl::Allocate_Bytes(capacity+1)); name.Capacity=capacity;
        std::memcpy(name.Pointer,source->c_str(),source->Size+1);
    }
    Object_Key_TN temporary;
    auto* key=Init_Object_Key_From_Name(self,&temporary,object,0);
    auto* event=static_cast<History_Event_TN*>(self);
    auto* values=static_cast<game_stl::Vector<History_Record_TN>*>(Tree_Vector_Value_TA(player,&event->Kind));
    if(values->capacity()<16) Rebuild_Key_Vector_KQ(values,16);
    const float lifetime=(-1.0f); std::uint32_t expiry=0;
    if(lifetime>0.0f) {
        const auto frame=reimpl::original<std::uint32_t(*)()>(0x1404c2030)();
        const auto rate=reimpl::original<float(*)()>(0x1404c2050)();
        expiry=static_cast<std::uint32_t>(static_cast<std::int64_t>(rate*lifetime+(0x1p-1f)))+frame;
    } else if(lifetime==(-0x1p+0f)) expiry=UINT32_MAX;
    History_Record_TN record; record.Values[0]=std::bit_cast<std::uint32_t>(event->Weight); record.Values[1]=expiry;
    Copy_Object_Key_Record_Entry(&record.Key,key);
    record.Values[2]=name.c_str()?crc32_bytes_Entry(name.c_str(),static_cast<std::uint32_t>(std::strlen(name.c_str())),0):0;
    Append_History_TN(values,&record); Clear_Object_Key_Record(&record.Key); Clear_Object_Key_Record(&temporary);
    game_stl::Tidy(&name); return true;
}
REIMPL_REPLACE(0x1406faa60, leaf::Record_Perception_History_TN);
}

#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_po/leaf_api_po.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/net/bit_stream.hpp"
#include "game/core/debug.hpp"
namespace {
struct Network_Player_TN { std::uint8_t Pad[0x28]; game_stl::WString Name; std::uint8_t Pad48[4]; std::int32_t Id; std::uint8_t Pad50[8]; std::uint64_t Address; std::uint8_t Pad60[2],Enabled; };
static_assert(offsetof(Network_Player_TN,Name)==0x28);
static_assert(offsetof(Network_Player_TN,Id)==0x4c);
static_assert(offsetof(Network_Player_TN,Address)==0x58);
static_assert(offsetof(Network_Player_TN,Enabled)==0x62);
struct Connect_Packet_TN { void** Vtable; std::uint8_t Pad[0x70]; std::uint32_t Kind; std::uint8_t Pad7c[0x1c]; std::uint64_t Address; };
static_assert(offsetof(Connect_Packet_TN,Kind)==0x78);
static_assert(offsetof(Connect_Packet_TN,Address)==0x98);
}
namespace leaf {
void Send_Dummy_Connect_Packets_TN() {
    auto time=engine::timing::Clock_Ticks();
    if(time-engine::timing::Clock_Origin()-*reimpl::at<std::uint32_t>(0x140a60dd8)<1000) return;
    time=engine::timing::Clock_Ticks();
    *reimpl::at<std::uint32_t>(0x140a60dd8)=time-engine::timing::Clock_Origin();
    game_stl::String message; Construct_Utf8_From_Wide_BV(&message,player_profile::Field<game_stl::WString>(&PlayerProfileClass::Name)->c_str());
    auto* current=static_cast<Network_Player_TN*>(Current_Pointer(::players::Primary_Field<void>()));
    if(*engine::modes::Manager_Field<std::int32_t,0x18>()==4) {
        auto* manager=static_cast<void*>(engine::steam::Get_Lobby());
        auto* name=engine::steam::Persona_Identity(manager);
        if(&message!=name) Assign_String_TA(&message,name->c_str(),name->Size);
    }
    for(std::int32_t i=0;i<*::players::Primary_Field<std::int32_t, 0x28>();++i) {
        auto* player=(*::players::Primary_Field<Network_Player_TN**, 0x20>())[i];
        if(player==current || !player->Enabled || player->Id>=current->Id) continue;
        auto* socket=net::Primary_Handler_As<void>(); if(!socket) continue;
        auto* packet=static_cast<Connect_Packet_TN*>(Acquire_Packet_PO(net::Primary_Packet_Pool(),0)); if(!packet) continue;
        // signature from call site 0x14002db0b: RCX packet only; RDX vtable scratch, slot 0.
        reinterpret_cast<void(*)(void*)>(packet->Vtable[0])(packet); packet->Kind=1;
        net::Write_Packet_Filter(net::Packet_Filter(net::PacketFilterId::Handshake1),packet);
        static_cast<BitStreamClass*>(static_cast<void*>(packet))->Write_CString(message.c_str());
        const auto address=player->Address; std::uint8_t blocked=0; Copy_Word_RW(&packet->Address,&address);
        auto* formatted=reimpl::original<char*(*)(const void*)>(0x140202430)(&player->Address);
        Debug_Printf("Connect_Player_Web - Sending dummy packet to %ls at %s\012",player->Name.c_str(),formatted);
        for(int attempt=0;attempt<2;++attempt) Send_Packet_With_Rate_Limit_BS(socket,packet,&blocked,0);
        net::Return_Packet(net::Primary_Packet_Pool(),packet);
    }
    game_stl::Tidy(&message);
}
REIMPL_REPLACE(0x14002d9d0, leaf::Send_Dummy_Connect_Packets_TN);
}

#include "game/core/thread_lock.hpp"
#include "game/leaf/leaf_cu/leaf_api_cu.hpp"
#include "game/leaf/leaf_qj/leaf_api_qj.hpp"
namespace {
struct Socket_Reference_TN { void** Vtable; };
struct Packet_Reference_TN { std::uint8_t Pad[0x60]; Socket_Reference_TN Reference; };
static_assert(offsetof(Packet_Reference_TN,Reference)==0x60);
struct Packet_Node_TN { Packet_Node_TN *Next,*Previous; Packet_Reference_TN* Value; };
static_assert(offsetof(Packet_Node_TN,Previous)==8);
static_assert(offsetof(Packet_Node_TN,Value)==0x10);
struct Packet_Handler_TN { std::uint8_t Pad[0x88]; Packet_Node_TN* Head; std::uint64_t Size; Socket_Reference_TN* Socket;
    std::uint16_t Port; std::uint8_t Pada2[6]; CRITICAL_SECTION Critical; ThreadLockMutexClass Mutex; };
static_assert(offsetof(Packet_Handler_TN,Head)==0x88);
static_assert(offsetof(Packet_Handler_TN,Size)==0x90);
static_assert(offsetof(Packet_Handler_TN,Socket)==0x98);
static_assert(offsetof(Packet_Handler_TN,Port)==0xa0);
static_assert(offsetof(Packet_Handler_TN,Critical)==0xa8);
static_assert(offsetof(Packet_Handler_TN,Mutex)==0xd0);
struct Socket_Config_TN { std::uint32_t Address; std::uint16_t Port,Padding; std::uint32_t Receive,Send; std::uint16_t Flags; std::uint8_t Tail[6]; };
static_assert(offsetof(Socket_Config_TN,Port)==4);
static_assert(offsetof(Socket_Config_TN,Receive)==8);
static_assert(offsetof(Socket_Config_TN,Send)==12);
static_assert(offsetof(Socket_Config_TN,Flags)==16);
static_assert(sizeof(Socket_Config_TN)==24);
void Lock_Packet_Mutex_TN(ThreadLockMutexClass* mutex,const char* tag) {
    if(WaitForSingleObject(mutex->Mutex,10000)==0) mutex->Owner=tag;
    else Debug_Printf("ThreadLockMutexClass -- %s failed to obtain mutex within 10 seconds (current owner is %s)\012",tag,mutex->Owner?mutex->Owner:"Unknown");
}
void Unlock_Packet_Mutex_TN(ThreadLockMutexClass* mutex) {
    const auto* owner=mutex->Owner; mutex->Owner=nullptr;
    if(!ReleaseMutex(mutex->Mutex)) Debug_Printf("ReleaseMutex failed with error code %d - %s (mutex owner is %s)\012",GetLastError(),"RunDebugBuild",owner);
}
void Socket_Ref_TN(Socket_Reference_TN* reference,std::uint32_t slot) {
    // signature from call sites 0x140205a97/0x140205c40/55/64:
    // RCX reference only; vtable scratch is not an argument. Slots 0/1.
    reinterpret_cast<void(*)(void*)>(reference->Vtable[slot])(reference);
}
}
namespace leaf {

}

#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_or/leaf_api_or.hpp"
#include "game/leaf/leaf_lq/leaf_api_lq.hpp"
namespace {
struct Hash_Node_TN { Hash_Node_TN *Next,*Previous; std::uint32_t First,Second; std::int32_t Index,Count; };
static_assert(offsetof(Hash_Node_TN,Previous)==8);
static_assert(offsetof(Hash_Node_TN,First)==0x10);
static_assert(offsetof(Hash_Node_TN,Second)==0x14);
static_assert(offsetof(Hash_Node_TN,Index)==0x18);
static_assert(offsetof(Hash_Node_TN,Count)==0x1c);
struct Hash_TN { std::uint16_t Flags,Padding; float Load; Hash_Node_TN* Head; std::uint64_t Size;
    game_stl::Vector<Hash_Node_TN*> Buckets; std::uint64_t Mask,Count; };
static_assert(offsetof(Hash_TN,Load)==4);
static_assert(offsetof(Hash_TN,Head)==8);
static_assert(offsetof(Hash_TN,Size)==0x10);
static_assert(offsetof(Hash_TN,Buckets)==0x18);
static_assert(offsetof(Hash_TN,Mask)==0x30);
static_assert(offsetof(Hash_TN,Count)==0x38);
static_assert(sizeof(Hash_TN)==0x40);
struct Signal_Node_TN { Signal_Node_TN *Next,*Previous; std::int32_t Key; std::uint8_t Pad14[4]; game_stl::Vector<void*> Listeners; };
static_assert(offsetof(Signal_Node_TN,Key)==0x10);
static_assert(offsetof(Signal_Node_TN,Listeners)==0x18);
struct Signal_Tables_TN { std::uint8_t Pad[0x48]; game_stl::Vector<void*> Sources; game_stl::Vector<Hash_TN> Tables; };
static_assert(offsetof(Signal_Tables_TN,Sources)==0x48);
static_assert(offsetof(Signal_Tables_TN,Tables)==0x60);
struct Signal_Dispatcher_TN { void* Vtable; Hash_TN Hash; game_stl::Vector<void*> Sources; game_stl::Vector<Hash_TN> Tables; };
static_assert(offsetof(Signal_Dispatcher_TN,Hash)==8);
static_assert(offsetof(Signal_Dispatcher_TN,Sources)==0x48);
static_assert(offsetof(Signal_Dispatcher_TN,Tables)==0x60);
static_assert(sizeof(Signal_Dispatcher_TN)==0x78);
void Construct_Hash_TN(Hash_TN* hash) {
    hash->Flags=0; hash->Load=0; hash->Head=nullptr; hash->Size=0;
    hash->Head=static_cast<Hash_Node_TN*>(game_stl::Game_New(32)); hash->Head->Next=hash->Head->Previous=hash->Head;
    hash->Buckets={}; hash->Mask=7; hash->Count=8; hash->Load=1.0f;
    leaf::Assign_Qword_Storage_KO(&hash->Buckets,16,reinterpret_cast<std::uint64_t>(hash->Head));
}
void Ensure_Signal_Dispatcher_TN() {
    (void)engine::signals::Get_Dispatcher();
}
struct Mod_Key_TN { std::uint32_t First,Second,Unused; std::int32_t Count; };
static_assert(sizeof(Mod_Key_TN)==16);
static_assert(offsetof(Mod_Key_TN,Count)==12);
struct Mod_Record_TN { std::uint8_t Pad[0xc4]; std::uint8_t Selected; std::uint8_t Padc5[0x7b]; game_stl::Vector<Mod_Key_TN> Keys; std::uint8_t Tail[0x80]; };
static_assert(offsetof(Mod_Record_TN,Selected)==0xc4);
static_assert(offsetof(Mod_Record_TN,Keys)==0x140);
static_assert(sizeof(Mod_Record_TN)==0x1d8);
struct Mods_Owner_TN { std::uint8_t Pad[0x2d0]; game_stl::Vector<Mod_Record_TN> Records; std::uint8_t Pad2e8[0x5c]; std::uint8_t Enabled; };
static_assert(offsetof(Mods_Owner_TN,Records)==0x2d0);
static_assert(offsetof(Mods_Owner_TN,Enabled)==0x344);
}
namespace leaf {
void* Find_Common_Mods_TN(void* self) {
    Ensure_Static_String_TN(0x140a61bb8,0x1407e7c10);
    auto* result=reimpl::at<game_stl::Vector<std::uint32_t>>(0x140a61ba0);
    if(result->Last!=result->First) result->Last=result->First;
    auto* owner=static_cast<Mods_Owner_TN*>(self); if(!owner->Enabled) return result;
    Mod_Record_TN* selected=nullptr;
    for(std::int32_t i=0;i<static_cast<std::int32_t>(owner->Records.Last-owner->Records.First);++i)
        if(owner->Records.First[i].Selected) { selected=&owner->Records.First[i]; break; }
    Hash_TN hash; Construct_Hash_TN(&hash);
    for(std::int32_t i=0;i<static_cast<std::int32_t>(selected->Keys.Last-selected->Keys.First);++i) {
        auto* key=&selected->Keys.First[i];
        if(key->Count!=static_cast<std::int32_t>(owner->Records.Last-owner->Records.First)) continue;
        const auto index=reimpl::original<std::int32_t(*)(void*,std::uint32_t,std::uint32_t)>(0x140055600)(&engine::saves::Metadata(),key->First,key->Second);
        if(index==-1) continue;
        const std::uint32_t pair[2]={selected->Keys.First[i].First,selected->Keys.First[i].Second};
        alignas(8) std::uint8_t inserted[16];
        auto** node=static_cast<Hash_Node_TN**>(Insert_Pair_Pointer_LQ(&hash,inserted,pair)); (*node)->Index=index; (*node)->Count=1;
    }
    for(std::int32_t i=0;i<static_cast<std::int32_t>(owner->Records.Last-owner->Records.First);++i) {
        if(owner->Records.First[i].Selected) continue;
        for(std::int32_t j=0;j<static_cast<std::int32_t>(owner->Records.First[i].Keys.Last-owner->Records.First[i].Keys.First);++j) {
            const auto key=owner->Records.First[i].Keys.First[j];
            const auto bucket=((static_cast<std::uint64_t>(key.First)^0xdeadbeefULL)+(static_cast<std::uint64_t>(key.Second)^0xdeadbeefULL))&hash.Mask;
            auto* node=hash.Buckets.First[bucket*2+1];
            if(node==hash.Head) continue;
            for(;;) {
                if(node->First<=key.First) {
                    if(node->First!=key.First) break;
                    if(node->Second<=key.Second) { if(node->Second==key.Second && node!=hash.Head) ++node->Count; break; }
                }
                if(node==hash.Buckets.First[bucket*2]) break;
                node=node->Previous;
            }
        }
    }
    for(auto* node=hash.Head->Next;node!=hash.Head;node=node->Next) {
        if(node->Count!=static_cast<std::int32_t>(owner->Records.Last-owner->Records.First)) continue;
        const auto index=static_cast<std::uint32_t>(node->Index);
        if(result->Last!=result->End) *result->Last++=index;
        else Insert_Dword_Reallocate_TA(result,result->Last,&index);
    }
    foundation::Destroy_Trivial_Hash_Map32(&hash); return result;
}
REIMPL_REPLACE(0x14006e8d0, leaf::Find_Common_Mods_TN);
}

#include "game/leaf/leaf_bu/leaf_api_bu.hpp"
#include "game/leaf/leaf_cf/leaf_api_cf.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
namespace {
struct Type_Count_TN { void* Type; std::uint32_t Count,Padding; };
static_assert(sizeof(Type_Count_TN)==16);
static_assert(offsetof(Type_Count_TN,Count)==8);
struct Count_Node_TN { Count_Node_TN *Left,*Parent,*Right; std::uint8_t Color,Nil; std::uint8_t Pad[6]; std::uint32_t Key,Padding; Type_Count_TN Value; };
static_assert(offsetof(Count_Node_TN,Nil)==0x19);
static_assert(offsetof(Count_Node_TN,Key)==0x20);
static_assert(offsetof(Count_Node_TN,Value)==0x28);
static_assert(sizeof(Count_Node_TN)==0x38);
struct Count_Map_TN { Count_Node_TN* Head; std::uint64_t Size; };
struct Counts_TN { std::uint8_t Pad[0x108]; Count_Map_TN Maps[4]; game_stl::Vector<Type_Count_TN> Lists[4]; };
static_assert(offsetof(Counts_TN,Maps)==0x108);
static_assert(offsetof(Counts_TN,Lists)==0x148);
struct Count_Type_TN { std::uint8_t Pad[0x13]; std::uint8_t Flag13,Flag14; std::uint8_t Pad15[0x107]; std::uint32_t Id; std::uint8_t Pad120[0x1700]; game_stl::String Name; };
static_assert(offsetof(Count_Type_TN,Flag13)==0x13);
static_assert(offsetof(Count_Type_TN,Flag14)==0x14);
static_assert(offsetof(Count_Type_TN,Id)==0x11c);
static_assert(offsetof(Count_Type_TN,Name)==0x1820);
struct Count_Attachment_TN { std::uint8_t Pad[0x31]; std::uint8_t Disabled; };
static_assert(offsetof(Count_Attachment_TN,Disabled)==0x31);
struct Count_Object_TN { std::uint8_t Pad[0x1b0]; Count_Attachment_TN* Attachment; std::uint8_t Pad1b8[0xf8]; void* Container; };
static_assert(offsetof(Count_Object_TN,Attachment)==0x1b0);
static_assert(offsetof(Count_Object_TN,Container)==0x2b0);
struct Dynamic_Objects_TN { void* Vtable; void** Data; std::int32_t Count; std::uint32_t Capacity; };
static_assert(offsetof(Dynamic_Objects_TN,Data)==8);
static_assert(offsetof(Dynamic_Objects_TN,Count)==16);
static_assert(offsetof(Dynamic_Objects_TN,Capacity)==20);
static_assert(sizeof(Dynamic_Objects_TN)==24);
void Destroy_Dynamic_Objects_TN(Dynamic_Objects_TN* vector) {
    reimpl::use_original_vtable(vector,0x140800488);
    if(vector->Data) {
        if(vector->Capacity&0x80000000u) HeapFree(GetProcessHeap(),0,vector->Data);
        else game_stl::Game_Delete(vector->Data,0);
    }
}
bool Has_Type_Name_TN(Count_Type_TN* type) {
    game_stl::String copy;
    leaf::Copy_String_Construct(&copy,&type->Name);
    const bool named=copy.Size!=0; game_stl::Tidy(&copy); return named;
}
void Append_Type_Count_TN(game_stl::Vector<Type_Count_TN>* list,const Type_Count_TN* value) {
    if(list->Last!=list->End) { std::memcpy(list->Last,value,16); ++list->Last; }
    else leaf::Insert_Record16_SL(list,list->Last,value);
}
void Increment_Type_Count_TN(Count_Map_TN* map,std::uint32_t key,const Type_Count_TN* value,bool firstMap) {
    auto* candidate=map->Head; auto* node=candidate->Parent;
    while(!node->Nil) { if(node->Key<key) node=node->Right; else { candidate=node; node=node->Left; } }
    if(!candidate->Nil && key>=candidate->Key && candidate!=map->Head) { ++candidate->Value.Count; return; }
    if(firstMap) { auto* destination=leaf::Find_Or_Insert_U32_Pair_TD(map,&key); std::memcpy(destination,value,16); return; }
    auto* head=map->Head; node=head->Parent; candidate=head;
    struct Location { Count_Node_TN* Parent; std::uint32_t Left,Padding; } location{node,0,0};
    while(!node->Nil) {
        location.Parent=node;
        if(node->Key<key) { node=node->Right; location.Left=0; }
        else { candidate=node; node=node->Left; location.Left=1; }
    }
    if(candidate->Nil || key<candidate->Key) {
        if(map->Size==0x492492492492492ULL) leaf::Throw_Vector_Too_Long_RZ();
        node=static_cast<Count_Node_TN*>(game_stl::Game_New(56)); node->Key=key; node->Value={};
        node->Left=node->Parent=node->Right=head; node->Color=node->Nil=0;
        candidate=static_cast<Count_Node_TN*>(leaf::Insert_Tree_Node_QI(map,&location,node));
    }
    std::memcpy(&candidate->Value,value,16);
}
}
namespace leaf {
void Collect_Type_Counts_TN(void* object,void* output) {
    auto* counts=static_cast<Counts_TN*>(output);
    // signature from call site 0x14010b7f6: RCX object, EDX interface 3; RAX pointer.
    auto* planet=reinterpret_cast<void*(*)(void*,std::uint32_t)>((*static_cast<void***>(object))[2])(object,3);
    auto* direct=static_cast<Object_Array_TN*>(::statics::Field_Subobject_Or_Null<0xb8, 0xd8>(object));
    for(std::int32_t i=0;i<direct->Count;++i) {
        auto* entry=direct->Objects[i]; const auto player=Current_Pointer_Field_4C(::players::Primary_Field<void>());
        if(!Relate_Flag_Owner_Pair_Entry(entry,static_cast<std::uintptr_t>(static_cast<std::uint32_t>(player)),0)) continue;
        auto* type=static_cast<Count_Type_TN*>(GameObject_Get_Effective_Type_OV(direct->Objects[i]));
        Type_Count_TN value; value.Type=type; value.Count=1;
        if(type->Flag14 || type->Flag13) Append_Type_Count_TN(&counts->Lists[0],&value);
        else if(Has_Type_Name_TN(type)) Increment_Type_Count_TN(&counts->Maps[0],type->Id,&value,true);
    }
    for(std::int32_t kind=0;kind<3;++kind) {
        Dynamic_Objects_TN containers{reimpl::at<void>(0x140800488),nullptr,0,0};
        Collect_Objects_By_Tag_BU(planet,object,kind,&containers);
        for(std::int32_t i=0;i<containers.Count;++i) {
            Dynamic_Objects_TN children{reimpl::at<void>(0x140800488),nullptr,0,0}; auto* container=containers.Data[i];
            const auto player=Current_Pointer_Field_4C(::players::Primary_Field<void>());
            if(Relate_Flag_Owner_Pair_Entry(container,static_cast<std::uintptr_t>(static_cast<std::uint32_t>(player)),0)) {
                Append_Contained_Objects_CF(container,&children,0);
                for(std::int32_t j=0;j<children.Count;++j) {
                    auto* child=static_cast<Count_Object_TN*>(children.Data[j]);
                    auto* type=static_cast<Count_Type_TN*>(GameObject_Get_Effective_Type_OV(child));
                    Type_Count_TN value; value.Type=type; value.Count=1;
                    if((child->Attachment && child->Attachment->Disabled) || child->Container!=container) continue;
                    if(::gameobject::Has_Type_Flags_13_14(reinterpret_cast<GameObjectClass*>(child))) Append_Type_Count_TN(&counts->Lists[kind+1],&value);
                    else if(!leaf_c::Bit_Test_Table(reinterpret_cast<leaf_c::BitTableOwner*>(type),5,-1) &&
                            !leaf_c::Bit_Test_Table(reinterpret_cast<leaf_c::BitTableOwner*>(type),4,-1) && Has_Type_Name_TN(type))
                        Increment_Type_Count_TN(&counts->Maps[kind+1],type->Id,&value,false);
                }
            }
            Destroy_Dynamic_Objects_TN(&children);
        }
        Destroy_Dynamic_Objects_TN(&containers);
    }
}
REIMPL_REPLACE(0x14010b7c0, leaf::Collect_Type_Counts_TN);
}

#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_rb/leaf_api_rb.hpp"
#include "game/gameobject/go_b/go_b.hpp"
namespace {
struct Selection_Object_TN { void** Vtable; std::uint8_t Pad08[0x10]; std::uint8_t Membership[8];
    std::uint8_t Pad20[0x58]; float Position[3]; std::uint8_t Pad84[0x2c4]; std::uint8_t Group; };
static_assert(offsetof(Selection_Object_TN,Membership)==0x18);
static_assert(offsetof(Selection_Object_TN,Position)==0x78);
static_assert(offsetof(Selection_Object_TN,Group)==0x348);
struct Selection_Node_TN { Selection_Node_TN *Previous,*Next; void* List; void* Membership; };
static_assert(offsetof(Selection_Node_TN,Next)==8);
static_assert(offsetof(Selection_Node_TN,Membership)==0x18);
struct Selection_List_TN { void* Vtable; Selection_Node_TN Sentinel; std::uint64_t Unused28;
    std::uint32_t Count,Flags; std::int32_t Id; std::uint8_t Pad3c[4]; std::uint64_t Value40; };
static_assert(offsetof(Selection_List_TN,Sentinel)==8);
static_assert(offsetof(Selection_List_TN,Unused28)==0x28);
static_assert(offsetof(Selection_List_TN,Count)==0x30);
static_assert(offsetof(Selection_List_TN,Flags)==0x34);
static_assert(offsetof(Selection_List_TN,Id)==0x38);
static_assert(offsetof(Selection_List_TN,Value40)==0x40);
static_assert(sizeof(Selection_List_TN)==0x48);
Selection_Object_TN* Selection_Object_From_Node_TN(const Selection_Node_TN* node) {
    return node->Membership?reinterpret_cast<Selection_Object_TN*>(static_cast<std::uint8_t*>(node->Membership)-offsetof(Selection_Object_TN,Membership)):nullptr;
}
void* Selection_Group_TN(Selection_Object_TN* object) {
    if(object->Group==0xff) return nullptr;
    // signature from call sites 0x1402fb477/4b0/5a7/5f6/666/8a9/8f6:
    // RCX object, EDX interface 0x16; full RAX group pointer.
    return reinterpret_cast<void*(*)(void*,std::uint32_t)>(object->Vtable[2])(object,0x16);
}
void Append_Selection_TN(Dynamic_Objects_TN* vector,void* object) {
    const auto capacity=static_cast<std::int32_t>(vector->Capacity<<1)>>1;
    if(vector->Count>=capacity) {
        const auto growth=capacity/10<10?10:capacity/10;
        const auto next=static_cast<std::int32_t>(static_cast<std::uint32_t>(capacity)+static_cast<std::uint32_t>(growth));
        if(!next) {
            if(vector->Data) {
                if(vector->Capacity&0x80000000u) HeapFree(GetProcessHeap(),0,vector->Data); else game_stl::Game_Delete(vector->Data,0);
                vector->Capacity&=0x80000000u;
            }
        } else {
            const auto count=static_cast<std::uint64_t>(static_cast<std::int64_t>(next));
            const auto bytes=count>UINT64_MAX/8?UINT64_MAX:count*8;
            if(!vector->Data) {
                vector->Data=vector->Capacity&0x80000000u?static_cast<void**>(HeapAlloc(GetProcessHeap(),0,count*8)):
                    static_cast<void**>(reimpl::original<void*(*)(std::uint64_t)>(0x140769c9c)(bytes));
                vector->Capacity=(vector->Capacity&0x80000000u)|(static_cast<std::uint32_t>(next)&0x7fffffffu);
            } else {
                void** storage;
                if(vector->Capacity&0x80000000u) storage=static_cast<void**>(HeapReAlloc(GetProcessHeap(),0,vector->Data,count*8));
                else {
                    storage=static_cast<void**>(reimpl::original<void*(*)(std::uint64_t)>(0x140769c9c)(bytes));
                    for(std::int32_t i=0;i<(next<capacity?next:capacity);++i) storage[i]=vector->Data[i];
                    game_stl::Game_Delete(vector->Data,0);
                }
                vector->Data=storage; vector->Capacity=(vector->Capacity&0x80000000u)|(static_cast<std::uint32_t>(next)&0x7fffffffu);
                if(next<vector->Count) vector->Count=next;
            }
        }
    }
    vector->Data[vector->Count++]=object;
}
void Issue_Selection_Order_TN(Dynamic_Objects_TN* vector,Selection_Object_TN* object,bool position) {
    Append_Selection_TN(vector,object);
    auto* event=game_stl::Game_New(0x248); if(event) event=leaf::Construct_Select_Event_TA(event);
    leaf::Collect_Unique_Object_Ids(event,vector); leaf::Add_Outgoing_Event_SL(events::Outgoing_Field<void>(),event);
    auto callback=*engine::simulation::Auto_Resolve_Field<void(*)(void*,std::uint8_t),0x20>();
    // signature from call sites 0x1402fb2ef/0x1402fb850/0x1402fbb60:
    // RCX vector, DL true; no return consumed.
    if(callback) callback(vector,1);
    if(position) { float point[3]; std::memcpy(point,object->Position,12); leaf::Set_Mode_Camera_Position_RB(engine::tutorial::Field<void>(0x0),point); }
}
void Clear_Selection_List_TN(Selection_List_TN* list) {
    reimpl::use_original_vtable(list,0x14085b948);
    while(list->Sentinel.Next!=&list->Sentinel) {
        if(!Selection_Object_From_Node_TN(list->Sentinel.Next)) break;
        void* detached; auto* membership=leaf::Take_First_Membership(list,&detached);
        if(membership) {
            auto* object=reinterpret_cast<Selection_Object_TN*>(static_cast<std::uint8_t*>(membership)-offsetof(Selection_Object_TN,Membership));
            if(object) {
                // signature from call sites 0x1402fb9dc/0x1402fbbe0: RCX object only, slot 1.
                reinterpret_cast<void(*)(void*)>(object->Vtable[1])(object);
            }
        }
    }
    leaf::Set_Generic_Multi_Linked_List_Vtable_RW(list);
}
}
namespace leaf {
void Issue_Selected_Object_Order_TN(void*,std::uint8_t prepend) {
    auto* mode=*engine::modes::Manager_Field<Mode_TN*,0x38>(); if(!mode) return;
    auto player=Current_Pointer_Field_4C(::players::Primary_Field<void>());
    auto* selected=static_cast<Selection_List_TN*>(Record72_At_Index_Entry(mode->Objects,player));
    player=Current_Pointer_Field_4C(::players::Primary_Field<void>());
    auto* targets=reinterpret_cast<Selection_List_TN*>(leaf_c::Entry72_At(reinterpret_cast<leaf_c::Entry72Owner*>((*engine::modes::Manager_Field<Mode_TN*,0x38>())->Objects),player));
    Dynamic_Objects_TN vector{reimpl::at<void>(0x140800488),nullptr,0,0};
    if(!targets->Count) {
        for(auto* node=selected->Sentinel.Next;node!=&selected->Sentinel;node=node->Next) {
            auto* object=Selection_Object_From_Node_TN(node);
            if(::gameobject::Is_Selection_Flag_Set(reinterpret_cast<GameObjectClass*>(object))) { Issue_Selection_Order_TN(&vector,object,false); break; }
        }
        Destroy_Dynamic_Objects_TN(&vector); return;
    }
    Selection_List_TN list; reimpl::use_original_vtable(&list,0x14085b948);
    list.Sentinel.Previous=list.Sentinel.Next=&list.Sentinel; list.Sentinel.List=nullptr; list.Sentinel.Membership=nullptr;
    list.Unused28=0; list.Count=0; list.Flags=1; list.Id=-999; list.Value40=0;
    for(auto* node=selected->Sentinel.Next;node!=&selected->Sentinel;node=node->Next) {
        auto* object=Selection_Object_From_Node_TN(node); bool duplicate=false;
        if(object->Group!=0xff) {
            auto* group=Selection_Group_TN(object);
            for(auto* item=list.Sentinel.Next;item!=&list.Sentinel;item=item->Next) {
                auto* previous=Selection_Object_From_Node_TN(item);
                if(previous->Group!=0xff && group==Selection_Group_TN(previous)) { duplicate=true; break; }
            }
        } else if(gameobject::Has_Link_Object_With_Byte_348(reinterpret_cast<GameObjectClass*>(object)) ||
                  reimpl::original<bool(*)(void*)>(0x14039a100)(object)) continue;
        if(duplicate) continue;
        auto* membership=object?object->Membership:nullptr;
        const auto inserted=prepend?Prepend_Intrusive_Membership_BS(&list,membership,1):Attach_Intrusive_Membership_BP(&list,membership,1);
        if(inserted) {
            // signature from call site 0x1402fb531: RCX object only, slot 0.
            reinterpret_cast<void(*)(void*)>(object->Vtable[0])(object);
        }
    }
    bool found=false,issued=false;
    for(auto* node=list.Sentinel.Next;node!=&list.Sentinel;node=node->Next) {
        auto* object=Selection_Object_From_Node_TN(node); auto* group=Selection_Group_TN(object);
        if(!::gameobject::Is_Selection_Flag_Set(reinterpret_cast<GameObjectClass*>(object))) continue;
        bool present=false;
        for(auto* target=targets->Sentinel.Next;target!=&targets->Sentinel;target=target->Next) {
            auto* other=Selection_Object_From_Node_TN(target); auto* otherGroup=Selection_Group_TN(other);
            if(object==other || (group && group==otherGroup)) { present=true; break; }
        }
        if(found && !present) { Issue_Selection_Order_TN(&vector,object,true); issued=true; break; }
        if(present) found=true;
    }
    if(!issued) for(auto* node=list.Sentinel.Next;node!=&list.Sentinel;node=node->Next) {
        auto* object=Selection_Object_From_Node_TN(node); auto* group=Selection_Group_TN(object);
        if(!::gameobject::Is_Selection_Flag_Set(reinterpret_cast<GameObjectClass*>(object))) continue;
        bool present=false;
        for(auto* target=targets->Sentinel.Next;target!=&targets->Sentinel;target=target->Next) {
            auto* other=Selection_Object_From_Node_TN(target); auto* otherGroup=Selection_Group_TN(other);
            if(object==other || (group && group==otherGroup)) { present=true; break; }
        }
        if(!present) { Issue_Selection_Order_TN(&vector,object,true); break; }
    }
    Clear_Selection_List_TN(&list); Destroy_Dynamic_Objects_TN(&vector);
}
REIMPL_REPLACE(0x1402fb150, leaf::Issue_Selected_Object_Order_TN);
}
