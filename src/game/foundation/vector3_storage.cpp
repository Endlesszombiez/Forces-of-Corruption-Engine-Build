#include "core/hook.hpp"
#include "game/foundation/trivial_vector_storage.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_cq/leaf_api_cq.hpp"
#include <bit>
namespace {struct Vector3Bits {std::uint32_t X,Y,Z;};static_assert(sizeof(Vector3Bits)==12);}
namespace leaf {
void Resize_Vector3_Vector_CE(void* self,std::int32_t capacity,bool set_count,bool copy_old){
    foundation::resize_trivial_vector(static_cast<DynamicVectorClass<Vector3Bits>*>(self),
        static_cast<std::uint32_t>(capacity),set_count,copy_old);
}
REIMPL_REPLACE(0x14019f6a0, Resize_Vector3_Vector_CE);
bool Append_Vector3_CQ(void* self,const void* value) {
    auto* vector=static_cast<DynamicVectorClass<Vector3Bits>*>(self);
    const auto* point=static_cast<const Vector3Bits*>(value);
    auto count=vector->ActiveCount;
    const auto capacity=vector->VectorMax;
    if(count>=capacity) {
        const auto step=capacity/10<10 ? 10 : capacity/10;
        Resize_Vector3_Vector_CE(vector,std::bit_cast<std::int32_t>(std::uint32_t(capacity)+std::uint32_t(step)),false,true);
        count=vector->ActiveCount;
    }
    auto* values=vector->Vector;
    vector->ActiveCount=std::bit_cast<std::int32_t>(std::uint32_t(count)+1U);
    values[count].X=point->X; values[count].Y=point->Y; values[count].Z=point->Z;
    return true;
}
REIMPL_REPLACE(0x14035b2f0,Append_Vector3_CQ);
}
namespace leaf { void Resize_Vector3_Vector_CE_Entry(void* self, std::int32_t capacity, bool set_count, bool copy_old) { Resize_Vector3_Vector_CE(self, capacity, set_count, copy_old); } }  // 0x14019f6a0
