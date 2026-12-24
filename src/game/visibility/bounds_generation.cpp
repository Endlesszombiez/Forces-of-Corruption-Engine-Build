#include "core/hook.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ap/leaf_api_ap.hpp"
#include "game/leaf/leaf_bj/leaf_api_bj.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_cq/leaf_api_cq.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_ls/leaf_api_ls.hpp"
#include "game/collision/collision_common.hpp"
#include "game/foundation/trigonometry.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/io/dynamic_vector.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstring>
namespace {
struct Geometry {std::uint8_t Pad[0x78];float X,Y;std::uint8_t Pad80[12];float Angle;std::uint8_t Pad90[0x208];void* Type;};
static_assert(offsetof(Geometry,Angle)==0x8c&&offsetof(Geometry,Type)==0x298);
struct Vec3 {float X,Y,Z;};
struct Bounds_Flag {std::uint8_t Pad[0x87];std::uint8_t Enabled;};
struct Bounds_Owner {std::uint8_t Pad[0x78];Vec3 Position;std::uint8_t Pad84[0x214];Bounds_Flag* Type;};
static_assert(offsetof(Bounds_Owner,Position)==0x78&&offsetof(Bounds_Owner,Type)==0x298);
struct Bounds_Block {float Values[16];};
void Append_Point(DynamicVectorClass<Vec3>* vector, const float* point) {
    const float x=point[0],y=point[1];
    const auto capacity=vector->VectorMax;
    if(vector->ActiveCount>=capacity) leaf::Resize_Vector3_Vector_CE(vector,capacity+std::max(capacity/10,10),false,true);
    const auto index=vector->ActiveCount;
    vector->ActiveCount=index+1;
    vector->Vector[index].X=x; vector->Vector[index].Y=y; vector->Vector[index].Z=0.0f;
}
}
namespace leaf {
void* Construct_Rotated_Bounds_KR(void* self,void* out) {
    auto* owner=static_cast<Geometry*>(self);
    void* type=owner->Type;
    float width,height;
    collision::Collision_Object_Dimensions(self,&width,&height);
    float angle=(0x1.921fb6p+1f);
    angle=angle * 2.0f;
    angle=angle / 360.0f;
    angle=angle*owner->Angle;
    std::uint32_t bits; std::memcpy(&bits,&angle,4);
    float sine=angle;
    if((bits&0x7f800000)>0x1d000000) sine=foundation::Sine(angle);
    float cosine=(bits&0x7f800000)>0x1d000000 ? foundation::Cosine(angle) : 1.0f;
    float first[2]={owner->X,owner->Y};
    float third[2]={cosine,sine};
    const auto sign=std::uint32_t{0x80000000u};
    std::uint32_t sineBits; std::memcpy(&sineBits,&sine,4); sineBits^=sign;
    float negative; std::memcpy(&negative,&sineBits,4);
    float fourth[2]={negative,cosine};
    const float x=tiny::Float_Field_Product<0x658,0x16c4>(type);
    const float y=tiny::Float_Field_Product<0x658,0x16c8>(type);
    first[1]=first[1]+(x*sine+cosine*y);
    first[0]=first[0]+(x*cosine+negative*y);
    float second[2]={width,height};
    Construct_Four_Pairs_BS(out,first,second,third,fourth);
    return out;
}
REIMPL_REPLACE(0x14038de80,leaf::Construct_Rotated_Bounds_KR);
std::int32_t Append_Rotated_Bounds_LS(void*,void* object,void* output) {
    if(!object) return 0;
    auto* p=static_cast<Bounds_Owner*>(object); auto* vector=static_cast<DynamicVectorClass<Vec3>*>(output);
    Append_Vector3_CQ(output,&p->Position);
    if(p->Type->Enabled==1) {
        // The original tests twice the packed capacity/ownership dword as signed.
        const auto doubled=static_cast<std::int32_t>(static_cast<std::uint32_t>(vector->VectorMax)*2);
        if(doubled<16) Resize_Vector3_Vector_CE(output,8,false,true);
        Bounds_Block bounds; Construct_Rotated_Bounds_KR(object,&bounds);
        float point[2]; float temporary[2];
        Affine2_Apply_Plus(&bounds,point); Append_Point(vector,point);
        Append_Point(vector,Affine2_Apply_Minus(&bounds,temporary));
        Append_Point(vector,Affine2_Apply_Negated_X(&bounds,temporary));
        Append_Point(vector,Affine2_Apply_Negated_XY(&bounds,temporary));
        Append_Point(vector,Transform_Scale_Offset_LS_Entry(&bounds,temporary));
        Append_Point(vector,static_cast<float*>(Line_Point_Reverse_LS_Entry(&bounds,temporary)));
        Append_Point(vector,static_cast<float*>(Box_Lower_Corner(&bounds,temporary)));
        Append_Point(vector,static_cast<float*>(Line_Point_LS_Entry(&bounds,temporary)));
    }
    return vector->ActiveCount;
}
REIMPL_REPLACE(0x14035dec0,leaf::Append_Rotated_Bounds_LS);
}
