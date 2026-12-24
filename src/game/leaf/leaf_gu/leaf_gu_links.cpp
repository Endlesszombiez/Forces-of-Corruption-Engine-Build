// Leaf group gu: two routines that set the transform of an object's link. Original
// names are unknown; the names describe what each routine does. Both read the
// link object from the source object at +0x2a0 and the world at +0x298; the
// three floats they use are a velocity-like triple from the world at different
// offsets for the two routines.

#include "core/hook.hpp"
#include "game/leaf/leaf_bt/leaf_api_bt.hpp"
#include "game/leaf/leaf_m/leaf_api_m.hpp"
#include "game/render/model_hierarchy.hpp"
#include "game/leaf/leaf_e/leaf_api_e.hpp"

#include <cstddef>
#include <cstdint>

namespace leaf {
namespace {

// The routine's own object: the index at +0x40 (must be >= 0) and a flag byte
// at +0x50 that the routine sets when it finishes.
struct Link_Owner {
    std::uint8_t Pad_0[0x40];
    std::int32_t Index_40;
    std::uint8_t Pad_44[0xc];
    std::uint8_t Flag_50;
};
static_assert(offsetof(Link_Owner, Index_40) == 0x40);
static_assert(offsetof(Link_Owner, Flag_50) == 0x50);

// The source object: the world pointer at +0x298 and the link object at +0x2a0.
struct Link_Source {
    std::uint8_t Pad_0[0x298];
    std::uint8_t* World_298;
    void* Link_2a0;
};
static_assert(offsetof(Link_Source, World_298) == 0x298);
static_assert(offsetof(Link_Source, Link_2a0) == 0x2a0);

// The world's float fields used here.
struct Link_World {
    std::uint8_t Pad_0[0x22b8];
    float F_22b8;
    float F_22bc;
    float F_22c0;
    float F_22c4;
    float F_22c8;
    float F_22cc;
};
static_assert(offsetof(Link_World, F_22b8) == 0x22b8);
static_assert(offsetof(Link_World, F_22bc) == 0x22bc);
static_assert(offsetof(Link_World, F_22c0) == 0x22c0);
static_assert(offsetof(Link_World, F_22c4) == 0x22c4);
static_assert(offsetof(Link_World, F_22c8) == 0x22c8);
static_assert(offsetof(Link_World, F_22cc) == 0x22cc);

// Builds the 3x4 row-major transform {{1,0,0,a},{0,1,0,b},{0,0,1,c}} from the three
// world floats f1, f2, f3. The translation terms keep the original's operations
// (each product with 0.0f is kept so the sums round the same way).
void Build_Link_Transform(float f1, float f2, float f3, float (&matrix)[3][4]) {
    const float a = f1 * 0.0f + f2 + f3 * 0.0f + 0.0f;
    const float b = f2 * 0.0f + f1 + f3 * 0.0f + 0.0f;
    const float c = f2 * 0.0f + f1 * 0.0f + f3 + 0.0f;
    matrix[0][0] = 1.0f;
    matrix[0][1] = 0.0f;
    matrix[0][2] = 0.0f;
    matrix[0][3] = a;
    matrix[1][0] = 0.0f;
    matrix[1][1] = 1.0f;
    matrix[1][2] = 0.0f;
    matrix[1][3] = b;
    matrix[2][0] = 0.0f;
    matrix[2][1] = 0.0f;
    matrix[2][2] = 1.0f;
    matrix[2][3] = c;
}

// Shared sequence: the link comes from 0x1402648b0 (called with the source's
// link pointer in rcx and the source in rdx); when it is non-null the transform
// is set on it (0x14012d430 as Set_Bit1_Of_Byte_At with value 1, then 0x14012d480
// with the matrix), the source gets a zero float through 0x140392410, and the flag
// is written last. Nothing happens when the index is negative, the source or its
// link is null, or 0x1402648b0 returns null.
template <float Link_World::*F1, float Link_World::*F2, float Link_World::*F3, std::uint8_t Flag>
void Set_Link_Transform(void* self, void* source_void) {
    auto* owner = static_cast<Link_Owner*>(self);
    auto* source = static_cast<Link_Source*>(source_void);
    if (owner->Index_40 < 0 || source == nullptr || source->Link_2a0 == nullptr) {
        return;
    }
    void* link = game::Get_Hierarchy_Model(source->Link_2a0);  // 0x1402648b0 (source is the unused rdx)
    if (link == nullptr) {
        return;
    }
    const auto* world = reinterpret_cast<const Link_World*>(source->World_298);
    float matrix[3][4];
    Build_Link_Transform(world->*F1, world->*F2, world->*F3, matrix);
    leaf::Set_Bit1_Of_Byte_At(link, owner->Index_40, 1);
    leaf::Store_Record_And_Set_Flag20(link, owner->Index_40, &matrix[0][0]);  // 0x14012d480
    leaf::Stop_Object_State_Sounds_BT(source, 0.0f);
    owner->Flag_50 = Flag;
}

}  // namespace

// ---- 0x140635310 -----------------------------------------------------------
// Original name unknown. Uses the world floats at +0x22bc, +0x22b8, +0x22c0 and
// stores 1 at +0x50.
void Set_Link_Transform_Front_1(void* self, void* source) {
    Set_Link_Transform<&Link_World::F_22bc, &Link_World::F_22b8, &Link_World::F_22c0, 1>(self,
                                                                                         source);
}
REIMPL_REPLACE(0x140635310, Set_Link_Transform_Front_1);

// ---- 0x140635450 -----------------------------------------------------------
// Original name unknown. Uses the world floats at +0x22c8, +0x22c4, +0x22cc and
// stores 0 at +0x50.
void Set_Link_Transform_Front_0(void* self, void* source) {
    Set_Link_Transform<&Link_World::F_22c8, &Link_World::F_22c4, &Link_World::F_22cc, 0>(self,
                                                                                         source);
}
REIMPL_REPLACE(0x140635450, Set_Link_Transform_Front_0);

}  // namespace leaf
