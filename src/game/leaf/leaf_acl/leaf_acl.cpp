#include "game/foundation/noise_permutation.hpp"
#include "game/leaf/leaf_kg/leaf_api_kg.hpp"
#include "game/camera/effect_parameters.hpp"
#include "game/leaf/leaf_ke/image_pixels.hpp"
#include "game/render/plane_dispatch.hpp"
#include "game/lua/script/blocking_status.hpp"
#include "game/render/renderable.hpp"
#include "game/render/color_conversion.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/render/render_task.hpp"
#include "game/foundation/memory.hpp"
#include "game/render/transform_state.hpp"
#include "game/threading/thread_identity.hpp"
// Closure group leaf_acl. Layouts and float evaluation order follow the original
// instructions; names other than RTTI class names describe the recovered behavior.
#include "core/hook.hpp"
#include "game/leaf/leaf_acl/leaf_api_acl.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_ck/leaf_api_ck.hpp"
#include "game/leaf/leaf_ll/leaf_api_ll.hpp"
#include "game/leaf/leaf_rc/leaf_api_rc.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <xmmintrin.h>

#pragma float_control(precise, on, push)
namespace {
#define ACL_OFFSET(type, field, offset) static_assert(offsetof(type, field) == offset)
struct Vector3_ACL { float X, Y, Z; };
ACL_OFFSET(Vector3_ACL, X, 0); ACL_OFFSET(Vector3_ACL, Y, 4); ACL_OFFSET(Vector3_ACL, Z, 8);
static_assert(sizeof(Vector3_ACL) == 12);
struct Matrix_ACL { float Values[12]; };
ACL_OFFSET(Matrix_ACL, Values, 0); static_assert(sizeof(Matrix_ACL) == 0x30);
struct Pointer_Vector_ACL { void** First; void** Last; void** End; };
ACL_OFFSET(Pointer_Vector_ACL, First, 0); ACL_OFFSET(Pointer_Vector_ACL, Last, 8); ACL_OFFSET(Pointer_Vector_ACL, End, 0x10);
struct Cable_Point_ACL {
    Vector3_ACL Position, Previous, Acceleration;
    std::uint8_t Fixed;
};
ACL_OFFSET(Cable_Point_ACL, Position, 0); ACL_OFFSET(Cable_Point_ACL, Previous, 0xc);
ACL_OFFSET(Cable_Point_ACL, Acceleration, 0x18); ACL_OFFSET(Cable_Point_ACL, Fixed, 0x24);
// Material subobject: 1407b3740, also used by alRenderablePlane. Colors are
// four floats; the three affine rows are written at +f0..+11f.
struct Cable_Material_ACL {
    std::uint8_t Pad_000[0xe4];
    float Scroll_U, Scroll_V;
    std::uint8_t Pad_0ec[4];
    Matrix_ACL UV;
    float Start_Color[4], End_Color[4];
    std::uint32_t Packed_Color;
    float Fade_Duration;
    std::uint8_t Fade_Complete;
    std::uint8_t Pad_149[7];
};
ACL_OFFSET(Cable_Material_ACL, Scroll_U, 0xe4); ACL_OFFSET(Cable_Material_ACL, Scroll_V, 0xe8);
ACL_OFFSET(Cable_Material_ACL, UV, 0xf0); ACL_OFFSET(Cable_Material_ACL, Start_Color, 0x120);
ACL_OFFSET(Cable_Material_ACL, End_Color, 0x130); ACL_OFFSET(Cable_Material_ACL, Packed_Color, 0x140);
ACL_OFFSET(Cable_Material_ACL, Fade_Duration, 0x144); ACL_OFFSET(Cable_Material_ACL, Fade_Complete, 0x148);
static_assert(sizeof(Cable_Material_ACL) == 0x150);
// al3DCable, RTTI vtable 1408fce48. Point/constraint/body vectors are
// evidenced by 1407b1800, 1407b2200 and the body insertion routines.
struct Cable_ACL {
    std::uint8_t Pad_000[0xc8];
    Vector3_ACL Acceleration;
    float Step;
    Pointer_Vector_ACL Points, Constraints, Bodies;
    Cable_Material_ACL Material;
    std::uint8_t Pad_270[0x18];
    std::uint8_t Remove_After_Fade;
    std::uint8_t Pad_289[3];
    float Elapsed;
};
ACL_OFFSET(Cable_ACL, Acceleration, 0xc8); ACL_OFFSET(Cable_ACL, Step, 0xd4);
ACL_OFFSET(Cable_ACL, Points, 0xd8); ACL_OFFSET(Cable_ACL, Constraints, 0xf0);
ACL_OFFSET(Cable_ACL, Bodies, 0x108); ACL_OFFSET(Cable_ACL, Material, 0x120);
ACL_OFFSET(Cable_ACL, Remove_After_Fade, 0x288); ACL_OFFSET(Cable_ACL, Elapsed, 0x28c);
// BoxCollisionBodyClass / PlaneCollisionBodyClass, vtables 1408fcd98 / df0.
struct Collision_Body_ACL {
    void** Vtable;
    std::uint32_t References;
    std::uint8_t Pad_00c[4];
    Matrix_ACL Transform, Inverse;
    std::uint32_t Kind;
    std::uint8_t Pad_074[4];
    float Plane[4];
};
ACL_OFFSET(Collision_Body_ACL, Vtable, 0); ACL_OFFSET(Collision_Body_ACL, References, 8);
ACL_OFFSET(Collision_Body_ACL, Transform, 0x10); ACL_OFFSET(Collision_Body_ACL, Inverse, 0x40);
ACL_OFFSET(Collision_Body_ACL, Kind, 0x70); ACL_OFFSET(Collision_Body_ACL, Plane, 0x78);
static_assert(sizeof(Collision_Body_ACL) == 0x88);
struct Distance_Constraint_ACL {
    void** Vtable;
    Cable_Point_ACL* First;
    Cable_Point_ACL* Second;
    float Distance;
};
ACL_OFFSET(Distance_Constraint_ACL, Vtable, 0); ACL_OFFSET(Distance_Constraint_ACL, First, 8);
ACL_OFFSET(Distance_Constraint_ACL, Second, 0x10); ACL_OFFSET(Distance_Constraint_ACL, Distance, 0x18);
// LightningEffectClass (1408ff0c0), stores at 1407dcc92 and 1407dcc99.
struct Lightning_ACL {
    std::uint8_t Pad_000[0x167];
    std::uint8_t Attached;
    std::uint8_t Pad_168[0x38];
    std::uint64_t Accumulator;
};
ACL_OFFSET(Lightning_ACL, Attached, 0x167); ACL_OFFSET(Lightning_ACL, Accumulator, 0x1a0);
// alRenderablePlane, vtable 1408ffb80: the task retains &Render_Data.
struct Renderable_Plane_ACL {
    std::uint8_t Pad_000[0x30]; std::uint8_t Flags;
    std::uint8_t Pad_031[0x67]; std::uint8_t Render_Data[0x18];
};
ACL_OFFSET(Renderable_Plane_ACL, Flags, 0x30); ACL_OFFSET(Renderable_Plane_ACL, Render_Data, 0x98);
struct Render_State_ACL { std::uint8_t Pad_000[0x14]; std::uint32_t Flags; };
ACL_OFFSET(Render_State_ACL, Flags, 0x14);
struct Root_Result_ACL { float Root; std::int32_t Status, Iterations; };
ACL_OFFSET(Root_Result_ACL, Root, 0); ACL_OFFSET(Root_Result_ACL, Status, 4); ACL_OFFSET(Root_Result_ACL, Iterations, 8);
// CameraAnimeSpiralEffectClass, vtable 1408fefa0; parameter vector at +10.
struct Camera_Spiral_ACL {
    std::uint8_t Pad_000[0x10];
    std::uint8_t Parameters[0x18];
    Vector3_ACL Offset;
    std::uint32_t Output_W;
    std::int32_t Fade_In, Fade_Out, Amplitude_X, Amplitude_Y, Amplitude_Z, Frequency, Phase;
};
ACL_OFFSET(Camera_Spiral_ACL, Parameters, 0x10); ACL_OFFSET(Camera_Spiral_ACL, Offset, 0x28);
ACL_OFFSET(Camera_Spiral_ACL, Output_W, 0x34); ACL_OFFSET(Camera_Spiral_ACL, Fade_In, 0x38);
ACL_OFFSET(Camera_Spiral_ACL, Fade_Out, 0x3c); ACL_OFFSET(Camera_Spiral_ACL, Amplitude_X, 0x40);
ACL_OFFSET(Camera_Spiral_ACL, Amplitude_Y, 0x44); ACL_OFFSET(Camera_Spiral_ACL, Amplitude_Z, 0x48);
ACL_OFFSET(Camera_Spiral_ACL, Frequency, 0x4c); ACL_OFFSET(Camera_Spiral_ACL, Phase, 0x50);
struct Camera_Parameter_ACL { std::uint8_t Pad_000[0x20]; float Value; };
ACL_OFFSET(Camera_Parameter_ACL, Value, 0x20);
#undef ACL_OFFSET

bool Physics_Write_Allowed_ACL() {
    // RIP targets checked against the image; 1407fd358 imports GetCurrentThreadId.
    const auto thread = (*reimpl::at<std::uint32_t (*)()>(reimpl::Import::KERNEL32_GetCurrentThreadId))();
    return thread != *engine::threading::Main_Id_Field<std::uint32_t>() ||
           *engine::graphics::Render_Pass_Active_Field<std::uint8_t>() == 0;
}
std::int32_t Pointer_Count_ACL(const Pointer_Vector_ACL& vector) {
    return static_cast<std::int32_t>((reinterpret_cast<std::intptr_t>(vector.Last) -
                                     reinterpret_cast<std::intptr_t>(vector.First)) >> 3);
}
template<class Fn> Fn Slot_ACL(void* object, std::size_t slot) {
    return reinterpret_cast<Fn>((*static_cast<void***>(object))[slot]);
}
// CollisionBodyClass slots 0/1 are Add_Ref/Release, NOT destructors:
// both concrete vtables use 1401f92b0/1401f92c0, which read only rcx.
void Add_Ref_ACL(void* object) { Slot_ACL<std::uint32_t (*)(void*)>(object, 0)(object); }
void Release_ACL(void* object) { Slot_ACL<std::uint32_t (*)(void*)>(object, 1)(object); }
void Append_Body_ACL(Cable_ACL* cable, void* body, void** reference) {
    void** last = cable->Bodies.Last;
    if (last == cable->Bodies.End) {
        leaf::Insert_Reference_SV(&cable->Bodies, last, reference);
    } else {
        *last = body;
        if (body) Add_Ref_ACL(body);
        ++cable->Bodies.Last;
    }
    if (body) Release_ACL(body);
}
void Assign_Acceleration_ACL(Cable_ACL* cable) {
    auto** points = cable->Points.First;
    const std::int64_t count = Pointer_Count_ACL(cable->Points);
    for (std::int64_t i = 0; i < count; ++i) {
        auto* point = static_cast<Cable_Point_ACL*>(points[i]);
        point->Acceleration.X = cable->Acceleration.X;
        point->Acceleration.Y = cable->Acceleration.Y;
        point->Acceleration.Z = cable->Acceleration.Z;
    }
}
std::int32_t Truncate_ACL(float value) { return _mm_cvtt_ss2si(_mm_set_ss(value)); }
float Scroll_Fraction_ACL(float rate, float elapsed) {
    // ucomiss/je treats NaN as equal. Preserve the cvttss2si INT_MIN path:
    // it subtracts the original product from itself, not floor(product).
    if (rate == 0.0f || std::isnan(rate)) return 0.0f;
    float product = rate * elapsed;
    const std::int32_t integer = Truncate_ACL(product);
    float floor_value = product;
    if (integer != INT32_MIN && static_cast<float>(integer) != product) {
        floor_value = static_cast<float>(integer - (std::signbit(product) ? 1 : 0));
    }
    return product - floor_value;
}
std::uint32_t Pack_Color_ACL(const float* color) {
    std::uint8_t r, g, b, a;
    engine::graphics::Float_Color_To_Bytes(color, &r, &g, &b, &a);
    return (((static_cast<std::uint32_t>(a) << 8 | r) << 8 | g) << 8) | b;
}

} // namespace

