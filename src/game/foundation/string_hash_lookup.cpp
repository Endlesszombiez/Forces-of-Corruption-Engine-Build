#include "string_hash_lookup.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include <cstring>
namespace leaf {
void* Find_String_Hash_Position_KO(void* self, void* result, const void* key, std::uint64_t hash) {
    auto* p = static_cast<foundation::String_Hash_View*>(self); auto* out = static_cast<foundation::String_Hash_Position*>(result);
    const auto* text = static_cast<const game_stl::String*>(key);
    const auto bucket = p->Buckets[p->Mask & hash];
    auto* node = bucket.Last;
    if (node == p->Head) { out->Next = p->Head; out->Found = nullptr; return out; }
    const auto size = text->Size; const auto capacity = text->Capacity;
    for (;;) {
        const auto node_size = node->Key.Size;
        const auto bytes = size < node_size ? size : node_size;
        const char* data = capacity >= 16 ? text->Pointer : text->Buffer;
        const auto comparison = std::memcmp(data, node->Key.c_str(), bytes);
        if (comparison > 0 || (comparison == 0 && size >= node_size)) {
            const auto reverse = std::memcmp(node->Key.c_str(), data, bytes);
            out->Next = node->Next;
            out->Found = reverse < 0 || (reverse == 0 && node_size < size) ? nullptr : node;
            return out;
        }
        if (node == bucket.First) { out->Next = node; out->Found = nullptr; return out; }
        node = node->Previous;
    }
}
REIMPL_REPLACE(0x14011f570, leaf::Find_String_Hash_Position_KO);
}
