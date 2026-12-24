#include "game/leaf/leaf_ad/leaf_api_ad.hpp"
#include "game/ui/contained_widget_slots.hpp"
#include "game/ability/planet_notice.hpp"
#include "game/production/cancellation.hpp"
#include "game/modes/planet_connections.hpp"
#include "game/leaf/leaf_l/flag_value_positive.hpp"
#include "game/events/ev_b/attack_event.hpp"
#include "game/collision/collision_common.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/players/index_lookup.hpp"
#include "game/video/playback.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/ai/perception_tokens.hpp"
#include "game/ai/perceptual_wrappers.hpp"
#include "game/ability/callbacks.hpp"
#include "game/audio/sfx_conversation.hpp"
#include "game/audio/speech_database.hpp"
#include "game/audio/music_database.hpp"
#include "game/audio/music_database.hpp"
#include "game/render/galactic_camera.hpp"
#include "game/config/game_constants.hpp"
#include "game/lua/script/debugger_state.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/simulation/random_state.hpp"
#include "game/lua/script/script_lifetime.hpp"
#include "game/lua/script/string_value.hpp"
#include "game/modes/manager.hpp"
#include "game/events/queue.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/platform/steam_lobby.hpp"
#include "game/audio/audio_constants.hpp"
#include "game/foundation/pointer_vector_access.hpp"
#include "game/audio/sfx_manager.hpp"
#include "game/render/player_palette.hpp"
#include "game/render/global_colors.hpp"
#include "game/render/color_components.hpp"
#include "game/leaf/leaf_a/float4.hpp"
#include "game/foundation/string_case.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/render/cubic_spline.hpp"
#include "game/render/terrain_track.hpp"
#include "game/render/transform_state.hpp"
#include "game/localization/database.hpp"
#include "game/threading/thread_identity.hpp"
// Original names unknown unless a class name is stated. Layouts from native disassembly.
#include "game/players/registry_access.hpp"
#include "game/ui/dialog_storage.hpp"
#include "core/hook.hpp"
#include "game/statics/static_templates.hpp"
#include "game/audio/audition_name.hpp"
#include "game/ui/listbox.hpp"
#include "game/ui/named_control.hpp"
#include "game/io/file_class.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_su/leaf_api_su.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_ty/leaf_api_ty.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_lk/leaf_api_lk.hpp"
#include "game/leaf/leaf_st/leaf_api_st.hpp"
#include "game/leaf/leaf_uq/leaf_api_uq.hpp"
#include "game/leaf/leaf_xn/leaf_api_xn.hpp"
#include "game/gameobject/go_b/go_b.hpp"
#include "game/leaf/leaf_cu/leaf_api_cu.hpp"
#include "game/lua/lua_d/leaf_api_lua_d.hpp"
#include <windows.h>
#include "game/leaf/leaf_bt/leaf_api_bt.hpp"
#include "game/leaf/leaf_cg/leaf_api_cg.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "game/leaf/leaf_uu/leaf_api_uu.hpp"
#include "game/leaf/leaf_oj/leaf_api_oj.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_ih/leaf_api_ih.hpp"
#include "game/leaf/leaf_ur/leaf_api_ur.hpp"
#include "game/foundation/random_hash.hpp"
#include <cmath>
#include "game/statics/singletons.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_bu/leaf_api_bu.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_sy/leaf_api_sy.hpp"
#include "game/leaf/leaf_sz/leaf_api_sz.hpp"
#include "game/leaf/leaf_ni/leaf_api_ni.hpp"
#include "game/leaf/leaf_pt/leaf_api_pt.hpp"
#include "game/leaf/leaf_h/leaf_api_h.hpp"
#include "game/core/debug.hpp"
#include "game/ability/perceptual_evaluator.hpp"
#include "game/leaf/leaf_qr/leaf_api_qr.hpp"
#include "game/leaf/leaf_os/leaf_api_os.hpp"
#include "game/leaf/leaf_xw/leaf_api_xw.hpp"
#include "game/leaf/leaf_cx/leaf_api_cx.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_ci/leaf_api_ci.hpp"
#include "game/leaf/leaf_cw/leaf_api_cw.hpp"
#include "game/leaf/leaf_xj/leaf_api_xj.hpp"
#include "game/leaf/leaf_sl/leaf_api_sl.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_ws/leaf_api_ws.hpp"
#include "game/leaf/leaf_sx/leaf_api_sx.hpp"
#include "game/leaf/leaf_rv/leaf_api_rv.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_yc/leaf_api_yc.hpp"
#include "game/leaf/leaf_xr/leaf_api_xr.hpp"
#include "game/leaf/leaf_xt/leaf_api_xt.hpp"
#include "game/leaf/leaf_xu/leaf_api_xu.hpp"
#include "game/leaf/leaf_xv/leaf_api_xv.hpp"
#include "game/leaf/leaf_bg/leaf_api_bg.hpp"
#include "game/leaf/leaf_im/leaf_api_im.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_lo/leaf_api_lo.hpp"
#include "game/leaf/leaf_sd/leaf_api_sd.hpp"
#include "game/leaf/leaf_cl/leaf_api_cl.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_vr/leaf_api_vr.hpp"
#include "game/statics/msvc_stl.hpp"
#include <cstddef>
#include <cstdint>
#include "game/leaf/leaf_jl/leaf_api_jl.hpp"
#include <cstring>
#include <immintrin.h>
namespace {
#define FIELD(T,M,O) static_assert(offsetof(T,M)==O)
struct Key_Owner_YC { std::uint32_t Values[4]; void* Head; std::uint64_t Size; std::uint32_t Tail[2]; std::uint8_t Flags[2]; };
FIELD(Key_Owner_YC,Values,0); FIELD(Key_Owner_YC,Head,0x10); FIELD(Key_Owner_YC,Size,0x18); FIELD(Key_Owner_YC,Tail,0x20); FIELD(Key_Owner_YC,Flags,0x28);
struct Key_Source_YC { std::uint8_t Pad[0x68]; Key_Owner_YC Key; };
FIELD(Key_Source_YC,Key,0x68);
struct Key_Holder_YC { std::uint8_t Pad[0xb8]; Key_Source_YC* Source; };
FIELD(Key_Holder_YC,Source,0xb8);
struct Blink_Type_YC { std::uint8_t Pad[0x39c]; float Duration; };
FIELD(Blink_Type_YC,Duration,0x39c);
struct Blink_Widget_YC { std::uint8_t Pad00[0x80]; Blink_Type_YC* Type; std::uint8_t Pad88[0x28]; float Alpha; std::uint8_t PadB4[0x670]; float Color[4]; std::uint8_t Pad734[0x90]; std::uint8_t Blinking; std::uint8_t Pad7c5[0xb]; float Remaining; std::uint8_t Phase; std::uint8_t Pad7d5[0xc]; std::uint8_t UpdateColor; };
FIELD(Blink_Widget_YC,Type,0x80); FIELD(Blink_Widget_YC,Alpha,0xb0); FIELD(Blink_Widget_YC,Color,0x724); FIELD(Blink_Widget_YC,Blinking,0x7c4); FIELD(Blink_Widget_YC,Remaining,0x7d0); FIELD(Blink_Widget_YC,Phase,0x7d4); FIELD(Blink_Widget_YC,UpdateColor,0x7e1);
struct Spline_Mesh_YC { std::uint8_t Pad00[0x20]; std::uint8_t Spline[0xcc]; std::int32_t Selected; std::uint64_t State; std::uint32_t StateTail; std::uint8_t PadFc[0x6c]; void* BufferA; void* BufferB; std::uint64_t Counts[4]; std::uint32_t Count; std::uint32_t Tail[2]; std::uint8_t Pad1a4[0xc]; game_stl::Vector<std::uint32_t> Segments; std::uint8_t Pad1c8[0x18]; std::uint32_t Segment; std::uint8_t Pad1e4[4]; std::uint64_t State1e8; float Transform[12]; void* Resource; game_stl::String Name; std::uint8_t Pad248[8]; game_stl::Vector<std::uint32_t> OtherSegments; };
FIELD(Spline_Mesh_YC,Spline,0x20); FIELD(Spline_Mesh_YC,Selected,0xec); FIELD(Spline_Mesh_YC,State,0xf0); FIELD(Spline_Mesh_YC,StateTail,0xf8); FIELD(Spline_Mesh_YC,BufferA,0x168); FIELD(Spline_Mesh_YC,BufferB,0x170); FIELD(Spline_Mesh_YC,Counts,0x178); FIELD(Spline_Mesh_YC,Count,0x198); FIELD(Spline_Mesh_YC,Tail,0x19c); FIELD(Spline_Mesh_YC,Segments,0x1b0); FIELD(Spline_Mesh_YC,Segment,0x1e0); FIELD(Spline_Mesh_YC,State1e8,0x1e8); FIELD(Spline_Mesh_YC,Transform,0x1f0); FIELD(Spline_Mesh_YC,Resource,0x220); FIELD(Spline_Mesh_YC,Name,0x228); FIELD(Spline_Mesh_YC,OtherSegments,0x250);
bool Restricted_Thread_YC() { return (*reimpl::at<std::uint32_t(*)()>(reimpl::Import::KERNEL32_GetCurrentThreadId))()==*engine::threading::Main_Id_Field<std::uint32_t>() && *engine::graphics::Render_Pass_Active_Field<std::uint8_t>()!=0; }
struct Lua_Args_YC { std::uint8_t Pad[0x10]; void** First; void** Last; };
FIELD(Lua_Args_YC,First,0x10); FIELD(Lua_Args_YC,Last,0x18);
struct Lua_Type_YC { void* Name; Lua_Type_YC* Base; };
FIELD(Lua_Type_YC,Base,8);
struct Lua_Number_YC { void** Vtable; std::uint64_t Pad; double Value; };
FIELD(Lua_Number_YC,Vtable,0); FIELD(Lua_Number_YC,Value,0x10);
}
namespace leaf {
bool Object_Key_Matches_Global_YC(void* self) {
    auto* p=static_cast<Key_Holder_YC*>(self);
    if(!p->Source) return false;
    Key_Owner_YC copy;
    Copy_Object_Key_Owner_XR(&copy,&p->Source->Key);
    const bool matches=copy.Values[1]==*reimpl::at<std::uint32_t>(0x140a10ff8);
    leaf::Reset_Map_Pair_JL(&copy);
    return matches;
}
REIMPL_REPLACE(0x140084b40,leaf::Object_Key_Matches_Global_YC);
// Callback stored at 0x140a1b830; all return values are ignored by the command dispatcher.
void Queue_Selection_And_Play_Sound_YC() {
    Queue_Selection_Event_29();
    auto* event=*audio::Audio_Constants_Field<void*,0x188>();
    if(event) Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),event,0.0f,0,0);
}
REIMPL_REPLACE(0x1403474e0,leaf::Queue_Selection_And_Play_Sound_YC);
extern "C" void* Owned_Named_Method_1403474e0() noexcept {return reinterpret_cast<void*>(&leaf::Queue_Selection_And_Play_Sound_YC);}
// Virtual update at 0x1408641d8; base update is a direct call.
void Update_Blink_Widget_YC(void* self,float delta) {
    auto* p=static_cast<Blink_Widget_YC*>(self);
    Update_Widget_Animation_XU(p,delta);
    if(p->UpdateColor) {
        Store_Byte_As_Unit_Float_LO_Entry(p->Color,static_cast<std::uint8_t>(_mm_cvttss_si32(_mm_set_ss(p->Alpha))));
        engine::graphics::Set_Color_Green(p->Color,static_cast<std::uint8_t>(_mm_cvttss_si32(_mm_set_ss(p->Alpha))));
        engine::graphics::Set_Color_Blue(p->Color,static_cast<std::uint8_t>(_mm_cvttss_si32(_mm_set_ss(p->Alpha))));
    }
    if(p->Blinking) {
        p->Remaining=p->Remaining-delta;
        if(0.0f>=p->Remaining) { p->Remaining=p->Type?p->Type->Duration:0.0f; p->Phase=p->Phase==0; }
    }
}
REIMPL_REPLACE(0x140350840,leaf::Update_Blink_Widget_YC);
void Append_Spline_Point_YC(void* self,const float* point) {engine::graphics::Append_Terrain_Track_Point(*static_cast<engine::graphics::Terrain_Spline*>(self),{point[0],point[1],point[2]});}
REIMPL_REPLACE(0x140155f10,leaf::Append_Spline_Point_YC);
void Reset_Spline_Mesh_YC(void* self) {engine::graphics::Reset_Terrain_Track(*static_cast<engine::graphics::Terrain_Spline*>(self));}
REIMPL_REPLACE(0x140153f80,leaf::Reset_Spline_Mesh_YC);
void Play_Selected_Audio_YC() {
    const auto index=*reimpl::at<std::int32_t>(0x140a1223c);
    if(index<0) return;
    game_stl::String name; game_stl::Construct_Empty(&name);
    auto* source=static_cast<game_stl::String*>(Get_Record32_SD(*reimpl::at<void*>(0x140a625f8),static_cast<std::uint32_t>(index)));
    if(&name!=source) Assign_String_TA(&name,source->c_str(),source->Size);
    const auto language=localization::Current_As<std::uint32_t>();
    localization::Current_As<std::uint32_t>()=*reimpl::at<std::uint32_t>(0x140a625f4);
    auto* event=Find_Cinematic_By_Alias_CL(audio::Speech_Field<void,0x0>(),reinterpret_cast<const std::string*>(&name));
    if(event) Queue_Speech_Event_BQ(audio::Speech_Field<void,0x0>(),event);
    else { event=Find_SFX_By_Alias_CL(audio::Primary_Sound_Manager_Field<void,0x0>(),reinterpret_cast<const std::string*>(&name)); if(event) Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),event,1.0f,0,0); }
    localization::Current_As<std::uint32_t>()=language;
    if(name.Capacity>=16) game_stl::Deallocate_Bytes(name.Pointer,name.Capacity+1);
}
REIMPL_REPLACE(0x140123b40,leaf::Play_Selected_Audio_YC);
std::uint32_t TaskForce_Release_Forces_YC(void* self,void* script,void* arguments) {
    auto* args=static_cast<Lua_Args_YC*>(arguments);
    const auto count=args->Last-args->First;
    if(count!=1) { Script_Error_VR(script,"Release_Forces - Invalid number of parameters.  Expected 1, got %d.",count); return 0; }
    auto* number=static_cast<Lua_Number_YC*>(*args->First);
    bool valid=false;
    if(number) {
        // Signature from call site 0x1405fdb59: RCX=Lua value, RDX=script and R8=argument count remain defined entry/loaded values; RAX is a pointer. Slot 4 type info.
        using Type=Lua_Type_YC*(*)(void*,void*,std::uint64_t);
        for(auto* type=reinterpret_cast<Type>(number->Vtable[4])(number,script,1);type;type=type->Base) if(engine::lua::Type_Matches(type,0x140a157c0)) { valid=true; break; }
    }
    if(!valid) number=nullptr;
    if(!valid || 0.0>number->Value || number->Value>1.0) Script_Error_VR(script,"Release_Forces - Invalid type for parameter 1.  Expected number between 0 and 1.");
    // Signature from call site 0x1405fdb96: RCX=TaskForceClass, XMM1=float fraction. RDX is volatile after Script_Error/type-info and is not an argument. Slot 22.
    using Release=void(*)(void*,float);
    (*reinterpret_cast<Release**>(self))[22](self,static_cast<float>(number->Value));
    return 0;
}
REIMPL_REPLACE(0x1405fdb00,leaf::TaskForce_Release_Forces_YC);
}

