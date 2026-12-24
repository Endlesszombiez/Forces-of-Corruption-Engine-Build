#include "game/simulation/frame_information.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/players/registry_access.hpp"
#include "game/events/ev_d/frame_info_event.hpp"
#include "game/net/bit_stream.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_tb/leaf_api_tb.hpp"

FrameInfoEventClass::FrameInfoEventClass() {
    Type = kEventType;
}

REIMPL_CONSTRUCTOR(0x1404c1b00, FrameInfoEventClass);
REIMPL_DELETING_DESTRUCTOR(0x1404c1b30, FrameInfoEventClass);

// Sends the frame information to the other machines when the event was
// created on another player's machine (the local player test, 0x140294a70,
// then 0x14027d400 on the object at 0x140b0a320).
void FrameInfoEventClass::Execute() {
    if (static_cast<std::int32_t>(leaf::Current_Pointer_Field_4C(::players::Primary_Field<void>())) == PlayerID) return;
    engine::simulation::Register_Frame_Information(engine::simulation::Synchronizer_Field<void,0x0>(), PlayerID, Field_28, Field_2C, Field_30);
}
REIMPL_METHOD(0x1404c1c80, FrameInfoEventClass, Execute);

// Base, then the three values with widths 26, 22 and 16 (every write runs).
bool FrameInfoEventClass::Pack(BitStreamClass* stream) {
    if (stream == nullptr) return false;
    bool ok = EventClass::Pack(stream);
    ok &= stream->Write_Bits(static_cast<std::uint32_t>(Field_28), 26);
    ok &= stream->Write_Bits(static_cast<std::uint32_t>(Field_2C), 22);
    ok &= stream->Write_Bits(static_cast<std::uint32_t>(Field_30), 16);
    return ok;
}
REIMPL_METHOD(0x1404c1c00, FrameInfoEventClass, Pack);

// The values are read only when the base unpack succeeded and the 64 bits of
// all three fit in the stream.
bool FrameInfoEventClass::Unpack(BitStreamClass* stream) {
    if (stream == nullptr) return false;
    bool ok = EventClass::Unpack(stream);
    if (!ok) return false;
    if (!stream->Can_Read_Bits(0x40)) return false;
    Field_28 = static_cast<std::int32_t>(stream->Read_Bits(26));
    Field_2C = static_cast<std::int32_t>(stream->Read_Bits(22));
    Field_30 = static_cast<std::int32_t>(stream->Read_Bits(16));
    return true;
}
REIMPL_METHOD(0x1404c1b60, FrameInfoEventClass, Unpack);

namespace events {

EventClass* Create_Frame_Info_Event() {
    return new FrameInfoEventClass();
}
REIMPL_REPLACE(0x1404c1ac0, Create_Frame_Info_Event);

}  // namespace events
