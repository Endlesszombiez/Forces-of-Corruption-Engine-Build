#include "game/ui/ui_scenes.hpp"
#include "leaf_api_cw.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "core/hook.hpp"
#include <Windows.h>
#include <bit>
#include <cstddef>
#include <cstdint>
namespace {
struct SelectionRenderableCW;
struct SelectionRenderVTableCW {void* (*Destroy)(SelectionRenderableCW*,std::uint32_t);};
struct SelectionRenderableCW {SelectionRenderVTableCW* VTable;};
struct SelectionRenderOwnerCW {std::uint8_t Unknown00[0x20];SelectionRenderableCW** Items;std::int32_t Count;std::uint32_t Allocation;};
static_assert(offsetof(SelectionRenderOwnerCW,Items)==0x20 && offsetof(SelectionRenderOwnerCW,Count)==0x28 && offsetof(SelectionRenderOwnerCW,Allocation)==0x2c);
}
namespace leaf {
// Original name unknown. Destroy and unregister the current selection visuals.
void Clear_Selection_Renderables_CW(void* self) {
    auto* owner=static_cast<SelectionRenderOwnerCW*>(self);
    if(owner->Count<=0)return;
    std::uint64_t offset=0;std::uint32_t index=0;
    do {
        if(auto* item=owner->Items[offset]) {
            if(auto* renderer=engine::ui::Primary_UI_Scene<void*>())Remove_From_Six_Render_Lists_CE(renderer,item);
            if(auto* current=owner->Items[offset])current->VTable->Destroy(current,1);
            owner->Items[offset]=nullptr;
        }
        ++offset;++index;
    } while(std::bit_cast<std::int32_t>(index)<owner->Count);
    if(auto* allocation=owner->Items) {
        if(owner->Allocation&0x80000000U)HeapFree(GetProcessHeap(),0,allocation);
        else reimpl::call<void>(0x140769c94,allocation);
        owner->Allocation&=0x80000000U;
        owner->Items=nullptr;owner->Count=0;
    }
}
REIMPL_REPLACE(0x14003d950,Clear_Selection_Renderables_CW);
}