namespace {
// VisiblePerceptualEvaluatorClass<T>: callbacks at +0x88, evaluation mask +0x98, cache tree +0xa0.
struct Land_Evaluator_YC { std::uint8_t Pad00[0x98]; void* Target; std::uint8_t PadA0[8]; void* Location; };
FIELD(Land_Evaluator_YC,Target,0x98); FIELD(Land_Evaluator_YC,Location,0xa8);
struct Command_Object_YC { std::uint8_t Pad00[0x50]; std::uint32_t Id; std::uint8_t Pad54[0x3c]; void* Owner; std::uint8_t Pad98[0x10]; std::int32_t Index; };
FIELD(Command_Object_YC,Id,0x50); FIELD(Command_Object_YC,Owner,0x90); FIELD(Command_Object_YC,Index,0xa8);
struct Command_Type_YC { game_stl::String Name; std::int32_t Kind; };
FIELD(Command_Type_YC,Name,0); FIELD(Command_Type_YC,Kind,0x20);
struct Command_Target_YC { std::uint8_t Pad00[0x10]; void* Object; std::uint8_t Pad18[8]; Command_Type_YC* Type; };
FIELD(Command_Target_YC,Object,0x10); FIELD(Command_Target_YC,Type,0x20);
struct Pending_Command_YC { Command_Target_YC* Target; std::uint64_t Unknown; std::uint32_t Frames; std::uint32_t State; std::uint8_t Active; std::uint8_t Pad19[7]; };
FIELD(Pending_Command_YC,Target,0); FIELD(Pending_Command_YC,Frames,0x10); FIELD(Pending_Command_YC,State,0x14); FIELD(Pending_Command_YC,Active,0x18); static_assert(sizeof(Pending_Command_YC)==0x20);
struct Command_Owner_YC { std::uint8_t Pad00[0x870]; Pending_Command_YC* Pending; std::int32_t Count; };
FIELD(Command_Owner_YC,Pending,0x870); FIELD(Command_Owner_YC,Count,0x878);
struct Mode_With_Story_YC { std::uint8_t Pad00[0xa0]; std::uint8_t Story[8]; };
FIELD(Mode_With_Story_YC,Story,0xa0);
struct Drag_Info_YC { std::uint8_t Pad00[0x336]; std::int8_t Marker; };
FIELD(Drag_Info_YC,Marker,0x336);
struct Drag_Unit_YC { std::uint8_t Pad00[0x50]; std::uint32_t Id; std::uint8_t Pad54[0x244]; void* Type; std::uint8_t Pad2a0[0x10]; Drag_Info_YC* Info; };
FIELD(Drag_Unit_YC,Id,0x50); FIELD(Drag_Unit_YC,Type,0x298); FIELD(Drag_Unit_YC,Info,0x2b0);
}
namespace leaf {
// GalacticGamePerceptualEvaluatorClass; preserves the final insertion's AL result.
bool Register_Galactic_Evaluators_YC(void* self) {
    Register_Game_Evaluators_XW(self);
    if (const auto token = engine::ai::Perception_Token_Slot(0x140a43fb0); token != -1)
        Insert_Evaluator_Record_QR(self,token,engine::ai::New_Cached_Evaluator(engine::ai::Cached_Evaluator_Kind::GalacticGame,0x14066e220,7));
    if (const auto token = engine::ai::Perception_Token_Slot(0x140a43fb4); token != -1)
        Insert_Evaluator_Record_QR(self,token,engine::ai::New_Cached_Evaluator(engine::ai::Cached_Evaluator_Kind::GalacticGame,0x14066e2c0,7));
    void* value=Create_Game_Force_Evaluator_CX(*engine::ai::Perception_Token_Field<std::int32_t,0x140a43c78>(),*engine::ai::Perception_Token_Field<std::int32_t,0x140a43c7c>());
    Insert_Evaluator_Record_QR(self,*engine::ai::Perception_Token_Field<std::uint32_t,0x140a43c78>(),value);
    value=Create_Game_Force_Evaluator_CX(*engine::ai::Perception_Token_Field<std::int32_t,0x140a43c7c>(),*engine::ai::Perception_Token_Field<std::int32_t,0x140a43c78>());
    return Insert_Evaluator_Record_QR(self,*engine::ai::Perception_Token_Field<std::uint32_t,0x140a43c7c>(),value);
}
REIMPL_REPLACE(0x14066e380,leaf::Register_Galactic_Evaluators_YC);
bool Register_Land_Unit_Evaluators_YC(void* self) {
    auto* p=static_cast<Land_Evaluator_YC*>(self);
    Register_Tactical_Unit_Evaluators_XW(p);
    p->Location=Create_Land_Location_Evaluator_OS();
    if(p->Target && p->Location) engine::ai::Set_Location_Target(p->Location,p->Target);
    constexpr std::uintptr_t keys[]{0x140a43ef0,0x140a43ef4,0x140a43f70,0x140a43f6c,0x140a43f8c};
    constexpr std::uintptr_t callbacks[]{0x1406d7170,0x1406d71b0,0x1406d7200,0x1406d71f0,0x1406d72c0};
    for(unsigned i=0;i<5;++i) { auto* value=engine::ai::New_Cached_Evaluator(engine::ai::Cached_Evaluator_Kind::TacticalUnit,callbacks[i],i<2?-1:5); Insert_Evaluator_Record_QR(p,*reinterpret_cast<std::uint32_t*>(&engine::ai::Perception_Token_Slot(keys[i])),value); }
    return Insert_Evaluator_Record_QR(p,*engine::ai::Perception_Token_Field<std::uint32_t,0x140a43e08>(),p->Location);
}
REIMPL_REPLACE(0x1406d7370,leaf::Register_Land_Unit_Evaluators_YC);
void Issue_Attack_Command_YC(void* self,void* object,void* target,std::uint8_t flag,std::uint8_t playSound) {
    auto* p=static_cast<Command_Owner_YC*>(self); auto* t=static_cast<Command_Target_YC*>(target);
    Clear_Selection_And_Release_Objects_BV(p);
    void* event=game_stl::Game_New(0x258); if(event) event=events::Construct_Attack_Event(event);
    std::int32_t kind=0;
    if(t) {
        kind=t->Type->Kind;
        auto* mode=*engine::modes::Manager_Field<Mode_With_Story_YC*,0x38>();
        Story_Attack_Hardpoint(mode->Story,reinterpret_cast<const std::string*>(&t->Type->Name));
        if(object && p->Count>0) { auto* pending=p->Pending; const auto count=p->Count; for(std::int64_t i=0;i<count;++i,++pending) if(pending && pending->Target==t && t->Object==object) { pending->Frames=60; pending->State=3; pending->Active=1; break; } }
    }
    const auto control=reimpl::original<std::uint8_t(*)()>(0x14020e2b0)();
    Set_Command_Objects_CI(event,static_cast<std::int32_t>(static_cast<Command_Object_YC*>(object)->Id),kind,flag,control,nullptr,0);
    Add_Outgoing_Event_SL(events::Outgoing_Field<void>(),event);
    if(playSound==1) Play_Selection_Command_SFX_XJ(p,object,target,nullptr);
    Set_Group_Movement_State_CW(p,object);
}
REIMPL_REPLACE(0x14003c220,leaf::Issue_Attack_Command_YC);
void Drag_Fleet_Unit_YC(void* self,void* source,void* destination,void* context) {
    // The callback receives the hit pad first and the dragged pad second.
    if (!self || !source || !destination || source==destination) return;
    const auto pad = static_cast<Command_Object_YC*>(source)->Index;
    const auto& bases = engine::ui::Contained_Widget_Bases;
    if (pad!=bases[0]-1 && pad!=bases[1]-1 && pad!=bases[2]-1) return;
    auto* adjacent = reinterpret_cast<Command_Object_YC*>(leaf_c::Global_Table72_Value(pad+1));
    auto* owner = static_cast<Command_Object_YC*>(destination)->Owner;
    if (!adjacent || !adjacent->Owner || !owner || engine::ui::Named_Binding(pad)!=source) return;
    auto* unit = reinterpret_cast<Drag_Unit_YC*>(leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(destination),0));
    if (!unit || !unit->Type) return;
    auto* type = static_cast<leaf_c::BitTableOwner*>(unit->Type);
    if (!type->Tables[2].Bits) return;
    if (leaf_c::Bit_Test_Table(type,44,2)) {
        Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),*audio::Audio_Constants_Field<void*,0x68>(),0.0f,0,0);
        return;
    }
    if (adjacent->Owner!=owner) {
        if (!Try_Drop_Fleet_Unit_WS(self,source,destination,context,false)) return;
    } else {
        if (!unit->Info) return;
        if (unit->Info->Marker!=-1) Clear_Contained_GUI_Indices_SX(self,unit->Info);
    }
    Dispatch_GUI_Index_AD(unit,*engine::config::Game_Constants_Field<std::int32_t,0x120b0>());
}
REIMPL_REPLACE(0x1403d63f0,leaf::Drag_Fleet_Unit_YC);
}

