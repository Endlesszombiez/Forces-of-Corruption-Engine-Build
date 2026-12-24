#include "game/leaf/leaf_qb/leaf_api_qb.hpp"
#include "game/render/blob.hpp"
#include "game/leaf/leaf_w/leaf_api_w.hpp"
#include "game/ui/deferred_dialog.hpp"
#include "game/foundation/scalar_one.hpp"
#include "game/ability/ability_runtime.hpp"
#include "game/modes/action_runtime.hpp"
#include "game/ui/combobox.hpp"
#include "game/modes/manager.hpp"
#include "game/ui/ui_scenes.hpp"
#include "game/story/tutorial_state.hpp"
#include "game/audio/sfx_event_reference.hpp"
#include "game/leaf/leaf_a/float4.hpp"
// Recovered leaf_qy routines. Names describe original behavior where symbols are absent.
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_qy/leaf_api_qy.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/chunk/chunk_writer.hpp"
#include "game/collision/collision_common.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/singletons.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/leaf/leaf_f/leaf_f.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_jz/leaf_api_jz.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_qt/leaf_api_qt.hpp"
#include "game/leaf/leaf_qm/leaf_api_qm.hpp"
#include "game/leaf/leaf_qe/leaf_api_qe.hpp"
#include "game/leaf/leaf_qx/leaf_api_qx.hpp"
#include "game/leaf/leaf_ot/leaf_api_ot.hpp"
#include "game/leaf/leaf_nq/leaf_api_nq.hpp"
#include "game/leaf/leaf_nt/leaf_api_nt.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_ml/leaf_api_ml.hpp"
#include "game/leaf/leaf_ps/leaf_api_ps.hpp"
#include "game/leaf/leaf_pt/leaf_api_pt.hpp"
#include "game/leaf/leaf_ln/leaf_api_ln.hpp"
#include "game/leaf/leaf_pi/leaf_api_pi.hpp"
#include "game/leaf/leaf_cc/leaf_api_cc.hpp"
#include "game/leaf/leaf_pk/leaf_api_pk.hpp"
#include "game/leaf/leaf_pq/leaf_api_pq.hpp"
#include "game/leaf/leaf_pa/leaf_api_pa.hpp"
#include "game/leaf/leaf_on/leaf_api_on.hpp"
#include "game/leaf/leaf_lk/leaf_api_lk.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "game/leaf/leaf_lt/leaf_api_lt.hpp"
#include "game/leaf/leaf_od/leaf_api_od.hpp"
#include "game/leaf/leaf_pe/leaf_api_pe.hpp"
#include "game/leaf/leaf_kj/leaf_api_kj.hpp"
#include <cstring>
#include <cstddef>
#include <cstdint>

