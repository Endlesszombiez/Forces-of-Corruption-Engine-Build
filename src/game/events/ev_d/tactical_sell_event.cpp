#include "game/modes/manager.hpp"
#include "game/events/ev_d/tactical_sell_event.hpp"
#include "game/net/bit_stream.hpp"

#include "game/events/ev_d/object_lookup_access.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_aaa/leaf_api_aaa.hpp"

TacticalSellEventClass::TacticalSellEventClass() {
    Object_ID = 0x3fffff;
    Type = kEventType;
}
REIMPL_CONSTRUCTOR(0x140689810, TacticalSellEventClass);

// The object is looked up by id (0x1402aca60) in the list at game+0x18, where
// game is the object at 0x140b15418. Its virtual slot 2 (+0x10) is called with
// 0x2b to get a sub-object, which 0x1405248b0 then receives with the object.
void TacticalSellEventClass::Execute() {
    auto* game = *engine::modes::Manager_Field<std::uint8_t*,0x38>();
    auto* object = static_cast<std::uint8_t*>(
        collision::Find_Object_By_Id(*reinterpret_cast<void**>(game + 0x18), static_cast<std::uint32_t>(Object_ID)));
    if (object == nullptr) return;
    using Make = std::uint8_t* (*)(void*, std::int32_t);
    auto make = *reinterpret_cast<Make*>(*reinterpret_cast<std::uint8_t**>(object) + 0x10);
    auto* sub = make(object, 0x2b);
    if (sub == nullptr) return;
    leaf::Sell_Tactical_Object_AAA(sub, object);
}
REIMPL_METHOD(0x140689920, TacticalSellEventClass, Execute);

// Scheduled base, then Object_ID (32 bits).
bool TacticalSellEventClass::Pack(BitStreamClass* stream) {
    if (stream == nullptr) return false;
    bool ok = ScheduledEventClass::Pack(stream);
    ok &= stream->Write_Bits(static_cast<std::uint32_t>(Object_ID), 0x20);
    return ok;
}
REIMPL_METHOD(0x1406898c0, TacticalSellEventClass, Pack);

// Object_ID is read whenever 32 bits fit, even when the base unpack failed;
// the return value is the base result.
bool TacticalSellEventClass::Unpack(BitStreamClass* stream) {
    if (stream == nullptr) return false;
    bool ok = ScheduledEventClass::Unpack(stream);
    if (!stream->Can_Read_Bits(0x20)) return false;
    Object_ID = static_cast<std::int32_t>(stream->Read_Bits(0x20));
    return ok;
}
REIMPL_METHOD(0x140689840, TacticalSellEventClass, Unpack);

namespace events {

EventClass* Create_Tactical_Sell_Event() {
    return new TacticalSellEventClass();
}
REIMPL_REPLACE(0x1406897b0, Create_Tactical_Sell_Event);

std::int32_t Tactical_Sell_Event_Type() {
    return TacticalSellEventClass::kEventType;
}
REIMPL_REPLACE(0x140689800, Tactical_Sell_Event_Type);

}  // namespace events
