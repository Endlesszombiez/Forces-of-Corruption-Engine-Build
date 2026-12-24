#include "game/foundation/trigonometry.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/render/model_hierarchy.hpp"
#include "game/leaf/leaf_cm/leaf_api_cm.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "core/hook.hpp"
#include <cstddef>
#include <cstring>
#include "game/statics/tiny_templates.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_nf/leaf_api_nf.hpp"
#include "game/leaf/leaf_ow/leaf_api_ow.hpp"
namespace {
struct BonePositionTypeCM {
    std::uint8_t Pad0[0x2368];
    float BoneOffset;
    std::uint8_t Pad236c[0x2390-0x236c];
    std::int32_t* Bones;
    std::int32_t BoneCount;
};
static_assert(offsetof(BonePositionTypeCM, BoneOffset)==0x2368);
static_assert(offsetof(BonePositionTypeCM, Bones)==0x2390);
static_assert(offsetof(BonePositionTypeCM, BoneCount)==0x2398);
struct ModelPositionObjectCM {
    std::uint8_t Pad0[0x78];
    float Position[3];
    std::uint8_t Pad84[0x210-0x84];
    void* BoneState;
    std::uint8_t Pad218[0x298-0x218];
    BonePositionTypeCM* Type;
    void* Render;
};
static_assert(offsetof(ModelPositionObjectCM, Position)==0x78);
static_assert(offsetof(ModelPositionObjectCM, BoneState)==0x210);
static_assert(offsetof(ModelPositionObjectCM, Type)==0x298);
static_assert(offsetof(ModelPositionObjectCM, Render)==0x2a0);
struct BoneIndexStateCM {
    std::uint8_t Pad0[0x30];
    std::int32_t BoneIndex;
};
static_assert(offsetof(BoneIndexStateCM, BoneIndex)==0x30);
struct BonePositionBehaviorCM {
    std::uint8_t Pad0[0x28];
    ModelPositionObjectCM* Owner;
};
static_assert(offsetof(BonePositionBehaviorCM, Owner)==0x28);
struct BoundsCM { float Center[3]; float Extents[3]; };
static_assert(sizeof(BoundsCM)==0x18);
static_assert(offsetof(BoundsCM, Extents)==0xc);
struct MatrixCM { float Row[3][4]; };
static_assert(sizeof(MatrixCM)==0x30);
}
namespace leaf {
// Original name unknown. The original uses model Z extent as the displacement.
void Offset_Endpoints_By_Model_Extent_CM(void*, void* first, void* second, float* first_point, float* second_point) {
    auto* a=static_cast<ModelPositionObjectCM*>(first);
    auto* b=static_cast<ModelPositionObjectCM*>(second);
    BoundsCM first_bounds,second_bounds;
    auto* first_model=reinterpret_cast<void*>(tiny::Get_Qword_Field<0x48>(a->Render));
    leaf::Update_Renderable_Bounds_OW(first_model,&first_bounds);
    auto* second_model=reinterpret_cast<void*>(tiny::Get_Qword_Field<0x48>(b->Render));
    leaf::Update_Renderable_Bounds_OW(second_model,&second_bounds);
    first_point[0]=a->Position[0];
    first_point[1]=a->Position[1];
    first_point[2]=a->Position[2];
    second_point[0]=b->Position[0];
    const float end_y=b->Position[1];
    float x=second_point[0];
    second_point[1]=end_y;
    float z=b->Position[2];
    float y=second_point[1];
    second_point[2]=z;
    y-=first_point[1];
    x-=first_point[0];
    z-=first_point[2];
    const float length=foundation::Square_Root(x*x+y*y+z*z);
    if (length>0.0f) {
        const float reciprocal=1.0f/length;
        x*=reciprocal;
        y*=reciprocal;
        z*=reciprocal;
    }
    const float shifted_x=x*first_bounds.Extents[2]+first_point[0];
    const float shifted_z=z*first_bounds.Extents[2]+first_point[2];
    const float shifted_y=y*first_bounds.Extents[2]+first_point[1];
    first_point[0]=shifted_x;
    first_point[2]=shifted_z;
    first_point[1]=shifted_y;
    const float shifted_end_y=second_point[1]-y*second_bounds.Extents[2];
    const float shifted_end_x=second_point[0]-x*second_bounds.Extents[2];
    second_point[1]=shifted_end_y;
    second_point[0]=shifted_end_x;
    second_point[2]=second_point[2]-z*second_bounds.Extents[2];
}
REIMPL_REPLACE(0x140569d50, Offset_Endpoints_By_Model_Extent_CM);
// Original name unknown. An invalid bone falls back to the object's position.
float* Get_Offset_Bone_Position_CM(void* object, float* result, void* target) {
    auto* self=static_cast<BonePositionBehaviorCM*>(object);
    auto* game_object=static_cast<ModelPositionObjectCM*>(target);
    auto* state=static_cast<BoneIndexStateCM*>(self->Owner->BoneState);
    if (!state || state->BoneIndex<0 || game_object->Type->BoneCount==0) {
        result[0]=game_object->Position[0];
        result[1]=game_object->Position[1];
        result[2]=game_object->Position[2];
        return result;
    }
    const auto bone=game_object->Type->Bones[state->BoneIndex];
    auto* model=game::Get_Hierarchy_Model(game_object->Render);
    MatrixCM transform;
    if (!static_cast<bool>(leaf::alHModel_Copy_Matrix_NF(model,bone,&transform))) {
        result[0]=game_object->Position[0];
        result[1]=game_object->Position[1];
        result[2]=game_object->Position[2];
        return result;
    }
    float position[3]={transform.Row[0][3],transform.Row[1][3],transform.Row[2][3]};
    if (game_object->Type->BoneOffset>0.0f) {
        float angles[3];
        Direction_To_Euler_BV(angles,game_object->Position,position);
        // pi*2/360, evaluated using the original single-precision constants
        // at1408007dc,1408007d4,1408007f4.
        const float radians=((3.1415927410125732f*2.0f)/360.0f)*angles[2];
        std::uint32_t bits;
        std::memcpy(&bits,&radians,sizeof(bits));
        const bool ordinary=(bits&0x7f800000u)>0x1d000000u;
        const float sine=ordinary ? foundation::Sine(radians) : radians;
        const float cosine=ordinary ? foundation::Cosine(radians) : 1.0f;
        const float offset=game_object->Type->BoneOffset;
        position[0]=position[0]+cosine*offset;
        position[1]=position[1]+sine*offset;
        position[2]=position[2]+offset*0.0f;
    }
    result[0]=position[0];
    result[1]=position[1];
    result[2]=position[2];
    return result;
}
REIMPL_REPLACE(0x140443a90, Get_Offset_Bone_Position_CM);
}
