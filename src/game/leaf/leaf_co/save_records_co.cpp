#include "game/leaf/leaf_co/leaf_api_co.hpp"
#include "game/leaf/leaf_ca/leaf_api_ca.hpp"
#include "game/chunk/chunk_writer.hpp"
#include "core/hook.hpp"
#include <cstddef>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_or/leaf_api_or.hpp"
namespace {
struct SaveNodeCO { SaveNodeCO* Next;SaveNodeCO* Previous;void* Value; };
static_assert(offsetof(SaveNodeCO, Value)==0x10);
struct SaveOwnerCO { std::uint8_t Unknown00[0x10];SaveNodeCO* Head;std::uint32_t Value; };
static_assert(offsetof(SaveOwnerCO, Head)==0x10);
static_assert(offsetof(SaveOwnerCO, Value)==0x18);
struct TimedRecordCO { std::uint32_t Words[3];std::uint32_t Unknown0c;std::uint8_t TimedType; };
static_assert(offsetof(TimedRecordCO, TimedType)==0x10);
}
namespace leaf {
// Original name unknown. Failures accumulate without skipping writer callbacks.
std::uint8_t Save_Reference_Collection_CO(void* self,ChunkWriterClass* writer) {
    auto* owner=static_cast<SaveOwnerCO*>(self);
    const std::uint32_t value=owner->Value;
    std::uint8_t ok=writer->Begin_Chunk(0)&1;
    ok&=static_cast<std::uint8_t>(writer->Begin_Micro_Chunk(3));
    ok&=static_cast<std::uint8_t>(writer->Write(&value,4,nullptr));
    ok&=static_cast<std::uint8_t>(writer->End_Micro_Chunk());
    ok&=static_cast<std::uint8_t>(writer->End_Chunk());
    auto* node=owner->Head->Next;
    ok&=static_cast<std::uint8_t>(writer->Begin_Chunk(2));
    while (node!=owner->Head) {
        void* entry=node->Value;
        ok&=static_cast<std::uint8_t>(writer->Begin_Chunk(5));
        ok&=static_cast<std::uint8_t>(writer->Write(&entry,8,nullptr));
        ok&=static_cast<std::uint8_t>(writer->End_Chunk());
        ok&=static_cast<std::uint8_t>(writer->Begin_Chunk(4));
        ok&=static_cast<std::uint8_t>(leaf::SignalGenerator_Save_OR(entry,writer));
        ok&=static_cast<std::uint8_t>(writer->End_Chunk());
        node=node->Next;
    }
    return static_cast<std::uint8_t>(writer->End_Chunk())&ok;
}
REIMPL_REPLACE(0x140221010, Save_Reference_Collection_CO);

// Original name unknown. The three words are read at each writer call.
std::uint8_t Save_Timed_Record_CO(void* self,ChunkWriterClass* writer) {
    if (!writer) return 0;
    auto* record=static_cast<TimedRecordCO*>(self);
    std::uint8_t ok=writer->Begin_Chunk(0)&1;
    ok&=static_cast<std::uint8_t>(writer->Begin_Micro_Chunk(0));
    ok&=static_cast<std::uint8_t>(writer->Write(&record->Words[0],4,nullptr));
    ok&=static_cast<std::uint8_t>(writer->End_Micro_Chunk());
    ok&=static_cast<std::uint8_t>(writer->Begin_Micro_Chunk(1));
    ok&=static_cast<std::uint8_t>(writer->Write(&record->Words[1],4,nullptr));
    ok&=static_cast<std::uint8_t>(writer->End_Micro_Chunk());
    ok&=static_cast<std::uint8_t>(writer->Begin_Micro_Chunk(2));
    ok&=static_cast<std::uint8_t>(writer->Write(&record->Words[2],4,nullptr));
    ok&=static_cast<std::uint8_t>(writer->End_Micro_Chunk());
    ok&=static_cast<std::uint8_t>(writer->End_Chunk());
    ok&=static_cast<std::uint8_t>(writer->Begin_Chunk(1));
    ok&=static_cast<std::uint8_t>(Save_Timed_Type_CA(&record->TimedType,writer));
    return static_cast<std::uint8_t>(writer->End_Chunk())&ok;
}
REIMPL_REPLACE(0x1402864e0, Save_Timed_Record_CO);
}
