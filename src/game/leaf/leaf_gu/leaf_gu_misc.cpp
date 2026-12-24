// Leaf group gu: a record-list writer. Original names are
// unknown; the names describe what each routine does.

#include "core/hook.hpp"
#include "game/chunk/chunk_writer.hpp"
#include "game/statics/tiny_templates.hpp"

#include <cstddef>
#include <cstdint>

namespace leaf {
namespace {

// List node: previous and next node pointers, then a 64-bit value at +0x18.
struct Record_Node {
    Record_Node* Prev_0;
    Record_Node* Next_8;
    std::uint8_t Pad_10[8];
    std::uint64_t Value_18;
};
static_assert(sizeof(Record_Node) == 0x20);
static_assert(offsetof(Record_Node, Value_18) == 0x18);

// The list header: the sentinel node sits at +0x8 (its Next_8 is the first
// record) and the owner's 32-bit id sits at +0x30.
struct Record_List {
    std::uint8_t Pad_0[8];
    Record_Node Sentinel_8;
    std::uint8_t Pad_28[8];
    std::int32_t Id_30;
};
static_assert(offsetof(Record_List, Sentinel_8) == 0x8);
static_assert(offsetof(Record_List, Id_30) == 0x30);

}  // namespace

// ---- 0x1406526e0 -----------------------------------------------------------
// Original name unknown. Writes the list's id as a micro chunk (flag 6, then a
// 4-byte write), then one micro chunk per record (flag 5, the 8-byte value).
// Every call is made even after a failure; the result is the AND of all of
// them, and a null list returns true. Each record also goes through the no-op
// 0x1401fed10 (tiny::Do_Nothing, a bare return), which ignores its context,
// flags and value arguments.
std::uint8_t Write_Record_List_1406526e0(ChunkWriterClass* writer, void* list_void,
                                         std::uint64_t context, std::uint32_t flags) {
    if (list_void == nullptr) {
        return 1;
    }
    // The no-op 0x1401fed10 ignores its context and flags.
    (void)context;
    (void)flags;
    auto* list = static_cast<Record_List*>(list_void);
    std::int32_t id = list->Id_30;
    std::uint8_t result = writer->Begin_Micro_Chunk(6) ? 1 : 0;
    result &= writer->Write(&id, 4, nullptr) ? 1 : 0;
    result &= writer->End_Micro_Chunk() ? 1 : 0;
    for (Record_Node* node = list->Sentinel_8.Next_8; node != &list->Sentinel_8;
         node = node->Next_8) {
        std::uint64_t value = node->Value_18;
        tiny::Do_Nothing();  // 0x1401fed10 (context, flags and value are ignored)
        result &= writer->Begin_Micro_Chunk(5) ? 1 : 0;
        result &= writer->Write(&value, 8, nullptr) ? 1 : 0;
        result &= writer->End_Micro_Chunk() ? 1 : 0;
    }
    return result;
}
REIMPL_REPLACE(0x1406526e0, Write_Record_List_1406526e0);

}  // namespace leaf
