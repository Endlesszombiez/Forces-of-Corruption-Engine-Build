#include "game/modes/manager.hpp"
#include "leaf_api_cx.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_h/leaf_h.hpp"
#include <bit>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <string>
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_vz/leaf_api_vz.hpp"
namespace {
// Native stat modifier entries carry an object key after a 16-byte payload.
struct ModifierEntryCX {std::uint8_t Payload[0x10];leaf_h::RecordKey Key;};
struct ModifierVectorCX {ModifierEntryCX* Begin;ModifierEntryCX* End;ModifierEntryCX* Capacity;};
struct ModifierFilterCX {std::string Name;};
struct ModifierAbilityCX {std::uint8_t Gap0[0x17c];std::int32_t Kind;ModifierFilterCX* Begin;ModifierFilterCX* End;};
static_assert(sizeof(ModifierEntryCX)==0x30 && offsetof(ModifierEntryCX,Key)==0x10);
static_assert(sizeof(ModifierFilterCX)==0x20 && offsetof(ModifierAbilityCX,Kind)==0x17c && offsetof(ModifierAbilityCX,Begin)==0x180 && offsetof(ModifierAbilityCX,End)==0x188);
std::uint32_t RemoveMatchingCX(ModifierVectorCX* entries,const leaf_h::RecordKey* key) {
    auto* current=entries->Begin;if(current==entries->End)return 0;
    auto* next=current+1;std::uint32_t removed=0;
    while(current!=entries->End) {
        if(leaf_h::Record_Key_Equal(&current->Key,key)) {
            auto* end=entries->End;
            if(next!=end) {
                auto* source=next;auto* destination=current;
                do {
                    // Native MOVUPS copies the whole 48-byte record, including
                    // both object-key padding words, before clearing the tail.
                    std::memcpy(destination,source,0x10);
                    std::memcpy(reinterpret_cast<std::uint8_t*>(destination)+0x10,reinterpret_cast<const std::uint8_t*>(source)+0x10,0x10);
                    std::memcpy(reinterpret_cast<std::uint8_t*>(destination)+0x20,reinterpret_cast<const std::uint8_t*>(source)+0x20,0x10);
                    ++destination;++source;
                }while(source!=end);
                end=entries->End;
            }
            leaf::Clear_Object_Key_Record(&end[-1].Key);--entries->End;++removed;
        }else {++current;++next;}
    }
    return removed;
}
void* FindModifierOwnerCX(std::int32_t player) {
    auto* manager=*engine::modes::Manager_Field<void*,0x38>();if(!manager)return nullptr;
    auto** vtable=*static_cast<void***>(manager);
    return reinterpret_cast<void*(*)(void*,std::int32_t)>(vtable[0x220/8])(manager,player);
}
}
namespace leaf {
// Original names unknown. FindWeakness reports whether a matching modifier
// was removed; BountyOnFaction's native return byte is always zero.
bool Remove_Find_Weakness_Modifiers_CX(void* self,void* object,std::int32_t player) {
    auto* target=FindModifierOwnerCX(player);if(!target)return false;
    leaf_h::RecordKey temporary;
    auto* key=static_cast<leaf_h::RecordKey*>(Init_Object_Key_From_Name(self,&temporary,object,0));
    auto* entries=static_cast<ModifierVectorCX*>(leaf::Tree_Vector_Value_TA(target,&static_cast<ModifierAbilityCX*>(self)->Kind));
    const auto removed=RemoveMatchingCX(entries,key);Clear_Object_Key_Record(&temporary);
    return std::bit_cast<std::int32_t>(removed)>0;
}
REIMPL_REPLACE(0x1406faf60,Remove_Find_Weakness_Modifiers_CX);
std::uint8_t Remove_Bounty_Faction_Modifiers_CX(void* self,void* object,std::int32_t player) {
    auto* target=FindModifierOwnerCX(player);if(!target)return 0;
    auto* owner=static_cast<ModifierAbilityCX*>(self);auto* filter=owner->Begin;
    while(filter!=owner->End) {
        if(auto* modifiers=static_cast<void*>(leaf::Find_Or_Add_Lowercase_Key_Map_VZ(target,filter))) {
            leaf_h::RecordKey temporary;
            auto* key=static_cast<leaf_h::RecordKey*>(Init_Object_Key_From_Name(self,&temporary,object,0));
            auto* entries=static_cast<ModifierVectorCX*>(leaf::Tree_Vector_Value_TA(modifiers,&owner->Kind));
            RemoveMatchingCX(entries,key);Clear_Object_Key_Record(&temporary);
        }
        ++filter;
    }
    return 0;
}
REIMPL_REPLACE(0x1406f20b0,Remove_Bounty_Faction_Modifiers_CX);
}
