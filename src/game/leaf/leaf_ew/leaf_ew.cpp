#include "game/render/model_asset_names.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/render/terrain_renderer_updates.hpp"
#include "game/render/terrain_water.hpp"
#include "game/render/light_source.hpp"
// Leaf group ew: small original virtual methods (VIRTUAL_ROUND.txt). Every
// function takes `this` first. Class names come from RTTI. The original method
// names are unknown, so each function is named <Class>_<What it does>.
// Calls to recovered functions go to their recovered entry points; calls to
// unrecovered original code use reimpl::call with the argument registers as
// they are at that call.
#include "game/players/registry_access.hpp"
#include "game/foundation/byte_memory.hpp"
#include <cstddef>
#include <cstdint>
#include <cstring>

#include "core/hook.hpp"
#include "game/chunk/chunk_writer.hpp"
#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_w/leaf_api_w.hpp"
#include "game/statics/static_templates.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_rs/leaf_api_rs.hpp"
#include "game/leaf/leaf_vs/leaf_api_vs.hpp"
#include "game/leaf/leaf_yw/leaf_api_yw.hpp"
#include "game/leaf/leaf_aad/leaf_api_aad.hpp"

namespace leaf_ew {

// Clears the sign bit of a float (the original uses btr on its bits).
inline float Clear_Sign_Bit(float value) {
    std::uint32_t bits;
    std::memcpy(&bits, &value, sizeof(bits));
    bits &= 0x7fffffffu;
    std::memcpy(&value, &bits, sizeof(value));
    return value;
}

// ---- alLightSource ----------------------------------------------------------

struct AlLightSourceFields {
    std::uint8_t Pad_00[0x100];
    float Scale_100;
};
static_assert(offsetof(AlLightSourceFields, Scale_100) == 0x100);

// 24-byte output buffer written through rdx.
struct LightExtentOut {
    std::uint64_t Zero_00;
    std::uint32_t Zero_08;
    float Extent_0c;
    float Extent_10;
    float Extent_14;
};
static_assert(offsetof(LightExtentOut, Zero_08) == 0x08);
static_assert(offsetof(LightExtentOut, Extent_0c) == 0x0c);
static_assert(offsetof(LightExtentOut, Extent_10) == 0x10);
static_assert(offsetof(LightExtentOut, Extent_14) == 0x14);
static_assert(sizeof(LightExtentOut) == 0x18);

// 0x14014aab0: alLightSource slot 10. Original name unknown.
// Writes the 24-byte output: zero at +0, a zero dword at +8, and the same
// value at +0xc, +0x10 and +0x14. The value is |f + f| * 0.5 with f the float
// at this+0x100 (the 0.5 constant is at .rdata 0x1408007c0). The original
// returns nothing useful in rax (a scratch bit pattern), so this is void.
void alLightSource_Get_Abs_Extent_Vector(void* self, void* out_buffer) {
 static_cast<engine::graphics::Light_Source*>(self)->Local_Bounds(static_cast<float*>(out_buffer));
}

// ---- alD3dTerrainRender -----------------------------------------------------

struct AlD3dTerrainRenderFields {
    std::uint8_t Pad_00[0x10];
    std::int32_t Width_10;
    std::int32_t Height_14;
    std::uint8_t Pad_18[0x20 - 0x18];
    void** Cells_20;
};
static_assert(offsetof(AlD3dTerrainRenderFields, Width_10) == 0x10);
static_assert(offsetof(AlD3dTerrainRenderFields, Height_14) == 0x14);
static_assert(offsetof(AlD3dTerrainRenderFields, Cells_20) == 0x20);

// 0x14018fbf0: alD3dTerrainRender slot 7. Original name unknown.
// Calls 0x1401b6f30 once for every cell: rows outer (count +0x14), columns
// inner (count +0x10), cell index row * width + column into the pointer array
// at +0x20. The counts are re-read on every pass. Nothing is returned: the
// original's rax is the last loop value, which no caller can rely on.
void alD3dTerrainRender_Visit_Cells(void* self) {
    engine::graphics::Refresh_Terrain_Renderer_Water(self);
}
REIMPL_REPLACE(0x14018fbf0, leaf_ew::alD3dTerrainRender_Visit_Cells);

// ---- ActionClass ------------------------------------------------------------

struct ActionClassFields {
    std::uint8_t Pad_00[0xa0];
    void* Target_A0;
    void* Target_A8;
    void** Begin_B0;
    void** End_B8;
};
static_assert(offsetof(ActionClassFields, Target_A0) == 0xa0);
static_assert(offsetof(ActionClassFields, Target_A8) == 0xa8);
static_assert(offsetof(ActionClassFields, Begin_B0) == 0xb0);
static_assert(offsetof(ActionClassFields, End_B8) == 0xb8);

// 0x1405e98a0: ActionClass slot 10. Original name unknown.
// Clears +0xa0 and +0xa8 when they equal the argument, then removes the first
// entry of the pointer vector +0xb0..+0xb8 that equals it: the tail moves down
// one slot with memmove (0x14076bd80) and the end pointer drops by 8. Returns
// the argument, or the memmove result (the removed slot) when an entry was removed.
void* ActionClass_Forget_Pointer(void* self, void* pointer) {
    auto* action = static_cast<ActionClassFields*>(self);
    if (action->Target_A0 == pointer) {
        action->Target_A0 = nullptr;
    }
    if (action->Target_A8 == pointer) {
        action->Target_A8 = nullptr;
    }
    for (void** it = action->Begin_B0; it != action->End_B8; ++it) {
        if (*it == pointer) {
            void** next = it + 1;
            const std::uintptr_t bytes = reinterpret_cast<std::uintptr_t>(action->End_B8) -
                                         reinterpret_cast<std::uintptr_t>(next);
            void* moved = foundation::Move_Bytes( it, next, bytes);
            action->End_B8 -= 1;
            return moved;
        }
    }
    return pointer;
}
REIMPL_REPLACE(0x1405e98a0, leaf_ew::ActionClass_Forget_Pointer);

// ---- BudgetWrapper ----------------------------------------------------------

struct BudgetWrapperFields {
    std::uint8_t Pad_00[0x28];
    std::uint64_t Value_28;  // the 8 bytes written to the chunk
};
static_assert(offsetof(BudgetWrapperFields, Value_28) == 0x28);

// 0x1406bd720: BudgetWrapper slot 14. Original name unknown.
// Writes Value_28 as a micro chunk inside a chunk of the writer object (r8):
// Begin_Chunk(0), Begin_Micro_Chunk(1), Write(&Value_28, 8, null),
// End_Micro_Chunk, End_Chunk. All five always run (no short circuit); the
// result is their AND. The original overwrites rdx before use, so the second
// parameter is ignored.
bool BudgetWrapper_Write_Chunk_Value(void* self, std::uintptr_t /*rdx: unused*/, void* writer_object) {
    auto* wrapper = static_cast<BudgetWrapperFields*>(self);
    auto* writer = static_cast<ChunkWriterClass*>(writer_object);
    const bool began = writer->Begin_Chunk(0);
    const bool micro_began = writer->Begin_Micro_Chunk(1);
    const bool written = writer->Write(&wrapper->Value_28, 8, nullptr);
    const bool micro_ended = writer->End_Micro_Chunk();
    const bool ended = writer->End_Chunk();
    return began && micro_began && written && micro_ended && ended;
}
REIMPL_REPLACE(0x1406bd720, leaf_ew::BudgetWrapper_Write_Chunk_Value);

// ---- BlackMarketAbilityClass ------------------------------------------------

struct OwnerRecordFields {
    std::uint8_t Pad_00[4];
    std::int32_t Index_04;
};
static_assert(offsetof(OwnerRecordFields, Index_04) == 4);

struct EntryHolderFields {
    std::uint8_t Pad_00[0x20a8];
    std::uint8_t Flag_20a8;
};
static_assert(offsetof(EntryHolderFields, Flag_20a8) == 0x20a8);

struct FoundEntryFields {
    std::uint8_t Pad_00[0x68];
    EntryHolderFields* Holder_68;
};
static_assert(offsetof(FoundEntryFields, Holder_68) == 0x68);

// 0x14061aad0: BlackMarketAbilityClass slot 5. Original name unknown.
// Requires Owner_Entity_Field_Check(this, a, b) (0x14048e070). Then the owner
// record of b (0x1403956c0) gives an index at +4; Find_Owner_By_Index on the
// global at 0x140a16fd0 gives an entry whose holder at +0x68 must have the flag
// at +0x20a8 set. The result is whether Int32_2F4_Of_Sub_B8_Or_Minus1(b) == 6.
bool BlackMarketAbilityClass_Entity_Kind_Is_6(void* self, void* a, void* b) {
    if (!leaf::Owner_Entity_Field_Check(self, a, b)) {
        return false;
    }
    auto* record = static_cast<OwnerRecordFields*>(static_cast<void*>(leaf::Get_Cached_Owner_Value_KR(b)));
    void* entry = collision::Find_Owner_By_Index(::players::Primary_Field<void>(), record->Index_04);
    if (entry == nullptr) {
        return false;
    }
    auto* found = static_cast<FoundEntryFields*>(entry);
    if (found->Holder_68->Flag_20a8 == 0) {
        return false;
    }
    return leaf::Int32_2F4_Of_Sub_B8_Or_Minus1(b) == 6;
}
REIMPL_REPLACE(0x14061aad0, leaf_ew::BlackMarketAbilityClass_Entity_Kind_Is_6);

// ---- BlastAbilityClass ------------------------------------------------------

struct BlastAbilityFields {
    std::uint8_t Pad_00[0x178];
    float Scale_178;
    std::uint8_t Pad_17c[0x198 - 0x17c];
    void* Pointer_198;
};
static_assert(offsetof(BlastAbilityFields, Scale_178) == 0x178);
static_assert(offsetof(BlastAbilityFields, Pointer_198) == 0x198);

struct BlastTargetSubFields {
    std::uint8_t Pad_00[0x394];
    std::int32_t Int_394;
    std::int32_t Int_398;
};
static_assert(offsetof(BlastTargetSubFields, Int_394) == 0x394);
static_assert(offsetof(BlastTargetSubFields, Int_398) == 0x398);

struct BlastTargetFields {
    std::uint8_t Pad_00[0x100];
    BlastTargetSubFields* Sub_100;
    std::uint8_t Pad_108[0x3a1 - 0x108];
    std::uint8_t Flags_3a1;
};
static_assert(offsetof(BlastTargetFields, Sub_100) == 0x100);
static_assert(offsetof(BlastTargetFields, Flags_3a1) == 0x3a1);

struct BlastRecordFields {
    std::uint8_t Pad_00[0x50];
    std::int32_t Int_50;
};
static_assert(offsetof(BlastRecordFields, Int_50) == 0x50);

// 0x14071c0b0: BlastAbilityClass slot 30. Original name unknown.
// Needs a target with a non-null sub-object at +0x100 (else false). Sets
// sub+0x394 to the truncated product of (float)(int32 at 0x140b0a340) and this
// +0x178. Then 0x14038d580(target, this+0x198); a null record gives false with
// nothing else done. Otherwise sub+0x398 = record+0x50, then
// Forward_To_Field<0x2a0, 0x140265950>(target, the pointer at 0x140a15d68, 0, _),
// Set_Interface_46_Value(target, 0x46), and bit 0x10 is set in the target's
// byte at +0x3a1. The r9 passed to the forwarded call is whatever the original
// left in r9 (not defined by this function); 0 is passed here.
bool BlastAbilityClass_Apply_To_Target(void* self, void* target_object) {
    auto* blast = static_cast<BlastAbilityFields*>(self);
    if (target_object == nullptr) {
        return false;
    }
    auto* target = static_cast<BlastTargetFields*>(target_object);
    BlastTargetSubFields* sub = target->Sub_100;
    if (sub == nullptr) {
        return false;
    }
    const float scale = static_cast<float>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>()) * blast->Scale_178;
    sub->Int_394 = static_cast<std::int32_t>(scale);
    auto* record = static_cast<BlastRecordFields*>(
        static_cast<void*>(leaf::Create_Attached_Object_AAD(target_object, blast->Pointer_198)));
    if (record == nullptr) {
        return false;
    }
    sub->Int_398 = record->Int_50;
    const std::uintptr_t global_value = reinterpret_cast<std::uintptr_t>(engine::graphics::model_names::Buildup);
    statics::Forward_To_Field<0x2a0, 0x140265950>(target_object, global_value, 0, 0);
    leaf::Set_Interface_46_Value(reinterpret_cast<GameObjectClass*>(target_object), 0x46);
    target->Flags_3a1 = static_cast<std::uint8_t>(target->Flags_3a1 | 0x10);
    return true;
}
REIMPL_REPLACE(0x14071c0b0, leaf_ew::BlastAbilityClass_Apply_To_Target);

