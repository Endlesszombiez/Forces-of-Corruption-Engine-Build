#include "ability_runtime.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_in/leaf_api_in.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/audio/sfx_event_reference.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <new>
#include <string>
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
namespace {
struct NameReferences { std::uint8_t Storage[0x20]; };
struct Pair { std::uint64_t First, Second; };
struct SpecialAbilityView {
    void* PrimaryVTable; void* SecondaryVTable;
    std::uint32_t Field10; std::uint8_t Unwritten14[4];
    std::string Name;
    std::uint64_t Mode38; std::uint16_t Flags40; std::uint8_t Flag42, Unwritten43[5];
    std::uint64_t Field48, Field50; std::uint32_t Field58; std::uint8_t Unwritten5c[4];
    std::uint64_t Field60; NameReferences FirstReferences; std::uint64_t Field88;
    NameReferences SecondReferences; std::uint64_t FieldsB0[9];
    Pair PairF8; std::uint64_t Fields108[3]; Pair Pair120; std::uint64_t Fields130[3];
    SFXEventReferenceClass FirstSFX, SecondSFX;
    std::uint16_t Flags168; std::uint8_t Flag16a, Unwritten16b[5]; std::uint64_t Field170;
};
static_assert(sizeof(SpecialAbilityView)==0x178);
static_assert(offsetof(SpecialAbilityView,Name)==0x18 && offsetof(SpecialAbilityView,Mode38)==0x38);
static_assert(offsetof(SpecialAbilityView,FirstReferences)==0x68 && offsetof(SpecialAbilityView,SecondReferences)==0x90);
static_assert(offsetof(SpecialAbilityView,FieldsB0)==0xb0 && offsetof(SpecialAbilityView,PairF8)==0xf8);
static_assert(offsetof(SpecialAbilityView,Pair120)==0x120 && offsetof(SpecialAbilityView,FirstSFX)==0x148);
static_assert(offsetof(SpecialAbilityView,Flags168)==0x168 && offsetof(SpecialAbilityView,Field170)==0x170);
}
namespace game {
void* Construct_Special_Ability(void* self) {
    auto* ability=static_cast<SpecialAbilityView*>(self);
    std::uint64_t preservedSSO;
    std::memcpy(&preservedSSO,reinterpret_cast<const std::uint8_t*>(&ability->Name)+8,8);
    new (&ability->Name) std::string;
    std::memcpy(reinterpret_cast<std::uint8_t*>(&ability->Name)+8,&preservedSSO,8);
    // Native clears the first eight SSO bytes, leaving the remaining eight.
    std::memset(&ability->Name,0,8);
    ability->Field10=0;
    engine::abilities::Install_Base_Table(self);
    ability->Mode38=0; ability->Flags40=1; ability->Flag42=0;
    ability->Field48=0; ability->Field50=0; ability->Field58=0; ability->Field60=0;
    unsigned prefix=0;
    try {
    leaf::Construct_NameRef_Vector_Register_Flag(&ability->FirstReferences);prefix=1;
    ability->Field88=0;
    leaf::Construct_NameRef_Vector_Register_Flag(&ability->SecondReferences);prefix=2;
    for(auto& field:ability->FieldsB0) field=0;
    leaf::Clear_Pair16_Base(&ability->PairF8);
    for(auto& field:ability->Fields108) field=0;
    leaf::Clear_Pair16_Base(&ability->Pair120);
    for(auto& field:ability->Fields130) field=0;
    new (&ability->FirstSFX) SFXEventReferenceClass;prefix=3;
    new (&ability->SecondSFX) SFXEventReferenceClass;
    ability->Flags168=0; ability->Flag16a=0; ability->Field170=0;
    }catch(...){
        if(prefix>=3)ability->FirstSFX.~SFXEventReferenceClass();
        if(prefix>=2)leaf::Remove_From_Global_Vector_Then_Destroy(&ability->SecondReferences);
        if(prefix>=1)leaf::Remove_From_Global_Vector_Then_Destroy(&ability->FirstReferences);
        ability->Name.~basic_string();engine::abilities::Install_Destroyed_Table(self);throw;
    }
    return self;
}
REIMPL_REPLACE(0x14048c780,Construct_Special_Ability);
}

namespace game {
void Destroy_Special_Ability(void* self) {
    auto* ability=static_cast<SpecialAbilityView*>(self);
    engine::abilities::Install_Base_Table(self);
    ability->Name.clear();
    ability->Mode38 &= 0xffffffffull;
    ability->Flags40=0; ability->Flag42=0;
    ability->Flags168 &= 0x00ff; ability->Flag16a=0; ability->Field170=0;
    ability->Field60=0; ability->Field88=0;
    for(auto& field:ability->FieldsB0) field=0;
    ability->Flags168=0;
    ability->SecondSFX.~SFXEventReferenceClass();
    ability->FirstSFX.~SFXEventReferenceClass();
    leaf::Tidy_Vector_Of_Strings_IY(ability->Fields130);
    leaf::Release_Owned_Pointer_Base(reinterpret_cast<void**>(&ability->Pair120.First));
    leaf::Tidy_Vector_Of_Strings_IY(ability->Fields108);
    leaf::Release_Owned_Pointer_Base(reinterpret_cast<void**>(&ability->PairF8.First));
    leaf::Remove_From_Global_Vector_Then_Destroy(&ability->SecondReferences);
    leaf::Remove_From_Global_Vector_Then_Destroy(&ability->FirstReferences);
    std::uint8_t preservedSSO[16];
    std::memcpy(preservedSSO,&ability->Name,sizeof(preservedSSO));
    ability->Name.~basic_string();
    // Native restores only size/capacity/first byte, preserving the rest of SSO.
    new (&ability->Name) std::string;
    std::memcpy(&ability->Name,preservedSSO,sizeof(preservedSSO));
    ability->Name.data()[0]=0;
    engine::abilities::Install_Destroyed_Table(self);
}
REIMPL_REPLACE(0x14048c8d0,Destroy_Special_Ability);
}
