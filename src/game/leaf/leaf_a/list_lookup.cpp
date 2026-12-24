#include "game/foundation/string_case.hpp"
// Lookups in two intrusive lists owned by an object whose class is unknown.
#include <cstddef>
#include <cstdint>
#include <string>

#include "core/hook.hpp"
#include "game/leaf/leaf_api.hpp"

namespace {

// MSVC std::list node: _Next at +0, _Prev at +8, element pointer at +0x10.
struct ListNode {
    ListNode* Next;  // +0x00
    ListNode* Prev;  // +0x08
    void* Value;     // +0x10
};
static_assert(sizeof(ListNode) == 0x18);
static_assert(offsetof(ListNode, Prev) == 0x08);
static_assert(offsetof(ListNode, Value) == 0x10);

// Element whose first field is a 32-bit id. Original name unknown.
struct IdEntry {
    std::int32_t Id;  // +0x00
};

// Owner with a list of IdEntry pointers. Original class name unknown.
struct IdListOwner {
    std::uint8_t Pad0[0x90];
    ListNode* Head;       // +0x90 sentinel node
    std::uint64_t Count;  // +0x98
};
static_assert(offsetof(IdListOwner, Head) == 0x90);
static_assert(offsetof(IdListOwner, Count) == 0x98);

// Element with a std::string name at +0x10. Original class name unknown.
struct NamedEntry {
    std::uint8_t Pad0[0x10];
    std::string Name;  // +0x10
};
static_assert(offsetof(NamedEntry, Name) == 0x10);

// Owner with a list of NamedEntry pointers. Original class name unknown.
struct NameListOwner {
    std::uint8_t Pad0[0xc8];
    ListNode* Head;       // +0xc8 sentinel node
    std::uint64_t Count;  // +0xd0
};
static_assert(offsetof(NameListOwner, Head) == 0xc8);
static_assert(offsetof(NameListOwner, Count) == 0xd0);

}  // namespace

// True when the list is not empty and its last element's id equals `id`. The
// last element is read through the sentinel's _Prev link (+8), not the first.
// The element is dereferenced without a null check, as in the original.
bool Back_Entry_Has_Id(IdListOwner* owner, std::int32_t id) {
    if (owner->Count == 0) return false;
    ListNode* last = owner->Head->Prev;
    if (last == owner->Head) return false;
    const auto* entry = static_cast<const IdEntry*>(last->Value);
    return entry->Id == id;
}
REIMPL_REPLACE(0x1401c1e90, Back_Entry_Has_Id);

// Walks the list from the first element and returns the element whose name
// equals `key` under _stricmp (case-insensitive), or null. The comparison goes
// through the engine native CRT locale.
void* leaf::Find_Entry_By_Name(void* owner_object, const std::string* key) {
    auto* owner = static_cast<NameListOwner*>(owner_object);
    if (owner->Count == 0) return nullptr;
    ListNode* node = owner->Head->Next;
    while (node != owner->Head) {
        auto* entry = static_cast<NamedEntry*>(node->Value);
        if (foundation::Compare_Case_Insensitive(entry->Name.c_str(), key->c_str()) == 0) {
            return node->Value;
        }
        node = node->Next;
    }
    return nullptr;
}
REIMPL_REPLACE(0x1401e1ef0, leaf::Find_Entry_By_Name);
namespace leaf {
bool Back_Entry_Has_Id(void* owner, std::int32_t id) { return ::Back_Entry_Has_Id(static_cast<IdListOwner*>(owner), id); }
}  // 0x1401c1e90
