#include <xmmintrin.h>
#include "game/leaf/leaf_jf/leaf_api_jf.hpp"
#include "game/foundation/quaternion_axis_table.hpp"
#include "game/foundation/trigonometry.hpp"
#include "game/foundation/math_runtime.hpp"
// Leaf group jf: never-assigned small routines whose direct callees are all
// recovered (or CRT/original code called through reimpl::call). The original
// names are unknown for all of them; the names here describe the behaviour.
// Skipped addresses and the reasons are listed in REPORT.txt.

#include "game/players/registry_access.hpp"
#include "game/foundation/byte_memory.hpp"
#include "core/hook.hpp"
#include "game/collision/collision_common.hpp"
#include "game/leaf/leaf_it/leaf_api_it.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace {

// ---- helpers --------------------------------------------------------------------

std::uint32_t Float_Bits_JF(float value) {
    std::uint32_t bits;
    std::memcpy(&bits, &value, sizeof(bits));
    return bits;
}

// sinf (0x140776650) is called only when the exponent bits of the argument are
// above 0x1d000000; a tiny argument is used unchanged (sin(x) == x there).
float Sin_Or_Angle_JF(float angle) {
    return (Float_Bits_JF(angle) & 0x7f800000u) > 0x1d000000u
               ? foundation::Sine(angle)
               : angle;
}

// cosf (0x140776150) is called only above the same exponent threshold; a tiny
// argument gives 1.0.
float Cos_Or_One_JF(float angle) {
    return (Float_Bits_JF(angle) & 0x7f800000u) > 0x1d000000u
               ? foundation::Cosine(angle)
               : 1.0f;
}

// sqrtf (0x140776d48), CRT.
float Sqrt_JF(float value) {
    return foundation::Square_Root(value);
}

// ---- 0x140234340 and 0x1402344f0: quaternion from a 4x4 row-major matrix -----
// The matrix is m[row * 4 + column]; the diagonal is m[0], m[5], m[10]. The output
// is (x, y, z, w) in out[0..3]. The next-axis table (0x140a155d8, int32 entries,
// read at run time) gives the cyclic successor of each axis. Both addresses hold
// the same code (only the RIP constants and jump targets differ).
void Matrix4_To_Quaternion_JF(float* out, const float* m) {
    const std::int32_t* next_axis = foundation::Quaternion_Next_Axes();
    const float trace = m[0] + m[5] + m[10];
    if (trace > 0.0f) {
        const float s = Sqrt_JF(trace + 1.0f);
        const float inverse = 0.5f / s;
        out[3] = s * 0.5f;
        out[0] = (m[9] - m[6]) * inverse;
        out[1] = (m[2] - m[8]) * inverse;
        out[2] = (m[4] - m[1]) * inverse;
        return;
    }
    // Trace not positive (or NaN): the largest diagonal term selects the axis.
    std::int32_t i = m[5] > m[0] ? 1 : 0;
    if (m[10] > m[i * 5]) {
        i = 2;
    }
    const std::int32_t j = next_axis[i];
    const std::int32_t k = next_axis[j];
    float s = Sqrt_JF((m[i * 5] - (m[k * 5] + m[j * 5])) + 1.0f);
    out[i] = s * 0.5f;
    // A zero root keeps the scale unchanged (ucomiss with jp/je: NaN divides).
    if (!(s == 0.0f)) {
        s = 0.5f / s;
    }
    out[3] = (m[j + k * 4] - m[k + j * 4]) * s;
    // Preserve original ADDSS/MULSS operand roles for distinct NaN payloads.
    out[j] = _mm_cvtss_f32(_mm_mul_ss(_mm_add_ss(_mm_load_ss(m + i + j * 4), _mm_load_ss(m + j + i * 4)), _mm_set_ss(s)));
    out[k] = _mm_cvtss_f32(_mm_mul_ss(_mm_add_ss(_mm_load_ss(m + i + k * 4), _mm_load_ss(m + k + i * 4)), _mm_set_ss(s)));
}

