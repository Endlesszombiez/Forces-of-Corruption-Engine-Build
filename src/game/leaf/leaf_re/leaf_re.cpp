#include "game/leaf/leaf_sg/leaf_api_sg.hpp"
#include "game/leaf/leaf_ry/leaf_api_ry.hpp"
#include "game/ability/ability_runtime.hpp"
#include "game/modes/action_runtime.hpp"
#include "game/ai/plan_manager.hpp"
#include "game/ui/gui_manager_runtime.hpp"
#include "game/foundation/completion_callbacks.hpp"
#include "game/render/teletype_text.hpp"
// Original names are unknown where no RTTI class is named. Layouts are from the assigned instructions.
#include "core/hook.hpp"
#include "game/leaf/leaf_re/leaf_api_re.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_nt/leaf_api_nt.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_cy/leaf_api_cy.hpp"
#include "game/leaf/leaf_nn/leaf_api_nn.hpp"
#include "game/leaf/leaf_qm/leaf_api_qm.hpp"
#include "game/leaf/leaf_pj/leaf_api_pj.hpp"
#include "game/leaf/leaf_lu/leaf_api_lu.hpp"
#include "game/leaf/leaf_ln/leaf_api_ln.hpp"
#include "game/leaf/leaf_nq/leaf_api_nq.hpp"
#include "game/leaf/leaf_qt/leaf_api_qt.hpp"
#include "game/leaf/leaf_pv/leaf_api_pv.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_ra/leaf_api_ra.hpp"
#include "game/leaf/leaf_rc/leaf_api_rc.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/chunk/chunk_writer.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/foundation/reference_fixups.hpp"
#include "game/statics/msvc_stl.hpp"
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace {
#define FIELD(T,M,O) static_assert(offsetof(T,M)==O)
// Shared prefix of the SpecialAbilityClass derivatives below.
struct AbilityPrefix {
    std::uint8_t Pad00[0x18]; game_stl::String Name;
    std::uint8_t Pad38[4]; std::int32_t ActivationStyle;
    std::uint8_t Pad40[0x20]; std::uint64_t Categories;
    std::uint8_t Pad68[0x10]; std::int32_t TypeCount;
    std::uint8_t Pad7c[0xfc];
};
FIELD(AbilityPrefix,Name,0x18); FIELD(AbilityPrefix,ActivationStyle,0x3c);
FIELD(AbilityPrefix,Categories,0x60); FIELD(AbilityPrefix,TypeCount,0x78);
static_assert(sizeof(AbilityPrefix)==0x178);
struct ForceConfuse { AbilityPrefix Base; float MinimumRange,MaximumRange,ConfuseTime,ConfuseRange,TravelTime; };
FIELD(ForceConfuse,MinimumRange,0x178); FIELD(ForceConfuse,MaximumRange,0x17c); FIELD(ForceConfuse,ConfuseTime,0x180); FIELD(ForceConfuse,ConfuseRange,0x184); FIELD(ForceConfuse,TravelTime,0x188);
struct HeroAssassin { AbilityPrefix Base; std::uint8_t MinorHeroes,MajorHeroes,Pad17a[2]; float SuccessChance,CaughtChance; };
FIELD(HeroAssassin,MinorHeroes,0x178); FIELD(HeroAssassin,MajorHeroes,0x179); FIELD(HeroAssassin,SuccessChance,0x17c); FIELD(HeroAssassin,CaughtChance,0x180);
struct ForceWhirlwind { AbilityPrefix Base; std::uint8_t Pad178[0x28]; float MinimumRange,MaximumRange,Damage,DamageRange,TravelTime; };
FIELD(ForceWhirlwind,MinimumRange,0x1a0); FIELD(ForceWhirlwind,MaximumRange,0x1a4); FIELD(ForceWhirlwind,Damage,0x1a8); FIELD(ForceWhirlwind,DamageRange,0x1ac); FIELD(ForceWhirlwind,TravelTime,0x1b0);
struct ForceLightning { AbilityPrefix Base; float MinimumRange,MaximumRange,Damage,ApplicationTime,StartFrame; };
FIELD(ForceLightning,MinimumRange,0x178); FIELD(ForceLightning,MaximumRange,0x17c); FIELD(ForceLightning,Damage,0x180); FIELD(ForceLightning,ApplicationTime,0x184); FIELD(ForceLightning,StartFrame,0x188);
struct BuzzDroids { AbilityPrefix Base; float MinimumRange,MaximumRange,ActivationTime,DamageRadius,ChaseRadius; };
FIELD(BuzzDroids,MinimumRange,0x178); FIELD(BuzzDroids,MaximumRange,0x17c); FIELD(BuzzDroids,ActivationTime,0x180); FIELD(BuzzDroids,DamageRadius,0x184); FIELD(BuzzDroids,ChaseRadius,0x188);
struct Earthquake { AbilityPrefix Base; float MinimumRange,MaximumRange; std::uint32_t Unknown180; float Damage,Percentage,Interval; };
FIELD(Earthquake,MinimumRange,0x178); FIELD(Earthquake,MaximumRange,0x17c); FIELD(Earthquake,Damage,0x184); FIELD(Earthquake,Percentage,0x188); FIELD(Earthquake,Interval,0x18c);
struct GenericAttack { AbilityPrefix Base; float Chance,MinimumRange,MaximumRange,Damage,Percentage; std::uint32_t Unknown18c; std::int32_t Animation; };
FIELD(GenericAttack,Chance,0x178); FIELD(GenericAttack,MinimumRange,0x17c); FIELD(GenericAttack,MaximumRange,0x180); FIELD(GenericAttack,Damage,0x184); FIELD(GenericAttack,Percentage,0x188); FIELD(GenericAttack,Animation,0x190);
// Each original message occupies rsp+0x20..rsp+0x120 (0x100 bytes).
void Warn(char* message,AbilityPrefix& ability,std::uintptr_t format) {
    leaf::Format_Narrow_Unbounded_Flagged_IY(message,reimpl::at<const char>(format),ability.Name.c_str());
    leaf::Log_Warn_Message_Popup(message,0,0); // CODEX_INDIRECT rule 8: residual RAX becomes zero.
}
void Warn_Empty_Targets(char* message,AbilityPrefix& ability,std::uintptr_t& result) {
    if(ability.Categories==0 && ability.TypeCount<=0) { Warn(message,ability,0x1408c5030); result=0; }
}
void Nonnegative(float& value,char* message,AbilityPrefix& ability,std::uintptr_t format,std::uintptr_t& result) {
    if(value<0.0f) { Warn(message,ability,format); value=0.0f; result=0; }
}
void Positive(float& value,float fallback,char* message,AbilityPrefix& ability,std::uintptr_t format,std::uintptr_t& result) {
    if(value<=0.0f) { Warn(message,ability,format); value=fallback; result=0; }
}
}
namespace leaf {
std::uintptr_t ForceConfuseAbility_Validate_RE(void* self) {
    auto* p=static_cast<ForceConfuse*>(self);
    auto result=Validate_Special_Ability_NT(self);
    auto warn=[&](const char* format){engine::abilities::Warn(format,p->Base.Name.c_str());result=0;};
    auto nonnegative=[&](float& value,const char* format){if(value<0.0f){warn(format);value=0.0f;}};
    nonnegative(p->MinimumRange,"Error: (%s) Activation_Min_Range cannot be less than zero.");
    // Original 14071745c clears MinimumRange, even though MaximumRange failed.
    if(p->MaximumRange<0.0f) {warn("Error: (%s) Activation_Max_Range cannot be less than zero.");p->MinimumRange=0;}
    nonnegative(p->ConfuseTime,"Error: (%s) Confuse_Time_In_Secs cannot be less than zero.");
    nonnegative(p->ConfuseRange,"Error: (%s) Confuse_Range cannot be less than zero.");
    nonnegative(p->TravelTime,"Error: (%s) Confuse_Travel_Time_In_Secs cannot be less than zero.");
    return result;
}
REIMPL_REPLACE(0x1407173d0,leaf::ForceConfuseAbility_Validate_RE);
std::uintptr_t HeroAssassinAbility_Validate_RE(void* self) {
    auto* p=static_cast<HeroAssassin*>(self); char message[0x100];
    auto result=Validate_Special_Ability_NT(self);
    if(p->Base.ActivationStyle!=8) { Warn(message,p->Base,0x1408c86c0); p->Base.ActivationStyle=8; result=0; }
    if(!p->MinorHeroes && !p->MajorHeroes) { Warn(message,p->Base,0x1408c8710); result=0; }
    if(p->SuccessChance<0 || p->SuccessChance>1) {
        Warn(message,p->Base,0x1408c87a8); const float v=p->SuccessChance;
        p->SuccessChance=v<0?0:(v<1? v : (std::isnan(v)?v:1)); result=0;
    }
    if(p->CaughtChance<0 || p->CaughtChance>1) {
        Warn(message,p->Base,0x1408c87f0); const float v=p->CaughtChance;
        p->CaughtChance=v<0?0:(v<1? v : (std::isnan(v)?v:1)); result=0;
    }
    return result;
}
REIMPL_REPLACE(0x140702f20,leaf::HeroAssassinAbility_Validate_RE);
std::uintptr_t ForceWhirlwindAbility_Validate_RE(void* self) {
    auto* p=static_cast<ForceWhirlwind*>(self);auto result=Validate_Special_Ability_NT(self);
    auto warn=[&](const char* format){engine::abilities::Warn(format,p->Base.Name.c_str());result=0;};
    if(p->Base.Categories==0 && p->Base.TypeCount<=0) warn("Warning: (%s) You should really specify a value for either Applicable_Unit_Categories\nor Applicable_Unit_Types, otherwise this ability won't be able to activate.");
    if(p->MinimumRange<0) {warn("Error: (%s) Activation_Min_Range cannot be less than zero.");p->MinimumRange=0;}
    if(p->MaximumRange<0) {warn("Error: (%s) Activation_Max_Range cannot be less than zero.");p->MaximumRange=0;}
    if(p->Damage<=0) {warn("Error: (%s) Damage_Amount must be greater than zero.");p->Damage=100;}
    if(p->DamageRange<=0) {warn("Error: (%s) Damage_Range must be greater than zero.");p->DamageRange=100;}
    if(p->TravelTime<0) {warn("Error: (%s) Travel_Time_In_Secs cannot be less than zero.");p->TravelTime=0;}
    return result;
}
REIMPL_REPLACE(0x1406ff020,leaf::ForceWhirlwindAbility_Validate_RE);
std::uintptr_t ForceLightningAbility_Validate_RE(void* self) {
    auto* p=static_cast<ForceLightning*>(self); auto result=Validate_Special_Ability_NT(self);
    auto warning=[&](const char* format){engine::abilities::Warn(format,p->Base.Name.c_str());result=0;};
    if(p->Base.Categories==0 && p->Base.TypeCount<=0) warning("Warning: (%s) You should really specify a value for either Applicable_Unit_Categories\nor Applicable_Unit_Types, otherwise this ability won't be able to activate.");
    if(p->MinimumRange<0) {warning("Error: (%s) Activation_Min_Range cannot be less than zero.");p->MinimumRange=0;}
    if(p->MaximumRange<0) {warning("Error: (%s) Activation_Max_Range cannot be less than zero.");p->MaximumRange=0;}
    if(p->Damage<=0) {warning("Error: (%s) Damage_Amount must be greater than zero.");p->Damage=100;}
    if(p->ApplicationTime<0) {warning("Error: (%s) Damage_Application_Time_In_Secs cannot be less than zero.");p->ApplicationTime=0;}
    if(p->StartFrame<0) {warning("Error: (%s) Start_Lightning_Frame_Number cannot be less than zero.");p->StartFrame=0;}
    return result;
}
REIMPL_REPLACE(0x1406fdf50,leaf::ForceLightningAbility_Validate_RE);
std::uintptr_t BuzzDroidsAbility_Validate_RE(void* self) {
    auto* p=static_cast<BuzzDroids*>(self); auto result=Validate_Special_Ability_NT(self);
    auto warn=[&](const char* format){engine::abilities::Warn(format,p->Base.Name.c_str());};
    auto nonnegative=[&](float& value,const char* format){if(value<0){warn(format);value=0;result=0;}};
    nonnegative(p->MinimumRange,"Error: (%s) Activation_Min_Range cannot be less than zero.");
    nonnegative(p->MaximumRange,"Error: (%s) Activation_Max_Range cannot be less than zero.");
    nonnegative(p->ActivationTime,"Error: (%s) Activation_Time_In_Seconds cannot be less than zero.");
    nonnegative(p->ChaseRadius,"Error: (%s) Chase_Radius cannot be less than zero.");
    nonnegative(p->DamageRadius,"Error: (%s) Damage_Radius cannot be less than zero.");
    if(p->DamageRadius>p->ChaseRadius) {
        warn("Error: (%s) Damage_Radius must be less than Chase_Radius.");
        const float damage=p->DamageRadius, chase=p->ChaseRadius;
        std::uint32_t bits; std::memcpy(&bits,&chase,4); result=bits;
        p->ChaseRadius=damage; p->DamageRadius=chase;
    }
    return result;
}
REIMPL_REPLACE(0x14071c670,leaf::BuzzDroidsAbility_Validate_RE);
std::uintptr_t EarthquakeAttackAbility_Validate_RE(void* self) {
    auto* p=static_cast<Earthquake*>(self); auto result=Validate_Special_Ability_NT(self);
    auto warning=[&](const char* format){engine::abilities::Warn(format,p->Base.Name.c_str());result=0;};
    if(p->Base.Categories==0 && p->Base.TypeCount<=0) warning("Warning: (%s) You should really specify a value for either Applicable_Unit_Categories\nor Applicable_Unit_Types, otherwise this ability won't be able to activate.");
    if(p->MinimumRange<0) {warning("Error: (%s) Activation_Min_Range cannot be less than zero.");p->MinimumRange=0;}
    if(p->MaximumRange<0) {warning("Error: (%s) Activation_Max_Range cannot be less than zero.");p->MaximumRange=0;}
    if(p->Damage<0) {warning("Error: (%s) Damage_Amount must cannot be less than zero.");p->Damage=0;}
    if(p->Percentage<0 || p->Percentage>1) {warning("Error: (%s) Damage_Percentage must be between zero and one.");p->Percentage=p->Percentage<0?0.0f:1.0f;}
    if(p->Interval<=0) {warning("Error: (%s) Damage_Interval_In_Secs must be greater than zero.");p->Interval=1;}
    return result;
}
REIMPL_REPLACE(0x1406f7870,leaf::EarthquakeAttackAbility_Validate_RE);
std::uintptr_t GenericAttackAbility_Validate_RE(void* self) {
    auto* p=static_cast<GenericAttack*>(self);auto result=Validate_Special_Ability_NT(self);
    auto warn=[&](const char* text){engine::abilities::Warn(text,p->Base.Name.c_str());result=0;};
    if(!p->Base.Categories && p->Base.TypeCount<=0)warn("Warning: (%s) You should really specify a value for either Applicable_Unit_Categories\nor Applicable_Unit_Types, otherwise this ability won't be able to activate.");
    if(p->Chance<0 || p->Chance>1){warn("Error: (%s) Activation_Chance must be between zero and one.");p->Chance=p->Chance<0?0.0f:1.0f;}
    if(p->MinimumRange<0){warn("Error: (%s) Activation_Min_Range cannot be less than zero.");p->MinimumRange=0;}
    if(p->MaximumRange<0){warn("Error: (%s) Activation_Max_Range cannot be less than zero.");p->MaximumRange=0;}
    if(p->Damage<0){warn("Error: (%s) Damage_Amount cannot be less than zero.");p->Damage=0;}
    if(p->Percentage<0 || p->Percentage>1){warn("Error: (%s) Damage_Percentage must be between zero and one.");p->Percentage=p->Percentage<0?0.0f:1.0f;}
    if(p->Animation==-1){warn("Error: (%s) You must specify an Attack_Animation!");p->Animation=5;}
    return result;
}
REIMPL_REPLACE(0x1406f8970,leaf::GenericAttackAbility_Validate_RE);
} // namespace leaf