namespace {
#define FIELD(T, M, O) static_assert(offsetof(T, M) == O)
// GameForcePerceptualEvaluatorClass, vtable 1408c1a10; micro ids 0/1.
struct ForceEvaluator { std::uint8_t Pad[0x88]; std::uint32_t First, Second; };
FIELD(ForceEvaluator,First,0x88); FIELD(ForceEvaluator,Second,0x8c);
// Shared GameObjectClass fields read by the ability and locomotor routines.
struct TypeInfo { std::uint8_t Pad[0x35]; std::uint8_t UsesAnimation; std::uint8_t Pad36[0xb]; std::uint8_t GrenadeTarget; std::uint8_t Pad42[0xb6]; game_stl::String Name; };
FIELD(TypeInfo,UsesAnimation,0x35); FIELD(TypeInfo,GrenadeTarget,0x41); FIELD(TypeInfo,Name,0xf8);
struct ObjectState { std::uint8_t Pad[0x138]; std::uint32_t State; };
FIELD(ObjectState,State,0x138);
struct MovementInfo { std::uint8_t Pad[0xec]; float DefaultSpeed, OverrideSpeed; };
FIELD(MovementInfo,DefaultSpeed,0xec); FIELD(MovementInfo,OverrideSpeed,0xf0);
struct TargetState { std::uint8_t Pad[8]; void* Target; std::uint8_t Pad10[0x138]; void* SecondaryTarget; };
FIELD(TargetState,Target,8); FIELD(TargetState,SecondaryTarget,0x148);
struct ObjectView { std::uint8_t Pad[0x38]; std::uint8_t SignalGenerator[0x20]; std::uint32_t Owner; std::uint8_t Pad5c[0x4c]; MovementInfo* Movement; std::uint8_t Padb0[0x40]; TargetState* Targeting; std::uint8_t Padf8[8]; ObjectState* State; std::uint8_t Pad108[0x190]; TypeInfo* Type; void* Active; std::uint8_t Pad2a8[0xf8]; std::uint8_t Flags; std::uint8_t Pad3a1[0x13]; std::uint8_t Clash; };
FIELD(ObjectView,SignalGenerator,0x38); FIELD(ObjectView,Owner,0x58); FIELD(ObjectView,Movement,0xa8); FIELD(ObjectView,Targeting,0xf0); FIELD(ObjectView,State,0x100); FIELD(ObjectView,Type,0x298); FIELD(ObjectView,Active,0x2a0); FIELD(ObjectView,Flags,0x3a0); FIELD(ObjectView,Clash,0x3b4);
struct BehaviorView { std::uint8_t Pad[0x18]; std::uint8_t Listener[0x10]; ObjectView* Object; };
FIELD(BehaviorView,Listener,0x18); FIELD(BehaviorView,Object,0x28);
struct TacticalEvaluator { std::uint8_t Pad[0x88]; std::uint8_t Identity[0x10]; std::uint64_t Value; };
FIELD(TacticalEvaluator,Identity,0x88); FIELD(TacticalEvaluator,Value,0x98);
// AttackActionClass, RTTI 1408cde20. Registered records are both 0x10 bytes.
struct AttackAction { std::uint8_t Base[0xc8]; std::uint8_t Target[0x10]; std::uint32_t D8, DC, E0, E4, E8; std::uint8_t Padec[4]; game_stl::String Name; std::uint8_t Named[0x10]; std::uint8_t Flag; std::uint8_t Pad121[3]; std::uint32_t A, B, C; };
FIELD(AttackAction,Target,0xc8); FIELD(AttackAction,D8,0xd8); FIELD(AttackAction,DC,0xdc); FIELD(AttackAction,E0,0xe0); FIELD(AttackAction,E4,0xe4); FIELD(AttackAction,E8,0xe8); FIELD(AttackAction,Name,0xf0); FIELD(AttackAction,Named,0x110); FIELD(AttackAction,Flag,0x120); FIELD(AttackAction,A,0x124); FIELD(AttackAction,B,0x128); FIELD(AttackAction,C,0x12c); static_assert(sizeof(AttackAction)==0x130);
struct DialogEvent { std::uint32_t Kind; std::uint8_t Pad[4]; game_stl::String Name; };
FIELD(DialogEvent,Kind,0); FIELD(DialogEvent,Name,8);
// Common special-ability header, then class-specific validation fields.
struct AbilityFields { std::uint8_t Pad[0x18]; game_stl::String Name; std::uint8_t Pad38[0x28]; std::uint64_t Categories; std::uint8_t Pad68[0x10]; std::int32_t TypeCount; std::uint8_t Pad7c[0xfc]; float Range, Interval, Value, Radius, Multiplier, DeployMultiplier; std::uint8_t Pad190[8]; std::int32_t Mines; std::uint8_t Pad19c[0x4c]; float DrainRadius; };
FIELD(AbilityFields,Name,0x18); FIELD(AbilityFields,Categories,0x60); FIELD(AbilityFields,TypeCount,0x78); FIELD(AbilityFields,Range,0x178); FIELD(AbilityFields,Interval,0x17c); FIELD(AbilityFields,Value,0x180); FIELD(AbilityFields,Radius,0x184); FIELD(AbilityFields,Multiplier,0x188); FIELD(AbilityFields,DeployMultiplier,0x18c); FIELD(AbilityFields,Mines,0x198); FIELD(AbilityFields,DrainRadius,0x1e8);
struct IncomeFields { std::uint8_t Pad[0x184]; std::uint8_t Split, FavorsOwner, FullAmount; };
FIELD(IncomeFields,Split,0x184); FIELD(IncomeFields,FavorsOwner,0x185); FIELD(IncomeFields,FullAmount,0x186);
// Original frame gives the formatter buffer [rsp+20,rsp+120), 0x100 bytes.
void Warn(AbilityFields* p, std::uintptr_t format, char (&message)[0x100]) {
    leaf::Format_Narrow_Unbounded_Flagged_IY(message,reimpl::at<const char>(format),p->Name.c_str());
    leaf::Log_Warn_Message_Popup(message,0,0); // CODEX_INDIRECT rule 8: residual registers are don't-care.
}
struct DestroyEvent { std::uint8_t Pad[0x390]; std::uint32_t* First; std::uint32_t* Last; };
FIELD(DestroyEvent,First,0x390); FIELD(DestroyEvent,Last,0x398);
struct SaveNode { SaveNode* Next; SaveNode* Previous; std::uint32_t Key; std::uint8_t Pad14[4]; void* Collections; };
FIELD(SaveNode,Next,0); FIELD(SaveNode,Key,0x10); FIELD(SaveNode,Collections,0x18);
struct LandMode { std::uint8_t Pad[0x350]; SaveNode* Head; };
FIELD(LandMode,Head,0x350);
struct EnterEvent { std::uint8_t Pad[0x360]; game_stl::String* First; game_stl::String* Last; std::uint8_t Pad370[0x38]; std::uint32_t Mode; };
FIELD(EnterEvent,First,0x360); FIELD(EnterEvent,Last,0x368); FIELD(EnterEvent,Mode,0x3a8);
struct Retreat { std::uint8_t Pad[0x1c]; std::int32_t Owner; std::uint8_t Pad20[8]; std::int32_t Count; };
FIELD(Retreat,Owner,0x1c); FIELD(Retreat,Count,0x28);
struct ModeRecord { std::uint32_t Unknown; std::int32_t First,Second; };
FIELD(ModeRecord,First,4); FIELD(ModeRecord,Second,8);
struct OwnerType { std::uint8_t Pad[0x20a8]; std::uint8_t Enabled; };
FIELD(OwnerType,Enabled,0x20a8);
struct OwnerRecord { std::uint8_t Pad[0x68]; OwnerType* Type; };
FIELD(OwnerRecord,Type,0x68);
// alBlob, primary/secondary vtables 140819140 / 1408191d8 / 1408191e8.
struct Blob { void* Vtable; std::uint8_t Pad8[8]; void* Vtable10; std::uint8_t Pad18[8]; void* Vtable20; std::uint8_t Pad28[0xa4]; std::uint16_t Flags; std::uint8_t Padce[0x32]; float Scale[2]; float Angle; float Position[3]; float Alpha; float Color[4]; std::uint32_t State; std::uint8_t Pad130[0x40]; };
FIELD(Blob,Vtable,0); FIELD(Blob,Vtable10,0x10); FIELD(Blob,Vtable20,0x20); FIELD(Blob,Flags,0xcc); FIELD(Blob,Scale,0x100); FIELD(Blob,Angle,0x108); FIELD(Blob,Position,0x10c); FIELD(Blob,Alpha,0x118); FIELD(Blob,Color,0x11c); FIELD(Blob,State,0x12c); static_assert(sizeof(Blob)==0x170);
// GUIGadgetComboboxClass, vtable 1408504d0. Texture rectangles are 0x90 bytes.
struct Combo { std::uint8_t Base[0x98]; game_stl::WString Text; float ColorA[4],ColorB[4]; std::uint32_t Selected; std::uint8_t Paddc[4]; void* Selection; std::uint8_t Flag; std::uint8_t Pade9[7]; std::uint8_t TextureA[0x90],TextureB[0x90],TextureC[0x90]; std::uint8_t Pad2a0[0x30]; std::uint8_t DrawText[0xc8]; std::uint8_t Open,Changed; std::uint8_t Tail[0x1e]; };
FIELD(Combo,Text,0x98); FIELD(Combo,ColorA,0xb8); FIELD(Combo,ColorB,0xc8); FIELD(Combo,Selected,0xd8); FIELD(Combo,Selection,0xe0); FIELD(Combo,Flag,0xe8); FIELD(Combo,TextureA,0xf0); FIELD(Combo,TextureB,0x180); FIELD(Combo,TextureC,0x210); FIELD(Combo,DrawText,0x2d0); FIELD(Combo,Open,0x398); FIELD(Combo,Changed,0x399); static_assert(sizeof(Combo)==0x3b8);
#undef FIELD
}
namespace leaf {
bool GameForcePerceptualEvaluatorClass_Load_QY(void* self,void* input) {
    auto* p=static_cast<ForceEvaluator*>(self); auto* r=static_cast<ChunkReaderClass*>(input);
    if(r->Cur_Chunk_Id()!=0x10000) return (Load_Perceptual_Evaluator_QT(self,input)&1)!=0;
    while(r->Open_Micro_Chunk()) {
        const auto id=r->Cur_Micro_Chunk_Id();
        if(id==0) r->Read(&p->First,4,nullptr);
        else if(id==1) r->Read(&p->Second,4,nullptr);
        r->Close_Micro_Chunk();
    }
    return true;
}
REIMPL_REPLACE(0x1406e3fd0,leaf::GameForcePerceptualEvaluatorClass_Load_QY);
bool CableAttackAbilityClass_Can_Target_QY(void* self,void* source,void* target) {
    auto* s=static_cast<ObjectView*>(source); auto* t=static_cast<ObjectView*>(target);
    if(!s || !t) return false;
    if(!Relate_Related_Owner_Pair_Entry(t,s->Owner,0)) return false;
    if(!leaf_h::Test_Object_Against_Owner(static_cast<leaf_h::PairFieldsOwner*>(self),t)) return false;
    if((s->Clash==1 || t->Clash==1) && !GameObject_Shares_Hero_Clash_OT(s,t)) return false;
    return s->State && s->State->State==0 && t->Active!=nullptr;
}
REIMPL_REPLACE(0x1406f2b40,leaf::CableAttackAbilityClass_Can_Target_QY);
void* AttackActionClass_Clone_QY(void* self) {
 return engine::modes::Clone_Action(self,engine::modes::Action_Kind::Attack);
}
REIMPL_REPLACE(0x14071eb30,leaf::AttackActionClass_Clone_QY);
float LocomotorCommonClass_Acceleration_QY(void* self) {
    auto* p=static_cast<BehaviorView*>(self); auto* type=p->Object->Type;
    if(!type) return 0;
    float result=collision::Collision_Type_Speed(type,p->Object); // rdx already holds the object.
    if(type->UsesAnimation) {
        const auto count=static_cast<std::int32_t>(Object_Animation_Frame_Count_ML(p->Object,0x10));
        if(count>0) {
            const float base=reimpl::original<float(*)(void*)>(0x140372b90)(type);
            const float speed=collision::Collision_Type_Speed(type,p->Object);
            const float ratio=speed/base;
            result=((base/static_cast<float>(count))*ratio)*ratio;
        }
    } else {
        const float factor=Scaled_Movement_Speed_PS(type,p->Object);
        if(factor>0) return factor;
    }
    return result;
}
REIMPL_REPLACE(0x14042c400,leaf::LocomotorCommonClass_Acceleration_QY);
std::uint8_t TacticalObjectPerceptualEvaluatorClass_Save_QY(void* self,void* output,std::uint8_t mode) {
    auto* p=static_cast<TacticalEvaluator*>(self); auto* w=static_cast<ChunkWriterClass*>(output);
    std::uint8_t ok=static_cast<std::uint8_t>(PerceptualEvaluatorClass_Save_NQ(self,output,mode));
    ok&=static_cast<std::uint8_t>(w->Begin_Chunk(0x10000)); ok&=static_cast<std::uint8_t>(w->Begin_Micro_Chunk(0)); ok&=static_cast<std::uint8_t>(w->Write(&p->Value,8,nullptr)); ok&=static_cast<std::uint8_t>(w->End_Micro_Chunk());
    void* identity=p ? p->Identity : nullptr;
    ok&=static_cast<std::uint8_t>(w->Begin_Micro_Chunk(1)); ok&=static_cast<std::uint8_t>(w->Write(&identity,8,nullptr)); ok&=static_cast<std::uint8_t>(w->End_Micro_Chunk());
    foundation::note_saved_identity(reinterpret_cast<std::uint64_t>(identity));
    ok&=static_cast<std::uint8_t>(w->End_Chunk()); return ok;
}
REIMPL_REPLACE(0x1406d8250,leaf::TacticalObjectPerceptualEvaluatorClass_Save_QY);
bool GrenadeAttackAbilityClass_Can_Target_QY(void* self,void* source,void* target) {
    auto* s=static_cast<ObjectView*>(source); auto* t=static_cast<ObjectView*>(target);
    if(!s || !t) return false;
    if(!Relate_Related_Owner_Pair_Entry(t,s->Owner,0)) return false;
    if(!leaf_h::Test_Object_Against_Owner(static_cast<leaf_h::PairFieldsOwner*>(self),t)) return false;
    if(!t->Type->GrenadeTarget) return false;
    if((s->Clash==1 || t->Clash==1) && !GameObject_Shares_Hero_Clash_OT(s,t)) return false;
    return (t->Flags&0xc2)==0 && t->Active!=nullptr;
}
REIMPL_REPLACE(0x140700c10,leaf::GrenadeAttackAbilityClass_Can_Target_QY);
std::uintptr_t ProximityMinesAbilityClass_Validate_QY(void* self) {
    auto* p=static_cast<AbilityFields*>(self); auto result=Validate_Special_Ability_NT(self);
    if(p->Range<0) { engine::abilities::Warn("Error: (%s) Activation_Min_Range cannot be less than zero.",p->Name.c_str()); p->Range=0; result=0; }
    if(p->Interval<0) { engine::abilities::Warn("Error: (%s) Activation_Max_Range cannot be less than zero.",p->Name.c_str()); p->Interval=0; result=0; }
    if(p->Radius<=0) { engine::abilities::Warn("Error: (%s) Trigger_Radius cannot be less than or equal to zero.",p->Name.c_str()); p->Radius=10; result=0; }
    if(p->Mines<=0) { engine::abilities::Warn("Error: (%s) Number_Of_Mines cannot be less than or equal to zero.",p->Name.c_str()); p->Mines=1; result=0; }
    return result;
}
REIMPL_REPLACE(0x14071a9a0,leaf::ProximityMinesAbilityClass_Validate_QY);
void TargetingBehaviorClass_Replace_Target_QY(void* self,void* previous,void* replacement) {
    if(!previous || previous==replacement) return;
    auto* p=static_cast<BehaviorView*>(self); auto* state=p->Object->Targeting; if(!state) return;
    bool changed=false;
    if(state->Target==previous) { state->Target=replacement; changed=true; }
    if(state->SecondaryTarget==previous) { state->SecondaryTarget=replacement; changed=true; }
    auto* old=static_cast<ObjectView*>(previous);
    Find_Dword_Key_Or_Return_Self_JZ(statics::Signal_Generator(),old->SignalGenerator,p->Listener,0x28);
    Find_Dword_Key_Or_Return_Self_JZ(statics::Signal_Generator(),old->SignalGenerator,p->Listener,1);
    if(changed && replacement) {
        auto* next=static_cast<ObjectView*>(replacement);
        Attach_Signal_If_Present_QP(statics::Signal_Generator(),next->SignalGenerator,p->Listener,0x28);
        Attach_Signal_If_Present_QP(statics::Signal_Generator(),next->SignalGenerator,p->Listener,1);
    }
}
REIMPL_REPLACE(0x140569310,leaf::TargetingBehaviorClass_Replace_Target_QY);
std::uintptr_t Dialog_Button_Event_QY(void* self) {
    auto* p=static_cast<DialogEvent*>(self);
    if(p->Kind==0) { engine::ui::Deferred_Dialog().Result=0; return Cancel_Deferred_Entry_QX(); }
    if(p->Kind!=1) return 0; // Incoming RAX is not a result (rule 5).
    const std::uint64_t length=p->Name.Size;
    std::uint32_t residual=0; // No compare means the incoming RAX is unspecified (rule 5).
    if(length==0x1a && (residual=static_cast<std::uint32_t>(std::memcmp(p->Name.c_str(),"IDC_DIALOG_BOX_BUTTON_LEFT",0x1a)))==0) {
        engine::ui::Deferred_Dialog().Result=1; return Cancel_Deferred_Entry_QX();
    }
    if(length==0x1c && (residual=static_cast<std::uint32_t>(std::memcmp(p->Name.c_str(),"IDC_DIALOG_BOX_BUTTON_CENTER",0x1c)))==0) {
        engine::ui::Deferred_Dialog().Result=2; return Cancel_Deferred_Entry_QX();
    }
    if(length==0x1b) {
        const auto result=std::memcmp(p->Name.c_str(),"IDC_DIALOG_BOX_BUTTON_RIGHT",0x1b);
        if(result==0) { engine::ui::Deferred_Dialog().Result=3; return Cancel_Deferred_Entry_QX(); }
        return static_cast<std::uint32_t>(result);
    }
    // Preserve EAX when an earlier string comparison ran.
    return residual;
}
REIMPL_REPLACE(0x14009acf0,leaf::Dialog_Button_Event_QY);
std::uintptr_t ForceHealingAbilityClass_Validate_QY(void* self) {
    auto* p=static_cast<AbilityFields*>(self);auto result=Validate_Special_Ability_NT(self);
    auto warn=[&](const char* format){engine::abilities::Warn(format,p->Name.c_str());};
    if(p->Interval<0) { warn("Warning: (%s) Heal_Percent cannot be less than zero!"); p->Interval=0; result=0; }
    if(p->Radius<=0) { warn("Warning: (%s) Healing_Interval_In_Secs must be greater than zero!"); p->Radius=10; result=0; }
    if(p->Range<0) { warn("Warning: (%s) Heal_Range must be zero or greater!"); p->Range=0; result=0; }
    if(p->Range>0 && !p->Categories && p->TypeCount<=0) { warn("Warning: (%s) You should really specify a value for either Applicable_Unit_Categories or Applicable_Unit_Types, otherwise this ability won't affect any units at all."); result=0; }
    return result;
}
REIMPL_REPLACE(0x1406fc980,leaf::ForceHealingAbilityClass_Validate_QY);
std::uint8_t StoryEventDestroyClass_Save_QY(void* self,void* output) {
    auto* p=static_cast<DestroyEvent*>(self); auto* w=static_cast<ChunkWriterClass*>(output);
    std::uint8_t ok=static_cast<std::uint8_t>(w->Begin_Chunk(0x19))&1;
    ok&=StoryEventClass_Save(self,output); ok&=static_cast<std::uint8_t>(w->End_Chunk()); ok&=static_cast<std::uint8_t>(w->Begin_Chunk(0x1a));
    std::uint32_t i=0;
    if(p->Last-p->First!=0) do {
        ok&=static_cast<std::uint8_t>(w->Begin_Micro_Chunk(0x1f)); ok&=static_cast<std::uint8_t>(w->Write(p->First+i,4,nullptr)); ok&=static_cast<std::uint8_t>(w->End_Micro_Chunk());
        ++i;
    } while(static_cast<std::uint64_t>(i)<static_cast<std::uint64_t>(p->Last-p->First));
    ok&=static_cast<std::uint8_t>(w->End_Chunk()); return ok;
}
REIMPL_REPLACE(0x140463480,leaf::StoryEventDestroyClass_Save_QY);
void* GUIGadgetComboboxClass_Delete_QY(void* self,std::uint32_t flags) {return engine::ui::Delete_Combobox(self,flags);}
REIMPL_REPLACE(0x1401e7920,leaf::GUIGadgetComboboxClass_Delete_QY);
float LocomotorCommonClass_Deceleration_QY(void* self) {
    auto* p=static_cast<BehaviorView*>(self); auto* object=p->Object; auto* type=object->Type;
    if(!type || !object->Movement) return 0;
    auto* movement=object->Movement;
    float result=collision::Collision_Type_Speed(type,object);
    if(type->UsesAnimation) {
        float minimum=result;
        if(movement->OverrideSpeed>0) minimum=movement->OverrideSpeed;
        else if(movement->DefaultSpeed>0) minimum=movement->DefaultSpeed;
        result*=(0x1.8p-1f);
        result=result>minimum ? result : minimum; // maxss selects the second operand for NaN/equality.
        const auto count=Object_Animation_Frame_Count_ML(p->Object,0x11);
        if(count!=0) {
            float base=reimpl::original<float(*)(void*)>(0x140372b90)(type);
            result/=base;
            const auto frames=static_cast<std::uint32_t>(count-1U); // LEA ECX zero extends before cvtsi2ss RCX.
            base/=static_cast<float>(static_cast<std::uint64_t>(frames));
            return (base*result)*result;
        }
    } else {
        const float factor=Movement_Scaled_Factor_PT(type,p->Object);
        if(factor>0) return factor;
    }
    return result;
}
REIMPL_REPLACE(0x14042c4c0,leaf::LocomotorCommonClass_Deceleration_QY);
std::uint32_t LandRetreatCoordinatorClass_Status_QY(void* self,std::int32_t owner) {
    auto* p=static_cast<Retreat*>(self); void* manager=engine::modes::Manager_Field<void,0x0>();
    if(owner==-1 || leaf_f::Has_Kind3_Pointer_Not_Kind1(static_cast<leaf_f::KindOwner*>(manager))==1 || reimpl::original<bool(*)(void*)>(0x14028af80)(manager)==1) return 1;
    if(Next_Mode_Record_PA(manager) && static_cast<ModeRecord*>(Next_Mode_Record_PA(manager))->First!=owner && static_cast<ModeRecord*>(Next_Mode_Record_PA(manager))->Second!=owner) return 1;
    if(p->Count>0) return 2;
    if(p->Owner!=-1 && p->Owner!=owner) return 5;
    auto* record=static_cast<OwnerRecord*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),owner));
    if(record && record->Type->Enabled && leaf::Pointer_List_Does_Not_Contain_W(engine::tutorial::Field<void>(0x0),record->Type)) return Player_Modifier_State_ON(record);
    return 1;
}
REIMPL_REPLACE(0x1405354d0,leaf::LandRetreatCoordinatorClass_Status_QY);
std::uint32_t LandModeClass_Save_Collections_QY(void* self,void* output,std::uint8_t skip) {
    auto* p=static_cast<LandMode*>(self); auto* w=static_cast<ChunkWriterClass*>(output); std::uint8_t ok=1;
    if(!skip) for(auto* n=p->Head->Next;n!=p->Head;n=n->Next) {
        ok&=static_cast<std::uint8_t>(w->Begin_Chunk(0)); ok&=static_cast<std::uint8_t>(w->Begin_Chunk(1)); ok&=static_cast<std::uint8_t>(w->Begin_Micro_Chunk(0)); ok&=static_cast<std::uint8_t>(w->Write(&n->Key,4,nullptr)); ok&=static_cast<std::uint8_t>(w->End_Micro_Chunk()); ok&=static_cast<std::uint8_t>(w->End_Chunk());
        ok&=static_cast<std::uint8_t>(w->Begin_Chunk(2)); ok&=static_cast<std::uint8_t>(Save_Timed_Collections_PI(n->Collections,w)); ok&=static_cast<std::uint8_t>(w->End_Chunk()); ok&=static_cast<std::uint8_t>(w->End_Chunk());
    }
    return ok; // movzx eax,dil, not a byte return.
}
REIMPL_REPLACE(0x1403ba070,leaf::LandModeClass_Save_Collections_QY);
bool StoryEventEnterClass_Matches_QY(void* self,void* source,void* target) {
    if(!source || !target) return false;
    auto* p=static_cast<EnterEvent*>(self); auto* object=static_cast<ObjectView*>(target); std::uint32_t i=0;
    if(p->Last-p->First==0) return false;
    do {
        auto* name=p->First+i; auto* type=object->Type;
        if(name->Size==type->Name.Size && std::memcmp(name->c_str(),type->Name.c_str(),name->Size)==0 &&
           Faction_Selection_Mode_Matches_CC(self,source,p->Mode) && (Selection_Contains_Required_Types_PK(self,source)&0xff)!=0 && (Matches_Contained_Type_Name_PQ(self,target)&0xff)!=0) return true;
        ++i;
    } while(static_cast<std::uint64_t>(i)<static_cast<std::uint64_t>(p->Last-p->First));
    return false;
}
REIMPL_REPLACE(0x140452400,leaf::StoryEventEnterClass_Matches_QY);
std::uintptr_t BattlefieldModifierAbilityClass_Validate_QY(void* self) {
    auto* p=static_cast<AbilityFields*>(self); auto result=Validate_Special_Ability_NT(self);
    auto warn=[&](const char* format){engine::abilities::Warn(format,p->Name.c_str());};
    if(p->Interval<=0) { warn("Error: (%s) FOW_Reveal_Range_Multiplier must be greater than zero!"); p->Interval=1; result=0; }
    if(p->Value<=0) { warn("Error: (%s) Reinforcement_Time_Multiplier must be greater than zero!"); p->Value=1; result=0; }
    if(p->Radius<=0) { warn("Error: (%s) Stealth_Duration_Multiplier must be greater than zero!"); p->Radius=1; result=0; }
    if(p->Multiplier<=0) { warn("Error: (%s) Capture_Point_Time_Multiplier must be greater than zero!"); p->Multiplier=1; result=0; }
    if(p->DeployMultiplier<=0) { warn("Error: (%s) Reinforcement_Deploy_Time_Multiplier must be greater than zero!"); p->DeployMultiplier=1; result=0; }
    return result;
}
REIMPL_REPLACE(0x1406f1850,leaf::BattlefieldModifierAbilityClass_Validate_QY);
void* alBlob_Clone_QY(void* self) {
    auto* source=static_cast<Blob*>(self); auto* p=static_cast<Blob*>(game_stl::Game_New(0x170));
    try {
    leaf::Construct_Blob_QB(p);
    float scale[2],position[3];
    scale[0]=source->Scale[0]; scale[1]=source->Scale[1];
    position[0]=source->Position[0]; position[1]=source->Position[1]; position[2]=source->Position[2];
    alBlob_Set_Transform_PK(p,position,source->Angle,scale,source->Alpha);
    p->State=source->State; return p;
    } catch(...) {game_stl::Game_Delete(p,0x170);throw;}
}
REIMPL_REPLACE(0x14013b220,leaf::alBlob_Clone_QY);
std::uintptr_t DrainLifeAbilityClass_Validate_QY(void* self) {
    auto* p=static_cast<AbilityFields*>(self); auto result=Validate_Special_Ability_NT(self);
    auto warn=[&](const char* format){engine::abilities::Warn(format,p->Name.c_str());};
    if(!p->Categories && p->TypeCount<=0) { warn("Warning: (%s) You should really specify a value for either Applicable_Unit_Categories\nor Applicable_Unit_Types, otherwise this ability won't be able to activate."); result=0; }
    if(p->Range<=0) { warn("Error: (%s) Damage_Per_Second must be greater than zero."); p->Range=10; result=0; }
    if(p->Interval<=0) { warn("Error: (%s) Duration_In_Seconds must be greater than zero."); p->Interval=1; result=0; }
    if(p->Value<0) { warn("Error: (%s) Charging_Time_In_Seconds must be greater than or equal to zero."); p->Value=0; result=0; }
    if(p->DrainRadius<=0) { warn("Error: (%s) Drain_Radius must be greater than zero."); p->DrainRadius=50; result=0; }
    return result;
}
REIMPL_REPLACE(0x14071be70,leaf::DrainLifeAbilityClass_Validate_QY);
std::uintptr_t IncomeStreamAbilityClass_Validate_QY(void* self) {
    auto* p=static_cast<AbilityFields*>(self); auto* flags=static_cast<IncomeFields*>(self); auto result=Validate_Special_Ability_NT(self);
    if(p->Interval<=0) { engine::abilities::Warn("Error: (%s) Base_Interval_In_Secs must be greater than zero!",p->Name.c_str()); p->Interval=1; result=0; }
    if(flags->FavorsOwner==1) {
        if(flags->Split==1) {
            if(p->Value<0 || p->Value>=(0x1p+0f)) {
                engine::abilities::Warn("Error: (%s) Owner_Income_Percentage must be greater than\nzero but less than one when income is being split with allies.",p->Name.c_str()); result=0;
                const float value=p->Value;
                const float cap=(0x1.fae148p-1f);
                p->Value=value<0 ? 0 : (cap<value ? cap : value); // minss: second operand wins on NaN.
            }
        } else {
            engine::abilities::Warn("Warning: (%s) Split_Favors_Owner being true is irrelevant when Split_Income_With_Allies is true.",p->Name.c_str()); flags->FavorsOwner=0; p->Value=0; result=0;
        }
    }
    if(flags->FullAmount && flags->FavorsOwner) { engine::abilities::Warn("Warning: (%s) Split_Favors_Owner and Full_Amount_To_Everyone cannot both be set at the same time!",p->Name.c_str()); flags->FavorsOwner=0; flags->FullAmount=0; result=0; }
    return result;
}
REIMPL_REPLACE(0x140703d00,leaf::IncomeStreamAbilityClass_Validate_QY);
} // namespace leaf
