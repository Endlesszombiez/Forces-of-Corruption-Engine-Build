#include "game/events/ev_b/production_event.hpp"
#include "game/net/bit_stream.hpp"
#include "game/foundation/memory.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_yt/leaf_api_yt.hpp"

void* ProductionEventClass::operator new(std::size_t bytes) {return foundation::Allocate(bytes);}
void ProductionEventClass::operator delete(void* object) noexcept {foundation::Deallocate_Sized(object,sizeof(ProductionEventClass));}

ProductionEventClass::ProductionEventClass() {
    Type = kEventType;

}

REIMPL_CONSTRUCTOR(0x140523f50, ProductionEventClass);

void ProductionEventClass::Execute() {
    leaf::Process_Tactical_Production_YT(this);
}

bool ProductionEventClass::Pack(BitStreamClass* stream) {
    if (stream == nullptr) return false;
    bool ok = ScheduledEventClass::Pack(stream);
    ok &= stream->Write_Bits(static_cast<std::uint32_t>(Field_0x48), 0x10);
    ok &= stream->Write_Bits(static_cast<std::uint32_t>(Field_0x4c), 0x20);
    ok &= stream->Write_Bits(static_cast<std::uint32_t>(Field_0x50), 8);
    ok &= stream->Write_Bits(static_cast<std::uint32_t>(Flag_0x54), 1);
    ok &= stream->Write_Bits(static_cast<std::uint32_t>(Field_0x58), 4);
    ok &= stream->Write_Bits(static_cast<std::uint32_t>(Field_0x5c), 4);
    return ok;
}
REIMPL_METHOD(0x140524070, ProductionEventClass, Pack);

// A failed base unpack does not stop the reads; the result is still the base
// result. A value of 0xf in either 4-bit field is stored as -1.
bool ProductionEventClass::Unpack(BitStreamClass* stream) {
    if (stream == nullptr) return false;
    bool ok = ScheduledEventClass::Unpack(stream);
    if (!stream->Can_Read_Bits(0x30)) return false;
    Field_0x48 = static_cast<std::int32_t>(stream->Read_Bits(0x10));
    Field_0x4c = static_cast<std::int32_t>(stream->Read_Bits(0x20));
    Field_0x50 = static_cast<std::int32_t>(stream->Read_Bits(8));
    Flag_0x54 = static_cast<std::uint8_t>(stream->Read_Bits(1) & 1);
    Field_0x58 = static_cast<std::int32_t>(stream->Read_Bits(4));
    Field_0x5c = static_cast<std::int32_t>(stream->Read_Bits(4));
    if (Field_0x58 == 0xf) Field_0x58 = -1;
    if (Field_0x5c == 0xf) Field_0x5c = -1;
    return ok;
}
REIMPL_METHOD(0x140523f80, ProductionEventClass, Unpack);

namespace events {

EventClass* Create_Production_Event() {
    return new ProductionEventClass();
}
REIMPL_REPLACE(0x140523f10, Create_Production_Event);

std::int32_t Production_Event_Type() {
    return ProductionEventClass::kEventType;
}

}  // namespace events
