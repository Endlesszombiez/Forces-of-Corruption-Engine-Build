#include "game/events/ev_b/move_to_object_event.hpp"
#include "game/net/bit_stream.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_aba/leaf_api_aba.hpp"

MoveToObjectEventClass::MoveToObjectEventClass() {
    Type = kEventType;
    reimpl::use_original_vtable(this, kVTable);
    Target_Count = 0;
}

void MoveToObjectEventClass::Execute() {
    leaf::Start_Event_Hyperspace_ABA(this);
}

// Writes stop at the first failed target id; the base result is ANDed in.
bool MoveToObjectEventClass::Pack(BitStreamClass* stream) {
    if (stream == nullptr) return false;
    bool ok = ScheduledEventClass::Pack(stream);
    ok &= stream->Write_Bits(static_cast<std::uint32_t>(Target_ID), 0x20);
    ok &= stream->Write_Bits(static_cast<std::uint32_t>(Target_Count), 0x20);
    if (ok) {
        for (std::int32_t i = 0; i < Target_Count; ++i) {
            ok &= stream->Write_Bits(static_cast<std::uint32_t>(Target_List[i]), 0x20);
            if (!ok) break;
        }
    }
    return ok;
}
REIMPL_METHOD(0x1403aefc0, MoveToObjectEventClass, Pack);

// The reads run even when the base unpack fails (its result is returned at
// the end), as in the original. Only a short stream returns false early.
bool MoveToObjectEventClass::Unpack(BitStreamClass* stream) {
    if (stream == nullptr) return false;
    bool ok = ScheduledEventClass::Unpack(stream);
    if (!stream->Can_Read_Bits(0x20)) return false;
    Target_ID = static_cast<std::int32_t>(stream->Read_Bits(0x20));
    Target_Count = static_cast<std::int32_t>(stream->Read_Bits(0x20));
    if (Target_Count != 0) {
        const auto bits = static_cast<std::int32_t>(static_cast<std::uint32_t>(Target_Count) << 5);
        if (!stream->Can_Read_Bits(bits)) return false;
        for (std::int32_t i = 0; i < Target_Count; ++i) {
            Target_List[i] = static_cast<std::int32_t>(stream->Read_Bits(0x20));
        }
    }
    return ok;
}
REIMPL_METHOD(0x1403aeee0, MoveToObjectEventClass, Unpack);

namespace events {

EventClass* Create_Move_To_Object_Event() {
    return new MoveToObjectEventClass();
}
REIMPL_REPLACE(0x1403aee00, Create_Move_To_Object_Event);

std::int32_t Move_To_Object_Event_Type() {
    return MoveToObjectEventClass::kEventType;
}

}  // namespace events
