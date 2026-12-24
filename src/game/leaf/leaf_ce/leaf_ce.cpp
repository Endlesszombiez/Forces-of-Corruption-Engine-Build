#include "game/render/terrain_source.hpp"
#include "game/render/terrain_queries.hpp"
#include "game/render/mesh_queries.hpp"
#include "game/render/irradiance.hpp"
#include "leaf_api_ce.hpp"
#include "core/hook.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
#include <cstddef>
#include <cstdint>
#include <bit>
#include <limits>
#include <xmmintrin.h>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_jk/leaf_api_jk.hpp"

namespace leaf {
namespace {
// Original names unknown; the terrain height cell has a signed 16-bit height
// and two untouched bytes. The 4-byte stride is explicit in both routines.
struct HeightCell { std::int16_t Height; std::uint16_t Flags; };
struct HeightMap {
    std::uint8_t Prefix[0x10];
    std::int32_t Width, Height;
    std::uint8_t Gap18[8];
    HeightCell* Cells;
    std::uint8_t Gap28[0x58];
    bool BoundsDirty;
    std::uint8_t Gap81[3];
    float Center[3], Extent[3];
    float CellSize, InverseCellSize, HeightScale;
};
static_assert(sizeof(HeightCell) == 4);
static_assert(offsetof(HeightMap, Width) == 0x10);
static_assert(offsetof(HeightMap, Cells) == 0x20);
static_assert(offsetof(HeightMap, BoundsDirty) == 0x80);
static_assert(offsetof(HeightMap, Center) == 0x84);
static_assert(offsetof(HeightMap, Extent) == 0x90);
static_assert(offsetof(HeightMap, CellSize) == 0x9c);
static_assert(offsetof(HeightMap, InverseCellSize) == 0xa0);
static_assert(offsetof(HeightMap, HeightScale) == 0xa4);
struct Vector3Bits { std::uint32_t X, Y, Z; };
static_assert(sizeof(Vector3Bits) == 12);
using GetHeap = void* (*)();
using HeapAllocFn = void* (*)(void*, std::uint32_t, std::size_t);
using HeapReallocFn = void* (*)(void*, std::uint32_t, void*, std::size_t);
void* Game_Heap() { return (*reimpl::at<GetHeap>(reimpl::Import::KERNEL32_GetProcessHeap))(); }
std::int32_t Clamp_Cell(std::int32_t value, std::int32_t maximum) {
    if (value < 0) return 0;
    return value > maximum ? maximum : value;
}
std::int32_t Wrapped_Add(std::int32_t a, std::int32_t b) {
    return std::bit_cast<std::int32_t>(static_cast<std::uint32_t>(a) + static_cast<std::uint32_t>(b));
}
std::int32_t Cell_Index(std::int32_t width, std::int32_t y, std::int32_t x) {
    return std::bit_cast<std::int32_t>(static_cast<std::uint32_t>(width) * static_cast<std::uint32_t>(y) + static_cast<std::uint32_t>(x));
}
std::int32_t Floor_Cell(float value) {
    auto integer = _mm_cvttss_si32(_mm_set_ss(value));
    if (integer != INT32_MIN && static_cast<float>(integer) != value) {
        integer = Wrapped_Add(integer, -static_cast<std::int32_t>(std::bit_cast<std::uint32_t>(value) >> 31));
        value = static_cast<float>(integer);
    }
    return _mm_cvttss_si32(_mm_set_ss(value));
}
float Absolute(float v) { return std::bit_cast<float>(std::bit_cast<std::uint32_t>(v) & 0x7fffffffu); }
struct RayBox {
    float Minimum[3], Maximum[3], Origin[3], Direction[3];
    float Parameter;
    bool OriginInside;
    std::uint8_t Padding35[3];
    std::int32_t Axis, Side;
};
static_assert(offsetof(RayBox, Parameter) == 0x30);
static_assert(offsetof(RayBox, OriginInside) == 0x34);
static_assert(offsetof(RayBox, Axis) == 0x38);
static_assert(offsetof(RayBox, Side) == 0x3c);
struct RenderLists {
    std::uint8_t Prefix[0x10];
    DynamicVectorClass<void*> Lists[6];
};
struct RenderItem { std::uint8_t Prefix[0x38]; void* Owner; };
static_assert(offsetof(RenderLists, Lists) == 0x10);
static_assert(offsetof(RenderItem, Owner) == 0x38);
}

void Resize_Dword_Vector_CE(void* self, std::int32_t capacity, bool set_count, bool copy_old) {
    foundation::set_dword_vector_capacity(self, static_cast<std::uint32_t>(capacity), set_count, copy_old);
}
REIMPL_REPLACE(0x140022040, Resize_Dword_Vector_CE);



void Reset_Pointer_Vector_Storage_CE(void* self) {
    auto* v = static_cast<DynamicVectorClass<void*>*>(self);
    const auto capacity = v->VectorMax;
    foundation::free_dynamic_vector_storage(v);
    if (capacity != 0) {
        const auto count = static_cast<std::size_t>(static_cast<std::int64_t>(capacity));
        const auto bytes = count * sizeof(void*);
        const auto checked = count > SIZE_MAX / sizeof(void*) ? SIZE_MAX : bytes;
        v->Vector = static_cast<void**>(v->IsAllocated
            ? (*reimpl::at<HeapAllocFn>(reimpl::Import::KERNEL32_HeapAlloc))(Game_Heap(), 0, bytes)
            : reimpl::call<void*>(0x140769c9c, checked));
        v->VectorMax = static_cast<std::int32_t>(static_cast<std::uint32_t>(capacity) & 0x7fffffffu);
        v->ActiveCount = 0;
    }
}
REIMPL_REPLACE(0x140139170, Reset_Pointer_Vector_Storage_CE);

void Terrain_Height_Bounds_CE(void* self,float* bounds){engine::graphics::Terrain_Height_Bounds(self,bounds);}
REIMPL_REPLACE(0x1401320d0, Terrain_Height_Bounds_CE);

float Terrain_Bilinear_Height_CE(void* self, float x, float y) { return engine::graphics::Terrain_Height(self,x,y); }

float* Subtract_Euler_Once_CE(const float* self, float* result, const float* other) {
    const float x = self[0] - other[0];
    float y = self[1] - other[1];
    float z = self[2] - other[2];
    result[0] = x; result[1] = y; result[2] = z;
    if (y >= 360.0f) y -= 360.0f;
    else if (0.0f >= y) y += 360.0f;
    result[1] = y;
    if (z >= 360.0f) result[2] = z - 360.0f;
    else if (0.0f > z) result[2] = z + 360.0f;
    return result;
}
REIMPL_REPLACE(0x14020b100, Subtract_Euler_Once_CE);

bool Ray_Box_Candidate_CE(void* self){return engine::graphics::Query_Box_Candidate(self);}

void SH_Irradiance_Matrices_CE(const float* coefficients, float* red, float* green, float* blue) {
    engine::graphics::SH_Irradiance_Matrices(coefficients,red,green,blue);
}
REIMPL_REPLACE(0x1402374a0, SH_Irradiance_Matrices_CE);

void Remove_From_Six_Render_Lists_CE(void* self, void* item) {
    if (!item) return;
    auto* owner = static_cast<RenderLists*>(self);
    for (auto& list : owner->Lists) {
        if (!list.Vector) continue;
        const auto count = list.ActiveCount;
        for (std::int32_t i = 0; i < count; ++i) {
            if (list.Vector[i] == item) {
                leaf::Move_Qword_Range_JK(&list, i, i + 1, (count - i) - 1);
                --list.ActiveCount;
                break;
            }
        }
    }
    static_cast<RenderItem*>(item)->Owner = nullptr;
}
REIMPL_REPLACE(0x14025c490, Remove_From_Six_Render_Lists_CE);
}
