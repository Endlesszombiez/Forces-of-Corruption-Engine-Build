#include "fighter_cells.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/foundation/memory.hpp"
#include "game/foundation/singleton_registry.hpp"
#include "game/render/scene_object_lists.hpp"
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <limits>
#include <stdexcept>
namespace engine::modes::fighter_cells {
namespace {
struct Holder_Table {void(*Release)(void*);void*(*Delete)(void*,std::uint32_t);};
struct Holder_Storage {const Holder_Table* Table;Manager* Instance;};
const Holder_Table holder_table{Release_Holder,Delete_Holder};
constinit Holder_Storage holder{&holder_table,nullptr};
enum class Phase {Cold,Constructing,Live,Destroying};
constinit Phase phase=Phase::Cold;
bool exit_registered=false;
#ifdef REIMPL_ALLOCATION_FAULT_TESTING
bool fail_exit_registration=false;
#endif
struct Operation {
 std::uintptr_t Begin,End;Operation* Previous;static thread_local Operation* Active;
 static void Check(void* p,std::size_t size){const auto begin=reinterpret_cast<std::uintptr_t>(p),end=begin+size;for(auto* n=Active;n;n=n->Previous)if(begin<n->End&&n->Begin<end)throw std::logic_error("Fighter grid lifecycle reentry");}
 Operation(void* p,std::size_t size):Begin(reinterpret_cast<std::uintptr_t>(p)),End(Begin+size),Previous(Active){Check(p,size);Active=this;}
 ~Operation(){Active=Previous;}
};
thread_local Operation* Operation::Active=nullptr;
void Drain(Grid& grid) noexcept {
 if(grid.Cells){auto* cookie=static_cast<std::uint64_t*>(grid.Cells)-1;const auto count=*cookie;
  auto* bytes=static_cast<std::byte*>(grid.Cells);
  for(auto i=count;i;--i)graphics::Delete_Scene_Object_List(bytes+(i-1)*0x48,0);
  foundation::Deallocate_Sized(cookie,8+count*0x48);
 }
 grid.Cells=nullptr;grid.Columns=grid.Rows=0;
}
// Native cell construction/drain is nonreferencing and does not call object
// virtual releases. No live self-linked list object is copied during commit.
void Stage(Grid& grid,const float* bounds,std::int32_t size,std::uint32_t mode,std::uint32_t mask,std::uint8_t flag){
 if(!bounds||size<=0)throw std::invalid_argument("Invalid fighter grid cell size/bounds");
 for(int i=0;i<3;++i){if(!std::isfinite(bounds[i])||!std::isfinite(bounds[i+3])||bounds[i+3]<0)throw std::invalid_argument("Invalid fighter grid bounds");grid.Center[i]=bounds[i];grid.Extent[i]=bounds[i+3];}
 grid.CellSize=static_cast<float>(size);grid.Mode=mode;grid.Mask=mask;grid.Flag=flag;
 std::int32_t dims[2];
 for(int i=0;i<2;++i){const float dimension=((grid.Extent[i]+grid.Center[i])-(grid.Center[i]-grid.Extent[i]))/grid.CellSize;
  if(!std::isfinite(dimension)||dimension<0||static_cast<double>(dimension)>std::numeric_limits<std::int32_t>::max())throw std::length_error("Fighter grid dimension overflow");dims[i]=static_cast<std::int32_t>(dimension);
 }
 const auto count=static_cast<std::uint64_t>(dims[0])*static_cast<std::uint64_t>(dims[1]);
 if(count>std::numeric_limits<std::int32_t>::max()||count>(std::numeric_limits<std::size_t>::max()-8)/0x48)throw std::length_error("Fighter grid allocation overflow");
 auto* cookie=static_cast<std::uint64_t*>(foundation::Allocate(8+count*0x48));*cookie=count;
 auto* cells=reinterpret_cast<std::byte*>(cookie+1);
 for(std::uint64_t i=0;i<count;++i)graphics::Construct_Scene_Object_List(cells+i*0x48);
 grid.Cells=cells;grid.Columns=dims[0];grid.Rows=dims[1];
}
void Commit(Grid& to,Grid& from) noexcept {
 Drain(to);to.Cells=from.Cells;from.Cells=nullptr;to.Columns=from.Columns;to.Rows=from.Rows;
 std::memcpy(to.Center,from.Center,sizeof(to.Center));std::memcpy(to.Extent,from.Extent,sizeof(to.Extent));
 to.CellSize=from.CellSize;to.Mode=from.Mode;to.Mask=from.Mask;to.Flag=from.Flag;
}
}
void* Construct(void* p){Operation operation(p,sizeof(Manager));auto& manager=*static_cast<Manager*>(p);
 for(auto& grid:manager.Grids){grid.Cells=nullptr;grid.Columns=grid.Rows=0;grid.CellSize=0;grid.Mode=grid.Mask=0;}return p;
}
void Clear_Grid(void* p){Operation operation(p,sizeof(Grid));Drain(*static_cast<Grid*>(p));}
void* Destroy(void* p){Operation operation(p,sizeof(Manager));auto& m=*static_cast<Manager*>(p);Drain(m.Grids[1]);Drain(m.Grids[0]);return p;}
void Rebuild(void* p,const float* bounds,std::int32_t size,std::uint32_t mode,std::uint32_t mask,std::uint8_t flag){Operation operation(p,sizeof(Grid));Grid stage{};Stage(stage,bounds,size,mode,mask,flag);Commit(*static_cast<Grid*>(p),stage);}
bool Initialize(void* p,void* object){Operation operation(p,sizeof(Manager));Grid stages[2]{};float bounds[8];using Fn=const float*(*)(void*,float*);
 try{auto get=[&](){return reinterpret_cast<Fn>((*static_cast<void***>(object))[63])(object,bounds);};
  Stage(stages[0],get(),400,0x200,0x200,1);Stage(stages[1],get(),120,1,0,0);
 }catch(...){Drain(stages[1]);Drain(stages[0]);throw;}
 auto& m=*static_cast<Manager*>(p);Commit(m.Grids[0],stages[0]);Commit(m.Grids[1],stages[1]);return true;
}
Manager* Get(){
 if(phase==Phase::Constructing||phase==Phase::Destroying)throw std::logic_error("Fighter manager acquisition reentry");
 if(holder.Instance){Operation::Check(holder.Instance,sizeof(Manager));return holder.Instance;}
 phase=Phase::Constructing;void* raw=nullptr;
 try{foundation::Singleton_Registry();
  if(!exit_registered){int result;
#ifdef REIMPL_ALLOCATION_FAULT_TESTING
   if(fail_exit_registration){fail_exit_registration=false;result=-1;}else
#endif
   result=std::atexit(Shutdown);
   if(result)throw std::runtime_error("Fighter manager exit registration failed");exit_registered=true;
  }
  raw=foundation::Allocate(sizeof(Manager));Construct(raw);foundation::Append_Singleton_Holder(&holder);
  holder.Instance=static_cast<Manager*>(raw);phase=Phase::Live;return holder.Instance;
 }catch(...){if(raw)foundation::Deallocate_Sized(raw,sizeof(Manager));phase=Phase::Cold;throw;}
}
Manager* Peek() noexcept{return holder.Instance;}
void* Holder() noexcept{return &holder;}
void Reset_Holder() noexcept{holder.Table=&holder_table;}
void Release_Holder(void* p){
 if(phase==Phase::Constructing||phase==Phase::Destroying)throw std::logic_error("Fighter manager release reentry");
 auto& h=*static_cast<Holder_Storage*>(p);if(!h.Instance)return;Operation::Check(h.Instance,sizeof(Manager));phase=Phase::Destroying;
 try{Destroy(h.Instance);foundation::Deallocate_Sized(h.Instance,sizeof(Manager));h.Instance=nullptr;foundation::Remove_Singleton_Holder(&h);phase=Phase::Cold;}
 catch(...){phase=Phase::Live;throw;}
}
void* Delete_Holder(void* p,std::uint32_t flags){static_cast<Holder_Storage*>(p)->Table=&holder_table;if(flags&1)foundation::Deallocate_Sized(p,sizeof(Holder_Storage));return p;}
void Shutdown(){Release_Holder(&holder);}
#ifdef REIMPL_ALLOCATION_FAULT_TESTING
namespace testing {void Fail_Next_Exit_Registration() noexcept{fail_exit_registration=true;}}
#endif
}

