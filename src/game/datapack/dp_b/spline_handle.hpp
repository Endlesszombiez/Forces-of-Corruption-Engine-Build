#pragma once
// SplineClass (vtable 0x140854ef8, 0xc8 bytes), not recovered yet. The data
// packs only hold it through a reference count: slot 0 is an add-ref, slot 1
// releases it and deletes it at zero (both in the original). Its constructor
// and point list helpers are called through reimpl::call. Points are 12-byte
// records; the list is the original DynamicVectorClass-style begin/end pair.
#include <cstdint>

#include "core/hook.hpp"
#include "game/statics/static_templates.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_lt/leaf_api_lt.hpp"
#include "game/leaf/leaf_ua/leaf_api_ua.hpp"
#include "game/leaf/leaf_xr/leaf_api_xr.hpp"

class SplineClass {
public:
    virtual void Add_Ref() = 0;   // slot 0 (0x1401f92b0)
    virtual void Release() = 0;   // slot 1 (0x1401f92c0)
};

// Size of the original SplineClass allocation.
constexpr std::size_t kSplineClassBytes = 0xc8;

// Original SplineClass constructor (0x14022fa30): returns the object.
inline SplineClass* Spline_Construct(void* memory) {
    return static_cast<SplineClass*>(leaf::Construct_Spline_LT(memory));
}

// Number of 12-byte points (0x14022fe40: size of the point vector at +0x10).
inline std::int64_t Spline_Point_Count(SplineClass* spline) {
    return statics::Vector_Size_Divided<0x10, 0xc>(reinterpret_cast<const std::uint8_t*>(spline));
}

// Copies point `index` into `point` (0x14022fd40).
inline void Spline_Get_Point(SplineClass* spline, void* point, std::int32_t index) {
    leaf::Copy_Vec3_At_Index(spline, point, static_cast<std::uint32_t>(index));
}

// Appends a 12-byte point (0x14022fc80).
inline void Spline_Add_Point(SplineClass* spline, const void* point) {
    leaf::Append_Triple_UA(spline, point);
}

// Post-load step the original runs after reading points (0x14022ffc0,
// recomputes the spline with 0x14 steps; body not recovered).
inline void Spline_Recompute(SplineClass* spline) {
    leaf::Sample_Cubic_Spline_XR(spline, 0x14, false);
}
