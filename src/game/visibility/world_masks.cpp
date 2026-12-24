#include "world_masks.hpp"
#include "game/foundation/memory.hpp"
#include "game/modes/mode_resource_cleanup.hpp"
#include "game/leaf/leaf_mz/leaf_api_mz.hpp"
#include "game/leaf/leaf_cc/leaf_api_cc.hpp"
#include "game/visibility/grid.hpp"
#include <algorithm>
#include <memory>
#include <stdexcept>
namespace engine::visibility {
void Release_World_Masks(std::int32_t& count,void**& masks) noexcept {
    if(!masks)return;
    for(std::int32_t i=0;i<count;++i)if(masks[i]) {
        engine::modes::Reset_Buffered_Record(masks[i]);
        foundation::Deallocate_Sized(masks[i],0x58);
    }
    foundation::Deallocate(masks);masks=nullptr;count=0;
}
namespace {
struct Pending {
    std::int32_t Count;void** Masks;
    explicit Pending(std::int32_t count):Count(count),Masks(static_cast<void**>(foundation::Allocate(static_cast<std::size_t>(count)*sizeof(void*)))) {
        std::fill_n(Masks,count,nullptr);
    }
    ~Pending(){Release_World_Masks(Count,Masks);}
    Pending(const Pending&)=delete;Pending& operator=(const Pending&)=delete;
};
struct Free { void operator()(std::uint8_t* p)const noexcept{foundation::Deallocate(p);} };
}
void Prepare_World_Masks(std::int32_t& count,void**& masks,std::int32_t requested,
    Mask_Player_Lookup lookup,void* context,const float* top_left,const float* bottom_right,
    const std::int32_t* saved,std::int32_t saved_count,std::int32_t& width,std::int32_t& height) {
    static_assert(sizeof(Grid)==0x58);
    if(requested<0 || static_cast<std::uint64_t>(requested)>SIZE_MAX/sizeof(void*))
        throw std::length_error("World mask count exceeded");
    Pending pending(requested);
    std::unique_ptr<std::uint8_t,Free> seen(static_cast<std::uint8_t*>(foundation::Allocate(static_cast<std::size_t>(requested))));
    std::fill_n(seen.get(),requested,std::uint8_t{0});
    std::int32_t final_width=0,final_height=0;
    for(std::int32_t slot=0;slot<requested;++slot) {
        const auto player=lookup(context,slot);if(!player.Present)continue;
        if(player.Index<0 || player.Index>=requested)throw std::out_of_range("World mask player index");
        if(seen.get()[player.Index])throw std::invalid_argument("Duplicate world mask player index");
        seen.get()[player.Index]=1;
        if(player.Local)continue;
        void* storage=foundation::Allocate(0x58);
        try {
            pending.Masks[player.Index]=leaf::Construct_Cell_Mask_MZ(storage,static_cast<std::uint32_t>(player.Index),top_left,bottom_right,0.0f,0.0f);
        }catch(...){foundation::Deallocate_Sized(storage,0x58);throw;}
        auto* mask=static_cast<Grid*>(pending.Masks[player.Index]);
        final_height=mask->Rows;final_width=mask->Columns;
        if(saved)for(std::int32_t j=0;j<saved_count;++j)if(saved[j]==player.Index) {
            leaf::Advance_Fog_Ages_CC(mask);break;
        }
    }
    // Publish only after all allocation, construction and saved-age work succeeds.
    auto* old_masks=masks;const auto old_count=count;
    masks=pending.Masks;count=pending.Count;
    pending.Masks=old_masks;pending.Count=old_count;
    width=final_width;height=final_height;
}
}
