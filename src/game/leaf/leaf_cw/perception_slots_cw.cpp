#include "game/ai/perception_lifetime.hpp"
#include "leaf_api_cw.hpp"
#include "core/hook.hpp"
#include <bit>
#include <cstddef>
#include <cstdint>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_qe/leaf_api_qe.hpp"
namespace {
struct SpacePerceptionCW {void* PrimaryVtable;std::uint8_t Gap8[0xc8];void* SecondaryVtable;std::uintptr_t First,Second,Third,Fourth;};
static_assert(offsetof(SpacePerceptionCW,SecondaryVtable)==0xd0 && offsetof(SpacePerceptionCW,First)==0xd8 && sizeof(SpacePerceptionCW)==0xf8);
struct Context38CW {std::uint8_t Gap0[0x38];void* Target;};
struct Context50CW {std::uint8_t Gap0[0x50];Context38CW* Next;};
struct Context28CW {std::uint8_t Gap0[0x28];Context50CW* Next;};
struct Context90CW {std::uint8_t Gap0[0x90];Context28CW* Next;};
struct SlotOwnerCW {std::uint8_t Gap0[0x20];Context90CW* Context;std::uint8_t Gap28[0x30];void** Objects;void** ObjectsEnd;std::uint8_t Gap68[0xa0];void** Slots;std::uint8_t Gap110[0x10];std::int32_t* Indices;};
static_assert(offsetof(SlotOwnerCW,Objects)==0x58 && offsetof(SlotOwnerCW,ObjectsEnd)==0x60 && offsetof(SlotOwnerCW,Slots)==0x108 && offsetof(SlotOwnerCW,Indices)==0x120);
}
namespace leaf {
// Original constructor name supplied by native RTTI.
void* Construct_Space_Perception_System_CW(void* self,void* context) {
    return engine::ai::Construct_Space_Perception(self,context);
}
REIMPL_REPLACE(0x1406b9a20,Construct_Space_Perception_System_CW);
// Original name unknown. The native helper appends self, not the index.
void Assign_AI_Plan_Slot_Index_CW(void* self,std::int32_t value,void* object) {
    auto* owner=static_cast<SlotOwnerCW*>(self);auto* target=owner->Context->Next->Next->Next->Target;
    if(!target)return;
    auto** objects=owner->Objects;
    const auto difference=std::bit_cast<std::int64_t>(std::uintptr_t(owner->ObjectsEnd)-std::uintptr_t(objects));
    const auto count=std::bit_cast<std::int32_t>(std::uint32_t(difference>>3));
    for(std::int32_t index=0;index<count;++index) if(objects[index]==object && owner->Indices[index]==-1 && !owner->Slots[index]) {
        owner->Indices[index]=value;
        Push_Value_Vector_88_AF(target,std::uint32_t(value),std::uintptr_t(self));return;
    }
}
REIMPL_REPLACE(0x1406bf790,Assign_AI_Plan_Slot_Index_CW);
}
