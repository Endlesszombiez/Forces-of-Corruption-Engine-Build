#include "game/render/link_emitters.hpp"
#include "game/render/camera_fitting.hpp"
#include "game/render/irradiance.hpp"
// Leaf group hl: small original routines called from one place each.
// Original names are unknown for all of them; the names describe what each
// routine does. Routines that could not be reproduced exactly are listed in
// the group report, not written here.

#include "core/hook.hpp"
#include "game/statics/static_templates.hpp"

#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_tu/leaf_api_tu.hpp"

namespace {

// Constants read from .rdata (verified with the image bytes):
//   0x1408007dc = 3.1415927 (float 0x40490fdb)
//   0x140819b3c = 6.2831855 (float 0x40c90fdb)
constexpr float kPiFloat = 3.1415927f;
constexpr float kTwoPiFloat = 6.2831855f;

// `ucomiss; je` takes the equal branch for equal OR unordered (NaN) operands,
// unlike C++ `==`. Mirror that exactly.
bool Equal_Or_Unordered(float x, float y) {
    return !(x < y || x > y);
}

// ---- 0x140172df0 ------------------------------------------------------------
// Original name unknown. Walks the vector of entity pointers at +0xd0/+0xd8 of
// the owner, calls 0x1401619b0 on each entity, then writes three floats and
// the kind value 5 into the entity's pose record. The record is the one at
// +0x298 of the entity, or else the inline record at +0x464 of the object
// pointed to by the entity's +0x118 field.
struct Hl_Pose_Record {
    std::uint32_t Kind_0;
    std::uint8_t pad_4[0x24];
    float Param3_28;
    std::uint8_t pad_2c[4];
    float Param4_30;
    float Param2_34;
};
static_assert(offsetof(Hl_Pose_Record, Kind_0) == 0x0);
static_assert(offsetof(Hl_Pose_Record, Param3_28) == 0x28);
static_assert(offsetof(Hl_Pose_Record, Param4_30) == 0x30);
static_assert(offsetof(Hl_Pose_Record, Param2_34) == 0x34);

struct Hl_Pose_Host {
    std::uint8_t pad_0[0x464];
    Hl_Pose_Record Record_464;
};
static_assert(offsetof(Hl_Pose_Host, Record_464) == 0x464);

struct Hl_Entity {
    std::uint8_t pad_0[0x118];
    Hl_Pose_Host* Host_118;
    std::uint8_t pad_120[0x298 - 0x120];
    Hl_Pose_Record* Pose_298;
};
static_assert(offsetof(Hl_Entity, Host_118) == 0x118);
static_assert(offsetof(Hl_Entity, Pose_298) == 0x298);

struct Hl_Entity_Owner {
    std::uint8_t pad_0[0xd0];
    Hl_Entity** Begin_d0;
    Hl_Entity** End_d8;
};
static_assert(offsetof(Hl_Entity_Owner, Begin_d0) == 0xd0);
static_assert(offsetof(Hl_Entity_Owner, End_d8) == 0xd8);

// Element count as the original computes it: signed byte distance, shifted.
std::int64_t Entity_Count(const Hl_Entity_Owner* owner) {
    const std::int64_t bytes = static_cast<std::int64_t>(
        reinterpret_cast<std::uintptr_t>(owner->End_d8) -
        reinterpret_cast<std::uintptr_t>(owner->Begin_d0));
    return bytes >> 3;
}

void Set_Entity_Poses_Kind5(void* self, float p2, float p3, float p4) {
    auto* owner = static_cast<Hl_Entity_Owner*>(self);
    std::uint64_t i = 0;
    std::int64_t count = Entity_Count(owner);
    if (count != 0) {
        do {
            leaf::Ensure_Render_Settings_QI(owner->Begin_d0[i]);
            Hl_Entity* entity = owner->Begin_d0[i];
            Hl_Pose_Record* record = entity->Pose_298;
            if (record == nullptr) {
                // The original does not test this sum: a null host still
                // yields host + 0x464 as the record address.
                record = &entity->Host_118->Record_464;
            }
            record->Param4_30 = p4;
            record->Param3_28 = p3;
            record->Param2_34 = p2;
            record->Kind_0 = 5;
            i = static_cast<std::uint32_t>(i + 1);
            count = Entity_Count(owner);
        } while (i < static_cast<std::uint64_t>(count));
    }
}
REIMPL_REPLACE(0x140172df0, Set_Entity_Poses_Kind5);

// ---- 0x1401997f0 ------------------------------------------------------------
// Original name unknown. Evaluates three outputs from a two-float input: the
// input is scaled by 2*pi/rate, reduced through 0x140776650 (a sine-like
// helper) when its exponent is large, combined with the object's terms, and
// written as three half-scaled products.
struct Hl_Wave_Params {
    std::uint8_t pad_0[0x1a8];
    float A_1a8;
    float Scale_1ac;
    float B_1b0;
    float C_1b4;
    float Divisor_1b8;
    float Rate_1bc;
};
static_assert(offsetof(Hl_Wave_Params, A_1a8) == 0x1a8);
static_assert(offsetof(Hl_Wave_Params, Rate_1bc) == 0x1bc);

// Argument passes through 0x140776650 only when its exponent field is above
// 0x1d000000 (unsigned compare on the masked bits).

void Eval_Wave_Vector(void* self, const float* in, float* out) {
    engine::graphics::Evaluate_Wind_Vector(self,in,out);
}
REIMPL_REPLACE(0x1401997f0, Eval_Wave_Vector);

// ---- 0x1401a9e30 ------------------------------------------------------------
// Original name unknown. Deleting-destructor shape: destroys six 0x20-byte child
// objects at +0x18..+0x40 (each through 0x1401a82c0, then the game's sized
// delete), and when bit 0 of the flag is set frees the 0x48-byte object itself.
// Returns the object pointer.
struct Hl_Six_Child_Object {
    std::uint8_t pad_0[0x18];
    void* Child_18;
    void* Child_20;
    void* Child_28;
    void* Child_30;
    void* Child_38;
    void* Child_40;
};
static_assert(offsetof(Hl_Six_Child_Object, Child_18) == 0x18);
static_assert(offsetof(Hl_Six_Child_Object, Child_40) == 0x40);
static_assert(sizeof(Hl_Six_Child_Object) == 0x48);

// 0x1401a82c0 is the recovered statics::Forward_To_Field<0x8, operator delete>:
// frees the object at +8 when it is set. Called directly, as the recovered
// routine. The extra register arguments it forwards are ignored by delete.




// ---- 0x14019bc50 ------------------------------------------------------------
// Original name unknown. Six passes over the vector of 0x30-byte elements at
// the object's first two qwords (begin, end). Each pass calls 0x14019c9d0 for
// every element with the current output cursor, then advances the cursor by
// 0x10. The cursor starts 0x30 past the given address. The element count is
// re-read on every inner step, as in the original.
struct Hl_Element_Range {
    std::uintptr_t Begin_0;
    std::uintptr_t End_8;
};
static_assert(sizeof(Hl_Element_Range) == 0x10);

void Fill_Six_Rows_From_Elements(void* self, std::uintptr_t out) {
    engine::graphics::Clip_Polygons_To_Frustum(self,reinterpret_cast<const void*>(out));
}

// ---- 0x1401aaed0 ------------------------------------------------------------
// Original name unknown. Maps an integer screen point (x, y) on a w x h
// surface to a unit-sphere direction written to out[0..2]. The surface sizes
// are int32 at +0 and +4 and the scale is a float at +8 (both spans are scaled
// by it). Halving truncates toward zero. When the flag at +0x134 is nonzero
// the signs of the two factors are inverted. Inside the disc, z is
// sqrt(1 - x^2 - y^2); outside, x and y are normalised and z is 0.
struct Hl_Viewport {
    std::int32_t Width_0;
    std::int32_t Height_4;
    float Scale_8;
    std::uint8_t pad_c[0x128];
    std::int32_t Flip_134;
};
static_assert(offsetof(Hl_Viewport, Scale_8) == 0x8);
static_assert(offsetof(Hl_Viewport, Flip_134) == 0x134);

float* Map_Point_To_Unit_Sphere(Hl_Viewport* self, float* out, std::int32_t x,
                                std::int32_t y) {
    const float span_w = static_cast<float>(self->Width_0) * self->Scale_8;
    const float span_h = static_cast<float>(self->Height_4) * self->Scale_8;
    const std::int32_t half_w = self->Width_0 / 2;
    const std::int32_t half_h = self->Height_4 / 2;
    const float dx = static_cast<float>(static_cast<std::int32_t>(
        static_cast<std::uint32_t>(half_w) - static_cast<std::uint32_t>(x)));
    const float dy = static_cast<float>(static_cast<std::int32_t>(
        static_cast<std::uint32_t>(y) - static_cast<std::uint32_t>(half_h)));

    float fx = (2.0f / span_w) * dx;
    float fy = (2.0f / span_h) * dy;
    if (self->Flip_134 != 0) {
        fx = (-2.0f / span_w) * dx;
        fy = (-2.0f / span_h) * dy;
    }

    const float r2 = fy * fy + fx * fx;
    float z = 0.0f;
    // Not (r2 > 1.0): an unordered compare also takes this branch.
    if (!(r2 > 1.0f)) {
        z = std::sqrt(1.0f - r2);
    } else {
        const float inv = 1.0f / std::sqrt(r2);
        fx = fx * inv;
        fy = fy * inv;
    }
    out[0] = fx;
    out[1] = fy;
    out[2] = z;
    return out;
}
REIMPL_REPLACE(0x1401aaed0, Map_Point_To_Unit_Sphere);

}  // namespace
namespace leaf { float* Map_Point_To_Unit_Sphere_LJ_Entry(void* self, float* out, std::int32_t x, std::int32_t y) { return Map_Point_To_Unit_Sphere(static_cast<Hl_Viewport*>(self), out, x, y); } }  // 0x1401aaed0

namespace engine::graphics {void Set_Link_Emitter_Poses(void* state,float progress,float scale,float length){::Set_Entity_Poses_Kind5(state,progress,scale,length);}}
