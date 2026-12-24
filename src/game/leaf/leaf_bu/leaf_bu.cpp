#include "game/audio/sfx_manager.hpp"
#include "game/players/registry_access.hpp"
#include "game/render/model_hierarchy.hpp"
#include "game/leaf/sum_of_squares_sqrt.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_bu/leaf_api_bu.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ae/leaf_api_ae.hpp"
#include "game/leaf/leaf_p/leaf_api_p.hpp"
#include "game/collision/collision_common.hpp"
#include "game/core/debug.hpp"
#include "game/io/dynamic_vector.hpp"
#include <cstddef>
#include <cstring>
#include <string>
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_nt/leaf_api_nt.hpp"
#include "game/leaf/leaf_tx/leaf_api_tx.hpp"
#include "game/leaf/leaf_xj/leaf_api_xj.hpp"
#include "game/leaf/leaf_aaf/leaf_api_aaf.hpp"

namespace leaf {
namespace {
// Original names unknown. Partial layouts describe only the accessed fields.
struct Vector3BU { float X,Y,Z; };
struct Matrix34BU { float Rows[3][4]; };
static_assert(sizeof(Matrix34BU)==0x30);
struct AttachmentTypeBU { char Pad[0x4c]; std::uint8_t UseBone; };
struct AttachmentBU { char Pad[0x20]; AttachmentTypeBU* Type; std::uint32_t Unknown28; std::int32_t Bone; };
static_assert(offsetof(AttachmentBU,Bone)==0x2c);
struct SoundBU { char Pad[0xba]; std::int8_t LoopKind; char UnknownBB; float FadeIn,FadeOut; };
static_assert(offsetof(SoundBU,FadeIn)==0xbc);
struct TypeBU { char Pad[0xf8]; std::string Name; char Pad118[0x1410-0x118]; SoundBU* MovingSound; };
static_assert(offsetof(TypeBU,MovingSound)==0x1410);
struct ObjectBU {
 char Pad[0x50]; std::int32_t Id; char Pad54[0x78-0x54]; Vector3BU Position;
 char Pad84[0x110-0x84]; void* ParentLink; char Pad118[0x298-0x118]; TypeBU* Type; void* Render;
 char Pad2a8[0x2d0-0x2a8]; DynamicVectorClass<AttachmentBU*>* Attachments;
 char Pad2d8[0x348-0x2d8]; std::int8_t ParentKind; char Pad349[0x3a0-0x349]; std::uint8_t Flags;
 char Pad3a1[0x3b5-0x3a1]; std::uint8_t Moving, Unknown3b6,Unknown3b7,LoopActive, SuppressEngine;
 char Pad3ba[6]; SoundBU* ActiveSound;
};
static_assert(offsetof(ObjectBU,Position)==0x78);
static_assert(offsetof(ObjectBU,Type)==0x298);
static_assert(offsetof(ObjectBU,Attachments)==0x2d0);
static_assert(offsetof(ObjectBU,Moving)==0x3b5);
static_assert(offsetof(ObjectBU,ActiveSound)==0x3c0);
struct OwnerTagBU { char Pad[0x48]; std::int32_t Kind; };
struct TaggedObjectBU { char Pad[0xc0]; OwnerTagBU* Tag; char PadC8[0x336-0xc8]; std::int8_t TagKind; };
static_assert(offsetof(TaggedObjectBU,TagKind)==0x336);
struct CollectionBU { char Pad[0xc8]; TaggedObjectBU** Items; std::int32_t Count; };
struct CollectionOwnerBU { char Pad[0xb8]; CollectionBU* Collection; };
struct RechargeBU { std::uint64_t Unknown0; void* Result; std::uint32_t Unknown10; float Span[2]; std::uint32_t Unknown1c; std::int32_t Index; };
static_assert(offsetof(RechargeBU,Span)==0x14);
// The array header occupies the first eight bytes before the first vector.
struct RechargeArrayBU { char Pad[8]; DynamicVectorClass<RechargeBU*> Groups[1]; };
struct RechargeOwnerBU { char Pad[0xd0]; RechargeArrayBU* Entries; };
struct CommandObjectBU { char Pad[0x50]; std::int32_t Id; };
struct CommandBU { char Pad[0x24]; std::uint32_t Mode; char Pad28[0x20]; std::int32_t Ids[127]; std::int32_t Count; std::uint32_t Kind; std::uint32_t Unknown24c; Vector3BU Position; std::uint8_t Flag; char Pad25d[3]; std::uint32_t Argument; };
static_assert(offsetof(CommandBU,Ids)==0x48);
static_assert(offsetof(CommandBU,Count)==0x244);
static_assert(offsetof(CommandBU,Argument)==0x260);
struct PathPointBU { Vector3BU Position; char Attributes[0x34-12]; };
static_assert(sizeof(PathPointBU)==0x34);
struct PathBU { PathPointBU* Begin; PathPointBU* End; };
struct PendingBU { char Pad[0x168]; DynamicVectorClass<void*> Items; };
struct PendingOwnerBU { char Pad[0x330]; std::int8_t Kind; };
static_assert(offsetof(PendingBU,Items)==0x168);
struct VisibilityDataBU { char Pad[0x13c]; std::int32_t Owner; char Pad140[0x2f4-0x140]; std::int32_t Override; };
struct VisibilityTypeBU { char Pad[0xbb]; std::uint8_t Special; };
struct VisibilityObjectBU { char Pad[0xb8]; VisibilityDataBU* Data; char PadC0[0x298-0xc0]; VisibilityTypeBU* Type; };
struct VisibilityStateBU { char Pad[0x10b]; std::uint8_t Override; };
struct VisibilityOwnerBU { char Pad[0x68]; VisibilityStateBU* State; };
static_assert(offsetof(VisibilityDataBU,Override)==0x2f4);
static_assert(offsetof(VisibilityObjectBU,Type)==0x298);
static_assert(offsetof(AttachmentTypeBU,UseBone)==0x4c);
static_assert(offsetof(AttachmentBU,Type)==0x20);
static_assert(offsetof(SoundBU,LoopKind)==0xba);
static_assert(offsetof(SoundBU,FadeOut)==0xc0);
static_assert(offsetof(TypeBU,Name)==0xf8);
static_assert(offsetof(ObjectBU,Id)==0x50);
static_assert(offsetof(ObjectBU,ParentLink)==0x110);
static_assert(offsetof(ObjectBU,Render)==0x2a0);
static_assert(offsetof(ObjectBU,ParentKind)==0x348);
static_assert(offsetof(ObjectBU,Flags)==0x3a0);
static_assert(offsetof(ObjectBU,LoopActive)==0x3b8);
static_assert(offsetof(ObjectBU,SuppressEngine)==0x3b9);
static_assert(offsetof(OwnerTagBU,Kind)==0x48);
static_assert(offsetof(TaggedObjectBU,Tag)==0xc0);
static_assert(offsetof(CollectionBU,Items)==0xc8);
static_assert(offsetof(CollectionBU,Count)==0xd0);
static_assert(offsetof(CollectionOwnerBU,Collection)==0xb8);
static_assert(offsetof(RechargeBU,Result)==8);
static_assert(offsetof(RechargeBU,Index)==0x20);
static_assert(offsetof(RechargeOwnerBU,Entries)==0xd0);
static_assert(offsetof(RechargeArrayBU,Groups)==8);
static_assert(offsetof(CommandObjectBU,Id)==0x50);
static_assert(offsetof(CommandBU,Mode)==0x24);
static_assert(offsetof(CommandBU,Kind)==0x248);
static_assert(offsetof(CommandBU,Position)==0x250);
static_assert(offsetof(CommandBU,Flag)==0x25c);
static_assert(offsetof(PathBU,End)==8);
static_assert(offsetof(PendingOwnerBU,Kind)==0x330);
static_assert(offsetof(VisibilityDataBU,Owner)==0x13c);
static_assert(offsetof(VisibilityTypeBU,Special)==0xbb);
static_assert(offsetof(VisibilityObjectBU,Data)==0xb8);
static_assert(offsetof(VisibilityStateBU,Override)==0x10b);
static_assert(offsetof(VisibilityOwnerBU,State)==0x68);

}



void Set_Engine_Moving_Audio_BU(void* self,std::uint8_t enable) {
 auto* object=static_cast<ObjectBU*>(self);
 if((object->Flags&2)||object->SuppressEngine==1) return;
 auto* type=object->Type;
 if(object->ParentKind!=-1 && object->ParentLink) {
  auto* parent=static_cast<ObjectBU*>(Get_First_Node_Link(object->ParentLink));
  if(parent) { type=parent->Type; if(!type) return; }
 }
 auto* sound=type->MovingSound;
 if(enable==1 && object->Moving==0) {
  if(sound) {
   Debug_Printf("%s (%d): Starting engine audio moving loop w/ fade\n",type->Name.c_str(),object->Id);
   static_cast<std::uint32_t>(leaf::Play_Object_SFX_XJ(audio::Primary_Sound_Manager_Field<void,0x0>(),sound,object,sound->FadeIn,std::uint8_t{0}));
  } object->Moving=1;
 } else if(enable==0 && object->Moving==1) {
  if(sound) {
   Debug_Printf("%s (%d): Stopping engine audio moving loop w/ fade\n",type->Name.c_str(),object->Id);
   static_cast<void>(leaf::Stop_Owner_Key_Sounds_TX(audio::Primary_Sound_Manager_Field<void,0x0>(),sound,object,sound->FadeOut));
  } object->Moving=0;
 }
}
REIMPL_REPLACE(0x1403a7e30,Set_Engine_Moving_Audio_BU);

void Set_Object_Loop_Audio_BU(void* self,std::uint8_t enable,void* event) {
 auto* object=static_cast<ObjectBU*>(self); auto* sound=static_cast<SoundBU*>(event);
 if(!sound || (object->Flags&2) || sound->LoopKind>=0) return;
 if(enable==1) {
  auto active=object->LoopActive;
  if(active==1) {
   auto* old=object->ActiveSound; if(old==sound || !old) return;
   static_cast<void>(leaf::Stop_Owner_Key_Sounds_TX(audio::Primary_Sound_Manager_Field<void,0x0>(),old,object,old->FadeOut));
   active=object->LoopActive; object->ActiveSound=nullptr;
  }
  // The stop callback may clear LoopActive. The original rereads it.
  if(active==0) {
   static_cast<std::uint32_t>(leaf::Play_Object_SFX_XJ(audio::Primary_Sound_Manager_Field<void,0x0>(),sound,object,sound->FadeIn,std::uint8_t{0}));
   object->LoopActive=1; object->ActiveSound=sound;
  }
 } else if(enable==0 && object->LoopActive==1) {
  static_cast<void>(leaf::Stop_Owner_Key_Sounds_TX(audio::Primary_Sound_Manager_Field<void,0x0>(),sound,object,sound->FadeOut));
  object->LoopActive=0; object->ActiveSound=nullptr;
 }
}
REIMPL_REPLACE(0x1403a7f70,Set_Object_Loop_Audio_BU);

std::uint32_t Collect_Objects_By_Tag_BU(void*,void* owner,std::int32_t kind,void* output) {
 auto* collection=static_cast<CollectionOwnerBU*>(owner)->Collection;
 auto* out=static_cast<DynamicVectorClass<TaggedObjectBU*>*>(output);
 const auto count=collection->Count;
 for(std::int64_t i=0;i<count;++i) {
  auto* object=collection->Items[i];
  if(!object || object->TagKind==-1 || !object->Tag || object->Tag->Kind!=kind) continue;
  int capacity=out->VectorMax;
  if(out->ActiveCount>=capacity) {
   int growth=capacity/10; if(growth<10) growth=10;
   leaf::Resize_Pointer_Vector_BV(out,capacity+growth,0,std::uint8_t{1});
  }
  out->Vector[out->ActiveCount]=object; ++out->ActiveCount;
 }
 return static_cast<std::uint32_t>(out->ActiveCount);
}
REIMPL_REPLACE(0x1403f9370,Collect_Objects_By_Tag_BU);

void* Get_First_Recharge_Entry_BU(void*,void* owner,std::int32_t index,float* ratio,float* span,std::int32_t* id) {
 if(ratio) *ratio=0; if(span) *span=0; if(id) *id=-1;
 auto* array=static_cast<RechargeOwnerBU*>(owner)->Entries;
 auto& group=array->Groups[index];
 if(group.ActiveCount<=0) return nullptr;
 auto* entry=group.Vector[0];
 if(ratio) *ratio=Remaining_Ratio_Clamped(entry);
 if(span) *span=Pair_Span_Over_Global_Divisor(entry->Span);
 if(id) *id=entry->Index;
 return entry->Result;
}
REIMPL_REPLACE(0x140401960,Get_First_Recharge_Entry_BU);

void Initialize_Object_Command_BU(void* self,void* objects,std::uint32_t kind,std::uint32_t mode,const void* position,std::uint8_t flag,std::uint32_t argument) {
 auto* command=static_cast<CommandBU*>(self); command->Mode=mode;
 if(!objects) { command->Count=0; return; }
 auto* source=static_cast<DynamicVectorClass<CommandObjectBU*>*>(objects);
 command->Count=source->ActiveCount<127?source->ActiveCount:127;
 int used=0;
 for(int i=0;i<command->Count;++i) {
  auto* object=source->Vector[i]; if(!object) continue;
  bool duplicate=false; for(int j=0;j<used;++j) if(command->Ids[j]==object->Id) { duplicate=true; break; }
  if(!duplicate) command->Ids[used++]=object->Id;
 }
 command->Count=used; command->Kind=kind;
 auto* point=static_cast<const Vector3BU*>(position);
 command->Position.X=point->X; command->Position.Y=point->Y; command->Position.Z=point->Z;
 command->Flag=flag; command->Argument=argument;
}
REIMPL_REPLACE(0x1404305d0,Initialize_Object_Command_BU);

float Compute_Path_Length_BU(void* self) {
 auto* path=static_cast<PathBU*>(self); float length=0;
 if(static_cast<std::uint64_t>(path->End-path->Begin)<2) return 0;
 std::uint32_t i=0;
 do {
  auto& a=path->Begin[i].Position; auto& b=path->Begin[static_cast<std::uint64_t>(i)+1].Position;
  float x=a.X-b.X,y=a.Y-b.Y,z=a.Z-b.Z;
  length+=leaf_math::Sqrt_Sum_Of_Squares((x*x+y*y)+z*z); ++i;
 } while(static_cast<std::uint64_t>(static_cast<std::uint32_t>(i+1))<static_cast<std::uint64_t>(path->End-path->Begin));
 return length;
}
REIMPL_REPLACE(0x14054f610,Compute_Path_Length_BU);

void Process_Pending_Objects_BU(void* self,void* owner) {
 auto* pending=static_cast<PendingBU*>(self); auto* context=static_cast<PendingOwnerBU*>(owner);
 while(pending->Items.ActiveCount>0) {
  auto* item=pending->Items.Vector[0];
  if(!item) {
   int remaining=pending->Items.ActiveCount-1;
   if(remaining) {
    if(pending->Items.IsAllocated) std::memmove(pending->Items.Vector,pending->Items.Vector+1,static_cast<std::size_t>(remaining)*8);
    else for(int i=0;i<remaining;++i) pending->Items.Vector[i]=pending->Items.Vector[i+1];
   }
   --pending->Items.ActiveCount;
  } else {
   const std::int32_t kind=context?context->Kind:-1;
   if(!static_cast<bool>(leaf::Remove_Contained_Unit_AAF(pending,item,&pending->Items,context,kind))) return;
  }
 }
}
REIMPL_REPLACE(0x1404b7450,Process_Pending_Objects_BU);

bool Object_Is_Visible_To_Owner_BU(void* self,std::int32_t owner) {
 auto* object=static_cast<VisibilityObjectBU*>(self);
 const auto flags=static_cast<std::uint32_t>(leaf::Get_Player_Visibility_NT(object,&owner));
 auto find=[&]() {return static_cast<VisibilityOwnerBU*>(collision::Find_Owner_By_Index(::players::Primary_Field<void>(),owner));};
 if(object && object->Data && object->Data->Override!=-1) {
  auto* player=find(); if(player && player->State && player->State->Override==1) return true;
 }
 // Original assumes self is valid after the helper/override check.
 if(object->Type->Special) {
  auto* player=find(); if(!player || !object->Data) return false;
  if(object->Data->Owner!=-1 && !Flag_Table_Is_Clear(player,object->Data->Owner)) return false;
 }
 return (flags&0x40)!=0;
}
REIMPL_REPLACE(0x14050b3f0,Object_Is_Visible_To_Owner_BU);
} // namespace leaf