namespace {
struct Task_Type_YC { std::uint8_t Pad00[0x1470]; void* GalacticSound; std::uint8_t Pad1478[0x38]; void* TacticalSound; std::uint8_t Pad14b8[0x108]; void* Speech; };
FIELD(Task_Type_YC,GalacticSound,0x1470); FIELD(Task_Type_YC,TacticalSound,0x14b0); FIELD(Task_Type_YC,Speech,0x15c0);
struct Ability_Type_YC { std::uint8_t Pad00[0xf8]; game_stl::String Name; std::uint8_t Pad118[0x1138]; void* Sound; };
FIELD(Ability_Type_YC,Name,0xf8); FIELD(Ability_Type_YC,Sound,0x1250);
struct Ability_Object_YC { void** Vtable; std::uint8_t Pad08[0x108]; void* Group; std::uint8_t Pad118[0x180]; Ability_Type_YC* Type; std::uint8_t Pad2a0[0xd8]; std::int8_t Marker; };
FIELD(Ability_Object_YC,Vtable,0); FIELD(Ability_Object_YC,Group,0x110); FIELD(Ability_Object_YC,Type,0x298); FIELD(Ability_Object_YC,Marker,0x378);
struct Ability_Command_YC { std::uint8_t Pad00[0x1ae8]; void* SelectionVtable; Ability_Object_YC** Objects; std::int32_t Count; };
FIELD(Ability_Command_YC,SelectionVtable,0x1ae8); FIELD(Ability_Command_YC,Objects,0x1af0); FIELD(Ability_Command_YC,Count,0x1af8);
struct Activation_Faction_YC { std::uint8_t Pad00[0x20b0]; float Delay; std::uint8_t Pad20b4[0x10]; float Color[3]; std::uint8_t Pad20d0[0x30]; void* OwnSound; std::uint8_t Pad2108[8]; void* AllySound; };
FIELD(Activation_Faction_YC,Delay,0x20b0); FIELD(Activation_Faction_YC,Color,0x20c4); FIELD(Activation_Faction_YC,OwnSound,0x2100); FIELD(Activation_Faction_YC,AllySound,0x2110);
struct Activation_Player_YC { std::uint8_t Pad[0x68]; Activation_Faction_YC* Faction; };
FIELD(Activation_Player_YC,Faction,0x68);
struct Activation_YC { void** Vtable; std::uint8_t Pad08[0x10]; std::int32_t State; std::int32_t Player; std::uint32_t Pad20; std::int32_t Delay; std::int32_t Pending; std::uint8_t Pad2c[0xc]; Ability_Object_YC** Objects; std::int32_t Count; std::uint8_t Pad44[0x1c]; std::uint64_t Start; std::uint64_t End; float Color[3]; std::uint8_t Pad7c[2]; std::uint8_t Disabled; };
FIELD(Activation_YC,Vtable,0); FIELD(Activation_YC,State,0x18); FIELD(Activation_YC,Player,0x1c); FIELD(Activation_YC,Delay,0x24); FIELD(Activation_YC,Pending,0x28); FIELD(Activation_YC,Objects,0x38); FIELD(Activation_YC,Count,0x40); FIELD(Activation_YC,Start,0x60); FIELD(Activation_YC,End,0x68); FIELD(Activation_YC,Color,0x70); FIELD(Activation_YC,Disabled,0x7e);
}
namespace leaf {
bool Remove_Task_Of_Type_YC(void* self,void* owner,std::int32_t index,void* type,void* player,std::uint8_t refund) {
    if(!engine::production::Cancel_Order(self,owner,index,player,refund==1,
                                         engine::production::Cancel_Target::Last_Of_Type,type))return false;
    auto* t=static_cast<Task_Type_YC*>(type);
    if(t->Speech) { Queue_Speech_Event_BQ(audio::Speech_Field<void,0x0>(),t->Speech); return true; }
    if(Current_Pointer(::players::Primary_Field<void>())!=player) return true;
    auto* mode=*engine::modes::Manager_Field<void*,0x38>(); if(!mode) return true;
    // Signature from call site 0x14040370f: RCX=mode, AL tested; other arguments volatile after Current_Pointer. Slot 31.
    using ModeQuery=std::uint8_t(*)(void*);
    void* sound;
    if((*reinterpret_cast<ModeQuery**>(mode))[31](mode)==1) sound=t->GalacticSound;
    else { mode=*engine::modes::Manager_Field<void*,0x38>(); if(!mode) return true;
        // Signature from call site 0x140403731: RCX=reloaded mode; AL tested. Slot 30.
        if((*reinterpret_cast<ModeQuery**>(mode))[30](mode)!=1) return true;
        sound=t->TacticalSound;
    }
    if(sound) Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),sound,0.0f,0,0);
    return true;
}
REIMPL_REPLACE(0x1404035d0,leaf::Remove_Task_Of_Type_YC);
void Invoke_Instant_Stun_YC(void* self,std::int32_t ability,std::uintptr_t pass_r8,std::uintptr_t pass_r9) {
    auto* p=static_cast<Ability_Command_YC*>(self); if(ability!=23 || p->Count<=0) return;
    auto* object=p->Objects[0];
    // GameObjectClass slot 2 Get_Behavior; signature from call sites 0x1402f973e/0x1402f9790: RCX=object, EDX=behavior id; pointer result.
    using Behavior=void*(*)(void*,std::uint32_t,std::uintptr_t,std::uintptr_t);
    bool queried=false;
    if(object->Marker!=-1) { auto* behavior=reinterpret_cast<Behavior>(object->Vtable[2])(object,70,pass_r8,pass_r9); queried=true; if(!behavior) return; if(!Slot_Value_Nonpositive(behavior,23)) { Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),*audio::Audio_Constants_Field<void*,0x68>(),0.0f,0,0); return; } }
    auto* behavior=reinterpret_cast<Behavior>(object->Vtable[2])(object,22,queried?0:pass_r8,queried?0:pass_r9);
    if(behavior) { if(!object->Group) return; object=static_cast<Ability_Object_YC*>(Get_First_Node_Link(object->Group)); if(!object) return; }
    Debug_Printf("CommandBarClass::Invoke_Instant_Area_Effect_Stun_Ability - %s (%d)\012",object->Type->Name.c_str(),23);
    void* event=game_stl::Game_New(0x268); if(event) event=Construct_SetUnitAbilityModeEvent_Entry(event,1);
    float position[3]{0.0f,0.0f,0.0f};
    const auto player=Current_Pointer_Field_4C(::players::Primary_Field<void>());
    Initialize_Object_Command_BU(event,&p->SelectionVtable,23,static_cast<std::uint32_t>(player),position,1,0x3fffff);
    Add_Outgoing_Event_SL(events::Outgoing_Field<void>(),event);
}
REIMPL_REPLACE(0x1402f96f0,leaf::Invoke_Instant_Stun_YC);
void Activate_Unit_Entry_YC(void* self,std::int32_t player,std::uintptr_t pass_r8,std::uintptr_t pass_r9) {
    auto* p=static_cast<Activation_YC*>(self); if(player==-1) return;
    // Signature from call site 0x14053309b: RCX=self, EDX=player and untouched R8/R9; EAX tested. Slot 9.
    using Query=std::int32_t(*)(void*,std::int32_t,std::uintptr_t,std::uintptr_t);
    if(reinterpret_cast<Query>(p->Vtable[9])(p,player,pass_r8,pass_r9)!=0 || p->Disabled==1 || p->Pending>0 || p->Player!=-1 || p->State!=0) return;
    // Signature from call site 0x1405330de: RCX=self, EDX=player; other registers volatile. Slot 8.
    using Set=void(*)(void*,std::int32_t); reinterpret_cast<Set>(p->Vtable[8])(p,player);
    auto* owner=static_cast<Activation_Player_YC*>(::players::Native_Index_Lookup<void*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),player));
    auto* faction=owner->Faction; p->Player=player;
    tiny::Set_Dword_Field<0x18>(p,1);
    p->Delay=_mm_cvttss_si32(_mm_set_ss(static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>())*faction->Delay));
    p->Color[0]=faction->Color[0]; p->Color[1]=faction->Color[1]; p->Color[2]=faction->Color[2]; p->Start=0; p->End=0;
    // SpaceRetreatCoordinatorClass slot 10, 0x140534b20, reads only RCX; the color floats are incidental stores.
    using Activated=void(*)(void*); reinterpret_cast<Activated>(p->Vtable[10])(p);
    Orient_Units_From_Entry_NI(p); Set_Object_List_Counters_PT(p,0); reimpl::original<void(*)(void*)>(0x14033fce0)(p);
    auto* current=static_cast<Activation_Player_YC*>(Current_Pointer(::players::Primary_Field<void>())); faction=current->Faction;
    void* sound=nullptr;
    if(current==owner) { const auto count=p->Count; for(std::int32_t i=0;i<count;++i) if(p->Objects[i] && p->Objects[i]->Type->Sound) { sound=p->Objects[i]->Type->Sound; break; } if(!sound) sound=faction->OwnSound; }
    else { if(collision::Owners_Related(current,owner)!=1) return; sound=faction->AllySound; }
    if(sound) Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),sound,0.0f,0,0);
}
REIMPL_REPLACE(0x140533080,leaf::Activate_Unit_Entry_YC);
}