// ---- AttackActionClass ------------------------------------------------------

struct AttackOwnerFields {
    std::uint8_t Pad_00[0x58];
    std::int32_t Int_58;
};
static_assert(offsetof(AttackOwnerFields, Int_58) == 0x58);

// 0x14071eac0: AttackActionClass slot 3. Original name unknown.
// Returns 0.0 when either argument is null or 0x14039a450(a, b+0x58, 0) is
// false. Otherwise tail-jumps to 0x1405e91a0(this, a, b), so its float is returned.
float AttackActionClass_Forward_If_Matches(void* self, void* a, void* b) {
    if (a == nullptr || b == nullptr) {
        return 0.0f;
    }
    auto* owner = static_cast<AttackOwnerFields*>(b);
    if (!static_cast<bool>(leaf::Relate_Related_Owner_Pair_Entry(a, owner->Int_58, std::uint8_t{0}))) {
        return 0.0f;
    }
    return static_cast<float>(leaf::Evaluate_Distance_Weight_RS(self, a, b));
}
REIMPL_REPLACE(0x14071eac0, leaf_ew::AttackActionClass_Forward_If_Matches);

// ---- BudgetInstantiationMarshallerClass -------------------------------------

struct MarshallerSubFields {
    std::uint8_t Pad_00[0xa8];
    std::uint8_t Flag_a8;
};
static_assert(offsetof(MarshallerSubFields, Flag_a8) == 0xa8);

