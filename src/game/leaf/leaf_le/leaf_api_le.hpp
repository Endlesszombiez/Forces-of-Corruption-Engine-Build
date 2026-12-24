#pragma once
#include <cstdint>

namespace leaf {
void* DrainLifeAbilityClass_Deleting_Destroy(void* self, std::uint32_t flags); // 0x14071abe0
bool DrainLifeAbilityClass_Can_Target(void* self, void* source, void* target); // 0x14071b4b0
float DrawLineSegmentClass_Get_Corners(void* self, float* corners); // 0x140277e40
void* DrawPrimitiveClass_Deleting_Destroy(void* self, std::uint32_t flags); // 0x14026ee80
float* DrawTextClass_Get_Texture_Rect(void* self, std::uint32_t* left, float* width, std::uint32_t* top, float* height); // 0x14025b9a0
void* EatAttackAbilityClass_Deleting_Destroy(void* self, std::uint32_t flags); // 0x1406f7b10
void* EnergyWeaponAttackAbilityClass_Deleting_Destroy(void* self, std::uint32_t flags); // 0x1406f9a10
std::uint32_t EnhanceDefenseAbilityClass_Remove_Modifiers(void* self, void* object, void* target); // 0x1406fae20
void* SpecialAbilityEventFactoryClass_Create(void* self); // 0x1404b4170
void ExploreAreaBlockStatus_Receive_Signal(void* receiver, void* source, std::uint32_t signal); // 0x1406b0920
std::uint8_t ExploreAreaBlockStatus_Save(void* self, void* context, void* writer); // 0x1406b0a10
void* ForceHealingAbilityClass_Deleting_Destroy(void* self, std::uint32_t flags); // 0x1406fb850
void* ForceLightningAbilityClass_Deleting_Destroy(void* self, std::uint32_t flags); // 0x1406fcbc0
float FreeStoreInstantiationMarshallerClass_Score(void* self, std::int32_t index, void* context); // 0x140728560
void* GUIGadgetClass_Deleting_Destroy(void* self, std::uint32_t flags); // 0x1401e3d90
std::uint64_t GUIGadgetProgressbarClass_Handle_Event(void* self, void* event); // 0x1401f2ba0
void GUIGadgetProgressbarClass_Set_Visible(void* self, std::uint8_t visible); // 0x1401f2f30
void GUIGadgetVScrollbarClass_Set_Inactive_Colors(void* self); // 0x1401ec8e0
std::uint32_t GalaxyWideUpgradeAbilityClass_Apply_Changes(void* self, void* source, void* target, void* remove_player, void* apply_player); // 0x1406ff850

// Entry-point appends for already recovered anonymous-namespace helpers.
void* Construct_List_Record_LE_Entry(void* self, void* source); // 0x1404b3db0
void* Init_Pair_From_Value_LE_Entry(void* self, std::uint64_t value); // 0x1404bdf20
void* Init_Object_With_Two_Vectors_And_Name_LE_Entry(void* self); // 0x140522d70
std::int32_t Lookup_Value08_Or_Minus_One_LE_Entry(void* self); // 0x14028a910
} // namespace leaf
