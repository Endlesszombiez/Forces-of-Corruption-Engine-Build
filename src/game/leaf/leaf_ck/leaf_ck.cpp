#include "game/foundation/string_case.hpp"
#include "game/text/mutable_text.hpp"
#include "game/render/texture_transform.hpp"
#include "leaf_api_ck.hpp"
#include "core/hook.hpp"
#include "game/statics/static_templates.hpp"
#include <cstddef>
#include <cstdint>
#include <bit>
#include <string>
#include <vector>
#include <utility>
#include <xmmintrin.h>
#include <windows.h>
#include <list>
#include "game/io/dynamic_vector.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/profile/registry_profile.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_co/leaf_api_co.hpp"
#include "game/leaf/leaf_jk/leaf_api_jk.hpp"
#include "game/leaf/leaf_nx/leaf_api_nx.hpp"
#include "game/leaf/leaf_ou/leaf_api_ou.hpp"

namespace leaf {
namespace {
float Minimum(float a, float b) { return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(a), _mm_set_ss(b))); }
struct Plane { float Normal[3], Distance; };
struct SixPlanes { std::uint8_t Prefix[0x30]; Plane Planes[6]; };
static_assert(offsetof(SixPlanes, Planes) == 0x30);
struct TextureView {
    std::uint8_t Prefix[0x60];
    float Left, Bottom, Right, Top;
    std::uint8_t Gap70[0xe8-0x70];
    std::int32_t Width, Height;
    std::uint8_t Gapf0[0x4c0-0xf0];
    std::uint8_t Flipped;
};
static_assert(offsetof(TextureView, Left) == 0x60);
static_assert(offsetof(TextureView, Right) == 0x68);
static_assert(offsetof(TextureView, Width) == 0xe8);
static_assert(offsetof(TextureView, Height) == 0xec);
static_assert(offsetof(TextureView, Flipped) == 0x4c0);
struct ThreeStringRecord {
    std::string Names[3];
    std::uint64_t Value60;
    std::uint32_t Value68;
    std::uint8_t Flags[4];
};
static_assert(offsetof(ThreeStringRecord, Value60) == 0x60);
static_assert(offsetof(ThreeStringRecord, Value68) == 0x68);
static_assert(offsetof(ThreeStringRecord, Flags) == 0x6c);
struct Pair16 { std::uint64_t First, Second; };
static_assert(sizeof(Pair16) == 16);
}

// Original name unknown. Parameters are scale, rotation, wave amplitude,
// wave phase. Inputs and temporaries are cached before either row is stored.
void Texture_Transform_Rows_CK(const float* parameters,float time,float* first,float* second) {
    engine::graphics::Texture_Transform_Rows(parameters,time,first,second);
}

// Original name unknown. Initialize all output components before reading the
// inputs, then saturate each sum with the original MINSS NaN/signed-zero rule.
float* Add_Saturated_Color_CK(const float* first, float* result, const float* second) {
    result[0] = result[1] = result[2] = result[3] = 1.0f;
    for (std::size_t i = 0; i < 4; ++i) {
        const float sum = second[i] + first[i];
        result[i] = sum < 0.0f ? 0.0f : Minimum(1.0f, sum);
    }
    return result;
}
REIMPL_REPLACE(0x1401f9700, Add_Saturated_Color_CK);

// Original name unknown. 1=outside, 2=strictly inside every plane, 8=boundary.
std::uint32_t Classify_Point_Six_Planes_CK(const void* self, const float* point) {
    const auto* volume = static_cast<const SixPlanes*>(self);
    const float x = point[0], y = point[1], z = point[2];
    std::uint32_t flags = 0;
    for (const Plane& plane : volume->Planes) {
        const float distance = ((x * plane.Normal[0] + y * plane.Normal[1]) + z * plane.Normal[2]) - plane.Distance;
        if (distance > 1.0e-5f) return 1;
        flags |= distance < -1.0e-5f ? 2U : 4U;
    }
    return flags == 2 ? 2U : 8U;
}
REIMPL_REPLACE(0x14020bd00, Classify_Point_Six_Planes_CK);

