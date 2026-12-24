#include "perception_grid_initialization.hpp"
#include "perception_grid_lists.hpp"
#include "game/foundation/grid_vectors.hpp"
#include "game/foundation/owner_groups.hpp"
#include "game/foundation/math_runtime.hpp"
#include "game/leaf/leaf_js/leaf_api_js.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include <bit>
namespace engine::modes {
namespace {
std::uint64_t Count(std::int32_t value){return static_cast<std::uint64_t>(static_cast<std::int64_t>(value));}
void Drain(game_stl::Vector<void*>& values) {
    for(auto* p=values.First;p!=values.Last;++p)if(*p){
        using Delete=void*(*)(void*,std::uint32_t);(*static_cast<Delete**>(*p))[1](*p,1);*p=nullptr;
    }
    values.Last=values.First;
}
void Reset_Resources(Perception_Grid_Storage& grid) {
    // Each row uses its own active range: allocation can fail before rows have
    // reached the primary cell count. This path never acquires a dispatcher.
    Drain(grid.Cells);
    for(auto* row=grid.Memberships.First;row!=grid.Memberships.Last;++row)Drain(*row);
    leaf::Free_Pointer_Vector_Range_Entry(grid.Memberships.First,grid.Memberships.Last);
    grid.Memberships.Last=grid.Memberships.First;
    leaf::Destroy_Span18_Range_Entry(grid.Timestamps.First,grid.Timestamps.Last);grid.Timestamps.Last=grid.Timestamps.First;
    leaf::Destroy_Span18_Range_Entry(grid.Cache.First,grid.Cache.Last);grid.Cache.Last=grid.Cache.First;
    Drain(grid.Objects);
}
}
void Initialize_Perception_Grid_Storage(void* self,const float* minimum,const float* maximum,std::int32_t width,std::int32_t height,Perception_Player_Count players) {
    auto& grid=*static_cast<Perception_Grid_Storage*>(self);
    if(grid.Cells.First!=grid.Cells.Last)return;
    // Repeated zero-cell initialization otherwise overwrites live object-list
    // pointers. Drain those resources first,keeping source values and signals.
    if(grid.Objects.First!=grid.Objects.Last)Reset_Resources(grid);
    grid.Minimum[0]=minimum[0];grid.Minimum[1]=minimum[1];
    grid.Maximum[0]=maximum[0];grid.Maximum[1]=maximum[1];
    grid.Width=width;grid.Height=height;
    grid.Cell_Width=(maximum[0]-minimum[0])/static_cast<float>(width);
    grid.Cell_Height=(minimum[1]-maximum[1])/static_cast<float>(height);
    const auto cells=Count(std::bit_cast<std::int32_t>(static_cast<std::uint32_t>(width)*static_cast<std::uint32_t>(height)));
    try {
        foundation::Resize_Grid_Pointers(grid.Cells,cells);
        foundation::Resize_Grid_Dword_Groups(grid.Source,Count(players()));
        foundation::Resize_Owner_Groups(grid.Memberships,Count(players()));
        foundation::Resize_Grid_Dword_Groups(grid.Cache,Count(players()));
        foundation::Resize_Grid_Dword_Groups(grid.Timestamps,Count(players()));
        foundation::Resize_Grid_Pointers(grid.Objects,Count(players()));
        for(std::int32_t i=0;i<players();++i){
            foundation::Resize_Grid_Dwords(grid.Source.First[i],grid.Cells.size());
            foundation::Resize_Grid_Pointers(grid.Memberships.First[i],grid.Cells.size());
            foundation::Resize_Grid_Dwords(grid.Cache.First[i],grid.Cells.size());
            foundation::Resize_Grid_Dwords(grid.Timestamps.First[i],grid.Cells.size());
        }
        for(std::uint32_t i=0;i<grid.Cells.size();++i){
            grid.Cells.First[i]=New_Perception_List(Perception_List_Kind::Entries);
            for(std::uint32_t j=0;j<grid.Memberships.size();++j)
                grid.Memberships.First[j].First[i]=New_Perception_List(Perception_List_Kind::Entries);
        }
        for(std::uint32_t i=0;i<grid.Objects.size();++i)grid.Objects.First[i]=New_Perception_List(Perception_List_Kind::Objects);
        grid.Radius=foundation::Square_Root(grid.Cell_Width*grid.Cell_Width+grid.Cell_Height*grid.Cell_Height)/2.0f;
    }catch(...){Reset_Resources(grid);throw;}
}
}