void Matrix4_To_Quaternion_Copy_JF(float* out, const float* m) {
    Matrix4_To_Quaternion_JF(out, m);
}

// ---- 0x140234880, 0x140234a30, 0x140234be0: quaternion times a half-angle ---
// rotation. q is (x, y, z, w) at q[0..3]; the angle is halved, and S = sin(half),
// C = cos(half), Z = S * 0.0 (the two zero products of the original, kept as
// products so their sign matches). The three routines differ only in which
// components of the rotation take S and which take Z.
void Quat_Multiply_Half_Angle_A_JF(float* q, float angle) {
    const float x = q[0];
    const float y = q[1];
    const float z = q[2];
    const float w = q[3];
    const float half = angle * 0.5f;
    const float S = Sin_Or_Angle_JF(half);
    const float C = Cos_Or_One_JF(half);
    const float Z = S * 0.0f;
    q[0] = w * S + x * C + (y * Z - z * Z);
    q[1] = (y * C + w * Z) - (x * Z - z * S);
    q[2] = w * Z + z * C + (x * Z - y * S);
    q[3] = w * C - ((x * S + y * Z) + z * Z);
}

void Quat_Multiply_Half_Angle_B_JF(float* q, float angle) {
    const float x = q[0];
    const float y = q[1];
    const float z = q[2];
    const float w = q[3];
    const float half = angle * 0.5f;
    const float S = Sin_Or_Angle_JF(half);
    const float C = Cos_Or_One_JF(half);
    const float Z = S * 0.0f;
    q[0] = w * Z + x * C + (y * Z - z * S);
    q[1] = (y * C + w * S) - (x * Z - z * Z);
    q[2] = w * Z + z * C + (x * S - y * Z);
    q[3] = w * C - ((x * Z + y * S) + z * Z);
}

void Quat_Multiply_Half_Angle_C_JF(float* q, float angle) {
    const float x = q[0];
    const float y = q[1];
    const float z = q[2];
    const float w = q[3];
    const float half = angle * 0.5f;
    const float S = Sin_Or_Angle_JF(half);
    const float C = Cos_Or_One_JF(half);
    const float Z = S * 0.0f;
    q[0] = w * Z + x * C + (y * S - z * Z);
    q[1] = (y * C + w * Z) - (x * S - z * Z);
    q[2] = w * S + z * C + (x * Z - y * Z);
    q[3] = w * C - ((x * Z + y * Z) + z * S);
}

// ---- 0x1402359b0: weights for blending two 4-float records -----------------
// params: +0x4 scale s (the length), +0x8 negate flag, +0x9 linear flag. With the
// linear flag clear the weights are sin(s - t*s) / s and sin(t*s) / s (sign
// flipped by the negate flag); with it set they are 1 - t and t.
struct Blend_Params_JF {
    std::uint8_t pad_0000[0x4];
    float Scale_4;
    std::uint8_t Negate_8;
    std::uint8_t Linear_9;
};
static_assert(offsetof(Blend_Params_JF, Scale_4) == 0x4);
static_assert(offsetof(Blend_Params_JF, Negate_8) == 0x8);
static_assert(offsetof(Blend_Params_JF, Linear_9) == 0x9);

void Blend_Four_Floats_JF(const float* a, const float* b, float t, float* out,
                          Blend_Params_JF* params) {
    float weight_a;
    float weight_b;
    if (params->Linear_9 == 0) {
        const float scale = params->Scale_4;
        const float inverse = 1.0f / scale;
        weight_a = Sin_Or_Angle_JF(scale - t * scale) * inverse;
        weight_b = Sin_Or_Angle_JF(t * scale) * inverse;
    } else {
        weight_a = 1.0f - t;
        weight_b = t;
    }
    if (params->Negate_8 != 0) {
        weight_b = -weight_b;
    }
    out[0] = weight_a * a[0] + weight_b * b[0];
    out[1] = weight_a * a[1] + weight_b * b[1];
    out[2] = weight_a * a[2] + weight_b * b[2];
    out[3] = weight_a * a[3] + weight_b * b[3];
}

