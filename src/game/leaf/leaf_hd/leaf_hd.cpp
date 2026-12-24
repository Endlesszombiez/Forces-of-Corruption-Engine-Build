#include "game/events/ev_b/production_event.hpp"
#include "game/modes/manager.hpp"
#include "game/events/queue.hpp"
// Leaf group hd: capped counter forward, record creation, string-vector node
// destruction and the unflagged motion checksum sum. Original names are unknown
// for all of them; the names describe what each routine does.

#include "core/hook.hpp"
#include "game/gameobject/game_object.hpp"
#include "game/leaf/leaf_hd/leaf_api_hd.hpp"
#include "game/statics/static_templates.hpp"

#include <cstddef>
#include <cstdint>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_sl/leaf_api_sl.hpp"

namespace {

// ---- 0x1402ac980 -----------------------------------------------------------
// Original name unknown. When the byte at +0x63e is zero, the counter at +0x620
// is advanced like leaf_fd's Increment_Capped_Counter_80 (0x3ffffe is raised to
// 0x3fffff first) and the value before the increment is returned. When the byte
// is nonzero, the original tail-jumps to Increment_Capped_Counter_80 with the
// global at 0x140b153e0 as its argument (not this), and returns that result.
struct Capped_Counter_620_Owner {
    std::uint8_t Unknown00[0x620];
    std::uint32_t Counter_620;
    std::uint8_t Unknown624[0x63e - 0x624];
    std::uint8_t Flag_63e;
};
static_assert(offsetof(Capped_Counter_620_Owner, Counter_620) == 0x620);
static_assert(offsetof(Capped_Counter_620_Owner, Flag_63e) == 0x63e);

std::uint32_t Capped_Counter_620_Or_Forward_Global(void* self_void) {
    auto* self = static_cast<Capped_Counter_620_Owner*>(self_void);
    if (self->Flag_63e != 0) {
        return leaf::Increment_Capped_Counter_80(engine::modes::Manager_Field<void,0x0>());
    }
    std::uint32_t value = self->Counter_620;
    if (value == 0x3ffffe) {
        value = 0x3fffff;
    }
    self->Counter_620 = value + 1u;
    return value;
}

// ---- 0x1402e5340 -----------------------------------------------------------
// Original name unknown. When the byte at +0x2042 and the pointer at +0x2048 are
// both set, creates a 0x60-byte record (operator new, then the constructor
// statics::Construct_With_Field<0x140512c50, 0x1408901b8, 0x20, 7>), stores
// value, the source's int at +0x50, 0, -1, -1 into it with 0x1405244e0, and
// registers it with 0x1403b01f0 on the global at 0x140b2ed18. A failed
// allocation passes null on, as the original does (it then faults in the store).
struct Record_Source_0x2048 {
    std::uint8_t Unknown00[0x50];
    std::int32_t Value_50;
};
static_assert(offsetof(Record_Source_0x2048, Value_50) == 0x50);

struct Record_Owner_2042 {
    std::uint8_t Unknown00[0x2042];
    std::uint8_t Flag_2042;
    std::uint8_t Unknown2043[0x2048 - 0x2043];
    Record_Source_0x2048* Source_2048;
};
static_assert(offsetof(Record_Owner_2042, Flag_2042) == 0x2042);
static_assert(offsetof(Record_Owner_2042, Source_2048) == 0x2048);

void Create_Record_When_Ready(void* self_void, std::int32_t value) {
    auto* self = static_cast<Record_Owner_2042*>(self_void);
    if (self->Flag_2042 == 0 || self->Source_2048 == nullptr) {
        return;
    }
    void* record = events::Create_Production_Event();
    const Record_Source_0x2048* source = self->Source_2048;
    leaf::Store_Record_0x48_To_0x5c(record, value, source->Value_50, -1, 0, -1, -1);
    leaf::Add_Outgoing_Event_SL(events::Outgoing_Field<void>(), record);
}
REIMPL_REPLACE(0x1402e5340, Create_Record_When_Ready);

// ---- 0x1401bee40 -----------------------------------------------------------
// Original name unknown. Destroys a 0x48-byte list node: the first argument (rcx)
// is not read; the node is the second argument (rdx, the list-erase caller at
// 0x1401c9520 passes it there). Steps: destroy the DynamicVector<std::string> at
// +0x30 (0x140066590), tidy the std::string at +0x10, then sized delete of the
// node with size 0x48.
struct String_Vector_Node_48 {
    std::uint8_t Unknown00[0x10];
    statics::GameString Text_10;
    std::uint8_t Vector_30[0x18];
};
static_assert(sizeof(statics::GameString) == 0x20);
static_assert(offsetof(String_Vector_Node_48, Text_10) == 0x10);
static_assert(offsetof(String_Vector_Node_48, Vector_30) == 0x30);
static_assert(sizeof(String_Vector_Node_48) == 0x48);

void Destroy_String_Vector_Node(void* /*rcx: unused by the original*/, void* node_void) {
    auto* node = static_cast<String_Vector_Node_48*>(node_void);
    leaf::String_DynamicVector_Destroy_Body(node->Vector_30);
    statics::Tidy_Game_String(&node->Text_10);
    statics::Game_Delete(node, 0x48);
}
REIMPL_REPLACE(0x1401bee40, Destroy_String_Vector_Node);

// ---- 0x1402ab650 -----------------------------------------------------------
// Original name unknown. Walks the list whose sentinel node is at +0x40 (the
// first element is sentinel->Next at +0x08). Each node holds a pointer at +0x18
// to an object at that address plus 0x18. For every object whose Flags3A0 bit 1
// (value 2) is clear, adds Game_Object_Motion_Checksum(object). Returns the sum
// as uint32. The original does not read rdx or r8 (they pass through the
// checksum call, which ignores them).
struct Motion_List_Node {
    void* Prev_00;
    Motion_List_Node* Next_08;
    std::uint8_t Unknown10[8];
    void* Element_18;
};
static_assert(offsetof(Motion_List_Node, Next_08) == 0x08);
static_assert(offsetof(Motion_List_Node, Element_18) == 0x18);

struct Motion_List_Owner {
    std::uint8_t Unknown00[0x40];
    Motion_List_Node Sentinel_40;
};
static_assert(offsetof(Motion_List_Owner, Sentinel_40) == 0x40);

std::uint32_t Sum_Motion_Checksums_Of_Unflagged(void* self_void) {
    auto* self = static_cast<Motion_List_Owner*>(self_void);
    const Motion_List_Node* sentinel = &self->Sentinel_40;
    std::uint32_t sum = 0;
    for (Motion_List_Node* node = self->Sentinel_40.Next_08; node != sentinel; node = node->Next_08) {
        // A null element makes the original read flags at address 0x3a0 and fault; so does this.
        auto* element = static_cast<std::uint8_t*>(node->Element_18);
        auto* object = element != nullptr ? reinterpret_cast<GameObjectClass*>(element - 0x18) : nullptr;
        if ((object->Flags3A0 & 2) == 0) {
            sum += leaf::Game_Object_Motion_Checksum(object);
        }
    }
    return sum;
}
REIMPL_REPLACE(0x1402ab650, Sum_Motion_Checksums_Of_Unflagged);

}  // namespace
namespace leaf { void Destroy_String_Vector_Node_Entry(void* list, void* node) { Destroy_String_Vector_Node(list, node); } }  // 0x1401bee40
namespace leaf { std::uint32_t Sum_Motion_Checksums_HD(void* self) { return ::Sum_Motion_Checksums_Of_Unflagged(self); } }
