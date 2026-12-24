#include "game/leaf/leaf_ec/leaf_api_ec.hpp"
#include "game/leaf/leaf_rv/leaf_api_rv.hpp"
#include <bit>
#include "modifier_reduction.hpp"
#include "modifier_functors.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/collision/modifier_services.hpp"
#include "game/leaf/leaf_lg/leaf_api_lg.hpp"
#include "game/leaf/leaf_ov/leaf_api_ov.hpp"
namespace {
using namespace engine::modifiers;
template<class F> F Slot(void* o,std::size_t n){return reinterpret_cast<F>((*static_cast<void***>(o))[n]);}
template<class T> Node<T>* Next(Node<T>* n) {
    if(!n->Right->Nil) { n=n->Right; while(!n->Left->Nil) n=n->Left; }
    else { auto* p=n->Parent; while(!p->Nil && n==p->Right) { n=p; p=p->Parent; } n=p; }
    return n;
}
template<class T> T Reduce(void* self,void* combine,void* compare) {
    auto* r=static_cast<Reduction<T>*>(self); bool first=true; T result=0;
    for(auto* n=r->Head->Left;n!=r->Head;n=Next(n)) {
        if(n->First==n->Last) continue;
        T value=n->First->Value;
        for(auto* entry=n->First;entry!=n->Last;++entry) {
            // GreaterThan<T> slot 0: 14033fa70/1403f3790; LessThan<float> 1404ad980 agrees.
            if(Slot<std::uint8_t(*)(void*,const T*,const T*)>(compare,0)(compare,&entry->Value,&value)==1) value=entry->Value;
        }
        if(first) { result=value; first=false; }
        // Plus<T> slot 0: float 14027f1f0 (XMM0), int 1402dc740 (EAX).
        else result=Slot<T(*)(void*,const T*,const T*)>(combine,0)(combine,&result,&value);
    }
    if(r->HasLower==1 && r->Lower>result) result=r->Lower;
    if(r->HasUpper==1 && !(r->Upper>result) && result!=r->Upper) result=r->Upper;
    return result;
}
}
namespace leaf {
bool MostExtreme_Float_Compare(void*, const float* first, const float* second) {
    float a = static_cast<float>(foundation::Absolute(static_cast<double>(*first)));
    float b = static_cast<float>(foundation::Absolute(static_cast<double>(*second)));
    if (b > a) return false;
    a = static_cast<float>(foundation::Absolute(static_cast<double>(*first)));
    b = static_cast<float>(foundation::Absolute(static_cast<double>(*second)));
    return a != b; // The unordered path returns true.
}
REIMPL_REPLACE(0x14035b0c0, leaf::MostExtreme_Float_Compare);
float Reduce_Float_Modifiers_OV(void* self,void* combine,void* compare) { return Reduce<float>(self,combine,compare); }
REIMPL_REPLACE(0x14033fb70,leaf::Reduce_Float_Modifiers_OV);
std::int32_t Reduce_Int_Modifiers_OV(void* self,void* combine,void* compare) { return Reduce<std::int32_t>(self,combine,compare); }
REIMPL_REPLACE(0x1403f7130,leaf::Reduce_Int_Modifiers_OV);
}
namespace {
std::uint8_t Extreme(void* self,const float* a,const float* b){return leaf::MostExtreme_Float_Compare(self,a,b);}
std::uint8_t Greater(void* self,const float* a,const float* b){return collision::Modifier_Float_Greater(self,a,b);}
const engine::modifiers::FloatCombine PlusTable[1]={collision::Modifier_Float_Plus};
const engine::modifiers::FloatCompare ExtremeTable[1]={Extreme},GreaterTable[1]={Greater};
}
namespace engine::modifiers {
void* Float_Plus_Table() noexcept { return const_cast<FloatCombine*>(PlusTable); }
void* Float_Greater_Table() noexcept { return const_cast<FloatCompare*>(GreaterTable); }
float Sum_Extremes(void* reduction){const auto* plus=PlusTable;const auto* compare=ExtremeTable;return leaf::Reduce_Float_Modifiers_OV(reduction,&plus,&compare);}
float Sum_Maxima(void* reduction){const auto* plus=PlusTable;const auto* compare=GreaterTable;return leaf::Reduce_Float_Modifiers_OV(reduction,&plus,&compare);}
}

namespace {
std::uint8_t GreaterInt(void* self,const std::int32_t* a,const std::int32_t* b) {
    return static_cast<std::uint8_t>(leaf_ec::GreaterThanInt_Is_Greater(self,a,b));
}
std::int32_t PlusInt(void* self,const std::int32_t* a,const std::int32_t* b) {
    return std::bit_cast<std::int32_t>(leaf::Add_Dword_Values_RV(self,
        reinterpret_cast<const std::uint32_t*>(a),reinterpret_cast<const std::uint32_t*>(b)));
}
using IntCombine=std::int32_t(*)(void*,const std::int32_t*,const std::int32_t*);
using IntCompare=std::uint8_t(*)(void*,const std::int32_t*,const std::int32_t*);
const IntCombine IntPlusTable[1]={PlusInt};
const IntCompare IntGreaterTable[1]={GreaterInt};
}
namespace engine::modifiers {
void* Int_Plus_Table() noexcept { return const_cast<IntCombine*>(IntPlusTable); }
void* Int_Greater_Table() noexcept { return const_cast<IntCompare*>(IntGreaterTable); }
}
