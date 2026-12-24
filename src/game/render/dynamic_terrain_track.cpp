#include "dynamic_terrain_track.hpp"
#include "terrain_ribbon.hpp"
#include "terrain_frame.hpp"
#include "game/leaf/leaf_ct/leaf_api_ct.hpp"
#include <algorithm>
#include <cmath>
#include <cstring>
#include <limits>
#include <stdexcept>
namespace engine::graphics {
namespace {
using State=Spline_Lifetime_State;
State& View(Terrain_Ribbon& r){return *reinterpret_cast<State*>(&r);}
template<class T>void Free(game_stl::Vector<T>& v){if(v.First)game_stl::Free_Storage(&v);}
template<class T>void Copy(const game_stl::Vector<T>& from,game_stl::Vector<T>& to){const auto n=from.size();if(!n)return;auto* p=static_cast<T*>(game_stl::Allocate_Bytes(n*sizeof(T)));std::memcpy(p,from.First,n*sizeof(T));to={p,p+n,p+n};}
template<class T>void Push(game_stl::Vector<T>& v,const T& value){const auto n=v.size();if(n==std::numeric_limits<std::size_t>::max()/sizeof(T))throw std::length_error("Dynamic track too large");if(v.Last==v.End){auto* p=static_cast<T*>(game_stl::Allocate_Bytes((n+1)*sizeof(T)));if(n)std::memcpy(p,v.First,n*sizeof(T));Free(v);v={p,p+n,p+n+1};}*v.Last++=value;}
struct Working {
 State S;
 explicit Working(State& from):S(from){S.Points={};S.Values={};S.Times={};S.Flags={};S.Positions={};S.Normals={};try{Copy(from.Points,S.Points);Copy(from.Values,S.Values);Copy(from.Times,S.Times);Copy(from.Flags,S.Flags);Copy(from.Positions,S.Positions);Copy(from.Normals,S.Normals);}catch(...){Clear();throw;}}
 void Clear()noexcept{Free(S.Points);Free(S.Values);Free(S.Times);Free(S.Flags);Free(S.Positions);Free(S.Normals);}~Working(){Clear();}
 void Publish(State& to){std::swap(to.Points,S.Points);std::swap(to.Values,S.Values);std::swap(to.Times,S.Times);std::swap(to.Flags,S.Flags);std::swap(to.Positions,S.Positions);std::swap(to.Normals,S.Normals);to.Time=S.Time;to.Current=S.Current;std::memcpy(to.Center,S.Center,24);}
};
void Valid(const State& s){const auto n=s.Points.size();if(s.Values.size()!=n||s.Times.size()!=n||s.Flags.size()!=n)throw std::invalid_argument("Mismatched dynamic track rows");}
void Point(const float* p){if(!p||!std::isfinite(p[0])||!std::isfinite(p[1])||!std::isfinite(p[2]))throw std::invalid_argument("Invalid dynamic track point");}
float Distance(const Spline_Path_Point& a,const Spline_Path_Point& b){const float x=a.X-b.X,y=a.Y-b.Y,z=a.Z-b.Z;return std::sqrt((y*y+x*x)+z*z);}
void Append(State& s,const Spline_Path_Point& p){if(s.Points.size())s.Time+=Distance(p,s.Points.Last[-1]);if(!std::isfinite(s.Time))throw std::invalid_argument("Dynamic track length overflow");Push(s.Points,p);Push(s.Values,0.f);Push(s.Times,s.Time);Push(s.Flags,std::uint8_t{});if(s.Points.size()>1)leaf::Encode_Ribbon_Segment_Direction_CT(&s,int(s.Points.size()-2));}
void Geometry(State& s){if(s.Terrain)Rebuild_Spline_Path(&s);else{s.Positions.Last=s.Positions.First;s.Normals.Last=s.Normals.First;}}
}
void* Construct_Dynamic_Terrain_Track(void* memory){auto* r=::new(memory)Terrain_Ribbon;Reset_Dynamic_Terrain_Track(*r);return r;}
void* Destroy_Dynamic_Terrain_Track(void* memory){static_cast<Terrain_Ribbon*>(memory)->~Terrain_Ribbon();return memory;}
void* Delete_Dynamic_Terrain_Track(void* memory,std::uint32_t flags){Destroy_Dynamic_Terrain_Track(memory);if(flags&1)Terrain_Ribbon::operator delete(memory);return memory;}
void* Delete_Dynamic_Terrain_Track_Secondary(void* memory,std::uint32_t flags){return Delete_Dynamic_Terrain_Track(static_cast<std::byte*>(memory)-0x10,flags);}
void Reset_Dynamic_Terrain_Track(Terrain_Ribbon& r){r.Set_Texture(nullptr);r.Texture_Name.Size=0;(r.Texture_Name.Capacity>=16?r.Texture_Name.Pointer:r.Texture_Name.Buffer)[0]=0;r.Opacity=1;r.Terrain=nullptr;r.Enabled=r.Dead=0;r.Path_Width=12;r.Width=1;r.Mode=2;r.Fade_Start=100;r.Fade_End=150;r.Speed=20;r.Time=0;r.Current=-1;r.Corner_Radius=10;r.Vertex_Start=r.Debug_Start=0;r.Debug_Buffer=r.Vertex_Buffer=r.Index_Buffer=-1;r.Visible=1;r.Points.Last=r.Points.First;r.Colors.Last=r.Colors.First;r.Times.Last=r.Times.First;r.Hidden.Last=r.Hidden.First;r.Positions.Last=r.Positions.First;r.Normals.Last=r.Normals.First;std::memset(r.Bounds,0,sizeof r.Bounds);}
void Append_Dynamic_Terrain_Track_Record(Terrain_Ribbon& r,const void* raw){if(!raw)throw std::invalid_argument("Missing dynamic track record");Spline_Path_Point p;std::memcpy(&p,raw,sizeof p);Point(&p.X);auto& original=View(r);Valid(original);Working next(original);Append(next.S,p);Geometry(next.S);next.Publish(original);}
void Emit_Dynamic_Terrain_Track_Point(Terrain_Ribbon& r,const float* xyz){
 // Original returns before reading coordinates when detached or spacing invalid.
 if(!(r.Width>0)||!r.Terrain)return;Point(xyz);if(!std::isfinite(r.Width))throw std::invalid_argument("Invalid dynamic track spacing");auto& original=View(r);Valid(original);Working next(original);auto& s=next.S;Spline_Path_Point p{};p.X=xyz[0];p.Y=xyz[1];p.Z=xyz[2];p.Segment_Count=1;
 if(s.Points.size()>=2){const auto& last=s.Points.Last[-1];const auto& before=s.Points.Last[-2];const float dx=last.X-before.X,dy=last.Y-before.Y,previous=std::sqrt(dy*dy+dx*dx);if(!(previous>=r.Width)){--s.Points.Last;--s.Values.Last;--s.Times.Last;--s.Flags.Last;s.Time-=previous;}
  const auto origin=s.Points.Last[-1];float dx2=p.X-origin.X,dy2=p.Y-origin.Y,dz2=p.Z-origin.Z;const float xy=dy2*dy2+dx2*dx2,distance=std::sqrt(dz2*dz2+xy);if(!std::isfinite(distance))throw std::invalid_argument("Dynamic track distance overflow");if(distance>0){const float inverse=1/distance;dx2*=inverse;dy2*=inverse;dz2*=inverse;}
  if(std::sqrt(xy)>=r.Width){const double intervals=std::ceil(double(distance)/r.Width);if(intervals>16382||s.Points.size()+intervals>16383)throw std::length_error("Dynamic track primitive limit");for(std::size_t i=0;i<std::size_t(intervals);++i){const auto from=s.Points.Last[-1];Spline_Path_Point middle{};middle.X=dx2*r.Width+from.X;middle.Y=dy2*r.Width+from.Y;middle.Z=dz2*r.Width+from.Z;middle.Segment_Count=1;Append(s,middle);if(Distance(p,middle)<r.Width)break;}}
 }
 Append(s,p);Geometry(s);next.Publish(original);
}
}
