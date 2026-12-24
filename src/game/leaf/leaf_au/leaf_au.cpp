#include "game/modes/land_collisions.hpp"
#include "game/lua/script/movement_status.hpp"
#include "game/lua/script/desire_status.hpp"
#include "game/ai/galactic_evaluators.hpp"
#include "game/modes/mode_vectors.hpp"
#include "game/ai/planet_evaluator.hpp"
#include "game/foundation/modifier_functors.hpp"
#include "game/audio/speech_database.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/ability/perceptual_evaluator.hpp"
// Leaf group au: small original routines called from many places. Each struct
// below declares only the fields the disassembly touches, at the offsets the
// original uses. Original names are unknown unless noted in a comment.
// Routines that could not be reproduced exactly are listed in the group
// report, not written here.
#include <cstddef>
#include <cstdint>
#include <cstring>

#include "core/hook.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_au/leaf_api_au.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/leaf/leaf_kf/leaf_api_kf.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_az/leaf_api_az.hpp"
#include "game/leaf/leaf_ab/leaf_api_ab.hpp"
#include "game/leaf/leaf_ks/leaf_api_ks.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
#include "game/leaf/leaf_yc/leaf_api_yc.hpp"
#include "game/leaf/leaf_zx/leaf_api_zx.hpp"

namespace leaf {
namespace {

// Value of the int global at 0x140b0a320 plus 0x1e, computed unsigned to
// match the 32-bit add in the original.
std::int32_t Collision_Field_80_Initial() {
    const std::uint32_t base = static_cast<std::uint32_t>(*engine::simulation::Synchronizer_Field<std::int32_t,0x0>());
    return static_cast<std::int32_t>(base + 0x1e);
}

// ---- 0x140653340 ------------------------------------------------------------
// Original class TacticalPerceptionGridClass (vtable 0x1408b4470). Clears the
// data at +8..+c3 and +c8..+cf; +c4..+c7 is unwritten.
struct TacticalPerceptionGrid {
    void* Vtable_00;
    std::uint8_t Zeroed_08[0xb8];
    std::uint32_t Zero_c0;
    std::uint8_t Pad_c4[4];
    std::uint64_t Zero_c8;
};
static_assert(offsetof(TacticalPerceptionGrid, Zeroed_08) == 0x08);
static_assert(offsetof(TacticalPerceptionGrid, Zero_c0) == 0xc0);
static_assert(offsetof(TacticalPerceptionGrid, Zero_c8) == 0xc8);
static_assert(sizeof(TacticalPerceptionGrid) == 0xd0);

// ---- 0x140659cf0 ------------------------------------------------------------
// Constructor of PlanetPerceptualEvaluatorClass (vtables 0x1408b44b8 at +0,
// 0x1408b4518 at +0x18, 0x1408b4530 at +0x88, DynamicVectorClass<GameObject*>
// at +0xc0). Runs the base constructor 0x1406d7e50 first.
struct PlanetPerceptualEvaluator {
    void* Vtable_00;
    std::uint8_t Pad08[0x10];
    void* Vtable_18;
    std::uint8_t Pad20[0x68];
    void* Vtable_88;
    std::uint8_t Pad90[0x18];
    std::uint64_t Zero_a8;
    std::uint64_t Zero_b0;
    std::uint64_t Zero_b8;
    void* Vector_Vtable_c0;
    std::uint64_t Zero_c8;
    std::uint64_t Zero_d0;
    std::uint64_t Minus_one_d8;
    std::int32_t Minus_one_e0;
};
static_assert(offsetof(PlanetPerceptualEvaluator, Vtable_18) == 0x18);
static_assert(offsetof(PlanetPerceptualEvaluator, Vtable_88) == 0x88);
static_assert(offsetof(PlanetPerceptualEvaluator, Zero_a8) == 0xa8);
static_assert(offsetof(PlanetPerceptualEvaluator, Vector_Vtable_c0) == 0xc0);
static_assert(offsetof(PlanetPerceptualEvaluator, Minus_one_d8) == 0xd8);
static_assert(offsetof(PlanetPerceptualEvaluator, Minus_one_e0) == 0xe0);

// ---- 0x14066e1d0 ------------------------------------------------------------
// Factory for GalacticGamePerceptualEvaluatorClass (vtables 0x1408b4970 at +0
// and 0x1408b49c0 at +0x18). Allocates 0x88 bytes, runs the base constructor
// 0x14064c900, sets the vtables and then calls 0x14066e380 (the target of the
// data slot at 0x1408b49b0).
struct GalacticGamePerceptualEvaluator {
    void* Vtable_00;
    std::uint8_t Pad08[0x10];
    void* Vtable_18;
    std::uint8_t Pad20[0x68];
};
static_assert(sizeof(GalacticGamePerceptualEvaluator) == 0x88);

// ---- 0x14066efe0 ------------------------------------------------------------
// Original name unknown. Linear search of the pointer vector at +0x10 (end at
// +0x18) for `value`. Returns true when found.
struct PointerVector {
    std::uint8_t Pad00[0x10];
    std::uintptr_t* Begin_10;
    std::uintptr_t* End_18;
};
static_assert(offsetof(PointerVector, Begin_10) == 0x10);
static_assert(offsetof(PointerVector, End_18) == 0x18);

// ---- 0x1406843b0 / 0x140686de0 / 0x140687db0 collision objects -----------------
// Objects built by the collision factories below. Two vtables: the primary at
// +0 and a second base vtable at +0x10.
struct Collision88 {
    void* Vtable_00;
    std::uint8_t Pad08[8];
    void* Vtable_10;
    std::uint8_t Pad18[0x60];
    std::int32_t Field_78;
    std::int32_t Field_7c;
    std::int32_t Field_80;
    std::uint8_t Flag_84;
    std::uint8_t Pad85[3];
};
static_assert(offsetof(Collision88, Vtable_10) == 0x10);
static_assert(offsetof(Collision88, Field_78) == 0x78);
static_assert(offsetof(Collision88, Field_80) == 0x80);
static_assert(offsetof(Collision88, Flag_84) == 0x84);
static_assert(sizeof(Collision88) == 0x88);

struct TerrainCollision {
    void* Vtable_00;
    std::uint8_t Pad08[8];
    void* Vtable_10;
    std::uint8_t Pad18[0x60];
    std::uint64_t Zero_78;
};
static_assert(offsetof(TerrainCollision, Zero_78) == 0x78);
static_assert(sizeof(TerrainCollision) == 0x80);

// ---- 0x1406887c0 ------------------------------------------------------------
// Original name unknown. Holder -> table of 24-byte rows (begin, end, unused),
// each row a vector of entry pointers. The object's +0xf8 int selects the row.
struct IndexedRow {
    void** Begin_00;
    void** End_08;
    std::uint8_t Pad10[8];
};
static_assert(sizeof(IndexedRow) == 0x18);

struct RowTable {
    IndexedRow* Begin_00;
    IndexedRow* End_08;
};

struct RowTableHolder {
    RowTable* Table_00;
};

struct RowIndexedObject {
    std::uint8_t Pad00[0xf8];
    std::int32_t Index_f8;
};
static_assert(offsetof(RowIndexedObject, Index_f8) == 0xf8);

// ---- 0x140692740 / 0x1406927d0 ------------------------------------------------
struct SettledTarget {
    std::uint8_t Pad00[0x80];
    std::uint8_t Flag_80;
};
static_assert(offsetof(SettledTarget, Flag_80) == 0x80);

struct SettledOwner {
    std::uint8_t Pad00[0x60];
    SettledTarget* Target_60;
};
static_assert(offsetof(SettledOwner, Target_60) == 0x60);

struct ForwardOwner80 {
    std::uint8_t Pad00[0x80];
    void* Target_80;
};
static_assert(offsetof(ForwardOwner80, Target_80) == 0x80);

// ---- 0x140694b30 ------------------------------------------------------------
// Original name unknown. Object at +0x60 is reduced through two functors
// (vtables GreaterThan<float> 0x14085ef60 and Plus<float> 0x14085ae90).
struct ScaledOwner {
    std::uint8_t Pad00[0x58];
    float Scale_58;
    std::uint8_t Pad5c[4];
    std::uint8_t Sub_60[8];  // object at +0x60; only its address is used here
};
static_assert(offsetof(ScaledOwner, Scale_58) == 0x58);
static_assert(offsetof(ScaledOwner, Sub_60) == 0x60);

// ---- 0x1406954b0 ------------------------------------------------------------
// Constructor of AIPlanetBuildTaskClass (vtables 0x1408b6de0 at +0 and
// 0x1408b6df0 at +0x10).
struct AIPlanetBuildTask {
    void* Vtable_00;
    std::uint64_t Zero_08;
    void* Vtable_10;
    std::uint32_t Zero_18;
    std::uint8_t Pad1c[4];
    std::uint64_t Zero_20;
    std::uint64_t Zero_28;
    std::uint64_t Zero_30;
    std::uint64_t Zero_38;
    std::uint64_t Sentinel_40;
    std::uint8_t Flag_48;
    std::uint8_t Pad49[3];
    std::uint8_t Zero_4c[8];
    std::int32_t Minus_one_54;
};
static_assert(offsetof(AIPlanetBuildTask, Zero_20) == 0x20);
static_assert(offsetof(AIPlanetBuildTask, Sentinel_40) == 0x40);
static_assert(offsetof(AIPlanetBuildTask, Flag_48) == 0x48);
static_assert(offsetof(AIPlanetBuildTask, Zero_4c) == 0x4c);
static_assert(offsetof(AIPlanetBuildTask, Minus_one_54) == 0x54);
static_assert(sizeof(AIPlanetBuildTask) == 0x58);

// Bit pattern 0x5d5e0b6b, stored as a qword sentinel in the constructor above.
constexpr std::uint64_t kSentinelBits = 0x5d5e0b6b;

// ---- 0x1406ac660 ------------------------------------------------------------
// Original name unknown. Sets the current target at +0x48, notifies the
// notifier at +8 through slot 1, and links the target to the manager at +0x10.
struct TargetNotifier {
    void* Vtable_00;
};

struct TargetManager {
    std::uint8_t Pad00[0xe8];
    void* Field_e8;
    std::uint8_t Pad_f0[0x20];
    void* Field_110;
};
static_assert(offsetof(TargetManager, Field_e8) == 0xe8);
static_assert(offsetof(TargetManager, Field_110) == 0x110);

struct TargetOwner {
    std::uint8_t Pad00[8];
    TargetNotifier* Notifier_08;
    TargetManager* Manager_10;
    void* Target_18;
    void* Target_20;
    std::uint8_t Pad28[0x18];
    std::int32_t Mode_40;
    std::uint8_t Pad44[4];
    void* Current_48;
};
static_assert(offsetof(TargetOwner, Target_18) == 0x18);
static_assert(offsetof(TargetOwner, Mode_40) == 0x40);
static_assert(offsetof(TargetOwner, Current_48) == 0x48);

// ---- 0x1406ad850 / 0x1406aeb20 / 0x1406aed50 ----------------------------------
// UnitMovementBlockStatus (vtables 0x1408bda38 at +0, 0x1408bdae8 at +0x30).
struct UnitMovementBlockStatus {
    void* Vtable_00;
    std::uint8_t Pad08[0x28];
    void* Vtable_30;
    std::uint64_t Zero_38;
    std::uint8_t Zero_40;
    std::uint8_t Pad41[7];
    std::uint64_t Zero_48;
    std::uint64_t Zero_50;
    std::int32_t Minus_one_58;
    std::uint8_t Pad5c[4];
};
static_assert(offsetof(UnitMovementBlockStatus, Vtable_30) == 0x30);
static_assert(offsetof(UnitMovementBlockStatus, Minus_one_58) == 0x58);
static_assert(sizeof(UnitMovementBlockStatus) == 0x60);

// MovementBlockStatus (vtables 0x1408bdb40 at +0, 0x1408bdbf0 at +0x30). The
// factory at 0x1406aed50 allocates 0x60 bytes, so the object is at least 0x58.
struct MovementBlockStatus {
    void* Vtable_00;
    std::uint8_t Pad08[0x18];
    std::int32_t Value_20;
    std::uint8_t Pad24[0x0c];
    void* Vtable_30;
    std::uint64_t Zero_38;
    std::uint16_t Zero_40;
    std::uint8_t Pad42[6];
    std::uint64_t Zero_48;
    std::uint64_t Zero_50;
};
static_assert(offsetof(MovementBlockStatus, Value_20) == 0x20);
static_assert(offsetof(MovementBlockStatus, Vtable_30) == 0x30);
static_assert(offsetof(MovementBlockStatus, Zero_40) == 0x40);
static_assert(offsetof(MovementBlockStatus, Zero_50) == 0x50);
static_assert(sizeof(MovementBlockStatus) == 0x58);

// ---- 0x1406b0c70 ------------------------------------------------------------
// Original name unknown. Points its data pointer at the inline qword at +8.
// The word at +0x28 starts as 0x400; a non-zero argument is stored inline and
// sets the low byte of that word to 1.
struct InlineHolder {
    void* Data_00;
    std::uint64_t Inline_08;
    std::uint8_t Pad10[0x18];
    std::uint8_t Low_28;
    std::uint8_t High_29;
};
static_assert(offsetof(InlineHolder, Inline_08) == 0x08);
static_assert(offsetof(InlineHolder, Low_28) == 0x28);
static_assert(offsetof(InlineHolder, High_29) == 0x29);

}  // namespace

// ---- 0x140653340 (leaf::) ---------------------------------------------------
// Original name TacticalPerceptionGridClass constructor (not recovered
// further). Native storage and complete table now live in modes/perception_grid_runtime.cpp.


// ---- 0x140659cf0 (leaf::) ---------------------------------------------------
// Constructor of PlanetPerceptualEvaluatorClass (see the layout above).
// The original passes its second argument (rdx, the owner) through to the
// base constructor 0x1406d7e50 unchanged.
void* Construct_Planet_Perceptual_Evaluator(void* self, void* owner) {
    auto* evaluator = static_cast<PlanetPerceptualEvaluator*>(self);
    static_cast<void*>(leaf::Construct_GameObjectPerceptualEvaluator(self, owner));
    engine::ai::Install_Planet_Evaluator_Tables(self);
    engine::modes::Install_Vector_Table(&evaluator->Vector_Vtable_c0,engine::modes::Vector_Kind::Object_Pointers);
    evaluator->Zero_a8 = 0;
    evaluator->Zero_b0 = 0;
    evaluator->Zero_b8 = 0;
    evaluator->Zero_c8 = 0;
    evaluator->Zero_d0 = 0;
    evaluator->Minus_one_d8 = ~std::uint64_t{0};
    evaluator->Minus_one_e0 = -1;
    return self;
}

// ---- 0x14066e1d0 (leaf::) ---------------------------------------------------
// Factory for GalacticGamePerceptualEvaluatorClass. Returns null when the
// allocation fails, which the original reports without any further store.
void* Create_Galactic_Game_Perceptual_Evaluator() {
    auto* evaluator = static_cast<GalacticGamePerceptualEvaluator*>(
        game_stl::Game_New(0x88));
    if (evaluator == nullptr) {
        return nullptr;
    }
    game::Construct_Perceptual_Evaluator(static_cast<void*>(evaluator));
    engine::ai::Install_Galactic_Game_Evaluator_Tables(evaluator);
    // The original calls through the data slot at 0x1408b49b0, which holds the
    // address 0x14066e380.
    leaf::Register_Galactic_Evaluators_YC(static_cast<void*>(evaluator));
    return evaluator;
}

// ---- 0x14066efe0 (leaf::) ---------------------------------------------------
// Returns whether the pointer vector at self contains value.
bool Vector_Contains_Pointer(void* self, std::uintptr_t value) {
    auto* vector = static_cast<PointerVector*>(self);
    const std::ptrdiff_t count = vector->End_18 - vector->Begin_10;
    for (std::ptrdiff_t index = 0; index < count; ++index) {
        if (vector->Begin_10[index] == value) {
            return true;
        }
    }
    return false;
}

// ---- 0x140681140 (leaf::) ---------------------------------------------------
// Reads four consecutive dwords into destination with the chunk reader and
// returns whether all four reads succeeded. All four reads always happen.
bool Read_Four_Dwords_Checked(void* reader, void* destination) {
    auto* chunk = static_cast<ChunkReaderClass*>(reader);
    auto* bytes = static_cast<std::uint8_t*>(destination);
    const bool first = chunk->Read(bytes, 4, nullptr);
    const bool second = chunk->Read(bytes + 4, 4, nullptr);
    const bool third = chunk->Read(bytes + 8, 4, nullptr);
    const bool fourth = chunk->Read(bytes + 0xc, 4, nullptr);
    return first && second && third && fourth;
}

// ---- 0x1406843b0 (leaf::) ---------------------------------------------------
// Factory for MovingVsStoppedCollisionClass built from two sub-objects and an
// int flag. Returns null when the allocation fails.
void* Create_Moving_Vs_Stopped_Collision(void* first, void* second, std::int32_t flags) {
    auto* object = static_cast<Collision88*>(game_stl::Game_New(0x88));
    if (object == nullptr) {
        return nullptr;
    }
    leaf::Construct_Collision_Listener_Object(static_cast<void*>(object), flags);
    object->Field_78 = 0;
    engine::modes::Install_Collision_Tables(object,engine::modes::Collision_Kind::Moving_Stopped);
    object->Field_7c = 0x3fffff;
    object->Flag_84 = 0;
    object->Field_80 = Collision_Field_80_Initial();
    leaf::Signal_Add_Item_And_Connect(static_cast<void*>(object), first);
    leaf::Signal_Add_Item_And_Connect(static_cast<void*>(object), second);
    return object;
}

// ---- 0x140686de0 (leaf::) ---------------------------------------------------
// Factory for StoppedVsStoppedCollisionClass. The original stores 0x3fffff as a
// qword at +0x7c (so +0x80 is zeroed) and sets +0x80 only after the two calls.
void* Create_Stopped_Vs_Stopped_Collision(void* first, void* second, std::int32_t flags) {
    auto* object = static_cast<Collision88*>(game_stl::Game_New(0x88));
    if (object == nullptr) {
        return nullptr;
    }
    leaf::Construct_Collision_Listener_Object(static_cast<void*>(object), flags);
    object->Field_78 = 0;
    engine::modes::Install_Collision_Tables(object,engine::modes::Collision_Kind::Stopped_Pair);
    object->Field_7c = 0x3fffff;
    object->Field_80 = 0;
    leaf::Signal_Add_Item_And_Connect(static_cast<void*>(object), first);
    leaf::Signal_Add_Item_And_Connect(static_cast<void*>(object), second);
    object->Field_80 = Collision_Field_80_Initial();
    return object;
}

// ---- 0x140687db0 (leaf::) ---------------------------------------------------
// Factory for TerrainCollisionClass. Returns null when the allocation fails.
void* Create_Terrain_Collision(void* first, std::int32_t flags) {
    auto* object = static_cast<TerrainCollision*>(reimpl::call<void*>(0x140769c58, std::uint64_t{0x80}));
    if (object == nullptr) {
        return nullptr;
    }
    leaf::Construct_Collision_Listener_Object(static_cast<void*>(object), flags);
    object->Zero_78 = 0;
    engine::modes::Install_Collision_Tables(object,engine::modes::Collision_Kind::Terrain);
    leaf::Signal_Add_Item_And_Connect(static_cast<void*>(object), first);
    return object;
}

// ---- 0x1406887c0 (leaf::) ---------------------------------------------------
// Original name unknown. holder points to a pointer to the table. Returns the
// entry at `index` of the row selected by the object's int at +0xf8, or null
// when either index is out of range (the index test is signed).
void* Get_Indexed_Entry(void* holder_pointer, void* object, std::int32_t index) {
    auto* holder = static_cast<RowTableHolder*>(holder_pointer);
    RowTable* table = holder->Table_00;
    if (table == nullptr) {
        return nullptr;
    }
    const std::int32_t row_index = static_cast<RowIndexedObject*>(object)->Index_f8;
    const std::ptrdiff_t row_count = table->End_08 - table->Begin_00;
    if (row_index >= static_cast<std::int32_t>(row_count)) {
        return nullptr;
    }
    IndexedRow* row = table->Begin_00 + row_index;
    const std::ptrdiff_t entry_count = row->End_08 - row->Begin_00;
    if (index >= static_cast<std::int32_t>(entry_count)) {
        return nullptr;
    }
    return row->Begin_00[index];
}

// ---- 0x140692740 (leaf::) ---------------------------------------------------
// Returns false only when the target at +0x60 is set, the call 0x1405f7650 on
// it reports false, and its byte at +0x80 is zero. Otherwise returns true.
bool Owner_Target_Settled(void* self) {
    auto* owner = static_cast<SettledOwner*>(self);
    if (owner->Target_60 != nullptr) {
        const bool busy = static_cast<bool>(tiny::Get_Byte_Field<0x98>(static_cast<void*>(owner->Target_60)));
        if (!busy && owner->Target_60->Flag_80 == 0) {
            return false;
        }
    }
    return true;
}

// ---- 0x1406927d0 (leaf::) ---------------------------------------------------
// Tail-calls 0x140612d60 with (target at +0x80, self). When the target is null
// the original returns with rax = 0, so the result is 0 in that case.
std::uint64_t Forward_Target_80_To_0x140612d60(void* self) {
    auto* owner = static_cast<ForwardOwner80*>(self);
    if (owner->Target_80 == nullptr) {
        return 0;
    }
    return reinterpret_cast<std::uintptr_t>(leaf::Clear_Dword_28_Of_Helper_Result(owner->Target_80, self));
}

// ---- 0x140694b30 (leaf::) ---------------------------------------------------
// Original name unknown. Clears the object at +0x60, reduces it through the
// GreaterThan/Plus functors, then returns max(1.0, (sum + 1.0) * scale).
// maxss semantics: the result is 1.0 when 1.0 > value, else value.
float Scaled_Reduction_Min_One(void* self) {
    auto* owner = static_cast<ScaledOwner*>(self);
    leaf::Remove_Expired_Key_Records_KS(static_cast<void*>(owner->Sub_60));
    void* greater_than = engine::modifiers::Float_Greater_Table();
    void* plus = engine::modifiers::Float_Plus_Table();
    const float reduced = static_cast<float>(leaf::Reduce_Float_Modifiers_OV(static_cast<void*>(owner->Sub_60), &plus, &greater_than));
    const float scaled = (reduced + 1.0f) * owner->Scale_58;
    return 1.0f > scaled ? 1.0f : scaled;
}

void* Create_Base_Block_Status(std::int32_t value) {
    return engine::lua::New_Base_Level_Status(value);
}

// ---- 0x1406ac660 (leaf::) ---------------------------------------------------
// Original name unknown. Re-syncs the two targets (+0x18 and +0x20) through
// 0x1406acb80, stores the new current target, and when it matches one of the
// two targets with a non-null manager field, calls 0x140321170. Always tail-
// calls slot 1 of the notifier at +8 with (notifier, self); returns its rax.
std::uint64_t Set_Current_Target_And_Notify(void* self, void* target) {
    auto* owner = static_cast<TargetOwner*>(self);
    leaf::Unlock_Object_Orders_ZX(self, owner->Target_18, owner->Mode_40);
    leaf::Unlock_Object_Orders_ZX(self, owner->Target_20, owner->Mode_40);
    owner->Current_48 = target;
    owner->Mode_40 = 4;
    if (target != nullptr) {
        void* linked = nullptr;
        bool matched = true;
        if (target == owner->Target_18) {
            linked = owner->Manager_10->Field_e8;
        } else if (target == owner->Target_20) {
            linked = owner->Manager_10->Field_110;
        } else {
            matched = false;
        }
        if (matched && linked != nullptr) {
            leaf::Queue_Speech_Event_BQ(audio::Speech_Field<void,0x0>(), linked);
        }
    }
    void** notifier_vtable = *static_cast<void***>(static_cast<void*>(owner->Notifier_08));
    return reinterpret_cast<std::uint64_t (*)(void*, void*)>(notifier_vtable[1])(
        static_cast<void*>(owner->Notifier_08), self);
}

// ---- 0x1406ad850 (leaf::) ---------------------------------------------------
// Constructor of UnitMovementBlockStatusClass (base 0x1407d8d80).
void* Construct_Unit_Movement_Block_Status(void* self) {
    return engine::lua::Construct_Unit_Movement_Status(self);
}

// ---- 0x1406aeb20 (leaf::) ---------------------------------------------------
// Constructor of MovementBlockStatusClass (base 0x1407d8d80).
void* Construct_Movement_Block_Status(void* self) {
    return engine::lua::Construct_Movement_Status(self);
}

// ---- 0x1406aed50 (leaf::) ---------------------------------------------------
// Factory for MovementBlockStatusClass with an int at +0x20. When the
// allocation fails the original stores `value` at address 0x20, as in 0x14069a680.
void* Create_Movement_Block_Status(std::int32_t value) {
    auto* status = static_cast<MovementBlockStatus*>(reimpl::call<void*>(0x140769c58, std::uint64_t{0x60}));
    if (status != nullptr) {
        engine::lua::Construct_Movement_Status(status);
        status->Value_20 = value;
        return status;
    }
    // Allocation failed: the original executes `mov [rax+0x20], edi` with rax = 0.
    *reinterpret_cast<volatile std::int32_t*>(std::uintptr_t{0x20}) = value;
    return nullptr;
}

// ---- 0x1406b0c70 (leaf::) ---------------------------------------------------
// Original name unknown. Points the data pointer at the inline qword and
// stores value there when it is non-zero (see the layout above).
void* Init_Inline_Holder(void* self, std::uint64_t value) {
    auto* holder = static_cast<InlineHolder*>(self);
    holder->Data_00 = &holder->Inline_08;
    holder->Low_28 = 0x00;
    holder->High_29 = 0x04;  // word 0x400
    if (value != 0) {
        holder->Inline_08 = value;
        holder->Low_28 = 0x01;  // word becomes 0x401
    }
    return self;
}

}  // namespace leaf