namespace {
void Heap_Text_YC(game_stl::String* text,const char* value,std::uint64_t length) {
    text->Pointer=static_cast<char*>(game_stl::Game_New(0x20)); text->Size=length; text->Capacity=31; std::memcpy(text->Pointer,value,static_cast<std::size_t>(length+1));
}
void Empty_Wide_YC(game_stl::WString* text) { text->Pointer=nullptr; text->Size=0; text->Capacity=7; }
struct Corruption_Planet_YC { std::uint8_t Pad00[0x2e2]; std::uint8_t BusyA,BusyB; std::uint8_t Pad2e4[0x10]; std::int32_t Owner; };
FIELD(Corruption_Planet_YC,BusyA,0x2e2); FIELD(Corruption_Planet_YC,BusyB,0x2e3); FIELD(Corruption_Planet_YC,Owner,0x2f4);
struct Corruption_Type_YC { std::uint8_t Pad00[0x140]; game_stl::WString Name; };
FIELD(Corruption_Type_YC,Name,0x140);
struct Corruption_Object_YC { void** Vtable; std::uint8_t Pad08[0x50]; std::int32_t Owner; std::uint8_t Pad5c[0x5c]; Corruption_Planet_YC* Planet; std::uint8_t PadC0[0x1d8]; Corruption_Type_YC* Type; };
FIELD(Corruption_Object_YC,Vtable,0); FIELD(Corruption_Object_YC,Owner,0x58); FIELD(Corruption_Object_YC,Planet,0xb8); FIELD(Corruption_Object_YC,Type,0x298);
struct Corruption_Effect_YC { void** Vtable; std::uint8_t Pad08[0x170]; std::uint32_t RequiresOwner; float Scale; };
FIELD(Corruption_Effect_YC,Vtable,0); FIELD(Corruption_Effect_YC,RequiresOwner,0x178); FIELD(Corruption_Effect_YC,Scale,0x17c);
struct Bombard_Clock_YC { std::uint8_t Pad00[0x10]; std::uint32_t Frame; };
FIELD(Bombard_Clock_YC,Frame,0x10);
struct Bombard_Record_YC { std::uint8_t Unknown00; std::uint8_t Active; std::uint8_t Pad02[0xa]; std::int32_t Start; std::uint32_t Frame; std::uint8_t Pad14[0xc]; std::uint8_t Pending; std::uint8_t Pad21[3]; std::uint32_t End; std::uint64_t Handle; float Position[3]; std::int32_t Variant; std::uint8_t Pad40[8]; };
FIELD(Bombard_Record_YC,Active,1); FIELD(Bombard_Record_YC,Start,0xc); FIELD(Bombard_Record_YC,Frame,0x10); FIELD(Bombard_Record_YC,Pending,0x20); FIELD(Bombard_Record_YC,End,0x24); FIELD(Bombard_Record_YC,Handle,0x28); FIELD(Bombard_Record_YC,Position,0x30); FIELD(Bombard_Record_YC,Variant,0x3c); static_assert(sizeof(Bombard_Record_YC)==0x48);
struct Bombard_Faction_YC { std::uint8_t Pad00[0x27c0]; float Windup; std::uint8_t Pad27c4[4]; float Delay; };
FIELD(Bombard_Faction_YC,Windup,0x27c0); FIELD(Bombard_Faction_YC,Delay,0x27c8);
struct Bombard_Player_YC { std::uint8_t Pad00[0x28]; game_stl::WString Name; std::uint8_t Pad48[0x20]; Bombard_Faction_YC* Faction; };
FIELD(Bombard_Player_YC,Name,0x28); FIELD(Bombard_Player_YC,Faction,0x68);
struct Bombard_YC { std::uint8_t Enabled; std::uint8_t Pad01[7]; Bombard_Clock_YC* Clock; std::uint8_t Pad10[0x10]; Bombard_Record_YC* Records; std::uint8_t Pad28[0x20]; Bombard_Faction_YC* Override; float Delay; };
FIELD(Bombard_YC,Enabled,0); FIELD(Bombard_YC,Clock,8); FIELD(Bombard_YC,Records,0x20); FIELD(Bombard_YC,Override,0x48); FIELD(Bombard_YC,Delay,0x50);
struct Bombard_State_YC { std::uint8_t Pad00[8]; std::int32_t State; };
FIELD(Bombard_State_YC,State,8);
struct Bombard_Controller_YC { std::uint8_t Pad00[0x1c8]; Bombard_State_YC* State; };
FIELD(Bombard_Controller_YC,State,0x1c8);
struct Bombard_Behavior_YC { std::uint8_t Pad00[0x28]; Bombard_Controller_YC* Controller; };
FIELD(Bombard_Behavior_YC,Controller,0x28);
struct Bombard_Object_Type_YC { std::uint8_t Pad00[0x21f4]; float Radius; };
FIELD(Bombard_Object_Type_YC,Radius,0x21f4);
struct Bombard_Object_YC { void** Vtable; std::uint8_t Pad08[0x70]; float Position[3]; std::uint8_t Pad84[0x214]; Bombard_Object_Type_YC* Type; };
FIELD(Bombard_Object_YC,Vtable,0); FIELD(Bombard_Object_YC,Position,0x78); FIELD(Bombard_Object_YC,Type,0x298);
struct Pointer_Result_YC { void* Vtable; Bombard_Object_YC** Data; std::int32_t Count; };
FIELD(Pointer_Result_YC,Data,8); FIELD(Pointer_Result_YC,Count,0x10);
struct Game_Mode_YC { void** Vtable; std::uint8_t Pad08[0x10]; void* Objects; std::uint8_t Pad20[0x80]; std::uint8_t Story[8]; };
FIELD(Game_Mode_YC,Vtable,0); FIELD(Game_Mode_YC,Objects,0x18); FIELD(Game_Mode_YC,Story,0xa0);
}
namespace leaf {
bool Begin_Corruption_Effect_YC(void* self,void* target,void* object,std::uintptr_t pass_r9) {
    auto* p=static_cast<Corruption_Effect_YC*>(self); auto* unit=static_cast<Corruption_Object_YC*>(object);
    // Signature from call site 0x1406f614c: RCX=self, RDX=target, R8=object, R9 untouched; AL tested. Slot 5.
    using Can=bool(*)(void*,void*,void*,std::uintptr_t); if(!reinterpret_cast<Can>(p->Vtable[5])(p,target,unit,pass_r9)) return false;
    auto* planet=unit->Planet; if(!planet) return false;
    // Signature from call site 0x1406f616e: RCX=unit, EDX=3; pointer result. Slot 2.
    using Get=void*(*)(void*,std::uint32_t); auto* behavior=reinterpret_cast<Get>(unit->Vtable[2])(unit,3);
    if(!behavior || planet->BusyA || planet->BusyB || static_cast<std::uint32_t>(planet->Owner!=-1)!=p->RequiresOwner) return false;
    if(!Begin_Planet_Corruption_CL(behavior,unit,target,p->Scale,3)) { Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),*audio::Audio_Constants_Field<void*,0x68>(),0.0f,0,0); return false; }
    Story_Hero_Landed_BT((*engine::modes::Manager_Field<Game_Mode_YC*,0x38>())->Story,unit,target);
    struct Target { std::uint8_t Pad00[0x58]; std::int32_t Owner; }; static_assert(offsetof(Target,Owner)==0x58);
    engine::abilities::Notify_Planet_Order(engine::abilities::Planet_Notice::Corruption,
                                           static_cast<Target*>(target)->Owner,unit);
    Apply_Effect_To_Two_Objects_CG(p,target,unit); return true;
}
REIMPL_REPLACE(0x1406f6120,leaf::Begin_Corruption_Effect_YC);
void Begin_Planetary_Bombardment_YC(void* self,std::int32_t player,const float* position) {
    auto* p=static_cast<Bombard_YC*>(self); if(!p->Enabled || GameModeClass_Grid_Point_OJ(*engine::modes::Manager_Field<void*,0x38>(),player,position,1)) return;
    float origin[3]{0.0f,0.0f,0.0f}; auto* mode=*engine::modes::Manager_Field<Game_Mode_YC*,0x38>();
    auto* objects=static_cast<Pointer_Result_YC*>(Filter_Objects_KX(mode->Objects,57,-1,-1,origin,0.0f,0x7fffffff,-1));
    if(objects) for(std::int32_t i=0;i<objects->Count;++i) {
        auto* unit=objects->Data[i]; if(!unit) continue; const float radius=unit->Type->Radius; if(!(radius>0.0f)) continue;
        // Signature from call site 0x140528241: RCX=unit, EDX=57; other arguments volatile after query. Slot 2 returns behavior.
        using Get=Bombard_Behavior_YC*(*)(void*,std::uint32_t); auto* behavior=reinterpret_cast<Get>(unit->Vtable[2])(unit,57);
        if(!behavior || !behavior->Controller || !behavior->Controller->State || behavior->Controller->State->State!=1) continue;
        const float dx=position[0]-unit->Position[0],dy=position[1]-unit->Position[1],dz=position[2]-unit->Position[2];
        const float distance=foundation::Square_Root((dx*dx+dy*dy)+dz*dz); if(radius>distance) return;
    }
    if(!Flag_Table_Entry_Permits_Entry(p,player)) {
        auto* owner=::players::Native_Index_Lookup<Bombard_Player_YC*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),player);
        Debug_Printf("Warning: Player %S(%d) cannot intiate a planetary bombardment yet\012",owner?owner->Name.c_str():reimpl::at<const wchar_t>(0x140875888),player);
        if(player==Current_Pointer_Field_4C(::players::Primary_Field<void>())) Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),*audio::Audio_Constants_Field<void*,0x68>(),0.0f,0,0);
        return;
    }
    auto* record=p->Records+player; mode=*engine::modes::Manager_Field<Game_Mode_YC*,0x38>();
    // Signature from call site 0x140528355: RCX=mode, EDX=0, R8D=0; slot 76, return ignored.
    using Reset=void(*)(void*,std::uint32_t,std::uint32_t); reinterpret_cast<Reset>(mode->Vtable[76])(mode,0,0);
    auto* owner=::players::Native_Index_Lookup<Bombard_Player_YC*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),player);
    const auto fps=*engine::simulation::Synchronizer_Field<std::int32_t,0x20>(); auto* faction=owner->Faction; if(p->Override) faction=p->Override;
    const auto windup=_mm_cvttss_si32(_mm_set_ss(static_cast<float>(fps)*faction->Windup));
    const auto normal=_mm_cvttss_si32(_mm_set_ss(static_cast<float>(fps)*faction->Delay)); auto delay=normal; std::int32_t extra=0;
    if(p->Delay>0.0f) { delay=_mm_cvttss_si32(_mm_set_ss(static_cast<float>(fps)*p->Delay)); if(delay>normal) extra=static_cast<std::int32_t>(static_cast<std::uint32_t>(delay)-static_cast<std::uint32_t>(normal)); }
    record->Active=0; record->Pending=1; record->Frame=p->Clock->Frame; record->Handle=0;
    record->End=p->Clock->Frame+static_cast<std::uint32_t>(windup)+static_cast<std::uint32_t>(delay);
    std::memcpy(record->Position,position,12); record->Variant=foundation::random_integer(engine::simulation::Random_State_Field<std::uint32_t>(),0,*engine::config::Game_Constants_Field<std::int32_t,0x11eb0>()-1);
    std::int32_t start=-1;
    if(extra==0) reimpl::original<void(*)(void*,void*,void*,std::int32_t)>(0x140529660)(p,record,faction,player);
    else start=static_cast<std::int32_t>(p->Clock->Frame+static_cast<std::uint32_t>(extra)); record->Start=start;
    Post_Generic_Story_Trigger_UR((*engine::modes::Manager_Field<Game_Mode_YC*,0x38>())->Story,reimpl::at<const char>(0x1408906b8));
}
REIMPL_REPLACE(0x140528140,leaf::Begin_Planetary_Bombardment_YC);
}

namespace {
struct Debug_Hook_Record_YC { std::int32_t Event; std::uint8_t Pad04[0x1c]; const char* Source; std::int32_t Line; std::uint8_t Pad2c[0x94]; };
FIELD(Debug_Hook_Record_YC,Event,0); FIELD(Debug_Hook_Record_YC,Source,0x20); FIELD(Debug_Hook_Record_YC,Line,0x28);
struct Debug_Script_YC { std::uint8_t Pad00[0x60]; std::int32_t Thread; std::uint8_t Pad64[0xcc]; std::int32_t Id; };
FIELD(Debug_Script_YC,Thread,0x60); FIELD(Debug_Script_YC,Id,0x130);
struct Breakpoint_YC { std::int32_t Script; std::int32_t Thread; game_stl::String Source; std::int32_t Line; std::uint8_t Pad2c[0x24]; };
FIELD(Breakpoint_YC,Script,0); FIELD(Breakpoint_YC,Thread,4); FIELD(Breakpoint_YC,Source,8); FIELD(Breakpoint_YC,Line,0x28); static_assert(sizeof(Breakpoint_YC)==0x50);
void Debug_Break_YC(void* state,Debug_Script_YC* script,bool select) {
    leaf::Capture_Lua_Callstack_XR(state,engine::lua::Debugger_Field<void,0x140b09ea8>(),0);
    *engine::lua::Debugger_Field<std::int32_t,0x140a15834>()=script->Thread;
    *engine::lua::Debugger_Field<std::int32_t,0x140b09e80>()=static_cast<std::int32_t>((*engine::lua::Debugger_Field<std::uintptr_t,0x140b09eb0>()-*engine::lua::Debugger_Field<std::uintptr_t,0x140b09ea8>())>>3)-1;
    *engine::lua::Debugger_Field<std::uint8_t,0x140b09e71>()=1; *engine::lua::Debugger_Field<std::int32_t,0x140b09e74>()=0;
    if(select) *engine::lua::Debugger_Field<void*,0x140b09e78>()=script;
}
}
namespace leaf {
void Lua_Debug_Hook_YC(void* state,void* record) {
    auto* ar=static_cast<Debug_Hook_Record_YC*>(record); if(ar->Event==4) return;
    auto* script=reimpl::original<Debug_Script_YC*(*)()>(0x140245790)(); if(!script) return;
    *engine::lua::Debugger_Field<std::uint8_t,0x140b09e71>()=0; reimpl::original<void(*)(void*,void*)>(0x1402488a0)(script,state);
    const auto selected=*engine::lua::Debugger_Field<void*,0x140b09e78>(); const auto mode=*engine::lua::Debugger_Field<std::int32_t,0x140b09e74>();
    if(selected==script || (mode==1 && !selected)) {
        // Jump table at 0x1402535c0: 0->32ec, 1->3281, 2/3->32d7, 4->32cd, 5->32e4.
        switch(mode) { case 0: break; case 1: *engine::lua::Debugger_Field<void*,0x140b09e78>()=script; Debug_Break_YC(state,script,false); break; case 2: case 3: if(script->Thread==*engine::lua::Debugger_Field<std::int32_t,0x140a15834>()) Debug_Break_YC(state,script,false); break; case 4: Refresh_Callstack_If_Prefix_XW(script); break; case 5: Refresh_Callstack_If_Changed_XW(script); break; default: return; }
    }
    if(!Lua_Get_Stack_CU(state,0,ar)) return;
    lua_getinfo(static_cast<lua50::lua_State*>(state),reimpl::at<const char>(0x1408567ec),ar);
    if(ar->Source && *ar->Source=='@') ++ar->Source;
    game_stl::String source; game_stl::Construct_Empty(&source); Assign_String_TA(&source,ar->Source,std::strlen(ar->Source));
    bool notified=false,forceLoop=false;
    auto* first=*engine::lua::Debugger_Field<Breakpoint_YC*,0x140b09e90>(); auto* last=*engine::lua::Debugger_Field<Breakpoint_YC*,0x140b09e98>();
    for(std::int32_t i=0;i<static_cast<std::int32_t>(last-first);++i) {
        auto* b=first+i;
        if((b->Script==-1 || b->Script==script->Id) && (b->Thread==-1 || b->Thread==script->Thread) && ar->Line==b->Line) {
            const auto equal=foundation::Compare_Case_Insensitive(b->Source.c_str(),source.c_str())==0;
            first=*engine::lua::Debugger_Field<Breakpoint_YC*,0x140b09e90>(); last=*engine::lua::Debugger_Field<Breakpoint_YC*,0x140b09e98>();
            if(equal) {
                Debug_Break_YC(state,script,true); notified=true;
                auto* ui=engine::lua::Script_Debug_Observer(); if(!ui) { forceLoop=true; break; }
                // Signature from call site 0x1402534ac: RCX=debugger, RDX=script; remaining registers volatile after capture. Slot 5.
                using Select=void(*)(void*,void*); (*reinterpret_cast<Select**>(ui))[5](ui,script); break;
            }
        }
    }
    auto* ui=engine::lua::Script_Debug_Observer();
    if(!forceLoop && ui) {
        if(!*engine::lua::Debugger_Field<std::uint8_t,0x140b09e71>()) { game_stl::Tidy(&source); return; }
        if(!notified) {
            // Signature from call site 0x1402534d3: RCX=debugger, RDX=script. Slot 5.
            using Select=void(*)(void*,void*); (*reinterpret_cast<Select**>(ui))[5](ui,script);
        }
    }
    while(forceLoop || *engine::lua::Debugger_Field<std::uint8_t,0x140b09e71>()) {
        forceLoop=false; MSG message;
        if((*reimpl::at<BOOL(WINAPI*)(LPMSG,HWND,UINT,UINT,UINT)>(reimpl::Import::USER32_PeekMessageA))(&message,nullptr,0,0,3) && !(*reimpl::at<int(WINAPI*)(HWND,HACCEL,LPMSG)>(reimpl::Import::USER32_TranslateAcceleratorA))(message.hwnd,nullptr,&message)) {
            (*reimpl::at<BOOL(WINAPI*)(const MSG*)>(reimpl::Import::USER32_TranslateMessage))(&message); (*reimpl::at<LRESULT(WINAPI*)(const MSG*)>(reimpl::Import::USER32_DispatchMessageA))(&message);
        }
        ui=engine::lua::Script_Debug_Observer(); if(ui) {
            // Signature from call site 0x14025353a: RCX=debugger; all other registers volatile after message APIs. Slot 4.
            using Pump=void(*)(void*); (*reinterpret_cast<Pump**>(ui))[4](ui);
        }
    }
    game_stl::Tidy(&source);
}
REIMPL_REPLACE(0x1402531f0,leaf::Lua_Debug_Hook_YC);
}

