#pragma once
#include "ref_count.hpp"
#include "game/statics/msvc_stl.hpp"
namespace engine::graphics {
struct Cubic_Point {float X,Y,Z;};
struct Cubic_Polynomial {float C[4];};
struct Cubic_Sample {Cubic_Point Position,Tangent;float Distance;};
class Cubic_Spline:public RefCountClass {
public:
 Cubic_Spline()=default;~Cubic_Spline()override;void Destroy()override;
 Cubic_Spline(const Cubic_Spline&)=delete;Cubic_Spline& operator=(const Cubic_Spline&)=delete;
 static void* operator new(std::size_t);static void operator delete(void*)noexcept;
 game_stl::Vector<Cubic_Point> Points{};
 game_stl::Vector<Cubic_Polynomial> Coefficients[3]{};
 game_stl::Vector<float> Lengths{};float Length=0;std::uint32_t Padding8c=0;
 game_stl::Vector<Cubic_Sample> Samples{};std::uint64_t Paddinga8=0;
 game_stl::Vector<std::uint32_t> Intervals{};
};
static_assert(sizeof(Cubic_Spline)==0xc8&&sizeof(Cubic_Sample)==28&&sizeof(Cubic_Polynomial)==16);
static_assert(offsetof(Cubic_Spline,Points)==0x10&&offsetof(Cubic_Spline,Coefficients)==0x28&&offsetof(Cubic_Spline,Lengths)==0x70&&offsetof(Cubic_Spline,Length)==0x88&&offsetof(Cubic_Spline,Samples)==0x90&&offsetof(Cubic_Spline,Intervals)==0xb0);
void* Construct_Cubic_Spline(void*);void* Destroy_Cubic_Spline(void*);void* Delete_Cubic_Spline(void*,std::uint32_t);
void Calculate_Cubic_Coefficients(const float*,std::size_t,game_stl::Vector<Cubic_Polynomial>&);
// False for fewer than3 points, retaining old caches. Validates other input and
// stages every derived vector before publishing. Controls and refcount unchanged.
bool Sample_Cubic_Spline(Cubic_Spline&,int spacing,bool tangents);
Cubic_Sample Evaluate_Cubic_Spline(const Cubic_Spline&,int segment,float t,bool tangents);
float Cubic_Spline_Arc_Length(const Cubic_Spline&,int segment,float start,float end);
float Cubic_Spline_Speed(const Cubic_Spline&,int segment,float t);
float Invert_Cubic_Spline_Arc_Length(const Cubic_Spline&,int segment,float distance);
// Compatibility entries take no segment argument. Their recovered cursor is now
// owned per thread; the sampler's explicit segment API needs no shared image data.
int& Current_Cubic_Spline_Segment()noexcept;
}
