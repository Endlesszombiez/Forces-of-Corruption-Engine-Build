#include "trigonometry.hpp"
#include "math_runtime.hpp"
#include "core/hook.hpp"
#include <intrin.h>
#include <atomic>
#include "trigonometry_data.hpp"
#include <cmath>
#include <cstring>
#include <emmintrin.h>
namespace foundation {
namespace {
struct FloatAngleReduction {double remainder,tail;std::uint32_t quadrant;};
FloatAngleReduction reduce_float_angle_scalar(double) noexcept;
FloatAngleReduction reduce_angle_fused_large(double) noexcept;

std::int32_t truncate_to_int32(double value) noexcept {
#if defined(__GNUC__) || defined(__clang__)
    std::int32_t result;__asm__("cvttsd2si %1, %0" : "=r"(result) : "x"(value));return result;
#else
    return _mm_cvttsd_si32(_mm_set_sd(value));
#endif
}
double fused(double left,double right,double addend) noexcept {
#if defined(__GNUC__) || defined(__clang__)
    __asm__("vfmadd231sd %2, %1, %0" : "+x"(addend) : "x"(left), "x"(right));return addend;
#else
    return std::fma(left,right,addend);
#endif
}
std::uint64_t bits(double value) noexcept {std::uint64_t word;std::memcpy(&word,&value,8);return word;}
double number(std::uint64_t word) noexcept {double value;std::memcpy(&value,&word,8);return value;}
std::uint32_t float_bits(float value) noexcept {std::uint32_t word;std::memcpy(&word,&value,4);return word;}
float float_number(std::uint32_t word) noexcept {float value;std::memcpy(&value,&word,4);return value;}
double negate(double value) noexcept {return number(bits(value)^UINT64_C(0x8000000000000000));}
std::uint64_t read_table(std::size_t offset) noexcept {std::uint64_t word;std::memcpy(&word,trigonometry_data::two_over_pi+offset,8);return word;}
struct Product {std::uint64_t low,high;};
Product multiply_wide(std::uint64_t left,std::uint64_t right) noexcept {
    const auto a=left&UINT32_MAX,b=left>>32,c=right&UINT32_MAX,d=right>>32;
    const auto ac=a*c,ad=a*d,bc=b*c,bd=b*d;
    const auto middle=(ac>>32)+(ad&UINT32_MAX)+(bc&UINT32_MAX);
    return {(middle<<32)|(ac&UINT32_MAX),bd+(ad>>32)+(bc>>32)+(middle>>32)};
}
unsigned highest_bit(std::uint64_t word) noexcept {unsigned result=0;while(word>>1){word>>=1;++result;}return result;}
struct ReducedFraction {double head,tail;std::uint32_t quadrant;};
ReducedFraction fraction(double input,bool tail_required) noexcept {
    const auto raw=bits(input);const auto exponent=std::int64_t(raw>>52)-0x3ff;
    const auto offset=std::size_t(0x86-(std::uint64_t(exponent)>>3));
    const auto significand=(raw&UINT64_C(0x000fffffffffffff))|UINT64_C(0x0010000000000000);
    auto first=multiply_wide(read_table(offset),significand);
    auto second=multiply_wide(read_table(offset+8),significand);
    auto third=multiply_wide(read_table(offset+16),significand);
    auto low=first.low;auto middle=second.low+first.high;
    auto high=second.high+std::uint64_t(middle<second.low)+third.low;
    const auto exponent_low=unsigned(exponent)&7U;const auto shift=54U-exponent_low;
    const auto carry=unsigned((high>>(shift-1))&1U);const auto quadrant=std::uint32_t((high>>shift)+carry)&3U;
    std::uint64_t sign=0;if(carry){high=~high;middle=~middle;low=~low;sign=UINT64_C(0x8000000000000000);}
    high=(high<<(exponent_low+10))>>(exponent_low+10);
    auto power=std::int64_t(exponent_low)-54;
    if(high==0){high=middle;middle=low;low=0;power-=64;}
    const auto lead=highest_bit(high);power+=lead;
    const auto normalization=std::int32_t(lead)-52;
    if(normalization>0){
        if(tail_required)middle=(middle>>normalization)|(high<<(64-normalization));
        high>>=normalization;
    }else if(normalization<0){const auto amount=unsigned(-normalization);
        high=(high<<amount)|(middle>>(64-amount));
        if(tail_required)middle=(middle<<amount)|(low>>(64-amount));
    }
    const auto head=number((high&~UINT64_C(0x0010000000000000))|sign|(std::uint64_t(power+0x3ff)<<52));
    double tail=0.0;
    if(tail_required){
        // All supported reducer inputs have a nonzero residual limb. Original
        // BSR behavior on invalid inputs with a zero limb is not redefined.
        const auto amount=64U-highest_bit(middle);
        const auto mantissa=(middle<<(amount&63U))>>12;
        tail=number(mantissa|sign|(std::uint64_t(power+0x3ff-std::int64_t(amount+52))<<52));
    }
    return {head,tail,quadrant};
}
double scalar_sine_polynomial(double value) noexcept {
    const auto square=value*value;const auto fourth=square*square;const auto cube=value*square;
    auto upper=trigonometry_data::s3*square;upper+=trigonometry_data::s2;upper*=fourth;
    auto lower=trigonometry_data::s1*square;lower+=trigonometry_data::s0;upper+=lower;upper*=cube;
    return value+upper;
}
double scalar_cosine_polynomial(double value) noexcept {
    const auto square=value*value;const auto fourth=square*square;
    auto upper=trigonometry_data::c3*square;upper+=trigonometry_data::c2;upper*=fourth;
    auto lower=trigonometry_data::c1*square;lower+=trigonometry_data::c0;upper+=lower;upper*=fourth;
    auto initial=-0.5*square;initial+=1.0;return initial+upper;
}
double fused_sine_polynomial(double value) noexcept {
    const auto square=value*value;
    auto polynomial=fused(square,trigonometry_data::s3,trigonometry_data::s2);
    polynomial=fused(polynomial,square,trigonometry_data::s1);
    polynomial=fused(polynomial,square,trigonometry_data::s0);
    return fused(polynomial,value*square,value);
}
double fused_cosine_polynomial(double value,bool fused_initial) noexcept {
    const auto square=value*value;
    const auto initial=fused_initial?fused(square,-0.5,1.0):1.0-square*0.5;
    auto polynomial=fused(square,trigonometry_data::c3,trigonometry_data::c2);
    polynomial=fused(polynomial,square,trigonometry_data::c1);
    polynomial=fused(polynomial,square,trigonometry_data::c0);
    return fused(polynomial,square*square,initial);
}
struct ModerateReduction {double value;std::uint32_t quadrant;unsigned initial_exponent;};
ModerateReduction moderate_scalar(double angle) noexcept {
    const auto scaled=angle*trigonometry_data::inverse_pio2+0.5;
    const auto quadrant=std::uint32_t(truncate_to_int32(scaled));
    const auto n=static_cast<double>(std::int32_t(quadrant));
    const auto first=angle-n*trigonometry_data::pio2_high;
    auto remainder=first-n*trigonometry_data::pio2_tail;
    const auto initial_exponent=unsigned((bits(remainder)<<1)>>53);
    if(std::int64_t(bits(angle)>>52)-initial_exponent>15){
        const auto product=n*trigonometry_data::pio2_second;
        const auto corrected=first-product;
        auto error=first-corrected;error-=product;
        const auto tail=n*trigonometry_data::pio2_second_tail-error;
        remainder=corrected-tail;
    }
    return {remainder,quadrant,initial_exponent};
}
ModerateReduction moderate_fused(double angle) noexcept {
    const auto n=static_cast<double>(truncate_to_int32(fused(angle,trigonometry_data::inverse_pio2,0.5)));
    const auto first=fused(-n,trigonometry_data::pio2_high,angle);
    const auto remainder=first-n*trigonometry_data::pio2_tail;
    return {remainder,std::uint32_t(std::int32_t(n))&3U,0};
}
double reduced_scalar_polynomial(const ModerateReduction& reduction,bool sine) noexcept {
    const auto value=reduction.value;const auto sine_branch=bool(reduction.quadrant&1U)!=sine;
    if(reduction.initial_exponent<0x3f2){
        if(reduction.initial_exponent<=0x3de)return sine_branch?value:1.0;
        const auto square=value*value;
        if(sine_branch){auto product=trigonometry_data::one_sixth*value;product*=square;return value-product;}
        return 1.0-square*0.5;
    }
    return sine_branch?scalar_sine_polynomial(value):scalar_cosine_polynomial(value);
}
FloatAngleReduction reduce_float_angle_scalar(double positive_angle) noexcept {
    const auto result=fraction(positive_angle,false);return {result.head*trigonometry_data::pio2,0.0,result.quadrant};
}
double reduce_float_sine_angle_scalar(double positive_angle,double& output,std::uint32_t& quadrant) noexcept {
    const auto result=reduce_float_angle_scalar(positive_angle);quadrant=result.quadrant;output=result.remainder;return result.remainder;
}
FloatAngleReduction reduce_angle_fused_large(double positive_angle) noexcept {
    const auto result=fraction(positive_angle,true);const auto truncated=number(bits(result.head)&UINT64_C(0xfffffffff8000000));
    const auto remainder=result.head-truncated;const auto product=result.head*trigonometry_data::pio2;
    auto correction=truncated*trigonometry_data::pio2_split_high-product;
    correction=fused(remainder,trigonometry_data::pio2_split_high,correction);
    correction=fused(truncated,trigonometry_data::pio2_split_middle,correction);
    correction=fused(remainder,trigonometry_data::pio2_split_middle,correction);
    auto tail=result.tail*trigonometry_data::pio2;tail=fused(result.head,trigonometry_data::pio2_split_low,tail);correction+=tail;
    const auto angle=product+correction;const auto residual=(product-angle)+correction;
    return {angle,residual,result.quadrant};
}
// The original shared special handler discards the CRT's returned scalar.
float trigonometry_special_float(float value,bool cosine) {
 const auto raw=float_bits(value);
 if(raw&0x7fffffU)return float_number(raw|0x400000U);
 float (*const volatile native_cosine)(float)=&::cosf;
 float (*const volatile native_sine)(float)=&::sinf;
 if(cosine)native_cosine(value);else native_sine(value);
 return float_number(0xffc00000U);
}
float cosine_float(float value,bool fused_mode) {
    const auto raw=float_bits(value);if((raw&0x7f800000U)==0x7f800000U)return trigonometry_special_float(value,true);
    const auto input=static_cast<double>(value);const auto angle=Absolute(input);const auto magnitude=bits(angle);
    if(magnitude<=UINT64_C(0x3fe921fb54442d18)){
        if(!fused_mode)return static_cast<float>(scalar_cosine_polynomial(input));
        if(magnitude<UINT64_C(0x3f20000000000000))return 1.0f;
        if(magnitude<UINT64_C(0x3f80000000000000))return static_cast<float>(fused(-(input*0.5),input,1.0));
        return static_cast<float>(fused_cosine_polynomial(input,false));
    }
    std::uint32_t quadrant;double result;
    if(fused_mode){
        const auto reduction=magnitude<UINT64_C(0x41e921fb60000000)?[&](){const auto r=moderate_fused(angle);return FloatAngleReduction{r.value,0.0,r.quadrant};}():reduce_angle_fused_large(angle);
        quadrant=reduction.quadrant;result=(quadrant&1)?fused_sine_polynomial(reduction.remainder):fused_cosine_polynomial(reduction.remainder,false);
        if(((quadrant+1)>>1)&1U)result=negate(result);
    }else{
        if(magnitude<UINT64_C(0x411e848000000000)){auto reduction=moderate_scalar(angle);quadrant=reduction.quadrant;result=reduced_scalar_polynomial(reduction,false);}
        else{const auto reduction=reduce_float_angle_scalar(angle);quadrant=reduction.quadrant;result=(quadrant&1)?scalar_sine_polynomial(reduction.remainder):scalar_cosine_polynomial(reduction.remainder);}
        if((quadrant+1)&2U)result=0.0-result;
    }
    return static_cast<float>(result);
}
float sine_float(float value,bool fused_mode) {
    const auto raw=float_bits(value);if((raw&0x7f800000U)==0x7f800000U)return trigonometry_special_float(value,false);
    const auto input=static_cast<double>(value);const auto angle=Absolute(input);const auto magnitude=bits(angle);
    if(magnitude<=UINT64_C(0x3fe921fb54442d18)){
        if(magnitude<UINT64_C(0x3f20000000000000))return value;
        if(magnitude<UINT64_C(0x3f80000000000000)){
            auto cube=input*input;cube*=input;
            return static_cast<float>(fused_mode?fused(-cube,trigonometry_data::one_sixth,input):input-cube*trigonometry_data::one_sixth);
        }
        return static_cast<float>(fused_mode?fused_sine_polynomial(input):scalar_sine_polynomial(input));
    }
    std::uint32_t quadrant;double result;
    if(fused_mode){
        const auto reduction=magnitude<UINT64_C(0x4170008ac0000000)?[&](){const auto r=moderate_fused(angle);return FloatAngleReduction{r.value,0.0,r.quadrant};}():reduce_float_angle_scalar(angle);
        quadrant=reduction.quadrant;result=(quadrant&1)?fused_cosine_polynomial(reduction.remainder,true):fused_sine_polynomial(reduction.remainder);
        if(bool(raw&0x80000000U)!=bool(quadrant&2U))result=negate(result);
    }else{
        if(magnitude<UINT64_C(0x411e848000000000)){auto reduction=moderate_scalar(angle);quadrant=reduction.quadrant;result=reduced_scalar_polynomial(reduction,true);}
        else{double output;result=reduce_float_sine_angle_scalar(angle,output,quadrant);result=(quadrant&1)?scalar_cosine_polynomial(result):scalar_sine_polynomial(result);}
        if(bool(raw&0x80000000U)!=bool(quadrant&2U))result=0.0-result;
    }
    return static_cast<float>(result);
}
bool Detect_Fused_Trigonometry() noexcept {
 int cpu[4]{};__cpuid(cpu,1);
 constexpr unsigned required=(1u<<12)|(1u<<27)|(1u<<28);
 return (static_cast<unsigned>(cpu[2])&required)==required&&(_xgetbv(0)&6)==6;
}
std::atomic<bool>& Fused_Mode() noexcept {static std::atomic<bool> enabled{Fused_Trigonometry_Available()};return enabled;}
} // namespace
bool Fused_Trigonometry_Available() noexcept {static const bool available=Detect_Fused_Trigonometry();return available;}
bool Fused_Trigonometry_Enabled() noexcept {return Fused_Mode().load(std::memory_order_relaxed);}
bool Set_Fused_Trigonometry(bool enabled) noexcept {
 if(enabled&&!Fused_Trigonometry_Available())return false;
 Fused_Mode().store(enabled,std::memory_order_relaxed);return true;
}
float Degrees_To_Radians(float degrees) noexcept {
 // Volatile native loads retain the original runtime MULSS/DIVSS/MULSS sequence.
 // Folding the conversion factor would change directed rounding and status flags.
 static const volatile float pi=3.1415927410125732421875f;
 static const volatile float two=2.0f;
 static const volatile float circle=360.0f;
 const auto product=_mm_mul_ss(_mm_set_ss(pi),_mm_set_ss(two));
 const auto factor=_mm_div_ss(product,_mm_set_ss(circle));
 return _mm_cvtss_f32(_mm_mul_ss(factor,_mm_set_ss(degrees)));
}
float Cosine(float value){return cosine_float(value,Fused_Trigonometry_Enabled());}
float Sine(float value){return sine_float(value,Fused_Trigonometry_Enabled());}
} // namespace foundation
REIMPL_REPLACE(0x140776150,foundation::Cosine);
REIMPL_REPLACE(0x140776650,foundation::Sine);
