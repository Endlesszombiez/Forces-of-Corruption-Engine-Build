#include "perception_grid_storage.hpp"
#include "threat_players.hpp"
#include "game/modes/manager.hpp"
#include "game/config/perception.hpp"
#include "game/gameobject/attachment_transform.hpp"
#include "game/behaviors/perception_access.hpp"
#include "game/players/registry_access.hpp"
#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_wj/leaf_api_wj.hpp"
#include "game/leaf/leaf_wp/leaf_api_wp.hpp"
#include "game/leaf/leaf_xb/leaf_api_xb.hpp"
#include "game/leaf/leaf_wi/leaf_api_wi.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_k/leaf_api_k.hpp"
#include "game/leaf/leaf_mc/leaf_api_mc.hpp"
#include "game/leaf/leaf_bu/leaf_api_bu.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_mv/leaf_api_mv.hpp"
#include "game/leaf/leaf_api.hpp"
#include <cstring>
#include <xmmintrin.h>
namespace {
struct Threat_Object_WJ { std::uint8_t Pad[0x78]; float Position[3],Rotation[3]; std::uint8_t Pad90[0x18]; void* Locomotor; };
static_assert(offsetof(Threat_Object_WJ,Position)==0x78);
static_assert(offsetof(Threat_Object_WJ,Rotation)==0x84);
static_assert(offsetof(Threat_Object_WJ,Locomotor)==0xa8);
struct Threat_Record_WJ { std::uint8_t Pad[0x10]; Threat_Object_WJ* Object; std::int32_t Attachment; float Radius; float Position[2]; float Rotation[3]; float DiameterSquared; std::int32_t Cell; };
static_assert(offsetof(Threat_Record_WJ,Object)==0x10);
static_assert(offsetof(Threat_Record_WJ,Attachment)==0x18);
static_assert(offsetof(Threat_Record_WJ,Radius)==0x1c);
static_assert(offsetof(Threat_Record_WJ,Position)==0x20);
static_assert(offsetof(Threat_Record_WJ,Rotation)==0x28);
static_assert(offsetof(Threat_Record_WJ,DiameterSquared)==0x34);
static_assert(offsetof(Threat_Record_WJ,Cell)==0x38);
struct Threat_Grid_WJ { std::uint8_t Pad[0xa0]; float X,Y; std::uint8_t PadA8[8]; std::int32_t Columns; std::uint8_t PadB4[4]; float CellWidth,CellHeight,MinimumRadius; };
static_assert(offsetof(Threat_Grid_WJ,X)==0xa0);
static_assert(offsetof(Threat_Grid_WJ,Y)==0xa4);
static_assert(offsetof(Threat_Grid_WJ,Columns)==0xb0);
static_assert(offsetof(Threat_Grid_WJ,CellWidth)==0xb8);
static_assert(offsetof(Threat_Grid_WJ,CellHeight)==0xbc);
static_assert(offsetof(Threat_Grid_WJ,MinimumRadius)==0xc0);
struct Type_List_Entry_WJ { void* Unused; void* Type; };
static_assert(offsetof(Type_List_Entry_WJ,Type)==8);
struct Threat_Type_WJ { std::uint8_t Pad[0x958]; Type_List_Entry_WJ* FirstA; std::int32_t CountA; std::uint8_t Pad964[0x14]; Type_List_Entry_WJ* FirstB; std::int32_t CountB; };
static_assert(offsetof(Threat_Type_WJ,FirstA)==0x958);
static_assert(offsetof(Threat_Type_WJ,CountA)==0x960);
static_assert(offsetof(Threat_Type_WJ,FirstB)==0x978);
static_assert(offsetof(Threat_Type_WJ,CountB)==0x980);
struct Attachment_Type_WJ { std::uint8_t Pad[0x4c]; std::uint8_t A,B; std::uint8_t Pad4e[0x1ea]; float Radius; };
static_assert(offsetof(Attachment_Type_WJ,A)==0x4c);
static_assert(offsetof(Attachment_Type_WJ,B)==0x4d);
static_assert(offsetof(Attachment_Type_WJ,Radius)==0x238);
struct Attachment_WJ { std::uint8_t Pad[0x20]; Attachment_Type_WJ* Type; };
static_assert(offsetof(Attachment_WJ,Type)==0x20);
std::uint32_t Game_Mode_WJ(void* manager) { // signature from call sites 140653bd9/140653c43: rcx only, eax result.
    using F=std::uint32_t(*)(void*);return (*static_cast<F**>(manager))[0xe0/8](manager);
}
struct Counted_Array_WP {std::uint8_t Prefix[0x10];std::int32_t Count;};
static_assert(offsetof(Counted_Array_WP,Count)==0x10);
struct Threat_Object_WP {std::uint8_t Prefix[0x2d0];Counted_Array_WP* Components;std::uint8_t Pad2d8[0x70];std::uint8_t IsUnit;std::uint8_t Pad349[2];std::uint8_t IsStructure;};
static_assert(offsetof(Threat_Object_WP,Components)==0x2d0);
static_assert(offsetof(Threat_Object_WP,IsUnit)==0x348);
static_assert(offsetof(Threat_Object_WP,IsStructure)==0x34b);
struct Component_Type_WP {std::uint8_t Prefix[0x4d];std::uint8_t DisabledWhenEmpty;};
static_assert(offsetof(Component_Type_WP,DisabledWhenEmpty)==0x4d);
struct Threat_Component_WP {std::uint8_t Prefix[0x20];Component_Type_WP* Type;float Health;std::uint8_t Pad2c[0x5c];float Threat;};
static_assert(offsetof(Threat_Component_WP,Type)==0x20);
static_assert(offsetof(Threat_Component_WP,Health)==0x28);
static_assert(offsetof(Threat_Component_WP,Threat)==0x88);
struct Threat_Record_WP {std::uint8_t Prefix[0x10];Threat_Object_WP* Object;std::int32_t Component;float Radius;float X;float Y;};
static_assert(offsetof(Threat_Record_WP,Object)==0x10);
static_assert(offsetof(Threat_Record_WP,Component)==0x18);
static_assert(offsetof(Threat_Record_WP,Radius)==0x1c);
static_assert(offsetof(Threat_Record_WP,X)==0x20);
static_assert(offsetof(Threat_Record_WP,Y)==0x24);
struct Threat_Layer_WP {float* Values;std::uint8_t Pad8[0x10];};
static_assert(sizeof(Threat_Layer_WP)==0x18);
static_assert(offsetof(Threat_Layer_WP,Values)==0);
struct Threat_Grid_WP {std::uint8_t Prefix[0x10];void** Cells;std::uint8_t Pad18[0x10];Threat_Layer_WP* Positive;std::uint8_t Pad30[0x28];Threat_Layer_WP* Negative;std::uint8_t Pad60[0x50];std::int32_t Width;std::int32_t Height;float CellWidth;float CellHeight;};
static_assert(offsetof(Threat_Grid_WP,Cells)==0x10);
static_assert(offsetof(Threat_Grid_WP,Positive)==0x28);
static_assert(offsetof(Threat_Grid_WP,Negative)==0x58);
static_assert(offsetof(Threat_Grid_WP,Width)==0xb0);
static_assert(offsetof(Threat_Grid_WP,Height)==0xb4);
static_assert(offsetof(Threat_Grid_WP,CellWidth)==0xb8);
static_assert(offsetof(Threat_Grid_WP,CellHeight)==0xbc);
std::int32_t Truncate_Float_WP(float value){return _mm_cvttss_si32(_mm_set_ss(value));}
std::int32_t Owner_Count_WP(){return static_cast<std::int32_t>((*::players::Primary_Field<std::uintptr_t, 0x8>()-*::players::Primary_Field<std::uintptr_t>())>>3);}
}
namespace leaf {
void Update_Threat_Record_WJ(void* self,void* input) {
    auto* grid=static_cast<Threat_Grid_WJ*>(self);auto* record=static_cast<Threat_Record_WJ*>(input);if(!record->Object)return;
    auto* root=static_cast<Threat_Type_WJ*>(Query_Slot2_Then_Forward(record->Object));void* type=root;
    if(root->CountB>0)type=root->FirstB->Type;else if(root->CountA>0)type=root->FirstA->Type;
    const bool moving=record->Object->Locomotor!=nullptr;
    if(record->Attachment<0){record->Radius=Get_Object_Scale_WI(type,record->Object);record->Position[1]=grid->Y-record->Object->Position[1];record->Position[0]=record->Object->Position[0]-grid->X;std::memcpy(record->Rotation,record->Object->Rotation,12);}
    else {auto* attachment=static_cast<Attachment_WJ*>(Vector_Element_Or_Null(record->Object,record->Attachment));record->Radius=attachment->Type->Radius;
        float position[4];if(attachment->Type->A&&attachment->Type->B){Get_Attachment_Position_BU(record->Object,position,record->Attachment);record->Position[0]=position[0]-grid->X;record->Position[1]=grid->Y-position[1];}
        else{record->Position[0]=record->Object->Position[0]-grid->X;record->Position[1]=grid->Y-record->Object->Position[1];}
        auto* rotation=static_cast<float*>(engine::gameobject::Attachment_Rotation(attachment,position));std::memcpy(record->Rotation,rotation,12);
    }
    if(moving){const auto mode=Game_Mode_WJ(*engine::modes::Manager_Field<void*,0x38>());const float multiplier=engine::config::Threat_Look_Ahead_Time(mode);const float speed=collision::Collision_Type_Speed(type,record->Object);record->Radius=speed*multiplier+record->Radius;}
    record->Radius=_mm_cvtss_f32(_mm_max_ss(_mm_set_ss(record->Radius),_mm_set_ss(grid->MinimumRadius)));
    void* manager=*engine::modes::Manager_Field<void*,0x38>();const auto mode=manager?Game_Mode_WJ(manager):*engine::modes::Manager_Field<std::uint32_t,0x1c>();
    const float maximum=engine::config::Threat_Range_Cap(mode);
    const float radius=_mm_cvtss_f32(_mm_min_ss(_mm_set_ss(record->Radius),_mm_set_ss(maximum)));record->Radius=radius;record->DiameterSquared=(radius*4.0f)*radius;
    const auto row=_mm_cvttss_si32(_mm_set_ss(record->Position[1]/grid->CellHeight+0.5f));const auto column=_mm_cvttss_si32(_mm_set_ss(record->Position[0]/grid->CellWidth+0.5f));record->Cell=static_cast<std::int32_t>(static_cast<std::uint32_t>(row)*static_cast<std::uint32_t>(grid->Columns)+static_cast<std::uint32_t>(column));
}
REIMPL_REPLACE(0x140653a50,leaf::Update_Threat_Record_WJ);
void Add_Threat_To_Grid_WP(void* self,void* input) {
 if(!input)return;auto* grid=static_cast<Threat_Grid_WP*>(self);auto* record=static_cast<Threat_Record_WP*>(input);
 if(record->Component>0){
  auto* components=record->Object->Components;if(!components || record->Component>=components->Count)return;
  auto* component=static_cast<Threat_Component_WP*>(Vector_Element_Or_Null(record->Object,record->Component));
  auto flag=component->Type->DisabledWhenEmpty;
  if(flag && component->Type && flag==1 && 0.0f>=component->Health){record->Radius=-1;return;}
 }
 Update_Threat_Record_WJ(self,input);
 const auto width=grid->Width;auto x0=Truncate_Float_WP((record->X-record->Radius)/grid->CellWidth);if(x0<0)x0=0;
 auto x1=Truncate_Float_WP((record->Radius+record->X)/grid->CellWidth);if(x1>=width-1)x1=width-1;
 auto y0=Truncate_Float_WP((record->Y-record->Radius)/grid->CellHeight);if(y0<0)y0=0;
 auto y1=Truncate_Float_WP((record->Radius+record->Y)/grid->CellHeight);if(y1>=grid->Height-1)y1=grid->Height-1;
 float threat;
 if(record->Component==-1)threat=Get_Type_Scaled_Value_MC(Query_Slot2_Then_Forward(record->Object));
 else threat=static_cast<Threat_Component_WP*>(Vector_Element_Or_Null(record->Object,record->Component))->Threat;
 threat=threat*((grid->CellWidth*grid->CellHeight)/((record->Radius*4.0f)*record->Radius));
 const bool subtract=record->Object->IsStructure==0xff && record->Object->IsUnit==0xff;
 std::int64_t cell=static_cast<std::int32_t>(static_cast<std::uint32_t>(width)*static_cast<std::uint32_t>(y0)+static_cast<std::uint32_t>(x0));
 const auto rowSkip=static_cast<std::int32_t>(static_cast<std::uint32_t>(x0)-1u+static_cast<std::uint32_t>(width)-static_cast<std::uint32_t>(x1));
 engine::modes::Threat_Players recipients;
 for(std::int64_t y=y0;y<=y1;++y){
  for(std::int64_t x=x0;x<=x1;++x){
   recipients.Visit(Owner_Count_WP(), true, [&](int player) {
    void* owner=collision::Find_Owner_By_Index(::players::Primary_Field<void>(),player);
    return owner && Child_Id_Lookup_Then_Check(record->Object,owner,0);
   }, [&](int player) {
    grid->Positive[player].Values[cell]=threat+grid->Positive[player].Values[cell];
    if(subtract)grid->Negative[player].Values[cell]=grid->Negative[player].Values[cell]-threat;
   });
   auto index=cell++;Attach_Intrusive_Membership_BP(grid->Cells[index],input,1);
  }
  cell+=rowSkip;
 }
}
REIMPL_REPLACE(0x140656a10,leaf::Add_Threat_To_Grid_WP);
void Refresh_Object_Threats_XB(void* self,void* object) {
 // Signature from call site 0x14065977b: rcx object, edx=0x12, r8=object.
 using Get=void*(*)(void*,std::uint32_t,void*);
 void* behavior=(*static_cast<Get**>(object))[2](object,0x12,object);
 if(!behavior)return;
 for(std::int32_t i=0;i<engine::behaviors::Table_Count_18_Or_Zero(behavior);++i) {
  void* entry=engine::behaviors::Pointer_Table_Entry_Or_Null(behavior,i);
  if(entry){Remove_Grid_Influence_MV(self,entry);Add_Threat_To_Grid_WP(self,entry);}
 }
}
REIMPL_REPLACE(0x140659760,leaf::Refresh_Object_Threats_XB);
}