namespace {
// Perceptual evaluator layouts: identity subobject at +0x88; the derived
// location evaluator extends the reference record with a 16-byte location.
struct ObjectEvaluator { std::uint8_t Pad00[0x88]; std::uint8_t Identity[0x10]; std::uint64_t Object; };
FIELD(ObjectEvaluator,Identity,0x88); FIELD(ObjectEvaluator,Object,0x98);
struct LocationEvaluator { std::uint8_t Pad00[0x88]; std::uint8_t Identity[0x10]; std::uint8_t Location[0x10]; std::uint64_t Object; std::uint8_t Padb0[0x48]; std::uint32_t X,Y,Z; };
FIELD(LocationEvaluator,Identity,0x88); FIELD(LocationEvaluator,Location,0x98); FIELD(LocationEvaluator,Object,0xa8); FIELD(LocationEvaluator,X,0xf8); FIELD(LocationEvaluator,Y,0xfc); FIELD(LocationEvaluator,Z,0x100);
struct PlanetTarget { std::uint8_t Pad00[0x18]; std::uint8_t Identity[0x10]; std::uint64_t Object; void* Ranges; };
FIELD(PlanetTarget,Identity,0x18); FIELD(PlanetTarget,Object,0x28); FIELD(PlanetTarget,Ranges,0x30);
struct StoryNames { std::uint8_t Pad00[0x3c]; std::uint32_t Event; std::uint8_t Pad40[0x320]; game_stl::Vector<game_stl::String> FirstNames,SecondNames; std::uint8_t Pad390[0x18]; std::uint32_t Value; std::uint8_t Flag; };
FIELD(StoryNames,Event,0x3c); FIELD(StoryNames,FirstNames,0x360); FIELD(StoryNames,SecondNames,0x378); FIELD(StoryNames,Value,0x3a8); FIELD(StoryNames,Flag,0x3ac);
struct NamedType { std::uint8_t Pad00[0xf8]; game_stl::String Name; };
FIELD(NamedType,Name,0xf8);
struct TypedObject { std::uint8_t Pad00[0x298]; NamedType* Type; };
FIELD(TypedObject,Type,0x298);
// MSVC string size/capacity and the vector bounds are deliberately cached only
// where the original caches them. Index increments wrap at 32 bits.
bool Has_Name(game_stl::String* first,std::uint64_t count,const game_stl::String& name) {
    const auto capacity=name.Capacity;
    for(std::uint32_t i=0;static_cast<std::uint64_t>(i)<count;++i) {
        auto& item=first[i];
        const char* text=capacity>=16?name.Pointer:name.Buffer;
        if(item.Size==name.Size && std::memcmp(item.c_str(),text,static_cast<std::size_t>(item.Size))==0) return true;
    }
    return false;
}
// SpecialAbilityActionClass, vtable 1408cde98; copy routine accesses +c8..f0.
struct SpecialAction { std::uint8_t Base[0xc8]; game_stl::String Name; std::uint32_t ValueE8,ValueEc; std::uint8_t Flag; std::uint8_t Padf1[7]; };
FIELD(SpecialAction,Name,0xc8); FIELD(SpecialAction,ValueE8,0xe8); FIELD(SpecialAction,ValueEc,0xec); FIELD(SpecialAction,Flag,0xf0); static_assert(sizeof(SpecialAction)==0xf8);
// TeletypeTextClass secondary reference-count vtable at +40.
struct Teletype { std::uint8_t Base00[0x40]; void* ReferenceVtable; std::uint8_t Base48[0x80]; std::uint32_t ValueC8,ValueCc; std::uint8_t FlagD0,PadD1[3]; std::uint32_t ValueD4,ValueD8; float FirstColor[4],SecondColor[4]; std::uint8_t PadFc[4]; game_stl::WString Text; std::uint8_t Primitive[0x40]; std::uint8_t Flag160,Pad161[7]; };
FIELD(Teletype,ReferenceVtable,0x40); FIELD(Teletype,ValueC8,0xc8); FIELD(Teletype,ValueCc,0xcc); FIELD(Teletype,FlagD0,0xd0); FIELD(Teletype,ValueD4,0xd4); FIELD(Teletype,ValueD8,0xd8); FIELD(Teletype,FirstColor,0xdc); FIELD(Teletype,SecondColor,0xec); FIELD(Teletype,Text,0x100); FIELD(Teletype,Primitive,0x120); FIELD(Teletype,Flag160,0x160); static_assert(sizeof(Teletype)==0x168);
// AIPlanningSystemClass object-ID hash; bucket traversal starts at its last node.
struct IdObject { std::uint8_t Pad00[0xd8]; std::uint32_t Id; };
FIELD(IdObject,Id,0xd8);
struct IdNode { IdNode* Next; IdNode* Previous; IdObject* Object; std::int32_t State; };
FIELD(IdNode,Next,0); FIELD(IdNode,Previous,8); FIELD(IdNode,Object,0x10); FIELD(IdNode,State,0x18);
struct IdBucket { IdNode* First; IdNode* Last; };
struct IdMap { std::uint8_t Pad00[8]; IdNode* Head; std::uint64_t Size; IdBucket* Buckets; std::uint8_t Pad20[0x10]; std::uint64_t Mask; std::uint64_t BucketCount; };
FIELD(IdMap,Head,8); FIELD(IdMap,Buckets,0x18); FIELD(IdMap,Mask,0x30); static_assert(sizeof(IdMap)==0x40);
struct Planning { std::uint8_t Pad00[0x38]; void* ReferenceList; std::uint8_t Initialized; std::uint8_t Pad41[7]; IdMap Objects; };
FIELD(Planning,ReferenceList,0x38); FIELD(Planning,Initialized,0x40); FIELD(Planning,Objects,0x48);
struct RegistryNode { RegistryNode* Next; std::uint8_t Pad08[0x28]; IdObject* Object; };
FIELD(RegistryNode,Next,0); FIELD(RegistryNode,Object,0x30);
struct Registry { std::uint8_t Pad00[0x10]; RegistryNode* Head; };
FIELD(Registry,Head,0x10);
struct IdValue { IdObject* Object; std::int32_t State; std::uint32_t Pad0c; };
FIELD(IdValue,Object,0); FIELD(IdValue,State,8); static_assert(sizeof(IdValue)==0x10);
struct InsertResult { void* Node; std::uint8_t Inserted; std::uint8_t Pad09[7]; };
static_assert(sizeof(InsertResult)==0x10);
struct ProjectionOwner { std::uint8_t Pad00[0x60]; float Transform[3][4]; std::uint8_t Pad90[0xcc]; std::int32_t Samples; std::uint8_t Pad160[0x10]; float Projection[3][4]; };
FIELD(ProjectionOwner,Transform,0x60); FIELD(ProjectionOwner,Samples,0x15c); FIELD(ProjectionOwner,Projection,0x170);
}
namespace leaf {
void Enable_Internet_Start_Button_RE() {
    if(*reimpl::at<std::uint8_t>(0x140a60db1)==0 || *reimpl::at<std::int32_t>(0x140a60dcc)==0) return;
    *reimpl::at<std::int32_t>(0x140a60dcc)=0;
    game_stl::String name;
    name.Pointer=static_cast<char*>(game_stl::Game_New(0x20)); name.Size=0x1e; name.Capacity=0x1f;
    std::memcpy(name.Pointer,"IDC_INTERNET_START_GAME_BUTTON",0x1e); name.Pointer[0x1e]=0;
    Named_Control_Slot11_RA(engine::ui::Primary_GUI_Field<void,0>(),*reimpl::at<std::int32_t>(0x1409cf0b8),reinterpret_cast<const std::string*>(&name));
    game_stl::Tidy(&name);
}
REIMPL_REPLACE(0x14002b720,leaf::Enable_Internet_Start_Button_RE);
void* SpecialAbilityAction_Copy_RE(void* source) {
 return engine::modes::Clone_Action(source,engine::modes::Action_Kind::Special);
}
REIMPL_REPLACE(0x14071f3d0,leaf::SpecialAbilityAction_Copy_RE);
void* TeletypeText_Copy_RE(void* source) {return engine::graphics::Clone_Teletype_Text(source);}
REIMPL_REPLACE(0x1402783d0,leaf::TeletypeText_Copy_RE);
void AIPlanningSystem_Initialize_Objects_RE(void* self) {
    auto* p=static_cast<Planning*>(self); void* list=game_stl::Game_New(0x50);
    if(list) list=Construct_Plan_Reference_List_CY(list,self); p->ReferenceList=list;
    auto* registry=static_cast<Registry*>(engine::ai::Plan_Registry_Slot());
    for(auto* n=registry->Head->Next;n!=(static_cast<Registry*>(engine::ai::Plan_Registry_Slot()))->Head;n=n->Next) {
        auto* object=n->Object; const auto id=object->Id; auto& map=p->Objects;
        auto& bucket=map.Buckets[(static_cast<std::uint64_t>(id)^0xdeadbeefULL)&map.Mask];
        auto* node=bucket.Last; bool missing=node==map.Head;
        if(!missing) {
            while(id<node->Object->Id) { if(node==bucket.First) { missing=true; break; } node=node->Previous; }
            if(!missing) { if(node->Object->Id<id) missing=true; else { if(!node) node=map.Head; missing=node==map.Head; } }
        }
        if(missing) { IdValue value{object,-1,0}; InsertResult out; Insert_Object_Id_Dword_NN(&map,&out,&value); }
        else {
            const auto state=node->State;
            const auto negative=static_cast<std::int32_t>(0U-static_cast<std::uint32_t>(state));
            if((state<0 && negative<=1) || state==1) node->State=-1;
        }
    }
    p->Initialized=1;
}
REIMPL_REPLACE(0x1406bb1a0,leaf::AIPlanningSystem_Initialize_Objects_RE);
// Signal listeners are attached only after fixup. An unresolved ID in
// either target slot would look like a live subscription during rollback.
static std::uint8_t Read_Evaluator_Target_RE(ChunkReaderClass* reader,std::uint64_t& target) {
    std::uint64_t saved=0;
    target=0;
    if (!reader->Read(&saved,sizeof saved,nullptr)) return 0;
    if (saved) foundation::enqueue_reference_fixup(reinterpret_cast<std::uint64_t>(&target),saved,0,0);
    return 1;
}
std::uint32_t ObjectPerceptualEvaluator_Load_RE(void* self,void* input) {
    auto* p=static_cast<ObjectEvaluator*>(self); auto* reader=static_cast<ChunkReaderClass*>(input);
    if(reader->Cur_Chunk_Id()!=0x10000) return Load_Perceptual_Evaluator_QT(self,input)&0xffffff01U;
    std::uint8_t ok=1;
    while(reader->Open_Micro_Chunk()) {
        switch(reader->Cur_Micro_Chunk_Id()) {
        case 0:
            ok &= Read_Evaluator_Target_RE(reader,p->Object);
            break;
        case 1: {
            std::uint64_t saved=0; ok &= static_cast<std::uint8_t>(reader->Read(&saved,8,nullptr));
            foundation::register_saved_identity(saved,self?reinterpret_cast<std::uint64_t>(p->Identity):0); break;
        }
        default: break;
        }
        reader->Close_Micro_Chunk();
    }
    foundation::enqueue_completion_callback(reinterpret_cast<void*>(&leaf::Evaluator_Gather_Nearby_SG),self);
    return ok&1U;
}
REIMPL_REPLACE(0x1406d8120,leaf::ObjectPerceptualEvaluator_Load_RE);
std::uint32_t LocationPerceptualEvaluator_Load_RE(void* self,void* input) {
    auto* p=static_cast<LocationEvaluator*>(self); auto* reader=static_cast<ChunkReaderClass*>(input);
    foundation::enqueue_completion_callback(reinterpret_cast<void*>(&leaf::Fixup_Virtual_Pointer_RY),self);
    if(reader->Cur_Chunk_Id()!=0x10000) return Load_Perceptual_Evaluator_QT(self,input)&0xffffff01U;
    std::uint8_t ok=1;
    while(reader->Open_Micro_Chunk()) {
        switch(reader->Cur_Micro_Chunk_Id()) {
        case 0: {
            std::uint64_t saved=0; ok &= static_cast<std::uint8_t>(reader->Read(&saved,8,nullptr));
            foundation::register_saved_identity(saved,self?reinterpret_cast<std::uint64_t>(p->Identity):0); break;
        }
        case 1:
            ok &= Read_Evaluator_Target_RE(reader,p->Object);
            break;
        case 2: reader->Read(p->Location,0x10,nullptr); break; // Result intentionally ignored.
        case 3: ok &= static_cast<std::uint8_t>(reader->Read(&p->X,4,nullptr)); ok &= static_cast<std::uint8_t>(reader->Read(&p->Y,4,nullptr)); ok &= static_cast<std::uint8_t>(reader->Read(&p->Z,4,nullptr)); break;
        default: ok=0; break;
        }
        reader->Close_Micro_Chunk();
    }
    return ok&1U;
}
REIMPL_REPLACE(0x14072fa10,leaf::LocationPerceptualEvaluator_Load_RE);
std::uint8_t LocationPerceptualEvaluator_Save_RE(void* self,void* output,std::uint8_t mode) {
    auto* p=static_cast<LocationEvaluator*>(self); auto* w=static_cast<ChunkWriterClass*>(output);
    std::uint8_t ok=static_cast<std::uint8_t>(PerceptualEvaluatorClass_Save_NQ(self,output,mode));
    ok &= static_cast<std::uint8_t>(w->Begin_Chunk(0x10000));
    std::uint64_t identity=self?reinterpret_cast<std::uint64_t>(p->Identity):0;
    ok &= static_cast<std::uint8_t>(w->Begin_Micro_Chunk(0)); ok &= static_cast<std::uint8_t>(w->Write(&identity,8,nullptr)); ok &= static_cast<std::uint8_t>(w->End_Micro_Chunk()); foundation::note_saved_identity(identity);
    ok &= static_cast<std::uint8_t>(w->Begin_Micro_Chunk(1)); ok &= static_cast<std::uint8_t>(w->Write(&p->Object,8,nullptr)); ok &= static_cast<std::uint8_t>(w->End_Micro_Chunk());
    ok &= static_cast<std::uint8_t>(w->Begin_Micro_Chunk(2)); ok &= static_cast<std::uint8_t>(w->Write(p->Location,0x10,nullptr)); ok &= static_cast<std::uint8_t>(w->End_Micro_Chunk());
    ok &= static_cast<std::uint8_t>(w->Begin_Micro_Chunk(3)); ok &= static_cast<std::uint8_t>(w->Write(&p->X,4,nullptr)); ok &= static_cast<std::uint8_t>(w->Write(&p->Y,4,nullptr)); ok &= static_cast<std::uint8_t>(w->Write(&p->Z,4,nullptr)); ok &= static_cast<std::uint8_t>(w->End_Micro_Chunk());
    ok &= static_cast<std::uint8_t>(w->End_Chunk()); return ok;
}
REIMPL_REPLACE(0x140730300,leaf::LocationPerceptualEvaluator_Save_RE);
std::uint8_t PlanetAITargetLocation_Save_RE(void* self,void* output) {
    auto* p=static_cast<PlanetTarget*>(self); auto* w=static_cast<ChunkWriterClass*>(output);
    std::uint8_t ok=static_cast<std::uint8_t>(w->Begin_Chunk(3))&1U;
    std::uint64_t identity=reinterpret_cast<std::uint64_t>(self);
    ok &= static_cast<std::uint8_t>(w->Begin_Micro_Chunk(1)); ok &= static_cast<std::uint8_t>(w->Write(&identity,8,nullptr)); ok &= static_cast<std::uint8_t>(w->End_Micro_Chunk()); foundation::note_saved_identity(identity);
    identity=self?reinterpret_cast<std::uint64_t>(p->Identity):0;
    ok &= static_cast<std::uint8_t>(w->Begin_Micro_Chunk(2)); ok &= static_cast<std::uint8_t>(w->Write(&identity,8,nullptr)); ok &= static_cast<std::uint8_t>(w->End_Micro_Chunk()); foundation::note_saved_identity(identity);
    ok &= static_cast<std::uint8_t>(w->Begin_Micro_Chunk(0)); ok &= static_cast<std::uint8_t>(w->Write(&p->Object,8,nullptr)); ok &= static_cast<std::uint8_t>(w->End_Micro_Chunk()); ok &= static_cast<std::uint8_t>(w->End_Chunk());
    if(p->Ranges) { ok &= static_cast<std::uint8_t>(w->Begin_Chunk(4)); ok &= static_cast<std::uint8_t>(Save_Ranges_And_Bitsets_PV(p->Ranges,output)); ok &= static_cast<std::uint8_t>(w->End_Chunk()); }
    return ok;
}
REIMPL_REPLACE(0x140665d80,leaf::PlanetAITargetLocation_Save_RE);
std::uint8_t StoryEventEnter_Save_RE(void* self,void* output) {
    auto* p=static_cast<StoryNames*>(self); auto* w=static_cast<ChunkWriterClass*>(output);
    std::uint8_t ok=static_cast<std::uint8_t>(w->Begin_Chunk(0x19))&1U;
    ok &= StoryEventClass_Save(self,output); ok &= static_cast<std::uint8_t>(w->End_Chunk()); ok &= static_cast<std::uint8_t>(w->Begin_Chunk(0x1a));
    for(std::uint32_t i=0;static_cast<std::uint64_t>(i)<p->FirstNames.size();++i) {
        ok &= static_cast<std::uint8_t>(w->Begin_Micro_Chunk(0x25)); ok &= static_cast<std::uint8_t>(w->Write_String(p->FirstNames.First[i].c_str(),nullptr)); ok &= static_cast<std::uint8_t>(w->End_Micro_Chunk());
    }
    ok &= static_cast<std::uint8_t>(w->Begin_Micro_Chunk(0x27)); ok &= static_cast<std::uint8_t>(w->Write(&p->Value,4,nullptr)); ok &= static_cast<std::uint8_t>(w->End_Micro_Chunk());
    ok &= static_cast<std::uint8_t>(w->Begin_Micro_Chunk(0x2e)); ok &= static_cast<std::uint8_t>(w->Write(&p->Flag,1,nullptr)); ok &= static_cast<std::uint8_t>(w->End_Micro_Chunk()); ok &= static_cast<std::uint8_t>(w->End_Chunk());
    return ok;
}
REIMPL_REPLACE(0x140463690,leaf::StoryEventEnter_Save_RE);
bool StoryEventHeroMove_Matches_RE(void* self,void* hero,void* destination) {
    auto* p=static_cast<StoryNames*>(self); if(p->Event!=0x3e) return false;
    if(hero) {
        auto* type=static_cast<NamedType*>(GameObject_Get_Effective_Type_OV(hero));
        if(!Has_Name(p->FirstNames.First,p->FirstNames.size(),type->Name)) return false;
    }
    if(p->SecondNames.size()==0) return false;
    auto* object=static_cast<TypedObject*>(destination);
    return Has_Name(p->SecondNames.First,p->SecondNames.size(),object->Type->Name);
}
REIMPL_REPLACE(0x140452710,leaf::StoryEventHeroMove_Matches_RE);
bool StoryEventEnter_Matches_RE(void* self,void* object,void* destination) {
    if(!destination) return false; auto* p=static_cast<StoryNames*>(self);
    if(object) {
        auto* type=static_cast<NamedType*>(GameObject_Get_Effective_Type_OV(object)); game_stl::String name;
        // The original explicitly makes a game-allocator string copy.
        Copy_String_Construct(&name,&type->Name);
        const auto count=p->SecondNames.size(); const auto size=name.Size; const auto capacity=name.Capacity;
        const char* heap=name.Pointer; bool found=false;
        for(std::uint32_t i=0;static_cast<std::uint64_t>(i)<count;++i) {
            auto& item=p->SecondNames.First[i];
            if(item.Size==size && std::memcmp(item.c_str(),capacity>=16?heap:name.Buffer,static_cast<std::size_t>(item.Size))==0) { found=true; break; }
        }
        // No reset follows this deallocation in the original.
        if(capacity>=16) game_stl::Deallocate_Bytes(name.Pointer,capacity+1);
        if(!found) return false;
    }
    if(p->FirstNames.size()==0) return false;
    return Has_Name(p->FirstNames.First,p->FirstNames.size(),static_cast<TypedObject*>(destination)->Type->Name);
}
REIMPL_REPLACE(0x1404529f0,leaf::StoryEventEnter_Matches_RE);
void Set_Sampling_Projection_RE(void* self,std::int32_t x,std::int32_t y,std::int32_t samples,std::int32_t scale) {
    auto* p=static_cast<ProjectionOwner*>(self); p->Samples=samples;
    // Two full 0x30-byte matrix locals, rsp+20..50 and rsp+50..80.
    float matrix[3][4]{}; float inverse[3][4];
    const float step=1.0f/std::sqrt(static_cast<float>(samples));
    const float size=1.0f/(static_cast<float>(scale)*step);
    matrix[0][0]=size; matrix[1][1]=size; matrix[2][2]=size;
    matrix[0][3]=(1.0f-static_cast<float>(x)*step)*size;
    matrix[1][3]=(1.0f-static_cast<float>(y)*step)*size;
    Invert_Affine_Matrix_RC(matrix,inverse);
    for(std::size_t i=0;i<3;++i) {
        const float a=inverse[i][0],b=inverse[i][1],c=inverse[i][2];
        p->Projection[i][0]=(a*p->Transform[0][0]+b*p->Transform[1][0])+c*p->Transform[2][0];
        p->Projection[i][1]=(b*p->Transform[1][1]+a*p->Transform[0][1])+c*p->Transform[2][1];
        p->Projection[i][2]=(a*p->Transform[0][2]+b*p->Transform[1][2])+c*p->Transform[2][2];
        p->Projection[i][3]=(a*p->Transform[0][3]+b*p->Transform[1][3])+(c*p->Transform[2][3]+inverse[i][3]);
    }
}
REIMPL_REPLACE(0x14014fb60,leaf::Set_Sampling_Projection_RE);
// std::codecvt_utf8<wchar_t,1114111,0>::do_length, vtable 1408a2378 slot 9.
std::uint32_t Utf8_Complete_Character_Bytes_RE(void*,std::uint8_t* state,const std::uint8_t* begin,const std::uint8_t* end,std::uint64_t count) {
    const auto* consumed=begin;
    while(count && consumed!=end) {
        const auto* cursor=consumed; bool complete=false;
        // The original uses a two-byte output window: at most one code point
        // per outer iteration, without rejecting overlong encodings/surrogates.
        const std::uint32_t lead=*cursor; std::uint32_t value=lead;
        if(lead<0x80) ++cursor;
        else {
            if(lead<0xc0) break;
            std::uint32_t continuation;
            if(lead<0xe0) { value &= 0x1f; continuation=1; }
            else if(lead<0xf0) { value &= 0xf; continuation=2; }
            else if(lead<0xf8) { value &= 7; continuation=3; }
            else { value &= 3; continuation=lead<0xfc?4:5; }
            if(end-cursor<static_cast<std::ptrdiff_t>(continuation+1)) break;
            ++cursor;
            bool invalid=false;
            do { const auto byte=*cursor; if(static_cast<std::uint32_t>(byte)-0x80U>0x3fU) { invalid=true; break; } value=(value<<6)|(byte&0x3fU); ++cursor; } while(--continuation);
            if(invalid) break;
        }
        if(*state==0) *state=1;
        if(value>0x10ffff) break;
        complete=true;
        if(cursor==consumed) break;
        consumed=cursor; if(complete) --count;
    }
    const auto bytes=consumed-begin;
    return bytes>0x7fffffff?0x7fffffffU:static_cast<std::uint32_t>(bytes);
}
REIMPL_REPLACE(0x1405826b0,leaf::Utf8_Complete_Character_Bytes_RE);
} // namespace leaf
