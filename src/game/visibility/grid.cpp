#include "grid.hpp"
#include "game/leaf/leaf_th/leaf_api_th.hpp"
#include "game/leaf/leaf_jm/leaf_api_jm.hpp"
#include "game/leaf/leaf_sr/leaf_api_sr.hpp"
#include "game/leaf/leaf_jk/leaf_api_jk.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_tz/leaf_api_tz.hpp"
#include "core/hook.hpp"
#include <cstring>
#include <stdexcept>
#include <xmmintrin.h>
namespace engine::visibility {
void Widen_Extent_At(game_stl::Vector<Span>* extents, std::int32_t index, std::int32_t value) {
    const auto count = extents->First?static_cast<std::int32_t>(extents->Last-extents->First):0;
    if (index < 0 || index >= count) return;
    Span* extent = &extents->First[index];
    if (value < extent->First) extent->First = value;
    if (value > extent->Last) extent->Last = value;
}

void Widen_Diamond_Extents(void* values, std::int32_t p2, std::int32_t p3,
                           std::int32_t p4, std::int32_t p5, std::int32_t p6) {
    auto* extents=static_cast<game_stl::Vector<Span>*>(values);
    const std::int32_t row = Sub(p4,p2);
    Widen_Extent_At(extents, Add(row,p6), Add(p3,p5));
    Widen_Extent_At(extents, Add(row,p5), Add(p3,p6));
    Widen_Extent_At(extents, Sub(row,p5), Add(p3,p6));
    Widen_Extent_At(extents, Sub(row,p6), Add(p3,p5));
    Widen_Extent_At(extents, Sub(row,p6), Sub(p3,p5));
    Widen_Extent_At(extents, Sub(row,p5), Sub(p3,p6));
    Widen_Extent_At(extents, Add(row,p5), Sub(p3,p6));
    Widen_Extent_At(extents, Add(row,p6), Sub(p3,p5));
}

REIMPL_REPLACE(0x1404c0b50, Widen_Diamond_Extents);
void Call_Ordered_Float_Pair(void* first, void* second, float p3, float p4,
                             std::uint64_t fifth) {
    // When p3 > p4 the original makes an extra call with p3 first; the call
    // with p4 always follows, its second flag true unless p3 > p4.
    bool second_flag = true;
    if (p3 > p4) {
        leaf::Collect_Grid_Circle_TH(first, reinterpret_cast<const float *>(second), p3, reinterpret_cast<void *>(fifth), false, true, false, true);
        second_flag = false;
    }
    leaf::Collect_Grid_Circle_TH(first, reinterpret_cast<const float *>(second), p4, reinterpret_cast<void *>(fifth), false, second_flag, true, true);
}
REIMPL_REPLACE(0x1404c0ec0, Call_Ordered_Float_Pair);
void Forward_Range_Query_With_Defaults(void* first, void* second, float third, void* fourth) {
    leaf::Collect_Grid_Circle_TH(first, static_cast<const float*>(second), third, fourth,
        std::uint8_t{0}, std::uint8_t{1}, std::uint8_t{1}, std::uint8_t{0});
}
REIMPL_REPLACE(0x1404c0b20,Forward_Range_Query_With_Defaults);
void Clear_Table_At_Indices(void* self,void* range){
    auto& grid=*static_cast<Grid*>(self);auto& indices=*static_cast<Indices*>(range);
    for(auto* index=reinterpret_cast<std::int32_t*>(indices.First);index!=reinterpret_cast<std::int32_t*>(indices.Last);++index)grid.Uses[*index]=0;
}
REIMPL_REPLACE(0x1404c0d90,Clear_Table_At_Indices);
}
namespace leaf {
using namespace engine::visibility;
using I32=std::int32_t;using U32=std::uint32_t;using U64=std::uint64_t;using Byte=std::uint8_t;
namespace {I32 Clamp(I32 x,I32 max){return x<0?0:(x>max?max:x);}}
void Collect_Grid_Circle_TH(void* self,const float* center,float radius,void* output,Byte mark,Byte includeClear,Byte includeBlocked,Byte apply) {
    auto* s=static_cast<Grid*>(self); auto* out=static_cast<game_stl::Vector<U32>*>(output);
    // .rdata 0x14080350c and 0x1408007c0.
    float x=s->Left+0.001f;
    if(!(x>center[0])) { float hi=s->Right-0.001f; x=hi<center[0]?hi:center[0]; }
    float y=s->Bottom+0.001f;
    if(!(y>center[1])) { float hi=s->Top-0.001f; y=hi<center[1]?hi:center[1]; }
    I32 cx=_mm_cvttss_si32(_mm_set_ss((x-s->Left)/s->CellWidth));
    I32 r=_mm_cvttss_si32(_mm_set_ss(radius/s->CellWidth+0.5f));
    I32 cy=_mm_cvttss_si32(_mm_set_ss((s->Top-y)/s->CellHeight));
    I32 base=Sub(cy,r), lo=Clamp(base,Sub(s->Rows,1)), hi=Clamp(Add(cy,r),Sub(s->Rows,1)), count=Add(Sub(hi,lo),1);
    game_stl::Vector<Span> spans{};
    struct Scratch {game_stl::Vector<Span>& Value;~Scratch(){if(Value.First)game_stl::Free_Storage(&Value);}} scratch{spans};
    if(count) Grow_Pair_Vector_SR(&spans,static_cast<U64>(static_cast<std::int64_t>(count)));
    for(I32 i=0;i<count;++i) { spans.First[i].First=Sub(s->Columns,1); spans.First[i].Last=0; }
    auto plot=[&](I32 dx,I32 dy) { Widen_Diamond_Extents(&spans,base,cx,cy,dx,dy); };
    I32 delta=Sub(1,r), negativeStep=Sub(5,Mul(2,r)), positiveStep=3, dx=0;
    plot(0,r);
    if(r>0) do {
        bool nonnegative=delta>=0; if(nonnegative) r=Sub(r,1); dx=Add(dx,1); plot(dx,r);
        I32 add=nonnegative?negativeStep:positiveStep; positiveStep=Add(positiveStep,2);
        negativeStep=Add(negativeStep,nonnegative?4:2); delta=Add(delta,add);
    } while(r>dx);
    U64 reserve=static_cast<U64>(static_cast<std::int64_t>(Mul(count,count)));
    if(reserve>(out->First?static_cast<U64>(out->End-out->First):0)) { if(reserve>0x3fffffffffffffff) throw std::length_error("Grid output size exceeded"); Reallocate_Exactly_Dwords_JK(out,reserve); }
    for(I32 row=lo;row<=hi;row=Add(row,1)) {
        auto span=spans.First[Sub(row,lo)]; I32 columns=s->Columns;
        I32 first=Add(Mul(columns,Clamp(row,Sub(s->Rows,1))),Clamp(span.First,Sub(columns,1)));
        I32 last=Add(Mul(columns,Clamp(row,Sub(s->Rows,1))),Clamp(span.Last,Sub(columns,1)));
        if(apply==1 && mark) std::memset(s->Codes+first,0xff,static_cast<U64>(static_cast<std::int64_t>(Add(Sub(last,first),1))));
        else for(I32 cell=first;cell<=last;cell=Add(cell,1)) {
            if(s->Mask && s->Mask[cell]?includeBlocked:includeClear) {
                if(apply==1) Record_Index_Code_JM(s,cell);
                U32 value=static_cast<U32>(cell);
                if(out->Last==out->End) Insert_Dword_Reallocate_TA(out,out->Last,&value); else *out->Last++=value;
            }
        }
    }

}
REIMPL_REPLACE(0x1404c1000,leaf::Collect_Grid_Circle_TH);
void Mark_Grid_Circle_TZ(void* self,const float* center,float radius) {
 game_stl::Vector<std::uint32_t> output{}; struct Scratch {game_stl::Vector<std::uint32_t>& Value;~Scratch(){if(Value.First)game_stl::Free_Storage(&Value);}} scratch{output};
 Collect_Grid_Circle_TH(self,center,radius,&output,1,1,1,1);

}
REIMPL_REPLACE(0x1404c18f0,leaf::Mark_Grid_Circle_TZ);
}
