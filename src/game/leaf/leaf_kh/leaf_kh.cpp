// Leaf group kh: small unrecovered routines of the 0x1407dc330-0x1407de800 range.
// Original names are unknown; the names describe the behaviour. Most are virtual
// slots of LightningEffectClass (vtable 0x1408ff0c0) or of the class that owns the
// texture/buffer pair at +0x358. REPORT.txt lists every assigned address.

#include "core/hook.hpp"
#include "game/leaf/leaf_by/leaf_api_by.hpp"
#include "game/leaf/leaf_kh/leaf_api_kh.hpp"

#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_acj/leaf_api_acj.hpp"
#include "game/leaf/leaf_add/leaf_api_add.hpp"

// Chain owner lookup of leaf_e (defined in leaf_e.cpp at 0x14013fe60).
namespace leaf_e {
struct FlaggedChainOwner;
struct VirtualObject;
VirtualObject* Find_Chain_Owner_Of_Global_Node(FlaggedChainOwner* self);  // 0x14013fe60 (leaf_e.cpp)
}  // namespace leaf_e

namespace {

// Fields shared by the routines below (LightningEffectClass and its base). Only
// the offsets these routines touch are named; the rest is padding.
struct RenderableLayout {
    std::uint8_t Pad_000[0xc8];
    float Floats_C8[12];          // 0xc8..0xf7: corner A at [0..2], corner B at [3..5], then six floats
    float Radius_F8;              // 0xf8
    std::uint8_t Pad_FC[0x4];     // 0xfc
    std::uint8_t Block_100[0x10]; // 0x100
    std::uint8_t Block_110[0x10]; // 0x110
    std::uint8_t Pad_120[0x47];   // 0x120
    std::uint8_t Flag_167;        // 0x167: non-zero selects the forward-to-owner path
    std::uint8_t Pad_168[0x20];   // 0x168
    void** Children_Begin;        // 0x188: vector of child object pointers
    void** Children_End;          // 0x190
    std::uint8_t Pad_198[0x8];    // 0x198
    std::uint64_t Accum_1A0;      // 0x1a0
};
static_assert(offsetof(RenderableLayout, Floats_C8) == 0xc8, "Floats_C8 offset");
static_assert(offsetof(RenderableLayout, Radius_F8) == 0xf8, "Radius_F8 offset");
static_assert(offsetof(RenderableLayout, Block_100) == 0x100, "Block_100 offset");
static_assert(offsetof(RenderableLayout, Block_110) == 0x110, "Block_110 offset");
static_assert(offsetof(RenderableLayout, Flag_167) == 0x167, "Flag_167 offset");
static_assert(offsetof(RenderableLayout, Children_Begin) == 0x188, "Children_Begin offset");
static_assert(offsetof(RenderableLayout, Children_End) == 0x190, "Children_End offset");
static_assert(offsetof(RenderableLayout, Accum_1A0) == 0x1a0, "Accum_1A0 offset");

// Owner of 0x1407dc330: texture plus buffer pair, sized width * height.
struct TextureBufferLayout {
    std::uint8_t Pad_000[0x358];
    std::int32_t Width_358;
    std::int32_t Height_35c;
    void* Texture_360;
    std::uint8_t Pad_368[0x10];
    void* Buffer_378;
};
static_assert(offsetof(TextureBufferLayout, Width_358) == 0x358, "Width_358 offset");
static_assert(offsetof(TextureBufferLayout, Height_35c) == 0x35c, "Height_35c offset");
static_assert(offsetof(TextureBufferLayout, Texture_360) == 0x360, "Texture_360 offset");
static_assert(offsetof(TextureBufferLayout, Buffer_378) == 0x378, "Buffer_378 offset");

// Owner of 0x1407de790: vector of 24-byte records with an x/y pair at +0x10 and +0x14.
struct RecordXY {
    std::uint8_t Pad_00[0x10];
    float X_10;
    float Y_14;
};
static_assert(sizeof(RecordXY) == 0x18, "record stride");

struct RecordListLayout {
    std::uint8_t Pad_000[0x118];
    RecordXY* Begin_118;
    RecordXY* End_120;
};
static_assert(offsetof(RecordListLayout, Begin_118) == 0x118, "Begin_118 offset");
static_assert(offsetof(RecordListLayout, End_120) == 0x120, "End_120 offset");

// Virtual slot calls on objects of classes not recovered here. The arguments are
// the registers the original sets up; the results are ignored in every case.
void Release_Object(void* object) {  // slot 1 (offset 8): release
    reinterpret_cast<void (*)(void*)>((*static_cast<void***>(object))[1])(object);
}

void Add_Ref_Object(void* object) {  // slot 0: add reference
    reinterpret_cast<void (*)(void*)>((*static_cast<void***>(object))[0])(object);
}

// ucomiss sets ZF for equal and for unordered operands; the original's jne therefore
// only takes the update path for ordered inequality.
bool Compare_Equal_Or_Unordered(float left, float right) {
    return left == right || std::isnan(left) || std::isnan(right);
}

}  // namespace

