#include "leaf_api_cq.hpp"
#include "core/hook.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include <bit>
#include <cstddef>
#include <cstdint>
namespace leaf { void* Tail_To_1403973b0_If_Nonnull(void* unused,void* object); } // 0x1402f6270
namespace {
struct RelatedObject { std::uint8_t Unknown00[0x2b0]; void* Parent; };
static_assert(offsetof(RelatedObject,Parent)==0x2b0);
std::int32_t Increment(std::int32_t x) { return std::bit_cast<std::int32_t>(std::uint32_t(x)+1U); }
}
namespace leaf {
// Original name unknown. The return counts shared parents, even when their
// resolved base differs. Reaching a positive append limit instead returns zero.
std::int32_t Collect_Same_Parent_And_Base_CQ(void* self,void* output,void* object,void* source,std::int32_t limit) {
    auto* input=static_cast<RelatedObject*>(object);
    auto* parent=input->Parent;
    auto* base=Tail_To_1403973b0_If_Nonnull(self,object);
    auto* list=static_cast<DynamicVectorClass<RelatedObject*>*>(source);
    auto* result=static_cast<DynamicVectorClass<RelatedObject*>*>(output);
    std::int32_t parent_count=0,added=0;
    for(std::int32_t i=0;i<list->ActiveCount;i=Increment(i)) {
        auto* current=list->Vector[i];
        if(current->Parent!=parent) continue;
        if(Tail_To_1403973b0_If_Nonnull(self,current)==base) {
            auto count=result->ActiveCount;
            const auto capacity=result->VectorMax;
            if(count>=capacity) {
                auto growth=capacity/10;
                if(growth<10) growth=10;
                Resize_Pointer_Vector_BV(result,std::uint32_t(capacity)+std::uint32_t(growth),0,1);
                count=result->ActiveCount;
            }
            added=Increment(added);
            result->Vector[count]=current;
            result->ActiveCount=Increment(result->ActiveCount);
            if(limit>0 && added==limit) return 0;
        }
        parent_count=Increment(parent_count);
    }
    return parent_count;
}
REIMPL_REPLACE(0x1403cfe70,Collect_Same_Parent_And_Base_CQ);
}
