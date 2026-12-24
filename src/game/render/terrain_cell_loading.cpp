#include "terrain_cell_loading.hpp"
#include "terrain_normals.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/foundation/owned_trivial_vector.hpp"
#include <cmath>
namespace engine::graphics {
namespace {
template<class T>DynamicVectorClass<T>& Array(void* p,unsigned offset){return *reinterpret_cast<DynamicVectorClass<T>*>(static_cast<std::byte*>(p)+offset);}
template<class T>bool Valid(const DynamicVectorClass<T>& a){return a.ActiveCount>=0&&a.VectorMax>=a.ActiveCount&&(!a.ActiveCount||a.Vector);}
template<class T>void Borrow(DynamicVectorClass<T>& to,const foundation::OwnedTrivialVector<T>& from)noexcept{to.Vector=from.Vector;to.ActiveCount=from.ActiveCount;to.VectorMax=from.VectorMax;to.IsAllocated=from.IsAllocated;}
template<class T>void Adopt(DynamicVectorClass<T>& to,foundation::OwnedTrivialVector<T>& from)noexcept{foundation::resize_trivial_vector(&to,0,false,false);Borrow(to,from);from.Vector=nullptr;from.ActiveCount=from.VectorMax=0;}
}
bool Load_Terrain_Cell_Chunk(void* object,ChunkReaderClass& reader,std::int32_t header_count){
 if(!object||reader.Depth<=0||reader.Depth>256||reader.Micro_Active)return false;
 const auto id=reader.Cur_Chunk_Id(),bytes=reader.Cur_Chunk_Length();
 if((id!=1&&id!=5)||reader.Counters[reader.Depth-1]!=0)return false;
 auto& source=*static_cast<Terrain_Query_Data*>(object);
 if(source.Width<1||source.Height<1||!std::isfinite(source.Spacing)||source.Spacing<=0||!std::isfinite(source.Height_Scale))return false;
 const auto area=std::uint64_t(source.Width)*source.Height;
 if(area>0x1fffffffu||bytes!=area*4||(id==5&&(header_count<0||std::uint64_t(header_count)!=area)))return false;
 auto& old_cells=Array<Terrain_Query_Cell>(object,0x18);auto& old_normals=Array<std::uint8_t>(object,0x48);
 if(!Valid(old_cells)||!Valid(old_normals))return false;
 foundation::OwnedTrivialVector<Terrain_Query_Cell> cells;cells.IsAllocated=old_cells.IsAllocated;
 foundation::resize_trivial_vector(cells.Storage(),unsigned(area),true,false);
 if(!reader.Read(cells.Vector,std::int32_t(bytes),nullptr))return false;
 if(id==1)for(unsigned i=0;i<unsigned(area);++i)cells[i].Flags=0xff;
 // Normal generation sees only staged storage. A failed second allocation or
 // invalid source cannot publish a partially loaded grid.
 foundation::OwnedTrivialVector<std::uint8_t> normals;normals.IsAllocated=old_normals.IsAllocated;
 foundation::resize_trivial_vector(normals.Storage(),unsigned(area),true,false);
 Terrain_Query_Data candidate=source;Borrow(Array<Terrain_Query_Cell>(&candidate,0x18),cells);Borrow(Array<std::uint8_t>(&candidate,0x48),normals);
 Rebuild_Terrain_Normal_Indices(&candidate,0,source.Width,0,source.Height);
 Adopt(old_cells,cells);Adopt(old_normals,normals);*(static_cast<std::byte*>(object)+0x80)=std::byte{1};return true;
}
}
