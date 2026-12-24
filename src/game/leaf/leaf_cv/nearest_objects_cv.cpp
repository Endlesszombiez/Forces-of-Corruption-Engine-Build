#include "game/simulation/owner_filter.hpp"
#include "leaf_api_cv.hpp"
#include "core/hook.hpp"
#include "game/gameobject/go_b/go_b.hpp"
#include <cstddef>
#include <cstdint>
#include <limits>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_xs/leaf_api_xs.hpp"
namespace {
struct SearchNode { SearchNode* Next; SearchNode* Previous; void* Unknown10; void* EmbeddedObject; };
static_assert(offsetof(SearchNode,EmbeddedObject)==0x18);
struct SearchOwner { std::uint8_t Unknown00[0x40]; SearchNode Sentinel; };
static_assert(offsetof(SearchOwner,Sentinel.Previous)==0x48);
struct SearchObject {
    std::uint8_t Unknown00[0x58]; std::int32_t Owner;
    std::uint8_t Unknown5c[0x1c]; float Position[3];
    std::uint8_t Unknown84[0x2b1]; std::int8_t Theater;
    std::uint8_t Unknown336[0x6a]; std::uint8_t Flags;
};
static_assert(offsetof(SearchObject,Owner)==0x58);
static_assert(offsetof(SearchObject,Position)==0x78);
static_assert(offsetof(SearchObject,Theater)==0x335);
static_assert(offsetof(SearchObject,Flags)==0x3a0);
void* Nearest(SearchNode* node,SearchNode* sentinel,SearchObject* reference,void* excluded) {
    double best_distance=std::numeric_limits<double>::max();
    void* best=nullptr;
    while(node!=sentinel) {
        auto* object=node->EmbeddedObject?reinterpret_cast<SearchObject*>(reinterpret_cast<std::uintptr_t>(node->EmbeddedObject)-0x18):nullptr;
        // Null embedded entries retain the native dereference unless excluded.
        if(object!=excluded && !(object->Flags&2) && object->Owner!=-1 && object->Theater!=-1 && static_cast<std::uint8_t>(leaf::Object_Passes_Owner_Filter_XS(object))!=0) {
            float point[3]{reference->Position[0],reference->Position[1],reference->Position[2]};
            const double distance=gameobject::Get_Squared_Distance_To_Point(reinterpret_cast<GameObjectClass*>(object),point);
            if(distance<best_distance) { best_distance=distance; best=object; }
        }
        node=node->Previous;
    }
    return best;
}
}
namespace leaf {
// Original names unknown. The filter uses global owner/mode selectors which
// intentionally remain set after the scan and can change during callbacks.
void* Find_Nearest_Eligible_Object_CV(void* self,void* reference,void* excluded) {
    auto* owner=static_cast<SearchOwner*>(self); auto* first=owner->Sentinel.Previous;
    engine::simulation::Owner_Filter().Alternate=0;
    engine::simulation::Owner_Filter().Owner=-2;
    return Nearest(first,&owner->Sentinel,static_cast<SearchObject*>(reference),excluded);
}
REIMPL_REPLACE(0x1402a8dd0,Find_Nearest_Eligible_Object_CV);
void* Find_Nearest_Eligible_Owner_Object_CV(void* self,void* reference,std::int32_t player,void* excluded) {
    auto* owner=static_cast<SearchOwner*>(self); auto* first=owner->Sentinel.Previous;
    engine::simulation::Owner_Filter().Alternate=0;
    engine::simulation::Owner_Filter().Owner=player;
    return Nearest(first,&owner->Sentinel,static_cast<SearchObject*>(reference),excluded);
}
REIMPL_REPLACE(0x1402a9dd0,Find_Nearest_Eligible_Owner_Object_CV);
void* Find_Nearest_Eligible_Any_Owner_Object_CV(void* self,void* reference,void* excluded) {
    auto* owner=static_cast<SearchOwner*>(self); auto* first=owner->Sentinel.Previous;
    engine::simulation::Owner_Filter().Alternate=0;
    engine::simulation::Owner_Filter().Owner=-1;
    return Nearest(first,&owner->Sentinel,static_cast<SearchObject*>(reference),excluded);
}
REIMPL_REPLACE(0x1402a9ee0,Find_Nearest_Eligible_Any_Owner_Object_CV);
void* Find_Nearest_Eligible_Alternate_Object_CV(void* self,void* reference,std::int32_t player,void* excluded) {
    auto* owner=static_cast<SearchOwner*>(self); auto* first=owner->Sentinel.Previous;
    engine::simulation::Owner_Filter().Alternate=1;
    engine::simulation::Owner_Filter().Owner=player;
    return Nearest(first,&owner->Sentinel,static_cast<SearchObject*>(reference),excluded);
}
REIMPL_REPLACE(0x1402aa400,Find_Nearest_Eligible_Alternate_Object_CV);
}