namespace leaf {

// BlockingStatus now returns its engine-owned descriptor.
void* BlockingStatus_Get_Type_ACL(void*) { return const_cast<void*>(engine::lua::Blocking_Status_Type()); }
REIMPL_REPLACE(0x1407d8f90, leaf::BlockingStatus_Get_Type_ACL);
void* Root_Solver_Construct_ACL(void* self) { return self; }
REIMPL_REPLACE(0x1407d6720, leaf::Root_Solver_Construct_ACL);
const char* al3DCable_Get_Name_ACL(void*) { return reimpl::at<const char>(0x1408fcf00); }
REIMPL_REPLACE(0x1407b31b0, leaf::al3DCable_Get_Name_ACL);
void* alRenderablePlane_Get_Type_ACL(void*) { return const_cast<engine::graphics::Renderable_Type*>(engine::graphics::Plane_Type()); }
REIMPL_REPLACE(0x1407dffd0, leaf::alRenderablePlane_Get_Type_ACL);

std::uintptr_t LightningEffect_Attach_ACL(void* self, void* owner) {
    auto* lightning = static_cast<Lightning_ACL*>(self);
    lightning->Attached = 1;
    lightning->Accumulator = 0;
    // Signature from call site 1407dccb2: rcx=owner, rdx=self, r8d=1,
    // r9=owner. Tail result in rax is forwarded under rules 5 and 9.
    return Slot_ACL<std::uintptr_t (*)(void*, void*, std::uint32_t, void*)>(owner, 27)(owner, self, 1, owner);
}
REIMPL_REPLACE(0x1407dcc90, leaf::LightningEffect_Attach_ACL);

std::uintptr_t al3DCable_Notify_Owner_ACL(void* self) {
    void* owner = engine::graphics::Find_Renderable_Scene_As<>(self);
    if (!owner) return 0;
    // Signature from call site 1407b17e4: rcx=owner, rdx=self, r8d=0;
    // r9 holds only the vtable (scratch), so pass 0 under rules 6 and 9.
    return Slot_ACL<std::uintptr_t (*)(void*, void*, std::uint32_t, std::uintptr_t)>(owner, 27)(owner, self, 0, 0);
}
REIMPL_REPLACE(0x1407b17c0, leaf::al3DCable_Notify_Owner_ACL);

void* Create_Collision_Body_ACL(std::int32_t kind) {
    if (kind != 1 && kind != 2) return nullptr;
    auto* body = static_cast<Collision_Body_ACL*>(reimpl::call<void*>(0x140769c58, std::uint64_t{kind == 1 ? 0xf0u : 0x88u}));
    if (!body) return nullptr;
    // RTTI checked: BoxCollisionBodyClass / PlaneCollisionBodyClass.
    reimpl::use_original_vtable(body, kind == 1 ? 0x1408fcd98 : 0x1408fcdf0);
    body->References = 0;
    body->Kind = static_cast<std::uint32_t>(kind);
    return body;
}
REIMPL_REPLACE(0x1407b2180, leaf::Create_Collision_Body_ACL);

void al3DCable_Set_Point_ACL(void* self, std::int32_t index, const float* position) {
    if (!Physics_Write_Allowed_ACL()) return;
    auto* cable = static_cast<Cable_ACL*>(self);
    // Original uses jg, accepting index == count (including the empty case).
    if (index > Pointer_Count_ACL(cable->Points) || index < 0) return;
    auto* point = static_cast<Cable_Point_ACL*>(cable->Points.First[index]);
    point->Position.X = position[0]; point->Position.Y = position[1]; point->Position.Z = position[2];
    // Rule 15: eax contains only the last copied component.
}
REIMPL_REPLACE(0x1407b04c0, leaf::al3DCable_Set_Point_ACL);

void alRenderablePlane_Queue_Render_ACL(void* self, void* state) {
    auto* plane = static_cast<Renderable_Plane_ACL*>(self);
    if (engine::graphics::Refresh_Renderable_Parent_Flag(self)) return;
    if (plane->Flags & 0x0d) return;
    if (!(static_cast<Render_State_ACL*>(state)->Flags & 8)) return;
    void* task = foundation::Allocate(0x68);
    if (task) {
        engine::graphics::Construct_Simple_Render_Task(task, state, self, nullptr, &plane->Render_Data);
    }
    Add_Indexed_Membership_BV(state, task, 7);
    // Rule 15: early exits and final membership result are residual returns.
}
REIMPL_REPLACE(0x1407de3f0, leaf::alRenderablePlane_Queue_Render_ACL);

void al3DCable_Clear_Collision_Bodies_ACL(void* self) {
    if (!Physics_Write_Allowed_ACL()) return;
    auto* cable = static_cast<Cable_ACL*>(self);
    const std::int64_t count = Pointer_Count_ACL(cable->Bodies);
    for (std::int64_t i = 0; i < count; ++i) {
        void** slot = cable->Bodies.First + i;
        if (*slot) { Release_ACL(*slot); *slot = nullptr; }
    }
    void** last = cable->Bodies.Last;
    void** first = cable->Bodies.First;
    if (last - first != 0) {
        for (void** slot = first; slot != last; ++slot) if (*slot) Release_ACL(*slot);
        cable->Bodies.Last = first;
    }
    // Rule 15. Slot 1 at 1407b1537/157b: CollisionBodyClass::Release.
}
REIMPL_REPLACE(0x1407b14c0, leaf::al3DCable_Clear_Collision_Bodies_ACL);

void* al3DCable_Add_Box_ACL(void* self, const void* bounds, const void* transform) {
    if (!Physics_Write_Allowed_ACL()) return nullptr;
    void* body = reimpl::call<void*>(0x140769c58, std::uint64_t{0xf0});
    if (body) {
        body = reimpl::original<void* (*)(void*, const void*, const void*)>(0x1407ae590)(body, bounds, transform);
        if (body) Add_Ref_ACL(body); // BoxCollisionBodyClass slot 0, 1407b1451.
    }
    void* reference = body;
    Append_Body_ACL(static_cast<Cable_ACL*>(self), body, &reference);
    return body;
}
REIMPL_REPLACE(0x1407b13e0, leaf::al3DCable_Add_Box_ACL);

void al3DCable_Replace_Box_ACL(void* self, std::uint32_t index, const void* bounds, const void* transform) {
    if (!Physics_Write_Allowed_ACL()) return;
    auto* cable = static_cast<Cable_ACL*>(self);
    if (index >= static_cast<std::uint32_t>(Pointer_Count_ACL(cable->Bodies))) return;
    void* body = reimpl::call<void*>(0x140769c58, std::uint64_t{0xf0});
    if (body) body = reimpl::original<void* (*)(void*, const void*, const void*)>(0x1407ae590)(body, bounds, transform);
    void** slot = cable->Bodies.First + index;
    if (*slot == body) return;
    if (*slot) Release_ACL(*slot); // CollisionBodyClass slot 1, 1407b175c.
    *slot = body;
    if (body) Add_Ref_ACL(body); // CollisionBodyClass slot 0, 1407b176d.
    // Rule 15: residual call/compare rax only.
}
REIMPL_REPLACE(0x1407b16d0, leaf::al3DCable_Replace_Box_ACL);

void BoxCollisionBody_Set_Transform_ACL(void* self, const float* transform) {
    auto* body = static_cast<Collision_Body_ACL*>(self);
    Matrix_ACL saved;
    // Keep sequential loads/stores, and retain all twelve values before the
    // inverse copy (source may alias the body's own transforms).
    for (std::size_t i = 0; i < 12; ++i) {
        saved.Values[i] = transform[i]; body->Transform.Values[i] = saved.Values[i];
    }
    body->Inverse = saved;
    Matrix_ACL inverse;
    Invert_Affine_Matrix_RC(&body->Inverse, &inverse);
    body->Inverse = inverse;
    // Rule 15: the inverse helper is void and its rax is residual.
}
REIMPL_REPLACE(0x1407b31c0, leaf::BoxCollisionBody_Set_Transform_ACL);

void* al3DCable_Add_Plane_ACL(void* self, const float* plane) {
    if (!Physics_Write_Allowed_ACL()) return nullptr;
    auto* body = static_cast<Collision_Body_ACL*>(reimpl::call<void*>(0x140769c58, std::uint64_t{0x88}));
    if (body) {
        body->Kind = 0; body->References = 0;
        reimpl::use_original_vtable(body, 0x1408fcdf0);
        for (std::size_t i = 0; i < 4; ++i) body->Plane[i] = plane[i];
        body->Kind = 2;
        Add_Ref_ACL(body); // PlaneCollisionBodyClass slot 0, 1407b136c.
    }
    void* reference = body;
    Append_Body_ACL(static_cast<Cable_ACL*>(self), body, &reference);
    return body;
}
REIMPL_REPLACE(0x1407b12e0, leaf::al3DCable_Add_Plane_ACL);

void al3DCable_Set_Acceleration_ACL(void* self) {
    if (Physics_Write_Allowed_ACL()) Assign_Acceleration_ACL(static_cast<Cable_ACL*>(self));
    // Rule 15: only copy/loop temporaries remain in rax.
}
REIMPL_REPLACE(0x1407b27a0, leaf::al3DCable_Set_Acceleration_ACL);

void DistanceConstraint_Solve_ACL(void* self) {
    auto* constraint = static_cast<Distance_Constraint_ACL*>(self);
    Cable_Point_ACL* first = constraint->First;
    if (!first) return;
    Cable_Point_ACL* second = constraint->Second;
    if (!second) return;
    const float x = first->Position.X, y = first->Position.Y, z = first->Position.Z;
    const float dx = x - second->Position.X, dy = y - second->Position.Y, dz = z - second->Position.Z;
    const float length = std::sqrt((dy * dy + dx * dx) + dz * dz);
    const float correction = (length - constraint->Distance) / length;
    const float half_x = dx * 0.5f; // .rdata 1408007c0.
    if (!first->Fixed) {
        first->Position.X = x - correction * half_x;
        first->Position.Y = y - (dy * 0.5f) * correction;
        first->Position.Z = z - (dz * 0.5f) * correction;
        second = constraint->Second;
    }
    if (!second->Fixed) {
        second->Position.Y = (dy * 0.5f) * correction + second->Position.Y;
        second->Position.Z = (dz * 0.5f) * correction + second->Position.Z;
        second->Position.X = half_x * correction + second->Position.X;
    }
    // Rule 15. The original deliberately does not guard zero length.
}
REIMPL_REPLACE(0x1407b3080, leaf::DistanceConstraint_Solve_ACL);

void al3DCable_Remove_Collision_Body_ACL(void* self, std::int32_t index) {
    if (!Physics_Write_Allowed_ACL() || index < 0) return;
    auto* cable = static_cast<Cable_ACL*>(self);
    if (index >= Pointer_Count_ACL(cable->Bodies)) return;
    void** first = cable->Bodies.First;
    void** removed = first + index;
    if (*removed) {
        Release_ACL(*removed); *removed = nullptr;
        first = cable->Bodies.First;
    }
    void** next = first + index + 1;
    void** last = cable->Bodies.Last;
    if (next != last) {
        do {
            void* previous = next[-1]; void* value = *next;
            if (previous != value) {
                if (previous) { Release_ACL(previous); value = *next; }
                next[-1] = value;
                if (value) Add_Ref_ACL(value);
            }
            ++next;
        } while (next != last);
        last = cable->Bodies.Last;
    }
    if (last[-1]) { Release_ACL(last[-1]); last = cable->Bodies.Last; }
    cable->Bodies.Last = last - 1;
    // Rule 15; CollisionBodyClass slots 1/0, 1407b1622/1667/1679/16a4.
}
REIMPL_REPLACE(0x1407b15b0, leaf::al3DCable_Remove_Collision_Body_ACL);

void* Root_Solver_Regula_Falsi_ACL(void*, void* result, void* function, float low, float high, float tolerance, std::int32_t iterations) {
    auto* out = static_cast<Root_Result_ACL*>(result);
    out->Root = 0.0f; out->Iterations = -1; out->Status = 1;
    // Signature from call site 1407d6ab6 (rule 6): xmm0=low,
    // rdx=out remains defined after its stores, xmm3=low remains the fourth
    // parameter. r8/rbp is the callback target, not an argument. rcx is
    // unused on entry, not an input of this routine; argument 0 is xmm0.
    float low_value = reinterpret_cast<float (*)(float, Root_Result_ACL*, std::uintptr_t, float)>(function)(low, out, 0, low);
    // Signature from call site 1407d6abf: only xmm0=high is defined after
    // the previous callback; the other volatile registers are don't-care.
    float high_value = reinterpret_cast<float (*)(float)>(function)(high);
    const float span = static_cast<float>(foundation::Absolute(static_cast<double>(high - low)));
    for (std::uint32_t counter = 1; static_cast<std::int32_t>(counter) <= iterations; ++counter) {
        const auto iteration = static_cast<std::int32_t>(counter);
        if (span == 0.0f || high_value == low_value) {
            out->Iterations = iteration; out->Status = 2; return out;
        }
        const float direction = (high - low) / span;
        float step = direction * span;
        step = step * low_value;
        step = step / (high_value - low_value);
        const float candidate = low - step;
        // Signature from call site 1407d6b49: xmm0=candidate, xmm1=step
        // (the quotient consumed by subss xmm10,xmm1); return is xmm0 float.
        const float candidate_value = reinterpret_cast<float (*)(float, float)>(function)(candidate, step);
        const double absolute_direction = foundation::Absolute(static_cast<double>(direction));
        if (static_cast<double>(tolerance) > absolute_direction) {
            out->Root = candidate; out->Iterations = iteration; out->Status = 0; return out;
        }
        // comisd/jbe sends unordered to the next test/failure, never to
        // the negative-product branch. Damping is .rdata 140858804.
        if (0.0 > static_cast<double>(candidate_value * low_value)) {
            high = candidate; low_value = low_value * 0.9f; high_value = candidate_value;
        } else if (0.0 > static_cast<double>(candidate_value * high_value)) {
            low = candidate; high_value = high_value * 0.9f; low_value = candidate_value;
        } else {
            out->Iterations = iteration; out->Status = 4; return out;
        }
    }
    out->Iterations = iterations; out->Status = 3;
    return out;
}
REIMPL_REPLACE(0x1407d6a40, leaf::Root_Solver_Regula_Falsi_ACL);

void Cable_Material_Update_ACL(void* self, float elapsed) {
    if (!Physics_Write_Allowed_ACL()) return;
    auto* material = static_cast<Cable_Material_ACL*>(self);
    const float duration = material->Fade_Duration;
    if (!(duration > 0.0f)) {
        material->Packed_Color = Pack_Color_ACL(material->Start_Color);
    } else if (!material->Fade_Complete) {
        if (elapsed > duration) {
            // Conversion precedes setting the completion flag in the image.
            std::uint8_t r, g, b, a;
            engine::graphics::Float_Color_To_Bytes(material->End_Color, &r, &g, &b, &a);
            material->Fade_Complete = 1;
            material->Packed_Color = (((static_cast<std::uint32_t>(a) << 8 | r) << 8 | g) << 8) | b;
        } else {
            const float fraction = elapsed / duration;
            float end[4], start[4], blended[4];
            auto* scaled_end = static_cast<float*>(Scale_And_Clamp_Color_BV(material->End_Color, end, fraction));
            auto* scaled_start = static_cast<float*>(Scale_And_Clamp_Color_BV(material->Start_Color, start, 1.0f - fraction));
            Add_Saturated_Color_CK(scaled_start, blended, scaled_end);


            material->Packed_Color = Pack_Color_ACL(blended);

        }
    }
    const float v = Scroll_Fraction_ACL(material->Scroll_V, elapsed);
    const float u = Scroll_Fraction_ACL(material->Scroll_U, elapsed);
    auto& m = material->UV.Values;
    m[0] = 1.0f; m[1] = 0.0f; // qword at +f0
    m[5] = 1.0f; m[6] = 0.0f; // qword at +104
    m[2] = 0.0f; m[3] = 0.0f;
    m[4] = 0.0f;
    m[7] = 0.0f; m[8] = 0.0f;
    m[9] = 0.0f;
    m[10] = 1.0f; m[11] = 0.0f;
    // Keep the multiplies by zero: infinite/NaN scroll values still propagate.
    float row1_u = u * m[4];
    float row1_v = v * m[5];
    float row2_v = v * m[9];
    m[3] = u;
    float row2_u = u * m[8];
    row1_u = row1_u + row1_v;
    row2_u = row2_u + row2_v;
    row1_u = row1_u + m[7];
    row2_u = row2_u + m[11];
    m[7] = row1_u; m[11] = row2_u;
    // Rule 15: return rax contains only conversion/copy temporaries.
}
REIMPL_REPLACE(0x1407b3740, leaf::Cable_Material_Update_ACL);

void al3DCable_Integrate_ACL(void* self) {
    if (!Physics_Write_Allowed_ACL()) return;
    auto* cable = static_cast<Cable_ACL*>(self);
    auto** points = cable->Points.First;
    const std::int64_t count = Pointer_Count_ACL(cable->Points);
    const std::int64_t bulk = count >= 4 ? (count / 4) * 4 : 0;
    // .rdata 1408007c8 = 0.9900000095367432f. Preserve the source
    // instruction's operand order, including the different unrolled lanes.
    for (std::int64_t i = 0; i < count; ++i) {
        auto* point = static_cast<Cable_Point_ACL*>(points[i]);
        if (point->Fixed) continue;
        const float dt = cable->Step;
        const float x = point->Position.X, y = point->Position.Y, z = point->Position.Z;
        float ax = dt * point->Acceleration.X;
        float vx = x - point->Previous.X;
        const float ay = (point->Acceleration.Y * dt) * dt;
        const float az = (point->Acceleration.Z * dt) * dt;
        ax = ax * dt; vx = vx * 0.99f;
        float sum_x = i < bulk ? vx + ax : ax + vx;
        point->Position.X = sum_x + x;
        const float vy = (y - point->Previous.Y) * 0.99f;
        const bool reverse_y = i < bulk && (i % 4 == 1 || i % 4 == 3);
        const float sum_y = reverse_y ? ay + vy : vy + ay;
        point->Position.Y = sum_y + y;
        const float vz = (z - point->Previous.Z) * 0.99f;
        const bool reverse_z = i < bulk && i % 4 != 0;
        const float sum_z = reverse_z ? az + vz : vz + az;
        point->Position.Z = sum_z + z;
        point->Previous.X = x; point->Previous.Y = y; point->Previous.Z = z;
    }
    // Rule 15: only loop/copy temporaries in rax.
}
REIMPL_REPLACE(0x1407b2200, leaf::al3DCable_Integrate_ACL);

void al3DCable_Update_ACL(void* self, float delta) {
    if (!Physics_Write_Allowed_ACL() || !(delta > 0.0f)) return;
    auto* cable = static_cast<Cable_ACL*>(self);
    cable->Step = delta;
    const float elapsed = delta + cable->Elapsed;
    cable->Elapsed = elapsed;
    Cable_Material_Update_ACL(&cable->Material, elapsed);
    if (cable->Remove_After_Fade && cable->Material.Fade_Complete) {
        void* owner = engine::graphics::Find_Renderable_Scene_As<>(self);
        // Signature from call site 1407b188f: rcx=owner, rdx=self,
        // r8d=0; r9 is vtable scratch, zero under rule 9. Rule 15:
        // this method otherwise returns only residual loop/call values.
        Slot_ACL<void (*)(void*, void*, std::uint32_t, std::uintptr_t)>(owner, 27)(owner, self, 0, 0);
        return;
    }
    // The original inlines acceleration assignment with its own guard.
    if (Physics_Write_Allowed_ACL()) Assign_Acceleration_ACL(cable);
    al3DCable_Integrate_ACL(cable);
    if (!Physics_Write_Allowed_ACL()) return;
    const std::int64_t points = Pointer_Count_ACL(cable->Points);
    if (points <= 0) return;
    const std::int64_t constraints = Pointer_Count_ACL(cable->Constraints);
    const std::int64_t bodies = Pointer_Count_ACL(cable->Bodies);
    for (std::int32_t pass = 0; pass < 4; ++pass) {
        for (std::int64_t i = 0; i < constraints; ++i) {
            void* constraint = cable->Constraints.First[i];
            // DistanceConstraintClass slot 0 = Solve (1407b3080).
            // Signature from call site 1407b1a4e: only rcx is defined.
            Slot_ACL<void (*)(void*)>(constraint, 0)(constraint);
        }
        for (std::int64_t i = 0; i < bodies; ++i) {
            for (std::int64_t j = 0; j < points; ++j) {
                auto* point = static_cast<Cable_Point_ACL*>(cable->Points.First[j]);
                if (point->Fixed) continue;
                void* body = cable->Bodies.First[i];
                // CollisionBodyClass slot 7, Box=1407af040 / Plane=1407afbc0.
                // Signature from call site 1407b1a8f: rcx=body, rdx=point.
                Slot_ACL<void (*)(void*, Cable_Point_ACL*)>(body, 7)(body, point);
            }
        }
    }
}
REIMPL_REPLACE(0x1407b1800, leaf::al3DCable_Update_ACL);

} // namespace leaf

