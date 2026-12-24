#include "game/render/terrain_track.hpp"
#include "game/render/terrain_spline.hpp"
#include "game/render/mesh_support.hpp"
#include "game/render/window_activity.hpp"
#include "game/render/window_state.hpp"
#include "game/render/transform_state.hpp"
#include "game/threading/thread_identity.hpp"
// Leaf group ht: small original routines with no direct callers (callback
// round, see CALLBACK_ROUND.txt). The original names are unknown for all of
// them; the names here describe what each routine does. Routines whose
// virtual-call targets or return types could not be confirmed are listed in
// REPORT.txt, not written here.

#include "game/leaf/leaf_zp/leaf_api_zp.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_im/leaf_api_im.hpp"
#include "game/anim/animation_math.hpp"
#include "game/leaf/leaf_by/leaf_api_by.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_e/leaf_e.hpp"
#include "game/statics/static_templates.hpp"
#include "game/statics/tiny_templates.hpp"

#include <cstddef>
#include <cstdint>
#include <cstring>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_kb/leaf_api_kb.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_kv/leaf_api_kv.hpp"
#include "game/leaf/leaf_nt/leaf_api_nt.hpp"
#include "game/leaf/leaf_pc/leaf_api_pc.hpp"
#include "game/leaf/leaf_sz/leaf_api_sz.hpp"
#include "game/leaf/leaf_uc/leaf_api_uc.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_vr/leaf_api_vr.hpp"
#include "game/leaf/leaf_xv/leaf_api_xv.hpp"
#include "game/leaf/leaf_yi/leaf_api_yi.hpp"
#include "game/leaf/leaf_yt/leaf_api_yt.hpp"

namespace leaf_e {
// Defined in leaf_e.cpp at 0x14013fe60 (external linkage, not in leaf_api_e.hpp).
leaf_e::VirtualObject* Find_Chain_Owner_Of_Global_Node(leaf_e::FlaggedChainOwner* self);
}  // namespace leaf_e