struct MarshallerFields {
    std::uint8_t Pad_00[0x40];
    float Total_40;
    float Total_44;
    std::uint8_t Pad_48[0x50 - 0x48];
    MarshallerSubFields* Sub_50;
    std::uint8_t Pad_58[0xd0 - 0x58];
    void** Elements_d0;
};
static_assert(offsetof(MarshallerFields, Total_40) == 0x40);
static_assert(offsetof(MarshallerFields, Total_44) == 0x44);
static_assert(offsetof(MarshallerFields, Sub_50) == 0x50);
static_assert(offsetof(MarshallerFields, Elements_d0) == 0xd0);

// 0x1407284f0: BudgetInstantiationMarshallerClass slot 2. Original name unknown.
// The object is the r8 argument; the virtual's own this (rcx) is overwritten
// and unused. Nothing happens when the sub-object at +0x50 has a nonzero byte
// at +0xa8. Otherwise element = elements[index] (+0xd0) and the two int32
// results of 0x1403711c0(element, 0) are added as floats to the totals at +0x40
// and +0x44, in that order (the call is made once per total).
void BudgetInstantiationMarshallerClass_Add_Element_Totals(void* /*rcx: unused*/, std::int32_t index,
                                                           void* marshaller_object) {
    auto* marshaller = static_cast<MarshallerFields*>(marshaller_object);
    if (marshaller->Sub_50->Flag_a8 != 0) {
        return;
    }
    void* element = marshaller->Elements_d0[index];
    const float first = static_cast<float>(static_cast<std::int32_t>(leaf::Get_Type_Cost_VS(element, nullptr)));
    marshaller->Total_40 = first + marshaller->Total_40;
    const float second = static_cast<float>(static_cast<std::int32_t>(leaf::Get_Type_Cost_VS(element, nullptr)));
    marshaller->Total_44 = second + marshaller->Total_44;
}
REIMPL_REPLACE(0x1407284f0, leaf_ew::BudgetInstantiationMarshallerClass_Add_Element_Totals);

// ---- CameraClass ------------------------------------------------------------

struct CameraFields {
    std::uint8_t Pad_00[0x40];
    void* Member_40;  // 0x308-byte object, freed with its size
};
static_assert(offsetof(CameraFields, Member_40) == 0x40);

// 0x140261610: CameraClass slot 2, the scalar deleting destructor body at a
// slot other than 0. Original name unknown. Sets the CameraClass vtable,
// deletes the 0x308-byte member at +0x40 (0x140140500 is a bare `ret`,
// Do_Nothing), clears the member pointer, sets the RefCountClass base vtable
// (0x1407ff8b8), and deletes this (0x48 bytes) when flags bit 0 is set.
// Returns this.


}  // namespace leaf_ew
