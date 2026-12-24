#include "game/modes/mode_vectors.hpp"
#include "game/foundation/memory.hpp"
#include "game/ui/input_suspension.hpp"
#include "game/ui/command_bar_runtime.hpp"
#include "game/foundation/string_case.hpp"
// Original descriptive names unknown. See ORIGINAL_DISASM/PSEUDO and CALLERS_DISASM.
#include "leaf_api_ca.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bb/leaf_api_bb.hpp"
#include "game/leaf/leaf_p/leaf_api_p.hpp"
#include "game/gameobject/game_object.hpp"
#include "game/gameobject/go_a/go_a.hpp"
#include "game/gameobject/go_b/go_b.hpp"
#include "game/gameobject/go_c/go_c.hpp"
#include "game/chunk/chunk_writer.hpp"
#include "game/io/dynamic_vector.hpp"
#include <Windows.h>
#include <cstddef>
#include <cstring>
#include <map>
#include <string>
#include <vector>
#include <xmmintrin.h>
#include "game/statics/tiny_templates.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_cf/leaf_api_cf.hpp"
#include "game/leaf/leaf_pf/leaf_api_pf.hpp"
#include "game/leaf/leaf_rn/leaf_api_rn.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "game/leaf/leaf_vv/leaf_api_vv.hpp"
#include "game/leaf/leaf_zn/leaf_api_zn.hpp"
#include "game/leaf/leaf_zi/leaf_api_zi.hpp"
namespace game { std::uint32_t crc32_bytes(const void*,std::uint32_t,std::uint32_t) noexcept; }
namespace leaf {
namespace {
struct PendingGroup { std::uint8_t Pad00[0x32]; std::uint16_t State32; std::uint8_t Pad34[0xb4]; std::vector<void*>* Pending; };
static_assert(offsetof(PendingGroup,State32)==0x32); static_assert(offsetof(PendingGroup,Pending)==0xe8);
struct ProductionEntry { void* VTable; void* Type; float Weight; float Interval[2]; float SavedWeight; std::int32_t Count; };
static_assert(offsetof(ProductionEntry,Type)==8); static_assert(offsetof(ProductionEntry,Interval)==0x14);
struct ProductionSlots { std::uint64_t Prefix; DynamicVectorClass<ProductionEntry*> Slots[1]; };
static_assert(offsetof(ProductionSlots,Slots)==8); static_assert(sizeof(DynamicVectorClass<ProductionEntry*>)==0x18);
struct ProductionObject { std::uint8_t Pad00[0xd0]; ProductionSlots* Production; };
static_assert(offsetof(ProductionObject,Production)==0xd0);
struct BehaviorOwner { std::uint8_t Pad00[0x28]; void* Owner; };
static_assert(offsetof(BehaviorOwner,Owner)==0x28);
struct AggregateData { std::uint8_t Pad00[0x10]; void** Objects; std::int32_t Count; };
static_assert(offsetof(AggregateData,Objects)==0x10); static_assert(offsetof(AggregateData,Count)==0x18);
struct AggregateOwner { std::uint8_t Pad00[0x110]; AggregateData* Aggregate; };
static_assert(offsetof(AggregateOwner,Aggregate)==0x110);
struct ModalOwner { std::uint8_t Pad00[0x30]; void* Enabled; std::uint8_t Pad38[0x20]; std::uint8_t OwnPause, Counted, OwnFlag63, OwnFlag60; };
static_assert(offsetof(ModalOwner,Enabled)==0x30); static_assert(offsetof(ModalOwner,OwnPause)==0x58); static_assert(offsetof(ModalOwner,Counted)==0x59); static_assert(offsetof(ModalOwner,OwnFlag63)==0x5a); static_assert(offsetof(ModalOwner,OwnFlag60)==0x5b);
struct NameMap { void* VTable; std::map<std::uint32_t,void*> Names; };
static_assert(offsetof(NameMap,Names)==8);
struct LightConfiguration { std::uint8_t Pad00[0xd4]; std::int32_t Enabled; std::int32_t Chunk1[3]; std::uint32_t Chunk2[3]; float Intensity; std::int32_t Mode; };
static_assert(offsetof(LightConfiguration,Enabled)==0xd4); static_assert(offsetof(LightConfiguration,Chunk1)==0xd8); static_assert(offsetof(LightConfiguration,Chunk2)==0xe4); static_assert(offsetof(LightConfiguration,Intensity)==0xf0); static_assert(offsetof(LightConfiguration,Mode)==0xf4);
struct LightOwner { std::uint8_t Pad00[0x1a8]; void* Light; };
struct LightState { void* VTable; std::int32_t State; };
static_assert(offsetof(LightOwner,Light)==0x1a8); static_assert(offsetof(LightState,State)==8);
struct RefType { std::uint8_t Pad00[0x11c]; std::int32_t Id; };
struct TimedType { std::int32_t Kind; std::uint32_t Pad04; RefType* Type; float Interval[2]; std::int32_t Value18; };
static_assert(offsetof(TimedType,Type)==8); static_assert(offsetof(TimedType,Interval)==0x10); static_assert(offsetof(TimedType,Value18)==0x18);
struct GroupMembers { std::uint8_t Pad00[0x28]; std::vector<void*> Members; };
static_assert(offsetof(GroupMembers,Members)==0x28);
struct MembershipObject { std::uint8_t Pad00[0xa8]; void* Membership; };
struct MembershipData { std::uint8_t Pad00[0x1f0]; void* Group; };
static_assert(offsetof(MembershipObject,Membership)==0xa8); static_assert(offsetof(MembershipData,Group)==0x1f0);
struct ChildObjects { std::uint8_t Pad00[0xc8]; AggregateData* Children; };
static_assert(offsetof(ChildObjects,Children)==0xc8);
struct StoredName { std::uint8_t Pad00[0x120]; std::string Name; };
static_assert(offsetof(StoredName,Name)==0x120);
float Min_Second(float a,float b) { return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(a),_mm_set_ss(b))); }
float Max_Second(float a,float b) { return _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(a),_mm_set_ss(b))); }
}
void Finish_Pending_Group_CA(void* self) {
 auto* o=static_cast<PendingGroup*>(self); auto* list=o->Pending;
 if (!list || list->empty() || !(*list)[0]) leaf::Detach_Setup_Models_PF(self);
 else { void* first=(*list)[0]; o->Pending=static_cast<std::vector<void*>*>(leaf::Get_Key_Vector_UB(self,reinterpret_cast<std::uint64_t>(first)));
  for(std::int32_t i=0;i<static_cast<std::int32_t>(o->Pending->size());++i) gameobject::Set_Light_Effect_State(static_cast<GameObjectClass*>((*o->Pending)[i]),0);
  leaf::Set_Models_Disabled_VV(self,first,std::uint64_t{0}); }
 o->Pending=nullptr; o->State32=0;
}
REIMPL_REPLACE(0x1403bf660,Finish_Pending_Group_CA);
float Sum_Production_Intervals_CA(std::uintptr_t,void* object,std::int32_t index) {
 auto& slot=static_cast<ProductionObject*>(object)->Production->Slots[index];
 float total=0.0f;
 for(std::int32_t i=0;i<slot.ActiveCount;++i) { auto* entry=slot.Vector[i]; total+=i==0?Pair_Span_Over_Global_Divisor(entry->Interval):static_cast<float>(leaf::Slot2_Child_Or_Scaled_890(entry->Type,object)); }
 return total;
}
REIMPL_REPLACE(0x140401ba0,Sum_Production_Intervals_CA);
float Mean_Aggregate_Value_CA(void* self) {
 auto* group=static_cast<AggregateOwner*>(static_cast<BehaviorOwner*>(self)->Owner)->Aggregate;
 if(!group || group->Count==0) return 0.0f;
 const std::int32_t count=group->Count; float total=0.0f;
 for(std::int64_t i=0;i<count;++i) if(group->Objects[i]) total+=static_cast<float>(leaf::Get_Speed_Fraction_RN(group->Objects[i]));
 return total/static_cast<float>(count);
}
REIMPL_REPLACE(0x140405230,Mean_Aggregate_Value_CA);
std::uint32_t All_Collected_Object_Gates_CA(std::uintptr_t,void* object) {
 if(!object) return 0;
 DynamicVectorClass<void*> items{}; engine::modes::Install_Vector_Table(&items,engine::modes::Vector_Kind::Object_Pointers); items.IsAllocated=-1;
 leaf::Append_Contained_Objects_CF(object,&items,true);
 bool result=items.ActiveCount>0;
 for(std::int32_t i=0;i<items.ActiveCount;++i) if(items.Vector[i] && !(Get_Object_Gate(items.Vector[i])&0xff)) {result=false;break;}
 if(items.Vector) { if(items.IsAllocated) HeapFree(GetProcessHeap(),0,items.Vector); else foundation::Deallocate(items.Vector); }
 return result?1u:0u;
}
REIMPL_REPLACE(0x1404357d0,All_Collected_Object_Gates_CA);
void Set_Modal_Suspension_CA(void* self,bool enable) {
 auto* o=static_cast<ModalOwner*>(self); if(!o->Enabled)return;
 auto& pause=*engine::ui::Command_Bar_Field<std::uint8_t,0x2699>(); auto& mode=*engine::ui::Command_Bar_Field<std::uint8_t,0x269b>();
 auto& flag63=*engine::ui::Command_Bar_Field<std::uint8_t,0xe03>(); auto& flag60=*engine::ui::Command_Bar_Field<std::uint8_t,0xe00>(); auto& count=*engine::ui::Input_Disable_Count_Field<std::int32_t>();
 if(!enable) {
  if(o->Counted){o->Counted=0;const auto decremented=static_cast<std::int32_t>(static_cast<std::uint32_t>(count)-1u); count=decremented<0?0:decremented;}
  if(o->OwnPause){o->OwnPause=0;mode=0;pause=0;leaf::Refresh_Tactical_Viewport_ZN(engine::ui::Command_Bar(),true);/* 0x14001fa90: empty routine */}
  if(o->OwnFlag63){o->OwnFlag63=0;flag63=1;} if(o->OwnFlag60){o->OwnFlag60=0;flag60=1;}
 } else {
  if(!pause){mode=2;pause=1;/* 0x14001fa90: empty routine */o->OwnPause=1;}
  if(flag63){o->OwnFlag63=1;flag63=0;}if(flag60){o->OwnFlag60=1;flag60=0;}
  if(!o->Counted){o->Counted=1;count=static_cast<std::int32_t>(static_cast<std::uint32_t>(count)+1u);}
 }
}
REIMPL_REPLACE(0x14044afe0,Set_Modal_Suspension_CA);
void* Lookup_Uppercase_Name_CA(void* self,const std::string* name) {
 auto* o=static_cast<NameMap*>(self); if(name->empty()||o->Names.empty())return nullptr;
 // The original uses an unchecked 272-byte local C string and locale _strupr.
 char text[272]; std::strcpy(text,name->c_str()); foundation::Uppercase(text);
 std::uint32_t crc=game::crc32_bytes(text,static_cast<std::uint32_t>(std::strlen(text)),0);
 auto it=o->Names.find(crc);return it==o->Names.end()?nullptr:it->second;
}
REIMPL_REPLACE(0x140479210,Lookup_Uppercase_Name_CA);
bool Apply_Light_Configuration_CA(void* self,void* object) {
 auto* o=static_cast<LightConfiguration*>(self); if(!object||!o->Enabled)return false;
 auto* light=static_cast<LightState*>(static_cast<LightOwner*>(object)->Light);if(light&&light->State)return false;
 auto* game=static_cast<GameObjectClass*>(object);gameobject::Set_Light_Effect_State(game,o->Enabled);
 gameobject::Set_Light_Effect_Chunk1(game,o->Chunk1); Copy_Vec3_To_Child_18(object,o->Chunk2);
 gameobject::Set_Light_Effect_Float_24(game,o->Intensity);gameobject::Set_Light_Effect_Value_2C(game,o->Mode);leaf::Ensure_Holder_And_Set_Ratio_Entry(object);return true;
}
REIMPL_REPLACE(0x14048e880,Apply_Light_Configuration_CA);
// Preserve the destination NaN payload of the original ADDSS.
__declspec(noinline) static float Add_Ordered_CA(float left,float right) {
 return _mm_cvtss_f32(_mm_add_ss(_mm_set_ss(left),_mm_set_ss(right)));
}
float Integrated_Ramp_CA(std::uintptr_t,float position,float rise,float fall) {
 const float end=1.0f-fall; const float scale=2.0f/((end+1.0f)-rise);
 // COMISS/JBE sends unordered inputs through the later interval branches.
 if(rise>position)return ((scale*position)*position)/(rise*2.0f);
 float value=(scale*rise)/2.0f;
 if(end>position)return value+(position-rise)*scale;
 value=Add_Ordered_CA(value,(end-rise)*scale);
 float tail=position-(position*position)/2.0f;tail=tail-end;tail=tail+(end*end)/2.0f;tail=tail*scale;tail=tail/(1.0f-end);return Add_Ordered_CA(value,tail);
}
REIMPL_REPLACE(0x14049bb40,Integrated_Ramp_CA);
bool Save_Timed_Type_CA(void* self,ChunkWriterClass* writer) {
 if(!writer)return false; auto* o=static_cast<TimedType*>(self);const std::int32_t id=o->Type?o->Type->Id:0;
 bool ok=writer->Begin_Chunk(0);ok&=writer->Begin_Micro_Chunk(0);ok&=writer->Write(&o->Kind,4,nullptr);ok&=writer->End_Micro_Chunk();
 ok&=writer->Begin_Micro_Chunk(1);ok&=writer->Write(&id,4,nullptr);ok&=writer->End_Micro_Chunk();
 ok&=writer->Begin_Micro_Chunk(2);ok&=writer->Write(o->Interval,8,nullptr);ok&=writer->End_Micro_Chunk();
 ok&=writer->Begin_Micro_Chunk(3);ok&=writer->Write(&o->Value18,4,nullptr);ok&=writer->End_Micro_Chunk();ok&=writer->End_Chunk();return ok;
}
REIMPL_REPLACE(0x1404ad6d0,Save_Timed_Type_CA);
void Destroy_Child_Objects_CA(std::uintptr_t,void* object,void* reporter) {
 if(!object)return;auto* children=static_cast<ChildObjects*>(object)->Children;if(!children)return;
 for(std::int32_t i=0;i<children->Count;++i) {void* child=children->Objects[i];if(!child)continue;
  if(gameobject::Has_Type_Flags_13_14(static_cast<GameObjectClass*>(child))) {leaf::Hero_Defeated_ZI(child,reporter);if(reporter)leaf::Report_Hero_Defeated(reporter,child);}
  leaf::Destroy_Object_ZI(child,true);
 }
}
REIMPL_REPLACE(0x1404f3a20,Destroy_Child_Objects_CA);
bool Group_Contains_Object_CA(void* self,void* object) {
 if(!object)return false;auto* membership=static_cast<MembershipObject*>(object)->Membership;if(!membership)return false;
 auto* group=static_cast<MembershipData*>(membership)->Group;if(group&&reinterpret_cast<void*>(tiny::Get_Qword_Field<0x220>(group))==self)return true;
 auto& members=static_cast<GroupMembers*>(self)->Members;for(void* member:members)if(member==object)return true;return false;
}
REIMPL_REPLACE(0x1404f72e0,Group_Contains_Object_CA);
float* Union_Positive_Rectangles_CA(float* out,const float* a,const float* b) {
 if(!(a[2]>0.0f)||!(a[3]>0.0f)){for(int i=0;i<4;++i)out[i]=b[i];return out;}
 if(!(b[2]>0.0f)||!(b[3]>0.0f)){for(int i=0;i<4;++i)out[i]=a[i];return out;}
 const float rightA=a[0]+a[2],rightB=b[2]+b[0],bottomA=a[1]+a[3];
 const float x=Min_Second(a[0],b[0]),y=Min_Second(a[1],b[1]),right=Max_Second(rightA,rightB),bottomB=b[1]+b[3];
 out[0]=x;out[1]=y;out[2]=right-x;out[3]=Max_Second(bottomA,bottomB)-y;return out;
}
REIMPL_REPLACE(0x1406b0c90,Union_Positive_Rectangles_CA);
std::string* Copy_Stored_Name_CA(void* self,std::string* out) {
 auto* source=&static_cast<StoredName*>(self)->Name; if(out==source) new(out)std::string(); else new(out)std::string(*source);return out;
}
REIMPL_REPLACE(0x1406f5460,Copy_Stored_Name_CA);
}