namespace {

using GetCurrentThreadIdFn = std::uint32_t (*)();

// Import slot 0x1407fd358 (GetCurrentThreadId, no arguments, uint32 in eax).
std::uint32_t Get_Current_Thread_Id() {
    return (*reimpl::at<GetCurrentThreadIdFn>(reimpl::Import::KERNEL32_GetCurrentThreadId))();
}

// ucomiss sets ZF both for equal and for unordered operands, and the
// original branches on that: it takes the non-zero path only for an ordered
// value that is not zero.
bool Ordered_Nonzero(float value) {
    return value != 0.0f && value == value;
}

// ---- 0x140134180 ------------------------------------------------------------
// Original name unknown. Writes two floats scaled from integer members of the
// object (0.5 * scale * value) into out[0] and out[1], then out[2] is the
// float result of 0x140135140 called with the object and those two floats.
// Returns out.
struct Scaled_Source_Hx {
    std::uint8_t pad_0000[0x10];
    std::int32_t X_10;
    std::int32_t Y_14;
    std::uint8_t pad_0018[0x9c - 0x18];
    float Scale_9c;
};
static_assert(offsetof(Scaled_Source_Hx, X_10) == 0x10);
static_assert(offsetof(Scaled_Source_Hx, Y_14) == 0x14);
static_assert(offsetof(Scaled_Source_Hx, Scale_9c) == 0x9c);

float* Write_Scaled_Point_And_Height(Scaled_Source_Hx* self, float* out) {
    const float x = static_cast<float>(self->X_10) * self->Scale_9c * 0.5f;
    const float y = static_cast<float>(self->Y_14) * self->Scale_9c * 0.5f;
    out[0] = x;
    out[1] = y;
    out[2] = leaf::Terrain_Bilinear_Height_CE(self, x, y);
    return out;
}
REIMPL_REPLACE(0x140134180, Write_Scaled_Point_And_Height);

// ---- 0x14013e700 ------------------------------------------------------------
// Original name unknown; an at-exit style destructor for the global buffer at
// 0x140a124f0. When the buffer exists it is released: through the string
// array deleter 0x14001eef0 (flags 3) unless the high bit of the flags dword
// at 0x140a124fc is set, in which case through HeapFree on the process heap.
// Then the high bit alone is kept in the flags, the pointer is cleared and
// the dword at 0x140a124f8 is zeroed.


// ---- 0x14013f320 and 0x14013f360 --------------------------------------------
// Original names unknown. Allocate 0x98 bytes with operator new and construct
// the object with 0x14018d090 (flags 0, 0, true) or 0x14018d3c0 (0, true).
// Both return what the constructor returns (the object), or null when the
// allocation fails.
void* New_Object_From_Owner_98(std::uintptr_t owner) {
    void* object = reimpl::call<void*>(0x140769c58, std::uint64_t{0x98});
    if (object == nullptr) {
        return nullptr;
    }
    return static_cast<void*>(leaf::Construct_Texture2D_YI(object, reinterpret_cast<const char*>(owner), nullptr, std::uint32_t{0}, true));
}
REIMPL_REPLACE(0x14013f320, New_Object_From_Owner_98);

void* New_Object_From_Owner_98_Alt(std::uintptr_t owner) {
    void* object = reimpl::call<void*>(0x140769c58, std::uint64_t{0x98});
    if (object == nullptr) {
        return nullptr;
    }
    return static_cast<void*>(leaf::Construct_Texture_From_Stream_YT(object, reinterpret_cast<void*>(owner), std::uint32_t{0}, true));
}
REIMPL_REPLACE(0x14013f360, New_Object_From_Owner_98_Alt);

// ---- 0x14014b610 ------------------------------------------------------------
// Original name unknown. When the pointer at +0x120 is set, the object
// returned by 0x14013fe60(this) is passed to 0x140199c20, and that result
// receives the pointer at +0x120 through 0x140136ba0. Nothing happens when
// any step is null.
struct Forward_Owner_120 {
    std::uint8_t pad_0000[0x120];
    void* Target_120;
};
static_assert(offsetof(Forward_Owner_120, Target_120) == 0x120);

// Tail jump: returns the callee's rax (0 on the null exits after a lookup).
std::uint64_t Forward_To_Stored_Object_120(Forward_Owner_120* self) {
    if (self->Target_120 == nullptr) {
        return 0;
    }
    leaf_e::VirtualObject* first = leaf_e::Find_Chain_Owner_Of_Global_Node(reinterpret_cast<leaf_e::FlaggedChainOwner*>(self));
    if (first == nullptr) {
        return 0;
    }
    void* second = reinterpret_cast<void*>(tiny::Get_Qword_Field<0x208>(first));
    if (second == nullptr) {
        return 0;
    }
    return static_cast<std::uint64_t>(leaf::Remove_Reference_NT(second, self->Target_120));
}
REIMPL_REPLACE(0x14014b610, Forward_To_Stored_Object_120);

// ---- 0x14014d510 ------------------------------------------------------------
// Original name unknown. Finds the pattern held in the global string pointer
// at 0x140a12538 inside text (strstr, 0x14076c698). Returns -1 when it is not
// found; otherwise the value of the single character right after the match
// (the pattern's length index, so the first character past it) read with atoi
// (0x140775f84).
std::int32_t Digit_After_Global_Pattern(const char* text) { return engine::graphics::Parse_Mesh_LOD(text); }

// ---- 0x140153ec0 ------------------------------------------------------------
// Original name unknown. Stores the dword argument at +0x1a8 unless the
// current thread is the owner recorded at 0x140a155d0 while the flag at
// 0x140a62740 is set, then calls 0x140156720 on the object (void, the result
// is not used).
struct Store_Owner_153ec0 {
    std::uint8_t pad_0000[0x1a8];
    std::uint32_t Value_1a8;
};
static_assert(offsetof(Store_Owner_153ec0, Value_1a8) == 0x1a8);

void Store_1a8_When_Not_Owner_Thread(Store_Owner_153ec0* self, std::uint32_t value) {
    if (Get_Current_Thread_Id() != *engine::threading::Main_Id_Field<std::uint32_t>() ||
        *engine::graphics::Render_Pass_Active_Field<std::uint8_t>() == 0) {
        self->Value_1a8 = value;
        leaf::Resample_Spline_Mesh_XV(self);
    }
}
REIMPL_REPLACE(0x140153ec0, Store_1a8_When_Not_Owner_Thread);

// ---- Indexed float owner (0x140156600, 0x1401566c0) -------------------------
// The sub-object at +0x20 is passed to 0x14022fe40 (int32 count) and
// 0x14022fc30. +0xec is an index (-1 when unset) and +0x1b0 is a float array.
struct Index_Owner_Hx {
    std::uint8_t pad_0000[0x20];
    std::uint8_t Sub_20[0xec - 0x20];
    std::int32_t Index_ec;
    std::uint8_t pad_00f0[0x1b0 - 0xf0];
    float* Values_1b0;
};
static_assert(offsetof(Index_Owner_Hx, Index_ec) == 0xec);
static_assert(offsetof(Index_Owner_Hx, Values_1b0) == 0x1b0);

// Float at the current index, or 0.0f when the index is negative or the
// sub-object reports no entries.
float Get_Value_At_Index(Index_Owner_Hx* self) {return engine::graphics::Selected_Terrain_Track_Width(*reinterpret_cast<engine::graphics::Terrain_Spline*>(self));}
REIMPL_REPLACE(0x140156600, Get_Value_At_Index);

// Returns false, without changing anything, when the current thread is the
// owner recorded at 0x140a155d0 while the flag at 0x140a62740 is set.
// Otherwise the index is cleared to -1, the array at +0x1b0 is reset through
// 0x1401584e0 (second argument 0), and 0x140156720 runs on the object.
bool Reset_Index_Off_Owner_Thread(Index_Owner_Hx* self) {return engine::graphics::Clear_Terrain_Track_Points(*reinterpret_cast<engine::graphics::Terrain_Spline*>(self));}
REIMPL_REPLACE(0x1401566c0, Reset_Index_Off_Owner_Thread);

// ---- 0x14015a1f0 ------------------------------------------------------------
// Original name unknown. Sets the int at +0x78 to -1, resets the members at
// +0x98, +0xb0, +0xc8 and +0xe0 (0x14015d780, 0x1401584e0, 0x1401584e0,
// 0x14007ced0; each receives the member's address and 0), then calls
// 0x14015b020 on the object and returns true.
struct Reset_Members_Owner_15a1f0 {
    std::uint8_t pad_0000[0x78];
    std::int32_t Index_78;
    std::uint8_t pad_007c[0x98 - 0x7c];
    std::uint8_t Block_98[0xb0 - 0x98];
    std::uint8_t Block_b0[0xc8 - 0xb0];
    std::uint8_t Block_c8[0xe0 - 0xc8];
    std::uint8_t Block_e0[1];  // only the address is used; later members are not named
};
static_assert(offsetof(Reset_Members_Owner_15a1f0, Index_78) == 0x78);
static_assert(offsetof(Reset_Members_Owner_15a1f0, Block_98) == 0x98);
static_assert(offsetof(Reset_Members_Owner_15a1f0, Block_b0) == 0xb0);
static_assert(offsetof(Reset_Members_Owner_15a1f0, Block_c8) == 0xc8);
static_assert(offsetof(Reset_Members_Owner_15a1f0, Block_e0) == 0xe0);

bool Reset_Four_Members_15a1f0(Reset_Members_Owner_15a1f0* self) {
    self->Index_78 = -1;
    leaf::Resize_Zero_Records44_SZ(self->Block_98, std::uint64_t{0});
    leaf::Resize_Zero_Dwords_UA(self->Block_b0, std::uint64_t{0});
    leaf::Resize_Zero_Dwords_UA(self->Block_c8, std::uint64_t{0});
    leaf::Resize_Zero_Bytes_UC(self->Block_e0, std::uint64_t{0});
    leaf::Rebuild_Spline_Segments_BY(self);
    return true;
}
REIMPL_REPLACE(0x14015a1f0, Reset_Four_Members_15a1f0);

// ---- 0x14015a250 and 0x14015a290 --------------------------------------------
// Original names unknown. Both read the object at +0x50, call 0x140135140
// with two floats and write a 12-byte record {0.0f, 0.0f, height + 0.1f}
// into out, returning out. The first takes the two floats from a Vec2 pointer
// (r8), the second from the float arguments in xmm2 and xmm3.
struct Holder_50_Hx {
    std::uint8_t pad_0000[0x50];
    void* Object_50;
};
static_assert(offsetof(Holder_50_Hx, Object_50) == 0x50);

struct Point_Hx {
    float X;
    float Y;
};

struct Vec3_Hx {
    float X;
    float Y;
    float Z;
};
static_assert(sizeof(Vec3_Hx) == 12);

Vec3_Hx* Make_Vec3_From_Point_Height(Holder_50_Hx* self, Vec3_Hx* out, const Point_Hx* point) {
    const float height = leaf::Terrain_Bilinear_Height_CE(self->Object_50, point->X, point->Y);
    out->X = 0.0f;
    out->Y = 0.0f;
    out->Z = height + 0.1f;
    return out;
}
REIMPL_REPLACE(0x14015a250, Make_Vec3_From_Point_Height);

Vec3_Hx* Make_Vec3_From_Floats_Height(Holder_50_Hx* self, Vec3_Hx* out, float a, float b) {
    const float height = leaf::Terrain_Bilinear_Height_CE(self->Object_50, a, b);
    out->X = 0.0f;
    out->Y = 0.0f;
    out->Z = height + 0.1f;
    return out;
}
REIMPL_REPLACE(0x14015a290, Make_Vec3_From_Floats_Height);

// ---- 0x14015cd70 and 0x14015cdd0 --------------------------------------------
// Original names unknown. Both fill a 12-byte record {A, B, 0} from two
// points, call 0x140139800 on it (its float result is not used) and return
// the record. The branch is chosen by whether the coordinate difference is
// ordered and non-zero: then A = 1.0f and B = quotient of the other
// difference; otherwise A = 0.0f and B = 1.0f.
struct Line_Hx {
    float A_0;
    float B_4;
    std::int32_t C_8;
};
static_assert(sizeof(Line_Hx) == 12);

// Difference y1 - y2 of the two points selects the branch; B = (x2 - x1) / dy.
Line_Hx* Line_From_Points_Dy(Line_Hx* out, const Point_Hx* first, const Point_Hx* second) {
    const float dy = first->Y - second->Y;
    if (Ordered_Nonzero(dy)) {
        out->A_0 = 1.0f;
        out->B_4 = (second->X - first->X) / dy;
    } else {
        // The original zeroes xmm1 and loads 1.0f into xmm0 here.
        out->A_0 = 0.0f;
        out->B_4 = 1.0f;
    }
    out->C_8 = 0;
    normalize_constraint_vector(reinterpret_cast<float*>(out));
    return out;
}
REIMPL_REPLACE(0x14015cd70, Line_From_Points_Dy);

// Difference x1 - x2 selects the branch.
Line_Hx* Line_From_Points_Dx(Line_Hx* out, const Point_Hx* first, const Point_Hx* second) {
    const float dx = first->X - second->X;
    if (Ordered_Nonzero(dx)) {
        out->A_0 = 1.0f;
        out->B_4 = (first->Y - second->Y) / dx;
    } else {
        out->A_0 = 0.0f;
        out->B_4 = 1.0f;
    }
    out->C_8 = 0;
    normalize_constraint_vector(reinterpret_cast<float*>(out));
    return out;
}
REIMPL_REPLACE(0x14015cdd0, Line_From_Points_Dx);

// ---- Owner at 0x118 (0x140161050, 0x140161af0, 0x140162760, 0x1401627c0) ----
struct Sub_5e8_Hx {
    std::uint8_t pad_0000[0x18];
    std::uint8_t Flag_18;
    std::uint8_t pad_0019[0x20 - 0x19];
    std::uint8_t Flag_20;
    std::uint8_t pad_0021[0x2c - 0x21];
    std::uint8_t Area_2c[4];  // the copy routine at 0x14016fa40 receives &Area_2c
};
static_assert(sizeof(Sub_5e8_Hx) == 0x30);
static_assert(offsetof(Sub_5e8_Hx, Flag_18) == 0x18);
static_assert(offsetof(Sub_5e8_Hx, Flag_20) == 0x20);
static_assert(offsetof(Sub_5e8_Hx, Area_2c) == 0x2c);

struct Inner_118_Hx {
    std::uint8_t pad_0000[0x5e8];
    Sub_5e8_Hx Sub_5e8;
    std::uint8_t pad_0618[0x87f - 0x618];
    std::uint8_t Flag_87f;
    std::uint8_t pad_0880[0x8a8 - 0x880];
    float Value_8a8;
};
static_assert(offsetof(Inner_118_Hx, Sub_5e8) == 0x5e8);
static_assert(offsetof(Inner_118_Hx, Flag_87f) == 0x87f);
static_assert(offsetof(Inner_118_Hx, Value_8a8) == 0x8a8);

struct Owner_118_Hx {
    std::uint8_t pad_0000[0xf8];
    std::int32_t Field_f8;
    std::uint8_t pad_00fc[0x10c - 0xfc];
    float Threshold_10c;
    std::uint8_t pad_0110[0x118 - 0x110];
    Inner_118_Hx* Inner_118;
    std::uint8_t pad_0120[0x1f4 - 0x120];
    std::int32_t Field_1f4;
    std::uint8_t pad_01f8[0x268 - 0x1f8];
    std::uint8_t Flag_268;
};
static_assert(offsetof(Owner_118_Hx, Field_f8) == 0xf8);
static_assert(offsetof(Owner_118_Hx, Threshold_10c) == 0x10c);
static_assert(offsetof(Owner_118_Hx, Inner_118) == 0x118);
static_assert(offsetof(Owner_118_Hx, Field_1f4) == 0x1f4);
static_assert(offsetof(Owner_118_Hx, Flag_268) == 0x268);

// Steps the object with 0x1401640d0(this, 0.1f) while the float at
// Inner->+0x8a8 stays at or above the threshold at +0x10c. Nothing happens
// unless the value is ordered, non-zero and at least the threshold.
void Step_While_Above_Threshold(Owner_118_Hx* self) {
    float value = self->Inner_118->Value_8a8;
    if (!Ordered_Nonzero(value)) {
        return;
    }
    if (!(value >= self->Threshold_10c)) {
        return;
    }
    do {
        leaf::Update_Particle_System_VR(self, 0.1f);
        value = self->Inner_118->Value_8a8;
    } while (value >= self->Threshold_10c);
}
REIMPL_REPLACE(0x140161050, Step_While_Above_Threshold);

// Original name unknown. Sets the int at +0xf8 to -1, calls 0x140168470 on
// the object, stores the int argument at +0x1f4, then tail-calls
// 0x140168130(this, true).
std::uint64_t Reset_Pending_Store_1f4(Owner_118_Hx* self, std::int32_t value) {
    self->Field_f8 = -1;
    leaf::Release_Record_Buffers(self);
    self->Field_1f4 = value;
    return static_cast<std::uint64_t>(leaf::Refresh_Particles_YI(self, true));
}
REIMPL_REPLACE(0x140161af0, Reset_Pending_Store_1f4);

// Original name unknown. Stores the byte argument at the sub-object's +0x18,
// calls 0x14016fa40(sub, sub+0x2c, 0x20), then the same
// notification tail: 0x140168130(this, true) when the byte at +0x268 or the
// inner byte at +0x87f is set.
// Returns 0x140168130's rax on the refresh path, else the copy routine's.
std::uint64_t Store_Flag_18_And_Copy(Owner_118_Hx* self, std::uint8_t value) {
    Sub_5e8_Hx* sub = &self->Inner_118->Sub_5e8;
    sub->Flag_18 = value;
    const auto copied = static_cast<std::uint64_t>(leaf::Sample_Byte_Curve_KV(sub, sub->Area_2c, std::int32_t{0x20}));
    if (self->Flag_268 != 0 || self->Inner_118->Flag_87f != 0) {
        return static_cast<std::uint64_t>(leaf::Refresh_Particles_YI(self, true));
    }
    return copied;
}
REIMPL_REPLACE(0x140162760, Store_Flag_18_And_Copy);

// As Store_Flag_18_And_Copy, storing the byte at the sub-object's +0x20.
// Returns 0x140168130's rax on the refresh path, else the copy routine's.
std::uint64_t Store_Flag_20_And_Copy(Owner_118_Hx* self, std::uint8_t value) {
    Sub_5e8_Hx* sub = &self->Inner_118->Sub_5e8;
    sub->Flag_20 = value;
    const auto copied = static_cast<std::uint64_t>(leaf::Sample_Byte_Curve_KV(sub, sub->Area_2c, std::int32_t{0x20}));
    if (self->Flag_268 != 0 || self->Inner_118->Flag_87f != 0) {
        return static_cast<std::uint64_t>(leaf::Refresh_Particles_YI(self, true));
    }
    return copied;
}
REIMPL_REPLACE(0x1401627c0, Store_Flag_20_And_Copy);

} // namespace
namespace engine::graphics {
std::uint32_t Leave_Display_Timer_And_Resize() {
    Leave_Display_Timer();
    leaf::Update_Client_Size_ZP();
    return 0;
}
REIMPL_REPLACE(0x1401774b0,engine::graphics::Leave_Display_Timer_And_Resize);
}
