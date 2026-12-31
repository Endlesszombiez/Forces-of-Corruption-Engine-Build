// Standalone MSVC x64 /std:c++20 /O2 /EHsc /Isrc.
#include "game/gameobject/aim_query.hpp"
#include <bit>
#include <cstdio>
#include <cstdlib>
#include <limits>
#include <random>
using leaf::Search_Aim;
using Result=Search_Aim::Result;
static unsigned calls=0;
static void Check(bool value,int line) {
    if (value) return;
    std::fprintf(stderr,"Search aim failed at line %d\n",line);
    std::exit(1);
}
#define CHECK(x) Check((x),__LINE__)
// Fixture arithmetic follows the engine's uniform-scale inverse. The cache
// contract is independent of the function and is checked against fresh calls.
__declspec(noinline) void Invert(const float* m,float* out) {
    ++calls;
    float v[3][3]={{m[0],m[4],m[8]},{m[1],m[5],m[9]},{m[2],m[6],m[10]}};
    const float scale=(v[0][0]*v[0][0]+v[0][1]*v[0][1])+v[0][2]*v[0][2];
    if (!(0.0001f>scale-1.0f && 0.0001f>1.0f-scale)) {
        const float inverse=1.0f/scale;
        for (auto& row:v) for (auto& x:row) x*=inverse;
    }
    for (int r=0;r<3;++r) {
        for (int c=0;c<3;++c) out[r*4+c]=v[r][c];
        out[r*4+3]=((-m[3])*v[r][0]+v[r][1]*(-m[7]))+v[r][2]*(-m[11]);
    }
}
static Result Resolve(Search_Aim& search,const float (&matrix)[12]) {
    float actual[12],expected[12];
    const auto before=calls;
    const auto result=search.Resolve(matrix,actual,Invert);
    CHECK(calls-before==(result==Result::Miss || search.Verify ? 1u : 0u));
    Invert(matrix,expected);
    CHECK(result!=Result::Mismatch && !std::memcmp(actual,expected,sizeof actual));
    return result;
}
int main() {
    const auto controls=_mm_getcsr();
    for (const bool verify:{false,true}) {
        float base[12]={.3f,.4f,0,17,-.4f,.3f,0,-2,0,0,.5f,900};
        Search_Aim outer(verify);
        CHECK(Resolve(outer,base)==Result::Miss);
        CHECK(Resolve(outer,base)==Result::Hit);
        // Another address with the same bits is still the same input.
        float copy[12];
        std::memcpy(copy,base,sizeof copy);
        CHECK(Resolve(outer,copy)==Result::Hit);
        // One changed bit in any input must miss, and so must changing it back.
        for (unsigned i=0;i<12;++i) {
            copy[i]=std::bit_cast<float>(std::bit_cast<std::uint32_t>(copy[i])^1u);
            CHECK(Resolve(outer,copy)==Result::Miss);
            CHECK(Resolve(outer,copy)==Result::Hit);
            copy[i]=base[i];
            CHECK(Resolve(outer,copy)==Result::Miss);
        }
        // Signed zero compares equal as a float, but it is a different key.
        copy[2]=-0.f;
        CHECK(Resolve(outer,copy)==Result::Miss);
        // NaN never compares equal as a float, but its bits can repeat.
        for (const float special:{std::numeric_limits<float>::quiet_NaN(),std::numeric_limits<float>::infinity()}) {
            copy[7]=special;
            CHECK(Resolve(outer,copy)==Result::Miss);
            CHECK(Resolve(outer,copy)==Result::Hit);
        }
        // Rounding, FTZ and DAZ belong to the key. Sticky status does not.
        CHECK(Resolve(outer,base)==Result::Miss);
        for (const unsigned change:{0x2000u,0x4000u,0x6000u,0x8000u,0x40u}) {
            _mm_setcsr(controls^change);
            const auto changed=Resolve(outer,base);
            const auto repeated=Resolve(outer,base);
            _mm_setcsr(controls);
            const auto restored=Resolve(outer,base);
            CHECK(changed==Result::Miss && repeated==Result::Hit && restored==Result::Miss);
        }
        _mm_setcsr(controls^0x3fu);
        const auto status=Resolve(outer,base);
        _mm_setcsr(controls);
        CHECK(status==Result::Hit);
        // A nested search neither sees nor replaces the outer entry.
        {
            Search_Aim inner(verify);
            CHECK(Resolve(inner,base)==Result::Miss);
            CHECK(Resolve(inner,copy)==Result::Miss);
        }
        CHECK(Resolve(outer,base)==Result::Hit);
    }
    // A damaged entry must be reported, not returned, by verification.
    float matrix[12]={1,0,0,1,0,1,0,2,0,0,1,3},inverse[12];
    Search_Aim checked(true);
    CHECK(checked.Resolve(matrix,inverse,Invert)==Result::Miss);
    checked.Inverse[5]=std::bit_cast<float>(std::bit_cast<std::uint32_t>(checked.Inverse[5])^1u);
    CHECK(checked.Resolve(matrix,inverse,Invert)==Result::Mismatch);
    // Moving poses with repeats, compared with a fresh inverse every time.
    std::mt19937 rng(9317);
    std::uniform_real_distribution<float> value(-2000,2000);
    Search_Aim search;
    unsigned hits=0,misses=0;
    float moving[12]{};
    for (unsigned i=0;i<1000000;++i) {
        if (i%7==0) for (auto& x:moving) x=value(rng);
        if (Resolve(search,moving)==Result::Hit) ++hits; else ++misses;
    }
    CHECK(misses==142858 && hits==857142);
    std::printf("Search inverses hits=%u misses=%u\n",hits,misses);
}
