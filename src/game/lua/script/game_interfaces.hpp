#include "game/foundation/enum_conversion.hpp"
#include "game/foundation/bitfield_enums.hpp"
#include "game/modes/manager.hpp"
#pragma once
#include "game/foundation/fixed_enums.hpp"
// Game classes that script bindings call only through their vtables. Each
// one is declared as a partial vtable (the pattern of render/
// model_hierarchy.hpp): only the identified slots are named, every function
// pointer takes the object first, and offsets are asserted. Nothing here is
// constructed or replaced; the objects belong to the original game.
//
// Orchestrator-owned: workers read this header and report missing slots.
#include <cstddef>
#include <cstdint>

#include "core/hook.hpp"
#include "game/statics/msvc_stl.hpp"

class GameObjectClass;

namespace game {

// --- Game modes ----------------------------------------------------------
// GameModeClass (vtable 0x1408651c8, abstract) with GalacticModeClass
// (0x1408762c0), LandModeClass (0x1408673a0) and SpaceModeClass
// (0x1408792f8), 89 slots each. The active mode is the pointer at
// 0x140b15418 (Active_Game_Mode); the manager object around it is at
// 0x140b153e0 (leaf::Find_Child_By_Id(manager, 0) gives the galactic mode).

// tSubGameModeType: what slot 28 returns (the conversion table for its
// names is Sub_Game_Mode_Types below).
enum class SubGameModeType : std::int32_t {
    Galactic = 0,   // GalacticModeClass slot 28 (0x14017d070, xor eax)
    Land = 1,       // LandModeClass slot 28 (0x14018ceb0)
    Space = 2,      // SpaceModeClass slot 28 (0x14018cec0)
};

struct GameModeClass;
struct GameModeVTable {
    void* Slots00To27[28];
    // Slot 28: the mode's SubGameModeType (int in eax).
    SubGameModeType (*Get_Sub_Mode_Type)(GameModeClass* self);
    void* Slot29;
    // Slot 30: false for galactic (0x14013b7d0), true for land and space
    // (0x14017dc70). It reads no argument: callers that still hold their
    // own rdx/r8 at the call pass nothing to it.
    bool (*Is_Tactical)(GameModeClass* self);
    void* Slots31To67[37];
    // Slot 68: hash lookup keyed by a player id (callers pass PlayerClass
    // +0x4c); -1 gives null. Land 0x1403b7d40, space 0x1404d7610, galactic
    // returns null (0x14017d070). Fire_Special_Weapon uses the record it
    // returns; its layout is not declared.
    void* (*Get_Player_Record)(GameModeClass* self, std::int32_t player_id);
    // Slot 69: the mode's movement coordinator system (land +0x388, space
    // +0x380, galactic null). Callers pass it to Find_Group_For_Object_BX
    // (0x140426140) and to the coordinator routines at 0x140426010.
    void* (*Get_Movement_Coordinator_System)(GameModeClass* self);
    // Slot 70: land +0x390, null otherwise. Meaning not identified.
    void* (*Unknown_Slot_70)(GameModeClass* self);
};
static_assert(offsetof(GameModeVTable, Get_Sub_Mode_Type) == 0xe0);
static_assert(offsetof(GameModeVTable, Is_Tactical) == 0xf0);
static_assert(offsetof(GameModeVTable, Get_Player_Record) == 0x220);
static_assert(offsetof(GameModeVTable, Get_Movement_Coordinator_System) == 0x228);
static_assert(offsetof(GameModeVTable, Unknown_Slot_70) == 0x230);

struct GameModeClass {
    GameModeVTable* VTable;
    SubGameModeType Get_Sub_Mode_Type() { return VTable->Get_Sub_Mode_Type(this); }
    bool Is_Tactical() { return VTable->Is_Tactical(this); }
    void* Get_Player_Record(std::int32_t player_id) { return VTable->Get_Player_Record(this, player_id); }
    void* Get_Movement_Coordinator_System() { return VTable->Get_Movement_Coordinator_System(this); }
};

// The active game mode (may be null between modes). Read it at every use,
// as the original does: it changes when modes switch.
inline GameModeClass* Active_Game_Mode() { return *engine::modes::Manager_Field<GameModeClass*,0x38>(); }

// --- Enum name tables ----------------------------------------------------
// EnumConversionClass<T>: a name <-> value table. Slot 4 looks a name up;
// slot 5 gives the name of a value. Every int-valued instantiation shares
// 0x1401dc260 / 0x1401dc0c0; the 64-bit flag enums (GameObjectPropertiesType,
// GameObjectCategoryType) use 0x14046e900 / 0x14046e570. Created by
// 0x14046ea70, freed by 0x14046f8a0; each global below holds a pointer.
template <class T> struct EnumConversionClass;
template <class T> struct EnumConversionVTable {
    void* Slots0To3[4];
    // Slot 4: true and *out = value when `name` is in the table; false and
    // *out untouched otherwise (callers that read *out on failure see
    // whatever they stored before the call).
    bool (*String_To_Enum)(EnumConversionClass<T>* self, const game_stl::String* name, T* out);
    // Slot 5: constructs the value's name in *result and returns result.
    game_stl::String* (*Enum_To_String)(EnumConversionClass<T>* self, game_stl::String* result, T value);
};
static_assert(offsetof(EnumConversionVTable<std::int32_t>, String_To_Enum) == 0x20);
static_assert(offsetof(EnumConversionVTable<std::int32_t>, Enum_To_String) == 0x28);

template <class T> struct EnumConversionClass {
    EnumConversionVTable<T>* VTable;
    bool String_To_Enum(const game_stl::String* name, T* out) { return VTable->String_To_Enum(this, name, out); }
    game_stl::String* Enum_To_String(game_stl::String* result, T value) {
        return VTable->Enum_To_String(this, result, value);
    }
};

// EnumConversionClass<UnitAbilityType> (vtable 0x1408a6d88).
inline EnumConversionClass<std::int32_t>* Unit_Ability_Types() {
    return *reinterpret_cast<EnumConversionClass<std::int32_t>**>(&foundation::Fixed_Enum_Slot(foundation::Fixed_Enum::Unit_Ability));
}
// EnumConversionClass<GameObjectPropertiesType> (vtable 0x140873080): 64-bit flags.
inline EnumConversionClass<std::uint64_t>* Game_Object_Property_Types() {
    return reinterpret_cast<EnumConversionClass<std::uint64_t>*>(foundation::Object_Bitfield_Slot(foundation::Object_Bitfield::Property));
}
// EnumConversionClass<ModelClass::EmitterType> (vtable 0x140859798).
inline EnumConversionClass<std::int32_t>* Emitter_Types() {
    return *reinterpret_cast<EnumConversionClass<std::int32_t>**>(&foundation::Fixed_Enum_Slot(foundation::Fixed_Enum::Emitter_Type));
}
// EnumConversionClass<ModelAnimType> (vtable 0x14085a290).
inline EnumConversionClass<std::int32_t>* Model_Anim_Types() {
    return *reinterpret_cast<EnumConversionClass<std::int32_t>**>(&foundation::Fixed_Enum_Slot(foundation::Fixed_Enum::Model_Animation));
}
// EnumConversionClass<GameObjectCategoryType> (vtable 0x140872ec0): 64-bit flags.
inline EnumConversionClass<std::uint64_t>* Game_Object_Category_Types() {
    return reinterpret_cast<EnumConversionClass<std::uint64_t>*>(foundation::Object_Bitfield_Slot(foundation::Object_Bitfield::Category));
}
// EnumConversionClass<AIGoalCategoryType> (vtable 0x140872de0).
inline EnumConversionClass<std::int32_t>* AI_Goal_Category_Types() {
    return static_cast<EnumConversionClass<std::int32_t>*>(foundation::Startup_Enum_Slot(foundation::Startup_Enum::Goal_Category));
}
// EnumConversionClass<DifficultyLevelType> (vtable 0x1408a6cd0).
inline EnumConversionClass<std::int32_t>* Difficulty_Level_Types() {
    return reinterpret_cast<EnumConversionClass<std::int32_t>*>(foundation::Fixed_Enum_Slot(foundation::Fixed_Enum::Difficulty));
}
// EnumConversionClass<tSubGameModeType> (vtable 0x1408a6d28).
inline EnumConversionClass<SubGameModeType>* Sub_Game_Mode_Types() {
    return reinterpret_cast<EnumConversionClass<SubGameModeType>*>(foundation::Fixed_Enum_Slot(foundation::Fixed_Enum::Subgame_Mode));
}

// --- AI target locations -------------------------------------------------
// AITargetLocationClass (abstract; no RTTI of its own): PlanetAITarget-
// LocationClass (0x1408b4780), TacticalUnitAITargetLocationClass
// (0x1408ce4a0), TacticalRegionAITargetLocationClass (0x1408ce548). The
// script view is AITargetLocationWrapper (lua_script.hpp), Target at +0x38.
struct AITargetLocationClass;
struct AITargetLocationVTable {
    void* Slots0To3[4];
    // Slot 4: (flags, out) -> bool. Region 0x140725730 returns false when
    // (flags & 0x10); unit 0x140724ef0 and planet 0x140665a30 fill `out`
    // (planet: false when the object or out is null). Meaning not
    // identified; reproduce the call as the original makes it.
    bool (*Unknown_Slot_4)(AITargetLocationClass* self, std::uint32_t flags, void* out);
    // Slot 5: leaf::Find_Int_Keyed_Value(self +0x10, key) with the key from
    // the target (unit +0x34, region +0x18, planet object +0xb8 -> +0x354).
    std::uint64_t (*Unknown_Slot_5)(AITargetLocationClass* self);
    // Slot 6: the targeted object (planet / unit: the qword at +0x28,
    // 0x1406021a0); null for a region (0x14017d070).
    GameObjectClass* (*Get_Target_Object)(AITargetLocationClass* self);
    // Slot 7: the pointer at +0x30 (planet and region, 0x140665760); null
    // for a unit (0x14017d070).
    void* (*Unknown_Slot_7)(AITargetLocationClass* self);
    void* Slots8To9[2];
    // Slot 10: constructs the target's name in *result and returns result
    // (unit/planet 0x140665690: the object's name, or "Unknown Target";
    // region 0x1407254b0: the region name through a global table).
    game_stl::String* (*Get_Name)(AITargetLocationClass* self, game_stl::String* result);
    void* Slots11To12[2];
    // Slot 13: three floats (X, Y, Z): unit/planet object +0x78
    // (0x140665750), region +0x1c (0x1407254e0).
    const float* (*Get_Position)(AITargetLocationClass* self);
};
static_assert(offsetof(AITargetLocationVTable, Unknown_Slot_4) == 0x20);
static_assert(offsetof(AITargetLocationVTable, Unknown_Slot_5) == 0x28);
static_assert(offsetof(AITargetLocationVTable, Get_Target_Object) == 0x30);
static_assert(offsetof(AITargetLocationVTable, Unknown_Slot_7) == 0x38);
static_assert(offsetof(AITargetLocationVTable, Get_Name) == 0x50);
static_assert(offsetof(AITargetLocationVTable, Get_Position) == 0x68);

struct AITargetLocationClass {
    AITargetLocationVTable* VTable;
    GameObjectClass* Get_Target_Object() { return VTable->Get_Target_Object(this); }
    game_stl::String* Get_Name(game_stl::String* result) { return VTable->Get_Name(this, result); }
    const float* Get_Position() { return VTable->Get_Position(this); }
};

// --- Movement coordinators -----------------------------------------------
// MovementCoordinatorClass (vtable 0x14087b278) with LandMovementCoordinator-
// Class (0x14086b080) and SpaceMovementCoordinatorClass (0x1408a6520).
// 0x140426010(system) creates one for a MovementCoordinatorSystemClass
// (GameModeClass::Get_Movement_Coordinator_System): land (system +0x20 ==
// 1, 0x140438ad0) or space (== 2, 0x1405cf3b0), 0xb8 bytes, appended to
// the system's vector; null for any other mode.
struct MovementCoordinatorClass;
struct MovementCoordinatorVTable {
    void* Slots0To2[3];
    // Slot 3: adds a unit (base 0x1404f6b60, land 0x140438b40, space
    // 0x1405cf420). Callers ignore rax. The base ignores a null object or
    // one with (+0x3a0 & 2); flag skips a check of 0x140397260.
    void (*Add_Object)(MovementCoordinatorClass* self, GameObjectClass* object, bool flag);
};
static_assert(offsetof(MovementCoordinatorVTable, Add_Object) == 0x18);

struct MovementCoordinatorClass {
    MovementCoordinatorVTable* VTable;
    void Add_Object(GameObjectClass* object, bool flag) { VTable->Add_Object(this, object, flag); }
};

// --- Locomotors ----------------------------------------------------------
// GameObjectClass::Get_Interface(1) returns the object's locomotor behavior
// (LocomotorBehaviorClass 0x1408adda0 and its subclasses: Walk, Starship,
// Fighter, SimpleSpace, Team, Fleet, ...). Only the slots script bindings
// call are named; signatures come from those call sites. Defaults in the
// base: 0x14013b7d0 = return false, 0x14001fa90 = empty.
struct LocomotorInterface;
struct LocomotorVTable {
    void* Slots00To41[42];
    // Slot 42: state predicate on the object's LocomotorData +0x48 (common
    // 0x14042c890; Team 0x14062fa00; Fleet false). Has_Active_Orders.
    bool (*Unknown_Slot_42)(LocomotorInterface* self);
    void* Slots43To55[13];
    // Slot 56: predicate, false without LocomotorData (common 0x14042cbd0;
    // overridden in four classes). Has_Active_Orders passes 0.
    bool (*Unknown_Slot_56)(LocomotorInterface* self, std::int32_t value);
    void* Slots57To68[12];
    // Slot 69: true only for LandTeamInfantryLocomotorBehaviorClass.
    // Lock_Current_Orders, LandMovementCoordinatorClass::Add_Object.
    bool (*Unknown_Slot_69)(LocomotorInterface* self);
    // Slot 70: true for one locomotor class (0x14017dc70), false otherwise.
    bool (*Unknown_Slot_70)(LocomotorInterface* self);
    void* Slots71To84[14];
    // Slots 85-90: hyperspace (only Fighter and SimpleSpace locomotors
    // override them; named after the script methods that call them).
    // Slot 85: Hyperspace_Away (0x1405caf40): (flag, value).
    void (*Hyperspace_Away)(LocomotorInterface* self, bool flag, std::int32_t value);
    void* Slot86;
    // Slot 87: true for the two hyperspace-capable locomotors.
    bool (*Can_Hyperspace)(LocomotorInterface* self);
    // Slot 88: Cinematic_Hyperspace_In (0x1405c9a80): (value).
    void (*Hyperspace_In)(LocomotorInterface* self, std::int32_t value);
    void* Slot89;
    // Slot 90: Cancel_Hyperspace (0x1405c9800).
    void (*Cancel_Hyperspace)(LocomotorInterface* self);
};
static_assert(offsetof(LocomotorVTable, Unknown_Slot_42) == 0x150);
static_assert(offsetof(LocomotorVTable, Unknown_Slot_56) == 0x1c0);
static_assert(offsetof(LocomotorVTable, Unknown_Slot_69) == 0x228);
static_assert(offsetof(LocomotorVTable, Unknown_Slot_70) == 0x230);
static_assert(offsetof(LocomotorVTable, Hyperspace_Away) == 0x2a8);
static_assert(offsetof(LocomotorVTable, Can_Hyperspace) == 0x2b8);
static_assert(offsetof(LocomotorVTable, Hyperspace_In) == 0x2c0);
static_assert(offsetof(LocomotorVTable, Cancel_Hyperspace) == 0x2d0);

struct LocomotorInterface {
    LocomotorVTable* VTable;
};

// --- Task forces ---------------------------------------------------------
// TaskForceClass (vtable 0x1408a8d38; Galactic 0x1408bfec0, Space
// 0x1408c1b88, Land 0x1408c36a8). Constructor 0x1405f8760. Only what
// bindings use is declared.
struct TaskForceClass;
struct TaskForceVTable {
    void* Slots00To45[46];
    // Slot 46 (0x1405fcc60, all four classes): zeroes out[0..2], fills the
    // force's position (X, Y, Z) and returns a pointer to it (out on the
    // computed path); callers read three floats from the result.
    const float* (*Get_Position)(TaskForceClass* self, float* out);
};
static_assert(offsetof(TaskForceVTable, Get_Position) == 0x170);

struct TaskForceClass {
    TaskForceVTable* VTable;
    std::uint8_t Unknown08[0xe8];
    // +0xf0: an object FindTargetClass::Best_Of hands to 0x1405f6fb0 and
    // 0x1405f7020 (that one reads its +0x58 -> +0x28). Meaning not identified.
    void* UnknownF0;
    const float* Get_Position(float* out) { return VTable->Get_Position(this, out); }
};
static_assert(offsetof(TaskForceClass, UnknownF0) == 0xf0);

}  // namespace game