// ---- 0x1403c5200: order three node pointers by squared distance to a point ---
// Each node has X at +0x8 and Y at +0xc. The distance is taken in the XY plane
// plus the squared point.z term (point z is negated, as in the original). Null
// pointers sort last: the first slot is compared with the second, then the third
// is inserted, with each comparison using the original's operand order.
struct Distance_Node_JF {
    std::uint8_t pad_0000[0x8];
    float X_8;
    float Y_c;
};
static_assert(offsetof(Distance_Node_JF, X_8) == 0x8);
static_assert(offsetof(Distance_Node_JF, Y_c) == 0xc);

float Squared_Distance_To_Point_JF(const Distance_Node_JF* node, const float* point) {
    const float dx = node->X_8 - point[0];
    const float dy = node->Y_c - point[1];
    const float dz = 0.0f - point[2];
    return dx * dx + dy * dy + dz * dz;
}

void Sort_Three_By_Distance_JF(Distance_Node_JF** first, Distance_Node_JF** second,
                               Distance_Node_JF** third, const float* point) {
    Distance_Node_JF* a = *second;
    Distance_Node_JF* b = *first;
    if (a == nullptr || (b != nullptr && Squared_Distance_To_Point_JF(a, point) <
                                             Squared_Distance_To_Point_JF(b, point))) {
        *second = b;
        *first = a;
        a = *second;
    }
    Distance_Node_JF* c = *third;
    if (c == nullptr) {
        *third = a;
        *second = nullptr;
        *second = *first;
        *first = nullptr;
        return;
    }
    if (a != nullptr && Squared_Distance_To_Point_JF(c, point) <
                            Squared_Distance_To_Point_JF(a, point)) {
        *third = a;
        *second = c;
        Distance_Node_JF* b2 = *first;
        if (b2 != nullptr && Squared_Distance_To_Point_JF(c, point) <
                                 Squared_Distance_To_Point_JF(b2, point)) {
            *second = b2;
            *first = c;
        }
    }
}

// ---- 0x1404f7060: object closest to the centroid of a pointer vector ---------
// The vector holds object pointers (begin at +0, end at +8). Objects have
// X at +0x78, Y at +0x7c and Z at +0x80. The result is the first object with the
// smallest distance to the mean position; 0 for an empty vector.
struct Object_Vector_JF {
    std::uintptr_t Begin_0;
    std::uintptr_t End_8;
};
static_assert(offsetof(Object_Vector_JF, End_8) == 0x8);

struct Centroid_Object_JF {
    std::uint8_t pad_0000[0x78];
    float X_78;
    float Y_7c;
    float Z_80;
};
static_assert(offsetof(Centroid_Object_JF, X_78) == 0x78);
static_assert(offsetof(Centroid_Object_JF, Y_7c) == 0x7c);
static_assert(offsetof(Centroid_Object_JF, Z_80) == 0x80);

const Centroid_Object_JF* Centroid_Object_At_JF(const Object_Vector_JF* vector, std::uint64_t index) {
    return reinterpret_cast<const Centroid_Object_JF*>(
        reinterpret_cast<const std::uintptr_t*>(vector->Begin_0)[index]);
}

