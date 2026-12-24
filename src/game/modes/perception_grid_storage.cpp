#include "perception_grid_storage.hpp"
#include "game/foundation/signal_listener.hpp"
#include "game/leaf/leaf_js/leaf_api_js.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/signals/runtime.hpp"
#include "game/signals/list_resources.hpp"
#include <cstring>
namespace engine::modes {
namespace {
void Release(void* object) {
    if(object)(*static_cast<void(***)(void*,std::uint32_t)>(object))[1](object,1);
}
template<class T,class F> void Clear_Rows(game_stl::Vector<T>& rows,F destroy) {
    destroy(rows.First,rows.Last);rows.Last=rows.First;
}
template<class T,class F> void Destroy_Rows(game_stl::Vector<T>& rows,F destroy) {
    if(!rows.First)return;
    destroy(rows.First,rows.Last);game_stl::Free_Storage(&rows);
}
void Free_Buffers(Perception_Grid_Storage& grid) {
    if(grid.Objects.First)game_stl::Free_Storage(&grid.Objects);
    Destroy_Rows(grid.Timestamps,leaf::Destroy_Span18_Range_Entry);
    Destroy_Rows(grid.Cache,leaf::Destroy_Span18_Range_Entry);
    Destroy_Rows(grid.Memberships,leaf::Free_Pointer_Vector_Range_Entry);
    Destroy_Rows(grid.Source,leaf::Destroy_Span18_Range_Entry);
    if(grid.Cells.First)game_stl::Free_Storage(&grid.Cells);
}
void Install_Listener_Table(void* self) {
    // Obtain the complete native base table, never a copy of executable bytes.
    SignalListenerClass base;
    std::memcpy(self,&base,sizeof(void*));
}
}
void* Construct_Perception_Grid_Storage(void* self,const Perception_Grid_Table* table) noexcept {
    auto* grid=static_cast<Perception_Grid_Storage*>(self);
    std::memset(static_cast<unsigned char*>(self)+8,0,0xb8);
    grid->Radius=0;grid->Tail=0;grid->Table=table;return self;
}
void Clear_Perception_Grid_Storage(void* self) {
    auto& grid=*static_cast<Perception_Grid_Storage*>(self);
    // Reload live headers after every callback. Released slots stay published
    // until their corresponding resize, as in the recovered implementation.
    for(std::uint32_t i=0;i<grid.Cells.size();++i) {
        Release(grid.Cells.First[i]);
        for(std::uint32_t j=0;j<grid.Memberships.size();++j)
            Release(grid.Memberships.First[j].First[i]);
    }
    grid.Cells.Last=grid.Cells.First;
    Clear_Rows(grid.Memberships,leaf::Free_Pointer_Vector_Range_Entry);
    Clear_Rows(grid.Timestamps,leaf::Destroy_Span18_Range_Entry);
    Clear_Rows(grid.Cache,leaf::Destroy_Span18_Range_Entry);
    for(std::uint32_t i=0;i<grid.Objects.size();++i)Release(grid.Objects.First[i]);
    grid.Objects.Last=grid.Objects.First;
    auto* dispatcher=engine::signals::Get_Dispatcher();
    engine::signals::Detach_Typed_Memberships(reinterpret_cast<std::uintptr_t>(dispatcher),self);
}
void* Delete_Perception_Grid_Storage(void* self,std::uint32_t flags,const Perception_Grid_Table* table) {
    auto& grid=*static_cast<Perception_Grid_Storage*>(self);grid.Table=table;
    Clear_Perception_Grid_Storage(self);
    Free_Buffers(grid);
    Install_Listener_Table(self);
    static_cast<MultiLinkedListMember*>(self)->Unlink_All();
    if(flags&1)game_stl::Game_Delete(self,0xd0);
    return self;
}
void Discard_Failed_Perception_Grid_Initialization(void* self) noexcept {
    // Only the failed fresh initialization path may use this: it has already
    // drained all owning lists and has never registered this grid for signals.
    auto& grid=*static_cast<Perception_Grid_Storage*>(self);
    Free_Buffers(grid);
    game_stl::Game_Delete(self,0xd0);
}

}
