#include "terrain_source_grid.hpp"
#include "terrain_normals.hpp"
#include <algorithm>
#include <cstring>
#include <immintrin.h>
#include <memory>
#include <stdexcept>
namespace engine::graphics {
namespace {
template<class T>DynamicVectorClass<T>& Array(void* p,unsigned offset){return *reinterpret_cast<DynamicVectorClass<T>*>(static_cast<std::byte*>(p)+offset);}
template<class T>void Check_Array(const DynamicVectorClass<T>& a){if(a.ActiveCount<0||a.VectorMax<0||a.ActiveCount>a.VectorMax||(a.ActiveCount&&!a.Vector))throw std::invalid_argument("Malformed terrain source array");}
template<class T>void Borrow(DynamicVectorClass<T>& to,const foundation::OwnedTrivialVector<T>& from)noexcept{to.Vector=from.Vector;to.ActiveCount=from.ActiveCount;to.VectorMax=from.VectorMax;to.IsAllocated=from.IsAllocated;}
template<class T>void Adopt(DynamicVectorClass<T>& to,foundation::OwnedTrivialVector<T>& from)noexcept{
 foundation::resize_trivial_vector(&to,0,false,false);Borrow(to,from);from.Vector=nullptr;from.ActiveCount=from.VectorMax=0;
}
struct Delete_Renderer {void operator()(Terrain_Renderer* p)const noexcept{if(p)Delete_Terrain_Renderer(p,1);}};
}
Terrain_Renderer* Rebuild_Terrain_Source_Renderer(void* object,const Effect_Load_Options& options,bool may_load){
 if(!object)throw std::invalid_argument("Missing terrain source");auto& source=*static_cast<Terrain_Query_Data*>(object);
 if(source.Width<1||source.Height<1||std::uint64_t(source.Width)*source.Height>0x3fffffffu)throw std::invalid_argument("Invalid terrain source dimensions");
 auto& old=Array<std::uint8_t>(object,0x48);Check_Array(old);foundation::OwnedTrivialVector<std::uint8_t> normals;normals.IsAllocated=old.IsAllocated;
 foundation::resize_trivial_vector(normals.Storage(),unsigned(std::uint64_t(source.Width)*source.Height),true,false);
 Terrain_Query_Data candidate=source;Borrow(Array<std::uint8_t>(&candidate,0x48),normals);Rebuild_Terrain_Normal_Indices(&candidate,0,source.Width,0,source.Height);
 std::unique_ptr<Terrain_Renderer,Delete_Renderer> pending(Create_Terrain_Renderer(&candidate,options,may_load));
 pending->Terrain=&source;for(int i=0;i<pending->Patches.Count();++i)pending->Patches[i]->Terrain=&source;
 auto* previous=static_cast<Terrain_Renderer*>(source.Renderer);Adopt(old,normals);source.Renderer=pending.release();if(previous)Delete_Terrain_Renderer(previous,1);
 return static_cast<Terrain_Renderer*>(source.Renderer);
}
std::int32_t Terrain_Grid_Dimension(std::int32_t value)noexcept{
 float x=float(value)*0.032258064f;auto i=_mm_cvttss_si32(_mm_set_ss(x));
 if(i!=INT32_MIN&&float(i)!=x){const auto sign=std::uint32_t(_mm_movemask_ps(_mm_set1_ps(x)))&1;i=std::int32_t(std::uint32_t(i)+(sign^1));x=float(i);}
 return std::int32_t(std::uint32_t(_mm_cvttss_si32(_mm_set_ss(x)))*31u+1);
}
std::uintptr_t Resize_Terrain_Source_Grid(void* object,std::int32_t x,std::int32_t y,const Effect_Load_Options& options,bool may_load,bool rebuild){
 if(!object)throw std::invalid_argument("Missing terrain source");auto& source=*static_cast<Terrain_Query_Data*>(object);
 const auto width=Terrain_Grid_Dimension(x),height=Terrain_Grid_Dimension(y);
 if(width<1||height<1)throw std::invalid_argument("Invalid terrain grid dimensions");
 const auto area=std::uint64_t(width)*std::uint64_t(height);if(area>0x3fffffffu)throw std::length_error("Terrain grid capacity exceeded");const auto count=unsigned(area);
 auto& old_cells=Array<std::uint32_t>(object,0x18);auto& old_colors=Array<std::uint32_t>(object,0x30);auto& old_normals=Array<std::uint8_t>(object,0x48);
 Check_Array(old_cells);Check_Array(old_colors);Check_Array(old_normals);
 if(old_cells.ActiveCount&&(source.Width<1||source.Height<1||std::uint64_t(source.Width)*source.Height>unsigned(old_cells.ActiveCount)))throw std::invalid_argument("Terrain cells do not cover source dimensions");
 foundation::OwnedTrivialVector<std::uint32_t> cells,colors;foundation::OwnedTrivialVector<std::uint8_t> normals;
 cells.IsAllocated=old_cells.ActiveCount?0:old_cells.IsAllocated;colors.IsAllocated=old_colors.IsAllocated;normals.IsAllocated=old_normals.IsAllocated;
 foundation::resize_trivial_vector(cells.Storage(),count,true,false);std::fill_n(cells.Vector,count,old_cells.ActiveCount?0xff000000u:0u);
 if(old_cells.ActiveCount)for(int row=0;row<std::min(height,source.Height);++row)std::memcpy(cells.Vector+std::size_t(row)*width,old_cells.Vector+std::size_t(row)*source.Width,std::size_t(std::min(width,source.Width))*4);
 foundation::resize_trivial_vector(colors.Storage(),count,true,false);std::fill_n(colors.Vector,count,0u);
 if(old_colors.ActiveCount)std::memcpy(colors.Vector,old_colors.Vector,std::size_t(std::min(old_colors.ActiveCount,int(count)))*4);
 Terrain_Query_Data candidate=source;candidate.Width=width;candidate.Height=height;
 Borrow(Array<std::uint32_t>(&candidate,0x18),cells);Borrow(Array<std::uint32_t>(&candidate,0x30),colors);
 std::unique_ptr<Terrain_Renderer,Delete_Renderer> pending;
 if(rebuild){
  foundation::resize_trivial_vector(normals.Storage(),count,true,false);Borrow(Array<std::uint8_t>(&candidate,0x48),normals);
  Rebuild_Terrain_Normal_Indices(&candidate,0,width,0,height);pending.reset(Create_Terrain_Renderer(&candidate,options,may_load));
  pending->Terrain=&source;for(int i=0;i<pending->Patches.Count();++i)pending->Patches[i]->Terrain=&source;
 }
 // No allocations or source sampling after publication starts. Old renderer
 // teardown only releases its owned resources and never samples the new grid.
 auto* previous=static_cast<Terrain_Renderer*>(source.Renderer);Adopt(old_cells,cells);Adopt(old_colors,colors);if(rebuild)Adopt(old_normals,normals);
 source.Width=width;source.Height=height;
 std::uintptr_t result=GetCurrentThreadId();if(rebuild){source.Renderer=pending.release();if(previous)Delete_Terrain_Renderer(previous,1);result=reinterpret_cast<std::uintptr_t>(source.Renderer);}
 *static_cast<std::uint8_t*>(static_cast<void*>(static_cast<std::byte*>(object)+0x80))=1;return result;
}
}
