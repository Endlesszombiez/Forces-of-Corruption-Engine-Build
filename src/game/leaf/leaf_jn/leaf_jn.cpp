#include "game/foundation/scalar_one.hpp"
#include "game/ai/goal_manager.hpp"
// Leaf group jn: routines skipped by earlier rounds whose callees are now all
// recovered (READY_ROUND.txt). Original names are unknown for most of them;
// the names describe the behaviour. See REPORT.txt for each address.

#include "game/players/registry_access.hpp"
#include "core/hook.hpp"
#include "game/gameobject/go_a/go_a.hpp"
#include "game/gameobject/go_b/go_b.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_jn/leaf_api_jn.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/static_templates.hpp"

#include <intrin.h>

#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>

// Wrap_Degrees_180 (0x14020b6d0) is defined at file scope in leaf_b/misc_helpers.cpp.
float Wrap_Degrees_180(float angle);

namespace {

struct Path_Factors_JN {float First, Speed;};
static_assert(sizeof(Path_Factors_JN)==8);
struct Pointer_Vector_JN {
    Path_Factors_JN* Begin_00;
    Path_Factors_JN* End_08;
};
static_assert(sizeof(Pointer_Vector_JN) == 0x10);

// Owner of a 20-byte record array (begin +0x38, end +0x40).
struct Record20_Owner_JN {
    std::uint8_t Pad_00[0x38];
    std::uint8_t* Begin_38;
    std::uint8_t* End_40;
};
static_assert(offsetof(Record20_Owner_JN, Begin_38) == 0x38);
static_assert(offsetof(Record20_Owner_JN, End_40) == 0x40);

// Target object of the angle step: position x at +0x84, angle at +0x88, z at +0x8c.
struct Angle_Object_JN {
    std::uint8_t Pad_00[0x84];
    float X_84;
    float Angle_88;
    float Z_8c;
};
static_assert(offsetof(Angle_Object_JN, X_84) == 0x84);
static_assert(offsetof(Angle_Object_JN, Angle_88) == 0x88);
static_assert(offsetof(Angle_Object_JN, Z_8c) == 0x8c);

// Holder whose field at +0x28 is the target object.
struct Angle_Holder_JN {
    std::uint8_t Pad_00[0x28];
    Angle_Object_JN* Target_28;
};
static_assert(offsetof(Angle_Holder_JN, Target_28) == 0x28);

// Dword vector (begin pointer at +8 of the 0x18-byte object).
struct Dword_Vector_JN {
    std::uint8_t Pad_00[8];
    std::int32_t* Data_08;
    std::uint8_t Pad_10[8];
};
static_assert(sizeof(Dword_Vector_JN) == 0x18);

// Owner of two dword vectors at +0xa0 and +0xb8.
struct Dword_Vector_Pair_Owner_JN {
    std::uint8_t Pad_0000[0xa0];
    Dword_Vector_JN Vector_A0;
    Dword_Vector_JN Vector_B8;
};
static_assert(offsetof(Dword_Vector_Pair_Owner_JN, Vector_A0) == 0xa0);
static_assert(offsetof(Dword_Vector_Pair_Owner_JN, Vector_B8) == 0xb8);

// Vector object with begin +0, end +8, capacity end +0x10 (game allocator storage).
struct Byte_Vector_JN {
    std::uint8_t* Begin_00;
    std::uint8_t* End_08;
    std::uint8_t* Capacity_10;
};
static_assert(sizeof(Byte_Vector_JN) == 0x18);

// 16-byte record: qword key, dword value, byte flag (padding after).
struct Record16_JN {
    std::uint64_t Key_00;
    std::uint32_t Value_08;
    std::uint8_t Flag_0c;
    std::uint8_t Pad_0d[3];
};
static_assert(sizeof(Record16_JN) == 0x10);

// 40-byte record: double value at +0, flag word at +8, key at +0x18, mask word at +0x20.
struct Record40_JN {
    double Value_00;
    std::uint64_t Flags_08;
    std::uint8_t Pad_10[8];
    const void* Key_18;
    std::uint64_t Mask_20;
};
static_assert(sizeof(Record40_JN) == 0x28);

// Owner of the 40-byte record array (begin +0x28, end +0x30).
struct Record40_Owner_JN {
    std::uint8_t Pad_00[0x28];
    Record40_JN* Begin_28;
    Record40_JN* End_30;
};
static_assert(offsetof(Record40_Owner_JN, Begin_28) == 0x28);
static_assert(offsetof(Record40_Owner_JN, End_30) == 0x30);

// Filter object whose masks at +0x1648 and +0x1650 select the records.
struct Record_Filter_JN {
    std::uint8_t Pad_0000[0x1648];
    std::uint64_t Mask_1648;
    std::uint64_t Mask_1650;
};
static_assert(offsetof(Record_Filter_JN, Mask_1648) == 0x1648);
static_assert(offsetof(Record_Filter_JN, Mask_1650) == 0x1650);

// Global table bounds (begin at 0x140a16fd0, end at 0x140a16fd8).
std::int32_t Global_Table_Count_JN() {
    const std::int64_t bytes = static_cast<std::int64_t>(*::players::Primary_Field<std::uintptr_t, 0x8>() -
                                                         *::players::Primary_Field<std::uintptr_t>());
    return static_cast<std::int32_t>(bytes >> 3);
}

}  // namespace

