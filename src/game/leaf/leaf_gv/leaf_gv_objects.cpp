#include "game/leaf/leaf_gv/leaf_api_gv.hpp"
#include "game/render/model_refresh.hpp"
#include "game/audio/speech_database.hpp"
#include "game/modes/manager.hpp"
// Leaf group gv: small routines on object fields. Original names are unknown
// for all of them; the names describe what each routine does.

#include "core/hook.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"

#include <cstddef>
#include <cstdint>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_jm/leaf_api_jm.hpp"
#include "game/leaf/leaf_wd/leaf_api_wd.hpp"
#include "game/leaf/leaf_xk/leaf_api_xk.hpp"
#include "game/leaf/leaf_yw/leaf_api_yw.hpp"
#include "game/leaf/leaf_zi/leaf_api_zi.hpp"

namespace leaf {
namespace {

// Growth step used by every DynamicVectorClass append in this file. The
// original grow (0x140047aa0, recovered as leaf::Resize_Pointer_Vector_BV)
// is called with the new capacity, activate 0 and preserve 1 (copy the old
// elements). New capacity = capacity + max(capacity / 10, 10).
template <class T>
void Push_Back_Grow(DynamicVectorClass<T>& vec, T value) {
    const int capacity = vec.VectorMax;
    if (vec.ActiveCount >= capacity) {
        int step = capacity / 10;
        if (step < 10) {
            step = 10;
        }
        Resize_Pointer_Vector_BV(&vec, static_cast<std::uint32_t>(capacity + step), 0, 1);
    }
    vec.Vector[vec.ActiveCount] = value;
    vec.ActiveCount += 1;
}

// ---- 0x140206e00 -----------------------------------------------------------
// Original name unknown. Appends the pair (first, second) to two parallel
// pointer-sized arrays unless the pair is already present.
struct Pair_Table {
    std::uint8_t Pad_0[0xe8];
    DynamicVectorClass<std::uintptr_t> First_e8;
    DynamicVectorClass<std::uintptr_t> Second_100;
};
static_assert(offsetof(Pair_Table, First_e8) == 0xe8);
static_assert(offsetof(Pair_Table, Second_100) == 0x100);
static_assert(sizeof(Pair_Table) == 0x118);



// ---- Shared list and element layouts for the two gather routines -----------
// A list node: Prev at +0, Next at +8, a 64-bit key at +0x10 and a payload
// at +0x18. The payload points 0x18 bytes into the element that owns the
// node (the element starts at payload - 0x18).
struct List_Node {
    List_Node* Prev_0;
    List_Node* Next_8;
    std::uint64_t Key_10;
    std::uintptr_t Payload_18;
};
static_assert(sizeof(List_Node) == 0x20);

// The element a node refers to. Only the fields the two routines read are
// named.
struct Gather_Element {
    std::uint8_t Pad_0[0x58];
    std::int32_t Flag_58;
    std::uint8_t Pad_5c[0x343 - 0x5c];
    std::int8_t Byte_343;
};
static_assert(offsetof(Gather_Element, Flag_58) == 0x58);
static_assert(offsetof(Gather_Element, Byte_343) == 0x343);

// A null payload gives a null element; the original then reads address 0x58
// and faults, which the same dereference here reproduces.
Gather_Element* Element_From_Payload(std::uintptr_t payload) {
    return payload == 0 ? nullptr : reinterpret_cast<Gather_Element*>(payload - 0x18);
}

// ---- 0x1402a6710 -----------------------------------------------------------
// Original name unknown. Walks list record number `index` (a 0x48-byte record
// per index, the list sentinel at +8) and collects every element whose
// Flag_58 is not -1 into the pointer vector at +0x450. It stops early when
// the vector count reaches 0x7fffffff. Then each collected element is passed
// to 0x140391310 with true.
struct Record_48 {
    std::uint8_t Pad_0[8];
    List_Node Head_8;
    std::uint8_t Pad_28[0x20];
};
static_assert(sizeof(Record_48) == 0x48);

struct Record_Owner {
    std::uint8_t Pad_0[0xc8];
    Record_48* Records_c8;
    std::uint8_t Pad_d0[0x450 - 0xd0];
    DynamicVectorClass<void*> Entries_450;
};
static_assert(offsetof(Record_Owner, Records_c8) == 0xc8);
static_assert(offsetof(Record_Owner, Entries_450) == 0x450);

void Notify_Entries_In_Record(void* self, std::int32_t index) {
    if (index == -1) {
        return;
    }
    auto* owner = static_cast<Record_Owner*>(self);
    owner->Entries_450.ActiveCount = 0;
    Record_48& record = owner->Records_c8[index];
    for (List_Node* node = record.Head_8.Next_8; node != &record.Head_8; node = node->Next_8) {
        Gather_Element* element = Element_From_Payload(node->Payload_18);
        if (element->Flag_58 == -1) {
            continue;
        }
        Push_Back_Grow<void*>(owner->Entries_450, element);
        if (owner->Entries_450.ActiveCount >= 0x7fffffff) {
            break;
        }
    }
    for (int i = 0; i < owner->Entries_450.ActiveCount; ++i) {
        leaf::Destroy_Object_ZI(owner->Entries_450.Vector[i], true);
    }
}

// ---- 0x1402a73a0 -----------------------------------------------------------
// Original name unknown. Same gather as above, but over the list embedded in
// the object that the global at 0x140b15418 points to (through its +0x18
// field). An element is skipped also when its byte at +0x343 is -1. Each
// collected element gets 0x1403a4820, then 0x1403ac530 with false.
// The byte at 0x140a17050 is cleared first and is not read again here.
struct Global_Owner {
    std::uint8_t Pad_0[0x40];
    List_Node Head_40;
    std::uint8_t Pad_60[0x450 - 0x60];
    DynamicVectorClass<void*> Entries_450;
};
static_assert(offsetof(Global_Owner, Head_40) == 0x40);
static_assert(offsetof(Global_Owner, Entries_450) == 0x450);

struct Global_Holder {
    std::uint8_t Pad_0[0x18];
    Global_Owner* Owner_18;
};

void Flush_Global_Entry_List_Impl() {
    engine::graphics::Suppressed_Model_Override() = 0;
    Global_Holder* holder = *engine::modes::Manager_Field<Global_Holder*,0x38>();
    if (holder == nullptr) {
        return;
    }
    Global_Owner* owner = holder->Owner_18;
    owner->Entries_450.ActiveCount = 0;
    for (List_Node* node = owner->Head_40.Next_8; node != &owner->Head_40; node = node->Next_8) {
        Gather_Element* element = Element_From_Payload(node->Payload_18);
        if (element->Flag_58 == -1 || element->Byte_343 == -1) {
            continue;
        }
        Push_Back_Grow<void*>(owner->Entries_450, element);
        if (owner->Entries_450.ActiveCount >= 0x7fffffff) {
            break;
        }
    }
    for (int i = 0; i < owner->Entries_450.ActiveCount; ++i) {
        void* element = owner->Entries_450.Vector[i];
        leaf::GameObjectClass_Refresh_Model_YW(element);
        leaf::Update_Object_Transform_XK(element, false);
    }
}

// ---- 0x140267af0 -----------------------------------------------------------
// Original name unknown. Reads a tagged block through the chunk reader
// (ChunkReaderClass, recovered methods). Each tag selects one of the fields
// below; the four-field group is read as four 4-byte values whose results are
// ANDed. The result is 1 unless one of those reads failed. The reads pass a
// null bytes_read pointer, as the original does.
struct Flagged_Block {
    std::uint8_t Pad_0[0x60];
    std::int32_t Value_60;
    std::int32_t Value_64;
    std::int32_t Value_68;
    std::int32_t Value_6c;
    std::int32_t Value_70;
    std::uint8_t Byte_74;
};
static_assert(offsetof(Flagged_Block, Value_60) == 0x60);
static_assert(offsetof(Flagged_Block, Value_68) == 0x68);
static_assert(offsetof(Flagged_Block, Value_70) == 0x70);
static_assert(offsetof(Flagged_Block, Byte_74) == 0x74);

std::uint8_t Read_Flagged_Block(void* self, void* reader_v) {
    auto* block = static_cast<Flagged_Block*>(self);
    auto* reader = static_cast<ChunkReaderClass*>(reader_v);
    bool ok = true;
    bool more = reader->Open_Chunk();
    while (more) {
        const std::uint32_t tag = reader->Cur_Chunk_Id();
        if (tag == 0) {
            bool inner = reader->Open_Micro_Chunk();
            while (inner) {
                const std::uint32_t sub = reader->Cur_Micro_Chunk_Id();
                if (sub == 0) {
                    const bool r68 = reader->Read(&block->Value_68, 4, nullptr);
                    const bool r6c = reader->Read(&block->Value_6c, 4, nullptr);
                    const bool r70 = reader->Read(&block->Value_70, 4, nullptr);
                    ok = ok && r68 && r6c && r70;
                } else if (sub == 1) {
                    reader->Read(&block->Byte_74, 1, nullptr);
                } else if (sub == 2 || sub == 3) {
                    void* dst = (sub == 2) ? static_cast<void*>(&block->Value_60) : static_cast<void*>(&block->Value_64);
                    reader->Read(dst, 4, nullptr);
                }
                reader->Close_Micro_Chunk();
                inner = reader->Open_Micro_Chunk();
            }
        }
        reader->Close_Chunk();
        more = reader->Open_Chunk();
    }
    return static_cast<std::uint8_t>(ok ? 1 : 0);
}

// ---- 0x140321c80 -----------------------------------------------------------
// Original name unknown. Clears a hash map of 0x20-byte nodes (32-bit key at
// +0x10, a 0x60-byte value at +0x18). Only runs when the flag byte at +0 is
// set. Each node is unlinked from its bucket, its value is destroyed and
// both are freed; the map's head is then copied from +0x48 to +0x50, the
// reset helper 0x140321830 runs with true, and the flag and the dword at +4
// are cleared. The bucket hash is the same as in the other hash-map lookups.
struct Map_Node {
    Map_Node* Prev_0;
    Map_Node* Next_8;
    std::uint32_t Key_10;
    std::uint32_t Pad_14;
    void* Value_18;
};
static_assert(sizeof(Map_Node) == 0x20);

struct Map_Bucket {
    Map_Node* First_0;
    Map_Node* Start_8;
};
static_assert(sizeof(Map_Bucket) == 0x10);

struct Node_Map {
    std::uint8_t Active_0;
    std::uint8_t Pad_1[3];
    std::uint32_t Flags_4;
    std::uint8_t Pad_8[8];
    Map_Node* Head_10;
    std::uint64_t Count_18;
    Map_Bucket* Buckets_20;
    std::uint8_t Pad_28[0x10];
    std::uint64_t Mask_38;
    std::uint8_t Pad_40[8];
    std::uint64_t Saved_48;
    std::uint64_t Saved_50;
};
static_assert(offsetof(Node_Map, Head_10) == 0x10);
static_assert(offsetof(Node_Map, Count_18) == 0x18);
static_assert(offsetof(Node_Map, Buckets_20) == 0x20);
static_assert(offsetof(Node_Map, Mask_38) == 0x38);
static_assert(offsetof(Node_Map, Saved_48) == 0x48);
static_assert(offsetof(Node_Map, Saved_50) == 0x50);

// Bucket index: the key is xored with 0xdeadbeef and masked to 31 bits, then
// reduced through 0x1f31d (remainder * 0x41a7 - quotient * 0xb14); a
// negative result gets 0x7fffffff added.
std::int32_t Map_Hash_Index(std::uint32_t key) {
    const std::uint32_t folded = (key ^ 0xdeadbeefu) & 0x7fffffffu;
    const std::uint32_t quotient = folded / 0x1f31du;
    const std::uint32_t remainder = folded % 0x1f31du;
    auto index = static_cast<std::int32_t>(remainder * 0x41a7u - quotient * 0xb14u);
    if (index < 0) {
        index = static_cast<std::int32_t>(static_cast<std::uint32_t>(index) + 0x7fffffffu);
    }
    return index;
}

void Clear_Hash_Map_Nodes(void* self) {
    auto& p=*static_cast<audio::Speech_Manager*>(self);if(p.Enabled)audio::Reset_Speech_Manager(p);
}

}  // namespace
void Flush_Global_Entry_List() {Flush_Global_Entry_List_Impl();}
std::uint8_t Read_Flagged_Block_GV(void* self,void* reader) {return Read_Flagged_Block(self,reader);}
}  // namespace leaf


REIMPL_REPLACE(0x1402a6710, leaf::Notify_Entries_In_Record);
REIMPL_REPLACE(0x1402a73a0, leaf::Flush_Global_Entry_List);
REIMPL_REPLACE(0x140267af0, leaf::Read_Flagged_Block);
REIMPL_REPLACE(0x140321c80, leaf::Clear_Hash_Map_Nodes);