// Original name unknown. The original clamps to right/top minus inverse extent,
// using the lower bound for unordered candidate comparisons.
float* Screen_To_Texture_CK(void* self, float* result, float x, float y) {
    auto* view = static_cast<TextureView*>(self);
    y = y / static_cast<float>(view->Height);
    x = x / static_cast<float>(view->Width);
    float vertical = 1.0f - y;
    if (view->Flipped) { x = 1.0f - x; vertical = y; }
    const float left = view->Left, bottom = view->Bottom;
    const float height = view->Top - bottom;
    const float width = view->Right - left;
    const float candidateY = height * vertical + bottom;
    const float candidateX = width * x + left;
    float selectedX = left, selectedY = bottom;
    if (candidateX >= left) selectedX = Minimum(view->Right - 1.0f / width, candidateX);
    if (candidateY >= bottom) selectedY = Minimum(view->Top - 1.0f / height, candidateY);
    result[0] = selectedX;
    result[1] = selectedY;
    return result;
}
REIMPL_REPLACE(0x14026b270, Screen_To_Texture_CK);

// Original name unknown. Three independently self-guarded string assignments,
// followed by the exact scalar/byte fields; trailing padding is untouched.
void* Assign_Three_String_Record_CK(void* self, const void* source) {
    auto* out = static_cast<ThreeStringRecord*>(self);
    const auto* in = static_cast<const ThreeStringRecord*>(source);
    for (std::size_t i = 0; i < 3; ++i)
        if (&out->Names[i] != &in->Names[i]) out->Names[i].assign(in->Names[i].data(), in->Names[i].size());
    out->Value60 = in->Value60;
    out->Value68 = in->Value68;
    out->Flags[0] = in->Flags[0];
    out->Flags[1] = in->Flags[1];
    out->Flags[2] = in->Flags[2];
    out->Flags[3] = in->Flags[3];
    return self;
}
REIMPL_REPLACE(0x14010a170, Assign_Three_String_Record_CK);

// Original name unknown. Trivial 16-byte pair vector move assignment: release
// destination allocation, steal all three pointers, clear the source vector.
void* Move_Pair_Vector_CK(void* self, void* source) {
    if (self != source)
    {
        // Game-owned storage: freed through the game allocator, not the DLL's.
        auto** target = static_cast<std::uint8_t**>(self);
        auto** from = static_cast<std::uint8_t**>(source);
        statics::Tidy_Vector<sizeof(Pair16)>(target);
        for (int i = 0; i < 3; ++i) {
            target[i] = from[i];
            from[i] = nullptr;
        }
    }
    return self;
}
REIMPL_REPLACE(0x14010efd0, Move_Pair_Vector_CK);

namespace {
struct CountedReservation {
    std::uint32_t Used, Limit;
    std::uint8_t Gap8[8];
    CRITICAL_SECTION Lock;
};
static_assert(offsetof(CountedReservation, Lock) == 0x10);
struct HookOwner {
    std::uint8_t Prefix[0xc];
    std::int32_t Maximum;
    std::uint8_t Gap10[8];
    std::uint8_t Gate;
    std::uint8_t Gap19[7];
    void* Context;
};
static_assert(offsetof(HookOwner, Maximum) == 0xc);
static_assert(offsetof(HookOwner, Gate) == 0x18);
static_assert(offsetof(HookOwner, Context) == 0x20);
struct KeySetting { std::uint32_t Keycode, Modifier; };
static_assert(sizeof(KeySetting) == 8);
struct IndexedLists {
    std::uint8_t Prefix[0x28];
    std::vector<std::list<void*>> Lists;
};
static_assert(offsetof(IndexedLists, Lists) == 0x28);
static_assert(sizeof(std::list<void*>) == 16);
}

