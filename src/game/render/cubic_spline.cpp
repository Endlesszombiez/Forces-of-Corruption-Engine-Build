#include "cubic_spline.hpp"
#include "game/foundation/allocator.hpp"
#include <algorithm>
#include <cmath>
#include <cstring>
#include <limits>
#include <stdexcept>
#include <vector>
namespace engine::graphics {
namespace {
template<class T>using Values=std::vector<T,foundation::Allocator<T>>;
template<class T>void Store(game_stl::Vector<T>& to,const Values<T>& from){if(from.empty())return;auto* p=static_cast<T*>(game_stl::Allocate_Bytes(from.size()*sizeof(T)));std::memcpy(p,from.data(),from.size()*sizeof(T));game_stl::Vector<T> old=to;to={p,p+from.size(),p+from.size()};if(old.First)game_stl::Free_Storage(&old);}
void Require(const Cubic_Spline& s,int segment){if(segment<0)throw std::out_of_range("Negative cubic segment");for(auto& v:s.Coefficients)if(!v.First||std::size_t(segment)>=v.size())throw std::out_of_range("Missing cubic segment coefficients");}
float Value(const Cubic_Polynomial& p,float t){auto* c=p.C;return ((c[3]*t+c[2])*t+c[1])*t+c[0];}
float Derivative(const Cubic_Polynomial& p,float t){auto* c=p.C;return (c[3]*3*t+c[2]*2)*t+c[1];}
Cubic_Point Point(const Cubic_Spline& s,int segment,float t){return {Value(s.Coefficients[0].First[segment],t),Value(s.Coefficients[1].First[segment],t),Value(s.Coefficients[2].First[segment],t)};}
double Speed(const Cubic_Spline& s,int segment,double t){
 double squared=0;for(const auto& axis:s.Coefficients){const auto& c=axis.First[segment].C;const double d=(3.*c[3]*t+2.*c[2])*t+c[1];squared+=d*d;}return std::sqrt(squared);
}
double Quadrature(const Cubic_Spline& s,int segment,double a,double b,int depth){
 // Independent 8/4 point Gauss-Legendre estimates; refine until their lengths
 // agree. Integrating speed avoids the midpoint chord blind spot at inflections.
 constexpr double x8[]={.1834346424956498,.5255324099163290,.7966664774136267,.9602898564975363};
 constexpr double w8[]={.3626837833783620,.3137066458778873,.2223810344533745,.1012285362903763};
 constexpr double x4[]={.3399810435848563,.8611363115940526};
 constexpr double w4[]={.6521451548625461,.3478548451374538};
 const double m=(a+b)*.5,h=(b-a)*.5;double fine=0,coarse=0;
 for(int i=0;i<4;++i)fine+=w8[i]*(Speed(s,segment,m-h*x8[i])+Speed(s,segment,m+h*x8[i]));
 for(int i=0;i<2;++i)coarse+=w4[i]*(Speed(s,segment,m-h*x4[i])+Speed(s,segment,m+h*x4[i]));
 fine*=h;coarse*=h;if(depth==0||std::abs(fine-coarse)<=1.e-8*(1+std::abs(fine)))return fine;
 return Quadrature(s,segment,a,m,depth-1)+Quadrature(s,segment,m,b,depth-1);
}
float Arc(const Cubic_Spline& s,int segment,float start,float end){return float(std::abs(Quadrature(s,segment,start,end,20)));}

}
Cubic_Spline::~Cubic_Spline(){if(Intervals.First)game_stl::Free_Storage(&Intervals);if(Samples.First)game_stl::Free_Storage(&Samples);if(Lengths.First)game_stl::Free_Storage(&Lengths);for(int i=2;i>=0;--i)if(Coefficients[i].First)game_stl::Free_Storage(&Coefficients[i]);if(Points.First)game_stl::Free_Storage(&Points);}
void* Cubic_Spline::operator new(std::size_t n){return foundation::Allocate(n);}void Cubic_Spline::operator delete(void* p)noexcept{foundation::Deallocate(p);}void Cubic_Spline::Destroy(){delete this;}
void* Construct_Cubic_Spline(void* p){return ::new(p)Cubic_Spline;}
void* Destroy_Cubic_Spline(void* p){static_cast<Cubic_Spline*>(p)->~Cubic_Spline();return *static_cast<void**>(p);}
void* Delete_Cubic_Spline(void* p,std::uint32_t flags){Destroy_Cubic_Spline(p);if(flags&1)foundation::Deallocate(p);return p;}
int& Current_Cubic_Spline_Segment()noexcept{static thread_local int segment=0;return segment;}
void Calculate_Cubic_Coefficients(const float* input,std::size_t n,game_stl::Vector<Cubic_Polynomial>& output){
 if(n<2||n>std::size_t(INT32_MAX)||!input)throw std::invalid_argument("Invalid cubic control channel");for(std::size_t i=0;i<n;++i)if(!std::isfinite(input[i]))throw std::invalid_argument("Nonfinite cubic control channel");
 Values<float> a(n),b(n),c(n);const auto last=n-1;a[0]=.5f;for(std::size_t i=1;i<last;++i)a[i]=1/(4-a[i-1]);a[last]=1/(2-a[last-1]);b[0]=((input[1]-input[0])*3)*a[0];for(std::size_t i=1;i<last;++i)b[i]=((input[i+1]-input[i-1])*3-b[i-1])*a[i];b[last]=((input[last]-input[last-1])*3-b[last-1])*a[last];c[last]=b[last];for(std::size_t i=last;i-->0;)c[i]=b[i]-a[i]*c[i+1];
 Values<Cubic_Polynomial> coefficients;coefficients.reserve(last);for(std::size_t i=0;i<last;++i){Cubic_Polynomial p{{input[i],c[i],((input[i+1]-input[i])*3-c[i]*2)-c[i+1],((input[i]-input[i+1])*2+c[i])+c[i+1]}};for(float v:p.C)if(!std::isfinite(v))throw std::invalid_argument("Cubic coefficient overflow");coefficients.push_back(p);}Store(output,coefficients);
}
Cubic_Sample Evaluate_Cubic_Spline(const Cubic_Spline& s,int segment,float t,bool tangents){Require(s,segment);Cubic_Sample result{};result.Position=Point(s,segment,t);if(tangents)result.Tangent={Derivative(s.Coefficients[0].First[segment],t),Derivative(s.Coefficients[1].First[segment],t),Derivative(s.Coefficients[2].First[segment],t)};return result;}
float Cubic_Spline_Arc_Length(const Cubic_Spline& s,int segment,float start,float end){Require(s,segment);if(!std::isfinite(start)||!std::isfinite(end))throw std::invalid_argument("Invalid cubic parameter range");return Arc(s,segment,start,end);}
float Cubic_Spline_Speed(const Cubic_Spline& s,int segment,float t){Require(s,segment);const float x=Derivative(s.Coefficients[0].First[segment],t),y=Derivative(s.Coefficients[1].First[segment],t),z=Derivative(s.Coefficients[2].First[segment],t);return std::sqrt((y*y+x*x)+z*z);}
float Invert_Cubic_Spline_Arc_Length(const Cubic_Spline& s,int segment,float distance){Require(s,segment);if(!s.Lengths.First||std::size_t(segment)>=s.Lengths.size())throw std::out_of_range("Missing cubic segment length");const float length=s.Lengths.First[segment];if(!std::isfinite(distance))throw std::invalid_argument("Invalid cubic arc distance");if(length==0){if(distance==0)return 0;throw std::domain_error("Distance outside zero-length cubic");}float t=distance/length;for(int i=0;i<100;++i){float residual=Cubic_Spline_Arc_Length(s,segment,0,t)-distance;if(std::abs(double(residual))<.01)break;t-=residual/Cubic_Spline_Speed(s,segment,t);}return t;}
bool Sample_Cubic_Spline(Cubic_Spline& s,int spacing,bool tangents){
 if(s.Points.size()<3)return false;if(!s.Points.First||s.Points.size()>std::size_t(INT32_MAX)||spacing<=0)throw std::invalid_argument("Invalid cubic sampling input");const auto count=s.Points.size(),segments=count-1;Cubic_Spline staged;Values<float> channel(count);
 for(int axis=0;axis<3;++axis){for(std::size_t i=0;i<count;++i){const auto& p=s.Points.First[i];channel[i]=axis==0?p.X:axis==1?p.Y:p.Z;}Calculate_Cubic_Coefficients(channel.data(),count,staged.Coefficients[axis]);}
 Values<float> lengths;lengths.reserve(segments);for(std::size_t i=0;i<segments;++i){float length=Cubic_Spline_Arc_Length(staged,int(i),0,1);if(!std::isfinite(length))throw std::invalid_argument("Cubic length overflow");lengths.push_back(length);staged.Length+=length;if(!std::isfinite(staged.Length))throw std::invalid_argument("Cubic total length overflow");}
 Values<Cubic_Sample> samples;Values<std::uint32_t> intervals;intervals.reserve(segments);auto sample=Evaluate_Cubic_Spline(staged,0,0,tangents);samples.push_back(sample);float cumulative=0;
 for(std::size_t i=0;i<segments;++i){const double rounded=std::ceil(double(lengths[i]/float(spacing)));const int steps=rounded<1?1:rounded>100?100:int(rounded);intervals.push_back(unsigned(steps));for(int j=1;j<=steps;++j){const float t=float(j)/float(steps);sample=Evaluate_Cubic_Spline(staged,int(i),t,tangents);sample.Distance=Cubic_Spline_Arc_Length(staged,int(i),0,t)+cumulative;samples.push_back(sample);}cumulative+=lengths[i];}
 Store(staged.Lengths,lengths);Store(staged.Samples,samples);Store(staged.Intervals,intervals);
 for(int axis=0;axis<3;++axis)std::swap(s.Coefficients[axis],staged.Coefficients[axis]);std::swap(s.Lengths,staged.Lengths);std::swap(s.Samples,staged.Samples);std::swap(s.Intervals,staged.Intervals);s.Length=staged.Length;Current_Cubic_Spline_Segment()=int(segments-1);return true;
}
}
