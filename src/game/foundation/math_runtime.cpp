#include "math_runtime.hpp"
#include "core/hook.hpp"
#include <bit>
#include <cmath>
#include <cstdint>
#include <xmmintrin.h>
#include <emmintrin.h>
namespace foundation {
namespace {
// An indirect call prevents intrinsic expansion from dropping CRT domain reporting.
// This is the linked native CRT's sqrtf, never an original-image function pointer.
float (*const volatile Native_Square_Root)(float)=&::sqrtf;
double (*const volatile Native_Square_Root_Double)(double)=&::sqrt;
float (*const volatile Native_Arc_Cosine)(float)=&::acosf;
constexpr float arc_float(std::uint32_t bits) noexcept {return std::bit_cast<float>(bits);}
constexpr double arc_double(std::uint64_t bits) noexcept {return std::bit_cast<double>(bits);}
inline float arc_add(float a,float b) noexcept {return _mm_cvtss_f32(_mm_add_ss(_mm_set_ss(a),_mm_set_ss(b)));}
inline float arc_sub(float a,float b) noexcept {return _mm_cvtss_f32(_mm_sub_ss(_mm_set_ss(a),_mm_set_ss(b)));}
inline float arc_mul(float a,float b) noexcept {return _mm_cvtss_f32(_mm_mul_ss(_mm_set_ss(a),_mm_set_ss(b)));}
inline float arc_div(float a,float b) noexcept {return _mm_cvtss_f32(_mm_div_ss(_mm_set_ss(a),_mm_set_ss(b)));}
inline double arc_add_double(double a,double b) noexcept {return _mm_cvtsd_f64(_mm_add_sd(_mm_set_sd(a),_mm_set_sd(b)));}
inline double arc_sub_double(double a,double b) noexcept {return _mm_cvtsd_f64(_mm_sub_sd(_mm_set_sd(a),_mm_set_sd(b)));}
inline float arc_narrow(double value) noexcept {return _mm_cvtss_f32(_mm_cvtsd_ss(_mm_setzero_ps(),_mm_set_sd(value)));}
inline void arc_precision_status() noexcept {
 // Original helper reads MXCSR and ORs 0x20. No rounding/mask/FTZ/DAZ control changes.
 _mm_setcsr(_mm_getcsr()|0x20u);
}
}
float Arc_Cosine(float value) {
 const auto bits=std::bit_cast<std::uint32_t>(value);
 const auto magnitude=bits&0x7fffffffu;
 const auto exponent=(bits>>23)&0xffu;
 if(magnitude>0x7f800000u)return arc_float(bits|0x00400000u);
 if(exponent<0x65u){arc_precision_status();return arc_float(0x3fc90fdbu);}
 if(exponent>=0x7fu){
  if(bits==0x3f800000u)return 0.0f;
  if(bits==0xbf800000u){arc_precision_status();return arc_float(0x40490fdbu);}
  // No original CRT handler/state is resolved. ND's proven RNG input set never uses this path.
  return Native_Arc_Cosine(value);
 }
 float x=arc_float(magnitude),root=0.0f,t;
 if(exponent>=0x7eu){
  t=arc_mul(arc_sub(1.0f,x),0.5f);
  root=_mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(t)));x=root;
 }else t=arc_mul(x,x);
 float numerator=arc_sub(arc_float(0xbc5b3fe1u),arc_mul(t,arc_float(0x3b81ce6bu)));
 numerator=arc_mul(numerator,t);
 numerator=arc_sub(numerator,arc_float(0x3d678bddu));
 numerator=arc_mul(numerator,t);
 numerator=arc_add(numerator,arc_float(0x3e3c94dcu));
 numerator=arc_mul(numerator,t);
 const float denominator=arc_sub(arc_float(0x3f8d6fa5u),arc_mul(t,arc_float(0x3f561f0du)));
 const float ratio=arc_div(numerator,denominator);
 if(exponent<0x7eu){
  const float product=arc_mul(ratio,value);
  const double tail=arc_sub_double(arc_double(0x3c91a62633145c07ull),static_cast<double>(product));
  const double difference=arc_sub_double(static_cast<double>(value),tail);
  return arc_narrow(arc_sub_double(arc_double(0x3ff921fb54442d18ull),difference));
 }
 if(bits&0x80000000u){
  const float product=arc_mul(ratio,x);
  const double difference=arc_sub_double(static_cast<double>(product),arc_double(0x3c91a62633145c07ull));
  const double sum=arc_add_double(difference,static_cast<double>(root));
  return arc_narrow(arc_sub_double(arc_double(0x400921fb54442d18ull),arc_add_double(sum,sum)));
 }
 const float high=arc_float(std::bit_cast<std::uint32_t>(root)&0xffff0000u);
 const float residual=arc_sub(t,arc_mul(high,high));
 const float correction=arc_div(residual,arc_add(high,root));
 float result=arc_mul(arc_add(x,x),ratio);
 result=arc_add(result,arc_add(correction,correction));
 return arc_add(result,arc_mul(high,2.0f));
}
float Arc_Tangent2(float y,float x) {return std::atan2(y,x);}
float Square_Root(float value) {
 const auto bits=std::bit_cast<std::uint32_t>(value);
 if((bits&0x7f800000u)==0x7f800000u&&(bits&0x007fffffu))
  return std::bit_cast<float>(bits|0x00400000u);
 if((bits&0x80000000u)&&(bits&0x7fffffffu))return Native_Square_Root(value);
 return _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(value)));
}
double Square_Root_Double(double value) {
 const auto bits=std::bit_cast<std::uint64_t>(value);
 if((bits&0x7ff0000000000000ull)==0x7ff0000000000000ull&&(bits&0x000fffffffffffffull))
  return std::bit_cast<double>(bits|0x0008000000000000ull);
 if((bits&0x8000000000000000ull)&&(bits&0x7fffffffffffffffull))return Native_Square_Root_Double(value);
 return _mm_cvtsd_f64(_mm_sqrt_sd(_mm_setzero_pd(),_mm_set_sd(value)));
}

double Absolute(double value) noexcept {
 return std::bit_cast<double>(std::bit_cast<std::uint64_t>(value)&0x7fffffffffffffffull);
}
}
REIMPL_REPLACE(0x1407823c8,foundation::Arc_Cosine);
REIMPL_REPLACE(0x14078437c,foundation::Arc_Tangent2);
REIMPL_REPLACE(0x140776d48,foundation::Square_Root);
REIMPL_REPLACE(0x1407760bc,foundation::Absolute);
REIMPL_REPLACE(0x1407862dc,foundation::Square_Root_Double);