// Original name unknown. The limit subtraction and consumed total both wrap
// in 32 bits. The original normalizes any nonzero force byte to EAX one.


// Original name unknown. Both outputs start at zero, including the gated
// negative-state path; normalize the callback's end/error indication exactly.
std::int32_t Query_Hook_Progress_CK(void* self, std::uint32_t value, std::int32_t* count, std::int32_t* complete) {
    return engine::text::Hit_Test(self,value,count,complete);
}




// Original name unknown. An invalid index or empty list has no match. Compare
// the iterator against the current vector element's sentinel after callbacks.
bool Indexed_List_Has_Related_Object_CK(void* self, void* object, std::int32_t index) {
    auto* owner = static_cast<IndexedLists*>(self);
    if (index >= static_cast<std::int32_t>(owner->Lists.size()) || index < 0) return false;
    auto cursor = owner->Lists[static_cast<std::size_t>(index)].begin();
    while (cursor != owner->Lists[static_cast<std::size_t>(index)].end()) {
        if (static_cast<bool>(leaf::Objects_Have_Related_Handles_CO(static_cast<void*>(nullptr), *cursor, object))) return true;
        ++cursor;
    }
    return false;
}
REIMPL_REPLACE(0x14025a250, Indexed_List_Has_Related_Object_CK);

// Original name unknown. Pointer input may alias the destination vector, so
// dereference only after capacity growth and the overlapping shift helper.
bool Insert_Reference_Pointer_CK(void* self, const void* value, std::int32_t index) {
    auto* vector = static_cast<DynamicVectorClass<void*>*>(self);
    const auto capacity = vector->VectorMax;
    if (vector->ActiveCount >= capacity) {
        const auto growth = capacity / 10 < 10 ? 10 : capacity / 10;
        Resize_Reference_Vector_BV(self, static_cast<std::uint32_t>(capacity) + static_cast<std::uint32_t>(growth), 0, 1);
    }
    const auto count = vector->ActiveCount;
    if (index < count)
        leaf::Move_Qword_Range_JK(self, static_cast<std::uint32_t>(index) + 1U, index,
            static_cast<std::uint32_t>(count) - static_cast<std::uint32_t>(index));
    vector->Vector[index] = *static_cast<void* const*>(value);
    vector->ActiveCount = std::bit_cast<std::int32_t>(static_cast<std::uint32_t>(vector->ActiveCount) + 1U);
    return true;
}
REIMPL_REPLACE(0x14025c330, Insert_Reference_Pointer_CK);

namespace {
struct ParallelPointerLists {
    std::uint8_t Prefix[0x58];
    DynamicVectorClass<void*> Callbacks;
    DynamicVectorClass<void*> Contexts;
};
static_assert(offsetof(ParallelPointerLists, Callbacks) == 0x58);
static_assert(offsetof(ParallelPointerLists, Contexts) == 0x70);
}
// Original name unknown. Callback and context are parallel vectors. A pair is
// unique as a whole; each vector grows independently, callback first.



// Original name unknown. Copy before extracting the final component so the
// input may overlap the output. The tail call returns the CRT lowercase result.
char* Lowercase_Base_Name_CK(char* result, const char* path) {
    char temporary[1033];
    char* destination = temporary;
    do { *destination++ = *path; } while (*path++ != '\0');
    std::size_t length = 0;
    while (temporary[length] != '\0') ++length;
    auto index = static_cast<std::int64_t>(std::bit_cast<std::int32_t>(static_cast<std::uint32_t>(length) - 1U));
    const char* component = temporary;
    while (index >= 0) {
        if (temporary[index] == '/' || temporary[index] == '\\') { component = temporary + index + 1; break; }
        --index;
    }
    destination = result;
    do { *destination++ = *component; } while (*component++ != '\0');
    return foundation::Lowercase(result);
}
REIMPL_REPLACE(0x1401438b0, Lowercase_Base_Name_CK);
}
