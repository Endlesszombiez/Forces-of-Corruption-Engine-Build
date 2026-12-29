#pragma once
#include <emmintrin.h>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace engine::animation {
// One row in four lanes. The translation component is (x+y)+(z+t).
// The other three end in +z. Preserve negative zero in those lanes.
template<class Matrix>
inline bool Packed_Product(const Matrix& parent,const Matrix& local,Matrix& out) noexcept {
    const auto a=_mm_loadu_ps(local.Row[0]);
    const auto b=_mm_loadu_ps(local.Row[1]);
    const auto c=_mm_loadu_ps(local.Row[2]);
    const auto last=_mm_castsi128_ps(_mm_set_epi32(-1,0,0,0));
    auto invalid=_mm_setzero_si128();
    const auto exponent=_mm_set1_epi32(0x7f800000);
    for (unsigned i=0;i<3;++i) {
        const auto p=_mm_loadu_ps(parent.Row[i]);
        const auto x=_mm_mul_ps(a,_mm_shuffle_ps(p,p,0));
        const auto y=_mm_mul_ps(b,_mm_shuffle_ps(p,p,0x55));
        const auto z=_mm_mul_ps(c,_mm_shuffle_ps(p,p,0xaa));
        const auto zt=_mm_add_ps(z,_mm_and_ps(last,p));
        const auto result=_mm_add_ps(_mm_add_ps(x,y),
            _mm_or_ps(_mm_and_ps(last,zt),_mm_andnot_ps(last,z)));
        _mm_storeu_ps(out.Row[i],result);
        // A nonfinite output can have operand-order-dependent NaN payloads.
        // Return it to the original scalar evaluator before publication.
        const auto bits=_mm_and_si128(_mm_castps_si128(result),exponent);
        invalid=_mm_or_si128(invalid,_mm_cmpeq_epi32(bits,exponent));
    }
    return !_mm_movemask_epi8(invalid);
}

// One short-lived sample per thread. Reentrant sampling and oversized
// skeletons use the caller's ordinary allocation. No pointers are retained.
template<class Matrix,std::size_t N=256>
class Sample_Lease {
    alignas(16) static inline thread_local Matrix data[N];
    static inline thread_local bool busy=false;
    Matrix* value=nullptr;
public:
    explicit Sample_Lease(std::size_t count) noexcept {
        if (count && count<=N && !busy) {
            busy=true;
            value=data;
        }
    }
    Sample_Lease(const Sample_Lease&)=delete;
    ~Sample_Lease() { if (value) busy=false; }
    Matrix* Get() const noexcept { return value; }
};
}