namespace leaf {

// Each path sample holds two factors. The default pair at 0x140a440f8
// has both fields set to 1.0 and owns no resources.
void* Gated_Vector_Element_JN(void* self, std::uint32_t index) {
    static Path_Factors_JN fallback{1.0f,1.0f};
    auto* vector = static_cast<Pointer_Vector_JN*>(self);
    if (!vector->Begin_00 || index >= vector->End_08 - vector->Begin_00) return &fallback;
    return vector->Begin_00 + index;
}
REIMPL_REPLACE(0x1405c4b80, leaf::Gated_Vector_Element_JN);

// 0x14060f780: index 0 -> self+0xb8, 1 -> self+0x58, 2 -> self+0x88, anything else the default
// object 0x140b39880. Guarded by 0x140b39898.
void* Gated_Switch_Field_JN(void* self, std::uint32_t index) {
    // Own this selector's separate fallback and cleanup through the native CRT.
    struct Fallback_Vector {
        game_stl::Vector<void*> Storage{};
        ~Fallback_Vector() { if(Storage.First) game_stl::Free_Storage(&Storage); }
    };
    static Fallback_Vector fallback;
    auto* base = static_cast<std::uint8_t*>(self);
    switch (index) {
        case 0:
            return base + 0xb8;
        case 1:
            return base + 0x58;
        case 2:
            return base + 0x88;
        default:
            return &fallback.Storage;
    }
}
REIMPL_REPLACE(0x14060f780, leaf::Gated_Switch_Field_JN);

// 0x14067bfc0: the record array at self+0x38 holds 20-byte records (count = bytes / 20).
// Returns the record's field at +4 of element index. When index is past the end, returns
// the default record at 0x140b3a1e0, which the guard's initialiser fills first.
void* Gated_Record_Field_JN(void* self, std::uint32_t index) {
    struct Edge {float Cost; std::uint32_t Flags, Mask; std::uint8_t Disabled;};
    static_assert(sizeof(Edge)==16 && offsetof(Edge,Disabled)==12);
    static Edge fallback{1.0f,0,0x3fffff,0};
    auto* owner = static_cast<Record20_Owner_JN*>(self);
    const auto count = (static_cast<std::int64_t>(reinterpret_cast<std::uintptr_t>(owner->End_40) -
                                                  reinterpret_cast<std::uintptr_t>(owner->Begin_38))) /
                       20;
    if (static_cast<std::uint64_t>(index) < static_cast<std::uint64_t>(count)) {
        return static_cast<void*>(owner->Begin_38 + 20 * static_cast<std::uint64_t>(index) + 4);
    }
    return &fallback;
}
REIMPL_REPLACE(0x14067bfc0, leaf::Gated_Record_Field_JN);

// 0x1405c8fb0: advances a residual angle toward the object's angle. The residual is
// consumed by delta (when it covers |delta|, delta moves the angle and the residual is
// reduced by |delta|; otherwise the residual's sign-chosen part moves the angle and the
// residual is cleared), then the object's position triple (x, wrapped angle, z) is set.
// The Wrap_Degrees helpers are the recovered 0x14020b6d0 and 0x14020b710.
void Advance_Angle_Residual_JN(void* self, float delta, float* residual) {
    auto* holder = static_cast<Angle_Holder_JN*>(self);
    Angle_Object_JN* target = holder->Target_28;
    float position[3];
    position[0] = target->X_84;
    position[2] = target->Z_8c;
    float angle = Wrap_Degrees_180(target->Angle_88);
    const float value = *residual;
    const float absolute = std::fabs(delta);
    if (!(value >= absolute)) {
        if (delta > 0.0f) {
            angle = angle + value;
            *residual = 0.0f;
        } else if (0.0f > delta) {
            angle = angle - value;
            *residual = 0.0f;
        }
    } else {
        angle = angle + delta;
        *residual = *residual - static_cast<float>(std::fabs(static_cast<double>(delta)));
    }
    position[1] = Wrap_Degrees_To_0_360(angle);
    Set_Object_Position_Pair(target, position);
}
REIMPL_REPLACE(0x1405c8fb0, leaf::Advance_Angle_Residual_JN);

// 0x1405f0330: the object (rdx; rcx is not read) gets light-effect state 5, the three
// dwords of triple as chunk 1, the float 0x1407ffaf8 at +0x24, then the ratio holder
// is ensured (leaf_jc, 0x14039f2a0).
void Set_Light_Effect_Triple_JN(void* /*unused rcx*/, void* object, const float* triple) {
    std::int32_t values[3];
    std::memcpy(values, triple, sizeof values);
    auto* light = static_cast<GameObjectClass*>(object);
    gameobject::Set_Light_Effect_State(light, 5);
    gameobject::Set_Light_Effect_Chunk1(light, values);
    gameobject::Set_Light_Effect_Float_24(light, ::engine::constants::Scalar_One);
    Ensure_Holder_And_Set_Ratio_Entry(object);
}
REIMPL_REPLACE(0x1405f0330, leaf::Set_Light_Effect_Triple_JN);

// 0x140600aa0: releases the 40-byte records (destroy range, then the block) when the vector
// has storage, and makes the buffer the new storage: begin, begin + count, begin + capacity.
void Reset_Vector_Records40_JN(void* self, void* buffer, std::uint64_t count, std::uint64_t capacity) {
    auto* vector = static_cast<Byte_Vector_JN*>(self);
    std::uint8_t* begin = vector->Begin_00;
    if (begin != nullptr) {
        statics::Destroy_Range_Strings<0x28>(begin, vector->End_08);
        const std::int64_t span = static_cast<std::int64_t>(reinterpret_cast<std::uintptr_t>(vector->Capacity_10) -
                                                            reinterpret_cast<std::uintptr_t>(begin));
        const auto bytes = static_cast<std::uint64_t>((span / 40) * 40);
        game_stl::Deallocate_Bytes(begin, bytes);
    }
    auto* first = static_cast<std::uint8_t*>(buffer);
    vector->Begin_00 = first;
    vector->End_08 = first + count * 40;
    vector->Capacity_10 = first + capacity * 40;
}
REIMPL_REPLACE(0x140600aa0, leaf::Reset_Vector_Records40_JN);

// 0x14061b2c0: as the 40-byte variant for 16-byte records. Existing records are zeroed
// before their storage is released.
void Reset_Vector_Records16_JN(void* self, void* buffer, std::uint64_t count, std::uint64_t capacity) {
    auto* vector = static_cast<Byte_Vector_JN*>(self);
    std::uint8_t* begin = vector->Begin_00;
    if (begin != nullptr) {
        auto* end = reinterpret_cast<Record16_JN*>(vector->End_08);
        if (reinterpret_cast<Record16_JN*>(begin) != end) {
            for (auto* record = reinterpret_cast<Record16_JN*>(begin); record != end; ++record) {
                record->Key_00 = 0;
                record->Value_08 = 0;
                record->Flag_0c = 0;
            }
        }
        const std::uint64_t span = static_cast<std::uint64_t>(reinterpret_cast<std::uintptr_t>(vector->Capacity_10) -
                                                              reinterpret_cast<std::uintptr_t>(begin));
        game_stl::Deallocate_Bytes(begin, span & ~std::uint64_t{0xf});
    }
    auto* first = static_cast<std::uint8_t*>(buffer);
    vector->Begin_00 = first;
    vector->End_08 = first + count * 16;
    vector->Capacity_10 = first + capacity * 16;
}
REIMPL_REPLACE(0x14061b2c0, leaf::Reset_Vector_Records16_JN);

// 0x14068dbd0: average of the records that pass the filter masks (a record passes when
// its flag word or its mask word share a bit with the filter). A record whose key is the
// filter object itself returns its value directly. A null filter returns 0.
double Average_Matching_Records_JN(void* self, void* key) {
    if (key == nullptr) {
        return 0.0;
    }
    auto* owner = static_cast<Record40_Owner_JN*>(self);
    auto* filter = static_cast<Record_Filter_JN*>(key);
    Record40_JN* begin = owner->Begin_28;
    const auto count = static_cast<std::int32_t>(
        (static_cast<std::int64_t>(reinterpret_cast<std::uintptr_t>(owner->End_30) -
                                   reinterpret_cast<std::uintptr_t>(begin))) /
        40);
    double sum = 0.0;
    std::int32_t matched = 0;
    for (std::int32_t i = 0; i < count; ++i) {
        Record40_JN* record = begin + i;
        if (record->Key_18 == key) {
            return record->Value_00;
        }
        if ((filter->Mask_1648 & record->Flags_08) != 0 || (filter->Mask_1650 & record->Mask_20) != 0) {
            sum += record->Value_00;
            ++matched;
        }
    }
    if (matched == 0) {
        return 0.0;
    }
    return sum / static_cast<double>(matched);
}
REIMPL_REPLACE(0x14068dbd0, leaf::Average_Matching_Records_JN);

// 0x1406950f0: sizes two dword vectors (at +0xb8 and +0xa0) to the global table's count,
// then zeroes their elements.
void Reset_Dword_Vectors_From_Table_JN(void* self) {
    auto* owner = static_cast<Dword_Vector_Pair_Owner_JN*>(self);
    Resize_Dword_Vector_CE(&owner->Vector_B8, Global_Table_Count_JN(), true, true);
    Resize_Dword_Vector_CE(&owner->Vector_A0, Global_Table_Count_JN(), true, true);
    const std::int32_t count = Global_Table_Count_JN();
    for (std::int32_t i = 0; i < count; ++i) {
        owner->Vector_B8.Data_08[i] = 0;
        owner->Vector_A0.Data_08[i] = 0;
    }
}
REIMPL_REPLACE(0x1406950f0, leaf::Reset_Dword_Vectors_From_Table_JN);

// 0x1406b7bf0: releases the owner's member containers and resets its std::string at +0.
// Tidy order as compiled: +0x90 vector, +0x50 hash map, +0x38 vector, then the string.
void Clear_Owner_Members_JN(void* self) {engine::ai::Destroy_Goal_Record(self);}
REIMPL_REPLACE(0x1406b7bf0, leaf::Clear_Owner_Members_JN);

}  // namespace leaf
