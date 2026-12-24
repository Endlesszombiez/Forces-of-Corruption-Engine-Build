#include "special_ability_event.hpp"
#include "game/leaf/leaf_abm/leaf_api_abm.hpp"
#include "game/leaf/leaf_kl/leaf_api_kl.hpp"
#include "game/leaf/leaf_le/leaf_api_le.hpp"
#include "game/leaf/leaf_nd/leaf_api_nd.hpp"
#include "game/leaf/leaf_pu/leaf_api_pu.hpp"
#include "game/leaf/leaf_to/leaf_api_to.hpp"

SpecialAbilityEventClass::SpecialAbilityEventClass() {
    Type=kEventType;
    leaf::Init_Pair_From_Value_LE_Entry(Slice,0);
    leaf::Construct_List_Record_LE_Entry(Neutralize,nullptr);
    leaf::Init_Object_With_Two_Vectors_And_Name_LE_Entry(Corruption);
}
SpecialAbilityEventClass::~SpecialAbilityEventClass() {
    leaf::Clear_Type_Selection_PU(Corruption);
    leaf::Destroy_List_Record_KL(Neutralize);
}
void SpecialAbilityEventClass::Execute() {
    leaf::Execute_Special_Ability_Event_ABM(this);
}
bool SpecialAbilityEventClass::Pack(BitStreamClass* stream) {
    return leaf::SpecialAbilityEventClass_Pack_ND(this,stream)!=0;
}
bool SpecialAbilityEventClass::Unpack(BitStreamClass* stream) {
    return leaf::Unpack_Command_Event_TO(this,stream);
}