namespace {
// Exact 512-byte permutation image, duplicated 256-entry permutation.


float Noise_Fade_ACL(float fraction) {
    // comiss 0,fraction; jb: unordered enters arithmetic, so NaN is
    // not clamped. Likewise fraction,1; jb enters arithmetic for NaN.
    if (fraction <= 0.0f) return 0.0f;
    if (fraction >= 1.0f) return 1.0f;
    const float t = (fraction - 0.0f) / 1.0f;
    const float square = t * t;
    const float linear = t * 2.0f; // 1408007d4
    return (3.0f - linear) * square; // 1408007d8
}
float Noise_Gradient_ACL(std::uint8_t hash, float x, float y, float z) {
    const std::uint32_t h = hash & 15;
    float first = h < 8 ? x : y;
    const float second = h < 4 ? y : ((h == 12 || h == 14) ? x : z);
    // Original flips the sign bit using .rdata 140800860, including NaNs.
    if (h & 1) first = _mm_cvtss_f32(_mm_xor_ps(_mm_set_ss(first), _mm_set_ss(-0.0f)));
    return (h & 2) ? first - second : first + second;
}
float Camera_Parameter_Value_ACL(Camera_Spiral_ACL* self, std::int32_t index) {
    auto* parameter = static_cast<Camera_Parameter_ACL*>(engine::camera::Parameter_At(&self->Parameters, index));
    return parameter->Value;
}
void Normalize_Column_ACL(float& x, float& y, float& z) {
    const float length = std::sqrt((x * x + y * y) + z * z);
    if (length > 0.0f) {
        const float reciprocal = 1.0f / length;
        x = x * reciprocal; y = y * reciprocal; z = z * reciprocal;
    }
}
std::int32_t Add_Int_ACL(std::int32_t a, std::int32_t b) {
    return static_cast<std::int32_t>(static_cast<std::uint32_t>(a) + static_cast<std::uint32_t>(b));
}
std::int32_t Sub_Int_ACL(std::int32_t a, std::int32_t b) {
    return static_cast<std::int32_t>(static_cast<std::uint32_t>(a) - static_cast<std::uint32_t>(b));
}
} // namespace

