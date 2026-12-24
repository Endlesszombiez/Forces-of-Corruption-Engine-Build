#include "leaf_api_cq.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_e/leaf_api_e.hpp"
#include "game/leaf/leaf_m/leaf_api_m.hpp"
#include <cstddef>
#include <cstdint>
#include <string>
#include <xmmintrin.h>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_tc/leaf_api_tc.hpp"
namespace {
struct RotatedBoneType { std::uint8_t Unknown00[0x1c0]; std::string BoneName; std::uint8_t Unknown1e0[0x2dc]; float Angle; };
static_assert(offsetof(RotatedBoneType,BoneName)==0x1c0);
static_assert(offsetof(RotatedBoneType,Angle)==0x4bc);
struct RotatedBone { std::uint8_t Unknown00[0x20]; RotatedBoneType* Type; };
static_assert(offsetof(RotatedBone,Type)==0x20);
struct Matrix3x4 { float Rows[3][4]; };
static_assert(sizeof(Matrix3x4)==0x30);
__declspec(noinline) float Divide(float left,float right) { return _mm_cvtss_f32(_mm_div_ss(_mm_set_ss(left),_mm_set_ss(right))); }
}
namespace leaf {
// Original name unknown. Name and angle are refreshed after model resolution,
// which can rebuild the object's rendering state.
void Apply_Named_Bone_Z_Rotation_CQ(void* self) {
    auto* object=static_cast<RotatedBone*>(self);
    auto* type=object->Type;
    if(!type || type->BoneName.empty()) return;
    auto* model=static_cast<void*>(leaf::Resolve_Model_Hierarchy_TC(self));
    if(!model) return;
    const auto bone=static_cast<std::int32_t>(leaf::Find_Owner_String_Index_RW(model,object->Type->BoneName.c_str()));
    if(bone<0) return;
    const float angle=object->Type->Angle;
    Matrix3x4 transform{{{1.0f,0.0f,0.0f,0.0f},{0.0f,1.0f,0.0f,0.0f},{0.0f,0.0f,1.0f,0.0f}}};
    // Native constant chain: float pi1408007dc *2(1408007d4) /360(1408007f4).
    const float radians=Divide(3.1415927410125732421875f*2.0f,360.0f)*angle;
    Rotate_Matrix_Z_BP(&transform,radians);
    Set_Bit1_Of_Byte_At(model,bone,1);
    Store_Record_And_Set_Flag20(model,bone,&transform);
}
REIMPL_REPLACE(0x140387e60,Apply_Named_Bone_Z_Rotation_CQ);
}
