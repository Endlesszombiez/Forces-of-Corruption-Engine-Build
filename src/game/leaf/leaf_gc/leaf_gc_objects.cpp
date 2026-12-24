// Leaf group gc: a keyed record table (hash-bucketed sorted lists) with
// float-field getters, and a pointer vector clear. Original names are unknown
// for all of them; the names describe what each routine does.

#include "core/hook.hpp"
#include "game/statics/static_templates.hpp"

#include <cstddef>
#include <cstdint>

namespace leaf {
namespace {

// ---- Keyed record table shared by 0x140612cb0, 0x140612d80, 0x140612e30,
// ---- 0x1406134c0 and 0x1406135e0 -----------------------------------------
// The table at `self` holds a sentinel head node at +0x30, a pointer to the
// bucket array at +0x40 and the bucket mask at +0x58. Each bucket is a pair of
// node pointers: first at +0 (the bucket's end marker, compared while walking)
// and second at +8 (the first node of the bucket). Nodes form a list through
// +8, sorted so that keys decrease along it; each node holds its int32 key at
// +0x10 and a pointer to its record at +0x18.
struct Keyed_Node;

struct Keyed_Bucket {
    Keyed_Node* First_0;
    Keyed_Node* Second_8;
};
static_assert(sizeof(Keyed_Bucket) == 0x10);

struct Keyed_Record {
    std::uint8_t Pad_0[0x44];
    float Float_44;
    float Float_48;
    float Float_4c;
    float Float_50;
};
static_assert(offsetof(Keyed_Record, Float_44) == 0x44);
static_assert(offsetof(Keyed_Record, Float_48) == 0x48);
static_assert(offsetof(Keyed_Record, Float_4c) == 0x4c);
static_assert(offsetof(Keyed_Record, Float_50) == 0x50);

struct Keyed_Node {
    std::uint8_t Pad_0[8];
    Keyed_Node* Next_8;
    std::int32_t Key_10;
    std::uint8_t Pad_14[4];
    Keyed_Record* Record_18;
};
static_assert(offsetof(Keyed_Node, Next_8) == 0x8);
static_assert(offsetof(Keyed_Node, Key_10) == 0x10);
static_assert(offsetof(Keyed_Node, Record_18) == 0x18);

struct Keyed_Table {
    std::uint8_t Pad_0[0x30];
    Keyed_Node* Head_30;
    std::uint8_t Pad_38[8];
    Keyed_Bucket* Buckets_40;
    std::uint8_t Pad_48[0x10];
    std::uint64_t Mask_58;
};
static_assert(offsetof(Keyed_Table, Head_30) == 0x30);
static_assert(offsetof(Keyed_Table, Buckets_40) == 0x40);
static_assert(offsetof(Keyed_Table, Mask_58) == 0x58);

// Bucket index for a key. The key is scrambled, then reduced with the
// Schrage split of a 16807 multiply modulo 2^31-1 (divisor 0x1f31d = 127773,
// multiplier 0x41a7 = 16807, 0xb14 = 2836). A negative result gets 0x7fffffff
// added. The index is then masked with the 64-bit mask at +0x58.
std::uint64_t Bucket_Index(const Keyed_Table* table, std::uint32_t key) {
    const std::uint32_t masked = (key ^ 0xdeadbeefu) & 0x7fffffffu;
    const std::uint32_t quotient = masked / 0x1f31du;
    const std::uint32_t remainder = masked % 0x1f31du;
    const std::int32_t hash = static_cast<std::int32_t>(remainder * 0x41a7u - quotient * 0xb14u);
    const std::int32_t slot = hash < 0 ? hash + 0x7fffffff : hash;
    return static_cast<std::uint64_t>(static_cast<std::int64_t>(slot)) & table->Mask_58;
}

// Returns the record stored under key, or nullptr when the bucket has no node
// with that key. This mirrors the original walk exactly: the first node is
// checked, then the list is followed (keys decrease) until a node with a key
// not greater than the wanted one is reached, stopping at the bucket's end
// marker. The found node must have exactly the wanted key (the original's
// signed "node key >= key" check after the walk).
Keyed_Record* Find_Record(void* self, std::uint32_t key) {
    auto* table = static_cast<Keyed_Table*>(self);
    Keyed_Node* head = table->Head_30;
    const std::uint64_t index = Bucket_Index(table, key);
    Keyed_Node* node = table->Buckets_40[index].Second_8;
    if (node == head) {
        return nullptr;
    }
    const std::int32_t wanted = static_cast<std::int32_t>(key);
    std::int32_t node_key = node->Key_10;
    if (wanted < node_key) {
        do {
            if (node == table->Buckets_40[index].First_0) {
                return nullptr;
            }
            node = node->Next_8;
        } while (wanted < node->Key_10);
        node_key = node->Key_10;
    }
    if (node_key >= wanted) {
        if (node == nullptr) {
            node = head;
        }
        if (node != head) {
            return node->Record_18;
        }
    }
    return nullptr;
}

// ---- Pointer vector of owned entries (0x140679fa0) -------------------------
// Each entry is 0x50 bytes; its vector-like member at +0x38 is handed to
// statics::Tidy_Vector<0x14> (the original calls 0x14027ecc0, which is that
// template). Each non-null entry is then released with the sized operator
// delete, size 0x50. The vector is left empty with its begin kept.
struct Owned_Entry {
    std::uint8_t Pad_0[0x38];
    std::uint8_t* Vector_38[3];
};
static_assert(sizeof(Owned_Entry) == 0x50);

struct Owned_Entry_Vector {
    Owned_Entry** Begin_0;
    Owned_Entry** End_8;
};
static_assert(offsetof(Owned_Entry_Vector, End_8) == 0x8);

}  // namespace

// ---- 0x140612cb0 -----------------------------------------------------------
// Original name unknown. Finds the record for key; when the key has a node,
// stores 0 at record +0x44 (the original's dword store of 0, which has the
// same bits as 0.0f).
void Clear_Record_44_By_Key(void* self, std::uint32_t key) {
    Keyed_Record* record = Find_Record(self, key);
    if (record != nullptr) {
        record->Float_44 = 0.0f;
    }
}

// ---- 0x140612d80 -----------------------------------------------------------
// Original name unknown. Returns the float at record +0x48 for key, or 0.0f
// when the key has no record.
float Get_Float_48_By_Key(void* self, std::uint32_t key) {
    Keyed_Record* record = Find_Record(self, key);
    return record != nullptr ? record->Float_48 : 0.0f;
}

// ---- 0x140612e30 -----------------------------------------------------------
// Original name unknown. Returns the float at record +0x44 for key, or 0.0f.
float Get_Float_44_By_Key(void* self, std::uint32_t key) {
    Keyed_Record* record = Find_Record(self, key);
    return record != nullptr ? record->Float_44 : 0.0f;
}

// ---- 0x1406134c0 -----------------------------------------------------------
// Original name unknown. Returns the float at record +0x50 for key, or 0.0f.
float Get_Float_50_By_Key(void* self, std::uint32_t key) {
    Keyed_Record* record = Find_Record(self, key);
    return record != nullptr ? record->Float_50 : 0.0f;
}

// ---- 0x1406135e0 -----------------------------------------------------------
// Original name unknown. Returns the float at record +0x4c for key, or 0.0f.
float Get_Float_4c_By_Key(void* self, std::uint32_t key) {
    Keyed_Record* record = Find_Record(self, key);
    return record != nullptr ? record->Float_4c : 0.0f;
}

// ---- 0x140679fa0 -----------------------------------------------------------
// Original name unknown. For each pointer in the vector: when non-null, tidies
// the vector at entry +0x38 and deletes the entry (size 0x50), in order. Then
// sets the vector's end back to its begin. Entries are re-read from the vector
// each step, as the original reloads the begin pointer after each delete.
void Clear_Owned_Entry_Pointers(void* self) {
    auto* vector = static_cast<Owned_Entry_Vector*>(self);
    std::uint32_t index = 0;
    if (vector->End_8 - vector->Begin_0 != 0) {
        do {
            Owned_Entry* entry = vector->Begin_0[index];
            if (entry != nullptr) {
                statics::Tidy_Vector<0x14>(entry->Vector_38);
                reimpl::call<void>(0x140769c94, static_cast<void*>(entry), std::uint64_t{0x50});
            }
            ++index;
        } while (static_cast<std::uint64_t>(index) < static_cast<std::uint64_t>(vector->End_8 - vector->Begin_0));
    }
    vector->End_8 = vector->Begin_0;
}

}  // namespace leaf

REIMPL_REPLACE(0x140612cb0, leaf::Clear_Record_44_By_Key);
REIMPL_REPLACE(0x140612d80, leaf::Get_Float_48_By_Key);
REIMPL_REPLACE(0x140612e30, leaf::Get_Float_44_By_Key);
REIMPL_REPLACE(0x1406134c0, leaf::Get_Float_50_By_Key);
REIMPL_REPLACE(0x1406135e0, leaf::Get_Float_4c_By_Key);
REIMPL_REPLACE(0x140679fa0, leaf::Clear_Owned_Entry_Pointers);
