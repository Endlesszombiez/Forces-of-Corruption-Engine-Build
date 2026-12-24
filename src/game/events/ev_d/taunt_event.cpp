#include "game/audio/sfx_manager.hpp"
#include "game/events/ev_d/taunt_event.hpp"
#include "game/net/bit_stream.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_xt/leaf_api_xt.hpp"
#include "game/leaf/leaf_v/leaf_api_v.hpp"

TauntEventClass::TauntEventClass() {
    Type = kEventType;
    reimpl::use_original_vtable(this, kVTable);
}

// A taunt with a non-zero id is sent to the GUI: the object at 0x140b27e60 is
// asked for the entry of Taunt_ID (0x1402d4880), then 0x1402d5290 posts the taunt
// with a zero float and two zero ints.
void TauntEventClass::Execute() {
    if (Taunt_ID == 0) return;
    auto* entry = reinterpret_cast<void*>(leaf::Find_Map_Value_For_Key(audio::Primary_Sound_Manager_Field<void,0x0>(),
                                      static_cast<std::uint32_t>(Taunt_ID)));
    if (entry == nullptr) return;
    leaf::Play_SFX_XT(audio::Primary_Sound_Manager_Field<void,0x0>(), entry, 0.0f, 0, 0);
}
REIMPL_METHOD(0x1404d6b50, TauntEventClass, Execute);

// Base, then Taunt_ID (32 bits).
bool TauntEventClass::Pack(BitStreamClass* stream) {
    if (stream == nullptr) return false;
    bool ok = EventClass::Pack(stream);
    ok &= stream->Write_Bits(static_cast<std::uint32_t>(Taunt_ID), 0x20);
    return ok;
}
REIMPL_METHOD(0x1404d6af0, TauntEventClass, Pack);

// Taunt_ID is read only when the base unpack succeeded.
bool TauntEventClass::Unpack(BitStreamClass* stream) {
    if (stream == nullptr) return false;
    bool ok = EventClass::Unpack(stream);
    if (ok) Taunt_ID = static_cast<std::int32_t>(stream->Read_Bits(0x20));
    return ok;
}
REIMPL_METHOD(0x1404d6a90, TauntEventClass, Unpack);

namespace events {

EventClass* Create_Taunt_Event() {
    return new TauntEventClass();
}
REIMPL_REPLACE(0x1404d6a10, Create_Taunt_Event);

std::int32_t Taunt_Event_Type() {
    return TauntEventClass::kEventType;
}
REIMPL_REPLACE(0x1404d6a50, Taunt_Event_Type);

}  // namespace events
