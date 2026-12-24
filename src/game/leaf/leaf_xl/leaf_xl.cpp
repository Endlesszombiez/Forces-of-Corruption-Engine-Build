#include "game/ui/dialog_activity.hpp"
#include "game/ui/land_auto_resolve.hpp"
#include "game/statics/static_templates.hpp"
#include "game/pathfinding/space_pathfinder.hpp"
#include "game/foundation/last_formation_order.hpp"
#include "game/leaf/leaf_g/timeout_predicate.hpp"
#include "game/leaf/leaf_v/leaf_api_v.hpp"
#include "game/ai/perception_tokens.hpp"
#include "game/foundation/movement_classes.hpp"
#include "game/leaf/leaf_jg/leaf_api_jg.hpp"
#include "game/leaf/leaf_s/leaf_api_s.hpp"
#include "game/render/occlusion_cache.hpp"
#include "game/leaf/leaf_fb/leaf_api_fb.hpp"
#include "game/config/game_constants.hpp"
#include "game/foundation/enum_conversion.hpp"
#include "game/leaf/leaf_pa/leaf_api_pa.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/ui/input_suspension.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/config/modal.hpp"
#include "game/modes/manager.hpp"
#include "game/events/queue.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/input/cursor_manager.hpp"
#include "game/render/terrain_overlay.hpp"
#include "game/render/transform_state.hpp"
#include "game/localization/database.hpp"
#include "game/threading/thread_identity.hpp"
#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/ui/named_control.hpp"
#include "leaf_api_xl.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_o/leaf_api_o.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_lb/leaf_api_lb.hpp"
#include "game/leaf/leaf_ju/leaf_api_ju.hpp"
#include "game/leaf/leaf_xa/leaf_api_xa.hpp"
#include "game/leaf/leaf_xb/leaf_api_xb.hpp"
#include "game/leaf/leaf_kt/leaf_api_kt.hpp"
#include "game/leaf/leaf_xd/leaf_api_xd.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/collision/collision_common.hpp"
#include <cstddef>
#include <cstdint>
#include <cmath>
#include <cstring>
#include <intrin.h>
namespace {
using I32 = std::int32_t;
using U32 = std::uint32_t;
using Word = std::uintptr_t;
using U8 = std::uint8_t;
#define XL_FIELD(T, F, O) static_assert(offsetof(T,F)==O)
// StoryEventClass and its derived events, field evidence 0x14045e480/5c0.
struct StoryEvent_XL {
 U8 Pad0[0x4d]; U8 Triggered; U8 Pad4e[0x228-0x4e]; void* Plot;
 U8 Pad230[0x308-0x230]; float Timeout; U8 Pad30c[0x338-0x30c]; I32 PrerequisiteCount;
 U8 Pad33c[0x378-0x33c]; U32* Counts; U8 Pad380[0x10]; U32* SavedFirst; U32* SavedLast;
};
XL_FIELD(StoryEvent_XL,Triggered,0x4d); XL_FIELD(StoryEvent_XL,Plot,0x228);
XL_FIELD(StoryEvent_XL,Timeout,0x308); XL_FIELD(StoryEvent_XL,PrerequisiteCount,0x338);
XL_FIELD(StoryEvent_XL,Counts,0x378); XL_FIELD(StoryEvent_XL,SavedFirst,0x390); XL_FIELD(StoryEvent_XL,SavedLast,0x398);
struct TargetInfo_XL { U8 Pad0[8]; void* Lookup; void* Target; U8 Pad18[0x60]; void* Behavior; U8 Pad80[0xc4]; I32 TargetId; };
XL_FIELD(TargetInfo_XL,Lookup,8); XL_FIELD(TargetInfo_XL,Target,0x10); XL_FIELD(TargetInfo_XL,Behavior,0x78); XL_FIELD(TargetInfo_XL,TargetId,0x144);
struct TargetObject_XL { U8 Pad0[0xf0]; TargetInfo_XL* Info; };
XL_FIELD(TargetObject_XL,Info,0xf0);
struct Behavior_XL { void** Table; U8 Pad8[0x20]; TargetObject_XL* Object; };
XL_FIELD(Behavior_XL,Object,0x28);
struct FleetInfo_XL { U8 Pad0[0x40]; void* Planet; I32 Slot; I32 Index; };
XL_FIELD(FleetInfo_XL,Planet,0x40); XL_FIELD(FleetInfo_XL,Slot,0x48); XL_FIELD(FleetInfo_XL,Index,0x4c);
struct FleetObject_XL { U8 Pad0[0x58]; I32 Owner; U8 Pad5c[0x64]; FleetInfo_XL* Fleet; };
XL_FIELD(FleetObject_XL,Owner,0x58); XL_FIELD(FleetObject_XL,Fleet,0xc0);
struct PlayerFlag_XL { U8 Pad0[0x62]; U8 Local; };
XL_FIELD(PlayerFlag_XL,Local,0x62);
// Storage-only member cleanup layout, original class name unknown.
struct ContainerOwner_XL { game_stl::String Name; Word EmptyMember; game_stl::Vector<game_stl::String> Names; game_stl::Vector<Word> Arrays[6]; };
XL_FIELD(ContainerOwner_XL,Name,0); XL_FIELD(ContainerOwner_XL,EmptyMember,0x20); XL_FIELD(ContainerOwner_XL,Names,0x28); XL_FIELD(ContainerOwner_XL,Arrays,0x40);
struct Position_XL { U8 Pad0[0x78]; float X,Y,Z,Angle; };
XL_FIELD(Position_XL,X,0x78); XL_FIELD(Position_XL,Y,0x7c); XL_FIELD(Position_XL,Angle,0x84);
struct InfantryInfo_XL { U8 Pad0[0x114]; float Forward,Side,Up; };
XL_FIELD(InfantryInfo_XL,Forward,0x114); XL_FIELD(InfantryInfo_XL,Side,0x118); XL_FIELD(InfantryInfo_XL,Up,0x11c);
struct InfantryObject_XL { U8 Pad0[0x78]; float X,Y; U8 Pad80[0x28]; InfantryInfo_XL* Infantry; U8 Padb0[0x200]; Position_XL* Team; };
XL_FIELD(InfantryObject_XL,X,0x78); XL_FIELD(InfantryObject_XL,Y,0x7c); XL_FIELD(InfantryObject_XL,Infantry,0xa8); XL_FIELD(InfantryObject_XL,Team,0x2b0);
struct Reveal_XL { void** Table; U8 Pad8[0x40]; float RadiusSquared; };
XL_FIELD(Reveal_XL,RadiusSquared,0x48);
struct RevealSettings_XL { U8 Pad0[0x2c]; float Near,Far; };
XL_FIELD(RevealSettings_XL,Near,0x2c); XL_FIELD(RevealSettings_XL,Far,0x30);
struct FrameIndex_XL { U8 Pad0[0x10]; U32 Index; };
XL_FIELD(FrameIndex_XL,Index,0x10);
struct GuiRow_XL { void* Object; void* Children[48]; };
static_assert(sizeof(GuiRow_XL)==0x188);
XL_FIELD(GuiRow_XL,Object,0); XL_FIELD(GuiRow_XL,Children,8);
struct FleetGui_XL { U8 Pad0[0xde0]; GuiRow_XL* Rows; I32 Count; U8 Padec[0x2150-0xdec]; void* Selected; U8 Pad2158[0x50]; U8 CallbackPending; U8 Pad21a9[0x27d0-0x21a9]; void (*Callback)(Word,Word,void*); };
XL_FIELD(FleetGui_XL,Rows,0xde0); XL_FIELD(FleetGui_XL,Count,0xde8); XL_FIELD(FleetGui_XL,Selected,0x2150); XL_FIELD(FleetGui_XL,CallbackPending,0x21a8); XL_FIELD(FleetGui_XL,Callback,0x27d0);
struct GuiEvent_XL { U8 Pad0[0xa8]; I32 Kind; };
XL_FIELD(GuiEvent_XL,Kind,0xa8);
}
namespace leaf {
void Reset_Story_Trigger_XL(void* self) {
 auto* event=static_cast<StoryEvent_XL*>(self);
 // The only call is the folded no-op 0x14001fa90, including its tail path.
 if(event->PrerequisiteCount>0) { event->Triggered=0; }
}
REIMPL_REPLACE(0x14045e480,leaf::Reset_Story_Trigger_XL);
void Restore_Story_Counts_XL(void* self) {
 Reset_Story_Trigger_XL(self);
 auto* event=static_cast<StoryEvent_XL*>(self);
 U32 i=0;
 if((event->SavedLast-event->SavedFirst)!=0) do {
  event->Counts[i]=event->SavedFirst[i]; ++i;
 } while(static_cast<Word>(i)<static_cast<Word>(event->SavedLast-event->SavedFirst));
}
REIMPL_REPLACE(0x14045e5c0,leaf::Restore_Story_Counts_XL);
void Bind_Targeting_Info_XL(void* self,void* object) {
 auto* behavior=static_cast<Behavior_XL*>(self);
 if(behavior->Object!=object)return;
 auto* info=behavior->Object->Info;
 if(!info)return;
 info->Behavior=self;
 info->Target=info->Lookup&&info->TargetId?Find_Listed_Entry_By_Id(info->Lookup,info->TargetId):nullptr;
 info->TargetId=0;
}
REIMPL_REPLACE(0x140566a30,leaf::Bind_Targeting_Info_XL);
void Set_Fleet_Slot_XL(void*,void* object,void* planet,I32 slot) {
 if(!object||!planet)return;
 auto* fleet=static_cast<FleetObject_XL*>(object);
 if(!fleet->Fleet||fleet->Fleet->Slot==slot)return;
 fleet->Fleet->Slot=slot;
 // signature from call site 0x140435640: rcx planet, edx category 3, r8 entry planet, r9d entry slot.
 using Query=void*(*)(void*,U32,void*,I32);
 void* behavior=(*reinterpret_cast<Query**>(planet))[2](planet,3,planet,slot);
 auto* owner=static_cast<PlayerFlag_XL*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),fleet->Owner));
 (void)behavior; (void)owner; // 0x140435664 calls only folded ret 0x14001fa90.
}
REIMPL_REPLACE(0x140435600,leaf::Set_Fleet_Slot_XL);
void Clear_Container_Owner_XL(void* self) {
 auto* owner=static_cast<ContainerOwner_XL*>(self);
 const unsigned clearOrder[]={0,2,4,1,3,5};
 for(unsigned i:clearOrder)owner->Arrays[i].Last=owner->Arrays[i].First;
 for(unsigned i=6;i!=0;--i)if(owner->Arrays[i-1].First)game_stl::Free_Storage(&owner->Arrays[i-1]);
 Tidy_Vector_Of_Strings_IY(&owner->Names);
 game_stl::Tidy(&owner->Name);
}
REIMPL_REPLACE(0x14060f160,leaf::Clear_Container_Owner_XL);
void Update_Infantry_Local_Offset_XL(void* self) {
 auto* object=reinterpret_cast<InfantryObject_XL*>(static_cast<Behavior_XL*>(self)->Object);
 auto* infantry=object->Infantry;
 if(!infantry||!object->Team)return;
 auto* team=object->Team;
 const float y=team->Y,x=team->X;
 float axes[2]; Degrees_To_Cos_Sin_LB_Entry(&team->Angle,axes);
 object=reinterpret_cast<InfantryObject_XL*>(static_cast<Behavior_XL*>(self)->Object);
 const float dy=object->Y-y,dx=object->X-x;
 infantry->Up=0.0f;
 infantry->Side=(-axes[1])*dx+dy*axes[0];
 infantry->Forward=dx*axes[0]+dy*axes[1];
}
REIMPL_REPLACE(0x14062c080,leaf::Update_Infantry_Local_Offset_XL);
Word Bind_Reveal_Radius_XL(void* self,void* object,Word,Word pass_r9) {
 auto* behavior=static_cast<Reveal_XL*>(self);
 auto index=Current_Pointer_Field_4C(::players::Primary_Field<void>());
 auto* settings=static_cast<RevealSettings_XL*>(Indexed_Element_Or_Null_Entry(*engine::modes::Manager_Field<void*,0x38>(),index));
 if(!settings){behavior->RadiusSquared=10.0f*10.0f;return 0;}
 const float radius=(settings->Far+settings->Near)/2.0f;
 behavior->RadiusSquared=radius*radius;
 auto* frame=*engine::modes::Manager_Field<FrameIndex_XL*,0x38>();
 // signature from call site 0x140537081/9c: rcx self, rdx object, r8d frame; r9 pass-through is volatile, hence zero.
 using Bind=Word(*)(void*,void*,U32,Word);
 (void)pass_r9;
 return reinterpret_cast<Bind>(behavior->Table[6])(self,object,frame?frame->Index:0,0);
}
REIMPL_REPLACE(0x140537010,leaf::Bind_Reveal_Radius_XL);
void Move_Fleet_From_GUI_XL(void* self,void* source,void* event) {
 auto* gui=static_cast<FleetGui_XL*>(self);
 const auto root=static_cast<I32>(leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(source),0));
 if(root<0||root>=gui->Count)return;
 void* destination=gui->Rows[root].Object;
 Word object=0; void* from=nullptr;
 const I32 kind=static_cast<GuiEvent_XL*>(event)->Kind;
 if(kind==0x74){object=reinterpret_cast<Word>(Link_Owner_Matching_Objects_TC(self,gui->Selected));from=gui->Selected;}
 else if(kind<=0x76){object=leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(event),0);from=gui->Selected;}
 else if(kind==0x1f2){
  const Word row=leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(event),0);
  const auto child=static_cast<I32>(leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(event),1));
  const auto signedRow=static_cast<std::intptr_t>(static_cast<I32>(row));
  from=gui->Rows[signedRow].Object;object=reinterpret_cast<Word>(gui->Rows[signedRow].Children[child]);
  // signature from call site 0x1403d1579: rcx row*49+child, rdx sign-extended row, r8 rows.
  if(gui->Callback&&gui->CallbackPending){gui->Callback(static_cast<Word>(signedRow*49+child),static_cast<Word>(signedRow),gui->Rows);gui->CallbackPending=0;}
 } else return;
 if(object)Queue_Fleet_Move_XA(self,reinterpret_cast<void*>(object),from,destination);
}
REIMPL_REPLACE(0x1403d1490,leaf::Move_Fleet_From_GUI_XL);
}

