#pragma once
// GameObjectClass method round b (0x140388000-0x1403b0000 slice assigned to
// go_b). Free functions taking the object as the first argument; each one is
// registered with REIMPL_REPLACE in the matching .cpp.
#include <cstdint>

#include "game/gameobject/game_object.hpp"

namespace gameobject {

// 0x140395b00: returns the low byte of Unknown288 sign-extended (movsx).
std::int32_t Get_Byte_288_Signed(GameObjectClass* object);

// 0x1403a52e0: stores the game mode pointer at +0x2b8 (Mode).
void Set_Mode(GameObjectClass* object, void* mode);

// 0x1403963f0: walks the Unknown2B0 link chain starting at object and returns
// the first object whose marker (high byte of Unknown330[2], offset 0x335) is
// not 0xff, or nullptr if the chain has no planet.
GameObjectClass* Find_Chain_Object_With_Marker(GameObjectClass* object);

// 0x14039b1a0: true when Unknown2B0 is set and its byte at +0x348 (low byte of
// Unknown330[12]) is not 0xff.
bool Has_Link_Object_With_Byte_348(GameObjectClass* object);

// 0x1403a44f0: byte at SpecialAbilityData+0x99 (high byte of Value_98), or 0
// when the object has no special ability data. Zero-extended (movzx eax).
std::uint32_t Get_Special_Ability_Byte_99(GameObjectClass* object);

// 0x1403a8ba0: stores a float into LightEffectData+0x24 when the data exists.
void Set_Light_Effect_Float_24(GameObjectClass* object, float value);

// 0x140397640: squared distance from the object position (+0x78..+0x80) to a
// point given as three floats. Returns a double (xmm0).
double Get_Squared_Distance_To_Point(GameObjectClass* object, const float* point);

// 0x14038c6e0: adds delta to Field_34 of the garrison data (created on demand
// through Create_Garrison_Data). Without a null check after creation, as in
// the original.
void Add_To_Garrison_Field34(GameObjectClass* object, std::int32_t delta);

// 0x1403ac0c0: if LightEffectData+0x30 holds an object, destroys it through
// 0x140391310 (flag true) and clears the slot.
void Release_Light_Effect_Object(GameObjectClass* object);

// 0x1403a86d0: clamps value to [0, 1] and stores it as a float at
// SpecialAbilityData+0x88. NaN passes through unchanged (asm comiss order).
void Set_Special_Ability_Float_88_Clamped(GameObjectClass* object, float value);

// 0x140397f60: for the two type behavior indices (Type_Behavior_Index with 0
// and 1) takes Slots[index]; when its Value is set and its flag byte is
// nonzero, ANDs in bit 0 of 0x140565970(Value, value). Returns the combined
// bool; a slot that is not checked leaves the result unchanged.
bool Check_Type_Slots(GameObjectClass* object, std::int32_t value);

// 0x1403a8ad0: sets the float at +0x5c (Unknown5C bits) to the speed-scaled
// value clamped to [0, base], where base = 0x1403727a0(Type, object). When the
// value changed and the owner matches the global at 0x140a286f0, sets bit 0 of
// Flags3A0. Then tail-calls 0x140396df0 (the result is not used).
void Update_Scaled_Unknown5C(GameObjectClass* object, float scale);

// 0x1403a8bd0: state 0 turns LightEffectData off: the block is destroyed when
// its Value30 and Object slots are both empty, otherwise only Value08 is cleared.
// Any other state creates the block on demand and stores the state in Value08.
void Set_Light_Effect_State(GameObjectClass* object, std::int32_t state);

}  // namespace gameobject