std::uintptr_t Nearest_Object_To_Centroid_JF(void* self) {
    auto* vector = static_cast<Object_Vector_JF*>(self);
    const std::uint64_t count = (vector->End_8 - vector->Begin_0) >> 3;
    if (count == 0) {
        return 0;
    }
    float sum_x = 0.0f;
    float sum_y = 0.0f;
    float sum_z = 0.0f;
    std::uint64_t seen = 0;
    do {
        const Centroid_Object_JF* object = Centroid_Object_At_JF(vector, seen);
        sum_x = sum_x + object->X_78;
        sum_y = sum_y + object->Y_7c;
        sum_z = sum_z + object->Z_80;
        seen = seen + 1;
    } while (seen < count);

    const float inverse = 1.0f / static_cast<float>(count);
    std::uintptr_t best = 0;
    float best_distance = 0.0f;
    std::uint64_t index = 0;
    do {
        const std::uintptr_t candidate = reinterpret_cast<const std::uintptr_t*>(vector->Begin_0)[index];
        const Centroid_Object_JF* object = reinterpret_cast<const Centroid_Object_JF*>(candidate);
        const float dx = object->X_78 - inverse * sum_x;
        const float dy = object->Y_7c - inverse * sum_y;
        const float dz = object->Z_80 - inverse * sum_z;
        const float distance = Sqrt_JF(dx * dx + dy * dy + dz * dz);
        if (best == 0 || distance < best_distance) {
            best = candidate;
            best_distance = distance;
        }
        index = index + 1;
    } while (index < ((vector->End_8 - vector->Begin_0) >> 3));
    return best;
}

// ---- 0x1404fb9c0: bump a set of int32 counters by kind and amount ----------
// The holder (rdx; rcx is unused) at +0x8 points to an int32 array. `kind` (3..6) and `amount` pick the
// counters to increment; a kind below 3 bumps counters 0..amount-1. Kind 3 and kind
// 4 with amount 2 share a tail that bumps counters 0 and 2.
struct Counter_Holder_JF {
    std::uint8_t pad_0000[0x8];
    std::int32_t* Counters_8;
};
static_assert(offsetof(Counter_Holder_JF, Counters_8) == 0x8);

void Bump_Counters_JF(void* /*rcx: unused*/, std::uintptr_t self, std::int32_t kind, std::int32_t amount) {
    auto* holder = reinterpret_cast<Counter_Holder_JF*>(self);
    auto bump = [holder](std::int32_t index) { ++holder->Counters_8[index]; };
    if (kind < 3) {
        for (std::int64_t i = 0; i < amount; ++i) {
            bump(static_cast<std::int32_t>(i));
        }
        return;
    }
    if (kind == 3) {
        if (amount == 1) {
            bump(1);
            return;
        }
    } else if (kind == 4) {
        if (amount == 1) {
            bump(0);
            return;
        }
        if (amount == 3) {
            bump(0);
            bump(1);
            bump(2);
            return;
        }
        if (amount != 2) {
            return;
        }
    } else if (kind == 5) {
        if (amount == 1) {
            bump(0);
        } else if (amount == 2) {
            bump(1);
            bump(3);
        } else if (amount == 3) {
            bump(0);
            bump(2);
            bump(4);
        } else if (amount == 4) {
            bump(0);
            bump(1);
            bump(2);
            bump(3);
        }
        return;
    } else if (kind == 6) {
        if (amount == 1) {
            bump(0);
        } else if (amount == 2) {
            bump(2);
            bump(3);
        } else if (amount == 3) {
            bump(1);
            bump(3);
            bump(5);
        } else if (amount == 4 || amount == 5) {
            if (amount == 5) {
                bump(0);
            }
            bump(1);
            bump(2);
            bump(3);
            bump(4);
        }
        return;
    } else {
        return;
    }
    // Tail shared by kind 3 (amount other than 1) and kind 4 with amount 2.
    bump(0);
    bump(2);
}

// ---- 0x1402e9ae0: erase element `index` from a 0x28-byte element array -------
// The array is at +0x8 (data), count at +0x10 and flags at +0x14; bit 31 of the
// flags selects one bulk move. Returns false when the index is out of range.
struct Element_Vector_28_JF {
    std::uint8_t pad_0000[0x8];
    std::uint8_t* Data_8;
    std::int32_t Count_10;
    std::uint32_t Flags_14;
};
static_assert(offsetof(Element_Vector_28_JF, Data_8) == 0x8);
static_assert(offsetof(Element_Vector_28_JF, Count_10) == 0x10);
static_assert(offsetof(Element_Vector_28_JF, Flags_14) == 0x14);