namespace leaf {
float Gradient_Noise_ACL(const float* position) {
    const float floor_x = std::floor(position[0]);
    const float floor_y = std::floor(position[1]);
    const float floor_z = std::floor(position[2]);
    const float x = position[0] - floor_x;
    const float y = position[1] - floor_y;
    const float z = position[2] - floor_z;
    const std::uint32_t ix = static_cast<std::uint8_t>(Truncate_ACL(floor_x));
    const std::uint32_t iy = static_cast<std::uint8_t>(Truncate_ACL(floor_y));
    const std::uint32_t iz = static_cast<std::uint8_t>(Truncate_ACL(floor_z));
    const float fade_x = Noise_Fade_ACL(x), fade_y = Noise_Fade_ACL(y), fade_z = Noise_Fade_ACL(z);
    const auto* permutation = foundation::Noise_Permutation;
    const std::uint32_t a = permutation[ix] + iy;
    const std::uint32_t aa = permutation[a] + iz;
    const std::uint32_t ab = permutation[a + 1] + iz;
    const std::uint32_t b = permutation[ix + 1] + iy;
    const std::uint32_t ba = permutation[b] + iz;
    const std::uint32_t bb = permutation[b + 1] + iz;
    // Evaluation order in the image starts at the z+1, y+1 corners.
    const float upper_11 = Noise_Gradient_ACL(permutation[bb + 1], x - 1.0f, y - 1.0f, z - 1.0f);
    const float upper_01 = Noise_Gradient_ACL(permutation[ab + 1], x, y - 1.0f, z - 1.0f);
    const float upper_10 = Noise_Gradient_ACL(permutation[ba + 1], x - 1.0f, y, z - 1.0f);
    const float upper_00 = Noise_Gradient_ACL(permutation[aa + 1], x, y, z - 1.0f);
    float upper_y1 = upper_11 - upper_01;
    float upper_y0 = upper_10 - upper_00;
    upper_y1 = upper_y1 * fade_x;
    upper_y0 = upper_y0 * fade_x;
    upper_y1 = upper_y1 + upper_01;
    upper_y0 = upper_y0 + upper_00;
    float upper = upper_y1 - upper_y0;
    const float lower_11 = Noise_Gradient_ACL(permutation[bb], x - 1.0f, y - 1.0f, z);
    const float lower_01 = Noise_Gradient_ACL(permutation[ab], x, y - 1.0f, z);
    const float lower_10 = Noise_Gradient_ACL(permutation[ba], x - 1.0f, y, z);
    const float lower_00 = Noise_Gradient_ACL(permutation[aa], x, y, z);
    float lower_y1 = lower_11 - lower_01;
    float lower_y0 = lower_10 - lower_00;
    lower_y1 = lower_y1 * fade_x;
    lower_y1 = lower_y1 + lower_01;
    upper = upper * fade_y;
    lower_y0 = lower_y0 * fade_x;
    upper = upper + upper_y0;
    lower_y0 = lower_y0 + lower_00;
    float lower = lower_y1 - lower_y0;
    lower = lower * fade_y;
    lower = lower + lower_y0;
    float result = upper - lower;
    result = result * fade_z;
    return result + lower;
}
REIMPL_REPLACE(0x1407d8590, leaf::Gradient_Noise_ACL);

void CameraAnimeSpiralEffect_Update_ACL(void* self, float time, const float* transform) {
    auto* effect = static_cast<Camera_Spiral_ACL*>(self);
    const float amplitude_x = Camera_Parameter_Value_ACL(effect, effect->Amplitude_X);
    const float amplitude_y = Camera_Parameter_Value_ACL(effect, effect->Amplitude_Y);
    const float amplitude_z = Camera_Parameter_Value_ACL(effect, effect->Amplitude_Z);
    const float fade_out = Camera_Parameter_Value_ACL(effect, effect->Fade_Out);
    const float fade_in = Camera_Parameter_Value_ACL(effect, effect->Fade_In);
    const float frequency = Camera_Parameter_Value_ACL(effect, effect->Frequency);
    auto* phase = static_cast<Camera_Parameter_ACL*>(engine::camera::Parameter_At(&effect->Parameters, effect->Phase));
    float px = frequency * transform[3];
    const float py = frequency * transform[7];
    float pz = frequency * transform[11];
    px = px + phase->Value;
    float position[3]{px, py, pz};
    const float envelope = ::leaf::Evaluate_Camera_Noise_Envelope_KG(time, fade_in, fade_out);
    float noise_x = Gradient_Noise_ACL(position);
    pz = pz + 100.0f; // 1408007f0
    noise_x = noise_x * amplitude_x;
    position[0] = px; position[1] = py; position[2] = pz;
    noise_x = noise_x * envelope;
    float noise_y = Gradient_Noise_ACL(position);
    pz = pz + 203.1415863037109375f; // 1408ff048, bits 434b243f
    noise_y = noise_y * amplitude_y;
    position[0] = px; position[1] = py; position[2] = pz;
    noise_y = noise_y * envelope;
    float noise_z = Gradient_Noise_ACL(position);
    float x0 = transform[0], x1 = transform[4], x2 = transform[8];
    float y0 = transform[1], y1 = transform[5], y2 = transform[9];
    float z0 = transform[2], z1 = transform[6], z2 = transform[10];
    noise_z = noise_z * amplitude_z;
    noise_z = noise_z * envelope;
    Normalize_Column_ACL(x0, x1, x2);
    Normalize_Column_ACL(y0, y1, y2);
    Normalize_Column_ACL(z0, z1, z2);
    effect->Output_W = 0;
    x0 = x0 * noise_x; x1 = x1 * noise_x; x2 = x2 * noise_x;
    z0 = z0 * noise_z; z1 = z1 * noise_z; z2 = z2 * noise_z;
    y0 = y0 * noise_y; y1 = y1 * noise_y; y2 = y2 * noise_y;
    x0 = x0 + y0; x1 = x1 + y1; x2 = x2 + y2;
    x0 = x0 + z0; x1 = x1 + z1; x2 = x2 + z2;
    effect->Offset.X = x0; effect->Offset.Y = x1; effect->Offset.Z = x2;
    // Rule 15: lookup rax is residual; the output is the stored vector.
}
REIMPL_REPLACE(0x1407d9480, leaf::CameraAnimeSpiralEffect_Update_ACL);

bool Rasterize_Ellipse_ACL(void* image, float center_x, float center_y, float radius_x, float radius_y, const float* color, std::uint8_t outline) {
    // maxss(1, radius) selects the radius for unordered operands.
    const float rx = 1.0f > radius_x ? 1.0f : radius_x;
    const float ry = 1.0f > radius_y ? 1.0f : radius_y;
    const std::int32_t twice_x_square = Truncate_ACL((rx * 2.0f) * rx);
    const std::int32_t twice_y_square = Truncate_ACL((ry * 2.0f) * ry);
    const float ry_square = ry * ry;
    std::int32_t x_square_step = Truncate_ACL(rx * rx);
    std::int32_t decision_x = Truncate_ACL((1.0f - rx * 2.0f) * ry_square);
    std::int32_t limit_x = Truncate_ACL(static_cast<float>(twice_y_square) * rx);
    std::int32_t sum = 0, y = 0;
    // The color copy occupies rsp+50..5f (four floats), not the whole
    // decompiler's 112-byte tail, which also holds saved xmm registers.
    if (limit_x >= 0) {
        const std::int32_t cx = Truncate_ACL(center_x);
        std::int32_t x = Truncate_ACL(rx), accumulated_x = 0;
        do {
            float copied[4];
            float* value = Copy_Float4(copied, color);
            const std::int32_t right = Add_Int_ACL(cx, x);
            const std::int32_t cy = Truncate_ACL(center_y);
            const std::int32_t top = Add_Int_ACL(cy, y), bottom = Sub_Int_ACL(cy, y);
            const std::int32_t left = Sub_Int_ACL(cx, x);
            if (outline) {
                Set_Image_Pixel_KE(image, right, top, value);
                Set_Image_Pixel_KE(image, left, top, value);
                Set_Image_Pixel_KE(image, left, bottom, value);
                Set_Image_Pixel_KE(image, Add_Int_ACL(Truncate_ACL(center_x), x), bottom, value);
            } else {
                Fill_Image_Row_Span_KE(image, left, right, top, value);
                Fill_Image_Row_Span_KE(image, left, Add_Int_ACL(Truncate_ACL(center_x), x), bottom, value);
            }

            sum = Add_Int_ACL(sum, x_square_step);
            x_square_step = Add_Int_ACL(x_square_step, twice_x_square);
            y = Add_Int_ACL(y, 1);
            accumulated_x = Add_Int_ACL(accumulated_x, twice_x_square);
            if (Add_Int_ACL(decision_x, Add_Int_ACL(sum, sum)) > 0) {
                limit_x = Sub_Int_ACL(limit_x, twice_y_square);
                x = Sub_Int_ACL(x, 1);
                sum = Add_Int_ACL(sum, decision_x);
                decision_x = Add_Int_ACL(decision_x, twice_y_square);
            }
        } while (limit_x >= accumulated_x);
    }
    const float rx_square = rx * rx;
    sum = 0;
    std::int32_t y_square_step = Truncate_ACL(ry * ry);
    std::int32_t decision_y = Truncate_ACL((1.0f - ry * 2.0f) * rx_square);
    std::int32_t limit_y = Truncate_ACL(static_cast<float>(twice_x_square) * ry);
    std::int32_t x = 0, y_extent = Truncate_ACL(ry);
    if (limit_y >= 0) {
        const std::int32_t cy = Truncate_ACL(center_y), cx = Truncate_ACL(center_x);
        std::int32_t accumulated_y = 0;
        do {
            float copied[4];
            float* value = Copy_Float4(copied, color);
            const std::int32_t top = Add_Int_ACL(y_extent, cy), bottom = Sub_Int_ACL(cy, y_extent);
            const std::int32_t right = Add_Int_ACL(cx, x), left = Sub_Int_ACL(cx, x);
            if (outline) {
                Set_Image_Pixel_KE(image, right, top, value);
                Set_Image_Pixel_KE(image, left, top, value);
                Set_Image_Pixel_KE(image, left, bottom, value);
                Set_Image_Pixel_KE(image, right, bottom, value);
            } else {
                Fill_Image_Row_Span_KE(image, left, right, top, value);
                Fill_Image_Row_Span_KE(image, left, right, bottom, value);
            }

            x = Add_Int_ACL(x, 1);
            sum = Add_Int_ACL(sum, y_square_step);
            y_square_step = Add_Int_ACL(y_square_step, twice_y_square);
            accumulated_y = Add_Int_ACL(accumulated_y, twice_y_square);
            if (Add_Int_ACL(decision_y, Add_Int_ACL(sum, sum)) > 0) {
                limit_y = Sub_Int_ACL(limit_y, twice_x_square);
                y_extent = Sub_Int_ACL(y_extent, 1);
                sum = Add_Int_ACL(sum, decision_y);
                decision_y = Add_Int_ACL(decision_y, twice_x_square);
            }
        } while (accumulated_y <= limit_y);
    }
    return true; // mov al,1 at 1407d60a4, irrespective of individual plot results.
}
REIMPL_REPLACE(0x1407d5cc0, leaf::Rasterize_Ellipse_ACL);

} // namespace leaf
#pragma float_control(pop)