REIMPL_REPLACE(0x140659cf0, leaf::Construct_Planet_Perceptual_Evaluator);
REIMPL_REPLACE(0x14066e1d0, leaf::Create_Galactic_Game_Perceptual_Evaluator);
REIMPL_REPLACE(0x14066efe0, leaf::Vector_Contains_Pointer);
REIMPL_REPLACE(0x140681140, leaf::Read_Four_Dwords_Checked);
REIMPL_REPLACE(0x1406843b0, leaf::Create_Moving_Vs_Stopped_Collision);
REIMPL_REPLACE(0x140686de0, leaf::Create_Stopped_Vs_Stopped_Collision);
REIMPL_REPLACE(0x140687db0, leaf::Create_Terrain_Collision);
REIMPL_REPLACE(0x1406887c0, leaf::Get_Indexed_Entry);
REIMPL_REPLACE(0x140692740, leaf::Owner_Target_Settled);
REIMPL_REPLACE(0x1406927d0, leaf::Forward_Target_80_To_0x140612d60);
REIMPL_REPLACE(0x140694b30, leaf::Scaled_Reduction_Min_One);
REIMPL_REPLACE(0x14069a680, leaf::Create_Base_Block_Status);
REIMPL_REPLACE(0x1406ac660, leaf::Set_Current_Target_And_Notify);
REIMPL_REPLACE(0x1406ad850, leaf::Construct_Unit_Movement_Block_Status);
REIMPL_REPLACE(0x1406aeb20, leaf::Construct_Movement_Block_Status);
REIMPL_REPLACE(0x1406aed50, leaf::Create_Movement_Block_Status);
REIMPL_REPLACE(0x1406b0c70, leaf::Init_Inline_Holder);
