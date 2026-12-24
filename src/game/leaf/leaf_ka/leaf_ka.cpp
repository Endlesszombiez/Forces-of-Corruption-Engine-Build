#include <bit>
#include "game/leaf/leaf_ka/position_query.hpp"
#include "game/simulation/random_state.hpp"
#include "game/modes/manager.hpp"
// Leaf group ka: ready-retry routines whose direct callees are recovered.
// Original names are unknown for all of them; the names here describe the behaviour.
// REPORT.txt lists every assigned address and whether it was done or skipped.

#include "core/hook.hpp"
#include "game/collision/collision_common.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/foundation/random_hash.hpp"
#include "game/leaf/leaf_ka/leaf_api_ka.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_ge/leaf_api_ge.hpp"

#include <cstddef>
#include <cstdint>

// Global function of misc_helpers.cpp (0x14020b6d0): wraps an angle in degrees.
float Wrap_Degrees_180(float angle);

namespace {

// minss / maxss: the second operand is returned unless the first compares strictly
// (NaN in either operand yields the second operand).
float Min_Ss(float first, float second) {
    return first < second ? first : second;
}

float Max_Ss(float first, float second) {
    return first > second ? first : second;
}

// ---- 0x1405a4040: clamp a point into the overlap of two int rectangles ------------
// Rectangles are (x, y, width, height). The start and end comparisons on x and y
// are unsigned; the clamp of the point's coordinates is signed.

struct Int_Pair {
    std::int32_t First_00;
    std::int32_t Second_04;
};
static_assert(sizeof(Int_Pair) == 8);

struct Int_Rect {
    std::int32_t X_00;
    std::int32_t Y_04;
    std::int32_t Width_08;
    std::int32_t Height_0c;
};
static_assert(sizeof(Int_Rect) == 0x10);
static_assert(offsetof(Int_Rect, Height_0c) == 0x0c);

void* Clamp_Point_To_Overlap_Rect(void* unused, void* out_void, const void* point_void, const void* rect_a_void,
                                  const void* rect_b_void) {
    (void)unused;  // rcx is never read
    auto* out = static_cast<Int_Pair*>(out_void);
    const auto* point = static_cast<const Int_Pair*>(point_void);
    const auto* rect_a = static_cast<const Int_Rect*>(rect_a_void);
    const auto* rect_b = static_cast<const Int_Rect*>(rect_b_void);

    // The original zeroes the output qword before reading the inputs.
    out->First_00 = 0;
    out->Second_04 = 0;

    const std::uint32_t a_x = static_cast<std::uint32_t>(rect_a->X_00);
    const std::uint32_t b_x = static_cast<std::uint32_t>(rect_b->X_00);
    const std::uint32_t b_end_x = b_x + static_cast<std::uint32_t>(rect_b->Width_08);
    const std::uint32_t a_end_x = static_cast<std::uint32_t>(rect_a->Width_08) + a_x;

    if (a_x == b_end_x || a_end_x == b_x) {
        // Not overlapping in x: the x result is an edge of B, the y result is clamped
        // against the larger start and the smaller end of the two y spans.
        const std::uint32_t a_y = static_cast<std::uint32_t>(rect_a->Y_04);
        const std::uint32_t b_y = static_cast<std::uint32_t>(rect_b->Y_04);
        const std::uint32_t mid = b_y > a_y ? b_y : a_y;  // cmova: unsigned maximum
        const std::uint32_t b_end_y = static_cast<std::uint32_t>(rect_b->Height_0c) + b_y;
        const std::uint32_t a_end_y = static_cast<std::uint32_t>(rect_a->Height_0c) + a_y;
        const std::uint32_t y_end = (b_end_y - 1 >= a_end_y - 1) ? a_end_y : b_end_y;
        const auto y_last = static_cast<std::int32_t>(y_end - 1);

        const std::uint32_t x_edge = a_x >= b_x ? b_end_x - 1 : b_x;
        out->First_00 = static_cast<std::int32_t>(x_edge);

        const auto mid_signed = static_cast<std::int32_t>(mid);
        if (point->Second_04 >= mid_signed) {
            std::int32_t clamped = point->Second_04;
            if (clamped > y_last) {
                clamped = y_last;
            }
            out->Second_04 = clamped;
        } else {
            out->Second_04 = mid_signed;
        }
        return out_void;
    }

    // Overlapping in x: the x result clamps the point's x into [left, right]; the y
    // result is B's bottom or top edge depending on A's start.
    const std::uint32_t left = b_x > a_x ? b_x : a_x;  // cmova: unsigned maximum
    const std::uint32_t right_end = (b_end_x - 1 >= a_end_x - 1) ? a_end_x : b_end_x;
    const auto right = static_cast<std::int32_t>(right_end - 1);

    std::uint32_t y_edge = static_cast<std::uint32_t>(rect_b->Y_04);
    if (static_cast<std::uint32_t>(rect_a->Y_04) >= y_edge) {  // jb skips when A starts below B
        y_edge = y_edge - 1 + static_cast<std::uint32_t>(rect_b->Height_0c);
    }
    out->Second_04 = static_cast<std::int32_t>(y_edge);

    const auto left_signed = static_cast<std::int32_t>(left);
    if (point->First_00 < left_signed) {
        out->First_00 = left_signed;
    } else {
        std::int32_t clamped = point->First_00;
        if (clamped > right) {
            clamped = right;
        }
        out->First_00 = clamped;
    }
    return out_void;
}

// ---- 0x14049bc30: transform a 3-vector through one of two 3x4 affine blocks -------
// Each block has three rows of four floats (three coefficients and a translation).
// The first flag (r9b) selects block A; block A gates on its own enable byte at +0x140,
// block B on +0x141. Block A adds an extra term to z from +0x144, block B from +0x148.

struct Affine_Pair_Block {
    std::uint8_t Unknown_00[0xe0];
    float A_Row0[4];
    float A_Row1[4];
    float A_Row2[4];
    float B_Row0[4];
    float B_Row1[4];
    float B_Row2[4];
    std::uint8_t Enabled_A_140;
    std::uint8_t Enabled_B_141;
    std::uint8_t Unknown_142[2];
    float A_Z_Extra_144;
    float B_Z_Extra_148;
};
static_assert(offsetof(Affine_Pair_Block, A_Row0) == 0xe0);
static_assert(offsetof(Affine_Pair_Block, A_Row2) == 0x100);
static_assert(offsetof(Affine_Pair_Block, B_Row0) == 0x110);
static_assert(offsetof(Affine_Pair_Block, B_Row2) == 0x130);
static_assert(offsetof(Affine_Pair_Block, Enabled_A_140) == 0x140);
static_assert(offsetof(Affine_Pair_Block, Enabled_B_141) == 0x141);
static_assert(offsetof(Affine_Pair_Block, A_Z_Extra_144) == 0x144);
static_assert(offsetof(Affine_Pair_Block, B_Z_Extra_148) == 0x148);

struct Affine_Input {
    std::uint8_t Unknown_00[0x18];
    float X_18;
    float Y_1c;
    float Z_20;
};
static_assert(offsetof(Affine_Input, Z_20) == 0x20);

// One output coordinate in the original's summation order:
// ((row[1] * y + row[0] * x) + row[2] * z) + row[3].
float Affine_Row_Dot(const float* row, float x, float y, float z) {
    float sum = row[1] * y;
    sum += row[0] * x;
    sum += row[2] * z;
    return sum + row[3];
}

bool Transform_Vector_By_Affine_Block(const void* block_void, const void* input_void, void* out_void,
                                      bool use_block_a) {
    const auto* block = static_cast<const Affine_Pair_Block*>(block_void);
    const auto* input = static_cast<const Affine_Input*>(input_void);
    auto* out = static_cast<float*>(out_void);

    if (use_block_a) {
        if (block->Enabled_A_140 == 0) {
            return false;
        }
        // Each output is stored before the next row reads the input again (the input
        // may overlap the output), so every row reads the input fields at its own point.
        out[0] = Affine_Row_Dot(block->A_Row0, input->X_18, input->Y_1c, input->Z_20);
        out[1] = Affine_Row_Dot(block->A_Row1, input->X_18, input->Y_1c, input->Z_20);
        const float z = Affine_Row_Dot(block->A_Row2, input->X_18, input->Y_1c, input->Z_20);
        out[2] = z;  // the original stores z, then the z plus the extra term
        out[2] = z + block->A_Z_Extra_144;
        return true;
    }

    if (block->Enabled_B_141 == 0) {
        return false;
    }
    out[0] = Affine_Row_Dot(block->B_Row0, input->X_18, input->Y_1c, input->Z_20);
    out[1] = Affine_Row_Dot(block->B_Row1, input->X_18, input->Y_1c, input->Z_20);
    const float z = Affine_Row_Dot(block->B_Row2, input->X_18, input->Y_1c, input->Z_20);
    out[2] = z;  // the original stores z, then the z plus the extra term
    out[2] = z + block->B_Z_Extra_148;
    return true;
}

// ---- Heading clamps: 0x1403abe40 and 0x1403abf80 ----------------------------------
// The object's heading (Heading_84, degrees) is moved by a y and a z delta clamped to
// a bound. The bound is the limit when it is positive (or NaN), otherwise the scale
// returned by Scaled_Field_38C_By_Mode of the object's source at +0x298.

struct Heading_Object {
    std::uint8_t Unknown_00[0x78];
    float Origin_78[3];   // vector passed to Direction_To_Euler_BV as "from"
    float Heading_84[3];  // components 1 and 2 are headings in degrees
    std::uint8_t Unknown_90[0x298 - 0x90];
    void* Scale_Source_298;
};
static_assert(offsetof(Heading_Object, Origin_78) == 0x78);
static_assert(offsetof(Heading_Object, Heading_84) == 0x84);
static_assert(offsetof(Heading_Object, Scale_Source_298) == 0x298);

float Clamp_Bound(Heading_Object* object, float limit) {
    if (!(limit <= 0.0f)) {  // jb: 0 < limit, or unordered (NaN) keeps the limit
        return limit;
    }
    return leaf::Scaled_Field_38C_By_Mode(object->Scale_Source_298);
}

// Clamped delta of one axis: zero for a zero delta, min(bound, delta) for a positive
// delta, max(-bound, delta) otherwise (including NaN).
float Clamp_Axis_Delta(float bound, float delta) {
    if (delta == 0.0f) {
        return 0.0f;
    }
    if (delta > 0.0f) {
        return Min_Ss(bound, delta);
    }
    return Max_Ss(-bound, delta);
}

void Apply_Clamped_Heading_Deltas(Heading_Object* object, float bound, float delta_y, float delta_z, bool enable_z,
                                  bool enable_y) {
    float clamped_y = 0.0f;
    float clamped_z = 0.0f;
    if (enable_y) {
        clamped_y = Clamp_Axis_Delta(bound, Wrap_Degrees_180(delta_y));
    }
    if (enable_z) {
        clamped_z = Clamp_Axis_Delta(bound, Wrap_Degrees_180(delta_z));
    }

    const float step[3] = {0.0f, clamped_y, clamped_z};
    float next[3];
    leaf::Angle_Vec3_Add_Entry(object->Heading_84, next, step);
    leaf::Set_Object_Position_Pair(object, next);
}

// 0x1403abe40: heading toward a source vector (its y and z against the heading).
void Clamp_Heading_Toward_Source(void* object_void, const void* source_void, float limit, bool enable_z,
                                 bool enable_y) {
    auto* object = static_cast<Heading_Object*>(object_void);
    const auto* source = static_cast<const float*>(source_void);
    const float bound = Clamp_Bound(object, limit);
    const float delta_y = source[1] - object->Heading_84[1];
    const float delta_z = source[2] - object->Heading_84[2];
    Apply_Clamped_Heading_Deltas(object, bound, delta_y, delta_z, enable_z, enable_y);
}

// 0x1403abf80: heading toward the Euler angles of the direction from the object's origin
// to the target vector.
void Clamp_Heading_Toward_Direction(void* object_void, const void* target, float limit, bool enable_z,
                                    bool enable_y) {
    auto* object = static_cast<Heading_Object*>(object_void);
    float direction[3];
    leaf::Direction_To_Euler_BV(direction, object->Origin_78, target);
    const float bound = Clamp_Bound(object, limit);
    const float delta_y = direction[1] - object->Heading_84[1];
    const float delta_z = direction[2] - object->Heading_84[2];
    Apply_Clamped_Heading_Deltas(object, bound, delta_y, delta_z, enable_z, enable_y);
}

// ---- 0x14042c270: random walk of two offsets, clamped to a speed-scaled bound ----------
// The owner's box at +0xa8 holds the step numerator at +0xec and three offsets at
// +0x12c, +0x130, +0x134. The owner's speed source at +0x298 supplies a scale at +0x16a8
// and the bound at +0x16ac. Two samples from the global random state move x and y; z is
// only re-stored.

struct Walk_Box {
    std::uint8_t Unknown_00[0xec];
    float Step_Numerator_Ec;
    std::uint8_t Unknown_f0[0x12c - 0xf0];
    float Offset_X_12c;
    float Offset_Y_130;
    float Offset_Z_134;
};
static_assert(offsetof(Walk_Box, Step_Numerator_Ec) == 0xec);
static_assert(offsetof(Walk_Box, Offset_X_12c) == 0x12c);
static_assert(offsetof(Walk_Box, Offset_Z_134) == 0x134);

struct Walk_Speed_Source {
    std::uint8_t Unknown_00[0x16a8];
    float Scale_16a8;
    float Limit_16ac;
};
static_assert(offsetof(Walk_Speed_Source, Scale_16a8) == 0x16a8);
static_assert(offsetof(Walk_Speed_Source, Limit_16ac) == 0x16ac);

struct Walk_Owner {
    std::uint8_t Unknown_00[0xa8];
    Walk_Box* Box_a8;
    std::uint8_t Unknown_b0[0x298 - 0xb0];
    Walk_Speed_Source* Speed_298;
};
static_assert(offsetof(Walk_Owner, Box_a8) == 0xa8);
static_assert(offsetof(Walk_Owner, Speed_298) == 0x298);

void Advance_Walk_Offsets(void* owner_void) {
    if (owner_void == nullptr) {
        return;
    }
    auto* owner = static_cast<Walk_Owner*>(owner_void);
    Walk_Box* box = owner->Box_a8;
    if (box == nullptr) {
        return;
    }
    float offset_x = box->Offset_X_12c;
    float offset_y = box->Offset_Y_130;
    float offset_z = box->Offset_Z_134;

    // Both samples use the process-wide random state and the same count.
    std::uint32_t* state = engine::simulation::Random_State_Field<std::uint32_t>();
    constexpr std::uint32_t sample_count = 10; // 0x140a28ba0
    const float sample_x = foundation::random_symmetric_average(state, sample_count);
    const float sample_y = foundation::random_symmetric_average(state, sample_count);

    Walk_Speed_Source* speed = owner->Speed_298;
    if (speed == nullptr) {
        return;
    }
    const float scale_factor = speed->Scale_16a8;
    const float speed_value = collision::Collision_Type_Speed(speed, owner);
    const float scale = (box->Step_Numerator_Ec / speed_value) * scale_factor;
    const float bound = speed->Limit_16ac;

    offset_x = offset_x + sample_x * scale;
    offset_y = offset_y + sample_y * scale;
    offset_z = offset_z + 0.0f;  // the original adds zero (keeps -0.0 as +0.0)

    const float negative = -bound;
    const float upper = negative + bound * 2.0f;
    box->Offset_Z_134 = offset_z;
    box->Offset_X_12c = Min_Ss(upper, Max_Ss(negative, offset_x));
    box->Offset_Y_130 = Min_Ss(upper, Max_Ss(negative, offset_y));
}

// ---- 0x140538830: keyed lookup in a hashed triple map, with a registry fallback ----------
// The bucket is chosen by a Schrage reduction of (key ^ 0xdeadbeef), with the sign bit
// cleared, modulo 0x7fffffff. Buckets are (first, last) node pairs in a list ordered by
// key; the search walks back from last while the node key is above the key.

struct Hash_Node {
    Hash_Node* Next_00;
    Hash_Node* Prev_08;
    std::int32_t Key_10;
    std::uint32_t Unknown_14;
    void* Value_18;
};
static_assert(offsetof(Hash_Node, Prev_08) == 0x08);
static_assert(offsetof(Hash_Node, Key_10) == 0x10);
static_assert(offsetof(Hash_Node, Value_18) == 0x18);

struct Hash_Bucket {
    Hash_Node* First_00;
    Hash_Node* Last_08;
};

struct Keyed_Triple_Map {
    std::uint8_t Unknown_00[0x18];
    Hash_Node* End_18;
    std::uint8_t Unknown_20[0x8];
    Hash_Bucket* Buckets_28;
    std::uint8_t Unknown_30[0x40 - 0x30];
    std::uintptr_t Bucket_Mask_40;
};
static_assert(offsetof(Keyed_Triple_Map, End_18) == 0x18);
static_assert(offsetof(Keyed_Triple_Map, Buckets_28) == 0x28);
static_assert(offsetof(Keyed_Triple_Map, Bucket_Mask_40) == 0x40);

// The global at 0x140b15418 is the game object; its registry is the pointer at +0x18.
struct Game_Registry_Holder {
    std::uint8_t Unknown_00[0x18];
    void* Registry_18;
};
static_assert(offsetof(Game_Registry_Holder, Registry_18) == 0x18);

struct Found_Position {
    std::uint8_t Unknown_00[0x78];
    std::uint32_t Dword_78;
    std::uint32_t Dword_7c;
    std::uint32_t Dword_80;
};
static_assert(offsetof(Found_Position, Dword_80) == 0x80);

struct Dword_Triple {
    std::uint32_t Value_00;
    std::uint32_t Value_04;
    std::uint32_t Value_08;
};

// Bucket hash: x = (key ^ 0xdeadbeef) & 0x7fffffff; q = ((x - hi) / 2 + hi) >> 16 where
// hi is the high dword of x * 0x69c16bd; the result is 16807 * (x - q * 127773) - 2836 * q,
// plus 0x7fffffff when that is negative.
std::int32_t Schrage_Bucket_Hash(std::int32_t key) {
    std::uint32_t x = static_cast<std::uint32_t>(key) ^ 0xdeadbeefu;
    x &= 0x7fffffffu;
    const std::uint64_t product = static_cast<std::uint64_t>(0x69c16bdu) * x;
    const auto hi = static_cast<std::uint32_t>(product >> 32);
    const std::uint32_t q = (((x - hi) >> 1) + hi) >> 16;
    const std::uint32_t remainder = x - q * 0x1f31du;
    const auto value = static_cast<std::int32_t>(remainder * 0x41a7u - q * 0xb14u);
    if (value < 0) {
        return static_cast<std::int32_t>(static_cast<std::uint32_t>(value) + 0x7fffffffu);
    }
    return value;
}

bool Find_Triple_By_Id_Hash(void* map_void, std::int32_t key, std::int32_t index, void* out_void) {
    auto* map = static_cast<Keyed_Triple_Map*>(map_void);
    Hash_Node* const end = map->End_18;

    const auto bucket_index = static_cast<std::uint64_t>(static_cast<std::int64_t>(Schrage_Bucket_Hash(key))) &
                              map->Bucket_Mask_40;
    const Hash_Bucket bucket = map->Buckets_28[bucket_index];

    Hash_Node* node = bucket.Last_08;
    if (node != end) {
        bool reachable = true;
        if (node->Key_10 > key) {
            for (;;) {
                if (node == bucket.First_00) {
                    reachable = false;
                    break;
                }
                node = node->Prev_08;
                if (!(key < node->Key_10)) {
                    break;
                }
            }
        }
        if (reachable && !(node->Key_10 < key) && node != end) {
            // The found node's value is copied as a 12-byte triple at the given index.
            if (leaf_ea::Copy_Triple_By_Base_Index_Clamped_Entry(node->Value_18, index, out_void)) {
                return true;
            }
        }
    }

    // Registry fallback (0x140538830 at 0x1405388f2): the object's position triple.
    auto* holder = static_cast<Game_Registry_Holder*>(*engine::modes::Manager_Field<void*,0x38>());
    void* object = collision::Find_Object_By_Id(holder->Registry_18, static_cast<std::uint32_t>(key));
    if (object == nullptr) {
        return false;
    }
    auto* found = static_cast<Found_Position*>(object);
    auto* out = static_cast<Dword_Triple*>(out_void);
    out->Value_00 = found->Dword_78;
    out->Value_04 = found->Dword_7c;
    out->Value_08 = found->Dword_80;
    return true;
}

}  // namespace

