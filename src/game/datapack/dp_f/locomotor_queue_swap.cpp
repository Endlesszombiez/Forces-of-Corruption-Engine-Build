#include "game/datapack/dp_f/locomotor_data_pack.hpp"
#include "game/gameobject/game_object.hpp"
#include <utility>

// Original name unknown. Queue paths may be exchanged only within the same
// saved association. Copy assignment preserves each vector's owned storage.
void Swap_Locomotor_Queued_Paths(GameObjectClass* first, GameObjectClass* second) {
    if (!first || !second || !first->LocomotorData || !second->LocomotorData) return;
    auto* left=first->LocomotorData;
    auto* right=second->LocomotorData;
    if (left->Value_1f0 != right->Value_1f0) return;
    const auto old_records=left->Records_f8;
    if (left != right) left->Records_f8=right->Records_f8;
    right->Records_f8=old_records;
    std::swap(left->Parts_110.First,right->Parts_110.First);
    const auto old_x=left->Parts_110.Second;
    const auto old_y=left->Parts_118.First;
    const auto old_z=left->Parts_118.Second;
    left->Parts_110.Second=right->Parts_110.Second;
    left->Parts_118.First=right->Parts_118.First;
    left->Parts_118.Second=right->Parts_118.Second;
    right->Parts_110.Second=old_x;
    right->Parts_118.First=old_y;
    right->Parts_118.Second=old_z;
    auto* left_element=static_cast<LocomotorElement*>(leaf::Keyed_Record_Find_From_Back(left,1));
    auto* right_element=static_cast<LocomotorElement*>(leaf::Keyed_Record_Find_From_Back(right,1));
    if (left_element && right_element) std::swap(left_element->Value_68,right_element->Value_68);
    left->Value_275=0;
    right->Value_275=0;
}
REIMPL_REPLACE(0x140554660, Swap_Locomotor_Queued_Paths);