namespace {
struct Gadget_Type_YC { std::uint8_t Pad00[0x3e0]; std::uint8_t Flags; };
FIELD(Gadget_Type_YC,Flags,0x3e0);
struct Gadget_Callbacks_YC { std::uint8_t Pad00[0x18]; void* Select; std::uint8_t Pad20[0x18]; void* Toggle; };
FIELD(Gadget_Callbacks_YC,Select,0x18); FIELD(Gadget_Callbacks_YC,Toggle,0x38);
struct Gadget_Node_YC { Gadget_Node_YC* Next; Gadget_Node_YC* Previous; void* Gadget; };
FIELD(Gadget_Node_YC,Next,0); FIELD(Gadget_Node_YC,Gadget,0x10);
struct Gadget_Group_YC { Gadget_Node_YC* Head; };
FIELD(Gadget_Group_YC,Head,0);
struct Gadget_YC { void** Vtable; std::uint8_t Pad08[0x20]; void* Proxy; std::uint8_t Pad30[0x50]; Gadget_Type_YC* Type; void* Parent; Gadget_Group_YC* Group; Gadget_Callbacks_YC* Callbacks; std::uint8_t PadA0[0x20]; std::uint8_t Flags; std::uint8_t PadC1[0x52f]; std::int32_t State; float Transition; };
FIELD(Gadget_YC,Vtable,0); FIELD(Gadget_YC,Proxy,0x28); FIELD(Gadget_YC,Type,0x80); FIELD(Gadget_YC,Parent,0x88); FIELD(Gadget_YC,Group,0x90); FIELD(Gadget_YC,Callbacks,0x98); FIELD(Gadget_YC,Flags,0xc0); FIELD(Gadget_YC,State,0x5f0); FIELD(Gadget_YC,Transition,0x5f4);
}
namespace leaf {
std::uintptr_t Select_Gadget_YC(void* self,std::uintptr_t flag,std::uintptr_t pass_r8,std::uintptr_t pass_r9) {
    auto* p=static_cast<Gadget_YC*>(self); const auto initial=p->State;
    if(initial==4 && (!p->Type || !(p->Type->Flags&2))) return 0;
    if(p->Proxy) {
        // Signature from call site 0x14034cfe8: tail forward, RCX=proxy and entry RDX/R8/R9 preserved. Slot 65, RAX forwarded.
        using Forward=std::uintptr_t(*)(void*,std::uintptr_t,std::uintptr_t,std::uintptr_t); return (*reinterpret_cast<Forward**>(p->Proxy))[65](p->Proxy,flag,pass_r8,pass_r9);
    }
    bool called=false;
    bool gated=(p->Flags&2)!=0;
    if(!gated && p->Parent) { gated=leaf_c::Has_Flag2_In_Chain(static_cast<leaf_c::FlagNode*>(p->Parent)); called=true; }
    if(gated && (!p->Type || !(p->Type->Flags&2))) return 0;
    if(initial==5) return 0;
    if(static_cast<std::uint8_t>(flag)==1) {
        auto* sound=reimpl::original<const char*(*)(void*)>(0x14034bf10)(p); called=true;
        if(sound) { sound=reimpl::original<const char*(*)(void*)>(0x14034bf10)(p); game_stl::String key; game_stl::Construct_Empty(&key); Assign_String_TA(&key,sound,std::strlen(sound)); Play_Named_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),&key,0.0f,0,0); game_stl::Tidy(&key); }
    }
    bool toggle=false;
    if(p->Type && (p->Type->Flags&16)) {
        if(p->State!=3) {
            auto* group=p->Group; p->State=3;
            if(group) for(auto* node=group->Head->Next;node!=group->Head;node=node->Next) if(node->Gadget!=p) {
                // Signature from call site 0x14034d191: RCX=peer. Entry RDX/R8/R9 survive only if no earlier call; later iterations use don't-care zero.
                using Deselect=void(*)(void*,std::uintptr_t,std::uintptr_t,std::uintptr_t); (*reinterpret_cast<Deselect**>(node->Gadget))[68](node->Gadget,called?0:flag,called?0:pass_r8,called?0:pass_r9); called=true;
            }
        } else if(p->Type->Flags&8) { p->State=1; toggle=true; }
    } else if(!p->Type || !(p->Type->Flags&2)) { p->State=3; p->Transition=0.2f; }
    if(p->Callbacks) {
        auto* callback=toggle?p->Callbacks->Toggle:p->Callbacks->Select;
        if(callback) {
            // Signature from call site 0x14034d128: RCX=self; RDX is call target scratch and not an argument. R8/R9 survive only on a path without calls. RAX forwarded under rule 5.
            using Callback=std::uintptr_t(*)(void*,std::uintptr_t,std::uintptr_t,std::uintptr_t); return reinterpret_cast<Callback>(callback)(p,0,called?0:pass_r8,called?0:pass_r9);
        }
    }
    return 0;
}
REIMPL_REPLACE(0x14034cf90,leaf::Select_Gadget_YC);
}