namespace leaf {

// ---- 0x1407dc330: make the texture and buffer match width x height ---------------
// Original name unknown. Returns true at once when the texture exists and the size
// matches. Otherwise it creates a new texture (leaf::Create_Texture2D_For_Format_BY
// with null pixels and format 0), swaps the reference (release old, add-ref new),
// frees the buffer and allocates width * height bytes. The product is a 32-bit
// imul sign-extended to the allocation size. The result is texture and buffer both
// non-null.
bool Ensure_Texture_And_Buffer_Size(void* self, std::int32_t width, std::int32_t height) {
    auto* owner = static_cast<TextureBufferLayout*>(self);
    if (owner->Texture_360 != nullptr && owner->Width_358 == width && owner->Height_35c == height) {
        return true;
    }

    void* texture = Create_Texture2D_For_Format_BY(width, static_cast<std::uint32_t>(height), nullptr, 0);
    void* previous = owner->Texture_360;
    if (previous != texture) {
        if (previous != nullptr) {
            Release_Object(previous);
        }
        owner->Texture_360 = texture;
        if (texture != nullptr) {
            Add_Ref_Object(texture);
        }
    }

    if (owner->Buffer_378 != nullptr) {
        reimpl::call<void>(0x140769c94, owner->Buffer_378);
        owner->Buffer_378 = nullptr;
    }

    const std::int32_t bytes =
        static_cast<std::int32_t>(static_cast<std::uint32_t>(width) * static_cast<std::uint32_t>(height));
    void* buffer = reimpl::call<void*>(0x140769c9c, static_cast<std::uint64_t>(static_cast<std::int64_t>(bytes)));
    owner->Buffer_378 = buffer;
    owner->Width_358 = width;
    owner->Height_35c = height;
    return owner->Texture_360 != nullptr && buffer != nullptr;
}
REIMPL_REPLACE(0x1407dc330, leaf::Ensure_Texture_And_Buffer_Size);

// ---- 0x1407dcbc0: centre and radius of the segment between the two corners -------
// Original name unknown. Writes out[0..2] = (A + B) / 2 per axis, then out[3..5] =
// max(Radius, distance(A, B)) / 2 three times. The distance uses the sum of squares
// in the order ((dx*dx + dy*dy) + dz*dz) with sqrtss (single precision). The stored
// Radius_F8 wins only when strictly greater than the distance (comiss/ja).
void Get_Corner_Center_Radius(void* self, float* out) {
    auto* owner = static_cast<RenderableLayout*>(self);
    const float* a = owner->Floats_C8;
    const float* b = owner->Floats_C8 + 3;

    out[0] = (b[0] + a[0]) * 0.5f;
    out[1] = (b[1] + a[1]) * 0.5f;
    out[2] = (b[2] + a[2]) * 0.5f;

    const float dx = a[0] - b[0];
    const float dy = a[1] - b[1];
    const float dz = a[2] - b[2];
    const float distance = std::sqrt((dx * dx + dy * dy) + dz * dz);

    const float stored = owner->Radius_F8;
    const float radius = ((stored > distance) ? stored : distance) * 0.5f;
    out[3] = radius;
    out[4] = radius;
    out[5] = radius;
}
REIMPL_REPLACE(0x1407dcbc0, leaf::Get_Corner_Center_Radius);

// ---- 0x1407dccc0: clear the flag and accumulator, notify other, then release ------
// Original name unknown (virtual slot 14 of LightningEffectClass). Clears Accum_1A0
// and Flag_167, calls slot 28 of `other` as other->Slot28(other, self, 1) and then
// tail-jumps to Release_Children_Or_Forward_To_Owner, so the result is that
// function's al.
bool Clear_Flag_And_Forward_Release(void* self, void* other) {
    auto* owner = static_cast<RenderableLayout*>(self);
    owner->Accum_1A0 = 0;
    owner->Flag_167 = 0;
    reinterpret_cast<void (*)(void*, void*, std::int32_t)>((*static_cast<void***>(other))[28])(other, self, 1);
    return Release_Children_Or_Forward_To_Owner(self);
}
REIMPL_REPLACE(0x1407dccc0, leaf::Clear_Flag_And_Forward_Release);

// ---- 0x1407dd2f0: release the children, or forward to the chain owner --------------
// Original name unknown. When Flag_167 is set it asks the chain owner of the global
// node (leaf_e::Find_Chain_Owner_Of_Global_Node, 0x14013fe60) and calls its slot 27
// with (owner, self, 0); the result is false. Otherwise every child is released
// (slot 1) and cleared, the children vector is emptied, Accum_1A0 is zeroed and the
// result is true. The loops reload begin and end after each release, as the
// original does.
bool Release_Children_Or_Forward_To_Owner(void* self) {
    auto* owner = static_cast<RenderableLayout*>(self);
    if (owner->Flag_167 != 0) {
        void* chain_owner = reinterpret_cast<void*>(
            leaf_e::Find_Chain_Owner_Of_Global_Node(reinterpret_cast<leaf_e::FlaggedChainOwner*>(self)));
        if (chain_owner != nullptr) {
            reinterpret_cast<void (*)(void*, void*, std::int32_t)>((*static_cast<void***>(chain_owner))[27])(
                chain_owner, self, 0);
        }
        return false;
    }

    void** begin = owner->Children_Begin;
    if (owner->Children_End - owner->Children_Begin != 0) {
        std::uint32_t index = 0;
        do {
            void* child = begin[index];
            if (child != nullptr) {
                Release_Object(child);
                begin[index] = nullptr;
            }
            begin = owner->Children_Begin;
            ++index;
        } while (static_cast<std::uint64_t>(index) < static_cast<std::uint64_t>(owner->Children_End - owner->Children_Begin));
    }

    void** end = owner->Children_End;
    begin = owner->Children_Begin;
    if (end - begin != 0) {
        for (void** entry = begin; entry != end; ++entry) {
            if (*entry != nullptr) {
                Release_Object(*entry);
            }
        }
        owner->Children_End = begin;
    }
    owner->Accum_1A0 = 0;
    return true;
}
REIMPL_REPLACE(0x1407dd2f0, leaf::Release_Children_Or_Forward_To_Owner);

// ---- 0x1407dd410: copy two 16-byte blocks into the object ---------------------------
// Original name unknown. Copies 16 bytes from first to +0x100 and 16 bytes from
// second to +0x110 (movups loads and stores, in that order).
void Set_Block_Pair_100(void* self, const void* first, const void* second) {
    auto* owner = static_cast<RenderableLayout*>(self);
    std::memcpy(owner->Block_100, first, sizeof(owner->Block_100));
    std::memcpy(owner->Block_110, second, sizeof(owner->Block_110));
}
REIMPL_REPLACE(0x1407dd410, leaf::Set_Block_Pair_100);

// ---- 0x1407dd470: set the two corners and notify every child --------------------------
// Original name unknown. When any component differs (ordered inequality, see
// Compare_Equal_Or_Unordered) it stores the corners (A from first, B from second)
// and calls 0x1407e0f80 for each child with copies of first and second as the
// two triples. The triples are re-read from the caller's pointers each time.
void Set_Corners_And_Notify_Children(void* self, const float* first, const float* second) {
    auto* owner = static_cast<RenderableLayout*>(self);
    const bool unchanged =
        Compare_Equal_Or_Unordered(first[0], owner->Floats_C8[0]) &&
        Compare_Equal_Or_Unordered(first[1], owner->Floats_C8[1]) &&
        Compare_Equal_Or_Unordered(first[2], owner->Floats_C8[2]) &&
        Compare_Equal_Or_Unordered(second[0], owner->Floats_C8[3]) &&
        Compare_Equal_Or_Unordered(second[1], owner->Floats_C8[4]) &&
        Compare_Equal_Or_Unordered(second[2], owner->Floats_C8[5]);
    if (unchanged) {
        return;
    }

    owner->Floats_C8[0] = first[0];
    owner->Floats_C8[1] = first[1];
    owner->Floats_C8[2] = first[2];
    owner->Floats_C8[3] = second[0];
    owner->Floats_C8[4] = second[1];
    owner->Floats_C8[5] = second[2];

    if (owner->Children_End - owner->Children_Begin != 0) {
        std::uint32_t index = 0;
        do {
            const float first_copy[3] = {first[0], first[1], first[2]};
            const float second_copy[3] = {second[0], second[1], second[2]};
            leaf::Move_Cable_Endpoints_ADD(owner->Children_Begin[index], first_copy, second_copy);
            ++index;
        } while (static_cast<std::uint64_t>(index) < static_cast<std::uint64_t>(owner->Children_End - owner->Children_Begin));
    }
}
REIMPL_REPLACE(0x1407dd470, leaf::Set_Corners_And_Notify_Children);

// ---- 0x1407dd620: call slot 8 of every child with arg ------------------------------
// Original name unknown (virtual slot 8 of LightningEffectClass). For each child it
// calls child->Slot8(child, arg) (vtable offset 0x40). The return value is the child
// count, recomputed after each call; that count is what rax holds on exit.
std::int64_t Call_Children_Slot8_With_Arg(void* self, std::uintptr_t arg) {
    auto* owner = static_cast<RenderableLayout*>(self);
    std::int64_t count = static_cast<std::int64_t>(owner->Children_End - owner->Children_Begin);
    if (count != 0) {
        std::uint32_t index = 0;
        do {
            void* child = owner->Children_Begin[index];
            reinterpret_cast<void (*)(void*, std::uintptr_t)>((*static_cast<void***>(child))[8])(child, arg);
            ++index;
            count = static_cast<std::int64_t>(owner->Children_End - owner->Children_Begin);
        } while (static_cast<std::uint64_t>(index) < static_cast<std::uint64_t>(count));
    }
    return count;
}
REIMPL_REPLACE(0x1407dd620, leaf::Call_Children_Slot8_With_Arg);

// ---- 0x1407de490: write the "unset" bounds (sentinel 0x5dde0b6b) ---------------------
// Original name unknown. Does nothing when out is null. Otherwise sets out[0..2] to
// 0.0 and out[3..5] to 0x5dde0b6b (a large float, about 1.15e18) times 0.5. The
// first parameter (rcx) is not read.
void Reset_Sentinel_Bounds(std::uintptr_t, float* out) {
    if (out == nullptr) {
        return;
    }
    const std::uint32_t sentinel_bits = 0x5dde0b6bu;
    float sentinel = 0.0f;
    std::memcpy(&sentinel, &sentinel_bits, sizeof(sentinel));
    const float half = sentinel * 0.5f;
    out[0] = 0.0f;
    out[1] = 0.0f;
    out[2] = 0.0f;
    out[3] = half;
    out[4] = half;
    out[5] = half;
}
REIMPL_REPLACE(0x1407de490, leaf::Reset_Sentinel_Bounds);

// ---- 0x1407de700: copy twelve dwords into +0xc8 ----------------------------------
// Original name unknown. Copies 12 dwords from values to the floats at +0xc8..+0xf7
// (corner A, corner B and six more floats); bit-exact copy.
void Set_Transform_C8_12(void* self, const std::uint32_t* values) {
    auto* owner = static_cast<RenderableLayout*>(self);
    std::memcpy(owner->Floats_C8, values, sizeof(owner->Floats_C8));
}
REIMPL_REPLACE(0x1407de700, leaf::Set_Transform_C8_12);

// ---- 0x1407de790: min and max of the x/y pairs of a record vector ------------------
// Original name unknown. Calls 0x1407de8d0 with (self, arg) first. Then
// the records are scanned: min_out and max_out start at the first record's x/y and
// each later record updates them with the comparisons the original's minss/maxss
// perform (operand order matters for NaN and signed zero). An empty vector writes
// zeros to both outputs.
void Min_Max_Record_XY(void* self, std::uintptr_t arg, float* min_out, float* max_out) {
    leaf::Build_Clipped_Plane_Polygon_ACJ(self, reinterpret_cast<void*>(arg));

    auto* owner = static_cast<RecordListLayout*>(self);
    const std::int64_t count =
        (reinterpret_cast<std::intptr_t>(owner->End_120) - reinterpret_cast<std::intptr_t>(owner->Begin_118)) / 0x18;
    if (count == 0) {
        min_out[0] = 0.0f;
        min_out[1] = 0.0f;
        max_out[0] = 0.0f;
        max_out[1] = 0.0f;
        return;
    }

    min_out[0] = owner->Begin_118[0].X_10;
    min_out[1] = owner->Begin_118[0].Y_14;
    max_out[0] = owner->Begin_118[0].X_10;
    max_out[1] = owner->Begin_118[0].Y_14;

    const std::uint32_t total = static_cast<std::uint32_t>(count);
    for (std::uint32_t index = 1; index < total; ++index) {
        const RecordXY& record = owner->Begin_118[index];
        min_out[0] = (min_out[0] < record.X_10) ? min_out[0] : record.X_10;
        min_out[1] = (record.Y_14 < min_out[1]) ? record.Y_14 : min_out[1];
        max_out[0] = (record.X_10 > max_out[0]) ? record.X_10 : max_out[0];
        max_out[1] = (record.Y_14 > max_out[1]) ? record.Y_14 : max_out[1];
    }
}
REIMPL_REPLACE(0x1407de790, leaf::Min_Max_Record_XY);

}  // namespace leaf
