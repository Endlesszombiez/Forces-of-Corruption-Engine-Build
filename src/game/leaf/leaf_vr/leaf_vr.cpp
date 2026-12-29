#include "game/render/particle_slots.hpp"
#include "game/render/particle_stream.hpp"
#include <chrono>
#include <memory>
#include <cstdlib>
#include "game/io/verbose_log.hpp"
#include "game/modes/mode_vectors.hpp"
#include "game/core/frame_profiling.hpp"
#include "game/gameobject/go_a/go_a.hpp"
#include "game/statics/static_templates.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/foundation/crt_random.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/players/owner_permission_state.hpp"
#include "game/leaf/leaf_g/ratio_predicate.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/collision/collision_common.hpp"
#include "game/players/index_lookup.hpp"
#include "game/resources/black_market_items.hpp"
#include "game/camera/motion_runtime.hpp"
#include "game/ai/diagnostics.hpp"
#include "game/config/game_constants.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/lua/cleanup.hpp"
#include "game/lua/script/diagnostics.hpp"
#include "game/foundation/type_directory.hpp"
#include "game/render/particle_sampling.hpp"
#include "game/render/particle_geometry.hpp"
#include "game/render/particle_state.hpp"
#include "game/modes/manager.hpp"
#include "game/events/scheduled_queue.hpp"
#include "game/foundation/random_state.hpp"
#include "game/text/font_manager.hpp"
#include "game/audio/sfx_definition.hpp"
#include "game/leaf/leaf_ks/leaf_api_ks.hpp"
#include "game/foundation/formatting.hpp"
#include "game/foundation/array_storage.hpp"
// Original names unknown; layouts and control flow recovered from the assigned code.
#include "game/players/registry_access.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_vr/leaf_api_vr.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ts/leaf_api_ts.hpp"
#include "game/leaf/leaf_up/leaf_api_up.hpp"
#include "game/leaf/leaf_tx/leaf_api_tx.hpp"
#include "game/leaf/leaf_qj/leaf_api_qj.hpp"
#include "game/leaf/leaf_oz/leaf_api_oz.hpp"
#include "game/leaf/leaf_vm/leaf_api_vm.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_ot/leaf_api_ot.hpp"
#include "game/leaf/leaf_vn/leaf_api_vn.hpp"
#include "game/leaf/leaf_ut/leaf_api_ut.hpp"
#include "game/leaf/leaf_uq/leaf_api_uq.hpp"
#include "game/leaf/leaf_pt/leaf_api_pt.hpp"
#include "game/leaf/leaf_vo/leaf_api_vo.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/leaf/leaf_ok/leaf_api_ok.hpp"
#include "game/leaf/leaf_vh/leaf_api_vh.hpp"
#include "game/statics/msvc_stl.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>
namespace {
template<class F> F Slot(void* p,std::size_t slot) {return (*static_cast<F**>(p))[slot];}
struct Connection { std::int32_t State; };
struct ConnectionGroup { std::uint8_t pad0[8]; Connection** Items; std::int32_t Count; std::uint8_t pad14[0x1c]; Connection* Pending; };
static_assert(offsetof(ConnectionGroup,Items)==8); static_assert(offsetof(ConnectionGroup,Count)==0x10); static_assert(offsetof(ConnectionGroup,Pending)==0x30);
struct ProfileNode { ProfileNode* Next; ProfileNode* Parent; ProfileNode* Children; const char* Name; std::int32_t Calls; std::uint8_t pad24[4]; std::int64_t Ticks; };
static_assert(offsetof(ProfileNode,Next)==0); static_assert(offsetof(ProfileNode,Parent)==8); static_assert(offsetof(ProfileNode,Children)==0x10); static_assert(offsetof(ProfileNode,Name)==0x18); static_assert(offsetof(ProfileNode,Calls)==0x20); static_assert(offsetof(ProfileNode,Ticks)==0x28);
struct StrategicUI {std::uint8_t pad0[0x600];void* Button;std::uint8_t pad608[0x68];void* TextA;std::uint8_t pad678[0x48];void* TextB;std::uint8_t pad6c8[0x48];void* TextC;std::uint8_t pad718[0x90];void* CachedRaster;};
static_assert(offsetof(StrategicUI,Button)==0x600);static_assert(offsetof(StrategicUI,TextA)==0x670);static_assert(offsetof(StrategicUI,TextB)==0x6c0);static_assert(offsetof(StrategicUI,TextC)==0x710);static_assert(offsetof(StrategicUI,CachedRaster)==0x7a8);
struct AbilityRecord {std::uint8_t pad0[0x88];std::int32_t Id;std::uint8_t pad8c[0x194];std::uint8_t FactionRestricted;};
static_assert(offsetof(AbilityRecord,Id)==0x88);static_assert(offsetof(AbilityRecord,FactionRestricted)==0x220);
struct AbilitySlot {AbilityRecord* Record;std::uint8_t pad8;std::uint8_t Enabled;std::uint8_t padA[6];};
static_assert(sizeof(AbilitySlot)==0x10);static_assert(offsetof(AbilitySlot,Record)==0);static_assert(offsetof(AbilitySlot,Enabled)==9);
// GameObject fields used by the targeting/visibility/ability routines.
struct TypeProperties {std::uint8_t pad0[8];std::uint8_t Properties[1];};static_assert(offsetof(TypeProperties,Properties)==8);
struct Object {void** Vtable;std::uint8_t pad8[0x50];std::int32_t Owner;std::uint8_t pad5c[0x94];void* Locomotion;std::uint8_t padf8[8];void* Type;std::uint8_t pad108[0x170];void** Behaviors;std::uint8_t pad280[8];std::int8_t BehaviorCount;std::uint8_t pad289[0x17];void* Model;std::uint8_t pad2a8[0xa0];std::int8_t TeamIndex;std::uint8_t pad349[0x56];std::uint8_t Visible;std::uint8_t pad3a0[0x14];std::uint8_t HeroState;std::uint8_t pad3b5[0x1b];AbilitySlot Abilities[1];};
static_assert(offsetof(Object,Owner)==0x58);static_assert(offsetof(Object,Locomotion)==0xf0);static_assert(offsetof(Object,Type)==0x100);static_assert(offsetof(Object,Behaviors)==0x278);static_assert(offsetof(Object,BehaviorCount)==0x288);static_assert(offsetof(Object,Model)==0x2a0);static_assert(offsetof(Object,TeamIndex)==0x348);static_assert(offsetof(Object,Visible)==0x39f);static_assert(offsetof(Object,HeroState)==0x3b4);static_assert(offsetof(Object,Abilities)==0x3d0);
struct Spatial {std::uint8_t pad0[0x20];std::int32_t Type;};static_assert(offsetof(Spatial,Type)==0x20);
struct SpatialOwner {std::uint8_t pad0[0x50];Spatial** First;Spatial** Last;};static_assert(offsetof(SpatialOwner,First)==0x50);static_assert(offsetof(SpatialOwner,Last)==0x58);

}
namespace leaf {
// Entry implemented by game/net/connection_manager.cpp.

void Write_Profile_Node_XML_VR(void* self,std::int32_t indent) {
 auto* n=static_cast<ProfileNode*>(self);auto* total=engine::profiling::Root_As<ProfileNode>();
 auto percent=[&](ProfileNode* parent)->std::int64_t {if(!parent||!n)return 100;if(!parent->Calls||!n->Calls||!parent->Ticks)return 0;return static_cast<std::int64_t>(static_cast<std::uint64_t>(n->Ticks)*100)/parent->Ticks;};
 const auto all=percent(total);const auto parent=percent(n->Parent);
 Append_Indented_Format_TX(indent,"<Node name=\"%s\" perc_tot=\"%d\" perc_parent=\"%d\" calls=\"%d\">\012",n->Name,all,static_cast<std::int32_t>(parent),n->Calls);
 for(auto* child=n->Children;child;child=child->Next)Write_Profile_Node_XML_VR(child,indent+1);
 // The tail target is void; all callers (0x140215b90, 0x140215f80) ignore RAX.
 Append_Indented_Format_TX(indent,"</Node>\012");
}
REIMPL_REPLACE(0x140216060,leaf::Write_Profile_Node_XML_VR);
void Destroy_Strategic_UI_Members_VR(void* self) {
 auto* s=static_cast<StrategicUI*>(self);
 if(s->CachedRaster)Release_Cached_Raster_QJ(engine::text::Font_Manager(),s->CachedRaster);s->CachedRaster=nullptr;
 if(auto* p=s->Button) {Destroy_Text_Button_VM(p);game_stl::Game_Delete(p,0x7e8);s->Button=nullptr;}
 auto destroy=[](void*& p) {if(p){Destroy_Text_Record_OZ(p);game_stl::Game_Delete(p,0x50);p=nullptr;}};
 destroy(s->TextA);destroy(s->TextB);destroy(s->TextC);
}
REIMPL_REPLACE(0x140354f30,leaf::Destroy_Strategic_UI_Members_VR);
bool Can_Target_Action_55_VR(void* self,void* source,void* target) {
 auto* s=static_cast<Object*>(source);auto* t=static_cast<Object*>(target);
 if(!s||!t||!Relate_Related_Owner_Pair_Entry(t,static_cast<std::uint32_t>(s->Owner),0)||!reimpl::original<bool(*)(void*,void*)>(0x14048e290)(self,t))return false;
 if((s->HeroState==1||t->HeroState==1)&&!GameObject_Shares_Hero_Clash_OT(s,t))return false;
 if(!Can_Perform_Object_Action_VN(s,0x37,1,1))return false;
 if(t->Locomotion&&::leaf::Ratio_104_Below_Limit_Entry(t->Locomotion))return false;
 return t->Model!=nullptr;
}
REIMPL_REPLACE(0x140715250,leaf::Can_Target_Action_55_VR);
void Find_Type16_Spatial_Ids_VR(void* self,const void* shape,void* output) {
 void* manager=*engine::modes::Manager_Field<void*,0x38>();
 // Signature from call site 0x1405396a2: RCX manager, RDX shape and R8 output are untouched entry arguments.
 if(Slot<std::int32_t(*)(void*,const void*,void*)>(manager,28)(manager,shape,output)!=1)return;
 auto* s=static_cast<SpatialOwner*>(self);const auto count=static_cast<std::uint64_t>(s->Last-s->First);
 for(std::uint32_t i=0;i<count;++i)if(s->First[i]->Type==0x10){Find_Active_Spatial_Ids_UT(s->First[i],shape,output);return;}
}
REIMPL_REPLACE(0x140539680,leaf::Find_Type16_Spatial_Ids_VR);
void Notify_Owner_Visibility_VR(void* self,void* owner) {
 auto* s=static_cast<Object*>(self);
 if(owner==Current_Pointer(::players::Primary_Field<void>())) {
  bool visible=true;
  if(!*events::Scheduled_Field<std::uint8_t,0xbe>())for(std::int32_t i=0;i<s->BehaviorCount;++i) {
   void* b=s->Behaviors[static_cast<std::int8_t>(i)];
   // Signature from call site 0x1403a5236: RCX behavior, RDX owner; AL tested. Slot 20.
   if(!Slot<bool(*)(void*,void*)>(b,20)(b,owner)){visible=false;break;}
  }
  if(visible){if(!s->Visible){s->Visible=1;if(s->Model)Attach_Object_Render_Model_UQ(s);}}
  else if(s->Visible){s->Visible=0;if(s->Model)Remove_Attached_Model_PT(s);}
 }
 for(std::int32_t i=0;i<s->BehaviorCount;++i){void* b=s->Behaviors[static_cast<std::int8_t>(i)];
  // Signature from call site 0x1403a5295: RCX behavior, RDX owner, result ignored. Slot 21.
  Slot<void(*)(void*,void*)>(b,21)(b,owner);
 }
}
REIMPL_REPLACE(0x1403a51e0,leaf::Notify_Owner_Visibility_VR);
bool Is_Ability_Available_VR(void* self,std::int32_t ability) {
 auto* s=static_cast<Object*>(self);if(!Has_Unit_Ability_VO(s,ability))return false;
 if(players::Owner_Permission_Restrictions()&&!Is_Unblocked_Tactical_Owner_NA(engine::modes::Manager_Field<void,0x0>())) {
  auto* other=s;
  if(s->TeamIndex!=-1) {
   // Signature from call site 0x14039b36c: RCX GameObject, EDX interface 22; full RAX consumed. Slot 2.
   void* team=Slot<void*(*)(void*,std::uint32_t)>(s,2)(s,22);
   if(void* member=collision::Interface_Member_At(team,0))other=static_cast<Object*>(member);
  }
  auto* record=other->Abilities[ability].Record;
  if(record&&record->FactionRestricted)if(void* faction=Find_Ptr_Matching_Value(static_cast<void*>(&engine::resources::Black_Market_Items()),record->Id)) {
   void* owner=::players::Native_Index_Lookup<void*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),s->Owner);
   if(owner&&!reimpl::original<bool(*)(void*,void*)>(0x140282070)(owner,faction))return false;
  }
 }
 if(!leaf_c::Kind_Is_1_2_Or_4(engine::modes::Manager_Field<leaf_c::Kind18Object,0x0>())&&!*events::Scheduled_Field<std::uint8_t,0xbe>()&&tiny::Get_Byte_Field<0x34a>(engine::camera::Motion_Field<void,0x0>()))return false;
 if(s->Abilities[ability].Enabled)return true;
 auto* record=static_cast<AbilityRecord*>(Scan_Records_From_Index_Entry(s,ability));
 if(record&&s->Type)if(void* property=Find_Entry_By_Id_38(static_cast<TypeProperties*>(s->Type)->Properties,record->Id))return Query_Object_Property_OK(property,s)!=0;
 return false;
}
REIMPL_REPLACE(0x14039b310,leaf::Is_Ability_Available_VR);

}
#include "game/leaf/leaf_pq/leaf_api_pq.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_p/leaf_api_p.hpp"
#include "game/leaf/leaf_cf/leaf_api_cf.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"
#include "game/leaf/leaf_mc/leaf_api_mc.hpp"
#include "game/leaf/leaf_ci/leaf_api_ci.hpp"
#include "game/io/dynamic_vector.hpp"
namespace {
// List node allocated by 0x14048d070; the sort helper preserves this layout.
struct TypeNode {TypeNode* Next;TypeNode* Previous;void* Type;};
static_assert(sizeof(TypeNode)==0x18);static_assert(offsetof(TypeNode,Next)==0);static_assert(offsetof(TypeNode,Previous)==8);static_assert(offsetof(TypeNode,Type)==0x10);
struct TypeList {TypeNode* Head;std::uint64_t Size;};static_assert(offsetof(TypeList,Head)==0);static_assert(offsetof(TypeList,Size)==8);
struct TypePair {std::uint64_t Key;void* Type;};static_assert(sizeof(TypePair)==0x10);static_assert(offsetof(TypePair,Type)==8);
struct TypeFilter {std::uint8_t pad0[0x60];std::uint64_t Include;std::uint8_t pad68[8];TypePair* Pairs;std::int32_t Count;std::uint8_t pad7c[0xc];std::uint64_t Exclude;std::uint8_t List[0x10];};
static_assert(offsetof(TypeFilter,Include)==0x60);static_assert(offsetof(TypeFilter,Pairs)==0x70);static_assert(offsetof(TypeFilter,Count)==0x78);static_assert(offsetof(TypeFilter,Exclude)==0x88);static_assert(offsetof(TypeFilter,List)==0x90);
struct MaskType {std::uint8_t pad0[0x1648];std::uint64_t Mask;};static_assert(offsetof(MaskType,Mask)==0x1648);
struct FactionOwner {std::uint8_t pad0[0x68];void* Faction;};static_assert(offsetof(FactionOwner,Faction)==0x68);
struct ContainerObject {std::uint8_t pad0[0x58];std::int32_t Owner;std::uint8_t pad5c[0x5c];void* Planet;std::uint8_t padc0[0x40];void* Type;std::uint8_t pad108[0x22d];std::int8_t FleetIndex;std::int8_t ContainerIndex;std::int8_t TeamIndex;};
static_assert(offsetof(ContainerObject,Owner)==0x58);static_assert(offsetof(ContainerObject,Planet)==0xb8);static_assert(offsetof(ContainerObject,Type)==0x100);static_assert(offsetof(ContainerObject,FleetIndex)==0x335);static_assert(offsetof(ContainerObject,ContainerIndex)==0x336);static_assert(offsetof(ContainerObject,TeamIndex)==0x337);
struct PlanetValues {std::uint8_t pad0[0x148];std::int32_t Level;std::uint8_t pad14c[0xc];ContainerObject** Structures;std::int32_t Count;};static_assert(offsetof(PlanetValues,Level)==0x148);static_assert(offsetof(PlanetValues,Structures)==0x158);static_assert(offsetof(PlanetValues,Count)==0x160);
struct Structure {std::uint8_t pad0[0x298];void* Type;};static_assert(offsetof(Structure,Type)==0x298);
void Free_Contained_Vector(DynamicVectorClass<void*>& v) {
 engine::modes::Install_Vector_Table(&v,engine::modes::Vector_Kind::Object_Pointers);
 if(!v.Vector)return;
 if(v.IsAllocated) {auto heap=(*reimpl::at<void*(*)()>(reimpl::Import::KERNEL32_GetProcessHeap))();(*reimpl::at<int(*)(void*,std::uint32_t,void*)>(reimpl::Import::KERNEL32_HeapFree))(heap,0,v.Vector);}
 else reimpl::original<void(*)(void*,std::uint64_t)>(0x140769c94)(v.Vector,0);
}
}
namespace leaf {
bool Gather_Allowed_Types_VR(void* self,void* output,void* object) {
 auto* filter=static_cast<TypeFilter*>(self);auto* list=static_cast<TypeList*>(output);auto* o=static_cast<ContainerObject*>(object);if(!list||!o)return false;
 auto* owner=static_cast<FactionOwner*>(::players::Native_Index_Lookup<void*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),o->Owner));if(!owner||!owner->Faction)return false;
 void* faction=owner->Faction;const auto fleet=o->FleetIndex;
 auto append=[&](void* value){auto* head=list->Head;if(list->Size==0xaaaaaaaaaaaaaaaULL)reimpl::original<void(*)(const char*)>(0x1407408dc)(reimpl::at<const char>(0x1408182b0));auto* node=static_cast<TypeNode*>(game_stl::Game_New(0x18));node->Type=value;++list->Size;auto* prior=head->Previous;node->Next=head;node->Previous=prior;head->Previous=node;prior->Next=node;};
 if(filter->Include)for(std::int32_t i=0;i<foundation::Type_Directory_Count(foundation::Type_Directory_Field<void,0x0>());++i){auto* type=static_cast<MaskType*>(foundation::Type_Directory_Element_As<void>(foundation::Type_Directory_Field<void,0x0>(),i));if(type&&(filter->Include&type->Mask)&&!(filter->Exclude&type->Mask)&&!Pair_List_Contains_Key(filter->List,type)&&(fleet!=-1||List_Contains_Pointer(type,faction)))append(type);}
 for(std::int32_t i=0;i<filter->Count;++i)if(void* type=filter->Pairs[i].Type)append(type);
 Sort_Qword_List_VM(list->Head,list->Size,0);
 TypeNode* removed=nullptr;TypeNode** tail=&removed;auto* prior=list->Head->Next;auto* node=prior->Next;
 while(node!=list->Head){if(prior->Type==node->Type){--list->Size;auto* next=node->Next;node->Next=nullptr;node->Previous->Next=next;next->Previous=node->Previous;*tail=node;tail=&node->Next;node=next;}else{prior=node;node=node->Next;}}
 while(removed){auto* next=removed->Next;reimpl::original<void(*)(void*,std::uint64_t)>(0x140769c94)(removed,0x18);removed=next;}return list->Size!=0;
}
REIMPL_REPLACE(0x14048d070,leaf::Gather_Allowed_Types_VR);
bool Dispatch_Global_Child_Events_VR(void* self,void* object,void* argument) {
 auto* o=static_cast<ContainerObject*>(object);
 for(std::int32_t i=0;i<*engine::config::Game_Constants_Field<std::int32_t,0x1030>();++i){auto* name=*engine::config::Game_Constants_Field<game_stl::String*,0x1028>()+i;if(!o||!argument)continue;
  if(o->ContainerIndex!=-1){DynamicVectorClass<void*> contents{};engine::modes::Install_Vector_Table(&contents,engine::modes::Vector_Kind::Object_Pointers);Append_Contained_Objects_CF(o,&contents,0);if(contents.ActiveCount>1){Free_Contained_Vector(contents);continue;}bool found=false;for(std::int32_t j=0;j<contents.ActiveCount;++j)if(contents.Vector[j]&&Dispatch_Child_Event_VO(self,contents.Vector[j],argument,name)){found=true;break;}Free_Contained_Vector(contents);if(found)return true;}
  if(o->TeamIndex!=-1){auto* members=static_cast<DynamicVectorClass<void*>*>(static_cast<void*>(::gameobject::Get_Transport_Objects(reinterpret_cast<GameObjectClass*>(o))));if(members)for(std::int32_t j=0;j<members->ActiveCount;++j)if(members->Vector[j]&&Dispatch_Child_Event_VO(self,members->Vector[j],argument,name))return true;}
  if(o->Type&&static_cast<std::uint8_t>(Dispatch_Named_Event_UP(static_cast<TypeProperties*>(o->Type)->Properties,name->c_str(),argument,0))==1)return true;
 }return false;
}
REIMPL_REPLACE(0x1402e62a0,leaf::Dispatch_Global_Child_Events_VR);
float Sum_Owner_Fleet_Values_VR(void* self,const std::int32_t* keys,std::uint8_t planetary,std::uint8_t alternate) {
 auto* object=static_cast<ContainerObject*>(::collision::Find_Object_By_Id(self,static_cast<std::uint32_t>(keys[0])));float sum=0;if(!object)return sum;
 const auto owner=keys[planetary?2:1];
 auto add_fleets=[&](DynamicVectorClass<void*>* v,std::uint8_t alt){if(v)for(std::int32_t i=0;i<v->ActiveCount;++i){auto* fleet=static_cast<ContainerObject*>(v->Vector[i]);if(fleet&&fleet->Owner==owner)sum+=Get_Fleet_Size_VO(fleet,alt);}};
 auto* fleets=static_cast<DynamicVectorClass<void*>*>(alternate?::statics::Field_Subobject_Or_Null<0xb8, 0xc0>(object): ::statics::Field_Subobject_Or_Null<0xb8, 0xd8>(object));add_fleets(fleets,alternate);
 if(!planetary){if(!alternate)add_fleets(static_cast<DynamicVectorClass<void*>*>(::statics::Field_Subobject_Or_Null<0xb8, 0xc0>(object)),0);return sum;}
 auto* planet=static_cast<PlanetValues*>(object->Planet);if(!planet)return sum;
 if(!alternate){for(std::int32_t i=0;i<planet->Count;++i)if(auto* s=static_cast<Structure*>(static_cast<void*>(planet->Structures[i])))sum+=Get_Type_Scaled_Value_MC(s->Type);sum+=reimpl::original<float(*)(void*,std::int64_t)>(0x1404b8000)(planet,-1);}
 else {const auto level=planet->Level;if(!level)return sum;auto* p=static_cast<FactionOwner*>(::players::Native_Index_Lookup<void*(*)(void*,std::int32_t)>()(::players::Primary_Field<void>(),owner));if(!p)return sum;void* type=Find_Building_Type_CI(foundation::Type_Directory_Field<void,0x0>(),level,p->Faction,0x5c);if(type)sum+=Get_Type_Scaled_Value_MC(type);}
 return sum;
}
REIMPL_REPLACE(0x1402ab880,leaf::Sum_Owner_Fleet_Values_VR);
}
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_uu/leaf_api_uu.hpp"
#include "game/leaf/leaf_ur/leaf_api_ur.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_va/leaf_api_va.hpp"
#include "game/audio/sfx_event_reference.hpp"
#include "game/core/debug.hpp"
#include <cstdarg>
#include <cwchar>
#include <algorithm>
namespace {
struct LobbyPlayer {game_stl::WString Name;std::uint8_t pad20[0x48];void* Key;std::uint8_t pad70[0x55];std::uint8_t Kicked;};static_assert(offsetof(LobbyPlayer,Name)==0);static_assert(offsetof(LobbyPlayer,Key)==0x68);static_assert(offsetof(LobbyPlayer,Kicked)==0xc5);
struct ScriptThread {void* State;std::uint8_t pad8[8];game_stl::String Name;std::uint8_t pad30[0x10];};static_assert(sizeof(ScriptThread)==0x40);static_assert(offsetof(ScriptThread,State)==0);static_assert(offsetof(ScriptThread,Name)==0x10);
struct ScriptErrorOwner {std::uint8_t pad0[0x40];ScriptThread* Threads;std::uint8_t pad48[0x10];void* MainState;std::int32_t Thread;std::uint8_t pad64[4];game_stl::String Name;std::uint8_t pad88[0x99];std::uint8_t Error;};
static_assert(offsetof(ScriptErrorOwner,Threads)==0x40);static_assert(offsetof(ScriptErrorOwner,MainState)==0x58);static_assert(offsetof(ScriptErrorOwner,Thread)==0x60);static_assert(offsetof(ScriptErrorOwner,Name)==0x68);static_assert(offsetof(ScriptErrorOwner,Error)==0x121);
struct DiagnosticLink {void** Vtable;void* Source;void* Printer;};static_assert(offsetof(DiagnosticLink,Source)==8);static_assert(offsetof(DiagnosticLink,Printer)==0x10);
// SFX definition's four string vectors and packed parameter ranges, per 0x140522010.
using SFXDefinition=audio::SFXDefinition;
}
namespace leaf {
void Kick_Lobby_Player_VR(void* self,void* player) {
 auto* p=static_cast<LobbyPlayer*>(player);Debug_Printf("Kicking player %ls\012",p->Name.c_str());
 wchar_t buffer[0x400];Format_Wide_Counted_IY(buffer,0x400,L"Kicking player %ls",p->Name.c_str());
 game_stl::WString wide{};wide.Capacity=7;Assign_Wide_Text_TC(&wide,buffer,std::wcslen(buffer));game_stl::String text;Construct_Utf8_From_Wide_BV(&text,wide.c_str());
 Send_Steam_Chat_UU(self,1,0,&text);game_stl::Tidy(&text);game_stl::Tidy(&wide);
 p->Kicked=1;game_stl::String empty{};empty.Capacity=15;Send_Steam_Chat_UU(self,8,reinterpret_cast<std::uintptr_t>(p->Key),&empty);game_stl::Tidy(&empty);Remove_Lobby_Player_UP(self,p->Key);
}
REIMPL_REPLACE(0x140073870,leaf::Kick_Lobby_Player_VR);
void Script_Error_VR(void* self,const char* format,...) {
 if(!format)return;auto* s=static_cast<ScriptErrorOwner*>(self);
 if(engine::verbose::Enabled())engine::verbose::Log("lua error", "%s | %s", s->Name.c_str(), format);
 if(!engine::lua::Callbacks().Error){s->Error=1;return;}
 char buffer[1032];va_list args;va_start(args,format);
 auto* options=(&foundation::formatting::Printf_Options());
 foundation::formatting::Narrow(*options|1,buffer,0x3ff,format,nullptr,args);va_end(args);
 game_stl::String text{};text.Pointer=static_cast<char*>(game_stl::Allocate_Bytes(0x2010));text.Capacity=0x200f;text.Pointer[0]=0;
 auto print=[](const char* message){
  // Signature from call sites 0x1402482a1/2b8/2fe: RCX text; other argument registers are volatile after previous calls.
  // Stack reporting may replace or clear the listener between messages.
  if(auto error=engine::lua::Callbacks().Error)error(message);
 };
 engine::lua::With_Cleanup(&text,engine::lua::Tidy_String,[&]{
 void* state;
 if(s->Thread==-1||!s->Threads[s->Thread].State){print("LuaScriptThread: Main State");state=s->MainState;}
 else {const auto index=s->Thread;Format_String_UA(&text,"LuaScriptThread: %s",s->Threads[index].Name.c_str());print(text.c_str());state=s->Threads[index].State;}
 Print_Lua_Callstack_UR(state,0);Format_String_UA(&text,"LuaScript: \"%s\", Error: %s",s->Name.c_str(),buffer);print(text.c_str());
 game_stl::String newline{};newline.Buffer[0]='\n';newline.Size=1;newline.Capacity=15;
 if(text.Capacity-text.Size<1)Grow_String_Append_SW(&text,1,0,newline.c_str(),1);
 else {char* data=text.Capacity>=16?text.Pointer:text.Buffer;const auto old=text.Size++;data[old]='\n';data[old+1]=0;}
 game_stl::Tidy(&newline);Send_Debugger_Output_TA(&text,0);s->Error=1;
 });
}
REIMPL_REPLACE(0x140248190,leaf::Script_Error_VR);
std::uintptr_t Print_Diagnostic_Back_Link_VR(void* self) {
 auto* s=static_cast<DiagnosticLink*>(self);
 if(!s->Printer){
  // Signature from call site 0x1405f6668: RCX self; RAX object result. Slot 1.
  s->Printer=Slot<void*(*)(void*)>(s,1)(s);
 }
 if(s->Printer){
  // Signature from call site 0x1405f667a: RCX printer only, result ignored. Slot 2.
  Slot<void(*)(void*)>(s->Printer,2)(s->Printer);
 }
 game_stl::String line{};line.Pointer=static_cast<char*>(game_stl::Game_New(0x20));line.Size=0x1c;line.Capacity=0x1f;std::memcpy(line.Pointer,"----------------------------\000",0x1d);
 void* manager=engine::ai::Get_Diagnostics_Manager();Append_Console_Line_UT(manager,&line);game_stl::Tidy(&line);
 if(s->Source){game_stl::String back{};std::memcpy(back.Buffer,"BACK 1 LEVEL\000",0xd);back.Size=0xc;back.Capacity=15;manager=engine::ai::Get_Diagnostics_Manager();Print_Linked_Diagnostic_VA(manager,&back,s->Source);game_stl::Tidy(&back);}
 if(s->Printer){
  // Signature from tail site 0x1405f67a7: RCX printer; RDX/R8/R9 are volatile leftovers (rule 9, pass zero). Slot 3, integer RAX forwarded.
  return Slot<std::uintptr_t(*)(void*,std::uintptr_t,std::uintptr_t,std::uintptr_t)>(s->Printer,3)(s->Printer,0,0,0);
 }return 0;
}
REIMPL_REPLACE(0x1405f6650,leaf::Print_Diagnostic_Back_Link_VR);

}
#include "game/leaf/leaf_bw/leaf_api_bw.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_jj/leaf_api_jj.hpp"
#include "game/leaf/leaf_kv/leaf_api_kv.hpp"
#include "game/leaf/leaf_m/leaf_api_m.hpp"
#include "game/leaf/leaf_no/leaf_api_no.hpp"
#include "game/leaf/leaf_ou/leaf_api_ou.hpp"
#include "game/leaf/leaf_se/leaf_api_se.hpp"
#include "game/leaf/leaf_td/leaf_api_td.hpp"
#include "game/leaf/leaf_tf/leaf_api_tf.hpp"
#include "game/leaf/leaf_tu/leaf_api_tu.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/foundation/random_hash.hpp"
#include <cmath>
#include <bit>
#include <xmmintrin.h>
namespace {
struct Vec3 {float X,Y,Z;};static_assert(sizeof(Vec3)==12);
struct Mat34 {float M[3][4];};static_assert(sizeof(Mat34)==0x30);
struct Influence {Vec3 Position;Vec3 Direction;float Radius,Strength,Cone;};static_assert(offsetof(Influence,Position)==0);static_assert(offsetof(Influence,Direction)==0xc);static_assert(offsetof(Influence,Radius)==0x18);static_assert(offsetof(Influence,Strength)==0x1c);static_assert(offsetof(Influence,Cone)==0x20);
struct Particle {
 Vec3 Position;
 Vec3 Velocity;
 Vec3 CombinedVelocity;
 Vec3 Drift;
 Vec3 Previous;
 float Age;
 float Delta;
 float Lifetime;
 std::uint8_t Unknown48[0x25];
 std::uint8_t Handled;
 std::uint8_t EmitsChild;
 std::uint8_t Unknown6f;
};
static_assert(offsetof(Particle,Position)==0x0);
static_assert(offsetof(Particle,Velocity)==0xc);
static_assert(offsetof(Particle,CombinedVelocity)==0x18);
static_assert(offsetof(Particle,Drift)==0x24);
static_assert(offsetof(Particle,Previous)==0x30);
static_assert(offsetof(Particle,Age)==0x3c);
static_assert(offsetof(Particle,Delta)==0x40);
static_assert(offsetof(Particle,Lifetime)==0x44);
static_assert(offsetof(Particle,Unknown48)==0x48);
static_assert(offsetof(Particle,Handled)==0x6d);
static_assert(offsetof(Particle,EmitsChild)==0x6e);
static_assert(offsetof(Particle,Unknown6f)==0x6f);
static_assert(sizeof(Particle)==0x70);
struct ParticleConfig {
 std::uint8_t pad0[0x410];
 std::int32_t Id;
 std::uint8_t pad414[0x464];
 float MaxSpawnAge;
 std::uint8_t pad87c[0x3];
 std::uint8_t Continuous;
 std::uint8_t pad880[0x18];
 std::int32_t IntegrationMode;
 std::uint8_t pad89c[0x4];
 std::uint8_t Burst;
 std::uint8_t pad8a1[0x3];
 float Delay;
 std::uint8_t pad8a8[0x8];
 std::int32_t EmissionMode;
 std::uint8_t pad8b4[0x4];
 float Interval;
 std::int32_t BurstCount;
 std::uint8_t pad8c0[0x4];
 std::uint32_t EmissionLimit;
 std::uint8_t pad8c8[0x814];
 std::uint8_t InheritMotion;
 std::uint8_t pad10dd[0x3];
 float MotionFactor;
 std::uint8_t pad10e4[0x4];
 Vec3 Acceleration;
 std::uint8_t LocalAcceleration;
 std::uint8_t pad10f5[0x3];
 float Gravity;
 std::uint8_t pad10fc[0x4];
 float RadialForce;
 std::uint8_t Physics;
 std::uint8_t QueryInfluences;
 std::uint8_t LocalCoordinates;
 std::uint8_t SuppressVisible;
 ParticleConfig* DeathChild;
 ParticleConfig* TrailChild;
};
static_assert(offsetof(ParticleConfig,Id)==0x410);
static_assert(offsetof(ParticleConfig,MaxSpawnAge)==0x878);
static_assert(offsetof(ParticleConfig,Continuous)==0x87f);
static_assert(offsetof(ParticleConfig,IntegrationMode)==0x898);
static_assert(offsetof(ParticleConfig,Burst)==0x8a0);
static_assert(offsetof(ParticleConfig,Delay)==0x8a4);
static_assert(offsetof(ParticleConfig,EmissionMode)==0x8b0);
static_assert(offsetof(ParticleConfig,Interval)==0x8b8);
static_assert(offsetof(ParticleConfig,BurstCount)==0x8bc);
static_assert(offsetof(ParticleConfig,EmissionLimit)==0x8c4);
static_assert(offsetof(ParticleConfig,InheritMotion)==0x10dc);
static_assert(offsetof(ParticleConfig,MotionFactor)==0x10e0);
static_assert(offsetof(ParticleConfig,Acceleration)==0x10e8);
static_assert(offsetof(ParticleConfig,LocalAcceleration)==0x10f4);
static_assert(offsetof(ParticleConfig,Gravity)==0x10f8);
static_assert(offsetof(ParticleConfig,RadialForce)==0x1100);
static_assert(offsetof(ParticleConfig,Physics)==0x1104);
static_assert(offsetof(ParticleConfig,QueryInfluences)==0x1105);
static_assert(offsetof(ParticleConfig,LocalCoordinates)==0x1106);
static_assert(offsetof(ParticleConfig,SuppressVisible)==0x1107);
static_assert(offsetof(ParticleConfig,DeathChild)==0x1108);
static_assert(offsetof(ParticleConfig,TrailChild)==0x1110);
struct ParticleOwner {
 std::uint8_t pad0[0xc8];
 std::uint8_t Hidden;
 std::uint8_t padc9[0x127];
 void* Model;
 Vec3 MotionA;
 Vec3 MotionB;
 std::uint8_t pad210[0xc];
 Vec3 Acceleration;
 std::uint8_t pad228[0xf4];
 std::uint8_t ChildFlags;
};
static_assert(offsetof(ParticleOwner,Hidden)==0xc8);
static_assert(offsetof(ParticleOwner,Model)==0x1f0);
static_assert(offsetof(ParticleOwner,MotionA)==0x1f8);
static_assert(offsetof(ParticleOwner,MotionB)==0x204);
static_assert(offsetof(ParticleOwner,Acceleration)==0x21c);
static_assert(offsetof(ParticleOwner,ChildFlags)==0x31c);
struct ParticleSystem {
 std::uint8_t pad0[0xc8];
 Particle* Particles;
 game_stl::Vector<std::uint16_t> Free;
 std::uint8_t pade8[0x10];
 std::int32_t ActiveCount;
 std::uint8_t padfc[0x4];
 ParticleOwner* Owner;
 std::uint8_t Disabled;
 std::uint8_t pad109[0x3];
 float Age;
 std::uint8_t pad110[0x8];
 ParticleConfig* Config;
 float LastEmission;
 std::uint32_t Emissions;
 std::uint8_t pad128[0x30];
 Mat34 Transform;
 Vec3 Motion;
 std::uint8_t Complete;
 std::uint8_t pad195[0x3];
 Vec3 ChildPrevious;
 Vec3 ChildPosition;
 float Blend;
 float Step;
 float ChildDelta;
 std::uint8_t UpdatingChild;
 std::uint8_t Paused;
 std::uint8_t pad1be[0x2];
 float InitialEmission;
 Vec3 QueryCenter;
 Vec3 QueryExtent;
 Vec3 BoundsMin;
 Vec3 BoundsMax;
 std::int32_t Count;
 game_stl::Vector<Influence*> Influences;
 std::uint8_t pad210[0x50];
 void* Query;
 std::uint8_t pad268[0x28];
 std::uint8_t Dirty;
 std::uint8_t pad291[0x3b];
 std::uint8_t Stopped;
};
static_assert(offsetof(ParticleSystem,Particles)==0xc8);
static_assert(offsetof(ParticleSystem,Free)==0xd0);
static_assert(offsetof(ParticleSystem,ActiveCount)==0xf8);
static_assert(offsetof(ParticleSystem,Owner)==0x100);
static_assert(offsetof(ParticleSystem,Disabled)==0x108);
static_assert(offsetof(ParticleSystem,Age)==0x10c);
static_assert(offsetof(ParticleSystem,Config)==0x118);
static_assert(offsetof(ParticleSystem,LastEmission)==0x120);
static_assert(offsetof(ParticleSystem,Emissions)==0x124);
static_assert(offsetof(ParticleSystem,Transform)==0x158);
static_assert(offsetof(ParticleSystem,Motion)==0x188);
static_assert(offsetof(ParticleSystem,Complete)==0x194);
static_assert(offsetof(ParticleSystem,ChildPrevious)==0x198);
static_assert(offsetof(ParticleSystem,ChildPosition)==0x1a4);
static_assert(offsetof(ParticleSystem,Blend)==0x1b0);
static_assert(offsetof(ParticleSystem,Step)==0x1b4);
static_assert(offsetof(ParticleSystem,ChildDelta)==0x1b8);
static_assert(offsetof(ParticleSystem,UpdatingChild)==0x1bc);
static_assert(offsetof(ParticleSystem,Paused)==0x1bd);
static_assert(offsetof(ParticleSystem,InitialEmission)==0x1c0);
static_assert(offsetof(ParticleSystem,QueryCenter)==0x1c4);
static_assert(offsetof(ParticleSystem,QueryExtent)==0x1d0);
static_assert(offsetof(ParticleSystem,BoundsMin)==0x1dc);
static_assert(offsetof(ParticleSystem,BoundsMax)==0x1e8);
static_assert(offsetof(ParticleSystem,Count)==0x1f4);
static_assert(offsetof(ParticleSystem,Influences)==0x1f8);
static_assert(offsetof(ParticleSystem,Query)==0x260);
static_assert(offsetof(ParticleSystem,Dirty)==0x290);
static_assert(offsetof(ParticleSystem,Stopped)==0x2cc);

void Push_Word(game_stl::Vector<std::uint16_t>& v,std::uint16_t value){if(v.Last==v.End)leaf::Insert_Word_Reallocate_TD(&v,v.Last,&value);else *v.Last++=value;}
void Reserve_Words(game_stl::Vector<std::uint16_t>& v,std::int32_t count){if(count){const auto capacity=static_cast<std::uint64_t>(static_cast<std::int64_t>(count));foundation::Reserve_Words_As<std::uint16_t*>(&v,capacity);}}
void Prefetch(const void* p){leaf::Prefetch_If_Enabled_RX(p);}
float Sse_Min(float a,float b);
float Sse_Max(float a,float b);
bool Alive(const Particle& p){return (std::bit_cast<std::uint32_t>(p.Age)&0x80000000U)==0;}
void Refresh_Transform(ParticleSystem* s,float blend){Mat34 buffer;auto* t=static_cast<Mat34*>(leaf::Interpolate_Particle_Transform_NO(s->Owner,&buffer,blend));s->Transform=*t;auto* o=s->Owner;s->Motion={o->MotionB.X+o->MotionA.X,o->MotionB.Y+o->MotionA.Y,o->MotionB.Z+o->MotionA.Z};}
bool Visible_Owner(ParticleOwner* o){return !o->Hidden||*engine::graphics::Particle_Override_Field()!=0;}
Vec3 Transform_Vector(const Mat34& m,Vec3 v){return {v.Y*m.M[0][1]+v.X*m.M[0][0]+v.Z*m.M[0][2],v.X*m.M[1][0]+v.Y*m.M[1][1]+v.Z*m.M[1][2],v.X*m.M[2][0]+v.Y*m.M[2][1]+v.Z*m.M[2][2]};}
Vec3 Transform_Acceleration(const Mat34& m,Vec3 v){return {v.Y*m.M[0][1]+v.X*m.M[0][0]+v.Z*m.M[0][2],v.Y*m.M[1][1]+v.X*m.M[1][0]+v.Z*m.M[1][2],v.Y*m.M[2][1]+v.X*m.M[2][0]+v.Z*m.M[2][2]};}
Vec3 Transform_Single_Velocity(const Mat34& m,Vec3 v){auto result=Transform_Vector(m,v);result.Z=v.Y*m.M[2][1]+v.X*m.M[2][0]+v.Z*m.M[2][2];return result;}
Vec3 Transform_Position(const Mat34& m,Vec3 v){return {v.X*m.M[0][0]+v.Y*m.M[0][1]+v.Z*m.M[0][2]+m.M[0][3],v.X*m.M[1][0]+v.Y*m.M[1][1]+v.Z*m.M[1][2]+m.M[1][3],v.Y*m.M[2][1]+v.X*m.M[2][0]+v.Z*m.M[2][2]+m.M[2][3]};}
float Particle_Radius(ParticleSystem* s,std::int32_t index){return engine::graphics::Sample_Particle_Size(s,index);}
}
namespace leaf {
void Retire_Particle_VR(void* self,std::int32_t index){
 auto* s=static_cast<ParticleSystem*>(self);auto* p=&s->Particles[index];Push_Word(s->Free,static_cast<std::uint16_t>(index));--s->ActiveCount;p->Delta=0;p->Age=-1;
 engine::graphics::particle_slots::Index::Mark(s->Particles,index,false);
 auto* child=s->Config->DeathChild;
 if(child&&(s->Owner->ChildFlags&1)&&child->Burst){auto* next=static_cast<ParticleSystem*>(Find_Holder_Index_By_Id(s->Owner,child->Id,nullptr));if(Visible_Owner(next->Owner)){Refresh_Transform(next,1);next->Disabled=0;next->ChildPosition=p->Position;next->LastEmission=-1;next->Age=0;Update_Particle_System_VR(next,next->Step);next->ChildPosition={0,0,0};next->Disabled=1;}}
}
REIMPL_REPLACE(0x14016a7d0,leaf::Retire_Particle_VR);
static void Integrate_Legacy(ParticleSystem* s,float delta){
 game_stl::Vector<std::uint16_t> indices{};Reserve_Words(indices,s->Count);
 // Keep the original live loop for child bursts. They can re-enter
 // emitter processing, change storage or switch integration modes.
 const engine::graphics::particle_slots::Index slots(s->Particles,s->Config->DeathChild ? 0 : s->Count);
 auto advance = [&](std::int16_t i) {
  if(!Alive(s->Particles[i]))return;if(static_cast<std::int32_t>(i)+2<s->Count)Prefetch(&s->Particles[static_cast<std::int32_t>(i)+2].Age);
  s->Particles[i].Age=delta+s->Particles[i].Age;s->Particles[i].Delta=delta;
  if(s->Particles[i].Lifetime>s->Particles[i].Age)Push_Word(indices,static_cast<std::uint16_t>(i));else Retire_Particle_VR(s,i);
 };
 if(slots) {
  const unsigned n=s->Count;
  for(unsigned i=0;i<n;++i) {
   i=slots.Next<false>(i,n,[&](unsigned j){return s->Particles[j].Age;});
   if(i==n)break;
   advance(static_cast<std::int16_t>(i));
  }
 } else {
  for(std::int16_t i=0;i<static_cast<std::int16_t>(s->Count);i=static_cast<std::int16_t>(i+1))advance(i);
 }
 const auto count=static_cast<std::uint32_t>(indices.Last-indices.First);
 if(s->Config->IntegrationMode!=0){for(std::uint32_t i=0;i<count;++i){const auto index=static_cast<std::int16_t>(indices.First[i]);if(!s->Particles[index].Handled)reimpl::original<void(*)(void*,std::int32_t,float)>(0x140167350)(s,index,delta);}}
 else if(!s->Config->Physics)Integrate_Particle_Batch_VR(s,&indices,delta);
 else for(std::uint32_t i=0;i<count;++i){const auto index=static_cast<std::int16_t>(indices.First[i]);auto* p=&s->Particles[index];if(!Alive(*p))continue;
  // UCOMISS/JNE treats unordered as the zero branch.
  if(p->Age==0||std::isnan(p->Age)){p->Delta=delta;p->Age=p->Age+delta;}
  if(!s->Config->IntegrationMode)Integrate_Particle_VR(s,index,delta);else if(!p->Handled)reimpl::original<void(*)(void*,std::int32_t,float)>(0x140167350)(s,index,delta);
 }
 if(indices.First)game_stl::Free_Storage(&indices);
}
namespace {
namespace stream = engine::graphics::particle_stream;

// Only run this kernel when the live traversal cannot trigger another
// emitter, change its storage or enter a pose callback. Each record is
// independent until the ordered min/max and free-list reductions.
bool Can_Stream(const ParticleSystem& s) {
    const auto& c=*s.Config;
    return s.Count>0 && s.Count<=32767 && !c.IntegrationMode && !c.Physics &&
        !c.DeathChild && !c.TrailChild && s.Owner && !c.LocalCoordinates &&
        (!s.Owner->Model || (c.RadialForce<0.01f && c.RadialForce> -0.01f));
}

template<class Retire>
void Stream_Particles(ParticleSystem& s,float delta,Retire retire) {
    const auto& c=*s.Config;
    const auto a=c.Acceleration;
    const bool accelerate=c.Gravity>=0.01f || !(c.Gravity> -0.01f) ||
        a.X*a.X+a.Y*a.Y+a.Z*a.Z>0.01f;
    Vec3 force=a;
    if (accelerate) {
        if (s.Owner->Model && c.LocalAcceleration) force=Transform_Acceleration(s.Transform,a);
        force.Z-=c.Gravity;
    }
    auto low=s.BoundsMin,high=s.BoundsMax;
    const engine::graphics::particle_slots::Index slots(s.Particles,s.Count);
    const unsigned n=s.Count;
    for (unsigned i=0;i<n;++i) {
        if (slots) {
            i=slots.Next<false>(i,n,[&](unsigned j){return s.Particles[j].Age;});
            if (i==n) break;
        }
        auto& p=s.Particles[i];
        if (!Alive(p)) continue;
        p.Age=delta+p.Age;
        p.Delta=delta;
        if (!(p.Lifetime>p.Age)) {
            retire(i);
            continue;
        }
        if (accelerate) {
            p.Velocity.X=force.X*delta+p.Velocity.X;
            p.Velocity.Y=force.Y*delta+p.Velocity.Y;
            p.Velocity.Z=force.Z*delta+p.Velocity.Z;
        }
        p.Previous=p.Position;
        auto& v=p.CombinedVelocity;
        v={p.Velocity.X+p.Drift.X,p.Drift.Y+p.Velocity.Y,p.Drift.Z+p.Velocity.Z};
        if (c.InheritMotion) {
            v.X=c.MotionFactor*s.Motion.X+v.X;
            v.Y=s.Motion.Y*c.MotionFactor+v.Y;
            v.Z=s.Motion.Z*c.MotionFactor+v.Z;
        }
        p.Position.X=delta*v.X+p.Position.X;
        p.Position.Y=v.Y*delta+p.Position.Y;
        p.Position.Z=v.Z*delta+p.Position.Z;
        const float r=Particle_Radius(&s,i);
        low.X=Sse_Min(p.Position.X-r,low.X);
        low.Y=Sse_Min(p.Position.Y-r,low.Y);
        low.Z=Sse_Min(p.Position.Z-r,low.Z);
        high.X=Sse_Max(r+p.Position.X,high.X);
        high.Y=Sse_Max(r+p.Position.Y,high.Y);
        high.Z=Sse_Max(p.Position.Z+r,high.Z);
    }
    s.BoundsMin=low;
    s.BoundsMax=high;
}

// Verify against the live multipass operation. The private dense copy
// deliberately visits even the reset slots. It never touches the live slot
// index, calls a child, allocates a game vector or advances a random stream.
void Verify_Stream(ParticleSystem& s,float delta) {
    struct Scratch {
        Particle records[32767];
        std::uint16_t deaths[32767];
    };
    static thread_local std::unique_ptr<Scratch> scratch;
    if (!scratch) scratch.reset(new Scratch);
    ParticleSystem copy;
    std::memcpy(&copy,&s,sizeof copy);
    copy.Particles=scratch->records;
    const auto bytes=sizeof(Particle)*s.Count;
    std::memcpy(copy.Particles,s.Particles,bytes);
    unsigned deaths=0;
    Stream_Particles(copy,delta,[&](unsigned i) {
        scratch->deaths[deaths++]=static_cast<std::uint16_t>(i);
        --copy.ActiveCount;
        copy.Particles[i].Delta=0;
        copy.Particles[i].Age=-1;
    });
    const auto before=s.Free.First ? s.Free.size() : 0;
    Integrate_Legacy(&s,delta);
    const auto after=s.Free.First ? s.Free.size() : 0;
    if (copy.ActiveCount!=s.ActiveCount || after!=before+deaths ||
        (deaths && std::memcmp(s.Free.First+before,scratch->deaths,deaths*sizeof(std::uint16_t))) ||
        std::memcmp(copy.Particles,s.Particles,bytes) ||
        std::memcmp(&copy.BoundsMin,&s.BoundsMin,sizeof(Vec3)) ||
        std::memcmp(&copy.BoundsMax,&s.BoundsMax,sizeof(Vec3))) {
        std::fprintf(stderr,"Fork particle stream mismatch=1 capacity=%d active=%d deaths=%u\n",
                     s.Count,s.ActiveCount,deaths);
        std::fflush(stderr);
        std::abort();
    }
    ++stream::totals.checked;
}
}
void Age_And_Integrate_Particles_VR(void* self,float delta) {
    auto& s=*static_cast<ParticleSystem*>(self);
    const float bound=std::bit_cast<float>(std::uint32_t{0x5d5e0b6b});
    s.BoundsMin={bound,bound,bound};
    s.BoundsMax={-bound,-bound,-bound};
    const auto mode=stream::Setting();
    if (mode==stream::Mode::Original || !Can_Stream(s)) {
        if (mode!=stream::Mode::Original) ++stream::totals.fallback;
        return Integrate_Legacy(&s,delta);
    }
    const auto before=s.ActiveCount;
    using Clock=std::chrono::steady_clock;
    const bool profile=mode==stream::Mode::Profile || mode==stream::Mode::Reference;
    const auto start=profile ? Clock::now() : Clock::time_point{};
    if (mode==stream::Mode::Reference) Integrate_Legacy(&s,delta);
    else if (mode==stream::Mode::Verify) Verify_Stream(s,delta);
    else Stream_Particles(s,delta,[&](unsigned i){Retire_Particle_VR(&s,i);});
    if (profile) stream::totals.ns+=std::chrono::duration_cast<std::chrono::nanoseconds>(Clock::now()-start).count();
    ++stream::totals.batches;
    stream::totals.survivors+=s.ActiveCount;
    stream::totals.retired+=before-s.ActiveCount;
    stream::totals.capacity+=s.Count;
}
REIMPL_REPLACE(0x140166020,leaf::Age_And_Integrate_Particles_VR);
void Update_Particle_System_VR(void* self,float delta){
 auto* s=static_cast<ParticleSystem*>(self);
 if(!s->Paused){s->Age=delta+s->Age;if(s->Age>14400)s->Age=0;}
 Refresh_Transform(s,1);s->Blend=1;
 if(s->Config->QueryInfluences){if(s->Influences.Last!=s->Influences.First)s->Influences.Last=s->Influences.First;if(s->Query){const auto v=s->QueryExtent;Collect_Overlapping_Spheres_TU(s->Query,&s->QueryCenter.X,std::sqrt(v.X*v.X+v.Y*v.Y+v.Z*v.Z),&s->Influences);}}
 // COMISS/JAE resets a NaN age just like a negative age.
 if(!(s->Age>=0))s->Age=0;const float age=s->Age-s->Config->Delay;auto* config=s->Config;
 if(!s->Paused){if(!s->ActiveCount){if(config->Continuous&&!s->Stopped)Advance_Particles_KV(s,delta);}else if(config->Continuous)Advance_Particles_KV(s,delta);else Age_And_Integrate_Particles_VR(s,delta);
  config=s->Config;if(config->Continuous&&s->Dirty)return;}
 if(Visible_Owner(s->Owner)&&!s->Paused&&config->SuppressVisible)return;
 if(config->Burst&&s->Emissions>=config->EmissionLimit&&config->EmissionLimit)return;
 float last=s->LastEmission;
 // UCOMISS/JE includes unordered here.
 if(last==-1||std::isnan(last)){
  if(!s->Stopped&&!s->Disabled&&!(config->Delay>s->Age)){Refresh_Transform(s,1);Emit_Particles_VR(s,age);++s->Emissions;config=s->Config;s->LastEmission=0;}
  if(s->Emissions==config->EmissionLimit)s->Complete=1;
 }else if(age-last>config->Interval){
  last=last+config->Interval;
  // COMISS/JA and JBE make unordered loop bounds enter/continue.
  while(!(last>age)){
   const float elapsed=age-last;
   if(!(elapsed>=config->MaxSpawnAge)){
    const float blend=(delta-elapsed)/delta;Refresh_Transform(s,blend);s->Blend=blend;
    if(!s->Disabled&&!s->Stopped){Emit_Particles_VR(s,elapsed);++s->Emissions;}
    config=s->Config;if(s->Emissions==config->EmissionLimit)s->Complete=1;s->LastEmission=last;
   }
   last=last+config->Interval;
  }
 }
}
REIMPL_REPLACE(0x1401640d0,leaf::Update_Particle_System_VR);
}
namespace {
void Advance_New_Particle(ParticleSystem* s,std::int32_t index,float delta){auto* p=&s->Particles[index];if(!Alive(*p))return;if(p->Age==0||std::isnan(p->Age)){p->Delta=delta;p->Age=p->Age+delta;}if(!s->Config->IntegrationMode)leaf::Integrate_Particle_VR(s,index,delta);else if(!p->Handled)reimpl::original<void(*)(void*,std::int32_t,float)>(0x140167350)(s,index,delta);}
}
namespace leaf {
void Emit_Particles_VR(void* self,float delta){
 auto* s=static_cast<ParticleSystem*>(self);if(s->Disabled||s->Stopped||s->Free.First==s->Free.Last)return;
 const float probability=*static_cast<float*>(Select_Slot_Address_By_Index_Entry(s->Owner,0));auto* config=s->Config;
 if(config->Continuous){
  for(std::int32_t i=0;i<s->Count;++i)Initialize_Particle_TF(s,i,0);Resize_Zero_Words_UB(&s->Free,0);Advance_Particles_KV(s,delta);
  if(s->Config->Continuous){float fraction=*static_cast<float*>(Select_Slot_Address_By_Index_Entry(s->Owner,0));if(!(fraction>=0))fraction=0;else if(!(fraction<1))fraction=1;
   float value=static_cast<float>(s->Count)*fraction;auto rounded=_mm_cvttss_si32(_mm_set_ss(value));if(rounded!=INT32_MIN&&static_cast<float>(rounded)!=value){rounded+=std::signbit(value)?0:1;value=static_cast<float>(rounded);}const auto difference=static_cast<std::int32_t>(static_cast<std::uint32_t>(_mm_cvttss_si32(_mm_set_ss(value)))-static_cast<std::uint32_t>(s->ActiveCount));std::int32_t changed=0,active=0;
   if(difference>0){for(std::int32_t i=0;i<s->Count&&changed<difference;++i)if(!s->Particles[i].EmitsChild){s->Particles[i].EmitsChild=1;++changed;if(!(0>s->Particles[i].Age))++active;}}
   else if(difference<0){for(std::int32_t i=0;i<s->Count&&changed<-difference;++i)if(s->Particles[i].EmitsChild){s->Particles[i].EmitsChild=0;++changed;if(!(0>s->Particles[i].Age))--active;}}
   s->ActiveCount+=active;
  }s->Dirty=1;return;
 }
 if(config->EmissionMode==3){
  if(!s->Owner->Model)return;void* modelId=nullptr;Resolve_Model_Id_OU(s->Owner->Model,&modelId);std::int32_t meshCount=modelId?Get_Texture_Field_SE(modelId):1;
  std::int32_t attempts=meshCount;if(s->Config->Burst)attempts=static_cast<std::int32_t>(static_cast<std::uint32_t>(attempts)*static_cast<std::uint32_t>(s->Config->BurstCount));
  const auto freeCount=static_cast<std::int32_t>(s->Free.Last-s->Free.First);const auto desired=_mm_cvttss_si32(_mm_set_ss(static_cast<float>(attempts)*probability));const auto count=std::min(desired,freeCount);if(count<=0)return;
  game_stl::Vector<std::uint16_t> meshes{};Reserve_Words(meshes,meshCount);for(std::int32_t i=0;i<meshCount;++i)Push_Word(meshes,static_cast<std::uint16_t>(i));
  // MSVC shuffle's rejection sampler uses rand()'s 15-bit range exactly.
  std::uint64_t bits=64,mask=~std::uint64_t{0};do{--bits;mask>>=1;}while(mask>0x7fff);
  for(auto* current=meshes.First+(meshes.First!=meshes.Last?1:0);current!=meshes.Last;++current){const auto index=static_cast<std::uint64_t>(current-meshes.First);const auto range=index+1;std::uint64_t sample,maximum;
   do{sample=0;maximum=0;if(index)do{std::uint32_t draw;do{draw=foundation::Crt_Random();}while(draw>mask);sample=(sample<<bits)|draw;maximum=(maximum<<bits)|mask;}while(maximum<index);}while(sample/range>=maximum/range&&maximum%range!=index);
   const auto other=sample%range;if(other!=index)std::swap(*current,meshes.First[other]);
  }
  std::int32_t mesh=0;for(std::int32_t i=0;i<count;++i){if(s->Free.First==s->Free.Last)break;const auto index=static_cast<std::int16_t>(*--s->Free.Last);Initialize_Particle_TF(s,index,static_cast<std::int16_t>(meshes.First[mesh]));Advance_New_Particle(s,index,delta);mesh=(mesh+1)%meshCount;}
  if(meshes.First)game_stl::Free_Storage(&meshes);
 }else{
  std::int32_t count=1;if(config->Burst){count=config->BurstCount;if(count<1)return;}
  for(std::int32_t i=0;i<count;++i){if(s->Free.First==s->Free.Last)return;
   // COMISS/JAE rejects ordered >=; unordered takes the emission path.
   if(!(foundation::random_range(foundation::Free_Random_State_Field<std::uint32_t>(),0,1)>=probability)){const auto index=static_cast<std::int16_t>(*--s->Free.Last);Initialize_Particle_TF(s,index,0);Advance_New_Particle(s,index,delta);}
  }
 }
}
REIMPL_REPLACE(0x1401655f0,leaf::Emit_Particles_VR);
}
namespace {
float Sse_Min(float a,float b){return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(a),_mm_set_ss(b)));}
float Sse_Max(float a,float b){return _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(a),_mm_set_ss(b)));}
Mat34 Bounds_Transform(ParticleSystem* s){Mat34 matrix=s->Transform;if(s->Owner->Model){
 // alHModel slot 12, 0x14013f890: RCX receiver only, returns self+0x38 in RAX.
 // Receiver is the owner model also passed to Resolve_Model_Id_OU (0x14013c870).
 matrix=*Slot<const Mat34*(*)(void*)>(s->Owner->Model,12)(s->Owner->Model);
 }return matrix;}