namespace {
struct Selected_Object_YC { std::uint8_t Pad00[0x78]; float Position[3]; };
FIELD(Selected_Object_YC,Position,0x78);
struct Selected_Node_YC { std::uint64_t Unknown; Selected_Node_YC* Next; std::uint64_t Unknown10; void* ObjectInterface; };
FIELD(Selected_Node_YC,Next,8); FIELD(Selected_Node_YC,ObjectInterface,0x18);
struct Selected_List_YC { std::uint64_t Unknown; Selected_Node_YC Sentinel; std::uint64_t Unknown28; std::int32_t Count; };
FIELD(Selected_List_YC,Sentinel,8); FIELD(Selected_List_YC,Count,0x30);
}
namespace leaf {
void Move_Selected_Centroid_YC(void*,const float* position) {
    const auto player=Current_Pointer_Field_4C(::players::Primary_Field<void>()); auto* mode=*engine::modes::Manager_Field<Game_Mode_YC*,0x38>();
    auto* list=reinterpret_cast<Selected_List_YC*>(leaf_c::Entry72_At(static_cast<leaf_c::Entry72Owner*>(mode->Objects),player));
    if(!list || !list->Count) return;
    float sum[3]{0.0f,0.0f,0.0f}; std::uint32_t count=0;
    auto* head=&list->Sentinel;
    for(auto* node=head->Next;node!=head;node=node->Next) {
        auto* object=node->ObjectInterface?reinterpret_cast<Selected_Object_YC*>(static_cast<std::uint8_t*>(node->ObjectInterface)-0x18):nullptr;
        if(object) { ++count; sum[0]+=object->Position[0]; sum[1]+=object->Position[1]; sum[2]+=object->Position[2]; }
    }
    if(count==0) return; const float reciprocal=1.0f/static_cast<float>(static_cast<std::int32_t>(count));
    sum[0]*=reciprocal; sum[1]*=reciprocal; sum[2]*=reciprocal;
    mode=*engine::modes::Manager_Field<Game_Mode_YC*,0x38>();
    if(mode) {
        // GameModeClass slot 28 Get_Mode: GalacticModeClass 0x14017d070, LandModeClass 0x14018ceb0, SpaceModeClass 0x14018cec0 all read no arguments and return EAX.
        using Mode=std::uint32_t(*)(void*); reinterpret_cast<Mode>(mode->Vtable[28])(mode);
    }
    for(auto* node=head->Next;node!=head;node=node->Next) {
        auto* object=node->ObjectInterface?reinterpret_cast<Selected_Object_YC*>(static_cast<std::uint8_t*>(node->ObjectInterface)-0x18):nullptr;
        if(object && !gameobject::Has_Link_Object_With_Byte_348(reinterpret_cast<GameObjectClass*>(object))) {
            float destination[3]{(object->Position[0]+position[0])-sum[0],(object->Position[1]+position[1])-sum[1],(object->Position[2]+position[2])-sum[2]};
            Move_Object_And_Children_XN(object,destination);
        }
    }
}
REIMPL_REPLACE(0x140041ad0,leaf::Move_Selected_Centroid_YC);
}
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
namespace {
// GUI list-row cell, constructor 0x1401caf40 and copy constructor 0x1401caed0.
struct List_Cell_YC { game_stl::WString Text; float ColorA[4]; float ColorB[4]; float Width; std::uint32_t Padding; void* Resource; };
FIELD(List_Cell_YC,Text,0); FIELD(List_Cell_YC,ColorA,0x20); FIELD(List_Cell_YC,ColorB,0x30); FIELD(List_Cell_YC,Width,0x40); FIELD(List_Cell_YC,Resource,0x48); static_assert(sizeof(List_Cell_YC)==0x50);
void Construct_Cell_YC(List_Cell_YC* p) { engine::ui::Construct_Listbox_Column(p); }
void Destroy_Cell_YC(List_Cell_YC* p) { engine::ui::Destroy_Listbox_Column(p); }
void Append_Cell_YC(game_stl::Vector<List_Cell_YC>* v,const List_Cell_YC* p) {
    if(v->Last==v->End) leaf::Insert_Record80_SU(v,v->Last,p);
    else { engine::ui::Copy_Listbox_Column(v->Last,p); ++v->Last; }
}
void Destroy_Cells_YC(game_stl::Vector<List_Cell_YC>* v) {
    if(v->First) { for(auto* p=v->First;p!=v->Last;++p) Destroy_Cell_YC(p); game_stl::Free_Storage(v); }
}
void Convert_Cell_Text_YC(List_Cell_YC* cell,const game_stl::String* text) {
    game_stl::WString temp;
    auto* value=static_cast<game_stl::WString*>(leaf::Construct_Wide_From_UTF8_BP(&temp,reinterpret_cast<const std::string*>(text)));
    if(&cell->Text!=value) { game_stl::Tidy(&cell->Text); cell->Text=*value; value->Size=0; value->Capacity=7; value->Buffer[0]=0; }
    game_stl::Tidy(&temp);
}
void List_Key_YC(game_stl::String* p) { Heap_Text_YC(p,reimpl::at<const char>(0x140802b98),18); }
void Clear_List_YC(std::int32_t dialog,game_stl::String* key,std::uint8_t flag) { engine::ui::Clear_Named_Listbox_Rows(engine::ui::Primary_GUI_Field<void,0>(),dialog,key,flag); }
void Add_List_Row_YC(std::int32_t dialog,const game_stl::String* key,const game_stl::Vector<List_Cell_YC>* cells,std::uint32_t row,std::int32_t value,const char* image) {
    engine::ui::Add_Named_Listbox_Row(engine::ui::Primary_GUI_Field<void,0>(),dialog,key,cells,row,value,0,0,image);
}
void Update_List_YC(std::int32_t dialog,const game_stl::String* key) { engine::ui::Refresh_Named_Listbox(engine::ui::Primary_GUI_Field<void,0>(),dialog,key); }
void Missing_Cell_Color_YC(List_Cell_YC* cell,bool missing) {
    if(missing) { std::memcpy(cell->ColorB,engine::graphics::Palette_Color(10),16); std::memcpy(cell->ColorA,engine::graphics::Palette_Color(10),16); }
}
struct Music_Entry_YC { game_stl::String Name; game_stl::Vector<game_stl::String> Samples; };
struct Speech_Entry_YC { game_stl::String Name; std::uint8_t Pad20[0x20]; game_stl::Vector<game_stl::String> Samples; };
FIELD(Music_Entry_YC,Name,0); FIELD(Music_Entry_YC,Samples,0x20); FIELD(Speech_Entry_YC,Name,0); FIELD(Speech_Entry_YC,Samples,0x40);
void Fill_Audio_List_YC(bool speech) {
    game_stl::String key; List_Key_YC(&key); Clear_List_YC(*reimpl::at<std::int32_t>(0x140a10b98),&key,0); game_stl::Tidy(&key);
    auto* manager=(speech?audio::Speech_Field<void,0x0>():audio::Music_Field<void>());
    const auto count=speech?static_cast<std::int32_t>(statics::Vector_Size<0x48,3>(static_cast<const std::uint8_t*>(manager))):static_cast<std::int32_t>(foundation::Pointer_Vector_50_Size(manager));
    for(std::int32_t index=0;index<count;++index) {
        auto* entry=speech?leaf::Pointer_Vector_48_Element_LK_Entry(manager,index):foundation::Pointer_Vector_50_Element(manager,index);
        auto* samples=speech?&static_cast<Speech_Entry_YC*>(entry)->Samples:&static_cast<Music_Entry_YC*>(entry)->Samples;
        bool missing=static_cast<std::int32_t>(samples->size())<1;
        for(std::int32_t sample=0;sample<static_cast<std::int32_t>(samples->size());++sample) {
            const char* filename=samples->First[sample].c_str(); char transformed[128];
            if(speech) {
                std::memcpy(transformed,filename,std::strlen(filename)+1);
                audio::Localize_Audition_Name(transformed,localization::Current_As<std::int32_t>());
                filename=transformed;
            }
            game_stl::String path; Heap_Text_YC(&path,reimpl::at<const char>(speech?0x140802c20:0x140802c08),speech?18:17);
            if(speech) {
                const auto* language=localization::Names_As<game_stl::String>()+localization::Current_As<std::int32_t>();
                leaf::Append_String_TY(&path,language->c_str(),language->Size); leaf::Append_String_TY(&path,"\\",1);
            }
            leaf::Append_String_TY(&path,filename,std::strlen(filename));
            { FileClass file(*reinterpret_cast<const std::string*>(&path)); if(file.FileClass::Open(0,false)==1) file.FileClass::Close(); else missing=true; }
            game_stl::Tidy(&path);
        }
        game_stl::Vector<List_Cell_YC> cells{}; List_Cell_YC nameCell; Construct_Cell_YC(&nameCell);
        game_stl::String name; leaf::Copy_String_Construct(&name,entry); Convert_Cell_Text_YC(&nameCell,&name); nameCell.Width=0.0f; Missing_Cell_Color_YC(&nameCell,missing); Append_Cell_YC(&cells,&nameCell);
        char buffer[128]; leaf::Format_Narrow_Unbounded_Flagged_IY(buffer,"%d sample",static_cast<std::int64_t>(samples->Last-samples->First));
        if(static_cast<std::int32_t>(samples->size())!=1) std::memcpy(buffer+std::strlen(buffer),"s\000",2);
        List_Cell_YC countCell; Construct_Cell_YC(&countCell); game_stl::String countText; game_stl::Construct_Empty(&countText); leaf::Assign_String_TA(&countText,buffer,std::strlen(buffer)); Convert_Cell_Text_YC(&countCell,&countText); game_stl::Tidy(&countText);
        countCell.Width=0.8f; Missing_Cell_Color_YC(&countCell,missing); Append_Cell_YC(&cells,&countCell);
        List_Key_YC(&key); Add_List_Row_YC(*reimpl::at<std::int32_t>(0x140a10b98),&key,&cells,static_cast<std::uint32_t>(index),0,nullptr); game_stl::Tidy(&key);
        Destroy_Cell_YC(&countCell); game_stl::Tidy(&name); Destroy_Cell_YC(&nameCell); Destroy_Cells_YC(&cells);
    }
    List_Key_YC(&key); leaf::Sort_Dialog_Control_Preserve_Selection_XV(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a10b98),reinterpret_cast<const std::string*>(&key),reinterpret_cast<void*>(&statics::Compare_Wide_Names_No_Case),0); game_stl::Tidy(&key);
    List_Key_YC(&key); Update_List_YC(*reimpl::at<std::int32_t>(0x140a10b98),&key); game_stl::Tidy(&key);
}
}
namespace leaf {
void Fill_Speech_Event_List_YC() { Fill_Audio_List_YC(true); }
void Fill_Music_Event_List_YC() { Fill_Audio_List_YC(false); }
REIMPL_REPLACE(0x14005a6f0,leaf::Fill_Speech_Event_List_YC);
REIMPL_REPLACE(0x14005b1e0,leaf::Fill_Music_Event_List_YC);
}
namespace {
struct Hero_Type_YC { std::uint8_t Pad00[0x120]; game_stl::String Name; std::uint8_t Pad140[0x16e0]; game_stl::String Image; };
FIELD(Hero_Type_YC,Name,0x120); FIELD(Hero_Type_YC,Image,0x1820);
struct Neutralize_Record_YC { Hero_Type_YC* Type; std::uint8_t Pad08[0x59]; std::uint8_t Enabled; std::uint8_t Active; std::uint8_t Pad63[5]; };
FIELD(Neutralize_Record_YC,Type,0); FIELD(Neutralize_Record_YC,Enabled,0x61); FIELD(Neutralize_Record_YC,Active,0x62); static_assert(sizeof(Neutralize_Record_YC)==0x68);
void Neutralize_Key_YC(game_stl::String* p) { Heap_Text_YC(p,reimpl::at<const char>(0x140816310),27); }
void Copy_Wide_YC(game_stl::WString* p,const game_stl::WString* value) {
    p->Size=value->Size;
    if(value->Size<8) { std::memcpy(p->Buffer,value->c_str(),16); p->Capacity=7; }
    else { p->Capacity=value->Size|7; if(p->Capacity>0x7ffffffffffffffeULL) p->Capacity=0x7ffffffffffffffeULL; p->Pointer=static_cast<wchar_t*>(game_stl::Allocate_Bytes((p->Capacity+1)*2)); std::memcpy(p->Pointer,value->c_str(),value->Size*2+2); }
}
}
namespace leaf {
void Fill_Neutralize_Hero_List_YC() {
    game_stl::String key; Neutralize_Key_YC(&key); Clear_List_YC(*reimpl::at<std::int32_t>(0x140a11b68),&key,0); game_stl::Tidy(&key);
    std::uint32_t row=0;
    for(auto* record=*reimpl::at<Neutralize_Record_YC*>(0x140a620b0);record!=*reimpl::at<Neutralize_Record_YC*>(0x140a620b8);++record,++row) {
        auto* type=record->Type; if(!type) continue;
        game_stl::String name; Copy_String_Construct(&name,&type->Name);
        auto* localized=static_cast<game_stl::WString*>(Find_Localized_Name_UQ(localization::Master_As<void>(),&name,1));
        game_stl::WString display; Copy_Wide_YC(&display,localized); game_stl::Tidy(&name);
        if(record->Active==1) Append_WString_ST(&display,L" (active!)",10);
        const float cost=reimpl::original<float(*)(void*)>(0x1404b40b0)(record);
        char buffer[32]; Format_Narrow_Unbounded_Flagged_IY(buffer,"%g credits",static_cast<double>(cost));
        List_Cell_YC first,second; Construct_Cell_YC(&first); Construct_Cell_YC(&second);
        float color[4]; engine::graphics::Color_Copy<void*(*)(void*,const void*)>(color,engine::graphics::Palette_Color(1));
        if(record->Enabled==0) std::memcpy(color,engine::graphics::Palette_Color(9),16);
        Assign_Wide_Text_TC(&first.Text,display.c_str(),display.Size); first.Width=0; std::memcpy(first.ColorA,color,16); std::memcpy(first.ColorB,color,16);
        game_stl::String costText; game_stl::Construct_Empty(&costText); Assign_String_TA(&costText,buffer,std::strlen(buffer)); Convert_Cell_Text_YC(&second,&costText); game_stl::Tidy(&costText);
        second.Width=0.6f; std::memcpy(second.ColorA,color,16); std::memcpy(second.ColorB,color,16);
        game_stl::Vector<List_Cell_YC> cells{}; Append_Cell_YC(&cells,&first); Append_Cell_YC(&cells,&second);
        game_stl::String image; Copy_String_Construct(&image,&type->Image); Neutralize_Key_YC(&key);
        Add_List_Row_YC(*reimpl::at<std::int32_t>(0x140a11b68),&key,&cells,row,_mm_cvtt_ss2si(_mm_set_ss(cost)),image.c_str());
        game_stl::Tidy(&key); game_stl::Tidy(&image); Destroy_Cells_YC(&cells);  Destroy_Cell_YC(&second); Destroy_Cell_YC(&first); game_stl::Tidy(&display);
    }
    Neutralize_Key_YC(&key); Sort_Dialog_Control_Preserve_Selection_XV(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a11b68),reinterpret_cast<const std::string*>(&key),reimpl::at<void>(0x1400d2ed0),0); game_stl::Tidy(&key);
    Neutralize_Key_YC(&key); engine::ui::Select_Named_Listbox_Row(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a11b68),&key,0); game_stl::Tidy(&key);
}
REIMPL_REPLACE(0x1400d24d0,leaf::Fill_Neutralize_Hero_List_YC);
}
namespace {
struct Workshop_Record_YC { std::uint8_t Pad00[0x20]; game_stl::String Name; std::uint8_t Pad40[0x20]; };
FIELD(Workshop_Record_YC,Name,0x20); static_assert(sizeof(Workshop_Record_YC)==0x60);
// SteamManagerClass, constructor 0x14006ca10; workshop subscription vector.
struct Steam_Manager_YC { std::uint8_t Pad00[0x328]; game_stl::Vector<Workshop_Record_YC> Workshop; std::uint8_t Pad340[0x10]; };
FIELD(Steam_Manager_YC,Workshop,0x328); static_assert(sizeof(Steam_Manager_YC)==0x350);
Steam_Manager_YC* Ensure_Steam_Manager_YC() { return static_cast<Steam_Manager_YC*>(static_cast<void*>(engine::steam::Get_Lobby())); }
void Mod_List_Key_YC(game_stl::String* p) { p->Size=13; p->Capacity=15; std::memcpy(p->Buffer,"IDC_MODS_LIST\000",14); }
void Add_Mod_Row_YC(const game_stl::String* name,const wchar_t* source,std::uint32_t row) {
    game_stl::Vector<List_Cell_YC> cells{}; List_Cell_YC cell; Construct_Cell_YC(&cell); leaf::Assign_Wide_Text_TC(&cell.Text,source,5); cell.Width=0; Append_Cell_YC(&cells,&cell);
    Convert_Cell_Text_YC(&cell,name); cell.Width=0.3f; Append_Cell_YC(&cells,&cell);
    game_stl::String key; Mod_List_Key_YC(&key); Add_List_Row_YC(*reimpl::at<std::int32_t>(0x1409cf094),&key,&cells,row,0,nullptr); game_stl::Tidy(&key); Destroy_Cell_YC(&cell); Destroy_Cells_YC(&cells);
}
}
namespace leaf {
void Open_Mod_Selection_YC() {
    if(*reimpl::at<std::uint8_t>(0x140a60da8)==1) return;
    game_stl::String key; Heap_Text_YC(&key,reimpl::at<const char>(0x1407ffb10),21);
    *reimpl::at<std::int32_t>(0x1409cf094)=engine::ui::Create_Named_Dialog_Signed(engine::ui::Primary_GUI_Field<void,0>(),&key,reimpl::at<void>(0x1400242a0),0,1,1.0f,1); game_stl::Tidy(&key);
    Heap_Text_YC(&key,reimpl::at<const char>(0x1407ffb28),23); Set_Gadget_Visible_NY(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x1409cf094),reinterpret_cast<const std::string*>(&key),0); game_stl::Tidy(&key);
    game_stl::Vector<game_stl::String> mods{}; reimpl::original<void(*)(void*)>(0x140024400)(&mods);
    for(std::uint64_t i=0;i<mods.size();++i) Add_Mod_Row_YC(mods.First+i,reimpl::at<const wchar_t>(0x1407ffb40),static_cast<std::uint32_t>(i));
    for(std::uint64_t i=0;;++i) {
        auto* manager=Ensure_Steam_Manager_YC(); if(i>=manager->Workshop.size()) break;
        manager=Ensure_Steam_Manager_YC(); if(i>=manager->Workshop.size()) reimpl::original<void(*)()>(0x140025860)();
        Add_Mod_Row_YC(&manager->Workshop.First[i].Name,reimpl::at<const wchar_t>(0x1407ffb60),static_cast<std::uint32_t>(i)+0x800);
    }
    Mod_List_Key_YC(&key); Sort_Dialog_Control_Preserve_Selection_XV(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x1409cf094),reinterpret_cast<const std::string*>(&key),reimpl::at<void>(0x140025080),0); game_stl::Tidy(&key);
    Mod_List_Key_YC(&key); Update_List_YC(*reimpl::at<std::int32_t>(0x1409cf094),&key); game_stl::Tidy(&key); *reimpl::at<std::uint8_t>(0x140a60da8)=1;
    if(mods.First) { for(auto* p=mods.First;p!=mods.Last;++p) game_stl::Tidy(p); game_stl::Free_Storage(&mods); }
}
REIMPL_REPLACE(0x140023840,leaf::Open_Mod_Selection_YC);
}
#include "game/leaf/leaf_lh/leaf_api_lh.hpp"
#include "game/leaf/leaf_nj/leaf_api_nj.hpp"
#include "game/leaf/leaf_pi/leaf_api_pi.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_rn/leaf_api_rn.hpp"
#include "game/leaf/leaf_tt/leaf_api_tt.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_wd/leaf_api_wd.hpp"
#include "game/leaf/leaf_wu/leaf_api_wu.hpp"
namespace {
struct Tutorial_Command_YC { std::uint32_t Opcode; std::uint32_t Padding; void* Data; };
FIELD(Tutorial_Command_YC,Opcode,0); FIELD(Tutorial_Command_YC,Data,8);
struct Tutorial_Movie_YC { std::uint8_t Pad00[0x1d]; std::uint8_t Flag; };
FIELD(Tutorial_Movie_YC,Flag,0x1d);
struct Tutorial_Color_YC { std::uint8_t Red; std::uint8_t Pad01[3]; std::uint8_t Green; std::uint8_t Pad05[3]; std::uint8_t Blue; std::uint8_t Pad09[3]; std::uint8_t Alpha; };
FIELD(Tutorial_Color_YC,Red,0); FIELD(Tutorial_Color_YC,Green,4); FIELD(Tutorial_Color_YC,Blue,8); FIELD(Tutorial_Color_YC,Alpha,0xc);
void Small_Key_YC(game_stl::String* key,std::uintptr_t address,std::uint64_t length) { key->Size=length;key->Capacity=15;std::memcpy(key->Buffer,reimpl::at<const char>(address),length+1); }
void Gadget_Action_YC(engine::ui::Named_Custom_Image_Action function,std::int32_t dialog,const game_stl::String* key) { function(engine::ui::Primary_GUI_Field<void,0>(),dialog,key); }
}
namespace leaf {
void Process_Tutorial_Commands_YC(std::uint32_t tick) {
    const auto count=static_cast<std::uint32_t>((*reimpl::at<game_stl::Vector<Tutorial_Command_YC*>*>(0x140a622e8))->size());
    while(*reimpl::at<std::uint32_t>(0x140a62304)<count && *reimpl::at<std::uint32_t>(0x140a62300)<=tick) {
        const auto index=*reimpl::at<std::uint32_t>(0x140a62304);
        auto* command=(*reimpl::at<game_stl::Vector<Tutorial_Command_YC*>*>(0x140a622e8))->First[index];
        auto* data=command->Data;
        const auto opcode=command->Opcode;
        switch(opcode) {
        case 0: case 1: case 2: {
            if(opcode==2) { audio::Reset_Speech_Conversation(); audio::Cancel_SFX_Conversation(); Kill_All_Active_Speech_WD(audio::Speech_Field<void,0x0>(),1); }
            game_stl::String name; name.Pointer=nullptr;name.Size=0;name.Capacity=15; Assign_String_TA(&name,static_cast<const char*>(data),std::strlen(static_cast<const char*>(data)));
            if(opcode==0) Play_Named_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),&name,0.0f,0,0);
            else if(opcode==1) Play_Named_Music_Event_UR(audio::Music_Field<void,0x0>(),&name,0,0,0);
            else Queue_Speech_Event_TZ(audio::Speech_Field<void,0x0>(),&name);
            game_stl::Tidy(&name); break;
        }
        case 3: Play_Intro_Movie_WU(static_cast<const char*>(data),1); break;
        case 4: Play_Intro_Movie_WU(static_cast<const char*>(data),0); break;
        case 5: if(auto* movie=*reimpl::at<void*>(0x140a622f0)) Clear_Target_Flag_LK_Entry(movie,static_cast<float>(*static_cast<std::uint8_t*>(data)),1,0.0f,1.0f); break;
        case 6: Set_Loading_Image_TT(static_cast<const char*>(data)); break;
        case 7: {
            auto* localized=static_cast<game_stl::WString*>(Find_Localized_Text_UP(localization::Master_As<void>(),static_cast<const char*>(data)));
            game_stl::WString text; Copy_Wide_YC(&text,localized);
            auto* argument=reimpl::at<game_stl::WString>(0x140a121f8);
            if(argument->Size) { wchar_t buffer[2056]; Format_Wide_Counted_IY(buffer,0x800,text.c_str(),argument->c_str()); Assign_Wide_Text_TC(&text,buffer,std::wcslen(buffer)); }
            Append_Story_Text_QI(&text); game_stl::Tidy(&text); break;
        }
        case 8: Refresh_Story_Text_LH(); break;
        case 9: {
            game_stl::String key; Small_Key_YC(&key,0x1408181e0,10); auto* text=Find_Localized_Text_UP(localization::Master_As<void>(),static_cast<const char*>(data));
            Set_Gadget_Text_NY(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x140a121f0),reinterpret_cast<const std::string*>(&key),text); game_stl::Tidy(&key); break;
        }
        case 10: { game_stl::String key; Small_Key_YC(&key,0x140818168,14); Clear_List_YC(*reimpl::at<std::int32_t>(0x140a121f0),&key,1); game_stl::Tidy(&key); break; }
        case 11: { auto* color=static_cast<Tutorial_Color_YC*>(data); leaf_f::Float4_From_Byte_Args(engine::graphics::Global_Color_Data(engine::graphics::Global_Color::Tutorial_Text),color->Red,color->Green,color->Blue,color->Alpha); break; }
        case 12: Add_Story_Text_Rows_NJ(*static_cast<std::int32_t*>(data)); break;
        case 13: *reimpl::at<std::uint32_t>(0x140a62300)=*static_cast<std::uint32_t*>(data)+tick; break;
        case 14: {
            auto* mode=*engine::modes::Manager_Field<void*,0x38>();
            // Signature from call sites 0x1401059b9/0x1401059c1: RCX=mode, RDX=index, R8=command remain defined since the switch load. XMM registers are volatile from preceding iterations; no floating arguments.
            using Pause=void(*)(void*,std::uint32_t,void*); (*reinterpret_cast<Pause**>(mode))[*static_cast<std::uint8_t*>(data)?7:8](mode,index,command); break;
        }
        case 15: Configure_Preview_Camera_PI(data); break;
        case 16: { game_stl::String key; Small_Key_YC(&key,0x1408002e8,9); Gadget_Action_YC(&engine::ui::Clear_Named_Custom_Image_Tint,*reimpl::at<std::int32_t>(0x140a121f0),&key); game_stl::Tidy(&key); Small_Key_YC(&key,0x1408002e8,9); Gadget_Action_YC(&engine::ui::Hide_Named_Custom_Image_Background,*reimpl::at<std::int32_t>(0x140a121f0),&key); game_stl::Tidy(&key); break; }
        case 17: if(auto* movie=*reimpl::at<Tutorial_Movie_YC*>(0x140a622f0)) movie->Flag=*static_cast<std::uint8_t*>(data); break;
        case 18: if(*engine::video::Field<void*,0x140b30690>()) Stop_Movie_Rendering_RN(); break;
        default: break;
        }
        ++*reimpl::at<std::uint32_t>(0x140a62304);
    }
}
REIMPL_REPLACE(0x1401053c0,leaf::Process_Tutorial_Commands_YC);
}
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_ok/leaf_api_ok.hpp"
#include "game/leaf/leaf_ra/leaf_api_ra.hpp"
namespace {
struct Fleet_Pair_YC { Hero_Type_YC* Type; std::int32_t Count; std::uint32_t Padding; };
FIELD(Fleet_Pair_YC,Type,0); FIELD(Fleet_Pair_YC,Count,8); static_assert(sizeof(Fleet_Pair_YC)==16);
struct Fleet_Node_YC { Fleet_Node_YC* Left; Fleet_Node_YC* Parent; Fleet_Node_YC* Right; std::uint8_t Color; std::uint8_t Nil; std::uint8_t Pad1a[0xe]; Fleet_Pair_YC Value; };
FIELD(Fleet_Node_YC,Left,0); FIELD(Fleet_Node_YC,Parent,8); FIELD(Fleet_Node_YC,Right,0x10); FIELD(Fleet_Node_YC,Nil,0x19); FIELD(Fleet_Node_YC,Value,0x28);
struct Fleet_Tree_YC { Fleet_Node_YC* Head; std::uint64_t Size; };
FIELD(Fleet_Tree_YC,Head,0); FIELD(Fleet_Tree_YC,Size,8);
// Inspection description copied by 0x14010e5f0: extent 0x1a8, confirmed by its constructor/copy and 0x14010ed20 teardown.
struct Fleet_Description_YC { std::uint64_t Kind; game_stl::WString Name; void* Reference; std::uint8_t Pad30[0xd8]; Fleet_Tree_YC Tree; Fleet_Tree_YC Trees[3]; game_stl::Vector<Fleet_Pair_YC> Pairs; game_stl::Vector<Fleet_Pair_YC> CategoryPairs[3]; };
FIELD(Fleet_Description_YC,Name,8); FIELD(Fleet_Description_YC,Reference,0x28); FIELD(Fleet_Description_YC,Tree,0x108); FIELD(Fleet_Description_YC,Trees,0x118); FIELD(Fleet_Description_YC,Pairs,0x148); FIELD(Fleet_Description_YC,CategoryPairs,0x160); static_assert(sizeof(Fleet_Description_YC)==0x1a8);
struct Fleet_Row_YC { const Fleet_Description_YC* Description; std::uint8_t Visible; std::uint8_t Pad09[3]; std::int32_t Category; };
FIELD(Fleet_Row_YC,Description,0); FIELD(Fleet_Row_YC,Visible,8); FIELD(Fleet_Row_YC,Category,0xc);
void White_Color_YC(float* color) { engine::graphics::Color_Constructor<float*(*)(float*,std::int32_t,std::int32_t,std::int32_t,std::int32_t)>(color,255,255,255,255); }

std::int32_t Fleet_Dialog_YC() { return *reimpl::at<std::int32_t>(0x140a1222c); }
void Fleet_Visible_YC(const game_stl::String* key,std::uint8_t visible) { leaf::Set_Gadget_Visible_NY(engine::ui::Primary_GUI_Field<void,0>(),Fleet_Dialog_YC(),reinterpret_cast<const std::string*>(key),visible); }
void Fleet_Image_YC(const game_stl::String* key,const game_stl::String* image,const float* color) { leaf::Set_Gadget_Image_By_Name_BS(engine::ui::Primary_GUI_Field<void,0>(),Fleet_Dialog_YC(),reinterpret_cast<const std::string*>(key),reinterpret_cast<const std::string*>(image),color,2,1); }
void Fleet_Slots_YC(game_stl::String* key,game_stl::WString* display,std::int32_t row,game_stl::Vector<Fleet_Pair_YC>* pairs,Fleet_Tree_YC* tree) {
    const auto count=static_cast<std::int32_t>(pairs->size())+static_cast<std::int32_t>(tree->Size); if(count==0) return;
    std::uint32_t vectorIndex=0; auto* node=tree->Head->Left;
    for(std::int32_t slot=0;slot<15;++slot) {
        leaf::Format_String_UA(key,"IDC_ROW%d_FLEET%d",row,slot);
        game_stl::String tooltip; tooltip.Pointer=nullptr;tooltip.Size=0;tooltip.Capacity=15;
        if(slot>=count) { Gadget_Action_YC(&engine::ui::Clear_Named_Custom_Image_Tint,Fleet_Dialog_YC(),key); Gadget_Action_YC(&engine::ui::Clear_Named_Custom_Image_Border_Color,Fleet_Dialog_YC(),key); Fleet_Visible_YC(key,0); game_stl::Tidy(&tooltip); continue; }
        const bool fromVector=vectorIndex<pairs->size();
        if(!fromVector && node==tree->Head) continue;
        // The tree's 16-byte value is snapshotted before GUI calls; vector entries are reloaded for the name after those calls.
        Fleet_Pair_YC value; value.Type=nullptr; value.Count=0; if(!fromVector) { value.Type=node->Value.Type;value.Count=node->Value.Count; }
        Fleet_Visible_YC(key,1);
        auto* type=fromVector?pairs->First[vectorIndex].Type:value.Type;
        game_stl::String image; leaf::Copy_String_Construct(&image,&type->Image); float color[6]; White_Color_YC(color); Fleet_Image_YC(key,&image,color); game_stl::Tidy(&image);
        Gadget_Action_YC(&engine::ui::Clear_Named_Custom_Image_Border_Color,Fleet_Dialog_YC(),key);
        if(fromVector) type=pairs->First[vectorIndex].Type;
        game_stl::String name; leaf::Copy_String_Construct(&name,&type->Name); leaf::Assign_String_TA(&tooltip,name.c_str(),name.Size); game_stl::Tidy(&name);
        engine::ui::Set_Named_Custom_Image_Name(engine::ui::Primary_GUI_Field<void,0>(),Fleet_Dialog_YC(),key,&tooltip);
        if(fromVector) ++vectorIndex;
        else {
            leaf::Assign_Wide_Text_TC(display,L"",0);
            if(value.Count>1) { leaf::Format_Wide_String_TZ(display,reimpl::at<const wchar_t>(0x140804eb0),value.Count); engine::ui::Set_Named_Custom_Image_Caption(engine::ui::Primary_GUI_Field<void,0>(),Fleet_Dialog_YC(),key,display); }
            if(!node->Right->Nil) { node=node->Right;while(!node->Left->Nil)node=node->Left; }
            else { auto* parent=node->Parent;while(!parent->Nil && node==parent->Right){node=parent;parent=parent->Parent;}node=parent; }
        }
        game_stl::Tidy(&tooltip);
    }
}
}
namespace leaf {
void Update_Planet_Fleet_Row_YC(void* self,std::int32_t row) {
    auto* item=static_cast<Fleet_Row_YC*>(self); game_stl::String key;key.Pointer=nullptr;key.Size=0;key.Capacity=15; game_stl::WString display; Empty_Wide_YC(&display);
    if(item->Description) {
        Fleet_Description_YC description; Copy_Effect_Description_XU(&description,item->Description);
        const bool visible=item->Visible!=0;
        Assign_Wide_Text_TC(&display,description.Name.c_str(),description.Name.Size);
        Format_String_UA(&key,"IDC_PLANET_NAME%d",row);
        game_stl::WString text;Empty_Wide_YC(&text); Assign_Wide_Text_TC(&text,visible?display.c_str():reimpl::at<const wchar_t>(0x1407ff7e8),visible?std::wcslen(display.c_str()):0);
        Set_Gadget_Text_NY(engine::ui::Primary_GUI_Field<void,0>(),Fleet_Dialog_YC(),reinterpret_cast<const std::string*>(&key),&text);game_stl::Tidy(&text);Fleet_Visible_YC(&key,visible?1:0);
        Format_String_UA(&key,"IDC_PLANET_ICON%d",row);
        if(visible) {
            float color[4];White_Color_YC(color);
            engine::ui::Set_Named_Custom_Image(engine::ui::Primary_GUI_Field<void,0>(),Fleet_Dialog_YC(),&key,description.Reference,color,1,1);
            Gadget_Action_YC(&engine::ui::Clear_Named_Custom_Image_Border_Color,Fleet_Dialog_YC(),&key); engine::ui::Set_Named_Custom_Image_Scrolling(engine::ui::Primary_GUI_Field<void,0>(),Fleet_Dialog_YC(),&key,1);Fleet_Visible_YC(&key,1);Named_Control_Slot11_RA(engine::ui::Primary_GUI_Field<void,0>(),Fleet_Dialog_YC(),reinterpret_cast<const std::string*>(&key));
        } else { Gadget_Action_YC(&engine::ui::Clear_Named_Custom_Image_Tint,Fleet_Dialog_YC(),&key);Fleet_Visible_YC(&key,0); }
        Format_String_UA(&key,"IDC_HEROES_DIVIDERS%d",row-1);
        if(visible) {
            game_stl::String image;Heap_Text_YC(&image,reimpl::at<const char>(0x140804d70),22);float color[4];White_Color_YC(color);Fleet_Image_YC(&key,&image,color);game_stl::Tidy(&image);
            Gadget_Action_YC(&engine::ui::Clear_Named_Custom_Image_Border_Color,Fleet_Dialog_YC(),&key);Fleet_Visible_YC(&key,1);Named_Control_Slot11_RA(engine::ui::Primary_GUI_Field<void,0>(),Fleet_Dialog_YC(),reinterpret_cast<const std::string*>(&key));
        } else { Gadget_Action_YC(&engine::ui::Clear_Named_Custom_Image_Tint,Fleet_Dialog_YC(),&key);Fleet_Visible_YC(&key,0); }
        if(item->Category==0) Fleet_Slots_YC(&key,&display,row,&description.Pairs,&description.Tree);
        const auto category=item->Category;
        if(static_cast<std::uint32_t>(category-1)<3) Fleet_Slots_YC(&key,&display,row,&description.CategoryPairs[category-1],&description.Trees[category-1]);
        Destroy_Inspection_Record_OK(&description);game_stl::Tidy(&key);
    }
    game_stl::Tidy(&display);
}
REIMPL_REPLACE(0x140116070,leaf::Update_Planet_Fleet_Row_YC);
}
#include "game/leaf/leaf_cf/leaf_api_cf.hpp"
#include "game/gameobject/go_c/go_c.hpp"
#include "game/datapack/dp_b/gui_data_pack.hpp"
#include "game/render/model_hierarchy.hpp"
namespace {
struct Planet_Control_YC;
struct Control_Object_YC { void** Vtable; std::uint8_t Pad08[0x50]; std::int32_t Owner; std::uint8_t Pad5c[0x1c]; float Position[3]; std::uint8_t Pad84[0x34]; Planet_Control_YC* Planet; std::uint8_t PadC0[0x1e0]; void* Model; };
FIELD(Control_Object_YC,Vtable,0); FIELD(Control_Object_YC,Owner,0x58); FIELD(Control_Object_YC,Position,0x78); FIELD(Control_Object_YC,Planet,0xb8); FIELD(Control_Object_YC,Model,0x2a0);
struct Planet_Control_YC { std::uint8_t Pad00[0x68]; std::uint8_t ControlKey[0x30]; std::uint8_t Pad98[0x30]; Control_Object_YC** Fleets; std::int32_t FleetCount; std::uint8_t PadD4[0x1f5]; std::uint8_t Revealed; std::uint8_t Pad2ca[2]; std::int32_t RevealTicks; std::uint8_t Pad2d0[0x24]; std::int32_t SpecialOwner; };
FIELD(Planet_Control_YC,ControlKey,0x68); FIELD(Planet_Control_YC,Fleets,0xc8); FIELD(Planet_Control_YC,FleetCount,0xd0); FIELD(Planet_Control_YC,Revealed,0x2c9); FIELD(Planet_Control_YC,RevealTicks,0x2cc); FIELD(Planet_Control_YC,SpecialOwner,0x2f4);
struct Control_Settings_YC { std::uint8_t Pad00[0x10b]; std::uint8_t Reveal; };
FIELD(Control_Settings_YC,Reveal,0x10b);
struct Control_Player_YC { std::uint8_t Pad00[0x4c]; std::int32_t Id; std::uint8_t Pad50[0x18]; Control_Settings_YC* Settings; };
FIELD(Control_Player_YC,Id,0x4c); FIELD(Control_Player_YC,Settings,0x68);
struct Galactic_Control_YC { void** Vtable; std::uint8_t Pad08[0x10]; void* Objects; std::uint8_t Pad20[0x320]; std::uint8_t RevealNearby; };
FIELD(Galactic_Control_YC,Vtable,0); FIELD(Galactic_Control_YC,Objects,0x18); FIELD(Galactic_Control_YC,RevealNearby,0x340);
struct Control_Model_YC { std::uint8_t Pad00[0xc4]; std::int32_t State; };
FIELD(Control_Model_YC,State,0xc4);
struct Control_Global_YC { std::uint8_t Pad00[0x44]; std::int32_t State; };
FIELD(Control_Global_YC,State,0x44);
struct Control_Vector_YC { void* Vtable; Control_Object_YC** Data; std::int32_t Count; std::uint32_t Capacity; };
FIELD(Control_Vector_YC,Vtable,0); FIELD(Control_Vector_YC,Data,8); FIELD(Control_Vector_YC,Count,0x10); FIELD(Control_Vector_YC,Capacity,0x14);static_assert(sizeof(Control_Vector_YC)==0x18);
std::uintptr_t Free_Control_Vector_YC(Control_Vector_YC* vector) {
    if(vector->Data) {
        if(vector->Capacity&0x80000000U) { auto heap=(*reimpl::at<HANDLE(WINAPI*)()>(reimpl::Import::KERNEL32_GetProcessHeap))(); return static_cast<std::uint32_t>((*reimpl::at<BOOL(WINAPI*)(HANDLE,DWORD,LPVOID)>(reimpl::Import::KERNEL32_HeapFree))(heap,0,vector->Data)); }
        game_stl::Game_Delete(vector->Data,0);
    }
    return 0;
}
void Reveal_Control_Object_YC(Control_Object_YC* object,Control_Player_YC* player) { object->Planet->Revealed=1;game::Set_Object_GUI_State(reinterpret_cast<GameObjectClass*>(object),7);leaf::Notify_Owner_Visibility_VR(object,player); }
}
namespace leaf {
std::uintptr_t Update_Planet_Control_YC(void* self,std::int32_t playSound) {
    auto* mode=static_cast<Galactic_Control_YC*>(self);auto* player=static_cast<Control_Player_YC*>(Current_Pointer(::players::Primary_Field<void>()));
    float origin[3]{0,0,0};auto* source=static_cast<Galactic_Control_YC*>(Find_Child_By_Id(engine::modes::Manager_Field<void,0x0>(),0));
    auto* found=Filter_Objects_KX(source->Objects,3,-1,-1,origin,0.0f,0x7fffffff,-1); Control_Vector_YC planets;Copy_Pointer_Vector_BS(&planets,found);
    const auto radius=*engine::config::Game_Constants_Field<float,0x108>();bool changed=false;
    if(player && planets.Count>0) {
        const auto count=static_cast<std::uint32_t>(planets.Count);
        for(std::uint32_t n=0;n<count;++n) {
            auto* object=planets.Data[n]; if(!object || !object->Planet)continue; auto* planet=object->Planet;
            bool reveal=leaf::Flag_Clear_And_Value_Positive_Entry(planet->ControlKey,player);
            if(!reveal) {
                std::int32_t special=0,total=0;
                if(planet->FleetCount<1)planet->RevealTicks=0;
                else {
                    for(std::int32_t fleet=0;fleet<planet->FleetCount;++fleet) {
                        auto* unit=planet->Fleets[fleet];auto* owner=::players::Native_Index_Lookup<void*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),unit->Owner);
                        if(owner!=player)continue;
                        Control_Vector_YC contained{nullptr,nullptr,0,0}; // Private storage-only temporary; no virtual dispatch. Append_Contained_Objects_CF(unit,&contained,1);
                        // Native caches the count/data between null elements and refreshes both after the predicate calls for nonnull elements.
                        auto active=contained.Count;auto** data=contained.Data;
                        for(std::int32_t i=0;i<active;++i) {
                            auto* member=data[i];if(!member)continue;
                            if(static_cast<std::uint8_t>(Get_Object_Gate(member)) || (gameobject::Has_Type_Flags_13_14(reinterpret_cast<GameObjectClass*>(member)) && static_cast<std::uint8_t>(Get_Object_Gate(member))))++special;
                            ++total;data=contained.Data;active=contained.Count;
                        }
                        Free_Control_Vector_YC(&contained);
                    }
                    // GalacticModeClass slot 9, Is_Paused, implementation 0x1404b2360 reads only RCX and returns AL.
                    using Paused=bool(*)(void*);
                    if(total<1 || total<=special || reinterpret_cast<Paused>(mode->Vtable[9])(mode))planet->RevealTicks=0;
                    else {
                        const float threshold=static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>()) * *engine::config::Game_Constants_Field<float,0x11880>();
                        if(static_cast<float>(planet->RevealTicks)>threshold)reveal=true;
                        else planet->RevealTicks=static_cast<std::int32_t>(static_cast<std::uint32_t>(planet->RevealTicks)+1);
                    }
                }
                if(planet->SpecialOwner!=-1 && player->Settings->Reveal==1)reveal=true;
            }
            if(reveal && planet->Revealed==0) { planet->Revealed=1;game::Set_Object_GUI_State(reinterpret_cast<GameObjectClass*>(object),7);Notify_Owner_Visibility_VR(object,Current_Pointer(::players::Primary_Field<void>()));changed=true; }
            if(object->Model) {
                std::int32_t state;
                if(!planet->Revealed)state=2;
                else { auto* global=engine::graphics::Galactic_Camera<Control_Global_YC>();state=(!global || global->State!=0)?1:0; }
                static_cast<Control_Model_YC*>(game::Get_Hierarchy_Model(object->Model))->State=state;
            }
            if(reveal && mode->RevealNearby) {
                float position[3]{object->Position[0],object->Position[1],object->Position[2]};
                auto* nearby=static_cast<Control_Vector_YC*>(Filter_Objects_KX(mode->Objects,3,-1,player->Id,position,radius,0x7fffffff,-1));
                for(std::int32_t i=0;i<nearby->Count;++i) { auto* other=nearby->Data[i];if(other && other->Planet && !other->Planet->Revealed) { Reveal_Control_Object_YC(other,player);changed=true; } }
                // Signature from call site 0x1404b2a5c: RCX=GameObjectClass, EDX=behavior id 3, R8/R9 volatile after query/update calls; full RAX consumed.
                using Behavior=void*(*)(void*,std::int32_t);auto* behavior=reinterpret_cast<Behavior>(object->Vtable[2])(object,3);
                if(behavior) {
                    const auto related=engine::modes::Planet_Connection_Count(behavior,object);
                    for(std::int32_t i=0;i<related;++i) { auto* other=static_cast<Control_Object_YC*>(engine::modes::Planet_Connection_At(behavior,i));if(other && other->Planet && !other->Planet->Revealed){Reveal_Control_Object_YC(other,player);changed=true;} }
                }
            }
        }
        if(changed && playSound>0)Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(),*audio::Audio_Constants_Field<void*,0x78>(),0.0f,0,0);
    }
    return Free_Control_Vector_YC(&planets);
}
REIMPL_REPLACE(0x1404b2600,leaf::Update_Planet_Control_YC);
}