namespace engine::modes::fighter_cells {
namespace {
struct Placement_Storage {
 std::int32_t Query[2]{},Placement[2]{},Requested[2]{};
 float Center[3]{};
 game_stl::Vector<Placement_Candidate> Candidates{};
 void Clear() noexcept {if(Candidates.First)game_stl::Free_Storage(&Candidates);}
 ~Placement_Storage(){Clear();}
};
Placement_Storage& Placement_State() noexcept {static Placement_Storage state;return state;}
struct Cell_Object {std::uint8_t Prefix[0x298];void* Type;};
struct Cell_Type {std::uint8_t Prefix[0xdfc];float Altitude;};
static_assert(offsetof(Cell_Object,Type)==0x298&&offsetof(Cell_Type,Altitude)==0xdfc);
}
std::int32_t* Query_Cell() noexcept{return Placement_State().Query;}
std::int32_t* Placement_Cell() noexcept{return Placement_State().Placement;}
std::int32_t* Requested_Cell() noexcept{return Placement_State().Requested;}
float* Cell_Center() noexcept{return Placement_State().Center;}
game_stl::Vector<Placement_Candidate>& Placement_Candidates() noexcept{return Placement_State().Candidates;}
void Shutdown_Placement_Candidates() noexcept{Placement_State().Clear();}
float* Cell_Center_Point(void* self,void* object,std::int32_t column,std::uint32_t row){
 auto* grid=static_cast<Grid*>(self);auto* out=Cell_Center();
 if(object){
  out[2]=static_cast<Cell_Type*>(static_cast<Cell_Object*>(object)->Type)->Altitude;
  const float spacing=grid->CellSize,half=spacing/2.0f;
  const float x=(grid->Center[0]-grid->Extent[0])+static_cast<float>(column)*spacing+half;
  const float y=(grid->Center[1]-grid->Extent[1])+static_cast<float>(static_cast<std::int32_t>(row))*spacing+half;
  out[0]=x;out[1]=y;if(row&1u)out[0]=x+half;
 }
 return out;
}
}