void Trail_Particle(ParticleSystem* s,Particle* p,Vec3 previous,float delta){
 if(!p->EmitsChild)return;auto* child=s->Config->TrailChild;if(!child||child->Burst)return;
 auto* next=static_cast<ParticleSystem*>(leaf::Find_Holder_Index_By_Id(s->Owner,child->Id,nullptr));
 if(!Visible_Owner(next->Owner))return;next->ChildPrevious=previous;next->ChildPosition=p->Position;next->LastEmission=next->InitialEmission;next->ChildDelta=delta;
 if(next->Owner->ChildFlags&2){next->UpdatingChild=1;leaf::Update_Particle_System_VR(next,next->Step);next->UpdatingChild=0;}
}
}
namespace leaf {
void Integrate_Particle_VR(void* self,std::int32_t index,float delta){
 auto* s=static_cast<ParticleSystem*>(self);auto* config=s->Config;auto* p=&s->Particles[index];Vec3 force=config->Acceleration;force.Z=force.Z-config->Gravity;
 if(s->Owner&&s->Owner->Model){if(config->LocalAcceleration){force=Transform_Acceleration(s->Transform,config->Acceleration);force.Z=force.Z-config->Gravity;}
  Vec3 radial{p->Position.X-s->Transform.M[0][3],p->Position.Y-s->Transform.M[1][3],p->Position.Z-s->Transform.M[2][3]};const float magnitude=config->RadialForce;
  if(magnitude!=0&&!std::isnan(magnitude)&&((radial.X!=0&&!std::isnan(radial.X))||(radial.Y!=0&&!std::isnan(radial.Y))||(radial.Z!=0&&!std::isnan(radial.Z)))){Normalize_Vector3_Fast_BP(&radial);force.X=force.X+radial.X*magnitude;force.Y=force.Y+radial.Y*magnitude;force.Z=force.Z+radial.Z*magnitude;}
 }
 p->Velocity.X=force.X*delta+p->Velocity.X;p->Velocity.Y=force.Y*delta+p->Velocity.Y;p->Velocity.Z=force.Z*delta+p->Velocity.Z;
 config=s->Config;
 if(config->Physics){auto* o=s->Owner;p->Velocity.Y=o->Acceleration.Y*delta*0.5f+p->Velocity.Y;p->Velocity.Z=o->Acceleration.Z*delta*0.5f+p->Velocity.Z;p->Velocity.X=delta*o->Acceleration.X*0.5f+p->Velocity.X;config=s->Config;}
 const Vec3 previous=p->Position;Vec3 combined{p->Drift.X+p->Velocity.X,p->Velocity.Y+p->Drift.Y,p->Velocity.Z+p->Drift.Z};
 if(config->InheritMotion){const float factor=config->MotionFactor;combined.X=factor*s->Motion.X+combined.X;combined.Y=factor*s->Motion.Y+combined.Y;combined.Z=factor*s->Motion.Z+combined.Z;}
 if(config->LocalCoordinates){Mat34 inverse;Invert_Uniform_Scale_Transform_BW(&s->Transform,&inverse);combined=Transform_Single_Velocity(inverse,combined);config=s->Config;}
 if(config->Physics&&config->QueryInfluences&&s->Query){auto** first=s->Influences.First;const auto count=static_cast<std::uint64_t>(s->Influences.Last-first);
  for(std::uint32_t i=0;i<count;++i){auto* f=first[i];Vec3 relative{previous.X-f->Position.X,previous.Y-f->Position.Y,previous.Z-f->Position.Z};float weight=std::sqrt(relative.Y*relative.Y+relative.X*relative.X+relative.Z*relative.Z)*(1.0f/f->Radius);
   if(weight>=1.0f)weight=1;
   else{Normalize_Vector3_Fast_BP(&relative);Vec3 direction=f->Direction;Normalize_Vector3_Fast_BP(&direction);const float dot=direction.Y*relative.Y+direction.X*relative.X+direction.Z*relative.Z;float cone=(dot+1)*0.5f;if(!(f->Cone>0))cone=(dot+1)*-0.5f;if(cone>f->Cone)weight=1;}
   const float strength=f->Strength;const float absolute=std::fabs(weight-0.5f);weight=1-(absolute+absolute);combined.X=combined.X+strength*f->Direction.X*weight;combined.Y=combined.Y+strength*f->Direction.Y*weight;combined.Z=combined.Z+strength*f->Direction.Z*weight;
  }
 }
 p->CombinedVelocity=combined;p->Position.X=combined.X*delta+p->Position.X;p->Position.Y=combined.Y*delta+p->Position.Y;p->Position.Z=combined.Z*delta+p->Position.Z;
 if(s->Config->LocalCoordinates){const auto matrix=Bounds_Transform(s);const auto position=Transform_Position(matrix,p->Position);s->BoundsMin.X=Sse_Min(position.X,s->BoundsMin.X);s->BoundsMin.Y=Sse_Min(position.Y,s->BoundsMin.Y);s->BoundsMin.Z=Sse_Min(s->BoundsMin.Z,position.Z);s->BoundsMax.X=Sse_Max(position.X,s->BoundsMax.X);s->BoundsMax.Y=Sse_Max(s->BoundsMax.Y,position.Y);s->BoundsMax.Z=Sse_Max(position.Z,s->BoundsMax.Z);}
 else{s->BoundsMin.X=Sse_Min(s->BoundsMin.X,p->Position.X);s->BoundsMin.Y=Sse_Min(p->Position.Y,s->BoundsMin.Y);s->BoundsMin.Z=Sse_Min(s->BoundsMin.Z,p->Position.Z);s->BoundsMax.X=Sse_Max(p->Position.X,s->BoundsMax.X);s->BoundsMax.Y=Sse_Max(p->Position.Y,s->BoundsMax.Y);s->BoundsMax.Z=Sse_Max(p->Position.Z,s->BoundsMax.Z);}
 const float radius=Particle_Radius(s,index);s->BoundsMin.X=s->BoundsMin.X-radius;s->BoundsMin.Y=s->BoundsMin.Y-radius;s->BoundsMax.Z=radius+s->BoundsMax.Z;s->BoundsMin.Z=s->BoundsMin.Z-radius;s->BoundsMax.Y=radius+s->BoundsMax.Y;s->BoundsMax.X=radius+s->BoundsMax.X;
 if(Visible_Owner(s->Owner))Trail_Particle(s,p,previous,delta);
}
REIMPL_REPLACE(0x1401676a0,leaf::Integrate_Particle_VR);
void Integrate_Particle_Batch_VR(void* self,void* indices,float delta){
 auto* s=static_cast<ParticleSystem*>(self);auto* list=static_cast<game_stl::Vector<std::uint16_t>*>(indices);const auto count=static_cast<std::uint32_t>(list->Last-list->First);auto* config=s->Config;
 // Each pass prefetches the next particle before touching the current one.
 auto pass=[&](auto operation){for(std::uint32_t i=0;i<count;++i){const auto index=static_cast<std::int16_t>(list->First[i]);if(i+1<count)Prefetch(&s->Particles[static_cast<std::int16_t>(list->First[i+1])]);operation(index);}};
 const float gravity=config->Gravity;const auto acceleration=config->Acceleration;
 if(gravity>=0.01f||!(gravity> -0.01f)||acceleration.X*acceleration.X+acceleration.Y*acceleration.Y+acceleration.Z*acceleration.Z>0.01f){
  Vec3 force=acceleration;force.Z=force.Z-gravity;
  bool radial=false;Vec3 origin{};
  if(s->Owner&&s->Owner->Model){if(config->LocalAcceleration){force=Transform_Acceleration(s->Transform,acceleration);force.Z=force.Z-gravity;}radial=config->RadialForce>=0.01f||!(config->RadialForce> -0.01f);if(radial)origin={s->Transform.M[0][3],s->Transform.M[1][3],s->Transform.M[2][3]};}
  pass([&](std::int32_t index){auto* p=&s->Particles[index];Vec3 current=force;
   if(radial){Vec3 direction{p->Position.X-origin.X,p->Position.Y-origin.Y,p->Position.Z-origin.Z};const float squared=direction.Y*direction.Y+direction.X*direction.X+direction.Z*direction.Z;
    if(squared>0){const float half=squared*0.5f;const auto bits=static_cast<std::int32_t>(0x5f375a86-(std::bit_cast<std::int32_t>(squared)>>1));float inv=std::bit_cast<float>(bits);inv=(1.5f-half*inv*inv)*inv;inv=(1.5f-inv*half*inv)*inv;direction.X=direction.X*inv;direction.Y=direction.Y*inv;direction.Z=direction.Z*inv;}
    const float magnitude=s->Config->RadialForce;current={magnitude*direction.X+force.X,magnitude*direction.Y+force.Y,magnitude*direction.Z+force.Z};
   }
   p->Velocity.X=current.X*delta+p->Velocity.X;p->Velocity.Y=current.Y*delta+p->Velocity.Y;p->Velocity.Z=current.Z*delta+p->Velocity.Z;
  });
 }
 pass([&](std::int32_t index){auto* p=&s->Particles[index];p->Previous=p->Position;p->CombinedVelocity.X=p->Velocity.X+p->Drift.X;p->CombinedVelocity.Y=p->Drift.Y+p->Velocity.Y;p->CombinedVelocity.Z=p->Drift.Z+p->Velocity.Z;});
 config=s->Config;if(config->InheritMotion)pass([&](std::int32_t index){auto* p=&s->Particles[index];const float factor=s->Config->MotionFactor;p->CombinedVelocity.X=factor*s->Motion.X+p->CombinedVelocity.X;p->CombinedVelocity.Y=s->Motion.Y*factor+p->CombinedVelocity.Y;p->CombinedVelocity.Z=s->Motion.Z*factor+p->CombinedVelocity.Z;});
 config=s->Config;if(config->LocalCoordinates){Mat34 inverse;Invert_Uniform_Scale_Transform_BW(&s->Transform,&inverse);pass([&](std::int32_t index){auto* p=&s->Particles[index];p->CombinedVelocity=Transform_Vector(inverse,p->CombinedVelocity);});}
 pass([&](std::int32_t index){auto* p=&s->Particles[index];p->Position.X=delta*p->CombinedVelocity.X+p->Position.X;p->Position.Y=p->CombinedVelocity.Y*delta+p->Position.Y;p->Position.Z=p->CombinedVelocity.Z*delta+p->Position.Z;});
 if(!s->Config->LocalCoordinates){pass([&](std::int32_t index){const float radius=Particle_Radius(s,index);auto* p=&s->Particles[index];s->BoundsMin.Y=Sse_Min(p->Position.Y-radius,s->BoundsMin.Y);s->BoundsMin.Z=Sse_Min(p->Position.Z-radius,s->BoundsMin.Z);s->BoundsMin.X=Sse_Min(p->Position.X-radius,s->BoundsMin.X);p=&s->Particles[index];s->BoundsMax.Y=Sse_Max(radius+p->Position.Y,s->BoundsMax.Y);s->BoundsMax.X=Sse_Max(radius+p->Position.X,s->BoundsMax.X);s->BoundsMax.Z=Sse_Max(p->Position.Z+radius,s->BoundsMax.Z);});}
 else{const Mat34 matrix=Bounds_Transform(s);pass([&](std::int32_t index){const Vec3 position=Transform_Position(matrix,s->Particles[index].Position);const float radius=Particle_Radius(s,index);s->BoundsMin.X=Sse_Min(position.X-radius,s->BoundsMin.X);s->BoundsMin.Y=Sse_Min(position.Y-radius,s->BoundsMin.Y);s->BoundsMin.Z=Sse_Min(position.Z-radius,s->BoundsMin.Z);s->BoundsMax.X=Sse_Max(radius+position.X,s->BoundsMax.X);s->BoundsMax.Z=Sse_Max(radius+position.Z,s->BoundsMax.Z);s->BoundsMax.Y=Sse_Max(radius+position.Y,s->BoundsMax.Y);});}
 if(Visible_Owner(s->Owner))pass([&](std::int32_t index){auto* p=&s->Particles[index];if(!p->EmitsChild)return;auto* child=s->Config->TrailChild;if(!child||child->Burst)return;auto* next=static_cast<ParticleSystem*>(Find_Holder_Index_By_Id(s->Owner,child->Id,nullptr));p=&s->Particles[index];if(!Visible_Owner(next->Owner))return;next->ChildPrevious=p->Previous;next->ChildPosition=p->Position;next->LastEmission=next->InitialEmission;next->ChildDelta=delta;if(next->Owner->ChildFlags&2){next->UpdatingChild=1;Update_Particle_System_VR(next,next->Step);next->UpdatingChild=0;}});
}
REIMPL_REPLACE(0x140166350,leaf::Integrate_Particle_Batch_VR);
}