#include "game/leaf/leaf_cx/leaf_api_cx.hpp"
#include "game/leaf/leaf_qq/leaf_api_qq.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_os/leaf_api_os.hpp"
#include "game/leaf/leaf_ot/leaf_api_ot.hpp"
#include "game/leaf/leaf_uv/leaf_api_uv.hpp"
#include "game/leaf/leaf_vu/leaf_api_vu.hpp"
#include "game/leaf/leaf_wa/leaf_api_wa.hpp"
#include "game/leaf/leaf_wd/leaf_api_wd.hpp"
#include "game/leaf/leaf_sf/leaf_api_sf.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
namespace {
struct EvaluatorPlayer_XL { U8 Pad0[0x478]; U32 PerceptionId; };
XL_FIELD(EvaluatorPlayer_XL,PerceptionId,0x478);
struct EnumNames_XL { void** Table; U8 Pad8[0x80]; I32 HighestId; };
XL_FIELD(EnumNames_XL,Table,0); XL_FIELD(EnumNames_XL,HighestId,0x88);
struct DynamicPointers_XL { void* Table; void** Data; I32 Count; I32 Capacity; };
XL_FIELD(DynamicPointers_XL,Data,8); XL_FIELD(DynamicPointers_XL,Count,0x10);
struct GameManager_XL { U8 Pad0[0x18]; void* Objects; };
XL_FIELD(GameManager_XL,Objects,0x18);
// The two tactical perception contexts use the identical per-player registration loop.
void Register_Player_Evaluators_XL(void* self,bool land) {
 I32 count=static_cast<I32>((static_cast<std::intptr_t>(*::players::Primary_Field<Word, 0x8>()-*::players::Primary_Field<Word>()))>>3);
 for(I32 i=0;i<count;++i) {
  auto* player=static_cast<EvaluatorPlayer_XL*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),i));
  if(!player)continue;
  void* value=land?leaf::Create_Land_Player_Evaluator_For_Target_CX(player,self):leaf::Create_Space_Player_Evaluator_For_Target_CX(player,self);
  if(!value)continue;
  if(player->PerceptionId==0xffffffffu) {
   game_stl::String name;leaf::Format_Player_Name_UA(&name,player);
   I32 id=-1;auto* names=*reinterpret_cast<EnumNames_XL**>(&foundation::Startup_Enum_Slot(foundation::Startup_Enum::Perception_Token));
   // signature from call sites 0x1406b920f / 0x1406ba629: rcx enum table, rdx string, r8 out id; AL tested.
   using Find=bool(*)(void*,const game_stl::String*,I32*);
   if(!reinterpret_cast<Find>(names->Table[4])(names,&name,&id)) {
    names=*reinterpret_cast<EnumNames_XL**>(&foundation::Startup_Enum_Slot(foundation::Startup_Enum::Perception_Token));id=static_cast<I32>(static_cast<U32>(names->HighestId)+1);
    leaf::Register_Enum_Name_VU(names,id,&name);
   }
   player->PerceptionId=static_cast<U32>(id);game_stl::Tidy(&name);
  }
  leaf::Insert_Perception_Value_QQ(self,player->PerceptionId,value);
 }
}
}
namespace leaf {
void Initialize_Space_Perception_XL(void* self) {
 void* value=Create_Space_Game_Evaluator_OT();
 Insert_Perception_Value_QQ(self,*engine::ai::Perception_Token_Field<U32,0x140a43c70>(),value);
 Register_Player_Evaluators_XL(self,false);
 Populate_Ship_Evaluators_WD(self);Initialize_Region_Grid_UV(self);
}
REIMPL_REPLACE(0x1406ba570,leaf::Initialize_Space_Perception_XL);
void Initialize_Land_Perception_XL(void* self) {
 void* value=Create_Land_Game_Evaluator_OS();
 Insert_Perception_Value_QQ(self,*engine::ai::Perception_Token_Field<U32,0x140a43c70>(),value);
 Register_Player_Evaluators_XL(self,true);
 auto* manager=static_cast<GameManager_XL*>(Find_Global_Child_SF(static_cast<Behavior_XL*>(self)->Object));
 if(manager) {
  float point[3]={0,0,0};
  auto* objects=static_cast<DynamicPointers_XL*>(Filter_Objects_KX(manager->Objects,-1,-1,-1,point,0.0f,0x7fffffff,-1));
  if(objects) {
   const I32 count=objects->Count;
   for(I32 i=0;i<count;++i)if(objects->Data[i]) {
    // signature from call site 0x1406b9313: rcx self and rdx object; other volatile arguments are undefined.
    using Add=void(*)(void*,void*);
    (*reinterpret_cast<Add**>(self))[11](self,objects->Data[i]);
   }
  }
 }
 Rebuild_Region_Targets_WA(self);
}
REIMPL_REPLACE(0x1406b9140,leaf::Initialize_Land_Perception_XL);
float Find_Formation_Curvature_XL(void* self,void* input,void* target,const float* position,float distance,Word ignored,void* exclusions) {
 auto* objects=static_cast<game_stl::Vector<void*>*>(input);
 if((static_cast<Word>(reinterpret_cast<Word>(objects->Last)-reinterpret_cast<Word>(objects->First))&~Word{7})==0)return 0.0f;
 using First=void*(*)(void*,U32);
 void* first=reimpl::original<First>(0x14041b450)(objects->First[0],0);
 float total=0.0f;
 U32 i=0;
 if(objects->Last-objects->First)do {
  void* object=objects->First[i];
  if(object){void* entry=reimpl::original<First>(0x14041b450)(object,0);if(entry)total=total+(Radius_Plus_Angle_Term_KT_Entry(entry)*2.0f)*1.02f;}
  ++i;
 }while(static_cast<Word>(i)<static_cast<Word>(objects->Last-objects->First));
 total=total/std::fabs(distance);
 const auto count=static_cast<std::uint64_t>(objects->Last-objects->First);
 float divisor;
 if(static_cast<std::int64_t>(count)>=0)divisor=static_cast<float>(static_cast<std::int64_t>(count));
 else {divisor=static_cast<float>(static_cast<std::int64_t>((count>>1)|(count&1)));divisor=divisor+divisor;}
 const float step=total/divisor;
 const float firstAngle=Find_Clear_Arc_Angle_XB(self,first,target,position,distance,step,ignored,exclusions);
 const float positive=Find_Clear_Arc_Midpoint_XB(self,first,target,position,distance,step,total,ignored,exclusions);
 const float negative=Find_Clear_Arc_Midpoint_XB(self,first,target,position,distance,-step,total,ignored,exclusions);
 // Preserve the float bits stored in the otherwise unused sixth stack position.
 U32 stepBits;std::memcpy(&stepBits,&step,sizeof(stepBits));
 return Choose_Formation_Curvature_XA(self,input,target,position,distance,stepBits,firstAngle,positive,negative);
}
REIMPL_REPLACE(0x1405cfce0,leaf::Find_Formation_Curvature_XL);
}
#include "game/leaf/leaf_cu/leaf_api_cu.hpp"
#include "game/leaf/leaf_gz/leaf_api_gz.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_ca/leaf_api_ca.hpp"
namespace {
// Terrain shadow object, matching the vertex writes of Rebuild_Terrain_Shadow_XD.
struct Shadow_XL {
 U8 Pad0[0x20]; void* Source; U8 Pad28[0x88]; float Scale;
 U8 Padb4[0x64]; float Vertices[4][3]; I32 SourceId,Flags; U8 Pad150[4];
 I32 Values[6]; U8 Pad16c[0xc0]; float Center[3]; float Extent[3];
};
XL_FIELD(Shadow_XL,Source,0x20); XL_FIELD(Shadow_XL,Scale,0xb0); XL_FIELD(Shadow_XL,Vertices,0x118);
XL_FIELD(Shadow_XL,SourceId,0x148); XL_FIELD(Shadow_XL,Flags,0x14c); XL_FIELD(Shadow_XL,Values,0x154);
XL_FIELD(Shadow_XL,Center,0x22c); XL_FIELD(Shadow_XL,Extent,0x238);
struct ShadowSource_XL { U8 Pad0[0x2e0]; I32 Id; }; XL_FIELD(ShadowSource_XL,Id,0x2e0);
float Min_SS_XL(float a,float b){return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(a),_mm_set_ss(b)));}
struct PauseManager_XL { void** Table; U8 Pad8[0x10]; void* Objects; U8 Pad20[0x70]; void* Projection; };
XL_FIELD(PauseManager_XL,Table,0); XL_FIELD(PauseManager_XL,Objects,0x18); XL_FIELD(PauseManager_XL,Projection,0x90);
struct PauseOwner_XL { U8 Pad0[0x2c8]; U8 SavedProjection[0x48]; U8 ProjectionSaved,RenderSaved,EffectsSaved,InputSaved,CounterSaved,Unused315,SelectionSaved; };
XL_FIELD(PauseOwner_XL,SavedProjection,0x2c8); XL_FIELD(PauseOwner_XL,ProjectionSaved,0x310); XL_FIELD(PauseOwner_XL,RenderSaved,0x311); XL_FIELD(PauseOwner_XL,EffectsSaved,0x312); XL_FIELD(PauseOwner_XL,InputSaved,0x313); XL_FIELD(PauseOwner_XL,CounterSaved,0x314); XL_FIELD(PauseOwner_XL,SelectionSaved,0x316);
struct ObjectLink_XL { U8 Pad0[8]; ObjectLink_XL* Next; U8 Pad10[8]; void* Object; };
XL_FIELD(ObjectLink_XL,Next,8); XL_FIELD(ObjectLink_XL,Object,0x18);
struct ObjectList_XL { U8 Pad0[0x10]; ObjectLink_XL* Head; U8 Pad18[0x18]; I32 Count; U8 Pad34[4]; I32 State; U8 Pad3c[4]; ObjectLink_XL* Current; };
XL_FIELD(ObjectList_XL,Head,0x10); XL_FIELD(ObjectList_XL,Count,0x30); XL_FIELD(ObjectList_XL,State,0x38); XL_FIELD(ObjectList_XL,Current,0x40);
PauseManager_XL* Pause_Manager_XL(){return *engine::modes::Manager_Field<PauseManager_XL*,0x38>();}
void Notify_Paused_Objects_XL(bool restoring) {
 I32 player=leaf::Current_Pointer_Field_4C(::players::Primary_Field<void>());
 auto* list=reinterpret_cast<ObjectList_XL*>(leaf_c::Entry72_At(static_cast<leaf_c::Entry72Owner*>(Pause_Manager_XL()->Objects),player));
 if(!list)return;
 for(I32 i=0;i<list->Count;++i) {
  if(list->State==-1){list->State=0;list->Current=list->Current->Next;}
  else if(list->State!=0){list->Current=list->Head;list->State=0;}
  void* link=list->Current->Object;
  player=leaf::Current_Pointer_Field_4C(::players::Primary_Field<void>());
  void* object=link?static_cast<U8*>(link)-0x18:nullptr;
  if(restoring)leaf::Notify_Child_If_Flag_38_Via_1403c1f90_Entry(object,player);
  else leaf::Notify_Child_If_Flag_38_Entry(object,player);
 }
}
// Modal transition state, fields from 0x14044b550; original name unknown.
struct Modal_XL { U8 Enabled; U8 Pad1[0x13]; float Duration,Remaining,Elapsed; U8 Active,Started,RectanglesReady; U8 Pad23[5]; void* Lists; void* Suspend; U8 Pad38[8]; void* First; void* Second; U8 Pad50[8]; U8 InputSaved,CounterSaved,FlagASaved,FlagBSaved; };
XL_FIELD(Modal_XL,Enabled,0); XL_FIELD(Modal_XL,Duration,0x14); XL_FIELD(Modal_XL,Remaining,0x18); XL_FIELD(Modal_XL,Elapsed,0x1c); XL_FIELD(Modal_XL,Active,0x20); XL_FIELD(Modal_XL,Started,0x21); XL_FIELD(Modal_XL,RectanglesReady,0x22); XL_FIELD(Modal_XL,Lists,0x28); XL_FIELD(Modal_XL,Suspend,0x30); XL_FIELD(Modal_XL,First,0x40); XL_FIELD(Modal_XL,Second,0x48); XL_FIELD(Modal_XL,InputSaved,0x58); XL_FIELD(Modal_XL,CounterSaved,0x59); XL_FIELD(Modal_XL,FlagASaved,0x5a); XL_FIELD(Modal_XL,FlagBSaved,0x5b);
}
namespace leaf {
void Set_Terrain_Shadow_XL(void* self,void* source,const float* position,float angle,const float* size,float scale,I32 a,I32 b,I32 c,I32 d) {
 using ThreadId=U32(*)();
 if((*reimpl::at<ThreadId>(reimpl::Import::KERNEL32_GetCurrentThreadId))()==*engine::threading::Main_Id_Field<U32>()&&*engine::graphics::Render_Pass_Active_Field<U8>())return;
 auto* shadow=static_cast<Shadow_XL*>(self);
 shadow->Values[0]=a;shadow->Values[1]=b;shadow->Values[2]=c;shadow->Values[4]=0;shadow->Values[5]=0;
 shadow->Scale=scale;shadow->Source=source;shadow->SourceId=static_cast<ShadowSource_XL*>(source)->Id;shadow->Values[3]=d;shadow->Flags=0;
 float localSize[2]={size[0],size[1]};float localPosition[3]={position[0],position[1],position[2]};
 Rebuild_Terrain_Shadow_XD(self,localPosition,angle,localSize);
 for(unsigned axis=0;axis<3;++axis) {
  const float base=shadow->Vertices[0][axis];
  float minimum=Min_SS_XL(shadow->Vertices[1][axis],base);
  minimum=Min_SS_XL(minimum,shadow->Vertices[2][axis]);minimum=Min_SS_XL(minimum,shadow->Vertices[3][axis]);
  minimum=Min_SS_XL(minimum,shadow->Vertices[1][axis]);minimum=Min_SS_XL(minimum,shadow->Vertices[2][axis]);minimum=Min_SS_XL(minimum,shadow->Vertices[3][axis]);
  shadow->Center[axis]=(minimum+base)*0.5f;
  shadow->Extent[axis]=std::fabs(base-minimum)*0.5f;
 }
}
REIMPL_REPLACE(0x14014f130,leaf::Set_Terrain_Shadow_XL);
void Set_Tactical_Modal_Pause_XL(void* self,U8 restoring) {
 if(!Pause_Manager_XL())return;
 auto* owner=static_cast<PauseOwner_XL*>(self);
 const U8 flag=*engine::modes::Manager_Field<U8,0xb0>();
 using Set=void(*)(U8);using Get=U8(*)();using Singleton=void*(*)();using Copy=void*(*)(void*,const void*);
 if(restoring) {
  if(owner->RenderSaved){owner->RenderSaved=0;engine::graphics::Set_Fog_Of_War_Rendering(flag==0);}
  if(owner->EffectsSaved){owner->EffectsSaved=0;engine::graphics::Set_Occlusion_Enabled(flag==0);}
  if(owner->InputSaved){owner->InputSaved=0;*engine::ui::Command_Bar_Field<U8,0x269b>()=0;*engine::ui::Command_Bar_Field<U8,0x2699>()=flag!=0;}
  if(owner->SelectionSaved){owner->SelectionSaved=0;*engine::ui::Command_Bar_Field<U8,0xe03>()=1;}
  if(owner->CounterSaved){owner->CounterSaved=0;auto& counter=*engine::ui::Input_Disable_Count_Field<I32>();counter=static_cast<I32>(static_cast<U32>(counter)+(flag?1:0xffffffffu));if(!flag&&counter<0)counter=0;}
  if(*static_cast<U8*>(engine::input::Get_Cursor_Manager()))Request_Cursor_Visibility_OS(engine::input::Get_Cursor_Manager(),flag==0);
  auto* manager=Pause_Manager_XL();
  if(manager&&manager->Projection&&owner->ProjectionSaved){leaf::Copy_Camera_Record_FB(manager->Projection,owner->SavedProjection);owner->ProjectionSaved=0;}
  *engine::simulation::Synchronizer_Field<U8,0x37>()=0;Notify_Paused_Objects_XL(true);
 }else {
  auto* manager=Pause_Manager_XL();
  if(manager&&manager->Projection){
   if(!owner->ProjectionSaved){leaf::Copy_Camera_Record_FB(owner->SavedProjection,manager->Projection);owner->ProjectionSaved=1;}
   float a,b,c,d;U32 e,f;Query_Projection_Extents_CU(manager->Projection,&a,&b,&c,&d,&e,&f);
   Set_Interval_Ratio_And_Refresh(manager->Projection,a,b,c,d,1.0f,10000.0f);
  }
  if(!*engine::ui::Command_Bar_Field<U8,0x2699>()){*engine::ui::Command_Bar_Field<U8,0x269b>()=2;*engine::ui::Command_Bar_Field<U8,0x2699>()=1;owner->InputSaved=1;}
  if(*engine::ui::Command_Bar_Field<U8,0xe03>()){owner->SelectionSaved=1;*engine::ui::Command_Bar_Field<U8,0xe03>()=0;}
  if(!owner->CounterSaved){owner->CounterSaved=1;++*engine::ui::Input_Disable_Count_Field<U32>();}
  if(engine::graphics::Fog_Of_War_Rendering()){owner->RenderSaved=1;engine::graphics::Set_Fog_Of_War_Rendering(0);}
  if(engine::graphics::Occlusion_Enabled()){owner->EffectsSaved=1;engine::graphics::Set_Occlusion_Enabled(0);}
  // signature from call site 0x14049b4be: rcx manager; AL tested. No other register is defined.
  manager=Pause_Manager_XL();using IsPaused=bool(*)(void*);
  if(!reinterpret_cast<IsPaused>(manager->Table[9])(manager)&&!*engine::modes::Manager_Field<U8,0x1e4>())Request_Cursor_Visibility_OS(engine::input::Get_Cursor_Manager(),0);
  *engine::simulation::Synchronizer_Field<U8,0x37>()=1;
  // signature from call sites 0x14049b4ed/506: rcx manager, EAX mode.
  using Mode=I32(*)(void*);manager=Pause_Manager_XL();
  if(reinterpret_cast<Mode>(manager->Table[28])(manager)==2){manager=Pause_Manager_XL();if(reinterpret_cast<Mode>(manager->Table[28])(manager)==1)Notify_Paused_Objects_XL(false);}
 }
}
REIMPL_REPLACE(0x14049b1a0,leaf::Set_Tactical_Modal_Pause_XL);
void Start_Modal_Transition_XL(void* self,float duration) {
 auto* modal=static_cast<Modal_XL*>(self);if(!modal->Enabled)return;
 if(!modal->Started&&!modal->Active){
  Restart_Modal_Rectangles_PA(self);
  Set_Modal_Suspension_CA(self,true);
 }else {
  if(modal->Active)return;
  // signature from call site 0x14044b6b3: rcx first rectangle, xmm0 is divided as float.
  using Height=float(*)(void*);duration=duration*((*reinterpret_cast<Height**>(modal->First))[17](modal->First)/ engine::config::Current_Modal_Configuration().Letterbox_Height);
 }
 modal->Duration=duration;modal->Remaining=duration;modal->Started=1;modal->Active=1;
}
REIMPL_REPLACE(0x14044b550,leaf::Start_Modal_Transition_XL);
}
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_bd/leaf_api_bd.hpp"
#include "game/leaf/leaf_ny/leaf_api_ny.hpp"
#include "game/leaf/leaf_sl/leaf_api_sl.hpp"
#include "game/leaf/leaf_tt/leaf_api_tt.hpp"
#include "game/leaf/leaf_uz/leaf_api_uz.hpp"
#include "game/leaf/leaf_vg/leaf_api_vg.hpp"
#include "game/leaf/leaf_xe/leaf_api_xe.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include "game/gameobject/go_d/go_d.hpp"
#include "game/io/dynamic_vector.hpp"
namespace {
// Command event record: discriminant, MSVC string and integer payload.
struct Command_XL { I32 Kind; U8 Pad4[4]; game_stl::String Name; U8 Pad28[4]; I32 Value; };
XL_FIELD(Command_XL,Kind,0); XL_FIELD(Command_XL,Name,8); XL_FIELD(Command_XL,Value,0x2c);
void Construct_Constant_String_XL(game_stl::String& text,Word address,std::uint64_t size,std::uint64_t capacity) {
 text.Size=size;text.Capacity=capacity;
 if(capacity>=16){text.Pointer=static_cast<char*>(game_stl::Game_New(capacity+1));std::memcpy(text.Pointer,reimpl::at<char>(address),static_cast<std::size_t>(size));text.Pointer[size]=0;}
 else {std::memcpy(text.Buffer,reimpl::at<char>(address),static_cast<std::size_t>(size));text.Buffer[size]=0;}
}
const std::string* Native_String_XL(const game_stl::String& value){return reinterpret_cast<const std::string*>(&value);}
struct SelectionObject_XL { U8 Pad0[0x50]; I32 Id; U8 Pad54[0x25c]; SelectionObject_XL* Parent; U8 Pad2b8[0x7b]; U8 Selectable; U8 Pad334[0x14]; U8 ParentSelectable; U8 Pad349[0x3e]; U8 Flag387; U8 Pad388[6]; U8 Flag38e; U8 Pad38f[2]; U8 Flag391,Flag392; };
XL_FIELD(SelectionObject_XL,Id,0x50); XL_FIELD(SelectionObject_XL,Parent,0x2b0); XL_FIELD(SelectionObject_XL,Selectable,0x333); XL_FIELD(SelectionObject_XL,ParentSelectable,0x348); XL_FIELD(SelectionObject_XL,Flag387,0x387); XL_FIELD(SelectionObject_XL,Flag38e,0x38e); XL_FIELD(SelectionObject_XL,Flag391,0x391); XL_FIELD(SelectionObject_XL,Flag392,0x392);
struct SelectionOwner_XL { U8 Pad0[0x40]; DynamicVectorClass<void*> Selected; };
XL_FIELD(SelectionOwner_XL,Selected,0x40);
struct SelectionManager_XL { U8 Pad0[0x18]; void* Objects; U8 Pad20[0x10]; void* Session; };
XL_FIELD(SelectionManager_XL,Objects,0x18); XL_FIELD(SelectionManager_XL,Session,0x30);
}
namespace leaf {
void Show_Planet_Information_XL(void* object) {
 if(engine::ui::Planet_Information().Active==1)return;
 game_stl::String name;Construct_Constant_String_XL(name,0x1408164b8,15,15);
 engine::ui::Planet_Information().Dialog=Create_Named_Dialog_UZ(engine::ui::Primary_GUI_Field<void,0>(),&name,reimpl::at<void>(0x1400d3e00),9,1,1.0f,1);
 game_stl::Tidy(&name);
 Construct_Constant_String_XL(name,0x1407ffb28,23,31);
 Set_Gadget_Visible_NY(engine::ui::Primary_GUI_Field<void,0>(),engine::ui::Planet_Information().Dialog,Native_String_XL(name),0);
 game_stl::Tidy(&name);Populate_Planet_Information_XE(object);engine::ui::Planet_Information().Active=1;
}
REIMPL_REPLACE(0x1400d3c20,leaf::Show_Planet_Information_XL);
void Handle_Auto_Resolve_Command_XL(void* event) {
 auto* command=static_cast<Command_XL*>(event);
 switch(command->Kind){
 case 12:
  if(leaf_h::Span_Sum_Within_Global_Limit(reimpl::at<leaf_h::IntSpan>(0x140a61c20)))Refresh_Auto_Resolve_Forces_TT();
  return;
 case 7:
  if(command->Name.Size==21&&std::memcmp(command->Name.c_str(),"IDC_WITHDRAW_TO_COMBO",21)==0)*reimpl::at<I32>(0x140a61c14)=command->Value;
  return;
 case 3:{
  if(command->Name.Size!=25||std::memcmp(command->Name.c_str(),"IDC_ADVANCED_RESOLVE_INFO",25))return;
  game_stl::String name;Construct_Constant_String_XL(name,0x140804708,25,31);
  using Query=U8(*)(void*,I32,const std::string*);
  const bool checked=!engine::ui::Named_Checkbox_State(engine::ui::Primary_GUI_Field<void,0>(),engine::ui::Land_Auto_Resolve().Dialog,Native_String_XL(name));
  game_stl::Tidy(&name);
  if(checked==(*reimpl::at<U8>(0x140a10fe8+4)!=0))return;
  *reimpl::at<U8>(0x140a10fec)=checked;
  Disable_Entry_By_Id_BP(engine::ui::Primary_GUI_Field<void,0>(),engine::ui::Land_Auto_Resolve().Dialog,1);engine::ui::Land_Auto_Resolve().Dialog=-1;
  Show_Auto_Resolve_Dialog_VG(1);
  Construct_Constant_String_XL(name,0x140804708,25,31);
  Dispatch_Gadget_Flag22_BS(engine::ui::Primary_GUI_Field<void,0>(),engine::ui::Land_Auto_Resolve().Dialog,Native_String_XL(name),!*reimpl::at<U8>(0x140a10fec));
  game_stl::Tidy(&name);return;
 }
 case 1:
  if(command->Name.Size==19&&!std::memcmp(command->Name.c_str(),"IDC_WITHDRAW_BUTTON",19)){
   void* entry=game_stl::Game_New(0x48);
   if(entry)entry=reimpl::original<void*(*)(void*)>(0x1404aded0)(entry);
   Add_Outgoing_Event_SL(events::Outgoing_Field<void>(),entry);
  }
  return;
 default:return;
 }
}
REIMPL_REPLACE(0x140083df0,leaf::Handle_Auto_Resolve_Command_XL);
bool Select_All_Eligible_Objects_XL(void* self) {
 auto* owner=static_cast<SelectionOwner_XL*>(self);owner->Selected.ActiveCount=0;
 float origin[3]={0,0,0};
 I32 player=Current_Pointer_Field_4C(::players::Primary_Field<void>());
 auto* manager=*engine::modes::Manager_Field<SelectionManager_XL*,0x38>();
 auto* objects=static_cast<DynamicPointers_XL*>(Filter_Objects_KX(manager->Objects,2,player,-1,origin,0.0f,0x7fffffff,-1));
 if(!objects)return false;
 manager=*engine::modes::Manager_Field<SelectionManager_XL*,0x38>();if(!manager)return false;
 void* session=manager->Session;
 for(I32 i=0;i<objects->Count;++i){
  auto* object=static_cast<SelectionObject_XL*>(objects->Data[i]);if(!object)continue;
  I32 id=object->Id;
  if(session&&collision::Session_Contains_Object_Id(session,id))continue;
  if(object->Flag391!=0xff||object->Flag38e!=0xff||object->Flag392!=0xff||object->Flag387!=0xff||object->Parent)continue;
  if(!gameobject::Is_Selection_Flag_Set(reinterpret_cast<GameObjectClass*>(object))||object->Selectable==0xff)continue;
  if(object->Parent&&object->Parent->ParentSelectable!=0xff){object=object->Parent;id=object->Id;}
  if(session&&collision::Session_Contains_Object_Id(session,id))continue;
  const I32 capacity=owner->Selected.VectorMax;
  if(owner->Selected.ActiveCount>=capacity){I32 grow=capacity/10;if(grow<10)grow=10;Resize_Pointer_Vector_BV(&owner->Selected,static_cast<U32>(capacity)+static_cast<U32>(grow),0,1);}
  owner->Selected.Vector[owner->Selected.ActiveCount]=object;++owner->Selected.ActiveCount;
 }
 if(owner->Selected.ActiveCount<=0)return false;
 void* entry=game_stl::Game_New(0x48);if(entry)entry=Construct_Select_All_Event(entry);
 Add_Outgoing_Event_SL(events::Outgoing_Field<void>(),entry);
 reimpl::original<void(*)(void*)>(0x140044280)(self);return true;
}
REIMPL_REPLACE(0x14003aad0,leaf::Select_All_Eligible_Objects_XL);
}
#include "game/leaf/leaf_bu/leaf_api_bu.hpp"
#include "game/leaf/leaf_cj/leaf_api_cj.hpp"
#include "game/leaf/leaf_iv/leaf_api_iv.hpp"
#include "game/leaf/leaf_jl/leaf_api_jl.hpp"
#include "game/leaf/leaf_kl/leaf_api_kl.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_ku/leaf_api_ku.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
#include "game/leaf/leaf_sd/leaf_api_sd.hpp"
#include "game/leaf/leaf_vr/leaf_api_vr.hpp"
#include "game/leaf/leaf_wv/leaf_api_wv.hpp"
#include "game/datapack/dp_f/locomotor_data_pack.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
namespace {
struct MovementType_XL { U8 Pad0[0xa4]; U8 IgnoreTarget; U8 Pada5[0x437]; float Height; U8 Pad4e0[0x11a8]; U32 Terrain; U8 Pad168c[0x10]; I32 Category; };
XL_FIELD(MovementType_XL,IgnoreTarget,0xa4); XL_FIELD(MovementType_XL,Height,0x4dc); XL_FIELD(MovementType_XL,Terrain,0x1688); XL_FIELD(MovementType_XL,Category,0x169c);
struct MovementInfo_XL { U8 Pad0[0x114]; float DistanceOffset; U8 Pad118[0xd8]; void* Controller; };
XL_FIELD(MovementInfo_XL,DistanceOffset,0x114); XL_FIELD(MovementInfo_XL,Controller,0x1f0);
struct MovementObject_XL { void** Table; U8 Pad8[0x50]; I32 Owner; U8 Pad5c[0x1c]; float Position[3]; U8 Pad84[0x24]; MovementInfo_XL* Motion; U8 Padb0[0x1e8]; MovementType_XL* Type; U8 Pad2a0[0xa6]; U8 Special; U8 Pad347; U8 Team; };
XL_FIELD(MovementObject_XL,Table,0); XL_FIELD(MovementObject_XL,Owner,0x58); XL_FIELD(MovementObject_XL,Position,0x78); XL_FIELD(MovementObject_XL,Motion,0xa8); XL_FIELD(MovementObject_XL,Type,0x298); XL_FIELD(MovementObject_XL,Special,0x346); XL_FIELD(MovementObject_XL,Team,0x348);
struct Forecast_XL { float Position[3]; U8 Padc[0x18]; U32 Kind; MovementObject_XL* Target; void* Context; U8 Pad38[0x30]; };
static_assert(sizeof(Forecast_XL)==0x68); XL_FIELD(Forecast_XL,Position,0); XL_FIELD(Forecast_XL,Kind,0x24); XL_FIELD(Forecast_XL,Target,0x28); XL_FIELD(Forecast_XL,Context,0x30);
struct PathController_XL { MovementObject_XL** First; MovementObject_XL** Last; MovementObject_XL** CheckFirst; MovementObject_XL** CheckLast; U8 Pad20[0x38]; LocomotorSubObject Path; U8 Pada0[0x30]; U32* KeyFirst; U32* KeyLast; U8 Pade0[8]; Forecast_XL* ForecastFirst; Forecast_XL* ForecastLast; Forecast_XL* CheckForecastFirst; Forecast_XL* CheckForecastLast; U8 Pad108[0x110]; I32 Mode; };
XL_FIELD(PathController_XL,First,0); XL_FIELD(PathController_XL,Last,8); XL_FIELD(PathController_XL,CheckFirst,0x10); XL_FIELD(PathController_XL,CheckLast,0x18); XL_FIELD(PathController_XL,Path,0x58); XL_FIELD(PathController_XL,KeyFirst,0xd0); XL_FIELD(PathController_XL,KeyLast,0xd8); XL_FIELD(PathController_XL,ForecastFirst,0xe8); XL_FIELD(PathController_XL,ForecastLast,0xf0); XL_FIELD(PathController_XL,CheckForecastFirst,0xf8); XL_FIELD(PathController_XL,CheckForecastLast,0x100); XL_FIELD(PathController_XL,Mode,0x218);
struct TerrainManager_XL { U8 Pad0[0x338]; void* Terrain; };XL_FIELD(TerrainManager_XL,Terrain,0x338);
I32 Movement_Mode_XL() {
 auto* manager=Pause_Manager_XL();
 // signature from call sites 0x14040e804, 0x140411052/1cd: rcx manager, EAX mode.
 using Mode=I32(*)(void*);return reinterpret_cast<Mode>(manager->Table[28])(manager);
}
void* Query_Movement_Behavior_XL(MovementObject_XL* object,U32 kind) {
 // signature from call sites 0x14040ea09 / 0x1404111f0: rcx object, edx category; r8/r9 volatile after earlier calls.
 using Query=void*(*)(void*,U32);return reinterpret_cast<Query>(object->Table[2])(object,kind);
}
float Max_SS_XL(float a,float b){return _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(a),_mm_set_ss(b)));}
}
namespace leaf {
U8 Check_Formation_Path_XL(void* self) {
 auto* path=static_cast<PathController_XL*>(self);auto* manager=Pause_Manager_XL();
 // signature from call site 0x14040e7be: rcx manager; rax is the spatial index.
 using Spatial=void*(*)(void*);void* spatial=reinterpret_cast<Spatial>(manager->Table[71])(manager);
 if(!spatial)return 1;
 game_stl::Vector<U32> ids{nullptr,nullptr,nullptr};
 auto* terrainManager=Movement_Mode_XL()==1?reinterpret_cast<TerrainManager_XL*>(Pause_Manager_XL()):nullptr;
 const auto count=path->CheckForecastLast-path->CheckForecastFirst;
 Forecast_XL* forecast=count?path->CheckForecastFirst+count-1:static_cast<Forecast_XL*>(foundation::Movement_Command_Fallback());
 U8 valid=0;
 if(forecast->Target){
  valid=1;
  U32 index=0;
  if(static_cast<U32>(path->CheckLast-path->CheckFirst))do {
   if(static_cast<Word>(index)<static_cast<Word>(path->CheckLast-path->CheckFirst)){
    auto* object=path->CheckFirst[index];
    if(object){
     if(terrainManager){
      float position[3]={object->Position[0],object->Position[1],object->Position[2]};
      position[2]=Terrain_Bilinear_Height_CE(terrainManager->Terrain,position[0],position[1]);
      const U32 terrain=object->Type->Terrain;
      void* terrainTypes=foundation::Get_Movement_Class_Manager();
      if(Find_I32_Value_By_Key_JL(terrainTypes,terrain)&0x20){float height=Query_Terrain_Height_KU(terrainManager->Terrain,position);if(!(position[2]>height))position[2]=height;}
      position[2]=position[2]+object->Type->Height;
      float target[3];Clamp_Forecast_Target_XB(forecast,target,object);target[2]=target[2]+forecast->Target->Type->Height;
      float margin=Length_From_Two_Outputs_LB_Entry(reinterpret_cast<std::uint64_t>(object->Type));
      void* player=collision::Find_Owner_By_Index(::players::Primary_Field<void>(),object->Owner);
      if(Crosses_Object_Radius_WV(terrainManager,object,forecast->Target,position,target,player,0,margin)){valid=0;break;}
     }
     if(object->Type->Category==5){
      void* behavior=Query_Movement_Behavior_XL(object,1);
      // signature from call site 0x14040ea1b: rcx behavior; rdx is vtable scratch; AL tested.
      using IsActive=bool(*)(void*);
      if(behavior&&(*reinterpret_cast<IsActive**>(behavior))[70](behavior)){
       U8 bounds[0x38];Construct_Rotated_Bounds_KR(object,bounds);
       if(ids.Last-ids.First)ids.Last=ids.First;
       Find_Type16_Spatial_Ids_VR(spatial,bounds,&ids);
       bool blocked=false;
       for(U32 i=0;static_cast<Word>(i)<static_cast<Word>(ids.Last-ids.First);++i){
        auto* other=static_cast<MovementObject_XL*>(collision::Find_Object_By_Id(Pause_Manager_XL()->Objects,ids.First[i]));
        if(other&&other!=object&&(!other->Motion||other->Motion->Controller!=self)&&other->Type->Category==5){blocked=true;break;}
       }
       if(blocked){valid=0;break;}
      }
     }
    }
   }
   ++index;
  }while(index<static_cast<U32>(path->CheckLast-path->CheckFirst));
 }
 if(ids.First)game_stl::Free_Storage(&ids);return valid;
}
REIMPL_REPLACE(0x14040e7a0,leaf::Check_Formation_Path_XL);
bool Trim_Path_Before_Obstacles_XL(void* self) {
 // Original function-local b2f158: private writable 0.5f*20.0f step.
 static constinit float trim_step=0.5f*20.0f;
 auto* path=static_cast<PathController_XL*>(self);
 const auto forecastCount=path->ForecastLast-path->ForecastFirst;
 if(static_cast<I32>(forecastCount)==0)return false;
 const U32 count=static_cast<U32>(path->Last-path->First);if(count==0)return false;
 auto* forecast=forecastCount?path->ForecastFirst+forecastCount-1:static_cast<Forecast_XL*>(foundation::Last_Formation_Order_Fallback());
 if(forecast->Kind!=3||forecast->Position[0]!=0.0f||forecast->Position[1]!=0.0f||forecast->Position[2]!=0.0f)return false;
 auto* first=path->First[0];if(!first)return false;
 if(Check_Mode_Grid_Points_PC(Pause_Manager_XL(),first->Owner,forecast->Target,1))return false;
 using Predicate=bool(*)(void*);
 if(leaf::Timeout_Check_Field_2BC_Entry(forecast->Target)&&!first->Type->IgnoreTarget)return false;
 const I32 mode=Movement_Mode_XL();if(path->Mode==2||!forecast->Target)return false;
 float destination[3];Clamp_Forecast_Target_XB(forecast,destination,first);
 const float length=Compute_Path_Length_BU(&path->Path);
 float distance=Compute_Path_Length_BU(&path->Path),previous=distance;
 const bool special=Has_Mask_Bits_SD(forecast,2);if(special&&mode==2)return false;
 float radius=*engine::config::Game_Constants_Field<float,0x11ec4>();
 if(special&&forecast->Target->Special!=0xff){radius=radius+GameObject_Get_Bounds_Radius_OV(forecast->Target);previous=Max_SS_XL(distance-radius,0.0f);}
 const float radiusSquared=radius*radius;
 const bool checkTerrain=mode==1&&path->Mode==1;
 const auto keyCount=path->KeyLast-path->KeyFirst;
 for(;;){
  float position[3]={},direction[3]={};
  if(!path->Path.Sample_Position_And_Direction(distance,position,direction))return false;
  for(U32 i=0;i<count;++i){
   if(static_cast<Word>(i)>=static_cast<Word>(path->Last-path->First))continue;
   auto* object=path->First[i];if(!object)continue;
   const I32 currentMode=Pause_Manager_XL()?Movement_Mode_XL():*engine::modes::Manager_Field<I32,0x1c>();
   if(currentMode==2&&object->Team!=0xff)return false;
   void* behavior=Query_Movement_Behavior_XL(object,9);
   if(!behavior||!object->Motion||static_cast<I32>(keyCount)==0)continue;
   const float offset=Max_SS_XL(0.0f,object->Motion->DistanceOffset+distance);
   const auto converted=static_cast<U32>(_mm_cvttss_si64(_mm_set_ss(offset/ engine::pathfinding::Path_Sample_Interval())));
   U32 index=static_cast<U32>(keyCount)-1;if(converted<=index)index=converted;
   const U32 key=static_cast<Word>(index)<static_cast<Word>(path->KeyLast-path->KeyFirst)?path->KeyFirst[index]:0;
   float record[3];Record12_Copy_At_Index_Or_Zero(object->Motion,record,key);
   float localPosition[3]={},localDirection[3]={};
   const float sample=Max_SS_XL(0.0f,record[0]+distance);
   if(sample>length)continue;
   bool failed=!path->Path.Sample_Position_And_Direction(sample,localPosition,localDirection);
   float target[3];
   if(!failed){
    target[0]=localPosition[0]+record[1]*(-localDirection[1]);
    target[1]=localPosition[1]+record[1]*localDirection[0];
    target[2]=localPosition[2]+record[1]*0.0f;
    if(-record[0]>distance){const float behind=record[0]+distance;target[1]=behind*localDirection[1]+target[1];target[2]=behind*0.0f+target[2];target[0]=target[0]+behind*localDirection[0];}
    if(special){const float dy=target[1]-forecast->Target->Position[1],dx=target[0]-forecast->Target->Position[0];failed=!(dy*dy+dx*dx<=radiusSquared);}
    else{
     // signatures from 0x1404113da/40f: rcx locomotor, rdx point, r8 target, r9 context, with a triple out pointer at stack +0x20 for slot 43.
     using Block=bool(*)(void*,const float*,void*,void*);
     failed=(*reinterpret_cast<Block**>(behavior))[46](behavior,target,forecast->Target,forecast->Context);
     if(!failed){float out[3]={};using Reach=bool(*)(void*,const float*,void*,void*,float*);failed=!(*reinterpret_cast<Reach**>(behavior))[43](behavior,target,forecast->Target,forecast->Context,out);}
    }
    if(!failed&&checkTerrain)failed=!Can_Reach_Terrain_Position_XA(self,object,target,destination);
   }
   if(failed){Trim_Path_To_Distance_CJ(&path->Path,previous);const auto indexValue=_mm_cvttss_si64(_mm_set_ss(previous/ engine::pathfinding::Path_Sample_Interval()));Truncate_Path_Arrays_KL(self,static_cast<U32>(indexValue));return true;}
  }
  if(distance==0.0f){Trim_Path_To_Distance_CJ(&path->Path,0.0f);Truncate_Path_Arrays_KL(self,0);return true;}
  previous=distance;distance=Max_SS_XL(0.0f,distance-trim_step);
 }
}
REIMPL_REPLACE(0x140410e90,leaf::Trim_Path_Before_Obstacles_XL);
}
#include "game/gameobject/go_a/go_a.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_nl/leaf_api_nl.hpp"
#include "game/leaf/leaf_qp/leaf_api_qp.hpp"
#include "game/leaf/leaf_um/leaf_api_um.hpp"
#include "game/leaf/leaf_vs/leaf_api_vs.hpp"
#include "game/leaf/leaf_wg/leaf_api_wg.hpp"
#include "game/statics/singletons.hpp"
#include "game/core/debug.hpp"
namespace {
struct AttachmentObject_XL;
struct AttachmentFleet_XL { U8 Pad0[8]; DynamicVectorClass<AttachmentObject_XL*> Members; U8 Pad20[0x20]; void* Planet; I32 Slot; I32 Index; };
XL_FIELD(AttachmentFleet_XL,Members,8); XL_FIELD(AttachmentFleet_XL,Planet,0x40); XL_FIELD(AttachmentFleet_XL,Slot,0x48); XL_FIELD(AttachmentFleet_XL,Index,0x4c);
struct PlanetInfo_XL { U8 Pad0[0xc0]; DynamicVectorClass<AttachmentObject_XL*> Fleets; U8 Padd8[0x64]; I32 FleetOwner; U8 Pad140[8]; I32 FleetCount; };
XL_FIELD(PlanetInfo_XL,Fleets,0xc0); XL_FIELD(PlanetInfo_XL,FleetOwner,0x13c); XL_FIELD(PlanetInfo_XL,FleetCount,0x148);
struct AttachmentMotion_XL { U8 Pad0[8]; float Position[3]; U32 Zero14,Zero18,Zero1c; U8 Pad20[0x18]; float Facing[3]; U8 Pad44[0x10]; U32 Zero54; };
XL_FIELD(AttachmentMotion_XL,Position,8); XL_FIELD(AttachmentMotion_XL,Zero14,0x14); XL_FIELD(AttachmentMotion_XL,Zero18,0x18); XL_FIELD(AttachmentMotion_XL,Zero1c,0x1c); XL_FIELD(AttachmentMotion_XL,Facing,0x38); XL_FIELD(AttachmentMotion_XL,Zero54,0x54);
struct AttachmentObject_XL { void** Table; U8 Pad8[0x30]; U8 Signals[0x20]; I32 Owner; U8 Pad5c[0x1c]; float Position[3]; U8 Pad84[0x24]; AttachmentMotion_XL* Motion; U8 Padb0[8]; PlanetInfo_XL* Planet; AttachmentFleet_XL* Fleet; U8 Padc8[0x26d]; U8 PlanetBehavior,FleetBehavior; U8 Pad337[0x69]; U8 Flags; };
XL_FIELD(AttachmentObject_XL,Table,0); XL_FIELD(AttachmentObject_XL,Signals,0x38); XL_FIELD(AttachmentObject_XL,Owner,0x58); XL_FIELD(AttachmentObject_XL,Position,0x78); XL_FIELD(AttachmentObject_XL,Motion,0xa8); XL_FIELD(AttachmentObject_XL,Planet,0xb8); XL_FIELD(AttachmentObject_XL,Fleet,0xc0); XL_FIELD(AttachmentObject_XL,PlanetBehavior,0x335); XL_FIELD(AttachmentObject_XL,FleetBehavior,0x336); XL_FIELD(AttachmentObject_XL,Flags,0x3a0);
struct AttachmentContext_XL { U8 Pad0[0x18]; U8 Listener[8]; };XL_FIELD(AttachmentContext_XL,Listener,0x18);
struct AttachmentBehavior_XL { U8 Pad0[0x18]; U8 Listener[8]; };XL_FIELD(AttachmentBehavior_XL,Listener,0x18);
struct OwnerName_XL { U8 Pad0[0x68]; game_stl::String* Name; };XL_FIELD(OwnerName_XL,Name,0x68);
void* Query_Attachment_XL(AttachmentObject_XL* object,U32 category,void* pass_r8=nullptr,I32 pass_r9=0) {
 // signature from call site 0x140433944: rcx planet, edx 3, r8 entry planet, r9d entry slot.
 // At a05/a85/ab6/d2b the extra positions are scratch or volatile, so pass zero.
 using Query=void*(*)(void*,U32,void*,I32);return reinterpret_cast<Query>(object->Table[2])(object,category,pass_r8,pass_r9);
}
void Update_Attached_Slot_XL(AttachmentObject_XL* object,AttachmentObject_XL* planet,I32 slot) {
 if(!object->Fleet||object->Fleet->Slot==slot)return;
 object->Fleet->Slot=slot;void* queried=Query_Attachment_XL(planet,3);
 auto* owner=static_cast<PlayerFlag_XL*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),object->Owner));
 (void)queried;(void)owner; // The conditional notification 0x14001fa90 is folded ret.
}
}
namespace leaf {
bool Attach_Fleet_To_Planet_XL(void* self,void* fleetObject,void* planetObject,I32 slot,U8 suppressConflict) {
 auto* object=static_cast<AttachmentObject_XL*>(fleetObject);auto* planet=static_cast<AttachmentObject_XL*>(planetObject);
 if(!object||!planet||object->FleetBehavior==0xff||planet->PlanetBehavior==0xff||!planet->Planet)return false;
 auto* info=planet->Planet;
 auto* behavior=static_cast<AttachmentBehavior_XL*>(Query_Attachment_XL(planet,3,planet,slot));if(!behavior)return false;
 Dynamic_Vector_Add_Pointer(&info->Fleets,&object);
 Attach_Signal_If_Present_QP(statics::Signal_Generator(),object->Signals,behavior->Listener,0x28);
 auto* fleet=object->Fleet;if(!fleet)return false;
 fleet->Planet=planet;
 void* listener=self?static_cast<AttachmentContext_XL*>(self)->Listener:nullptr;
 Attach_Signal_If_Present_QP(statics::Signal_Generator(),planet->Signals,listener,0x28);
 if(slot<0)slot=static_cast<I32>(Choose_Unused_Object_Mode_NL(behavior,planet,object,static_cast<U32>(fleet->Index)));
 Update_Attached_Slot_XL(object,planet,slot);
 gameobject::Set_Linked_Object(reinterpret_cast<GameObjectClass*>(object),reinterpret_cast<GameObjectClass*>(planet));
 for(I32 i=0;i<fleet->Members.ActiveCount;++i){
  auto* member=fleet->Members.Vector[i];if(!member||member->FleetBehavior==0xff)continue;
  member->Fleet->Planet=planet;Query_Attachment_XL(fleet->Members.Vector[i],4);
  member=fleet->Members.Vector[i];if(member)Update_Attached_Slot_XL(member,planet,slot);
 }
 Share_Contained_Visibility_WG(self,object,planet);
 float position[3]={planet->Position[0]+18.0f,planet->Position[1]+10.0f,planet->Position[2]};
 Set_Position_Refresh(reinterpret_cast<GameObjectClass*>(object),position,0);
 auto* motion=object->Motion;
 for(unsigned i=0;i<3;++i)motion->Position[i]=position[i];
 motion->Zero14=0;motion->Zero18=0;motion->Zero1c=0;motion->Zero54=0;
 float facing[3]={0,0,90.0f};Set_Object_Position_Pair(object,facing);
 for(unsigned i=0;i<3;++i)motion->Facing[i]=facing[i];
 for(I32 i=0;i<static_cast<I32>(static_cast<std::intptr_t>(*::players::Primary_Field<Word, 0x8>()-*::players::Primary_Field<Word>())>>3);++i){
  void* owner=collision::Find_Owner_By_Index(::players::Primary_Field<void>(),i);if(owner)Notify_Owner_Visibility_VR(object,owner);
 }
 Refresh_Build_Entries_VS(behavior);
 if(static_cast<U8>(Get_Object_Gate(object))==1){
  auto* story=static_cast<U8*>(*engine::modes::Manager_Field<void*,0x38>())+0xa0;
  Post_Entered_System_UM(story,planet,object);return false;
 }
 bool conflict=false;
 if(!suppressConflict){
  if(info->FleetCount>0){
   void* owner=collision::Find_Owner_By_Index(::players::Primary_Field<void>(),info->FleetOwner);
   void* fleetOwner=collision::Find_Owner_By_Index(::players::Primary_Field<void>(),object->Owner);
   if(collision::Owners_Related(owner,fleetOwner)){
    const char* first=static_cast<OwnerName_XL*>(owner)->Name->c_str();
    const char* second=static_cast<OwnerName_XL*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),object->Owner))->Name->c_str();
    Debug_Printf("!!! Conflict! Fleet owner = %s and starbase owner = %s\012",second,first);conflict=true;
   }
  }
  for(I32 i=0;i<info->Fleets.ActiveCount;++i){
   auto* other=info->Fleets.Vector[i];if(!other)continue;Query_Attachment_XL(other,4);
   const I32 members=other->Fleet->Members.ActiveCount;
   for(I32 j=0;j<members;++j)if(!(other->Fleet->Members.Vector[j]->Flags&2)){
    if(!static_cast<U8>(Get_Object_Gate(other))&&Relate_Related_Owner_Pair_Entry(other,static_cast<U32>(object->Owner),0)==1)conflict=true;
    break;
   }
  }
  // The original re-reads the manager here, after the conflict callbacks.
  auto* story=static_cast<U8*>(*engine::modes::Manager_Field<void*,0x38>())+0xa0;Post_Entered_System_UM(story,planet,object);
 }
 return conflict;
}
REIMPL_REPLACE(0x1404338d0,leaf::Attach_Fleet_To_Planet_XL);
}
#include "game/leaf/leaf_cf/leaf_api_cf.hpp"
#include "game/leaf/leaf_qe/leaf_api_qe.hpp"
#include "game/leaf/leaf_ur/leaf_api_ur.hpp"
#include "game/leaf/leaf_wi/leaf_api_wi.hpp"
namespace {
struct AbilityType_XL { U8 Pad0[0x13]; U8 Ground,Space; };XL_FIELD(AbilityType_XL,Ground,0x13);XL_FIELD(AbilityType_XL,Space,0x14);
struct AbilityObject_XL { U8 Pad0[0x58]; I32 Owner; U8 Pad5c[0x23c]; AbilityType_XL* Type; U8 Pad2a0[0x97]; U8 Ability; };
XL_FIELD(AbilityObject_XL,Owner,0x58);XL_FIELD(AbilityObject_XL,Type,0x298);XL_FIELD(AbilityObject_XL,Ability,0x337);
struct AbilityGui_XL { U8 Pad0[0xde0]; GuiRow_XL* Rows; U8 Pade8[0x1344]; U32 Listener; U8 Pad2130[0x778]; void (*Notify)(U32,void*,void*,U32); void* (*PathOutput)(); };
XL_FIELD(AbilityGui_XL,Rows,0xde0);XL_FIELD(AbilityGui_XL,Listener,0x212c);XL_FIELD(AbilityGui_XL,Notify,0x28a8);XL_FIELD(AbilityGui_XL,PathOutput,0x28b0);
// DynamicVectorClass<GameObjectClass*>; explicit native allocator teardown.
void Destroy_Object_Vector_XL(DynamicVectorClass<void*>& vector) {
 reimpl::use_original_vtable(&vector,0x140800488);
 if(vector.Vector){
  if(vector.IsAllocated){using Heap=void*(*)();using Free=I32(*)(void*,U32,void*);auto heap=(*reimpl::at<Heap>(reimpl::Import::KERNEL32_GetProcessHeap))();(*reimpl::at<Free>(reimpl::Import::KERNEL32_HeapFree))(heap,0,vector.Vector);}
  else game_stl::Game_Delete(vector.Vector,0);
  vector.Vector=nullptr;vector.ActiveCount=0;vector.VectorMax=0;
 }
}
void* Query_GUI_Object_XL(void* object,void* pass_r8=nullptr) {
 // signature from call site 0x1403d29dd: rcx object, edx 4, r8 loaded row array.
 // At 0x1403d2aa6 r8 is volatile after the story callback; pass zero.
 using Query=void*(*)(void*,U32,void*);return (*reinterpret_cast<Query**>(object))[2](object,4,pass_r8);
}
void Queue_Ability_XL(void* object,void* target) {
 void* event=game_stl::Game_New(0x158);if(event)event=leaf::SpecialAbilityEvent_Construct_QE(event);
 reimpl::original<void(*)(void*,void*,void*)>(0x1404b5320)(event,object,target);
 leaf::Add_Outgoing_Event_SL(events::Outgoing_Field<void>(),event);
}
}
namespace leaf {
void Handle_Fleet_Drop_XL(void* self,void* source,void* destination) {
 auto* gui=static_cast<AbilityGui_XL*>(self);
 const auto sourceRow=static_cast<I32>(leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(source),0));
 const auto sourceSlot=static_cast<I32>(leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(source),1));
 void* ability=reinterpret_cast<void*>(leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(source),2));
 const auto targetRow=static_cast<I32>(leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(destination),0));
 const auto targetSlot=static_cast<I32>(leaf_c::Root_Slot(static_cast<leaf_c::ParentSlotNode*>(destination),1));
 void* target=gui->Rows[targetRow].Object;void* origin=gui->Rows[sourceRow].Object;
 I32 kind=static_cast<GuiEvent_XL*>(destination)->Kind;if(kind==0x206)return;
 if(!ability){
  void* fleet=gui->Rows[targetRow].Children[targetSlot];
  if(fleet){
   void* behavior=Query_GUI_Object_XL(fleet,gui->Rows);
   auto* candidate=static_cast<AbilityObject_XL*>(leaf_h::Holder_Pointer_At_Or_Null(behavior,static_cast<leaf_h::PointerHolderOwner*>(fleet),0));
   if(candidate){
    bool enabled=candidate->Type->Ground!=0;
    if(!enabled)enabled=static_cast<AbilityType_XL*>(GameObject_Get_Effective_Type_OV(candidate))->Ground!=0;
    if(!enabled)enabled=candidate->Type->Space!=0;
    if(!enabled)enabled=static_cast<AbilityType_XL*>(GameObject_Get_Effective_Type_OV(candidate))->Space!=0;
    if(enabled)ability=candidate;
   }
  }
 }
 Post_Generic_Story_Trigger_UR(static_cast<U8*>(*engine::modes::Manager_Field<void*,0x38>())+0xa0,sourceSlot==1?"slice_slot":"ability_slot");
 kind=static_cast<GuiEvent_XL*>(destination)->Kind;
 if(kind==0x1f2){
  if(sourceRow!=targetRow){
   void* fleet=gui->Rows[targetRow].Children[targetSlot];if(!fleet)return;
   void* behavior=Query_GUI_Object_XL(fleet);
   using Store=void(*)(void*,void*,void*);
   if(sourceSlot==0)reimpl::original<Store>(0x140435750)(behavior,fleet,origin);else reimpl::original<Store>(0x1404355a0)(behavior,fleet,ability);
   // signature from call site 0x1403d2ad2: callback target in rax; argument registers volatile after the store call; rax read as an out pointer.
   if(gui->PathOutput){void* output=gui->PathOutput();void* owner=Current_Pointer(::players::Primary_Field<void>());Find_Fleet_Path_XA(self,target,origin,fleet,owner,output);}
   // signature from call site 0x1403d2b1f: ecx event 17, rdx listener, r8 origin, r9d zero.
   if(gui->Notify)gui->Notify(17,&gui->Listener,origin,0);
  }else if(sourceSlot==0){
   void* fleet=gui->Rows[targetRow].Children[targetSlot];if(!fleet)return;
   DynamicVectorClass<void*> selected{},members{};
   reimpl::use_original_vtable(&selected,0x140800488);reimpl::use_original_vtable(&members,0x140800488);
   Append_Contained_Objects_CF(fleet,&members,0);
   for(I32 i=0;i<members.ActiveCount;++i)Dynamic_Vector_Add_Pointer(&selected,&members.Vector[i]);
   void* event=game_stl::Game_New(0x250);if(event){event=Construct_Invade_Event_QQ(event);if(event){
    // signature from call site 0x1403d2d8d: rcx event; rdx vtable scratch; slot 0 Add_Ref.
    using AddRef=void(*)(void*);(*reinterpret_cast<AddRef**>(event))[0](event);
   }}
   Copy_Values_Into_Table_Record_Entry(event,&selected,target,static_cast<AbilityObject_XL*>(fleet)->Owner,1);
   Add_Outgoing_Event_SL(events::Outgoing_Field<void>(),event);
   if(event){ // signature from 0x1403d2dc6: rcx event, remaining registers volatile; release slot 1.
    using Release=void(*)(void*);(*reinterpret_cast<Release**>(event))[1](event);
   }
   Destroy_Object_Vector_XL(members);Destroy_Object_Vector_XL(selected);
  }else if(ability&&target){
   auto* object=static_cast<AbilityObject_XL*>(ability);
   if(object->Ability==0xff){if(Sub_Query_Greater_Than_Zero_Entry(ability,reinterpret_cast<Word>(target)))Queue_Ability_XL(ability,target);}
   else{
    auto* objects=reinterpret_cast<DynamicPointers_XL*>(gameobject::Get_Transport_Objects(reinterpret_cast<GameObjectClass*>(ability)));
    if(objects)for(I32 i=0;i<objects->Count;++i){void* candidate=objects->Data[i];if(candidate&&Sub_Query_Greater_Than_Zero_Entry(candidate,reinterpret_cast<Word>(target))){
     using Accept=bool(*)(void*,std::uint64_t,std::uint64_t,U8);
     if(!reimpl::original<Accept>(0x140326a30)(static_cast<U8*>(*engine::modes::Manager_Field<void*,0x38>())+0xa0,reinterpret_cast<std::uint64_t>(candidate),reinterpret_cast<std::uint64_t>(target),0))Queue_Ability_XL(ability,target);
     return;
    }}
   }
  }
 }else if(kind==0x202&&ability)Post_Fleet_Move_Commands_WI(self,nullptr,target,2,origin,0,ability);
}
REIMPL_REPLACE(0x1403d2900,leaf::Handle_Fleet_Drop_XL);
}
#include "game/leaf/leaf_bt/leaf_api_bt.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_ql/leaf_api_ql.hpp"
#include "game/leaf/leaf_sn/leaf_api_sn.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_te/leaf_api_te.hpp"
#include "game/leaf/leaf_xc/leaf_api_xc.hpp"
namespace {
struct PlanetType_XL { U8 Pad0[0x690]; game_stl::String Map; U8 Pad6b0[0x1220]; game_stl::String Image; U8 Pad18f0[0x940]; game_stl::String Description; };
XL_FIELD(PlanetType_XL,Map,0x690);XL_FIELD(PlanetType_XL,Image,0x18d0);XL_FIELD(PlanetType_XL,Description,0x2230);
struct PlanetData_XL { U8 Pad0[0x2f4]; I32 GroundBase; };XL_FIELD(PlanetData_XL,GroundBase,0x2f4);
struct PlanetObject_XL { U8 Pad0[0x58]; I32 Owner; U8 Pad5c[0x5c]; PlanetData_XL* Planet; U8 Padc0[0x1d8]; PlanetType_XL* Type; };
XL_FIELD(PlanetObject_XL,Owner,0x58);XL_FIELD(PlanetObject_XL,Planet,0xb8);XL_FIELD(PlanetObject_XL,Type,0x298);
struct PlanetOwnerFlags_XL { U8 Pad0[0x10b]; U8 AllowGround; };XL_FIELD(PlanetOwnerFlags_XL,AllowGround,0x10b);
struct PlanetOwner_XL { U8 Pad0[0x68]; PlanetOwnerFlags_XL* Flags; };XL_FIELD(PlanetOwner_XL,Flags,0x68);
struct MapSizeNode_XL { MapSizeNode_XL* Left; MapSizeNode_XL* Parent; MapSizeNode_XL* Right; U8 Color,Nil; U8 Pad1a[6]; Word Key; float Width,Height; };
XL_FIELD(MapSizeNode_XL,Left,0);XL_FIELD(MapSizeNode_XL,Parent,8);XL_FIELD(MapSizeNode_XL,Right,0x10);XL_FIELD(MapSizeNode_XL,Nil,0x19);XL_FIELD(MapSizeNode_XL,Key,0x20);XL_FIELD(MapSizeNode_XL,Width,0x28);XL_FIELD(MapSizeNode_XL,Height,0x2c);
struct PlanetPanel_XL {
 U8 Pad0[0x211c]; I32 Mode; U8 Pad2120[0x30]; PlanetObject_XL* Planet;
 U8 Pad2158[0x788]; void* OverlayA; U8 Pad28e8[0x20]; void* OverlayB; U8 Pad2910[0x20]; void* OverlayC;
 U8 Pad2938[0xfc]; U8 Open; U8 Pad2a35[3]; void* Texture; MapSizeNode_XL* Sizes;
 U8 Pad2a48[0x80]; float Width,Height,ScaleX,ScaleY; U8 Pad2ad8[0xc]; U8 Foreign;
 U8 Pad2ae5[0x23]; U8 BusyA; U8 Pad2b09[0x4f]; U8 BusyB; U8 Pad2b59[0x17]; U8 BusyC;
};
XL_FIELD(PlanetPanel_XL,Mode,0x211c);XL_FIELD(PlanetPanel_XL,Planet,0x2150);XL_FIELD(PlanetPanel_XL,OverlayA,0x28e0);XL_FIELD(PlanetPanel_XL,OverlayB,0x2908);XL_FIELD(PlanetPanel_XL,OverlayC,0x2930);XL_FIELD(PlanetPanel_XL,Open,0x2a34);XL_FIELD(PlanetPanel_XL,Texture,0x2a38);XL_FIELD(PlanetPanel_XL,Sizes,0x2a40);XL_FIELD(PlanetPanel_XL,Width,0x2ac8);XL_FIELD(PlanetPanel_XL,Height,0x2acc);XL_FIELD(PlanetPanel_XL,ScaleX,0x2ad0);XL_FIELD(PlanetPanel_XL,ScaleY,0x2ad4);XL_FIELD(PlanetPanel_XL,Foreign,0x2ae4);XL_FIELD(PlanetPanel_XL,BusyA,0x2b08);XL_FIELD(PlanetPanel_XL,BusyB,0x2b58);XL_FIELD(PlanetPanel_XL,BusyC,0x2b70);
void* Panel_Control_XL(I32 id){return reinterpret_cast<void*>(leaf_c::Global_Table72_Value(id));}
void Enable_Panel_Control_XL(void* control,U8 enabled){
 if(!control)return;
 // signature from call sites 0x1403c6146/15c/16d/17d/65ba/65d7: rcx control, dl bool; r8 is vtable scratch where defined.
 using Enable=void(*)(void*,U8);(*reinterpret_cast<Enable**>(control))[15](control,enabled);
}
void Resource_Ref_XL(void* resource,unsigned slot){
 // signature from call sites 0x1403c637f/6394/63a9: rcx texture; all other argument registers are volatile or vtable scratch.
 using Ref=void(*)(void*);(*reinterpret_cast<Ref**>(resource))[slot](resource);
}
}
namespace leaf {
void Open_Planet_Ground_Panel_XL(void* self) {
 auto* panel=static_cast<PlanetPanel_XL*>(self);
 if(panel->Mode!=1||!panel->Planet||panel->BusyB||panel->OverlayB||panel->BusyA||panel->OverlayA||panel->OverlayC||panel->Open||panel->BusyC)return;
 if(!static_cast<U8>(Flag_B9_Or_Linked_2C8_Entry(panel->Planet->Type,panel->Planet)))return;
 void* player=collision::Find_Owner_By_Index(::players::Primary_Field<void>(),panel->Planet->Owner);
 void* local=Current_Pointer(::players::Primary_Field<void>());
 if(player!=local){
  auto* planetInfo=panel->Planet->Planet;
  if(!Has_Ground_Visibility_QL(panel->Planet,-1)){
   if(planetInfo->GroundBase==-1||!static_cast<PlanetOwner_XL*>(Current_Pointer(::players::Primary_Field<void>()))->Flags->AllowGround){panel->Foreign=0;return;}
  }
  panel->Foreign=1;
 }
 panel->Open=1;
 void* root=Panel_Control_XL(0);void* back=Panel_Control_XL(0x5a);void* first=Panel_Control_XL(0x2b2);void* second=Panel_Control_XL(0x2b3);
 Enable_Panel_Control_XL(root,1);Enable_Panel_Control_XL(back,1);Enable_Panel_Control_XL(first,0);Enable_Panel_Control_XL(second,0);
 leaf::Clear_Entries_Delete_V_Entry(self);
 game_stl::WString label;label.Pointer=nullptr;label.Size=0;label.Capacity=7;
 const I32 controls[]={0x2bf,0x2b4,0x2b5,0x2b6,0x2b8};
 const char* labels[]={"TEXT_BACK_BUTTON","TEXT_GROUND_FORCES","TEXT_DRAG_AND_DROP","TEXT_UNIT_CAP","TEXT_BUILDING_CAP"};
 for(unsigned i=0;i<5;++i){
  void* control=Panel_Control_XL(controls[i]);if(!control)continue;
  Find_Or_Add_Narrow_Localization_UR(localization::Master_As<void>(),labels[i],&label);
  // signature from call sites 0x1403c61d4/6214/6254/6294/62d4: rcx control, rdx wide string, r8b true, r9d zero.
  using SetText=void(*)(void*,const game_stl::WString*,U8,U32);
  (*reinterpret_cast<SetText**>(control))[41](control,&label,1,0);
 }
 void* control=Panel_Control_XL(0x2ca);
 if(control){
  game_stl::String image;Copy_String_Construct(&image,&panel->Planet->Type->Map);
  if(static_cast<I32>(image.Size)<=0)Assign_String_TA(&image,"maptemp.tga",11);
  else Replace_String_Range_SW(&image,static_cast<std::uint64_t>(static_cast<std::int64_t>(static_cast<I32>(image.Size)-4)),4,".dds",4);
  void* texture=Load_Texture_Wrapper_BT(image.c_str(),1,0);
  void* retained=panel->Texture;
  if(retained!=texture){
   if(retained)Resource_Ref_XL(retained,1);
   panel->Texture=texture;retained=texture;
   if(texture){Resource_Ref_XL(texture,0);retained=panel->Texture;}
  }
  if(retained)Resource_Ref_XL(retained,0);
  // signature from call site 0x1403c63b8: rcx image control, rdx owned texture reference, r8d zero.
  using SetTexture=void(*)(void*,void**,U32);(*reinterpret_cast<SetTexture**>(control))[21](control,&retained,0);
  auto** table=*static_cast<void***>(control);
  const float value=reimpl::original<float(*)(void*)>(0x14034c930)(control);
  // signature from call site 0x1403c63cf: rcx control, xmm1 value. Other argument registers volatile.
  reinterpret_cast<void(*)(void*,float)>(table[8])(control,value);
  table=*static_cast<void***>(control);
  void* rect=statics::Field_Subobject_Or_Null<0x80,0x358>(control);
  // signature from call site 0x1403c63e3: rcx control, rdx rectangle pointer.
  reinterpret_cast<void(*)(void*,void*)>(table[2])(control,rect);
  panel->Width=0;panel->Height=0;panel->ScaleX=0;panel->ScaleY=0;
  auto* head=panel->Sizes;auto* candidate=head;auto* node=head->Parent;
  const Word key=reinterpret_cast<Word>(panel->Planet->Type);
  while(!node->Nil){if(node->Key<key)node=node->Right;else{candidate=node;node=node->Left;}}
  if(!candidate->Nil&&key>=candidate->Key&&candidate!=head){
   panel->Width=candidate->Width;panel->Height=candidate->Height;
   // signature from call site 0x1403c6463: rcx control, rdx 8-byte output pair (same stack slot as retained texture).
   union {void* Resource;float Size[2];} out;out.Resource=retained;
   using Size=void(*)(void*,void*);(*reinterpret_cast<Size**>(control))[86](control,&out);
   if(out.Size[0]>0.0f&&out.Size[1]>0.0f){panel->ScaleX=out.Size[0]/panel->Width;panel->ScaleY=out.Size[1]/panel->Height;}
  }
  game_stl::Tidy(&image);
 }
 control=Panel_Control_XL(0x2c0);
 if(control){
  game_stl::String image;Copy_String_Construct(&image,&panel->Planet->Type->Image);
  // signature from 0x1403c6522: rcx control, rdx C string, r8d zero.
  using Image=void(*)(void*,const char*,U32);(*reinterpret_cast<Image**>(control))[20](control,image.c_str(),0);
  game_stl::Tidy(&image);
 }
 control=Panel_Control_XL(0x2c1);
 if(control){
  // signature from 0x1403c659d: rcx control, rdx C string, r8d zero, r9 still control.
  using Image=void(*)(void*,const char*,U32,void*);(*reinterpret_cast<Image**>(control))[20](control,panel->Planet->Type->Description.c_str(),0,control);
 }
 Enable_Panel_Control_XL(Panel_Control_XL(0x2bc),1);
 for(I32 i=0x2c5;i<=0x2c8;++i)Enable_Panel_Control_XL(Panel_Control_XL(i),1);
 Populate_Map_Markers_XC(self);Refresh_Planet_Markers_XE(self);Refresh_Object_Markers_SN(self);Position_Campaign_Icons_TE(self);
 game_stl::Tidy(&label);
}
REIMPL_REPLACE(0x1403c5fc0,leaf::Open_Planet_Ground_Panel_XL);
}
