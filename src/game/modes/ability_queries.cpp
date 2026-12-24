#include "game/leaf/leaf_pe/leaf_api_pe.hpp"
#include "game/leaf/leaf_pa/leaf_api_pa.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/leaf/leaf_c/leaf_c.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ip/leaf_api_ip.hpp"
#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/lua/script/game_interfaces.hpp"
#include "game/collision/collision_common.hpp"
#include "core/hook.hpp"
#define FIELD(T,F,O) static_assert(offsetof(T,F)==O)
namespace {
template<class F> F Slot(void* p,std::size_t n){return (*static_cast<F**>(p))[n];}
struct ModeEntry { std::uint8_t Unknown[0x18]; void* Object; };
FIELD(ModeEntry, Object, 0x18);
struct ModeOwner { std::uint8_t Unknown[0x1c]; std::int32_t Kind; std::uint8_t Unknown20[0x18]; game::GameModeClass* Mode; std::uint8_t Unknown40[8]; ModeEntry** Items; std::int32_t Count; };
FIELD(ModeOwner, Kind, 0x1c); FIELD(ModeOwner, Mode, 0x38); FIELD(ModeOwner, Items, 0x48); FIELD(ModeOwner, Count, 0x50);
struct RegistryOwner { std::uint8_t Pad[0x18]; void* Registry; };
FIELD(RegistryOwner,Registry,0x18);
struct SelectedObject { std::uint8_t Pad[0x335]; std::uint8_t InterfaceIndex; };
FIELD(SelectedObject,InterfaceIndex,0x335);
struct TacticalOwner {
    std::uint8_t Pad0[0x38]; game::GameModeClass* Mode; std::uint8_t Pad40[0x70];
    std::uint8_t Disabled; std::uint8_t PadB1[0x134]; std::uint8_t Unconditional;
};
FIELD(TacticalOwner, Mode, 0x38); FIELD(TacticalOwner, Disabled, 0xb0); FIELD(TacticalOwner, Unconditional, 0x1e5);

}
#undef FIELD
namespace leaf_c {
void* Item_After_Match(PointerArrayOwner* self, void* key) {
    const auto last = static_cast<std::int32_t>(static_cast<std::uint32_t>(self->Count) - 1u);
    if (last <= 0) {
        return nullptr;
    }
    for (std::int32_t i = 0; i < last; ++i) {
        if (self->Items[i] == key) {
            return self->Items[i + 1];
        }
    }
    return nullptr;
}
REIMPL_REPLACE(0x14028aa00, leaf_c::Item_After_Match);
}
namespace leaf {
void* Next_Mode_Record_PA(void* self) {
    auto* owner = static_cast<ModeOwner*>(self);
    // GameModeClass slots 30/28 (game_interfaces.hpp), bool / int32.
    if (!owner->Mode || !owner->Mode->Is_Tactical()) return nullptr;
    const auto limit = owner->Count - 1;
    if (limit <= 0) return nullptr;
    std::int32_t next = 1;
    for (std::int32_t i = 0; i < limit; ++i, ++next) {
        if (owner->Items[i] != reinterpret_cast<ModeEntry*>(owner->Mode)) continue;
        auto* entry = owner->Items[next];
        if (!entry) return nullptr;
        auto kind = owner->Mode ? static_cast<std::int32_t>(owner->Mode->Get_Sub_Mode_Type()) : owner->Kind;
        if (kind == 2) return Get_Item_470_If_Count_Positive_Entry(entry->Object);
        kind = owner->Mode ? static_cast<std::int32_t>(owner->Mode->Get_Sub_Mode_Type()) : owner->Kind;
        if (kind == 1) return Get_Head_If_Count_Entry(entry->Object);
        return nullptr;
    }
    return nullptr;
}
REIMPL_REPLACE(0x14028a7a0, leaf::Next_Mode_Record_PA);
void* Find_Next_Mode_Object_PE(void* self) {
    auto* owner=static_cast<ModeOwner*>(self); if(!owner->Mode) return nullptr;
    auto* record=static_cast<std::uint32_t*>(Next_Mode_Record_PA(self)); if(!record) return nullptr;
    if(!owner->Mode->Is_Tactical()) return nullptr; // GameModeClass slot 30.
    auto* next=leaf_c::Item_After_Match(static_cast<leaf_c::PointerArrayOwner*>(self),owner->Mode); if(!next) return nullptr;
    // GameModeClass slot 31: Galactic 14017dc70, Land/Space 14013b7d0, bool(this).
    if(!Slot<bool(*)(void*)>(next,31)(next)) return nullptr;
    void* object=collision::Find_Object_By_Id(static_cast<RegistryOwner*>(next)->Registry,*record);
    if(!object || static_cast<SelectedObject*>(object)->InterfaceIndex==0xff) return nullptr;
    return object;
}
REIMPL_REPLACE(0x14028a890,leaf::Find_Next_Mode_Object_PE);
bool Is_Unblocked_Tactical_Owner_NA(void* self) {
    auto* owner = static_cast<TacticalOwner*>(self);
    // GameModeClass slot 30: 14013b7d0 / 14017dc70, bool(self).
    if (!owner->Mode || !owner->Mode->Is_Tactical()) return false;
    if (owner->Unconditional == 1) return true;
    if (leaf_c::Item_After_Match(static_cast<leaf_c::PointerArrayOwner*>(self), owner->Mode)) return false;
    return owner->Disabled == 0;
}
REIMPL_REPLACE(0x14028afb0, leaf::Is_Unblocked_Tactical_Owner_NA);
}