REIMPL_REPLACE(0x1405a4040, Clamp_Point_To_Overlap_Rect);
REIMPL_REPLACE(0x14049bc30, Transform_Vector_By_Affine_Block);
REIMPL_REPLACE(0x1403abe40, Clamp_Heading_Toward_Source);
REIMPL_REPLACE(0x1403abf80, Clamp_Heading_Toward_Direction);
REIMPL_REPLACE(0x14042c270, Advance_Walk_Offsets);
REIMPL_REPLACE(0x140538830, Find_Triple_By_Id_Hash);
namespace leaf { void Clamp_Heading_Toward_Source_Entry(void* object, const void* source, float limit, bool enable_z, bool enable_y) { Clamp_Heading_Toward_Source(object, source, limit, enable_z, enable_y); } }  // 0x1403abe40

namespace leaf {bool Transform_Vector_By_Affine_Block_Entry(const void* owner,const void* input,void* output,bool useA){return ::Transform_Vector_By_Affine_Block(owner,input,output,useA);}}
namespace leaf { bool Find_Triple_By_Id_KA_Entry(void* map, std::uint32_t id, std::int32_t index, void* output) { return ::Find_Triple_By_Id_Hash(map, std::bit_cast<std::int32_t>(id), index, output); } } // 0x140538830
