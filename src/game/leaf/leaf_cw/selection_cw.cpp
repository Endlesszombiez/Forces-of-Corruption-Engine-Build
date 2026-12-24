#include "leaf_api_cw.hpp"
#include "core/hook.hpp"
#include "game/statics/static_templates.hpp"
#include <cstddef>
#include <cstdint>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_tv/leaf_api_tv.hpp"
#include "game/leaf/leaf_tr/leaf_api_tr.hpp"
#include "game/leaf/leaf_xu/leaf_api_xu.hpp"
namespace {
struct SelectionOwnerCW {std::uint8_t Unknown00[0x48];void** Selected;std::int32_t Count;};
struct SelectionObjectCW {std::uint8_t Unknown00[0x298];void* Type;};
static_assert(offsetof(SelectionOwnerCW,Selected)==0x48 && offsetof(SelectionOwnerCW,Count)==0x50);
static_assert(offsetof(SelectionObjectCW,Type)==0x298);
}
namespace leaf {
// Original name unknown. Shift toggles one object; Control selects its type.
void Select_Object_With_Modifiers_CW(void* self,void* object,std::uint8_t notify) {
    auto* selection=static_cast<SelectionOwnerCW*>(self);
    if(statics::Is_Key_Down<0x10>()) {
        auto* entry=selection->Selected;
        if(entry) {
            const std::int64_t count=selection->Count;
            for(std::int64_t index=0;index<count;++index,++entry) {
                if(*entry==object) {
                    leaf::Remove_Selection_TR(self,object,std::uint8_t{1});
                    return;
                }
            }
        }
        leaf::Add_Selected_Object_XU(self,object,std::uint8_t{1},notify);
    } else if(statics::Is_Key_Down<0x11>()) {
        leaf::Select_All_Of_Type_TV(self,static_cast<SelectionObjectCW*>(object)->Type,notify);
    } else {
        leaf::Add_Selected_Object_XU(self,object,std::uint8_t{0},notify);
    }
}
REIMPL_REPLACE(0x14003a0e0,Select_Object_With_Modifiers_CW);
}