void Copy_Element_28_JF(std::uint8_t* destination, const std::uint8_t* source) {
    std::memcpy(destination, source, 0x28);
}

bool Erase_Element_28_JF(void* self, std::int32_t index) {
    auto* vector = static_cast<Element_Vector_28_JF*>(self);
    if (index < 0) {
        return false;
    }
    const std::int32_t count = vector->Count_10;
    if (index >= count) {
        return false;
    }
    const std::int64_t position = index;
    const std::uint32_t remaining =
        static_cast<std::uint32_t>(count) - static_cast<std::uint32_t>(index) - 1u;
    std::uint8_t* base = vector->Data_8;
    if (remaining != 0) {
        if ((vector->Flags_14 & 0x80000000u) != 0) {
            foundation::Move_Bytes( base + position * 0x28, base + (position + 1) * 0x28,
                               static_cast<std::int64_t>(static_cast<std::int32_t>(remaining)) * 0x28);
            vector->Count_10 = vector->Count_10 - 1;
            return true;
        }
        if (static_cast<std::int32_t>(remaining) > 0) {
            // Unreachable for a valid index (index + 1 cannot wrap); kept as in the original.
            if (static_cast<std::int32_t>(static_cast<std::uint32_t>(index) + 1u) < index) {
                std::uint32_t n = remaining;
                std::int64_t source = static_cast<std::int64_t>(count - 1) * 0x28;
                std::int64_t destination =
                    static_cast<std::int64_t>(
                        static_cast<std::int32_t>(static_cast<std::uint32_t>(index) - 1u + remaining)) *
                    0x28;
                do {
                    Copy_Element_28_JF(base + destination, base + source);
                    --n;
                    source -= 0x28;
                    destination -= 0x28;
                } while (n != 0);
            } else {
                std::uint32_t n = remaining;
                std::int64_t source = (position + 1) * 0x28;
                do {
                    Copy_Element_28_JF(base + source - 0x28, base + source);
                    --n;
                    source += 0x28;
                } while (n != 0);
            }
        }
    }
    vector->Count_10 = vector->Count_10 - 1;
    return true;
}

// ---- 0x14065bf70 and 0x14065c040: maximum of table values over the owners ----
// Both are reached through a pointer (no direct caller). For every owner in the
// registry (0x140a16fd0) that is not flagged in the owner's flag table, the table
// entry is looked up and the maximum is kept in *out. The two routines differ in
// the flag passed to the lookup and in 0x14065c040 zeroing *out first.
struct Table_Owner_Context_JF {
    std::uint8_t pad_0000[0x50];
    std::uintptr_t Owner_50;
};
static_assert(offsetof(Table_Owner_Context_JF, Owner_50) == 0x50);

struct Table_Owner_Holder_JF {
    std::uint8_t pad_0000[0x58];
    Table_Owner_Context_JF* Context_58;
};
static_assert(offsetof(Table_Owner_Holder_JF, Context_58) == 0x58);

struct Table_Consumer_JF {
    std::uint8_t pad_0000[0x98];
    std::uintptr_t Table_98;
};
static_assert(offsetof(Table_Consumer_JF, Table_98) == 0x98);

// Registry count: (end - begin) >> 3 of the owner vector at 0x140a16fd0.
std::int64_t Owner_Registry_Count_JF() {
    const std::uintptr_t begin = *::players::Primary_Field<std::uintptr_t>();
    const std::uintptr_t end = *::players::Primary_Field<std::uintptr_t, 0x8>();
    return static_cast<std::int64_t>(end - begin) >> 3;
}

