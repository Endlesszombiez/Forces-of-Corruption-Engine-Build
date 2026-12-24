#include "game/modes/manager.hpp"
#include "game/events/ev_b/set_ability_autofire_event.hpp"
#include "game/net/bit_stream.hpp"

#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_vo/leaf_api_vo.hpp"
#include "game/leaf/leaf_wc/leaf_api_wc.hpp"

namespace collision {
// Object registry lookup by id (0x1402aca60), recovered in collision/object_lookup.cpp.
void* Find_Object_By_Id(void* registry, std::uint32_t id);
}  // namespace collision

SetAbilityAutofireEventClass::SetAbilityAutofireEventClass() {
    Type = kEventType;
    Ability_ID = 0;
    // The original leaves Id_Count and Enable_Flag untouched until initialization
    // or unpack. The native member owns the same zero-capacity vector layout.
}
REIMPL_CONSTRUCTOR(0x1404b3580, SetAbilityAutofireEventClass);

// Native member destruction frees Object_IDs before the base's Targets.
SetAbilityAutofireEventClass::~SetAbilityAutofireEventClass() = default;
REIMPL_DELETING_DESTRUCTOR(0x1404b35c0, SetAbilityAutofireEventClass);

// For each id in Object_IDs: look the object up on the object manager (the
// global at 0x140b15418, manager at +0x18). When the object has no parent or
// its parent's byte at +0x348 is -1, and 0x1403986b0 accepts the ability id,
// apply 0x1403a78b0 with the enable flag and the 0xbeef tag.
void SetAbilityAutofireEventClass::Execute() {
    std::uint8_t* game = *engine::modes::Manager_Field<std::uint8_t*,0x38>();
    void* manager = *reinterpret_cast<void**>(game + 0x18);
    for (std::int32_t i = 0; i < Object_IDs.ActiveCount; ++i) {
        void* object = collision::Find_Object_By_Id(manager, static_cast<std::uint32_t>(Object_IDs.Vector[i]));
        if (object == nullptr) continue;
        // Byte offsets: the object's parent pointer at +0x2b0 and its byte at +0x348.
        std::uint8_t* parent = *reinterpret_cast<std::uint8_t**>(static_cast<std::uint8_t*>(object) + 0x2b0);
        if (parent != nullptr && static_cast<std::int8_t>(parent[0x348]) != -1) continue;
        if (!static_cast<bool>(leaf::Has_Unit_Ability_VO(object, Ability_ID))) continue;
        leaf::Set_Ability_State_WC(object, Ability_ID, Enable_Flag, 0xbeef);
    }
}
REIMPL_METHOD(0x1404b3860, SetAbilityAutofireEventClass, Execute);

// A failed base pack, count or id write ends the event early (no ability or
// flag bits follow). The ids are written up to Id_Count, not ActiveCount.
bool SetAbilityAutofireEventClass::Pack(BitStreamClass* stream) {
    if (stream == nullptr) return false;
    bool ok = ScheduledEventClass::Pack(stream);
    if (!ok) return false;
    ok &= stream->Write_Bits(static_cast<std::uint32_t>(Id_Count), 7);
    if (!ok) return false;
    for (std::int32_t i = 0; i < Id_Count; ++i) {
        ok &= stream->Write_Bits(static_cast<std::uint32_t>(Object_IDs.Vector[i]), 0x20);
        if (!ok) return false;
    }
    ok &= stream->Write_Bits(static_cast<std::uint32_t>(Ability_ID), 7);
    if (!ok) return false;
    ok &= stream->Write_Bits(static_cast<std::uint32_t>(Enable_Flag), 1);
    return ok;
}
REIMPL_METHOD(0x1404b3790, SetAbilityAutofireEventClass, Pack);

// Growth of Object_IDs follows the original: when ActiveCount reaches VectorMax
// the list grows to VectorMax + max(VectorMax / 10 (rounded toward zero via the
// magic multiply), 10). A zero count returns true at once, with no ability or
// flag bits. The ability read is skipped when the stream is short, but the flag
// read still fails the unpack if it cannot be read.
bool SetAbilityAutofireEventClass::Unpack(BitStreamClass* stream) {
    if (stream == nullptr) return false;
    if (!ScheduledEventClass::Unpack(stream)) return false;
    if (!stream->Can_Read_Bits(7)) return false;
    Id_Count = static_cast<std::int32_t>(stream->Read_Bits(7));
    if (Id_Count == 0) return true;
    if (!stream->Can_Read_Bits(Id_Count * 0x20)) return false;
    for (std::int32_t i = 0; i < Id_Count; ++i) {
        const auto value = static_cast<std::int32_t>(stream->Read_Bits(0x20));
        const std::int32_t max = Object_IDs.VectorMax;
        if (Object_IDs.ActiveCount >= max) {
            // (0x66666667 * max) >> 32, then / 4 rounded toward zero.
            const std::int64_t product = static_cast<std::int64_t>(0x66666667) * max;
            std::int32_t extra = static_cast<std::int32_t>(product >> 32) >> 2;
            extra += static_cast<std::int32_t>(static_cast<std::uint32_t>(extra) >> 31);
            if (extra < 10) extra = 10;
            const auto new_max = static_cast<std::int32_t>(static_cast<std::uint32_t>(extra) + static_cast<std::uint32_t>(max));
            // Original 0x140021ec0 (recovered): set_count 0, copy_old 1.
            foundation::set_dword_vector_capacity(&Object_IDs, static_cast<std::uint32_t>(new_max), 0, 1);
        }
        Object_IDs.Vector[Object_IDs.ActiveCount] = value;
        ++Object_IDs.ActiveCount;
    }
    if (stream->Can_Read_Bits(7)) {
        Ability_ID = static_cast<std::int32_t>(stream->Read_Bits(7));
    }
    if (!stream->Can_Read_Bits(1)) return false;
    Enable_Flag = static_cast<std::uint8_t>(stream->Read_Bits(1) & 1);
    return true;
}
REIMPL_METHOD(0x1404b3610, SetAbilityAutofireEventClass, Unpack);

namespace events {

EventClass* Create_Set_Ability_Autofire_Event() {
    return new SetAbilityAutofireEventClass();
}
REIMPL_REPLACE(0x1404b3510, Create_Set_Ability_Autofire_Event);

std::int32_t Set_Ability_Autofire_Event_Type() {
    return SetAbilityAutofireEventClass::kEventType;
}
REIMPL_REPLACE(0x1404b3570, Set_Ability_Autofire_Event_Type);

}  // namespace events
