#include "game/ui/ui_scenes.hpp"
#include "game/foundation/memory.hpp"
#include "leaf_api_cu.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include <windows.h>
#include <bit>
#include <cstddef>
#include <cstdint>
namespace {
struct RenderVectorCU {void* Vtable;void** Items;std::uint32_t Count,PackedCapacity;};
static_assert(offsetof(RenderVectorCU,Items)==8 && offsetof(RenderVectorCU,Count)==0x10 && offsetof(RenderVectorCU,PackedCapacity)==0x14);
}
namespace leaf {
void Destroy_Secondary_Render_Vector_Items_CU(void*,void* object) {
    auto* vector=static_cast<RenderVectorCU*>(object);std::uint32_t counter=0;std::uint64_t index=0;
    if(std::bit_cast<std::int32_t>(vector->Count)>0)do {
        Remove_From_Six_Render_Lists_CE(engine::ui::Primary_UI_Scene<void*>(),vector->Items[index]);
        auto* item=vector->Items[index];
        if(item)reinterpret_cast<void(*)(void*,std::uint32_t)>((*static_cast<void***>(item))[0])(item,1);
        // Refresh after callbacks, but retire only the same successfully deleted child.
        if(index<vector->Count && vector->Items[index]==item)vector->Items[index]=nullptr;
        ++counter;++index;
    }while(std::bit_cast<std::int32_t>(counter)<std::bit_cast<std::int32_t>(vector->Count));
    auto* items=vector->Items;
    if(items) {
        if(vector->PackedCapacity&0x80000000U)HeapFree(GetProcessHeap(),0,items);
        else foundation::Deallocate(items);
        vector->PackedCapacity&=0x80000000U;vector->Items=nullptr;vector->Count=0;
    }
}
REIMPL_REPLACE(0x1401f7020,Destroy_Secondary_Render_Vector_Items_CU);
}
