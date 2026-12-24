#include "game/foundation/uint32_pointer_map.hpp"
#include "game/foundation/string_case.hpp"
#include "game/leaf/leaf_kq/leaf_api_kq.hpp"
#include "game/leaf/leaf_api.hpp"
#include "core/hook.hpp"
#include <string>
#include <cstring>

void* leaf::Find_Name_Hash_KQ(void* object,const char* name) {
    auto* map=reinterpret_cast<foundation::UInt32PointerMap*>(static_cast<unsigned char*>(object)+0x10);
    if(!name || !map->Count)return nullptr;
    // Own scratch storage rather than the recovered fixed 256-byte stack buffer.
    std::string upper(name);foundation::Uppercase(upper.data());
    const auto key=leaf::crc32_bytes_Entry(upper.data(),static_cast<std::uint32_t>(upper.size()),0);
    auto* node=foundation::Find_UInt32_Pointer_Map(map,key);
    return node?reinterpret_cast<void*>(node->Value):nullptr;
}
REIMPL_REPLACE(0x1402d48e0,leaf::Find_Name_Hash_KQ);