bool Max_Table_Value_Over_Owners_JF(void* self, void* holder, double* out, std::uint8_t use_first_table) {
    auto* consumer = static_cast<Table_Consumer_JF*>(self);
    auto* owner_holder = static_cast<Table_Owner_Holder_JF*>(holder);
    std::int32_t index = 0;
    std::int64_t count = Owner_Registry_Count_JF();
    if (0 < static_cast<std::int32_t>(count)) {
        do {
            void* owner = collision::Find_Owner_By_Index(collision::Owner_Manager(), index);
            const bool flagged = leaf::Flag_Table_Is_Clear_For_Entry(
                reinterpret_cast<void*>(owner_holder->Context_58->Owner_50), owner);
            if (!flagged) {
                void* object = collision::Find_Owner_By_Index(collision::Owner_Manager(), index);
                double value = 0.0;
                const bool found = leaf::Find_Table_Entry(reinterpret_cast<void*>(consumer->Table_98),
                                                          &value, object, use_first_table);
                if (found) {
                    // maxsd: keeps *out only when it is greater (a NaN gives value).
                    *out = *out > value ? *out : value;
                }
            }
            index = index + 1;
            count = Owner_Registry_Count_JF();
        } while (index < static_cast<std::int32_t>(count));
    }
    return true;
}

bool Max_Table_Value_Flag0_JF(void* self, void* holder, double* out) {
    return Max_Table_Value_Over_Owners_JF(self, holder, out, 0);
}

bool Max_Table_Value_Flag1_JF(void* self, void* holder, double* out) {
    *out = 0.0;
    return Max_Table_Value_Over_Owners_JF(self, holder, out, 1);
}

}  // namespace

// Registration: the address of each recovered routine.
REIMPL_REPLACE(0x140234340, Matrix4_To_Quaternion_JF);
REIMPL_REPLACE(0x1402344f0, Matrix4_To_Quaternion_Copy_JF);
REIMPL_REPLACE(0x140234880, Quat_Multiply_Half_Angle_A_JF);
REIMPL_REPLACE(0x140234a30, Quat_Multiply_Half_Angle_B_JF);
REIMPL_REPLACE(0x140234be0, Quat_Multiply_Half_Angle_C_JF);
REIMPL_REPLACE(0x1402359b0, Blend_Four_Floats_JF);
REIMPL_REPLACE(0x1403c5200, Sort_Three_By_Distance_JF);
REIMPL_REPLACE(0x1404f7060, Nearest_Object_To_Centroid_JF);
REIMPL_REPLACE(0x1404fb9c0, Bump_Counters_JF);
REIMPL_REPLACE(0x1402e9ae0, Erase_Element_28_JF);
REIMPL_REPLACE(0x14065bf70, Max_Table_Value_Flag0_JF);
REIMPL_REPLACE(0x14065c040, Max_Table_Value_Flag1_JF);
namespace leaf { bool Erase_Element_28_JF_Entry(void* self, std::int32_t index) { return Erase_Element_28_JF(self, index); } }  // 0x1402e9ae0
namespace leaf { void Sort_Three_By_Distance_LS_Entry(void* first, void* second, void* third, const float* point) { Sort_Three_By_Distance_JF(static_cast<Distance_Node_JF**>(first), static_cast<Distance_Node_JF**>(second), static_cast<Distance_Node_JF**>(third), point); } } // 0x1403c5200
namespace leaf { void Matrix4_To_Quaternion_JF_Entry(float* out,const float* matrix) {Matrix4_To_Quaternion_JF(out,matrix);} } // 0x140234340

// Native planet evaluator callback ABI adapters.
namespace engine::ai {
bool Planet_Callback_65bf70(void* self,void* context,const double* output,std::uint32_t){return static_cast<std::uint8_t>(::Max_Table_Value_Flag0_JF(self,context,const_cast<double*>(output)))!=0;}
bool Planet_Callback_65c040(void* self,void* context,const double* output,std::uint32_t){return static_cast<std::uint8_t>(::Max_Table_Value_Flag1_JF(self,context,const_cast<double*>(output)))!=0;}
}
